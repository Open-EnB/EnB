"""Builds the tree's libraries into .lib files with VC6 (L1, docs/milestones.md 3).

    python tools/vc6/build.py [--pool K] [--lib X]... [--out DIR] [--allow-dirty] [--incremental] [--no-unresolved]
    python tools/vc6/build.py unresolved [--out DIR] [--report FILE]
    python tools/vc6/build.py link [--program vidtest|client] [--pool K] [--out DIR]

`build` (the default command) compiles every committed source file of each library (git
ls-files; NOT_LINKED files stay out), not only the ones that match, with the flags, defines,
include paths and __FILE__ alias that `importer.py verify` uses (LIB_FLAGS, APP_LIBS,
tree_includes, imported from importer.py), then runs LIB in the VM. Per library, DIR/<lib>/
(default build/, git-ignored) receives <lib>.lib, obj/*.obj, cl.log (the compiler output),
symbols.txt (`dumpbin /symbols` over the objects), members.txt (`lib /list`) and summary.json
(files compiled, files without an object and their first error, warning count, .lib size,
member count). It also saves the public symbols of the system libraries the link step will use
(DIR/_sys/*.txt, `dumpbin /linkermember:1`); the DirectX 8 SDK's libraries are copied to the VM
for that, since the VM has only VC98's.

--incremental (workstation mode only; also ENB_VC6_INCREMENTAL=1): incbuild.py's rebuild of only the sources
changed since the stamp DIR/<lib>/incremental.json, or the full build when a header or a setting changed.

Like verify, it compiles the working tree's files, so it refuses to run while a library has
uncommitted changes (`git status`), unless --allow-dirty. It never assembles anything.

`unresolved` reads DIR and lists the external symbols the objects reference that none of the
libraries and none of the system libraries define, grouped by library and by likely cause.

`link` (L2) compiles a program (PROGRAMS: programs/<name>/*.cpp) and the stubs (stubs/*.cpp,
into stubs.lib, D44) in the VM and links them against DIR/<lib>/<lib>.lib, DIR/mss32/mss32.lib
(tools/vc6/mkmss32.py, D51) and the system libraries (LINK_SYS: the CRT, Win32, DirectX 8,
vfw32, comsupp, ddraw: D50), into DIR/programs/<name>/ (exe, map, cl.log, link.log, summary.json).
`link --program client` is the client (PROGRAMS has the details): every library and nothing else (no
program sources, no stubs.lib, no stand-ins; WinMain is app/main/main_client.cpp's), into
DIR/programs/client/client.exe and client.map; any unresolved symbol fails the link (exit 1). Needs
mkauthlogin.py's authlogin.lib and mkmss32.py's mss32.lib; build every library first, wlib / wnet / binkmovie
included.

Checked build (M2 gate (d)): ENB_CHECKED=1 python tools/vc6/build.py --out build/chk, then link
with the same variable and --out, compiles everything with tools/vc6/checked/enb_checked.h forced
in, so WWASSERT and WWDEBUG_SAY/WARNING/ERROR reach WWDebug's message handler (copy build/mss32 to
build/chk first). Never used for matching.

VMs: --pool K leases K VMs from pool.py (agent build-<pid>) and releases them afterwards, as
`importer.py verify --pool K`; without it, vc6.hosts() (ENB_VC6_HOSTS) is used.
"""
import argparse
import collections
import concurrent.futures as cf
import json
import os
import queue
import re
import subprocess
import sys
import tarfile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import importer as I  # noqa: E402
import vc6  # noqa: E402
import rootguard  # noqa: E402
import incbuild  # noqa: E402
sys.path.append(os.path.join(os.path.dirname(HERE), 're'))
import imagediff  # noqa: E402

ORDER = I.LIBS + list(I.APP_LIBS)
BS = chr(92)
SDK_LIB = r'C:\EnBDevelopment\SDK\directx8\lib'
VC_LIB = vc6.vc98('Lib')     # the install the commands run with (the VMs', or the workstation's: D311)
# The system libraries L2's link will use (the brief's list: the CRT, DirectX 8, Win32 import
# libraries), and a second tier of other system libraries (a symbol found only there means the
# link needs that library too, not a missing function).
SYS_LIBS = ['LIBCMT.LIB', 'LIBCPMT.LIB', 'OLDNAMES.LIB', 'KERNEL32.LIB', 'USER32.LIB', 'GDI32.LIB',
            'ADVAPI32.LIB', 'OLE32.LIB', 'OLEAUT32.LIB', 'UUID.LIB', 'WINMM.LIB', 'WS2_32.LIB',
            'sdk:d3d8.lib', 'sdk:d3dx8.lib', 'sdk:dxguid.lib',
            'VFW32.LIB', 'COMSUPP.LIB', 'sdk:ddraw.lib',     # D50 (L2)
            'URLMON.LIB']     # the client imports urlmon.dll (CreateURLMoniker: unknown_7e1e40.cpp)
SYS_LIBS_EXTRA = ['IMM32.LIB', 'VERSION.LIB', 'SHELL32.LIB', 'COMCTL32.LIB', 'COMDLG32.LIB',
                  'WSOCK32.LIB', 'MSACM32.LIB', 'sdk:dsound.lib',
                  'sdk:dinput8.lib', 'sdk:dxerr8.lib', 'sdk:d3dx.lib']
# Miles (D51): mss32.lib generated from the game's Mss32.dll by tools/vc6/mkmss32.py into
# DIR/mss32/ (its linkermember.txt lists the publics for `unresolved`).
MSS32 = os.path.join('mss32', 'mss32.lib')
# EA.Com's login component (D90 9a): authlogin.lib from tools/vc6/authlogin.def by
# tools/vc6/mkauthlogin.py into DIR/authlogin/; linked when present (only LoginTaskClass needs it).
AUTHLOGIN = os.path.join('authlogin', 'authlogin.lib')


def git(*args):
    return subprocess.run(['git', '-C', REPO] + list(args), capture_output=True, text=True,
                          check=True).stdout


def sources(lib):
    """The committed .cpp/.c files of a library (paths under the repository), NOT_LINKED dropped."""
    out = []
    top = I.LIB_TREE.get(lib, lib).replace(BS, '/')      # wlib, wnet: libs/wwonline/<lib>
    for f in tracked(top):
        if f.lower().endswith(('.cpp', '.c')) and not I.not_linked(lib, os.path.basename(f)):
            if lib in I.APP_LIBS or f.count('/') == top.count('/') + 1:
                out.append(os.path.join(REPO, f.replace('/', os.sep)))
    return sorted(out)


def tracked(top):
    """The files under `top` (repository-relative, '/'): git's committed list, or without a git checkout
    (a copy of the tree, as tools/Build-Client.ps1 sends to the VM: only committed files) every file."""
    if os.path.isdir(os.path.join(REPO, '.git')) or os.path.isfile(os.path.join(REPO, '.git')):
        return git('ls-files', '--', top + '/').splitlines()
    out = []
    for d, dirs, files in os.walk(os.path.join(REPO, top.replace('/', os.sep))):
        dirs[:] = [x for x in dirs if x.lower() != 'client_release']
        out += [os.path.relpath(os.path.join(d, f), REPO).replace(os.sep, '/') for f in files]
    return sorted(out)


def dirty(libs):
    text = git('status', '--porcelain', '--', *[l + '/' for l in libs])
    return [l for l in text.splitlines() if l.strip()]


# A checked build (M2 gate (d)): with ENB_CHECKED=1 every compile (libraries, program, stubs) also
# force-includes tools/vc6/checked/enb_checked.h with DEBUG_CRASHING and DEBUG_LOGGING, so WWASSERT,
# WWDEBUG_SAY/WARNING/ERROR report through WWDebug's message handler instead of compiling to nothing
# as in the client. Build it into its own folder (--out build_chk; copy mss32/ there); never for matching.
CHECKED_DIR = os.path.join(REPO, 'tools', 'vc6', 'checked')


def checked_flags():
    """(directories to sync, extra cl options) for a checked build, or ([], [])."""
    if os.environ.get('ENB_CHECKED') != '1':
        return [], []
    return [CHECKED_DIR], [f'/I "{vc6.under_root(CHECKED_DIR)[0]}"', '/FI"enb_checked.h"',
                           '/D "DEBUG_CRASHING"', '/D "DEBUG_LOGGING"']


# A call-count build (tools/vc6/callcount.py): with ENB_CALLCOUNT=LIST (a file of repository-relative source paths,
# one a line) each listed file is compiled with /Gh, so every function it defines calls _penter on entry, and the
# client link adds tools/vc6/callcount/penter.cpp, whose _penter counts the calls by return address. Build it into
# its own folder (callcount.py build); never for matching.
CALLCOUNT_DIR = os.path.join(REPO, 'tools', 'vc6', 'callcount')
CALLCOUNT_SRC = os.path.join(CALLCOUNT_DIR, 'penter.cpp')


def callcount_files():
    """The repository-relative paths (lower case, '/') ENB_CALLCOUNT lists, or an empty set."""
    path = os.environ.get('ENB_CALLCOUNT')
    if not path:
        return set()
    return {l.strip().replace(BS, '/').lower() for l in open(path) if l.strip() and not l.startswith('#')}


def compile_lines(lib, paths):
    """Batch lines that compile `paths` the way importer.compile_and_match does, into objdir."""
    app = I.APP_LIBS.get(lib)
    incs = [vc6.under_root(i) for i in I.tree_includes()]
    srcs = [vc6.under_root(p) for p in paths]
    dirs = [os.path.dirname(f) for f, _ in srcs] + [f for f, _ in incs] + checked_flags()[0] + I.late_sync()
    setup = []
    if app:
        dirs += [d for d, _, _ in os.walk(I.dest(lib))]
        setup, srcs = vc6._alias_setup(srcs, REPO, app['file_root'])
        defines = app['defines']
    else:
        defines = vc6.DEFAULT_DEFINES
    # one cl per flag set: FILE_FLAGS gives a file other flags than its library's (wwlib's rawfile.cpp, P-B2)
    assert len(srcs) == len(paths)
    by_flags = collections.OrderedDict()
    counted = callcount_files()
    for p, f in zip(paths, srcs):
        gh = ' /Gh' if os.path.relpath(p, REPO).replace(os.sep, '/').lower() in counted else ''
        by_flags.setdefault(I.flags_of(p) + gh, []).append(f)
    rel = [f'/I "{f}"' for f in vc6.alias_includes(REPO)] if app else []   # after _alias_setup's cd (D283)
    front = [f'/I "{f}"' for f in vc6.alias_front_includes(REPO)] if app else []
    tail = front + [f'/I "{f}"' for f, _ in incs] + rel + [f'/D "{d}"' for d in defines] + checked_flags()[1]
    return dirs, setup, [([flags] + tail, group) for flags, group in by_flags.items()]


def listing_flags(work):
    """cl options for a /FAs listing (assembly with source lines) of each source into WORK\\obj, next to its object:
    /FA only adds a listing, the objects are byte-identical (A4, run 2026-11-26: behaudit's args check names frame
    slots from them, `behaudit.py args --listings`)."""
    return ['/FAs', f'/Fa"{work}\\obj\\\\"']


def rsp_text_of(cmd, work, srcs, listings=False, pch=None):
    """One cl response file: the flags, the precompiled header's place (/YX only; PCH: another name in WORK, a
    parallel chunk's own), the object folder (and the listing folder), the sources."""
    pch_opts = vc6.pch_options(cmd[0], work)
    if pch and pch_opts:
        pch_opts = [f'/Fp"{work}\\{pch}"']
    return '\r\n'.join(cmd + pch_opts + (listing_flags(work) if listings else [])
                        + [f'/Fo"{work}\\obj\\\\"']
                        + [f'"{f}"' for f, _ in srcs]) + '\r\n'


def build_lib(lib, out, listings=False, incremental=False):
    """Compile LIB in the thread's VM into out/<lib>/. Under the VM's lock (vc6.vm_lock, TL3): the VM folder
    build_<lib> and its .tar are one per VM and name, so two processes on one VM must not share them.
    INCREMENTAL (workstation mode only): incbuild.py's rebuild of what changed since the stamp, else the full build."""
    with vc6.vm_lock():
        return _build_lib(lib, out, listings, incremental and vc6.LOCAL)


def _build_lib(lib, out, listings=False, incremental=False):
    paths = sources(lib)
    dirs, setup, groups = compile_lines(lib, paths)
    vc6.sync(dirs)
    work = f'{vc6.WORK}\\build_{lib}'
    vc6.run_bat([f'if exist "{work}" rmdir /s /q "{work}"', f'mkdir "{work}\\obj"'])
    jobs = vc6.LOCAL_JOBS if vc6.LOCAL else 1
    if not incremental:
        return _build_full(lib, out, listings, paths, setup, groups, work, jobs)
    state = _inc_state(lib, out, listings, paths, dirs, setup, groups, jobs)
    how = incbuild.plan(state['prev'], state['settings'], state['sources'], state['inputs'],
                        [(yx, [r for _, r in srcs]) for _, srcs, _, yx in state['chunks']],
                        incbuild.objects_of(os.path.join(out, lib, 'obj')))
    if how[0] == 'full':
        print(f'{lib}: full build ({how[1]})', flush=True)
        res, log = _build_full(lib, out, listings, paths, setup, groups, work, jobs), None
    elif not how[1] and not how[2]:
        print(f'{lib}: nothing changed since the stamp; DIR/{lib}/ left as it is', flush=True)
        vc6.ssh(f'cmd /c rmdir /s /q "{work}"', check=False)
        with open(os.path.join(out, lib, 'summary.json'), encoding='utf-8') as f:
            res = json.load(f)
        log = state['prev'].get('log')
    else:
        _, todo, removed = how
        print(f'{lib}: incremental, {len(todo)} to compile, {len(removed)} removed, '
              f'{len(state["sources"]) - len(todo)} kept', flush=True)
        res, log = _build_incremental(lib, out, listings, paths, setup, work, jobs, state, todo, removed)
    _inc_write(lib, out, state, log)
    return res


def _build_full(lib, out, listings, paths, setup, groups, work, jobs):
    if jobs > 1 and sum(len(s) for _, s in groups) > 1:
        return _build_lib_parallel(lib, out, listings, paths, setup, groups, work, jobs)
    cl_lines = []
    for n, (cmd, srcs) in enumerate(groups):
        rsp = f'{work}\\cl{n}.rsp'
        # the command line goes into a response file (ww3d2's is long); cl expands it as typed
        rsp_text = rsp_text_of(cmd, work, srcs, listings)
        local_rsp = os.path.join(os.environ.get('TEMP', '.'), f'enb_build_{lib}_{n}_{vc6._tag()}.rsp')
        open(local_rsp, 'w', newline='').write(rsp_text)
        vc6.scp(local_rsp, vc6.remote(rsp))
        os.remove(local_rsp)
        cl_lines.append(f'cl @"{rsp}" >> "{work}\\cl.log" 2>&1')
    p = vc6.run_bat(list(setup) + cl_lines + _lib_lines(lib, work))
    return _fetch_lib(lib, out, work, paths, p.stdout + p.stderr)


# ---------------------------------------------------------------------------- incremental (incbuild.py)

INC_TOOLS = [os.path.join(HERE, n) for n in ('build.py', 'vc6.py', 'vc6config.py', 'libdefs.py', 'incbuild.py')]


def inc_chunks(groups, jobs):
    """[(cmd, srcs, pch, is_yx)]: the cl runs of the full build, as _build_full makes them (parallel: au<NN>.pch)."""
    if jobs > 1 and sum(len(s) for _, s in groups) > 1:
        chunks = [(cmd, srcs, f'au{n:02d}.pch') for n, (cmd, srcs) in enumerate(parallel_chunks(groups, jobs))]
    else:
        chunks = [(cmd, srcs, None) for cmd, srcs in groups]
    return [(cmd, srcs, pch, bool(vc6.pch_options(cmd[0], ''))) for cmd, srcs, pch in chunks]


def _inc_state(lib, out, listings, paths, dirs, setup, groups, jobs):
    """What the stamp compares, measured before the compile: settings, sources, header inputs, the chunks."""
    prev = incbuild.load(os.path.join(out, lib, incbuild.STAMP))
    vc_inc = [vc6.vc98(*p) for p in (('ATL', 'INCLUDE'), ('INCLUDE',), ('MFC', 'INCLUDE'))]
    scan_dirs = list(dirs) + vc_inc + vc6.alias_include_dirs(REPO)
    scanned = incbuild.scan(scan_dirs, skip=[os.path.join(REPO, 'build')], prev=(prev or {}).get('scanned'))
    chunks = inc_chunks(groups, jobs)
    srcs = {}
    for cmd, part, _, _ in chunks:
        for name, rel in part:
            srcs[rel] = (name, '\n'.join(cmd))
    sources = {}
    for p in paths:
        rel = vc6.under_root(p)[1]
        e = scanned.get(incbuild.norm(p)) or incbuild.entry(p)
        name, cmd = srcs[rel]
        sources[rel] = [e[2], cmd, name]
    settings = {'lib': lib, 'tools': incbuild.tool_hash(INC_TOOLS), 'cmds': sorted({'\n'.join(c) for c, _ in groups}),
                'setup': list(setup), 'env': vc6.vc_env_lines(), 'vc6_root': vc6.VC6_ROOT, 'work': vc6.WORK,
                'listings': bool(listings), 'scan_dirs': incbuild.roots_of(scan_dirs)}
    return {'prev': prev, 'settings': settings, 'sources': sources, 'scanned': scanned,
            'inputs': incbuild.header_inputs(scanned), 'chunks': chunks}


def _build_incremental(lib, out, listings, paths, setup, work, jobs, state, todo, removed):
    """Compile TODO into a copy of the kept objects (the removed sources' left out), then lib and the rest as
    _build_full: a /YX chunk in one cl (its files depend on the ones before them), any other file in a cl of its own
    (its code-generation warnings then in its own block of cl.log: incbuild.update_log). cl.log is the stamp's log
    state with the compiled sources' new lines (incbuild.compose_log). Returns (summary, log state)."""
    import shutil
    keep = os.path.join(out, lib, 'obj')
    drop = {incbuild.obj_name(r) for r in list(todo) + list(removed)}
    for f in os.listdir(keep):
        if os.path.splitext(f)[0].lower() + '.obj' not in drop:
            shutil.copy2(os.path.join(keep, f), os.path.join(work, 'obj', f))
    runs = []
    for n, (cmd, srcs, pch, yx) in enumerate(state['chunks']):
        part = [s for s in srcs if s[1] in todo]
        for i, one_part in enumerate([part] if yx else [[s] for s in part]):
            if one_part:
                tag = f'{n}' if yx else f'{n}_{i}'
                with open(f'{work}\\cl{tag}.rsp', 'w', newline='') as f:
                    f.write(rsp_text_of(cmd, work, one_part, listings, pch=pch))
                runs.append((tag, one_part))

    def one(run):
        tag, _ = run
        return vc6.run_bat(list(setup) + [f'cl @"{work}\\cl{tag}.rsp" > "{work}\\cl{tag}.log" 2>&1'])
    with cf.ThreadPoolExecutor(max(1, min(jobs, len(runs)))) as ex:
        done = list(ex.map(one, runs))
    parsed = []
    for tag, part in runs:
        with open(f'{work}\\cl{tag}.log', encoding='latin1', newline='') as f:
            parsed.append(incbuild.parse_log(f.read(), {os.path.basename(r).lower() for _, r in part}))
    log = incbuild.update_log(state['prev'].get('log') or incbuild.merge_logs([]), incbuild.merge_logs(parsed),
                              {os.path.basename(r).lower() for r in todo},
                              {os.path.basename(r).lower() for r in removed})
    order = [os.path.basename(r).lower() for _, srcs, _, _ in state['chunks'] for _, r in srcs]
    with open(f'{work}\\cl.log', 'w', encoding='latin1', newline='') as f:
        f.write(incbuild.compose_log(log, order))
    p = vc6.run_bat(_lib_lines(lib, work))
    return _fetch_lib(lib, out, work, paths, ''.join(r.stdout + r.stderr for r in done) + p.stdout + p.stderr), log


def _inc_write(lib, out, state, log=None):
    """The stamp of the build just made: sources with an object (one without is compiled again next time); LOG the
    log state (None: a full build's, parsed from its cl.log)."""
    dst = os.path.join(out, lib)
    objects = incbuild.objects_of(os.path.join(dst, 'obj'))
    if log is None:
        names = {os.path.basename(r).lower() for r in state['sources']}
        try:
            with open(os.path.join(dst, 'cl.log'), encoding='latin1', newline='') as f:
                log = incbuild.parse_log(f.read(), names)
        except OSError:
            log = incbuild.merge_logs([])
    stamp = {'version': incbuild.VERSION, 'settings': state['settings'], 'inputs': state['inputs'],
             'scanned': state['scanned'], 'objects': objects,
             'sources': {r: v for r, v in state['sources'].items() if incbuild.obj_name(r) in objects},
             'yx_chunks': [[r for _, r in srcs] for _, srcs, _, yx in state['chunks'] if yx],
             'log': log}
    tmp = os.path.join(dst, incbuild.STAMP + '.tmp')
    with open(tmp, 'w', encoding='utf-8', newline='\n') as f:
        json.dump(stamp, f)
    os.replace(tmp, os.path.join(dst, incbuild.STAMP))


def _lib_lines(lib, work):
    return [
        f'cd /d "{work}\\obj"',
        f'dir /b *.obj > ..\\objs.rsp 2>nul',
        f'lib /nologo /out:..\\{lib}.lib @..\\objs.rsp > ..\\lib.log 2>&1',
        f'cd /d "{work}"',
        f'lib /nologo /list {lib}.lib > members.txt 2>&1',
        f'dumpbin /nologo /symbols obj\\*.obj > symbols.txt 2>&1',
        f'tar -cf ..\\build_{lib}.tar *.lib *.log *.txt obj',
    ]


def parallel_chunks(groups, jobs):
    """The parallel build's cl runs: each flag group split into chunks in proportion to its files, by source size
    (verify.split_paths' rule); chunk n compiles with precompiled header au<NN>.pch when its flags hold /YX."""
    total = sum(len(s) for _, s in groups)
    size = lambda f: os.path.getsize(os.path.join(vc6.ROOT, f[1])) if os.path.exists(os.path.join(vc6.ROOT, f[1])) else 0
    chunks = []
    for cmd, srcs in groups:
        k = max(1, round(jobs * len(srcs) / total))
        chunks += [(cmd, part) for part in vc6.split_balanced(srcs, k, size)]
    return chunks


def _build_lib_parallel(lib, out, listings, paths, setup, groups, work, jobs):
    """Local mode (D311): LIB's sources split over JOBS cl processes on this machine, into one object folder; each
    flag group gets chunks in proportion to its files (verify.split_paths' rule, by source size), each /YX chunk
    its own precompiled header (au<NN>.pch, as long as auto.pch). Then lib, listings and tar as the serial path."""
    chunks = parallel_chunks(groups, jobs)
    for n, (cmd, srcs) in enumerate(chunks):
        with open(f'{work}\\cl{n}.rsp', 'w', newline='') as f:
            f.write(rsp_text_of(cmd, work, srcs, listings, pch=f'au{n:02d}.pch'))

    def one(n):
        return vc6.run_bat(list(setup) + [f'cl @"{work}\\cl{n}.rsp" > "{work}\\cl{n}.log" 2>&1'])
    with cf.ThreadPoolExecutor(jobs) as ex:
        runs = list(ex.map(one, range(len(chunks))))
    with open(f'{work}\\cl.log', 'w', encoding='latin1', newline='') as log:
        for n in range(len(chunks)):
            with open(f'{work}\\cl{n}.log', encoding='latin1', newline='') as f:
                log.write(f.read())
    p = vc6.run_bat(_lib_lines(lib, work))
    return _fetch_lib(lib, out, work, paths, ''.join(r.stdout + r.stderr for r in runs) + p.stdout + p.stderr)


def _fetch_lib(lib, out, work, paths, bat_text):
    dst = os.path.join(out, lib)
    if os.path.isdir(dst):
        import shutil
        shutil.rmtree(dst)
    os.makedirs(dst)
    tar = os.path.join(dst, 'build.tar')
    vc6.scp(vc6.remote(f'{vc6.WORK}\\build_{lib}.tar'), tar)
    with tarfile.open(tar) as t:
        t.extractall(dst)
    os.remove(tar)
    vc6.ssh(f'cmd /c rmdir /s /q "{work}" & del "{vc6.WORK}\\build_{lib}.tar"', check=False)
    return summarize(lib, paths, dst, bat_text)


DIAG = re.compile(r'^(.*?)\((\d+)\) ?: (fatal error|error|warning) (C\d+): (.*)$')


def summarize(lib, paths, dst, bat_text):
    log = open(os.path.join(dst, 'cl.log'), encoding='latin1').read()
    names = {os.path.basename(p).lower(): p for p in paths}
    current = None
    per = collections.OrderedDict((os.path.basename(p), {'errors': [], 'warnings': 0}) for p in paths)
    other = []
    for line in log.splitlines():
        s = line.strip()
        if s.lower() in names:
            current = os.path.basename(names[s.lower()])
            continue
        m = DIAG.match(s)
        if m and current:
            if m.group(3) == 'warning':
                per[current]['warnings'] += 1
            else:
                per[current]['errors'].append(s)
        elif m:
            other.append(s)
        elif ' error ' in s or s.startswith('Command line'):
            other.append(s)
    objs = {os.path.splitext(f)[0].lower() for f in os.listdir(os.path.join(dst, 'obj'))} \
        if os.path.isdir(os.path.join(dst, 'obj')) else set()
    failed = {}
    for name, d in per.items():
        if os.path.splitext(name)[0].lower() not in objs:
            failed[name] = d['errors'][0] if d['errors'] else '(no object, no error listed)'
    libfile = os.path.join(dst, f'{lib}.lib')
    members = [l.strip() for l in open(os.path.join(dst, 'members.txt'), encoding='latin1')
               if l.strip().lower().endswith('.obj')] if os.path.exists(os.path.join(dst, 'members.txt')) else []
    summary = {
        'lib': lib, 'files': len(paths), 'compiled': len(objs), 'failed': failed,
        'errors': sum(len(d['errors']) for d in per.values()),
        'files_with_errors': {n: d['errors'][0] for n, d in per.items() if d['errors']},
        'warnings': sum(d['warnings'] for d in per.values()),
        'warnings_per_file': {n: d['warnings'] for n, d in per.items() if d['warnings']},
        'other_diagnostics': other[:20],
        'lib_size': os.path.getsize(libfile) if os.path.exists(libfile) else 0,
        'members': len(members),
        'lib_log': open(os.path.join(dst, 'lib.log'), encoding='latin1').read().strip()
        if os.path.exists(os.path.join(dst, 'lib.log')) else '',
    }
    json.dump(summary, open(os.path.join(dst, 'summary.json'), 'w', newline='\n'), indent=1)
    return summary


def sys_symbols(out):
    """build_sdk on the VM: under the VM's lock like build_lib (TL3)."""
    with vc6.vm_lock():
        return _sys_symbols(out)


def _listing_ok(path):
    """A saved linkermember listing that lists something: a library the machine lacked leaves dumpbin's error
    (LNK1181 / 'cannot open'), which is made again instead of being kept (D311: the workstation's first build named
    the VMs' VC98\\Lib and kept 20 such files)."""
    try:
        with open(path, encoding='latin1') as f:
            text = f.read(4096)
    except OSError:
        return False
    return 'public symbols' in text


def _sys_symbols(out):
    """Save `dumpbin /linkermember:1` of each system library to out/_sys/<name>.txt (once)."""
    d = os.path.join(out, '_sys')
    want = [n for n in SYS_LIBS + SYS_LIBS_EXTRA if not _listing_ok(os.path.join(d, n.split(':')[-1].lower() + '.txt'))]
    if not want:
        return
    os.makedirs(d, exist_ok=True)
    sdk = f'{vc6.WORK}\\build_sdk'
    vc6.run_bat([f'if not exist "{sdk}" mkdir "{sdk}"'])
    lines = [f'cd /d "{sdk}"']
    for n in want:
        name = n.split(':')[-1]
        if n.startswith('sdk:'):
            vc6.scp(os.path.join(SDK_LIB, name), vc6.remote(f'{sdk}\\{name}'))
            src = f'{sdk}\\{name}'
        else:
            src = f'{VC_LIB}\\{name}'
        lines.append(f'dumpbin /nologo /linkermember:1 "{src}" > "{name.lower()}.txt" 2>&1')
    lines.append('tar -cf ..\\build_sdk.tar *.txt')
    vc6.run_bat(lines)
    tar = os.path.join(d, 'sys.tar')
    vc6.scp(vc6.remote(f'{vc6.WORK}\\build_sdk.tar'), tar)
    with tarfile.open(tar) as t:
        t.extractall(d)
    os.remove(tar)
    vc6.ssh(f'cmd /c rmdir /s /q "{sdk}" & del "{vc6.WORK}\\build_sdk.tar"', check=False)


def build(libs, out, listings=False, incremental=False):
    free = queue.Queue()
    for h in vc6.hosts():
        free.put(h)

    def one(lib):
        host = free.get()
        try:
            vc6.use_host(host)
            return build_lib(lib, out, listings, incremental)
        finally:
            free.put(host)

    order = sorted(libs, key=lambda l: -len(sources(l)))
    with cf.ThreadPoolExecutor(max(1, len(vc6.hosts()))) as ex:
        results = {s['lib']: s for s in ex.map(one, order)}
    vc6.use_host(vc6.hosts()[0])
    sys_symbols(out)
    for lib in libs:
        s = results[lib]
        print(f"{lib:11s} {s['compiled']:3d}/{s['files']:3d} compiled, {len(s['failed'])} failed, "
              f"{s['errors']} errors, {s['warnings']} warnings; {lib}.lib {s['lib_size']:,} bytes, "
              f"{s['members']} members")
        for name, err in s['failed'].items():
            print(f'    FAILED {name}: {err[:200]}')
    return results


# ------------------------------------------------------------------------------------ unresolved

SYM = re.compile(r'^[0-9A-F]{3,} [0-9A-F]{8} (\S+)\s+\S+\s+(?:\(\)\s+)?(External|WeakExternal)\s+\| (\S+)(?: \((.*)\))?$')


def obj_symbols(path):
    """{obj: (defined set, undefined set)}, and {symbol: demangled}, from dumpbin /symbols."""
    per = {}
    demangled = {}
    obj = None
    for line in open(path, encoding='latin1'):
        line = line.rstrip('\n')
        if line.startswith('Dump of file '):
            obj = os.path.basename(line[len('Dump of file '):].strip())
            per[obj] = (set(), set())
            continue
        m = SYM.match(line)
        if not m or obj is None:
            continue
        sect, kind, sym, dem = m.groups()
        if dem:
            demangled[sym] = dem
        value = line.split()[1]
        if sect == 'UNDEF' and kind == 'External' and int(value, 16) == 0:
            per[obj][1].add(sym)
        else:
            per[obj][0].add(sym)   # defined, a common (UNDEF with a size) or a weak external
    return per, demangled


def lib_publics(path):
    pubs = set()
    started = False
    for line in open(path, encoding='latin1'):
        if 'public symbols' in line:
            started = True
            continue
        if started:
            parts = line.split()
            if len(parts) == 2 and re.fullmatch(r'[0-9A-F]+', parts[0]):
                pubs.add(parts[1])
    return pubs


FUNC_DEF = re.compile(r'^(?=[^\s/#])[^;{}()=\n]*?(?<![\w:~])((?:\w+::)*~?\w+)\s*\([^;\n]*$', re.M)
OPERATOR_DEF = re.compile(r'^(?=[^\s/#])[^;{}=\n]*?(?<![\w:~])((?:\w+::)+operator)\s*([^\s(]*|\(\))\s*\(', re.M)
AUTO_POOL = re.compile(r'^\s*DEFINE_AUTO_POOL\s*\(\s*(\w+)', re.M)
DATA_DEF = re.compile(r'^(?!return|typedef|extern|using|#)[A-Za-z_][\w \t*&:<>,]*?[ \t*&]((?:\w+::)*\w+)[ \t]*'
                      r'(?:\[[^\]]*\])?\s*(?:=|;)', re.M)


def definitions():
    """{'Class::Method' or name: set of 'copy:lib/file'} over the EA copies' and the tree's .cpp
    and .h files (copy 'tree' for the repository). A crude column-0 scan: a function head without
    a ';' on its line, or a data definition."""
    defs = collections.defaultdict(set)

    def scan(path, tag):
        text = open(path, encoding='latin1').read()
        for pat in (FUNC_DEF, DATA_DEF):
            for m in pat.finditer(text):
                defs[m.group(1)].add(tag)
        for m in OPERATOR_DEF.finditer(text):
            defs[m.group(1) + m.group(2)].add(tag)
        for m in AUTO_POOL.finditer(text):           # AutoPoolClass<X, N>::Allocator
            defs['AutoPoolClass<' + m.group(1) + '>::Allocator'].add(tag)
    for lib in I.LIBS:
        for c, sub in I.LIB_DIR[lib].items():
            d = os.path.join(I.COPY_ROOT[c], sub)
            if os.path.isdir(d):
                for f in os.listdir(d):
                    if f.lower().endswith(('.cpp', '.h', '.inl')):
                        scan(os.path.join(d, f), f'{c}:{lib}/{f}')
    for lib in ORDER:
        for f in git('ls-files', '--', lib + '/').splitlines():
            if f.lower().endswith(('.cpp', '.h', '.inl')):
                scan(os.path.join(REPO, f), f'tree:{f}')
    return defs


def qualified(dem):
    """'Class::Method' (or 'function') of a demangled name, without arguments."""
    if not dem:
        return None
    s = re.sub(r'\(.*$', '', dem)                          # cut the argument list
    s = re.sub(r'<[^<>]*(?:<[^<>]*>[^<>]*)*>', '', s)      # drop template arguments
    s = s.replace('__thiscall ', '').replace('__cdecl ', '').replace('__stdcall ', '').replace('__fastcall ', '')
    s = s.split()[-1] if s.split() else s
    return s.strip('*&')


def unresolved(out, report):
    libs = [l for l in ORDER if os.path.exists(os.path.join(out, l, 'symbols.txt'))]
    objsyms, dem = {}, {}
    defined_by = collections.defaultdict(set)
    for lib in libs:
        per, d = obj_symbols(os.path.join(out, lib, 'symbols.txt'))
        dem.update(d)
        objsyms[lib] = per
        for o, (defs, _) in per.items():
            for s in defs:
                defined_by[s].add(f'{lib}/{o}')
    sysd = os.path.join(out, '_sys')
    tier1, tier2 = set(), {}
    for n in SYS_LIBS:
        tier1 |= lib_publics(os.path.join(sysd, n.split(':')[-1].lower() + '.txt'))
    mss = os.path.join(out, 'mss32', 'linkermember.txt')
    if os.path.exists(mss):
        tier1 |= lib_publics(mss)
    stubbed = set()      # defined by stubs/ (D44): `link` saves their symbols in out/stubs/symbols.txt
    if os.path.exists(os.path.join(out, 'stubs', 'symbols.txt')):
        for _, (sdefs, _) in obj_symbols(os.path.join(out, 'stubs', 'symbols.txt'))[0].items():
            stubbed |= sdefs
    for n in SYS_LIBS_EXTRA:
        for s in lib_publics(os.path.join(sysd, n.split(':')[-1].lower() + '.txt')):
            tier2.setdefault(s, n.split(':')[-1])
    # symbol -> {lib: set(objs referencing it)}
    refs = collections.defaultdict(lambda: collections.defaultdict(set))
    for lib, per in objsyms.items():
        for o, (_, undefs) in per.items():
            for s in undefs:
                if s not in defined_by and s not in tier1:
                    refs[s][lib].add(o)
    defs = definitions()
    failed = set()
    for lib in libs:
        try:
            failed |= {f.lower() for f in json.load(open(os.path.join(out, lib, 'summary.json')))['failed']}
        except (OSError, ValueError, KeyError):
            pass
    tree_cpp = {os.path.basename(p).lower() for l in ORDER for p in sources(l)}
    nl_names = {n for (_, n) in I.NOT_LINKED}
    nl_stems = {os.path.splitext(n)[0] for n in nl_names}

    def cause(sym):
        """(group, detail): the likely reason nothing defines sym."""
        d = dem.get(sym, sym)
        q = qualified(d) or sym
        if sym in stubbed:
            return 'stubbed (stubs/, D44)', ''
        if sym in tier2:
            return 'system library not on the list', tier2[sym]
        if re.match(r'^(__imp_)?_?_?AIL_', sym):
            return 'Miles (mss32.lib)', ''
        if re.match(r'^(__imp_)?_?_?(Bink|RAD)', sym):
            return 'Bink (binkw32.lib)', ''
        cls = q.split('::')[-2] if '::' in q else ''
        stem = re.sub(r'class$', '', cls.lower())
        pool = re.match(r'^\?Allocator@\?\$AutoPoolClass@V(\w+)@@', sym)
        if pool:
            q = 'AutoPoolClass<' + pool.group(1) + '>::Allocator'
        elif 'operator' in q:
            q = re.sub(r'operator\s+', 'operator', q)
        where = defs.get(q, set())
        if not where and q.startswith('Int::'):      # int.cpp defines Int<64>'s statics through `bignum`
            where = defs.get('bignum::' + q[5:], set())
        files = {w.split('/')[-1].lower() for w in where}
        if (stem and stem in nl_stems) or files & nl_names:
            return 'NOT_LINKED file', ', '.join(sorted(files & nl_names) or [stem + '.cpp'])
        tree = sorted(w[5:] for w in where if w.startswith('tree:'))
        tree_c = [w for w in tree if w.lower().endswith('.cpp')]
        if tree_c:
            bad = [w for w in tree_c if os.path.basename(w).lower() in failed]
            if bad:
                return 'defined in a tree file that failed to compile', ', '.join(bad)
            if not any(w.split('/')[0].lower() in libs for w in tree_c):
                return 'defined in a library not built in this run', ', '.join(tree_c[:3])
            return 'defined in a tree .cpp but not emitted (#if / inline / signature differs)', ', '.join(tree_c[:3])
        ea_c = sorted(w for w in where if not w.startswith('tree:') and w.lower().endswith('.cpp'))
        if ea_c:
            names = sorted({w.split('/')[-1] for w in ea_c})
            if any(n.lower() in tree_cpp for n in names):
                return 'EA copy defines it, the tree\'s copy of the file does not', ', '.join(ea_c[:3])
            return 'EA file not in the tree (no evidence, never imported)', ', '.join(ea_c[:3])
        if tree:
            return 'inline in a tree header, body not emitted', ', '.join(tree[:2])
        if where:
            return 'inline in an EA header only', ', '.join(sorted(where)[:2])
        if sym.startswith('??_7') or sym.startswith('??_R') or 'vftable' in d:
            return 'vtable/RTTI of a class whose first virtual is missing', ''
        if '::' in q:
            return 'declared-only member (no definition in the tree or EA copies)', ''
        return 'declared-only or E&B app hook (free function/global, no definition anywhere)', ''

    groups = collections.defaultdict(lambda: collections.defaultdict(list))
    for s in sorted(refs):
        c, detail = cause(s)
        for lib in refs[s]:
            groups[lib][c].append((s, detail, sorted(refs[s][lib])))
    lines = [f'# Unresolved externals over {", ".join(l + ".lib" for l in libs)}',
             f'# (not defined by any of them nor by {", ".join(n.split(":")[-1] for n in SYS_LIBS)})',
             f'# {len(refs)} symbols ({len(set(refs) & stubbed)} defined by stubs/). Generated by tools/vc6/build.py '
             'unresolved; causes are heuristics.', '']
    for lib in libs:
        if lib not in groups:
            continue
        n = sum(len(v) for v in groups[lib].values())
        lines.append(f'== {lib}: {n} symbols')
        for c in sorted(groups[lib], key=lambda c: -len(groups[lib][c])):
            lines.append(f'  -- {c}: {len(groups[lib][c])}')
            for s, extra, objs in groups[lib][c]:
                d = dem.get(s, '')
                lines.append(f'     {s}' + (f'  [{d}]' if d and d != s else '') + f'  <- {", ".join(objs[:4])}'
                             + (f' (+{len(objs) - 4})' if len(objs) > 4 else '') + (f'  ({extra})' if extra else ''))
        lines.append('')
    os.makedirs(os.path.dirname(os.path.abspath(report)), exist_ok=True)
    open(report, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines))
    print(f'{len(refs)} unresolved symbols ({len(set(refs) & stubbed)} defined by stubs/, '
          f'{len(set(refs) - stubbed)} not) -> {report}')
    for lib in libs:
        if lib in groups:
            print(f'  {lib:11s} ' + ', '.join(f'{c} {len(v)}' for c, v in
                                              sorted(groups[lib].items(), key=lambda x: -len(x[1]))))
    return refs


# ------------------------------------------------------------------------------------------ link

# L2: programs linked from the tree's libraries. Each program's sources are every .cpp in its
# directory, compiled with `flags` (WW3D2's: its headers' layouts depend on its defines) and
# vc6.DEFAULT_DEFINES. stubs/*.cpp (D44) go into stubs.lib, so a stub is linked only when
# something references it; the map file shows which were.
#
# client: the client alone. WinMain (app\main\main_client.cpp) from app.lib, every library (all their
# files, as `build` makes them), authlogin.lib (mkauthlogin.py) and binkw32.lib (mkbinkw32.py: made from the game's
# binkw32.dll, retail's 9 Bink hints; RAD's SDK library gave 7 of them one low, P-IM13-2); no program sources
# ('dir' None), no stubs.lib ('stubs' False). The link fails on any unresolved symbol (link_program).
BINKW32 = os.path.join('binkw32', 'binkw32.lib')
BINKW32_LIB = os.path.join(REPO, 'build', BINKW32)
PROGRAMS = {
    # app.lib's message*.obj (Message_*, D198) reach wlib / wnet (Wstring, Wtime, ConfigFile), as the client's link
    'vidtest': {'dir': os.path.join('programs', 'vidtest'), 'flags': I.LIB_FLAGS['ww3d2'],
                'subsystem': 'windows', 'runtime': [],
                'libs': ['app', 'wnet', 'wlib', 'wwshade', 'ww3d2', 'wwaudio', 'wwsaveload', 'wwmath', 'wwlib',
                         'wwdebug']},
    'client': {'dir': None, 'flags': I.LIB_FLAGS['app'],
               'defines': I.APP_LIBS['app']['defines'], 'subsystem': 'windows', 'runtime': [],
               'libs': ['app', 'wnet', 'wlib', 'binkmovie', 'wwshade', 'ww3d2', 'wwaudio', 'wwsaveload',
                        'wwmath', 'wwlib', 'wwdebug'],
               'need': [os.path.join('authlogin', 'authlogin.lib'), BINKW32],
               'sys': ['LIBCIMT.LIB', 'WININET.LIB', 'SHELL32.LIB', 'COMCTL32.LIB'],   # comctl32: InitCommonControls (0x847D20, 0x846C90);      # WinInet: settings_store.cpp's lkey thread; shell32: its ShellExecuteExA (0x7CB3D0); the old iostreams (ostream, streambuf) some app files use
               'stubs': False, 'strict': True},
}
# client-exact (the user, 2026-11-27: "a build that matches the original author's order and options as closely as
# possible"; the one client build stays as it is for verify, the harness and e2e). The same libraries linked as
# retail's link was (docs/binary.md §5, §5.3: the image builders' `all` trial, made a program): every app object on
# the link line in retail's order (exact_objects), /debug /incremental:yes /fixed:no with retail's PDB path,
# retail's library order, VC6's DDRAW.LIB, the Miles import library in the long format naming mss32.dll, and
# retail's own resources (tools/re/rsrc.py extract). Writes programs/client-exact/client-exact.exe.
PROGRAMS['client-exact'] = dict(PROGRAMS['client'], exact=True)
EXACT_PDB = r'e:\build\beta\G\app\main\client_release\main.pdb'     # retail's NB10 record
EXACT_FLAGS = ['/debug', '/incremental:yes', '/fixed:no', f'/pdb:{EXACT_PDB}']
# retail's library order (binary.md §5.3 `lo`: member order 85.6 % of retail's; `lo2`: the import descriptors in
# retail's order); app.lib first, a library not named keeps its place after the named ones
# oldnames right after libcmt (IM2, 2026-12-13; the /MT objects' directive order -defaultlib:LIBCMT -defaultlib:OLDNAMES):
# every OLDNAMES member is one empty .text section with no alignment bits (16-byte default), so a pulled alias member
# 16-aligns the code after it: retail's 7 int3 bytes 0xA401E9 put _com_issue_error at 0xA401F0 after __mbschr, and
# retail has none at 0xA418DA (urlmon's stubs end at WINMM's second-pass 0xA418E0), where ours had OLDNAMES last
# uuid after libcmt (IM2, 2026-12-12): retail's IID_IDispatch .. IID_IUnknown 0xB18F68-0xB18FB7 precede comraise's 0xB18FB8
# libcimt after comsupp (2026-12-10): retail's old-iostream RTTI 0xBD3328, vtables 0xB18FF0 and .text 0xA40B38 follow comraise's
# ddraw / binkw32 after gdi32 (IC, 2026-12-12): retail resolves DirectDrawCreate and the Bink imports in LINK's second pass
# (their users come later on the line): stubs WINMM 0xA418E0 .. GDI32 0xA41BFE, DDRAW 0xA41C34, binkw32 0xA41C3A; hint/names
# DirectDrawCreate 0xC463EA after GDI32's GetDeviceCaps, timeBeginPeriod 0xC45A4C right after urlmon.dll (.idata +2,720)
EXACT_LIB_ORDER = ['ws2_32.lib', 'winmm.lib', 'advapi32.lib', 'kernel32.lib', 'user32.lib', 'gdi32.lib',
                   'ddraw.lib', 'binkw32.lib', 'ole32.lib',
                   'wwmath.lib', 'd3dx8.lib', 'ww3d2.lib', 'd3d8.lib', 'dxguid.lib', 'wwlib.lib', 'wwdebug.lib',
                   'vfw32.lib', 'wwaudio.lib', 'mss32.lib', 'wwsaveload.lib', 'comctl32.lib', 'shell32.lib',
                   'authlogin.lib', 'wwshade.lib', 'wininet.lib', 'binkmovie.lib', 'libcpmt.lib',
                   'libcmt.lib', 'oldnames.lib', 'uuid.lib', 'comsupp.lib', 'oleaut32.lib', 'libcimt.lib', 'urlmon.lib']
# a library searched again right after another (2026-12-10, TX2): retail's v3_rnd.obj (wwmath; only ww3d2's
# part_ldr / part_emt reference it) sits between WININET's import stubs 0xA159A0 and binkmovie's members 0xA16250
# (code 0xA159C0, .rdata 0xB170F4): wwmath.lib was named again after wininet.lib (LINK's second pass put it after
# the last library's members otherwise). LINK 6.00 searches a library named twice by the same spelling once only:
# the repeat is written libs\\<name> (measured: v3_rnd.obj then at wwshade's displacement, .text +0x3E0, .rdata -0x28)
EXACT_LIB_REPEAT = {'wininet.lib': ['wwmath.lib']}
EXACT_SYS_REPLACE = {'sdk:ddraw.lib': 'DDRAW.LIB'}   # VC98's (on the VM's LIB path): retail's rich-header kinds (lo2)
EXACT_RES = os.path.join('res', 'client.res')         # under --out
APP_REGION = (0x429630, 0x8C1B64)                      # retail's app slots (binary.md §5)


# The app's objects, wlib's and wnet's: retail's layout puts every one of wlib's 199 and wnet's 74 exact functions
# in the padded, thunked app region (command-line objects), while the other Westwood libraries sit packed in the
# library region (a few inline / template functions excepted). Measured 2026-11-27: with wlib / wnet on the line
# .text keeps retail's order best (2,230 runs of one displacement, against 2,466 with app alone). Leaving them off
# gave more bytes in place (1,364,230 against 1,296,406), but by coincidence: their padding cancelled our .text
# surplus (the not-yet-exact functions), so every later section landed at retail's RVA; .text itself gained 4 KB.
# wwlib's rawfile.obj too: RawFileClass's 26 functions sit as one block after deffont's object, before drag_mouse's
# (0x683BE0-0x684DD0), thunked (binary.md 5.3). Left off, its 4.6 KB happens to cancel the .text surplus built up
# before deffont (+4,576 bytes there, -64 after it), so the bytes-in-place figure rises (1,368,183 against
# 1,296,406) by that coincidence only; the order is better with it (2,230 runs against 2,260). Do not take it off
# for the figure: the surplus is the lever (progress.md 4). ww3d2's w3d_dep / txt and wwsaveload's parameter look
# like app-region objects but are not retail's: every address the ledger credits them is a generic small body also
# credited to app files, inside app objects' runs; on the line they only add their 41 KB.
EXACT_PICKS = (('app', None), ('wlib', None), ('wnet', None), ('wwlib', {'rawfile'}))
# Code-less objects (no code address to key them by): the object retail's data puts each right before. MIDL's
# gamedispatch_i.c: LIBID_GAMEDISPATCHLib 0xB07290 and IID_IGameDispatch 0xB072A0 in a 40-byte .rdata slot of their own
# (8 zero bytes 0xB072B0), then settings_store's own .rdata from its prime list 0xB072B8.
EXACT_DATA_BEFORE = {('app', 'gamedispatch_i'): 'settings_store'}


def exact_order():
    """client-exact's objects as [(library, stem)]: every object of app (all of app.lib's, not only those the one
    client build pulls; EXACT_PICKS), in retail's order: each keyed by the median of its own
    (not shared) ledger addresses in retail's app region; those with no such address last. dsp.py's exact project
    lists its sources in this order (the IDE links a project's objects in its file order)."""
    import ledger
    import statistics
    d = ledger.load()
    keyed, rest, seen = [], [], set()
    for lib, only in EXACT_PICKS:
        for name, v in d[lib]['files'].items():
            if only and name not in only:
                continue
            stem = os.path.splitext(os.path.basename(v.get('name', name)))[0]
            if stem.lower() in seen:
                continue
            seen.add(stem.lower())
            shared = set(v.get('shared', []))
            vs = [int(a, 16) for a in v.get('in_tree', []) if a not in shared and APP_REGION[0] <= int(a, 16) < APP_REGION[1]]
            (keyed if vs else rest).append((statistics.median(vs) if vs else 0, (lib, stem)))
    keyed.sort()
    order = [k for _, k in keyed] + [k for _, k in rest]
    for (lib, stem), anchor in EXACT_DATA_BEFORE.items():
        order = [k for k in order if k != (lib, stem)]
        at = [i for i, k in enumerate(order) if k[1].lower() == anchor]
        if at:
            order.insert(at[0], (lib, stem))
    return order


def exact_objects(out):
    """exact_order's object files under out. A missing object stops the link: left out, LINK would pull only the
    library members something references and the image would silently lose the others (a worktree whose wlib /
    wnet are the main tree's copied .lib files has no obj folder: build them there first)."""
    paths = [os.path.join(out, lib, 'obj', stem + '.obj') for lib, stem in exact_order()]
    missing = [p for p in paths if not os.path.exists(p)]
    if missing:
        libs = sorted({os.path.basename(os.path.dirname(os.path.dirname(p))) for p in missing})
        raise SystemExit(f'client-exact: {len(missing)} objects of its order not built ({", ".join(os.path.relpath(p, out) for p in missing[:5])}'
                         f'{", ..." if len(missing) > 5 else ""}): build.py build --lib {" --lib ".join(libs)} first')
    return paths


def exact_inputs(out):
    """client-exact's prepared inputs under out: retail's resources (rsrc.py extract, once) and the Miles import
    library naming mss32.dll (lower case, as retail's import descriptor; LIB /CONVERT runs in the VM)."""
    res = os.path.join(out, EXACT_RES)
    if not os.path.exists(res):
        os.makedirs(os.path.dirname(res), exist_ok=True)
        subprocess.run([sys.executable, os.path.join(REPO, 'tools', 're', 'rsrc.py'), 'extract', '-o', res], check=True)
    lower = os.path.join(out, 'mss32', 'exact', 'mss32.lib')
    os.makedirs(os.path.dirname(lower), exist_ok=True)
    open(lower, 'wb').write(open(os.path.join(out, MSS32), 'rb').read().replace(b'Mss32', b'mss32'))
    return res, lower


# The two-stage exact link (D313, D314, docs/binary.md 5.15): retail is a full incremental link of 2004-02-05 updated
# by one incremental link on 2004-03-17. --stage1 names the stage-1 tree, a checkout of the branch build/2004-02-05
# built there (its objects in TREE/build/<lib>/obj/): the objects of exact_order whose source file (.cpp / .c) differs
# between that tree and ours are linked in stage 1 from TREE's build, with /incremental:yes over the same command line;
# stage 2 puts ours back (touched, so LINK sees them changed) and links again over stage 1's .ilk, as retail's update
# did (the update rewrites the map; stage 1's is kept as stage1.map, its log as link1.log). The choice goes by source,
# not by object bytes: a tree at another path length compiles some objects differently (D311). A folder without the
# repository's files (an out folder, DIR/<lib>/obj/) gives instead the objects it holds in another form (the COFF stamp aside).
def _obj_body(path):
    b = open(path, 'rb').read()
    return b[:4] + b[8:]


def stage1_objects(out, stage1):
    """[(stage-1 object, ours)] for client-exact's stage 1 (see above)."""
    tree = os.path.abspath(stage1)
    s1out = os.path.join(tree, 'build') if os.path.isdir(os.path.join(tree, 'build')) else tree
    ours = {}
    for f in exact_objects(out):
        ours[(os.path.basename(os.path.dirname(os.path.dirname(f))), os.path.splitext(os.path.basename(f))[0].lower())] = f
    libs = sorted({lib for lib, _ in ours})
    src_dirs = [(lib, I.dest(lib), os.path.join(tree, os.path.relpath(I.dest(lib), REPO))) for lib in libs]
    by_source = os.path.exists(os.path.join(tree, 'tools', 'vc6', 'build.py'))     # a checkout, not an out folder
    pairs, headers, only = [], [], []
    if by_source:
        for lib, mine, theirs in src_dirs:
            for root, _, files in os.walk(mine):
                for name in files:
                    if not name.lower().endswith(('.cpp', '.c', '.h', '.hpp', '.inl')):
                        continue
                    p = os.path.join(root, name)
                    q = os.path.join(theirs, os.path.relpath(p, mine))
                    if not os.path.exists(q):
                        only.append(os.path.relpath(p, REPO))
                        continue
                    if open(p, 'rb').read() == open(q, 'rb').read():
                        continue
                    if not name.lower().endswith(('.cpp', '.c')):
                        headers.append(os.path.relpath(p, REPO))
                        continue
                    key = (lib, os.path.splitext(name)[0].lower())
                    if key not in ours:
                        continue
                    s1 = os.path.join(s1out, lib, 'obj', os.path.basename(ours[key]))
                    if not os.path.exists(s1):
                        raise SystemExit(f'--stage1 {tree}: {os.path.relpath(p, REPO)} differs but {s1} is not built '
                                         f'(build.py build --lib {lib} in that tree first)')
                    pairs.append((s1, ours[key]))
        if headers:
            raise SystemExit(f'--stage1 {tree}: headers differ ({", ".join(headers[:5])}): the objects including '
                             'them cannot be told by source')
        if only:
            print(f'--stage1: {len(only)} source file(s) only in our tree, linked as ours in stage 1 '
                  f'({", ".join(only[:3])})')
    else:
        for (lib, _), f in sorted(ours.items()):
            s1 = os.path.join(s1out, lib, 'obj', os.path.basename(f))
            if os.path.exists(s1) and _obj_body(s1) != _obj_body(f):
                pairs.append((s1, f))
    if not pairs:
        raise SystemExit(f'--stage1 {stage1}: no object of the exact order differs from ours')
    return pairs


STUBS_DIR = 'stubs'
LINK_LIBS = ['app', 'wwshade', 'ww3d2', 'wwaudio', 'wwsaveload', 'wwmath', 'wwlib', 'wwdebug']
LINK_SYS = ['LIBCMT.LIB', 'LIBCPMT.LIB', 'OLDNAMES.LIB', 'KERNEL32.LIB', 'USER32.LIB', 'GDI32.LIB',
            'ADVAPI32.LIB', 'OLE32.LIB', 'OLEAUT32.LIB', 'UUID.LIB', 'WINMM.LIB', 'WS2_32.LIB',
            'VFW32.LIB', 'COMSUPP.LIB',                                   # D50
            'URLMON.LIB',                                                 # the client imports urlmon.dll (unknown_7e1e40.cpp)
            'sdk:d3d8.lib', 'sdk:d3dx8.lib', 'sdk:dxguid.lib', 'sdk:ddraw.lib']
# VC6 quotes C++ symbols as `"demangled text" (?mangled@@...)` and C ones as a bare `_name`; the mangled
# name is the key (group 1 or 3), the demangled text (group 2) is only for the printed summary.
UNRES = re.compile(r'error LNK20(?:01|19): unresolved external symbol (?:"([^"]*)" \((\S+?)\)|(\S+))'
                   r'(?: referenced in function (?:"[^"]*" \((\S+?)\)|(\S+)))?')


def read_objs(path, out):
    """A trial link's object list (--objs): one object file per line, a path relative to `out` (app/obj/x.obj) or
    absolute; blank lines and # comments skipped. Every file must exist and the basenames be unique (they go over
    into one directory). Returns the paths in the file's order."""
    objs, seen = [], {}
    for n, line in enumerate(open(path, encoding='utf-8'), 1):
        line = line.split('#', 1)[0].strip()
        if not line:
            continue
        f = line if os.path.isabs(line) else os.path.join(out, line)
        if not os.path.exists(f):
            raise SystemExit(f'{path}:{n}: no such object {f}')
        b = os.path.basename(f).lower()
        if b in seen:
            raise SystemExit(f'{path}:{n}: {b} twice (also line {seen[b]})')
        seen[b] = n
        objs.append(f)
    return objs


def link_program(name, out, deploy=True, extra_link=(), tag=None, objs=(), stage1=None):
    """link_one; for a strict program (client) a compile error, an unresolved symbol or no exe fails (exit 1);
    the harness programs (clienttest, udpreplay, ...) get the summary back and run their own gen_stubs pass.
    deploy is kept for the callers' signature: no program deploys anywhere. objs: object files put on the link
    line, in order, before the libraries (a trial link only: --objs needs --tag)."""
    if objs and not tag:
        raise SystemExit('--objs is for a trial link: give --tag')
    summary = link_one(name, out, extra_link=extra_link, trial=tag, extra_objs=objs, stage1=stage1)
    if not PROGRAMS[name].get('strict'):
        return summary
    dst = os.path.join(out, 'programs', name + ('-' + tag if tag else ''))
    if summary['cl_errors']:
        raise SystemExit(f'{name}: the program does not compile (see {dst}\\cl.log)')
    if summary['unresolved'] or not summary['exe']:
        raise SystemExit(f'{name}: the link failed, {len(summary["unresolved"])} unresolved (see {dst}\\link.log)')
    return summary


def link_one(name, out, extra_srcs=(), force=False, extra_objs=(), extra_link=(), trial=None, stage1=None):
    """Under the VM's lock (vc6.vm_lock, TL3): the VM folder link_<name>, its .tar and the exact link's subst E:
    are one per VM, so two processes on one VM must not share them. _link_one says what it does."""
    with vc6.vm_lock():
        return _link_one(name, out, extra_srcs, force, extra_objs, extra_link, trial, stage1)


def _link_one(name, out, extra_srcs=(), force=False, extra_objs=(), extra_link=(), trial=None, stage1=None):
    """Compile a program and the stubs in the VM and link them against out/<lib>/<lib>.lib,
    out/mss32/mss32.lib and the system libraries. Writes out/programs/<name>/: <name>.exe,
    <name>.map, cl.log, link.log, summary.json (unresolved symbols, stubs linked). extra_link: linker
    options added after ours (a later /incremental or /opt wins); trial: write to out/programs/<name>-<trial>/
    instead, so a trial link (tools/re/imagediff.py) leaves the one client build alone. stage1: client-exact's
    two-stage link (stage1_objects)."""
    prog = PROGRAMS[name]
    exact = prog.get('exact')
    if stage1 and not exact:
        raise SystemExit('--stage1 is for client-exact only')
    pairs = stage1_objects(out, stage1) if stage1 else []
    link_sys = [EXACT_SYS_REPLACE.get(n, n) for n in LINK_SYS] if exact else LINK_SYS
    if exact:
        extra_objs = list(extra_objs) or exact_objects(out)
        exact_res, exact_mss = exact_inputs(out)
    pdir = os.path.join(REPO, prog['dir']) if prog.get('dir') else None
    srcs = sorted(os.path.join(pdir, f) for f in os.listdir(pdir) if f.lower().endswith(('.cpp', '.c'))) if pdir else []
    srcs += list(extra_srcs)
    if os.environ.get('ENB_CALLCOUNT') and name == 'client':      # the call-count build's _penter (callcount.py)
        srcs.append(CALLCOUNT_SRC)
        extra_srcs = list(extra_srcs) + [CALLCOUNT_SRC]
    sdir = os.path.join(REPO, STUBS_DIR)
    stubs = sorted(os.path.join(sdir, f) for f in os.listdir(sdir) if f.lower().endswith(('.cpp', '.c'))) \
        if os.path.isdir(sdir) and prog.get('stubs', True) else []
    libs = [os.path.join(out, l, l + '.lib') for l in prog.get('libs', LINK_LIBS)]
    libs.append(exact_mss if exact else os.path.join(out, MSS32))
    libs += [os.path.join(out, l) for l in prog.get('need', [])] + list(prog.get('extra_libs', []))
    missing = [l for l in libs if not os.path.exists(l)]
    if os.path.exists(os.path.join(out, AUTHLOGIN)) and os.path.join(out, AUTHLOGIN) not in libs:
        libs.append(os.path.join(out, AUTHLOGIN))
    if missing:
        raise SystemExit('build the libraries first (build.py; mkmss32.py lib; mkauthlogin.py; mkbinkw32.py lib): missing '
                         + ', '.join(missing))
    app_dirs = [d for d, _, _ in os.walk(I.dest('app'))]
    # app\packets ahead of the tree's list, as the app compile has it (vc6.ALIAS_PACKETS): a program that includes
    # an app header whose <pk.h> is the packets' one would otherwise find wwlib's (the public-key pk.h)
    first = [os.path.join(I.dest('app'), 'packets')]
    incs = [vc6.under_root(i) for i in first + I.tree_includes() + app_dirs + [d for d in (pdir, sdir) if d]]
    extra_dirs = sorted({os.path.dirname(f) for f in extra_srcs})
    vc6.sync([d for d in (pdir, sdir) if d] + extra_dirs + [f for f, _ in incs] + checked_flags()[0] + I.late_sync())
    work = f'{vc6.WORK}\\link_{name}'
    vc6.run_bat([f'if exist "{work}" rmdir /s /q "{work}"', f'mkdir "{work}\\obj"', f'mkdir "{work}\\stubobj"',
                 f'mkdir "{work}\\libs"'])
    # the libraries go over as one tar
    tag = vc6._tag()
    local_tar = os.path.join(os.environ.get('TEMP', '.'), f'enb_link_{name}_{tag}.tar')
    with tarfile.open(local_tar, 'w') as tar:
        for l in list(libs) + list(extra_objs) + ([exact_res] if exact else []):
            tar.add(l, arcname=os.path.basename(l))
        for s1, _ in pairs:
            tar.add(s1, arcname='s1/' + os.path.basename(s1))
        for n in link_sys:
            if n.startswith('sdk:'):
                tar.add(os.path.join(SDK_LIB, n[4:]), arcname=n[4:])
    vc6.scp(local_tar, vc6.remote(f'{work}\\libs.tar'))
    os.remove(local_tar)

    def rsp(flags, files, objdir, defines):
        cmd = [flags] + [f'/I "{f}"' for f, _ in incs] + [f'/D "{d}"' for d in defines] + checked_flags()[1]
        return '\r\n'.join(cmd + [f'/Fo"{work}\\{objdir}\\\\"'] + [f'"{vc6.under_root(f)[0]}"' for f in files]) + '\r\n'

    lines = [f'cd /d "{work}\\libs"', 'tar -xf ..\\libs.tar', 'del ..\\libs.tar', f'cd /d "{work}"']
    for tag2, flags, files, objdir, defines in (
            ('cl', prog['flags'], srcs, 'obj', prog.get('defines', vc6.DEFAULT_DEFINES)),
            ('stubs', I.LIB_FLAGS['ww3d2'] + ' /GX', stubs, 'stubobj', vc6.DEFAULT_DEFINES)):
        if not files:
            continue
        local = os.path.join(os.environ.get('TEMP', '.'), f'enb_link_{name}_{tag2}_{tag}.rsp')
        open(local, 'w', newline='').write(rsp(flags, files, objdir, defines))
        vc6.scp(local, vc6.remote(f'{work}\\{tag2}.rsp'))
        os.remove(local)
        lines.append(f'cl @"{work}\\{tag2}.rsp" >> cl.log 2>&1')
    if stubs:
        lines += ['dir /b stubobj\\*.obj > stubobjs.txt 2>nul',
                  'cd stubobj', 'lib /nologo /out:..\\libs\\stubs.lib *.obj > ..\\stubslib.log 2>&1', 'cd ..',
                  'dumpbin /nologo /symbols stubobj\\*.obj > stubsyms.txt 2>&1']
    sys_names = [n.split(':')[-1] for n in link_sys] + prog.get('sys', [])
    link = ['/nologo', f'/subsystem:{prog["subsystem"]}', '/machine:ix86',
            '/incremental:yes' if exact else '/incremental:no', '/nodefaultlib',
            f'/out:{name}.exe', f'/map:{name}.map', f'/libpath:"{work}\\libs"'] + (['obj\\*.obj'] if srcs else [])
    if force:
        link.append('/force:unresolved')
    link += ['libs\\' + os.path.basename(o) for o in extra_objs]
    lib_lines = [os.path.basename(l) for l in libs] + (['stubs.lib'] if stubs else []) + sys_names
    if exact:
        named = sorted((l for l in lib_lines if l.lower() in EXACT_LIB_ORDER), key=lambda l: EXACT_LIB_ORDER.index(l.lower()))
        present = {l.lower(): l for l in named}
        named = [x for l in named for x in [l] + ['libs\\' + present[r] for r in EXACT_LIB_REPEAT.get(l.lower(), []) if r in present]]
        lib_lines = [l for l in lib_lines if l.lower() == 'app.lib'] + named + \
            [l for l in lib_lines if l.lower() != 'app.lib' and l.lower() not in EXACT_LIB_ORDER]
        link += ['libs\\' + os.path.basename(exact_res)]
    link += lib_lines
    if exact:
        link += [f for f in EXACT_FLAGS if not f.startswith('/incremental')]
    link += list(extra_link)
    local = os.path.join(os.environ.get('TEMP', '.'), f'enb_link_{name}_link_{tag}.rsp')
    open(local, 'w', newline='').write('\r\n'.join(link) + '\r\n')
    vc6.scp(local, vc6.remote(f'{work}\\link.rsp'))
    os.remove(local)
    if exact:
        # the long import format (LIB /CONVERT: retail's e_lfanew, binary.md §5.3 lo3), and E: mapped to a folder of
        # the work directory so /pdb: can write retail's path (the NB10 record holds it)
        lines += [f'cd /d "{work}\\libs"', f'lib /nologo /convert {os.path.basename(exact_mss)} > ..\\convlib.log 2>&1',
                  f'cd /d "{work}"', 'subst E: /d >nul 2>&1',
                  'mkdir pdbroot\\' + os.path.dirname(EXACT_PDB)[3:], 'subst E: "%CD%\\pdbroot"']
    # the exact link (both stages, on the workstation) runs mkenbcrt.py's LINK.EXE: msvcrt.dll 6.0's qsort, as retail's
    # link machine had, gives the IAT retail's order (C30, binary.md 5.15); every other link keeps the installed one
    linker = 'link'
    if exact:
        if vc6.LOCAL:
            import mkenbcrt
            linker = '"%s"' % mkenbcrt.linker()
        else:
            print(f'{name}: linked in the VM with the installed LINK.EXE (msvcrt.dll 7.0\'s qsort): the IAT order is '
                  'not retail\'s (mkenbcrt.py makes the exact link\'s LINK.EXE on the workstation only)')
    if pairs:
        objs1 = [os.path.basename(f) for _, f in pairs]
        lines += [f'cd /d "{work}\\libs"', 'mkdir s2'] + [f'move /y {b} s2\\{b} >nul' for b in objs1] + \
                 [f'copy /y s1\\{b} {b} >nul' for b in objs1] + \
                 [f'cd /d "{work}"', f'{linker} @link.rsp > link1.log 2>&1', f'copy /y {name}.map stage1.map >nul', f'copy /y {name}.exe stage1.exe >nul',
                  'ping -n 2 127.0.0.1 >nul',     # a second apart, so the stamps tell an update from a full link
                  f'cd /d "{work}\\libs"'] + \
                 [f'copy /y s2\\{b} {b} >nul && copy /b {b} +,, >nul' for b in objs1] + [f'cd /d "{work}"']
    lines += [f'{linker} @link.rsp > link.log 2>&1']
    if exact:
        # the converted library comes back for dsp.py's exact project (out/mss32/exact/mss32.lib)
        lines += ['subst E: /d >nul 2>&1', f'copy /y libs\\{os.path.basename(exact_mss)} mss32_long.lib >nul']
    lines += [f'tar -cf ..\\link_{name}.tar *.log *.map *.exe *.txt' + (' mss32_long.lib' if exact else '') + ' 2>nul']
    vc6.run_bat(lines)
    dst = os.path.join(out, 'programs', name + ('-' + trial if trial else ''))
    os.makedirs(dst, exist_ok=True)
    for f in os.listdir(dst):
        if f.lower().endswith(('.exe', '.map', '.log')) and f.lower() not in ('vidtest.log', 'stubs.log'):
            os.remove(os.path.join(dst, f))
    tar = os.path.join(dst, 'link.tar')
    vc6.scp(vc6.remote(f'{vc6.WORK}\\link_{name}.tar'), tar)
    with tarfile.open(tar) as t:
        t.extractall(dst)
    os.remove(tar)
    if pairs and os.path.exists(os.path.join(dst, name + '.exe')):
        link = imagediff.link_state(os.path.join(dst, name + '.exe'))
        kind = {'incremental': 'incremental', 'full': 'a FULL link (the .ilk was not used)', 'unknown': 'unknown'}
        print(f'{name}: two-stage link, stage 1 with {len(pairs)} object(s) of {stage1} '
              f'({", ".join(os.path.basename(f) for _, f in pairs[:6])}); stage 2 {kind[link["stage2"]]}'
              + (f': {link["why"]}' if link['why'] else ''))
    if exact and os.path.exists(os.path.join(dst, 'mss32_long.lib')):
        os.replace(os.path.join(dst, 'mss32_long.lib'), exact_mss)
    vc6.ssh(f'cmd /c rmdir /s /q "{work}" & del "{vc6.WORK}\\link_{name}.tar"', check=False)
    if os.path.exists(os.path.join(dst, 'stubsyms.txt')):
        os.makedirs(os.path.join(out, 'stubs'), exist_ok=True)
        os.replace(os.path.join(dst, 'stubsyms.txt'), os.path.join(out, 'stubs', 'symbols.txt'))
    return link_summary(name, dst, stubs)


def link_summary(name, dst, stubs):
    log = open(os.path.join(dst, 'link.log'), encoding='latin1').read()
    cl = open(os.path.join(dst, 'cl.log'), encoding='latin1').read() if os.path.exists(os.path.join(dst, 'cl.log')) else ''
    unres = collections.OrderedDict()
    demangled = {}
    for m in UNRES.finditer(log):
        sym = m.group(2) or m.group(3)
        if m.group(1):
            demangled[sym] = m.group(1)
        unres.setdefault(sym, set())
        if m.group(4) or m.group(5):
            unres[sym].add(m.group(4) or m.group(5))
    # stub objects the linker pulled: the map's per-section contributions name `stubs.lib:x.obj`
    mapf = os.path.join(dst, name + '.map')
    pulled = set()
    if os.path.exists(mapf):
        for line in open(mapf, encoding='latin1'):
            for m in re.finditer(r'stubs:(\w+)\.obj', line):
                pulled.add(m.group(1) + '.obj')
    exe = os.path.join(dst, name + '.exe')
    summary = {'program': name, 'exe': os.path.exists(exe), 'exe_size': os.path.getsize(exe) if os.path.exists(exe) else 0,
               'cl_errors': [l.strip() for l in cl.splitlines() if ' error ' in l][:30],
               'link_errors': [l.strip() for l in log.splitlines() if 'error' in l.lower() and 'LNK2001' not in l
                               and 'LNK2019' not in l][:30],
               'link_warnings': [l.strip() for l in log.splitlines() if 'warning' in l.lower()][:30],
               'unresolved': {s: sorted(v)[:5] for s, v in unres.items()},
               'stub_objects': [os.path.basename(s) for s in stubs], 'stub_objects_linked': sorted(pulled)}
    json.dump(summary, open(os.path.join(dst, 'summary.json'), 'w', newline='\n'), indent=1)
    print(f"{name}: exe {'written, ' + format(summary['exe_size'], ',') + ' bytes' if summary['exe'] else 'NOT written'}; "
          f"{len(unres)} unresolved; {len(summary['cl_errors'])} compile errors; stub objects linked: "
          f"{', '.join(sorted(pulled)) or 'none'}")
    for e in summary['cl_errors'][:10]:
        print('  cl:', e[:200])
    for s in list(unres)[:60]:
        print('  unresolved:', s, ('(' + demangled[s][:80] + ')') if s in demangled else '',
              ' <- ', ', '.join(sorted(unres[s])[:2]))
    for e in summary['link_errors'][:10]:
        print('  link:', e[:200])
    return summary


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('command', nargs='?', default='build', choices=['build', 'unresolved', 'link'])
    ap.add_argument('--program', action='append', choices=list(PROGRAMS), help='link: the programs (default all)')
    ap.add_argument('--lib', action='append', choices=ORDER, help='build only these libraries')
    ap.add_argument('--out', default=os.path.join(REPO, 'build'))
    ap.add_argument('--report', default=os.path.join(REPO, '.work', 'milestones', 'l1', 'unresolved.txt'))
    ap.add_argument('--pool', type=int, metavar='K', help='lease K VMs from pool.py, release after')
    ap.add_argument('--holder-pid', type=int)
    ap.add_argument('--link-flag', action='append', default=[], metavar='OPT',
                    help='link: a linker option added after ours, e.g. --link-flag=-incremental:yes (repeatable; with --tag; write - for /: Git Bash turns a leading / into a path)')
    ap.add_argument('--objs', metavar='LIST', help='link: a file listing object files (relative to --out, e.g. app/obj/x.obj) put on the link line in its order before the libraries; with --tag (a trial link)')
    ap.add_argument('--tag', help='link: write to programs/<name>-TAG/ (a trial link; the one client build stays)')
    ap.add_argument('--stage1', metavar='TREE',
                    help='link client-exact in two stages (binary.md 5.15): stage 1 with the objects whose sources differ '
                         'in DIR, a built checkout of build/2004-02-05 (DIR/build/<lib>/obj/), /incremental:yes; '
                         'stage 2 ours over its .ilk, as retail\'s 2004-03-17 update (a DIR without sources: the '
                         'objects DIR/<lib>/obj/ holds in another form)')
    ap.add_argument('--no-deploy', action='store_true', help='link: no effect (no program deploys); kept for old callers')
    ap.add_argument('--allow-dirty', action='store_true',
                    help='build even if a library has uncommitted changes')
    ap.add_argument('--listings', action='store_true',
                    help='build: also write a /FAs listing (.asm) next to each object (objects unchanged); '
                         'behaudit.py args reads them')
    ap.add_argument('--incremental', action='store_true',
                    help='build, workstation mode only (ENB_VC6_LOCAL=1): compile only the sources changed since the '
                         'last --incremental build of DIR/<lib>/ (its incremental.json), the full build when a header '
                         'or a setting changed (incbuild.py); also ENB_VC6_INCREMENTAL=1')
    ap.add_argument('--no-unresolved', action='store_true',
                    help='build: skip the unresolved-symbol report after the build (~3 s; the image loop)')
    ap.add_argument('--root', help=rootguard.HELP)
    a = ap.parse_args()
    a.incremental = a.incremental or os.environ.get('ENB_VC6_INCREMENTAL') == '1'
    if a.incremental and not vc6.LOCAL and a.command == 'build':
        print('build.py: --incremental is for the workstation (ENB_VC6_LOCAL=1) only; full builds on the VM')
    rootguard.check(__file__, a.root)   # D112(4): every command writes build/ or .work/
    if a.command == 'unresolved':
        unresolved(a.out, a.report)
        return
    if a.command == 'link':
        progs = a.program or [p for p in PROGRAMS if not PROGRAMS[p].get('exact')]   # client-exact only by name
        objs = read_objs(a.objs, a.out) if a.objs else []
        if a.pool:
            with I.pool_lease(a.pool, a.holder_pid):
                for p in progs:
                    link_program(p, a.out, not a.no_deploy, a.link_flag, a.tag, objs, a.stage1)
        else:
            for p in progs:
                link_program(p, a.out, not a.no_deploy, a.link_flag, a.tag, objs, a.stage1)
        return
    libs = a.lib or ORDER
    changed = dirty(libs)
    if changed and not a.allow_dirty:
        raise SystemExit('uncommitted changes in the libraries (build the committed tree, or --allow-dirty):\n'
                         + '\n'.join(changed[:20]))
    if a.pool:
        with I.pool_lease(a.pool, a.holder_pid):
            build(libs, a.out, a.listings, a.incremental)
    else:
        build(libs, a.out, a.listings, a.incremental)
    if not a.no_unresolved:
        unresolved(a.out, a.report)


if __name__ == '__main__':
    main()
