"""Compiles source files with the client's compiler (VC6 SP4) in the build VM.

The VM mirrors C:\\EnBDevelopment at the same path on its own disk, so include paths and
__FILE__ strings are the same on both sides. Each run packs the directories it needs (source
files only) into a tar, copies it over SSH, compiles, and brings the objects back.

    python vc6.py compile [--flags "..."] [-I dir]... [-D name]... [--sync dir]... --out DIR file.cpp...
    python vc6.py run "command"            run a command in the VM after VCVARS32
    python vc6.py check                    print compiler and linker versions (every VM)
    python vc6.py discover                 find the build VMs (SSH on the Default Switch) and save
                                           their addresses in .work/vc6_hosts.json

Several identical VMs (clones) can be used at once: each is addressed by IP (clones share a
computer name, so names are not reliable), has its own sync cache, and a thread chooses its VM
with use_host(). Without a hosts file, ENB_VC6_HOST or the first discovered VM is used.

A sync or compile holds its VM (vm_lock: an OS lock on %TEMP%\\enb_vc6_vmlocks\\<ip>.lock, freed when the
process dies), so two processes never share a VM's sync.tar, alias junction and sync cache at once (TL2).

Paths given to compile must be under C:\\EnBDevelopment. Configuration: docs/toolchain.md §1.1.

Local mode (ENB_VC6_LOCAL=1): the tools run inside a build VM, on its own copy of the tree
(tools/Build-Client.ps1 puts it there, so the host needs no Python). Commands then run in place:
ssh() is a local process, scp() a copy, sync() nothing (the tree is already at the VM's
C:\\EnBDevelopment).

On the workstation (D311): the same switch, ENB_VC6_LOCAL=1, with VC6 copied to vc6config's vc6_root
(C:\\EnBDevelopment\\Tools\\VC6 by setup/guest/Install-VC6.ps1; docs/toolchain.md §1.1). The main tree and its
worktrees compile in place, and the objects are the VMs' byte for byte (COFF time stamp aside) because cl sees
the VMs' path lengths: c1xx orders some symbols of an object (the deleting destructors a template's vtables
name, registry.obj's) by heap addresses that move with the length of the INCLUDE paths, so vc_env_lines() names
the install through WORK\\<junction> spelled as long as the VMs' C:\\PROGRA~2\\MICROS~2 (D311; the environment's size,
the Windows version and the address space's layout made no difference). vm_lock takes 'local.lock', one for the
machine: every tree's job on it shares one subst E: and one WORK; the threads of the holding process share it, so one
job compiles in parallel (ENB_VC6_JOBS cl processes, default half the logical cores: local_hosts(), build.py's split),
the alias junction and subst then made in Python (_local_alias). pool_lease (--pool K) leases nothing.
Experiments only (EV1, 2026-12-09; off by default): ENB_VC6_EXP_ROOT_LEN=N spells the root N characters long
(4..~200) in the variables ENB_VC6_EXP_ROOT_VARS names (INCLUDE, LIB, PATH, MSDEVDIR, MSVCDIR; default all), every
entry otherwise as the default's; `python vc6.py exp-cleanup` removes its junctions and subst (exp_root_alias()).
"""
import argparse
import io
import json
import locale
import os
import re
import shutil
import subprocess
import sys
import tarfile
import threading
import time
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import vc6config  # noqa: E402
from vc6config import CFG  # noqa: E402

def _derive_repo():
    script_dir = os.path.dirname(os.path.abspath(__file__))
    parts = os.path.normpath(script_dir).split(os.sep)
    if 'tools' in parts:
        tools_idx = len(parts) - 1 - parts[::-1].index('tools')
        return os.path.normpath(os.sep.join(parts[:tools_idx]))
    cwd_parts = os.path.normpath(os.path.abspath(os.getcwd())).split(os.sep)
    if 'tools' in cwd_parts:
        tools_idx = len(cwd_parts) - 1 - cwd_parts[::-1].index('tools')
        return os.path.normpath(os.sep.join(cwd_parts[:tools_idx]))
    return os.path.dirname(os.path.dirname(script_dir))


REPO = _derive_repo()
USER = CFG['user']             # the VM account (vc6config.py)
HOSTS_FILE = os.path.join(REPO, '.work', 'vc6_hosts.json')
_local = threading.local()
LOCAL = os.environ.get('ENB_VC6_LOCAL') == '1'


def hosts():
    """The build VMs, as user@ip. ENB_VC6_HOSTS (comma-separated) or ENB_VC6_HOST restricts a
    process to some of them, so two jobs can run side by side on different VMs."""
    if LOCAL:
        return ['local']
    if os.environ.get('ENB_VC6_HOSTS'):
        return [h.strip() for h in os.environ['ENB_VC6_HOSTS'].split(',') if h.strip()]
    if os.environ.get('ENB_VC6_HOST'):
        return [os.environ['ENB_VC6_HOST']]
    try:
        return json.load(open(HOSTS_FILE))
    except (OSError, ValueError):
        raise SystemExit(f'no build VMs known: run `python vc6.py discover` (or set ENB_VC6_HOST)')


# Local mode: cl processes one job runs at once (D311: build.py splits a library over them, verify.py's slots).
# Default half the logical cores: on the 16-core workstation app's build took 37 s with 8, 39 s with 16, 138 s with 1.
LOCAL_JOBS = max(1, int(os.environ.get('ENB_VC6_JOBS') or 0) or (os.cpu_count() or 2) // 2)


def local_hosts():
    """The compile slots of this process: hosts(), or in local mode LOCAL_JOBS names local-<i> for the same machine
    (verify.py spreads a library's chunks and the libraries over them, as over leased VMs)."""
    return [f'local-{i}' for i in range(LOCAL_JOBS)] if LOCAL else hosts()


def split_balanced(items, n, size):
    """ITEMS in at most N chunks of about equal SIZE (largest first onto the lightest chunk), each in ITEMS' order
    (verify.split_paths' rule)."""
    n = max(1, min(n, len(items)))
    chunks, load = [[] for _ in range(n)], [0] * n
    for k in sorted(range(len(items)), key=lambda k: -size(items[k])):
        i = load.index(min(load))
        chunks[i].append(k)
        load[i] += size(items[k])
    return [[items[k] for k in sorted(c)] for c in chunks if c]


def use_host(host):
    """Choose the VM this thread works with."""
    _local.host = host


def current_host():
    return getattr(_local, 'host', None) or hosts()[0]


def _tag():
    """A file-name-safe tag for this VM and thread (local temporary files)."""
    return current_host().split('@')[-1].replace('.', '_') + f'_{threading.get_ident()}'
KEY = CFG['key']
# The VC6 install the commands run with: the VMs' (VCVARS32 over SSH), or this machine's in local mode (D311)
VM_VC6_ROOT = vc6config.VM_VC6_ROOT
VC6_ROOT = CFG['vc6_root'] if LOCAL else VM_VC6_ROOT
VCVARS = VC6_ROOT + r'\VC98\Bin\VCVARS32.BAT'
ROOT = r'C:\EnBDevelopment'
WORK = ROOT + r'\_vc6'          # scratch area in the VM (and the tar drop)
# The VMs' install folder as VCVARS32 names it (8.3): cl's INCLUDE, PATH and LIB start with it
VM_SHORT_ROOT = r'C:\PROGRA~2\MICROS~2'


def vc98(*parts):
    """A path under VC98 of the install the commands run with (VC98\\Lib, VC98\\Bin\\VCVARS32.BAT)."""
    return '\\'.join((VC6_ROOT, 'VC98') + parts)


def _short_path(path):
    import ctypes
    buf = ctypes.create_unicode_buffer(1024)
    n = ctypes.windll.kernel32.GetShortPathNameW(path, buf, 1024)
    return buf.value if 0 < n < 1024 else path


_vc_root_alias = None


def vc_root_alias():
    """The install root as cl must see it on the workstation: a junction WORK\\<name> to VC6_ROOT, named by WORK's
    8.3 path so that the whole spelling is as long as VM_SHORT_ROOT (C:\\ENBDEV~1\\_VC6\\VS6 for C:\\EnBDevelopment\\_vc6).
    The length is what counts (D311): C:\\ENBDEV~1\\Tools\\VC6 (one longer) changed 109 of 1,055 objects, any
    spelling of the VMs' length gave the VMs' objects."""
    global _vc_root_alias
    if _vc_root_alias is None:
        os.makedirs(WORK, exist_ok=True)
        base = _short_path(WORK)
        n = len(VM_SHORT_ROOT) - len(base) - 1
        if n < 1:
            raise SystemExit(f'vc6: the 8.3 path of {WORK} ({base}) is too long to spell the VC6 install as '
                             f'{len(VM_SHORT_ROOT)} characters (D311); objects would differ from the VMs\'')
        name = ('VS6' + '_' * n)[:n]
        link = os.path.join(WORK, name)
        target = os.path.normcase(os.path.abspath(VC6_ROOT))
        try:
            cur = os.path.normcase(os.path.abspath(os.readlink(link).replace('\\\\?\\', '')))
        except OSError:
            cur = None
        if cur != target:
            if cur is not None or os.path.lexists(link):
                subprocess.run(['cmd', '/c', 'rmdir', link], capture_output=True)
            p = subprocess.run(['cmd', '/c', 'mklink', '/J', link, VC6_ROOT], capture_output=True, text=True)
            if p.returncode:
                raise SystemExit(f'vc6: mklink /J {link} {VC6_ROOT} failed: {p.stdout}{p.stderr}')
        _vc_root_alias = base + '\\' + name
    return _vc_root_alias


def vc_env_lines():
    """The batch lines that set up VC6's environment: VCVARS32.BAT on the VMs (and inside one); on the workstation
    what VCVARS32 sets on a VM's SSH session (INCLUDE and LIB empty before it), through vc_root_alias()."""
    if not LOCAL or os.path.normcase(VC6_ROOT) == os.path.normcase(VM_VC6_ROOT):
        return [f'call "{VCVARS}" >nul']
    d = vc_root_alias()
    n = exp_root_len()
    x = exp_root_alias(n) if n is not None else d
    vs = exp_root_vars() if n is not None else set()
    r = {v: (x if v in vs else d) for v in EXP_VARS}
    return [f'set MSDevDir={r["MSDEVDIR"]}\\Common\\msdev98',
            f'set MSVCDir={r["MSVCDIR"]}\\VC98',
            f'set PATH={r["PATH"]}\\Common\\msdev98\\BIN;{r["PATH"]}\\VC98\\BIN;{r["PATH"]}\\Common\\TOOLS\\WINNT;'
            f'{r["PATH"]}\\Common\\TOOLS;%PATH%',
            f'set INCLUDE={r["INCLUDE"]}\\VC98\\ATL\\INCLUDE;{r["INCLUDE"]}\\VC98\\INCLUDE;{r["INCLUDE"]}\\VC98\\MFC\\INCLUDE;',
            f'set LIB={r["LIB"]}\\VC98\\LIB;{r["LIB"]}\\VC98\\MFC\\LIB;']


# The experiment override (EV1, 2026-12-09; off by default, for measurements only): ENB_VC6_EXP_ROOT_LEN=N spells
# the install root N characters long in the variables ENB_VC6_EXP_ROOT_VARS names (comma list of EXP_VARS, default
# all), the others keeping vc_root_alias()'s 20. N >= len(WORK's 8.3 path) + 2: a junction WORK\<name>; 4 <= N
# below that: a junction under WORK\exp_drive reached through `subst <ENB_VC6_EXP_DRIVE, default R>:`. Junction
# names start with 'x' (never vc_root_alias()'s 'VS6'); exp_cleanup() removes them and the subst.
EXP_ROOT_LEN_ENV = 'ENB_VC6_EXP_ROOT_LEN'
EXP_ROOT_VARS_ENV = 'ENB_VC6_EXP_ROOT_VARS'
EXP_DRIVE_ENV = 'ENB_VC6_EXP_DRIVE'
EXP_VARS = ('INCLUDE', 'LIB', 'PATH', 'MSDEVDIR', 'MSVCDIR')
EXP_DRIVE_DIR = 'exp_drive'


def exp_root_len():
    """ENB_VC6_EXP_ROOT_LEN as an int, None when unset (the default: no override)."""
    v = os.environ.get(EXP_ROOT_LEN_ENV, '').strip()
    return int(v) if v else None


def exp_root_vars():
    v = os.environ.get(EXP_ROOT_VARS_ENV, '').strip()
    if not v:
        return set(EXP_VARS)
    got = {t.strip().upper() for t in v.split(',') if t.strip()}
    bad = got - set(EXP_VARS)
    if bad:
        raise SystemExit(f'vc6: {EXP_ROOT_VARS_ENV} names {sorted(bad)}; known: {", ".join(EXP_VARS)}')
    return got


def exp_drive():
    return (os.environ.get(EXP_DRIVE_ENV) or 'R').strip().rstrip(':').upper()[:1]


def exp_root_plan(length, work_short, drive):
    """(spelling, folder the junction goes in, junction name) for a root spelled LENGTH characters: pure."""
    if length >= len(work_short) + 2:
        name = ('xr' + '_' * length)[:length - len(work_short) - 1]
        return work_short + '\\' + name, None, name
    if length >= 4:
        name = ('xr' + '_' * length)[:length - 3]
        return f'{drive}:\\{name}', EXP_DRIVE_DIR, name
    raise SystemExit(f'vc6: {EXP_ROOT_LEN_ENV}={length}: the shortest spelling is 4 characters (X:\\n)')


_exp_aliases = {}


def _ensure_junction(link, target):
    try:
        cur = os.path.normcase(os.path.abspath(os.readlink(link).replace('\\\\?\\', '')))
    except OSError:
        cur = None
    if cur != os.path.normcase(os.path.abspath(target)):
        if cur is not None or os.path.lexists(link):
            subprocess.run(['cmd', '/c', 'rmdir', link], capture_output=True)
        p = subprocess.run(['cmd', '/c', 'mklink', '/J', link, target], capture_output=True, text=True)
        if p.returncode:
            raise SystemExit(f'vc6: mklink /J {link} {target} failed: {p.stdout}{p.stderr}')


def exp_root_alias(length):
    """The install root spelled LENGTH characters (the experiment override), its junction (and subst) made."""
    if length not in _exp_aliases:
        os.makedirs(WORK, exist_ok=True)
        drive = exp_drive()
        spelling, sub, name = exp_root_plan(length, _short_path(WORK), drive)
        folder = WORK if sub is None else os.path.join(WORK, sub)
        os.makedirs(folder, exist_ok=True)
        _ensure_junction(os.path.join(folder, name), VC6_ROOT)
        if sub is not None:
            want = os.path.normcase(os.path.abspath(folder))
            have = _subst_target(drive)
            if have is None:
                subprocess.run(['subst', drive + ':', folder], capture_output=True)
            elif os.path.normcase(os.path.abspath(have)) != want:
                raise SystemExit(f'vc6: {drive}: is substed to {have}, not {folder}; set {EXP_DRIVE_ENV}')
            if not os.path.isdir(spelling + '\\VC98'):
                raise SystemExit(f'vc6: {spelling} does not reach {VC6_ROOT}')
        if len(spelling) != length:
            raise SystemExit(f'vc6: {spelling} is not {length} characters')
        _exp_aliases[length] = spelling
    return _exp_aliases[length]


def _subst_target(drive):
    p = subprocess.run(['subst'], capture_output=True, text=True, encoding='latin1')
    for line in p.stdout.splitlines():
        if line.upper().startswith(drive + ':\\:'):
            return line.split('=>', 1)[1].strip()
    return None


def exp_cleanup():
    """Remove the experiment's junctions (WORK\\x*, WORK\\exp_drive) and its subst; vc_root_alias()'s stay."""
    drive = exp_drive()
    folder = os.path.join(WORK, EXP_DRIVE_DIR)
    have = _subst_target(drive)
    if have and os.path.normcase(os.path.abspath(have)) == os.path.normcase(os.path.abspath(folder)):
        subprocess.run(['subst', drive + ':', '/D'], capture_output=True)
    for d in (WORK, folder):
        if os.path.isdir(d):
            for n in os.listdir(d):
                if n.startswith('x') and _is_junction(os.path.join(d, n)):
                    subprocess.run(['cmd', '/c', 'rmdir', os.path.join(d, n)], capture_output=True)
    if os.path.isdir(folder) and not os.listdir(folder):
        os.rmdir(folder)


def _is_junction(path):
    try:
        return bool(os.readlink(path))
    except OSError:
        return False


SOURCE_EXT = ('.c', '.cpp', '.h', '.hpp', '.inl', '.inc', '.asm', '.def', '.rc', '.tlh', '.tli', '.dsp', '.dsw')

# The flags the client's libraries were built with: Renegade's release configuration (static CRT,
# no /GX, no /G6). Proven by byte matching (docs/library-matching.md 3.5). Override with --flags.
DEFAULT_FLAGS = '/nologo /c /MT /W3 /O2 /Ob2'
DEFAULT_DEFINES = ['WIN32', '_WINDOWS', 'WIN32_LEAN_AND_MEAN', 'WINVER=0x400', 'NDEBUG']

BS = chr(92)


def ssh_args():
    # Keepalives: a connection dropped under a running command (seen on a VM's first minute after a cold boot)
    # otherwise leaves ssh waiting forever; with them it fails after about a minute of silence.
    return ['-i', KEY, '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=10',
            '-o', 'ServerAliveInterval=15', '-o', 'ServerAliveCountMax=4']


def ssh(command, check=True):
    args = command if LOCAL else ['ssh'] + ssh_args() + [current_host(), command]
    p = subprocess.run(args, capture_output=True, text=True, encoding='latin1')
    if check and p.returncode != 0:
        sys.stderr.write(p.stdout + p.stderr)
        raise SystemExit(f'ssh failed ({p.returncode}): {command[:120]}')
    return p


def scp(src, dst):
    if LOCAL:
        import shutil
        if os.path.normcase(os.path.abspath(src)) != os.path.normcase(os.path.abspath(dst)):
            os.makedirs(os.path.dirname(os.path.abspath(dst)), exist_ok=True)
            shutil.copy(src, dst)
        return
    p = subprocess.run(['scp', '-q'] + ssh_args() + [src, dst], capture_output=True, text=True)
    if p.returncode != 0:
        raise SystemExit(f'scp failed: {p.stderr.strip()}')


def remote(path):
    """scp target for a Windows path in the VM (local mode: the path itself)."""
    if LOCAL:
        return path
    return f"{current_host()}:{path.replace(BS, '/')}"


def _temp_dir():
    return os.environ.get('TEMP') or os.environ.get('TMPDIR') or ('/tmp' if sys.platform != 'win32' else '.')


def send_temp(name, data, dst):
    """Send data (bytes) to dst in the VM through a temporary file `name`, which never outlives the copy: the sync
    tars left in %TEMP% had grown to 104 GB in a week (2026-12-06)."""
    local = os.path.join(_temp_dir(), name)
    try:
        with open(local, 'wb') as f:
            f.write(data)
        scp(local, remote(dst))
    finally:
        try:
            os.remove(local)
        except OSError:
            pass


def under_root(path):
    if isinstance(path, str) and (path.startswith('C:\\') or path.startswith('c:\\')):
        norm = path.replace('/', BS)
        root_prefix = ROOT + BS
        if norm.lower().startswith(root_prefix.lower()):
            rel = norm[len(root_prefix):]
            return norm, rel
        return path, path
    full = os.path.abspath(path)
    if sys.platform == 'win32' and os.path.normcase(full).startswith(os.path.normcase(ROOT)):
        rel = os.path.relpath(full, ROOT)
        if rel.startswith('..'):
            raise SystemExit(f'{path} is not under {ROOT}')
        return full, rel
    rel_repo = os.path.relpath(full, REPO)
    if rel_repo.startswith('..'):
        parent = os.path.dirname(REPO)
        rel_parent = os.path.relpath(full, parent)
        if rel_parent.startswith('..'):
            raise SystemExit(f'{path} is not under {REPO}')
        rel = rel_parent
    else:
        rel = os.path.join(os.path.basename(REPO), rel_repo)
    return full, rel


def vm_path(path_or_rel):
    """Map a local path or relative path to its mirrored path inside the build VM."""
    if isinstance(path_or_rel, tuple):
        _, rel = path_or_rel
    elif os.path.isabs(path_or_rel):
        _, rel = under_root(path_or_rel)
    else:
        rel = path_or_rel
    return ROOT + BS + rel.replace('/', BS)


# The tree's name to cl (run 2027-01-01). c1xx orders some symbols of an object by heap addresses that move with the
# length of the paths it is given (the /I list, the sources), not with their text: the same commit compiled in
# .work\wt\<name> and in C:\EnBDevelopment\EnB gave 39 of ww3d2's 108 objects and 83 of app's 769 in another symbol order,
# and the client's straw/xstraw order only in the latter. So a tree that is not ROOT\EnB is named to cl through the
# junction TREE_ALIAS, exactly as long as ROOT\EnB: one commit, one set of objects, wherever its tree stands.
TREE_MAIN = ROOT + BS + 'EnB'
TREE_ALIAS = ROOT + BS + 'Ewt'


def _tree():
    """This tree's path as cl would be given it, or None when it is TREE_MAIN itself (named as it is)."""
    tree = vm_path(REPO).rstrip('.\\/')
    return None if tree.lower() == TREE_MAIN.lower() else tree


def tree_named(text):
    """TEXT (a cl command or response file) with this tree's paths spelled through TREE_ALIAS."""
    tree = _tree()
    return text if tree is None else re.sub(re.escape(tree) + r'(?=[\\/"])', lambda m: TREE_ALIAS, text, flags=re.I)


def tree_real(text):
    """The reverse, for cl's messages: TREE_ALIAS's paths as this tree's own."""
    tree = _tree()
    return text if tree is None else re.sub(re.escape(TREE_ALIAS) + r'(?=[\\/])', lambda m: tree, text, flags=re.I)


def _tree_junction():
    """Make TREE_ALIAS reach this tree: batch lines for a VM (made again each time, as _alias_setup's junction), or the
    junction itself on this machine (local mode: parallel compiles share it, so only when it points elsewhere)."""
    tree = _tree()
    if tree is None:
        return []
    if LOCAL:
        with _alias_guard:
            _local_junction(TREE_ALIAS, tree)
        return []
    return [f'if exist "{TREE_ALIAS}" rmdir "{TREE_ALIAS}"', f'mklink /J "{TREE_ALIAS}" "{tree}" >nul']


VM_LOCK_WAIT = int(os.environ.get('ENB_VM_LOCK_WAIT', '3600'))  # seconds a compile waits for its VM


def _vm_lock_dir():
    return os.path.join(os.environ.get('TEMP', '.'), 'enb_vc6_vmlocks')


class vm_lock:
    """Hold the VM this thread works with for a sync or a compile (TL2, 2026-11-30): two processes on one VM
    collide on its sync.tar, the e:\\build\\beta\\G alias junction (H7) and subst. A leased VM is one process's,
    so this never waits then; it does when a run without a lease (vc6_hosts.json's VMs) meets a leased one, or a
    lease is shared by hand. An OS byte-range lock on %TEMP%\\enb_vc6_vmlocks\\<ip>.lock (%TEMP% is the sync
    cache's scope too): released by the OS when the process dies, so never stale. Re-entrant per thread and host;
    a second thread of the same process on the same VM waits like another process. Local mode: the lock is
    'local.lock', one for the machine (on the workstation every tree's job shares one subst E: and one WORK)."""
    _held = threading.local()
    _mutexes = {}               # host -> threading.Lock: threads of one process (POSIX locks are per process)
    _mutexes_guard = threading.Lock()
    OFFSET = 1 << 20            # the locked byte, past the holder line others read

    @classmethod
    def _mutex(cls, host):
        with cls._mutexes_guard:
            return cls._mutexes.setdefault(host, threading.Lock())

    def __init__(self, host=None):
        self.host = host
        self.f = None

    _local_guard = threading.Lock()
    _local_count = 0
    _local_f = None

    def _enter_local(self):
        """Local mode: one lock for the machine, shared by every thread of this process (its parallel compiles,
        D311), taken from other processes (other trees' jobs) when the first thread enters."""
        cls = vm_lock
        self.host = 'local'
        with cls._local_guard:
            if cls._local_count == 0:
                d = _vm_lock_dir()
                os.makedirs(d, exist_ok=True)
                path = os.path.join(d, 'local.lock')
                f = open(path, 'a+b')
                t0, said = time.time(), False
                while not _try_lock(f, self.OFFSET):
                    if not said:
                        try:
                            with open(path, 'rb') as r:
                                who = r.read(500).decode('latin1', 'replace').strip()
                        except OSError:
                            who = '?'
                        print(f'vc6: this machine (local mode: subst E: and WORK) in use by another process ({who}); '
                              f'waiting', flush=True)
                        said = True
                    if time.time() - t0 > VM_LOCK_WAIT:
                        f.close()
                        raise SystemExit(f'vc6: this machine still in use after {VM_LOCK_WAIT} s ({path})')
                    time.sleep(0.5)
                try:
                    f.seek(0)
                    f.truncate()
                    f.write(f'pid {os.getpid()} since {time.strftime("%H:%M:%S")} in {REPO}: '
                            f'{" ".join(sys.argv)[:200]}'.encode('latin1', 'replace'))
                    f.flush()
                except OSError:
                    pass
                cls._local_f = f
            cls._local_count += 1
        return self

    def _exit_local(self):
        cls = vm_lock
        with cls._local_guard:
            cls._local_count -= 1
            if cls._local_count == 0 and cls._local_f:
                _unlock(cls._local_f, self.OFFSET)
                cls._local_f.close()
                cls._local_f = None
        return False

    def __enter__(self):
        if LOCAL:
            return self._enter_local()
        self.host = self.host or current_host()
        held = self._held.__dict__.setdefault('hosts', {})
        if held.get(self.host):
            held[self.host] += 1
            return self
        # Another thread of this process first: fcntl locks are per process on POSIX (a second thread would get
        # the byte at once, and its close of the file would drop the holder's lock); msvcrt's are per handle.
        t0 = time.time()
        mutex = self._mutex(self.host)
        if not mutex.acquire(blocking=False):
            print(f'vc6: VM {self.host} in use by another thread of this process; waiting', flush=True)
            if not mutex.acquire(timeout=VM_LOCK_WAIT):
                raise SystemExit(f'vc6: VM {self.host} still in use by another thread after {VM_LOCK_WAIT} s')
        d = _vm_lock_dir()
        os.makedirs(d, exist_ok=True)
        path = os.path.join(d, self.host.split('@')[-1] + '.lock')
        f = open(path, 'a+b')
        said = False
        while not _try_lock(f, self.OFFSET):
            if not said:
                try:
                    with open(path, 'rb') as r:
                        who = r.read(500).decode('latin1', 'replace').strip()
                except OSError:
                    who = '?'
                what = 'this machine (local mode: subst E: and WORK)' if self.host == 'local' else f'VM {self.host}'
                print(f'vc6: {what} in use by another process ({who}); waiting', flush=True)
                said = True
            if time.time() - t0 > VM_LOCK_WAIT:
                f.close()
                mutex.release()
                raise SystemExit(f'vc6: VM {self.host} still in use after {VM_LOCK_WAIT} s ({path})')
            time.sleep(0.5)
        try:
            f.seek(0)
            f.truncate()
            f.write(f'pid {os.getpid()} since {time.strftime("%H:%M:%S")} in {REPO}: {" ".join(sys.argv)[:200]}'.encode(
                'latin1', 'replace'))
            f.flush()
        except OSError:
            pass
        self.f = f
        held[self.host] = 1
        return self

    def __exit__(self, *exc):
        if LOCAL:
            return self._exit_local()
        held = self._held.__dict__.setdefault('hosts', {})
        held[self.host] -= 1
        if held[self.host] == 0:
            del held[self.host]
            if self.f:
                _unlock(self.f, self.OFFSET)
                self.f.close()
            self._mutex(self.host).release()
        return False


def _try_lock(f, offset):
    try:
        if os.name == 'nt':
            import msvcrt
            f.seek(offset)
            msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
        else:
            import fcntl
            fcntl.lockf(f, fcntl.LOCK_EX | fcntl.LOCK_NB, 1, offset)
        return True
    except OSError:
        return False


def _unlock(f, offset):
    try:
        if os.name == 'nt':
            import msvcrt
            f.seek(offset)
            msvcrt.locking(f.fileno(), msvcrt.LK_UNLCK, 1)
        else:
            import fcntl
            fcntl.lockf(f, fcntl.LOCK_UN, 1, offset)
    except OSError:
        pass


def sync_cache_path():
    return os.path.join(_temp_dir(), 'enb_vc6_synccache_' + current_host().split('@')[-1] + '.json')


def sync(dirs):
    """Send the source files of each directory (not recursive) to the VM.

    Only files changed since the last sync are sent (a local cache of size and mtime per file),
    and files deleted locally are deleted in the VM too. Delete the cache file to force a full
    sync (for example after reverting the VM to a checkpoint). Under the VM's lock (vm_lock).
    """
    if LOCAL:
        return 0
    with vm_lock():
        return _sync(dirs)


def _sync(dirs):
    try:
        cache = json.load(open(sync_cache_path()))
    except (OSError, ValueError):
        cache = {}
    buf = io.BytesIO()
    count = 0
    removed = []
    with tarfile.open(fileobj=buf, mode='w') as tar:
        for d in sorted(set(dirs)):
            if not os.path.isdir(d):
                continue
            full, rel = under_root(d)
            present = set()
            for f in os.listdir(full):
                p = os.path.join(full, f)
                if os.path.isfile(p) and f.lower().endswith(SOURCE_EXT):
                    key = os.path.join(rel, f).replace(BS, '/')
                    present.add(key)
                    st = os.stat(p)
                    stamp = [st.st_size, st.st_mtime_ns]
                    if cache.get(key) != stamp:
                        tar.add(p, arcname=key)
                        cache[key] = stamp
                        count += 1
            prefix = rel.replace(BS, '/') + '/'
            present_low = {k.lower() for k in present}
            for key in [k for k in cache if k.startswith(prefix) and '/' not in k[len(prefix):]]:
                if key not in present:
                    if key.lower() in present_low:
                        del cache[key]   # renamed by case only: the VM's file is the new one
                        continue
                    removed.append(key)
                    del cache[key]
    ensure_work()
    if count:
        send_temp(f'enb_vc6_sync_{_tag()}.tar', buf.getvalue(), WORK + r'\sync.tar')
        ssh(f'cmd /c tar -xf "{WORK}\\sync.tar" -C "{ROOT}" && del "{WORK}\\sync.tar"')
    for i in range(0, len(removed), 40):
        files = ' '.join('"' + ROOT + BS + k.replace('/', BS) + '"' for k in removed[i:i + 40])
        ssh(f'cmd /c del /q {files} 2>nul', check=False)
    tmp = sync_cache_path() + f'.{os.getpid()}_{threading.get_ident()}.tmp'
    with open(tmp, 'w', newline='\n') as f:
        json.dump(cache, f)
    os.replace(tmp, sync_cache_path())      # a reader never sees half a cache
    return count


_work_ready = set()


def ensure_work():
    if current_host() not in _work_ready:
        ssh(f'cmd /c if not exist "{WORK}" mkdir "{WORK}"')
        _work_ready.add(current_host())


def run_bat(lines):
    """Run batch lines in the VM after VCVARS32; returns the CompletedProcess."""
    ensure_work()
    name = f'run_{_tag()}.bat'
    # its own temp folder on the workstation: cl names its intermediate files by process id only, and two compilers
    # at once in %TEMP% took each other's (run 2027-01-01: 36 app files without an object, 8 objects damaged silently).
    # Always 33 characters, as the workstation's own %TEMP%: cl's symbol order moves with this path's length too
    # (21 of 1,062 objects with a longer one)
    tmp = f'{WORK}\\t{zlib.crc32(f"{os.getpid()}_{_tag()}".encode()):09x}' if LOCAL else None
    own = [f'set TMP={tmp}', f'set TEMP={tmp}'] if LOCAL else []
    if LOCAL:
        os.makedirs(tmp, exist_ok=True)
    bat = '@echo off\r\n' + '\r\n'.join(vc_env_lines() + own + _tree_junction() + list(lines)) + '\r\n'
    send_temp('enb_vc6_' + name, bat.encode(locale.getpreferredencoding(False)), WORK + '\\' + name)
    p = ssh(f'cmd /c "{WORK}\\{name}"', check=False)
    if LOCAL:       # one per thread id: on the workstation they piled up in WORK by the hundred (D311)
        try:
            os.remove(WORK + '\\' + name)
        except OSError:
            pass
        shutil.rmtree(tmp, ignore_errors=True)
    return p


def compile_sources(sources, includes=(), defines=None, flags=DEFAULT_FLAGS, out='.', extra_sync=(),
                    source_alias=None):
    """Compile sources in the VM; objects land in `out`. Returns (returncode, compiler output).

    source_alias=(local_dir, alias): name the sources under local_dir to cl as alias\\... instead,
    so __FILE__ is the alias path (E&B's app: `e:\\build\\beta\\G` for the repository root, the
    client's __FILE__ strings). See _alias_setup."""
    with vm_lock():
        return _compile_sources(sources, includes, defines, flags, out, extra_sync, source_alias)


def _compile_sources(sources, includes, defines, flags, out, extra_sync, source_alias):
    defines = DEFAULT_DEFINES if defines is None else defines
    srcs = [under_root(s) for s in sources]
    incs = [under_root(i) for i in includes]
    # extra_sync: directories reached only through relative #include paths (not on the -I list)
    dirs = [os.path.dirname(f) for f, _ in srcs] + [f for f, _ in incs] + [under_root(d)[0] for d in extra_sync]
    sync(dirs)
    setup = []
    vm_srcs = [(vm_path(rel), rel) for _, rel in srcs]
    vm_incs = [(vm_path(rel), rel) for _, rel in incs]
    if source_alias:
        setup, vm_srcs = _alias_setup(vm_srcs, *source_alias)
        vm_incs = [(f, f) for f in alias_front_includes(source_alias[0])] + vm_incs \
            + [(f, f) for f in alias_includes(source_alias[0])]
    rc, text = _compile(vm_srcs, vm_incs, defines, flags, out, setup)
    if 'C1083' in text and _missing_local_file(text):
        # A file the VM should have is missing (the VM's copy and the sync cache disagree):
        # forget the cache and send everything again, once.
        reset_sync_cache()
        sync(dirs)
        rc, text = _compile(vm_srcs, vm_incs, defines, flags, out, setup)
    return rc, text


def _alias_setup(srcs, local_dir, alias):
    """Batch lines that make `alias` (drive:\\dir...) reach local_dir in the VM, and the sources
    renamed under it. VC6's __FILE__ is the source path exactly as cl was given it (case kept), so
    a source named e:\\build\\beta\\G\\app\\x.cpp gets that string. The VM has only C:, so the
    drive is a subst of WORK\\alias_<drive>, under which a directory junction (mklink /J, no admin
    rights needed) stands for the rest of the alias. Idempotent: every compile repeats it (a subst
    may not outlive the SSH session), the junction made again each time: a run from a git worktree
    points it at the worktree and the VM keeps it for the next lease (2026-10-27, H7: a main-tree
    verify on enb-vc6-02 compiled H6's worktree)."""
    local_dir = os.path.abspath(local_dir)
    drive, rest = alias[:2], alias[2:].strip(BS)
    base = f'{WORK}\\alias_{drive[0].lower()}'
    link = base + BS + rest
    vm_local_dir = vm_path(local_dir).rstrip('.\\/')
    setup = [f'if not exist "{base}" mkdir "{base}"',
             f'if not exist "{os.path.dirname(link)}" mkdir "{os.path.dirname(link)}"',
             f'if exist "{link}" rmdir "{link}"',   # a worktree's run leaves the junction pointing at it
             f'mklink /J "{link}" "{vm_local_dir}" >nul',
             f'if not exist {drive}\\{rest}\\ subst {drive.upper()} "{base}"',
             f'if not exist "{alias}\\{ALIAS_PROJECT}\\" mkdir "{alias}\\{ALIAS_PROJECT}"',   # an overlay (trybatch)
             f'cd /d "{alias}\\{ALIAS_PROJECT}"']   # the relative /I folders (alias_includes) start here
    if LOCAL:
        # the machine's compiles run in parallel (D311): a bat's rmdir / mklink would pull the junction from under
        # another thread's cl. Made here when it points elsewhere (another tree's job held the machine before).
        _local_alias(base, link, vm_local_dir, drive, rest)
        setup = setup[-2:]
    renamed = []
    # local_dir's name relative to the VM's root, made the way the sources' names are (under_root): a git
    # worktree is ROOT\EnB\.work\wt\X, not ROOT\X (32945ab6e's basename(REPO) left every worktree compile
    # unaliased: __FILE__ the worktree's path, other string literals, other code; R0a, 2026-12-03)
    prefix_rel = os.path.normpath(under_root(local_dir)[1]).replace('/', BS)
    spelling = source_spellings()
    for vm_f, rel in srcs:
        rel_norm = rel.replace('/', BS)
        if rel_norm == prefix_rel or rel_norm.startswith(prefix_rel + BS):
            r = rel_norm[len(prefix_rel):].strip(BS)
            name = alias + (BS + r if r else '')
            renamed.append((spelled(name, spelling), rel))
        else:
            renamed.append((vm_f, rel))
    return setup, renamed


_alias_guard = threading.Lock()


def _local_junction(link, target):
    """LINK a directory junction to TARGET on this machine, made again when it points elsewhere (under _alias_guard)."""
    os.makedirs(os.path.dirname(link), exist_ok=True)
    try:
        cur = os.readlink(link).replace('\\\\?\\', '')
    except OSError:
        cur = None
    if cur is None or os.path.normcase(os.path.abspath(cur)) != os.path.normcase(os.path.abspath(target)):
        if cur is not None or os.path.lexists(link):
            subprocess.run(['cmd', '/c', 'rmdir', link], capture_output=True)
        p = subprocess.run(['cmd', '/c', 'mklink', '/J', link, target], capture_output=True, text=True)
        if p.returncode:
            raise SystemExit(f'vc6: mklink /J {link} {target} failed: {p.stdout}{p.stderr}')


def _local_alias(base, link, target, drive, rest):
    """_alias_setup's junction and subst on this machine (local mode), under a thread lock."""
    with _alias_guard:
        _local_junction(link, target)
        if not os.path.exists(drive + '\\'):
            p = subprocess.run(['subst', drive.upper(), base], capture_output=True, text=True)
        if not os.path.isdir(f'{drive}\\{rest}\\'):
            raise SystemExit(f'vc6: {drive}\\{rest} does not reach {target} (is {drive} a drive of this machine, or '
                             f'substed elsewhere? the alias needs it free or `subst {drive.upper()} {base}`)')


_SPELLINGS = None
# The client project's folder and its relative include folders (D283; IMD 2026-12-09): cl runs in
# e:\build\beta\G\app\Client and searches "." and ".." after the tree's own /I list, so a header the source
# names by a path that does not resolve from its own folder takes the client's string: `.\../packets/pk.h`
# (tsk_login's orphan literal 0xB9BC40, "../packets/pk.h" written in client\tasks) and `..\packets/pk.h`
# (ui_avatar_cust's 0xB7AA54, "packets/pk.h"). Last on the list, they find nothing the earlier folders find.
ALIAS_PROJECT = r'app\client'
ALIAS_REL_INCLUDES = ('.', '..')
# In front of the tree's list (D283; IMC 2026-12-09): the client's only ref_ptr.h string is `..\..\wwlib\ref_ptr.h`
# 0xB78758 and its .data holds no absolute wwlib file string, so the project named wwlib relative to its own
# folder and a header written "ref_ptr.h" was found there before any absolute folder. The folder is the tree's
# own wwlib (second on the tree's list, after wwdebug, which shares no file name with it): the search order is
# unchanged, only the spelling of the wwlib headers' `__FILE__` in the app's objects.
#
# The client's Packets folder by its full name, before wwlib (IM5 2026-12-10): app\Packets\gameedit has no pk.h
# string of its own in the client, so its "pk.h" is `e:\build\beta\G\app\Packets\pk.h` (0xBB1DC8), not wwlib's
# (the public-key pk.h) and not a `gameedit\..\pk.h`. "." goes first so that tsk_login's "../packets/pk.h" still
# resolves from the project folder (`.\../packets/pk.h` 0xB9BC40), not from the Packets folder.
ALIAS_PACKETS = r'e:\build\beta\G\app\Packets'
ALIAS_FRONT_INCLUDES = ('.', ALIAS_PACKETS, r'..\..\wwlib')


def alias_include_dirs(root):
    """The local folders ALIAS_REL_INCLUDES stand for in the tree ROOT (ROOT\\app\\client, ROOT\\app): dsp.py's
    IDE projects name them absolute (the IDE runs cl in each .dsp's own folder; dsp.inc_path)."""
    return [os.path.normpath(os.path.join(root, ALIAS_PROJECT, f)) for f in ALIAS_REL_INCLUDES]


def alias_front_include_dirs(root):
    """The local folders ALIAS_FRONT_INCLUDES stand for in the tree ROOT (ROOT\\wwlib): dsp.py's IDE projects
    name them absolute, in front of the tree's list."""
    return [os.path.normpath(os.path.join(root, r'app\packets') if f == ALIAS_PACKETS
                             else os.path.join(root, ALIAS_PROJECT, f)) for f in ALIAS_FRONT_INCLUDES]


def alias_front_includes(local_dir):
    """The /I entries that precede the tree's list in a compile under _alias_setup: the relative folders
    ALIAS_FRONT_INCLUDES, from the cd into LOCAL_DIR's project folder. LOCAL_DIR not the repository (trybatch's
    overlay) adds the tree's own folders after them, as alias_includes does: a header the overlay holds is found
    first, any other in the tree. Every compile path that takes alias_includes takes this list too."""
    out = list(ALIAS_FRONT_INCLUDES)
    if os.path.normcase(os.path.abspath(local_dir)) != os.path.normcase(os.path.abspath(REPO)):
        out += [vm_path(d) for d in alias_front_include_dirs(REPO)]
    return out


def alias_includes(local_dir):
    """The /I entries that follow the tree's list in a compile under _alias_setup (source_alias=(LOCAL_DIR, ..)):
    the relative folders, from the cd into LOCAL_DIR's project folder. LOCAL_DIR not the repository (trybatch's
    overlay, which holds only the edited files) adds the tree's own folders after them, so a header the overlay
    lacks (`shared/auxdata/auxdata.h`) is found in the tree; one it holds is found first. Every compile path
    takes its list here: _compile_sources (verify, trybatch, lab, tryv2, flagsweep), build.py, keyshift.py."""
    out = list(ALIAS_REL_INCLUDES)
    if os.path.normcase(os.path.abspath(local_dir)) != os.path.normcase(os.path.abspath(REPO)):
        out += [vm_path(d) for d in alias_include_dirs(REPO)]
    return out


def source_spellings():
    """{lower-case alias path: client.exe's spelling} for the .cpp files whose `__FILE__` the client holds
    (docs/data/source-paths.txt): the source is named to cl with the client's case (`app\\Client\\ui_analyze.cpp`
    beside `app\\client\\viewbttn.cpp`), so its `__FILE__` and the headers it reaches by a relative name carry it
    (D283; IMD 2026-12-09). The file system ignores the case, so the alias junction still reaches the file."""
    global _SPELLINGS
    if _SPELLINGS is None:
        _SPELLINGS = {}
        path = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'docs', 'data',
                            'source-paths.txt')   # this tree's list (REPO may name another tree)
        if os.path.exists(path):
            for line in open(path, encoding='latin1'):
                s = line.strip()
                if s.lower().startswith('e:' + BS) and s.lower().endswith('.cpp') and '/' not in s:
                    _SPELLINGS.setdefault(s.lower(), s)
    return _SPELLINGS


def spelled(name, spelling):
    """NAME (an alias path) as the client spells it: its own string, else the spelling most of the folder's
    strings have (app\\Client\\item: 13 of 13, and the header literal `Client\\item\\../../packets/pk.h`
    0xB77DF4 of an item object with no string of its own; app\\Client 257 of 296, app\\Packets 13 of 20, the
    literals' order: the first lower-case `client\\../packets/pk.h` is viewbttn's 0xB91D8C, so no object before
    it with pk.h is lower case, and `Packets\\pk.h` opens the packets run 0xBB1DC8 before pk.obj's
    `packets\\pk.h` 0xBB2E9C), else as it is."""
    if name.lower() in spelling:
        return spelling[name.lower()]
    folder, base = name.rsplit(BS, 1)
    counts = {}
    for k, v in spelling.items():
        if k.rsplit(BS, 1)[0] == folder.lower():
            f = v.rsplit(BS, 1)[0]
            counts[f] = counts.get(f, 0) + 1
    if not counts:
        return name
    return max(sorted(counts), key=lambda f: counts[f]) + BS + base


def reset_sync_cache():
    try:
        os.remove(sync_cache_path())
    except OSError:
        pass


def _missing_local_file(text):
    """True if a C1083 error names a file that exists on this side under ROOT or REPO."""
    import re
    for m in re.finditer(r"Cannot open (?:include|source) file: '([^']+)'", text):
        name = m.group(1)
        if os.path.isabs(name) and os.path.exists(name):
            return True
        if os.path.exists(os.path.join(REPO, name)):
            return True
        if not os.path.isabs(name):
            return True   # relative names: can't tell cheaply, assume the VM is out of date
    return False


def pch_options(flags, folder):
    """The /Fp option of a cl line whose flags hold /YX (libdefs.LIB_FLAGS: wwshade), else none: the automatic
    precompiled header goes into FOLDER, the run's own folder in the VM (without /Fp it is vc60.pch in the current
    folder, which two runs would share). One cl for a library's files: each file replaces the header when its leading
    includes differ, as in an MSDEV batch."""
    return [f'/Fp"{folder}\\auto.pch"'] if '/YX' in flags.split() else []


def _compile(srcs, incs, defines, flags, out, setup=()):
    # the thread is in the stamp: two threads compiling on one VM in the same millisecond shared
    # one object directory and tar (flagsweep.py's parallel jobs got each other's objects)
    stamp = time.strftime('%Y%m%d%H%M%S') + f'_{os.getpid()}_{threading.get_ident()}_{int(time.time() * 1000) % 1000}'
    objdir = f'{WORK}\\obj_{stamp}'
    cmd = [flags] + [f'/I "{f}"' for f, _ in incs] + [f'/D "{d}"' for d in defines]
    cmd += pch_options(flags, objdir) + [f'/Fo"{objdir}\\\\"'] + [f'"{f}"' for f, _ in srcs]
    cmd = [tree_named(c) for c in cmd]
    cl = 'cl ' + ' '.join(cmd)
    if len(cl) > 8000:
        # past cmd.exe's 8191-character line and CreateProcess's 32767 (app's 664 sources made 32786:
        # "The system cannot execute the specified program", no objects, 0 pairs): a response file
        rsp = f'cl_{stamp}.rsp'
        ensure_work()
        send_temp('enb_vc6_' + rsp, ('\r\n'.join(cmd) + '\r\n').encode(locale.getpreferredencoding(False)),
                  WORK + '\\' + rsp)
        cl = f'cl @"{WORK}\\{rsp}"'
    p = run_bat(list(setup) + [f'mkdir "{objdir}"', cl,
                 f'cd /d "{objdir}" && tar -cf ..\\obj_{stamp}.tar *.obj 2>nul'])
    os.makedirs(out, exist_ok=True)
    local = os.path.join(out, 'objs.tar')
    try:
        scp(remote(f'{WORK}\\obj_{stamp}.tar'), local)
        with tarfile.open(local) as tar:
            tar.extractall(out)
        os.remove(local)
    except SystemExit:
        pass  # nothing compiled
    ssh(f'cmd /c rmdir /s /q "{objdir}" & del "{WORK}\\obj_{stamp}.tar"', check=False)
    return p.returncode, tree_real(p.stdout + p.stderr)


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    c = sub.add_parser('compile')
    c.add_argument('sources', nargs='+')
    c.add_argument('-I', dest='includes', action='append', default=[])
    c.add_argument('-D', dest='defines', action='append')
    c.add_argument('--flags', default=DEFAULT_FLAGS)
    c.add_argument('--out', required=True)
    c.add_argument('--sync', action='append', default=[],
                   help='extra directory to copy (reached by a relative #include)')
    r = sub.add_parser('run')
    r.add_argument('command')
    sub.add_parser('check')
    sub.add_parser('discover')
    sub.add_parser('exp-cleanup')
    a = ap.parse_args()
    if a.cmd == 'compile':
        rc, text = compile_sources(a.sources, a.includes, a.defines, a.flags, a.out, a.sync)
        print(text)
        sys.exit(rc)
    if a.cmd == 'run':
        p = run_bat([a.command])
        print(p.stdout + p.stderr)
        sys.exit(p.returncode)
    if a.cmd == 'check':
        for h in hosts():
            use_host(h)
            p = run_bat(['cl 2>&1 | findstr /i version', 'link 2>&1 | findstr /i version'])
            print(h, ' | '.join(l.strip() for l in (p.stdout + p.stderr).splitlines() if l.strip()))
    if a.cmd == 'exp-cleanup':
        exp_cleanup()
        return
    if a.cmd == 'discover':
        discover()


def vm_addresses():
    """IPv4 addresses reported for the running VMs (Hyper-V or Parallels Desktop)."""
    if sys.platform != 'win32':
        import re
        try:
            p = subprocess.run(['prlctl', 'list', '-i'], capture_output=True, text=True)
            ips = []
            for line in p.stdout.splitlines():
                if 'IP Addresses:' in line:
                    part = line.split('IP Addresses:')[1].strip()
                    for addr in part.split(','):
                        addr = addr.strip()
                        if re.match(r'^[0-9.]+$', addr):
                            ips.append(addr)
            return ips
        except Exception:
            return []
    ps = ("Get-VM | Where-Object State -eq 'Running' | Get-VMNetworkAdapter | "
          "ForEach-Object { $_.IPAddresses } | Where-Object { $_ -match '^[0-9.]+$' }")
    p = subprocess.run(['powershell', '-NoProfile', '-NonInteractive', '-Command', ps],
                       capture_output=True, text=True)
    return [l.strip() for l in p.stdout.splitlines() if l.strip()]


def discover(network=None):
    """Find the build VMs: SSH that accepts our key and has VC6, at the addresses Hyper-V reports
    for the running VMs (or every address of `network`, e.g. 192.168.192.0/20, when given)."""
    import concurrent.futures as cf
    import ipaddress
    import socket

    def probe(ip):
        s = socket.socket()
        s.settimeout(0.5)
        try:
            s.connect((str(ip), 22))
            return str(ip)
        except OSError:
            return None
        finally:
            s.close()
    with cf.ThreadPoolExecutor(512) as ex:
        cands = ipaddress.ip_network(network).hosts() if network else vm_addresses()
        found = [r for r in ex.map(probe, cands) if r]
    good = []
    for ip in found:
        p = subprocess.run(['ssh'] + ssh_args() + ['-o', 'StrictHostKeyChecking=accept-new', f'{USER}@{ip}',
                           f'cmd /c if exist "{VCVARS}" echo vc6'], capture_output=True, text=True)
        if 'vc6' in p.stdout:
            good.append(f'{USER}@{ip}')
    os.makedirs(os.path.dirname(HOSTS_FILE), exist_ok=True)
    json.dump(good, open(HOSTS_FILE, 'w', newline='\n'), indent=1)
    print(f'{len(good)} build VMs: {", ".join(good)} -> {HOSTS_FILE}')


if __name__ == '__main__':
    main()
