"""Makes the exact link's LINK.EXE (C30, IM4D, run 2026-12-13): a private copy of VC6's LINK.EXE 6.00 that loads
ENBCRT.dll instead of MSVCRT.dll, ENBCRT.dll's qsort being MSVCRT.dll 6.0's (binary.md §5.15).

    python tools/vc6/mkenbcrt.py def            write tools/vc6/enbcrt.def from LINK.EXE's MSVCRT.dll imports
    python tools/vc6/mkenbcrt.py build          build ENBCRT.dll and the patched LINK.EXE into WORK\\linkq (host)
    python tools/vc6/mkenbcrt.py check          say whether WORK\\linkq holds the right files
    python tools/vc6/mkenbcrt.py qsort-check [N]   N random sorts through ENBCRT.dll against idataorder.vc6_qsort

Why: LINK.EXE 6.00 sorts the import address table's contributions by DLL name with MSVCRT.dll's qsort (0x40F580),
which is not stable; the client was linked on a machine whose msvcrt.dll had VC6's qsort (the middle element as
the pivot), this workstation's and the VMs' Windows 10 / 11 msvcrt.dll 7.0 take a median of three, so our IAT
order (and every `call [__imp_X]` operand) differed from retail's (tools/vc6/idataorder.py). The exact link
(build.py link --program client-exact, both stages) runs this LINK, in place on the workstation and from a copy in
the link's work folder on a VM (made on the workstation only); every other link, the verify and the harness keep the
installed one (D286).

What it writes, outside the git tree (WORK, vc6.py's host scratch folder): LINK.EXE, the installed one with the
import name `MSVCRT.dll` (RVA 0x68CAC) spelled `ENBCRT.dll`: three bytes, nothing else (the file has no checksum
and no certificate). It refuses a LINK.EXE whose SHA-256 is not the known one, and checks the result's. ENBCRT.dll:
tools/vc6/enbcrt.c's qsort, every other import LINK.EXE takes from MSVCRT.dll forwarded to msvcrt.dll (one C runtime
for LINK and mspdb60.dll; VC6's LINK accepts a forwarder only for a name a library on the line defines: an import library made from
the forwarded names, msvcrt_fw.lib; the DLL then imports nothing). The installed VC6 files are only read.
"""
import argparse
import hashlib
import os
import random
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

LINK_SHA256 = '9672e578fdfaa43bdb8e9c16071682988665cb90bba2904bf02f6a5576d8ffbc'   # VC6 SP4's LINK.EXE 6.00.8447
PATCHED_SHA256 = 'e4c74fdccdf8f00f49db9230f3731116949102a2eece07c3d6b2077d9b5ccce9'
NAME_RVA = 0x68CAC
NAME_OFFSET = 0x68CAC          # the file offset (LINK.EXE's .idata raw data starts at its RVA)
OLD_NAME = b'MSVCRT.dll\0'
NEW_NAME = b'ENBCRT.dll\0'
SHIM = 'ENBCRT.dll'
SRC = os.path.join(HERE, 'enbcrt.c')
DEF = os.path.join(HERE, 'enbcrt.def')
CALLER_SRC = r'''#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
typedef void (__cdecl *QS)(void *, size_t, size_t, int (__cdecl *)(const void *, const void *));
static int *K;
static int __cdecl cmp(const void *a, const void *b) { int x = K[*(const int *)a], y = K[*(const int *)b]; return (x > y) - (x < y); }
int main(int argc, char **argv) {
    int n, i, *idx; HMODULE h; QS q;
    h = LoadLibraryA(argv[1]); if (!h) { printf("load failed %lu\n", GetLastError()); return 2; }
    q = (QS)GetProcAddress(h, "qsort"); if (!q) { printf("no qsort\n"); return 3; }
    while (scanf("%d", &n) == 1) {
        K = (int *)malloc(n * sizeof(int)); idx = (int *)malloc(n * sizeof(int));
        for (i = 0; i < n; i++) { scanf("%d", &K[i]); idx[i] = i; }
        q(idx, n, sizeof(int), cmp);
        for (i = 0; i < n; i++) printf("%d ", idx[i]);
        printf("\n"); fflush(stdout); free(K); free(idx);
    }
    return 0;
}
'''


class PatchRefused(Exception):
    pass


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def patch(data):
    """The patched LINK.EXE's bytes from the installed one's; PatchRefused unless they are the known LINK.EXE."""
    if sha256(data) != LINK_SHA256:
        raise PatchRefused('LINK.EXE: SHA-256 %s is not VC6 SP4\'s LINK.EXE (%s)' % (sha256(data), LINK_SHA256))
    if data[NAME_OFFSET:NAME_OFFSET + len(OLD_NAME)] != OLD_NAME:
        raise PatchRefused('LINK.EXE: no %r at 0x%X' % (OLD_NAME, NAME_OFFSET))
    out = bytearray(data)
    out[NAME_OFFSET:NAME_OFFSET + len(NEW_NAME)] = NEW_NAME
    changed = [i for i in range(len(data)) if data[i] != out[i]]
    if len(out) != len(data) or not changed or not all(NAME_OFFSET <= i < NAME_OFFSET + len(NEW_NAME) for i in changed):
        raise PatchRefused('LINK.EXE: the patch would write outside the import name')
    if PATCHED_SHA256 != '__PATCHED__' and sha256(bytes(out)) != PATCHED_SHA256:
        raise PatchRefused('patched LINK.EXE: SHA-256 %s, expected %s' % (sha256(bytes(out)), PATCHED_SHA256))
    return bytes(out)


def msvcrt_imports(link_exe):
    """LINK.EXE's imports from MSVCRT.dll, by name, in import order."""
    import pefile
    pe = pefile.PE(link_exe, fast_load=True)
    pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    names = [i.name.decode() for d in pe.DIRECTORY_ENTRY_IMPORT if d.dll.upper() == b'MSVCRT.DLL' for i in d.imports]
    pe.close()
    return names


def def_text(names):
    lines = ['; ENBCRT.dll: qsort is enbcrt.c\'s (MSVCRT.dll 6.0\'s), every other name LINK.EXE 6.00 imports from',
             '; MSVCRT.dll forwards to msvcrt.dll (written by tools/vc6/mkenbcrt.py def; binary.md 5.15)',
             'LIBRARY ENBCRT', 'EXPORTS']
    for n in names:
        lines.append('\tqsort' if n == 'qsort' else '\t%s = msvcrt.%s' % (n, n))
    return '\r\n'.join(lines) + '\r\n'


def installed_link():
    """The workstation's installed LINK.EXE (vc6config's vc6_root; only read)."""
    import vc6config
    return os.path.join(vc6config.load()['vc6_root'], 'VC98', 'BIN', 'LINK.EXE')


def out_dir():
    import vc6
    return os.path.join(vc6.WORK, 'linkq')


def source_stamp():
    # line endings aside (git may check the files out either way)
    return sha256((open(SRC, 'rb').read() + open(DEF, 'rb').read()).replace(b'\r\n', b'\n'))


def check(d=None):
    """None if d holds the right LINK.EXE and ENBCRT.dll (built from today's enbcrt.c / .def), else why not."""
    d = d or out_dir()
    link, shim, stamp = os.path.join(d, 'LINK.EXE'), os.path.join(d, SHIM), os.path.join(d, 'stamp.txt')
    if not os.path.exists(link) or not os.path.exists(shim) or not os.path.exists(stamp):
        return 'not built'
    want = patch(open(installed_link(), 'rb').read())
    if open(link, 'rb').read() != want:
        return 'LINK.EXE differs from the patched installed one'
    if open(stamp).read().strip() != source_stamp():
        return 'ENBCRT.dll built from another enbcrt.c / enbcrt.def'
    return None


def build(d=None):
    """Build ENBCRT.dll and the patched LINK.EXE into d (host only, under the machine lock)."""
    import vc6
    if not vc6.LOCAL:
        raise SystemExit('mkenbcrt: the exact link\'s LINK.EXE is made on the workstation only (ENB_VC6_LOCAL=1)')
    d = d or out_dir()
    names = msvcrt_imports(installed_link())
    if open(DEF, newline='').read().replace('\r\n', '\n') != def_text(names).replace('\r\n', '\n'):
        raise SystemExit('mkenbcrt: tools/vc6/enbcrt.def does not match LINK.EXE\'s MSVCRT.dll imports (mkenbcrt.py def)')
    with vc6.vm_lock():
        b = os.path.join(d, 'build')
        shutil.rmtree(b, ignore_errors=True)
        os.makedirs(b)
        shutil.copy(SRC, b)
        open(os.path.join(b, 'enbcrt.def'), 'w', newline='').write(def_text(names))
        # an import library naming exactly the forwarded names in msvcrt.dll: VC6's LINK accepts a forwarder only
        # for a name some library on the line defines (VC98's msvcrt.lib lacks _osver)
        open(os.path.join(b, 'msvcrt_fw.def'), 'w', newline='').write(
            'LIBRARY msvcrt\r\nEXPORTS\r\n' + ''.join('\t%s\r\n' % n for n in names if n != 'qsort'))
        lines = vc6.vc_env_lines() + [f'cd /d "{b}"',
                                      'lib /nologo /machine:ix86 /def:msvcrt_fw.def /out:msvcrt_fw.lib > build.log 2>&1',
                                      'cl /nologo /c /O2 /W3 /Zl enbcrt.c >> build.log 2>&1',
                                      'link /nologo /dll /noentry /nodefaultlib /machine:ix86 /def:enbcrt.def '
                                      f'/out:{SHIM} enbcrt.obj msvcrt_fw.lib >> build.log 2>&1']
        bat = os.path.join(b, 'build.bat')
        open(bat, 'w', newline='').write('@echo off\r\n' + '\r\n'.join(lines) + '\r\n')
        subprocess.run(['cmd', '/c', bat], capture_output=True)
        if not os.path.exists(os.path.join(b, SHIM)):
            raise SystemExit('mkenbcrt: ENBCRT.dll not built:\n' + open(os.path.join(b, 'build.log')).read()[-2000:])
        verify_shim(os.path.join(b, SHIM), names)
        shutil.copy(os.path.join(b, SHIM), os.path.join(d, SHIM))
        open(os.path.join(d, 'LINK.EXE'), 'wb').write(patch(open(installed_link(), 'rb').read()))
        open(os.path.join(d, 'stamp.txt'), 'w').write(source_stamp() + '\n')
    return d


def verify_shim(path, names):
    """ENBCRT.dll exports every name LINK.EXE imports: qsort its own, the others forwarded to msvcrt; no imports."""
    import pefile
    pe = pefile.PE(path)
    exp = {e.name.decode(): e.forwarder for e in pe.DIRECTORY_ENTRY_EXPORT.symbols}
    imports = getattr(pe, 'DIRECTORY_ENTRY_IMPORT', [])
    pe.close()
    bad = [n for n in names if n not in exp or (exp[n] is None) != (n == 'qsort') or
           (n != 'qsort' and exp[n].decode() != 'msvcrt.' + n)]
    if bad or imports:
        raise SystemExit('mkenbcrt: ENBCRT.dll exports wrong (%s) or imports %d DLL(s)' % (', '.join(bad[:5]), len(imports)))


def linker():
    """The exact link's LINK.EXE (built when missing or stale): its full path."""
    why = check()
    if why:
        print(f'mkenbcrt: {why}: building {out_dir()}', flush=True)
        build()
        why = check()
        if why:
            raise SystemExit(f'mkenbcrt: {why} after the build')
    return os.path.join(out_dir(), 'LINK.EXE')


def qsort_check(n=200, seed=1, d=None):
    """Sort n random key arrays through ENBCRT.dll's qsort (a 32-bit caller built with the host VC6) and compare
    with idataorder.vc6_qsort: the number that differ."""
    import vc6
    import idataorder
    d = d or out_dir()
    b = os.path.join(d, 'build')
    caller = os.path.join(b, 'qscall.exe')
    if not os.path.exists(caller):
        with vc6.vm_lock():
            open(os.path.join(b, 'qscall.c'), 'w').write(CALLER_SRC)
            bat = os.path.join(b, 'caller.bat')
            open(bat, 'w', newline='').write('@echo off\r\n' + '\r\n'.join(vc6.vc_env_lines() + [
                f'cd /d "{b}"', 'cl /nologo /MD /O2 qscall.c > caller.log 2>&1']) + '\r\n')
            subprocess.run(['cmd', '/c', bat], capture_output=True)
    rnd = random.Random(seed)
    tests = []
    for _ in range(n):
        size = rnd.randint(1, 300)
        k = rnd.randint(1, 6)
        tests.append([rnd.randrange(k) for _ in range(size)])
    inp = ''.join('%d %s\n' % (len(t), ' '.join(map(str, t))) for t in tests)
    out = subprocess.run([caller, os.path.join(d, SHIM)], input=inp, capture_output=True, text=True).stdout.splitlines()
    bad = 0
    for keys, line in zip(tests, out):
        want = idataorder.vc6_qsort(range(len(keys)), lambda x, y: (keys[x] > keys[y]) - (keys[x] < keys[y]))
        bad += [int(x) for x in line.split()] != want
    return bad + abs(len(out) - len(tests))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    s = p.add_subparsers(dest='cmd', required=True)
    s.add_parser('def')
    s.add_parser('build')
    s.add_parser('check')
    q = s.add_parser('qsort-check')
    q.add_argument('n', nargs='?', type=int, default=200)
    a = p.parse_args()
    if a.cmd == 'def':
        open(DEF, 'w', newline='').write(def_text(msvcrt_imports(installed_link())))
        print('wrote', DEF)
    elif a.cmd == 'build':
        print('built', build())
    elif a.cmd == 'check':
        print(check() or 'ok: %s' % out_dir())
    else:
        bad = qsort_check(a.n)
        print('%d of %d sorts differ from idataorder.vc6_qsort' % (bad, a.n))
        sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
