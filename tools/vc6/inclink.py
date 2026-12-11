"""LINK 6.00's incremental update rule for .data, measured on a synthetic program with the workstation's VC6
(docs/binary.md 5.15 step 1; D313). Compiles with the app's flags (/O2 /Ob2 /GX /MT: string literals as ??_C@
COMDATs in .data), links with the exact build's options (/debug /incremental:yes /fixed:no), then recompiles one
object (a.cpp) in a changed form and links again over the .ilk. Default: three scenarios (its plain .data growing in
its slot, past it, unchanged; literals kept, dropped, changed, added) with one printed line per question (Q-pad: the
full link's slots; Q-plain: plain .data kept or moved; Q-keep / Q-new / Q-old: where each literal is, what became of
an old one's bytes). --rules: six one-change variants (positional matching, best fit), each literal's place before
and after and the changed byte ranges. --text [NAME..]: the same for .text (the variants of TVARIANTS: functions
growing in or past their slot, shrinking, added first / last, removed, renamed, template COMDATs new or shared, two
objects recompiled), each changed function's place before and after, how stage 2 placed it (positional: the new
object's i-th function in the old i-th slot; free space: first fit; past the app region), the stage-1 pads, the
thunks retargeted or appended, and whether marked stage-1 bodies survive. Work folders under .work/inclink/ (no
lock: the host install, not WORK).

    python tools/vc6/inclink.py [--rules] [--keep] [--layout]
    python tools/vc6/inclink.py --text [NAME ...] [--keep]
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


# ---- .text (binary.md 5.15, the .text side): --text
def fn_src(name, nops, sig='int x', ret='x', fill='__asm nop'):
    """A function of about nops + 11 bytes: inline asm nops (VC6 keeps them; an ebp frame around them); fill
    '__asm _emit 0xF1' marks stage-1 bodies so their survival in the updated image can be counted."""
    body = ' '.join([fill] * nops)
    return f'int {name}({sig}) {{ {body}\n return {ret} + {len(name)}; }}\n'


def tpl_src(nops):
    body = ' '.join(['__asm nop'] * nops)
    return f'template<int N> struct tpl {{ static int f(int x) {{ {body}\n return x + N; }} }};\n'


def obj_text(prefix, sizes, extra_calls=(), tpl=None, sigs=None, fill='__asm nop'):
    """An object with functions prefix0.. of the given nop counts (None: left out) and an entry calling them all
    (no automatic inlining: every function stays a COMDAT of its own); tpl (nops, [N..]): instances tpl<N>, COMDATs
    after the object's own functions."""
    src = '#pragma auto_inline(off)\n'
    if tpl is not None:
        src += tpl_src(tpl[0])
    calls = []
    for i, n in enumerate(sizes):
        if n is None:
            continue
        sig = (sigs or {}).get(i, 'int x')
        src += fn_src(f'{prefix}{i}', n, sig, fill=fill)
        calls.append(f'{prefix}{i}(x' + (', 1' if ',' in sig else '') + ')')
    calls += list(extra_calls)
    if tpl is not None:
        for k in tpl[1]:   # through a pointer: an instance taken by address is emitted out of line
            src += f'int (*volatile {prefix}_tp{k})(int) = &tpl<{k}>::f;\n'
            calls.append(f'{prefix}_tp{k}(x)')
    src += f'int {prefix}_entry(int x) {{ return ' + ' + '.join(calls) + '; }\n'
    return src


TMAIN = '''#include <stdio.h>
int p_entry(int); int a_entry(int); int q_entry(int); int r_entry(int);
int main(int argc, char **) { printf("%d\\n", p_entry(argc) + a_entry(argc) + q_entry(argc) + r_entry(argc)); return 0; }
'''
# p: pads of about 12, 28, 56, 20 bytes (S ~ 20, 100, 200, 60) before a; q, r after it.
P_SIZES = [9, 89, 189, 49]
Q_SIZES = [289, 9, 129]
R_SIZES = [49, 49]
A_SIZES = [19, 29, 69, 19]
TVARIANTS = {
    # name: (a v1 kwargs, a v2 kwargs)
    'touch': ({}, {}),
    'grow_in': ({}, {'sizes': [19, 37, 69, 19]}),          # a1 ~40 -> ~48 bytes: its slot (64) holds it
    'grow_past': ({}, {'sizes': [19, 109, 69, 19]}),       # a1 ~40 -> ~120: beyond its slot
    'grow_huge': ({}, {'sizes': [19, 29, 69, 409]}),       # a3 ~30 -> ~420: no pad or freed slot holds it
    'add_last': ({}, {'sizes': [19, 29, 69, 19, 13]}),     # a new ~24-byte function after the others
    'add_first': ({}, {'sizes': [13, 19, 29, 69, 19], }),  # ... before them (every later one shifted by one)
    'add_tpl': ({}, {'tpl': (19, [1, 2])}),                 # two new template instances (COMDATs at the end)
    'tpl_shared': ({}, {'tpl': (19, [7])}),                 # a now also instantiates tpl<7>, which q (unchanged) has
    'shrink': ({'fill': '__asm _emit 0xF1'}, {'sizes': [19, 9, 69, 19]}),  # a1 40 -> 20; stage-1 bodies marked
    'remove': ({}, {'sizes': [19, 29, None, 19]}),         # a2 (~80) dropped
    'remove_add': ({}, {'sizes': [19, 29, None, 19, 13]}),  # a2 dropped, a new ~24 one
    'rename': ({}, {'sigs': {1: 'int x, int y'}}),          # a1's decorated name changes, same size
    'rename_grow': ({}, {'sigs': {1: 'int x, int y'}, 'sizes': [19, 45, 69, 19]}),
    'grow_short': ({}, {'sizes': [19, 45, 69, 19]}),       # a1 48 -> ~56: in its 64-byte slot, short of the rule
    'add_29': ({}, {'sizes': [19, 29, 69, 19, 23]}),       # a new ~34-byte function: which hole (first or best fit)
    'add_45': ({}, {'sizes': [19, 29, 69, 19, 45]}),       # ... ~56 bytes
    'two_new': ({}, {'sizes': [19, 29, 69, 19, 45, 23]}),  # two new: the second after the first in one hole?
    'order_miss': ({}, {'sizes': [53, 29, 69, 53]}),       # a0 and a3 (~64) miss their 48-byte slots: who is placed first
    'two_objs': ({}, {'sizes': [19, 29, 69, 53], 'q_sizes': [289, 53, 129]}),  # a3 and q1 miss: which object first
    'two_objs_aq': ({}, {'sizes': [19, 29, 69, 53], 'q_sizes': [289, 53, 129], 'apart': 'q a'}),  # q compiled 2 s before a
    'two_objs_qa': ({}, {'sizes': [19, 29, 69, 53], 'q_sizes': [289, 53, 129], 'apart': 'a q'}),  # a compiled 2 s before q
}


def text_section(exe):
    import pefile
    pe = pefile.PE(exe)
    for s in pe.sections:
        if s.Name.rstrip(b'\0') == b'.text':
            return pe.OPTIONAL_HEADER.ImageBase + s.VirtualAddress, s.get_data()[:s.Misc_VirtualSize]
    raise SystemExit('no .text')


def thunks(base, blob):
    """[(thunk va, target)] of the jmp rel32 table at the start of .text (after its int3)."""
    i, out = 0, []
    while i < len(blob) and blob[i] == 0xCC:
        i += 1
    while i + 5 <= len(blob) and blob[i] == 0xE9:
        rel = int.from_bytes(blob[i + 1:i + 5], 'little', signed=True)
        out.append((base + i, base + i + 5 + rel))
        i += 5
    return out


def text_funcs(m, base, blob):
    """{name: (va, size, object)} of the map's .text functions; size up to the last non-int3 byte before the next."""
    rows = sorted((va, s, o) for s, (va, o, sec) in m.items() if base <= va < base + len(blob))
    out = {}
    for i, (va, s, o) in enumerate(rows):
        end = rows[i + 1][0] if i + 1 < len(rows) else base + len(blob)
        j = end - base
        while j > va - base and blob[j - 1] == 0xCC:
            j -= 1
        out[s] = (va, j - (va - base), o, end - va)
    return out


def up16(n):
    return (n + 15) & ~15


def tgo(name, v1, v2, keep=False):
    work = os.path.join(HERE, 'text', name)
    shutil.rmtree(work, ignore_errors=True); os.makedirs(work)
    a1 = dict(sizes=A_SIZES); a1.update(v1)
    a2 = dict(sizes=A_SIZES); a2.update(v2)
    q2 = a2.pop('q_sizes', None)
    apart = a2.pop('apart', None)
    srcs = {'m.cpp': TMAIN, 'p.cpp': obj_text('p', P_SIZES), 'q.cpp': obj_text('q', Q_SIZES, tpl=(19, [7])),
            'r.cpp': obj_text('r', R_SIZES), 'a.cpp': obj_text('a', **a1)}
    for f, t in srcs.items():
        open(os.path.join(work, f), 'w').write(t)
    objs = 'm.obj p.obj a.obj q.obj r.obj'
    o1 = run(work, [f'cl {CL_FLAGS} m.cpp p.cpp a.cpp q.cpp r.cpp', f'link {LINK_FLAGS} {objs}',
                    'copy /y t.exe s1.exe >nul', 'copy /y t.map s1.map >nul'], 'stage1.log')
    if not os.path.exists(os.path.join(work, 's1.exe')):
        raise SystemExit(f'{name}: stage 1 failed:\n{o1}')
    time.sleep(2.5)
    open(os.path.join(work, 'a.cpp'), 'w').write(obj_text('a', **a2))
    if q2:
        open(os.path.join(work, 'q.cpp'), 'w').write(obj_text('q', q2, tpl=(19, [7])))
    if apart:
        first, second = apart.split()
        run(work, [f'cl {CL_FLAGS} {first}.cpp'], 'stage2a.log')
        time.sleep(2.5)
    o2 = run(work, [f'cl {CL_FLAGS} ' + (f'{second}.cpp' if apart else 'a.cpp' + (' q.cpp' if q2 else '')),
                    f'link {LINK_FLAGS} {objs}',
                    'copy /y t.exe s2.exe >nul', 'copy /y t.map s2.map >nul'], 'stage2.log')
    b1, t1 = text_section(os.path.join(work, 's1.exe'))
    b2, t2 = text_section(os.path.join(work, 's2.exe'))
    m1, m2 = read_map(os.path.join(work, 's1.map')), read_map(os.path.join(work, 's2.map'))
    f1, f2 = text_funcs(m1, b1, t1), text_funcs(m2, b2, t2)
    th1, th2 = thunks(b1, t1), thunks(b2, t2)
    full = 'full link' in o2.lower()
    print(f'== {name}: stage 2 {"FULL" if full else "incremental"}; thunks {len(th1)} -> {len(th2)}')
    app1 = sorted((va, s) for s, (va, *_r) in f1.items() if f1[s][2] in ('m.obj', 'p.obj', 'a.obj', 'q.obj', 'r.obj'))

    holes = []
    for s_, (va, sz, o, ext) in sorted(f1.items(), key=lambda kv: kv[1][0]):
        if o in ('m.obj', 'p.obj', 'a.obj', 'q.obj', 'r.obj') and up16(va + sz) < va + ext:
            holes.append((up16(va + sz), va + ext - up16(va + sz), s_.split('@')[0]))
    print('   stage 1 holes (pads): ' + ', '.join(f'{h:#x}:{n}({w})' for h, n, w in holes))

    def fits(sz):
        ok = [h for h in holes if h[1] >= sz]
        ff = ok[0] if ok else None
        bf = min(ok, key=lambda h: (h[1], h[0])) if ok else None
        return (f'first fit {ff[0]:#x} ({ff[1]})' if ff else 'no hole') + (f', best fit {bf[0]:#x} ({bf[1]})' if bf else '')

    def where(x):
        prev = [r for r in app1 if r[0] <= x]
        if not prev:
            return '?'
        va, s = prev[-1]
        return f'{s.split("@")[0][:12]}+{x - va}'
    aslots = sorted((va, s_) for s_, (va, sz, o, ext) in f1.items() if o == 'a.obj')
    app_end = max(va + f1[s_][3] for va, s_ in app1 if f1[s_][2] == 'r.obj')
    for s in sorted(set(f1) | set(f2), key=lambda s: (f1.get(s, f2.get(s))[0])):
        r1, r2 = f1.get(s), f2.get(s)
        if r1 and r2 and r1[0] == r2[0] and r1[1] == r2[1]:
            continue
        def d(r):
            return f'{r[0]:#x} S={r[1]} slot={r[3]} (rule {up16(r[1] + r[1] // 4)})' if r else '-'
        tag = ''
        if r2:
            k = [i for i, (va, _n) in enumerate(aslots) if va == r2[0]]
            if k:
                how = f'positional: old slot {k[0]} ({aslots[k[0]][1].split("@")[0]}, {f1[aslots[k[0]][1]][3]} bytes)'
            elif r2[0] >= app_end:
                how = f'past the app region (no free block of {r2[1]}); {fits(r2[1])}'
            else:
                how = f'free space: stage 1 {where(r2[0])}; {fits(r2[1])}'
        if r1 and r2:
            tag = 'kept' if r1[0] == r2[0] else f'MOVED, {how}'
        elif r2:
            tag = f'NEW, {how}'
        else:
            tag = 'removed: ' + ('int3' if set(t2[r1[0] - b2:r1[0] - b2 + r1[1]]) == {0xCC} else
                                 f'bytes {t2[r1[0] - b2:r1[0] - b2 + 8].hex()}')
        print(f'   {s.split("@")[0][:14]:14s} {d(r1):44s} -> {d(r2):44s} {tag}')
    # freed space of moved ones
    for s, r1 in f1.items():
        r2 = f2.get(s)
        if r2 and r1[0] != r2[0] and r1[2] == 'a.obj':
            seg = t2[r1[0] - b2:r1[0] - b2 + r1[1]]
            occupied = [x for x, (va, *_r) in f2.items() if r1[0] <= va < r1[0] + r1[3]]
            print(f'   old slot of {s.split("@")[0]}: {"int3" if set(seg) == {0xCC} else "not int3"}; now holds {occupied}')
    old = dict((t, v) for t, v in th1)
    n1 = len(th1)
    for i, (t, v) in enumerate(th2):
        if i >= n1:
            nm = [s for s, r in f2.items() if r[0] == v]
            print(f'   thunk appended {t:#x} -> {v:#x} {nm}')
        elif old.get(t) != v:
            nm1 = [s for s, r in f1.items() if r[0] == old.get(t)]
            nm2 = [s for s, r in f2.items() if r[0] == v]
            print(f'   thunk {t:#x}: {old.get(t):#x} {nm1} -> {v:#x} {nm2}')
    mark = t2.count(b'\xF1\xF1\xF1\xF1')
    if mark or 'F1' in str(a1.get('fill', '')):
        print(f'   stage-1 marker runs (F1 x4) in stage 1 .text: {t1.count(bytes([0xF1] * 4))}, in stage 2: {mark}')
    if not keep:
        for f in os.listdir(work):
            if f.endswith(('.obj', '.pdb', '.ilk', '.idb', '.pch')):
                os.remove(os.path.join(work, f))
    return work


if __name__ == '__main__':
    if '--text' in sys.argv:
        only = [a for a in sys.argv[1:] if not a.startswith('--')]
        for n, (v1, v2) in TVARIANTS.items():
            if not only or n in only:
                tgo(n, v1, v2, '--keep' in sys.argv)
    elif '--rules' in sys.argv:
        for n, (v1, v2) in VARIANTS.items():
            go(n, v1, v2)
    else:
        main()
