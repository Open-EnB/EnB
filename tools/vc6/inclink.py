"""LINK 6.00's incremental update rule for .data, measured on a synthetic program with the workstation's VC6
(docs/binary.md 5.15 step 1; D313). Compiles with the app's flags (/O2 /Ob2 /GX /MT: string literals as ??_C@
COMDATs in .data), links with the exact build's options (/debug /incremental:yes /fixed:no), then recompiles one
object (a.cpp) in a changed form and links again over the .ilk. Default: three scenarios (its plain .data growing in
its slot, past it, unchanged; literals kept, dropped, changed, added) with one printed line per question (Q-pad: the
full link's slots; Q-plain: plain .data kept or moved; Q-keep / Q-new / Q-old: where each literal is, what became of
an old one's bytes). --rules: six one-change variants (positional matching, best fit), each literal's place before
and after and the changed byte ranges. Work folders under .work/inclink/ (no lock: the host install, not WORK).

    python tools/vc6/inclink.py [--rules] [--keep] [--layout]
"""
import os
import re
import shutil
import subprocess
import sys
import time

HERE = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), '.work', 'inclink')
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import vc6config  # noqa: E402
VC = vc6config.load()['vc6_root']
CL_FLAGS = '/nologo /c /MT /W3 /O2 /Ob2 /GX'
LINK_FLAGS = '/nologo /subsystem:console /machine:ix86 /incremental:yes /debug /fixed:no /map:t.map /out:t.exe'


def env_lines():
    return [f'set PATH={VC}\\Common\\msdev98\\BIN;{VC}\\VC98\\BIN;%PATH%',
            f'set INCLUDE={VC}\\VC98\\INCLUDE', f'set LIB={VC}\\VC98\\LIB']


def lits(prefix, n, width):
    """n distinct literals of about `width` characters."""
    return [f'{prefix}_{i:02d}_' + 'x' * max(0, width - len(prefix) - 4) for i in range(n)]


def obj_src(name, nints, strs, extra=''):
    body = ', '.join(f'"{s}"' for s in strs)
    return (f'int {name}_data[{nints}] = {{ {nints} }};\n'
            f'const char *{name}_strs[] = {{ {body} }};\n'
            f'int {name}_fn() {{ return {name}_data[1] + (int){name}_strs[0][0] + sizeof({name}_strs); }}\n' + extra)


MAIN = '''#include <stdio.h>
int p_fn(); int a_fn(); int q_fn(); int r_fn(); int s_fn();
int m_data[8] = { 8 };
int main() { printf("%d\\n", p_fn() + a_fn() + q_fn() + r_fn() + s_fn() + m_data[1]); return 0; }
'''


def run(work, lines, log):
    bat = os.path.join(work, 'go.bat')
    open(bat, 'w', newline='').write('\r\n'.join(['@echo off', f'cd /d "{work}"'] + env_lines() + lines) + '\r\n')
    p = subprocess.run(['cmd', '/c', bat], capture_output=True, text=True)
    open(os.path.join(work, log), 'w').write(p.stdout + p.stderr)
    return p.stdout + p.stderr


def read_map(path):
    """{symbol: (va, object)} of the .data section's public symbols (section 0003 in these links)."""
    out = {}
    for line in open(path, errors='replace'):
        m = re.match(r'\s*(\w{4}):([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)', line)
        if m:
            out[m.group(3)] = (int(m.group(4), 16), m.group(5), int(m.group(1), 16))
    return out


def data_section(exe):
    import pefile
    pe = pefile.PE(exe)
    for s in pe.sections:
        if s.Name.rstrip(b'\0') == b'.data':
            return pe.OPTIONAL_HEADER.ImageBase + s.VirtualAddress, s.get_data(), s.Misc_VirtualSize
    raise SystemExit('no .data')


def find_all(blob, base, text):
    out, i = [], 0
    while True:
        i = blob.find(text.encode() + b'\0', i)
        if i < 0:
            return out
        if i == 0 or blob[i - 1] == 0:
            out.append(base + i)
        i += 1


SCEN = {
    # name: (a v1 ints, a v2 ints) ; literal changes are the same for every scenario
    'grow_in_pad': (100, 104),
    'grow_past_pad': (100, 200),
    'same_size': (100, 100),
}

P_LITS = lits('P', 6, 12)
Q_LITS = lits('Q', 6, 30)
R_LITS = lits('R', 3, 8)
S_LITS = lits('S', 3, 8)
A_KEEP = ['A_keep_00_xxxxxxxx', 'A_keep_01_xx', 'A_keep_02_xxxxxxxxxxxxxxxxxxxxxxx', 'SHARED_with_p_and_a']
A_DROP = ['A_drop_00_xxxxxxxxxxxxxxxxxxxxxxxxxxxx', 'A_drop_01_x']
A_V1_ONLY = ['A_change_v1']
A_V2_ONLY = ['A_change_v2_longer', 'A_new_00', 'A_new_01_xxxxxxxxxxxxxxxxxxxx', 'A_new_02_' + 'y' * 100]


def scenario(name, a1, a2, keep):
    work = os.path.join(HERE, 'syn', name)
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(work)
    srcs = {
        'm.cpp': MAIN,
        'p.cpp': obj_src('p', 16, P_LITS + ['SHARED_with_p_and_a']),
        'q.cpp': obj_src('q', 250, Q_LITS),
        'r.cpp': obj_src('r', 1000, R_LITS),
        's.cpp': obj_src('s', 3, S_LITS),
    }
    a_v1 = A_KEEP[:2] + A_DROP[:1] + A_V1_ONLY + A_KEEP[2:] + A_DROP[1:]
    a_v2 = A_V2_ONLY[:1] + A_KEEP + A_V2_ONLY[1:]
    for f, t in srcs.items():
        open(os.path.join(work, f), 'w').write(t)
    open(os.path.join(work, 'a.cpp'), 'w').write(obj_src('a', a1, a_v1))
    objs = 'm.obj p.obj a.obj q.obj r.obj s.obj'
    out1 = run(work, [f'cl {CL_FLAGS} m.cpp p.cpp a.cpp q.cpp r.cpp s.cpp', f'link {LINK_FLAGS} {objs}',
                      'copy /y t.exe s1.exe >nul', 'copy /y t.map s1.map >nul'], 'stage1.log')
    if not os.path.exists(os.path.join(work, 's1.exe')):
        raise SystemExit(f'{name}: stage 1 failed:\n{out1}')
    time.sleep(2.5)   # LINK compares the objects' time stamps with the .ilk's at a second's resolution
    open(os.path.join(work, 'a.cpp'), 'w').write(obj_src('a', a2, a_v2))
    out2 = run(work, [f'cl {CL_FLAGS} a.cpp', f'link {LINK_FLAGS} {objs}',
                      'copy /y t.exe s2.exe >nul', 'copy /y t.map s2.map >nul'], 'stage2.log')
    full = 'full link' in out2.lower()
    m1, m2 = read_map(os.path.join(work, 's1.map')), read_map(os.path.join(work, 's2.map'))
    b1, d1, v1 = data_section(os.path.join(work, 's1.exe'))
    b2, d2, v2 = data_section(os.path.join(work, 's2.exe'))
    print(f'== {name}: a_data {a1} -> {a2} ints; stage 2 {"FULL link" if full else "incremental"}'
          f' ({out2.strip().splitlines()[-1] if out2.strip() else ""}); .data vsize {v1:#x} -> {v2:#x}')
    return work, m1, m2, (b1, d1), (b2, d2), full


def data_syms(m, base, size):
    return sorted((va, s, o) for s, (va, o, sec) in m.items() if base <= va < base + size)


def report_layout(m, base, blob, label):
    rows = data_syms(m, base, len(blob) + 0x100000)
    print(f'-- {label}: .data symbols (va, size to next, name, object)')
    for i, (va, s, o) in enumerate(rows):
        nxt = rows[i + 1][0] if i + 1 < len(rows) else None
        print(f'   {va:#x} {(nxt - va) if nxt else 0:6d} {s[:48]:48s} {o}')


def main():
    keep = '--keep' in sys.argv
    verbose = '--layout' in sys.argv
    for name, (a1, a2) in SCEN.items():
        work, m1, m2, (b1, d1), (b2, d2), full = scenario(name, a1, a2, keep)
        if verbose:
            report_layout(m1, b1, d1, 'stage 1')
            report_layout(m2, b2, d2, 'stage 2')
        # Q pad: gaps after each object's plain .data block (its _x_data .. next symbol)
        if name == 'grow_in_pad':
            rows = data_syms(m1, b1, len(d1) + 0x100000)
            for i, (va, s, o) in enumerate(rows):
                if re.match(r'\?[a-z]_(data|strs)@', s):
                    nxt = rows[i + 1][0] if i + 1 < len(rows) else None
                    print(f'Q-pad: stage 1 {s} at {va:#x} {nxt - va if nxt else "?"} bytes to the next symbol '
                          f'({rows[i + 1][1][:30] if nxt else ""})')
        # plain .data of a: kept?
        for s in ('?a_data@@3PAHA', '?a_strs@@3PAPBDA', '?q_data@@3PAHA', '?p_data@@3PAHA'):
            if s in m1 and s in m2:
                print(f'Q-plain: {s} {m1[s][0]:#x} -> {m2[s][0]:#x} ({"kept" if m1[s][0] == m2[s][0] else "MOVED"})')
        for t in A_KEEP + P_LITS[:1]:
            a, b = find_all(d1, b1, t), find_all(d2, b2, t)
            print(f'Q-keep: "{t[:24]}" {[hex(x) for x in a]} -> {[hex(x) for x in b]} '
                  f'({"kept" if a == b else "MOVED"})')
        for t in A_V2_ONLY:
            b = find_all(d2, b2, t)
            # what was at that place in stage 1: name the stage-1 symbol at or before it
            where = []
            for x in b:
                prev = [r for r in data_syms(m1, b1, len(d1) + 0x100000) if r[0] <= x]
                p = prev[-1] if prev else None
                off = x - b1
                was = d1[off:off + len(t) + 1] if off < len(d1) else b'(past stage 1 raw)'
                where.append(f'{x:#x} (stage 1: after {p[1][:30]}+{x - p[0]} of {p[2]}; bytes there were '
                             f'{"zero" if was.strip(bytes(1)) == b"" else repr(was[:20])})')
            print(f'Q-new: "{t[:24]}" (len {len(t) + 1}) at {where}')
        for t in A_DROP + A_V1_ONLY:
            a = find_all(d1, b1, t)
            for x in a:
                off = x - b1
                now = d2[off:off + len(t) + 1]
                state = 'kept bytes' if now == t.encode() + b'\0' else ('zeroed' if now.strip(bytes(1)) == b'' else f'reused: {now[:24]!r}')
                print(f'Q-old: "{t[:24]}" (len {len(t) + 1}) at {x:#x}: stage 2 {state}')
        if not keep:
            for f in os.listdir(work):
                if f.endswith(('.obj', '.pdb', '.ilk', '.idb', '.pch')):
                    os.remove(os.path.join(work, f))


K = ['A_k0_' + 'x' * 14, 'A_k1_xxxxxxx', 'A_k2_' + 'x' * 28, 'A_k3_' + 'x' * 34, 'A_k4_xxxxxxx']
VARIANTS = {
    'touch': (K, K),                                           # recompiled, nothing changed
    'drop_k2': (K, K[:2] + K[3:]),                             # one literal no longer referenced
    'add_first_small': (K, ['A_n0_xx'] + K),                   # a new 8-byte literal, first in source (last in obj)
    'add_last_small': (K, K + ['A_n0_xx']),                    # ... last in source (first in obj)
    'add_last_big': (K, K + ['A_n1_' + 'y' * 150]),            # a new 155-byte literal: fits only q's / r's pad
    'add_last_30': (K, K + ['A_n2_' + 'y' * 25]),              # 31 bytes
}


def go(name, v1, v2):
    work = os.path.join(HERE, 'syn', 'rule_' + name)
    shutil.rmtree(work, ignore_errors=True); os.makedirs(work)
    srcs = {'m.cpp': MAIN, 'p.cpp': obj_src('p', 16, P_LITS), 'q.cpp': obj_src('q', 250, Q_LITS),
            'r.cpp': obj_src('r', 1000, R_LITS), 's.cpp': obj_src('s', 3, S_LITS),
            'a.cpp': obj_src('a', 100, v1)}
    for f, t in srcs.items():
        open(os.path.join(work, f), 'w').write(t)
    objs = 'm.obj p.obj a.obj q.obj r.obj s.obj'
    run(work, [f'cl {CL_FLAGS} m.cpp p.cpp a.cpp q.cpp r.cpp s.cpp', f'link {LINK_FLAGS} {objs}',
                 'copy /y t.exe s1.exe >nul', 'copy /y t.map s1.map >nul'], 'stage1.log')
    time.sleep(2.5)
    open(os.path.join(work, 'a.cpp'), 'w').write(obj_src('a', 100, v2))
    out = run(work, [f'cl {CL_FLAGS} a.cpp', f'link {LINK_FLAGS} {objs}', 'copy /y t.exe s2.exe >nul'], 'stage2.log')
    b1, d1, _ = data_section(os.path.join(work, 's1.exe'))
    b2, d2, _ = data_section(os.path.join(work, 's2.exe'))
    m1 = read_map(os.path.join(work, 's1.map'))
    def where(x):
        rows = [r for r in data_syms(m1, b1, len(d1) + 0x100000) if r[0] <= x]
        return f'{rows[-1][1][:22]}+{x - rows[-1][0]}' if rows else '?'
    print(f'== {name}: {"FULL" if "full link" in out.lower() else "incremental"}')
    for t in sorted(set(v1) | set(v2)):
        a = [hex(x) for x in find_all(d1, b1, t)]
        b = [f'{x:#x} ({where(x)})' for x in find_all(d2, b2, t)]
        print(f'   {t[:6]} len {len(t) + 1:3d}: {a} -> {b}')
    diff = [i for i in range(min(len(d1), len(d2))) if d1[i] != d2[i]]
    runs = []
    for i in diff:
        if runs and i <= runs[-1][1] + 4:
            runs[-1][1] = i
        else:
            runs.append([i, i])
    print('   changed bytes: ' + ', '.join(f'{b1 + s:#x}-{b1 + e + 1:#x} ({where(b1 + s)})' for s, e in runs[:12]))


if __name__ == '__main__':
    if '--rules' in sys.argv:
        for n, (v1, v2) in VARIANTS.items():
            go(n, v1, v2)
    else:
        main()
