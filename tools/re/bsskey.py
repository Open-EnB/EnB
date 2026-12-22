"""VC6's .bss key in closed form, read out of C1XX.DLL (12.00.8804), and what the client's .bss order says with it.

The order of an object's uninitialised .bss (2026-12-21; synthetic: 3,222 two-character names, 3,000 random names of
3-40 characters, 0 inversions and 0 tie violations; `validate` checks every object of the tree):
    h = 0; for each character c: h = (h >> 4) + 4 * h + c      (32 bits; C1XX 0x104084AF, the name table's hash)
    key = ((h >> 16) ^ h) & 0x3FF                              (the 16-bit form is what the name entry stores)
ascending by key, equal keys in reverse definition order (head insertion). What is hashed:
    a global or a file static      its identifier                 Lock, st_used
    a class's static member        the decorated name             ?Alpha@C1@@2HA
    a function's static, a guard   the decorated name, without the object file's leading '_':
                                   ?verts@?1??fn@@YAHH@Z@4PAHA, ?$S13@?1??fn@@YAHH@Z@4EA
Variables with an explicit zero initialiser come after that group, in definition order (D329).
So a variable the client places between two known ones has a key between theirs: a 10-bit test of its name (and, for a
function static, of the function's decorated name; for a guard, of its $S number) that needs no compile. bssorder.py
asks VC6 the same question by compiling; use it to confirm a form, this to find one.

    python tools/re/bsskey.py key NAME...                 keys of identifiers / decorated names
    python tools/re/bsskey.py validate [--build DIR]      every object's own .bss against the closed form
    python tools/re/bsskey.py diagnose [OBJ...] [--exe E] the objects whose client order differs: each variable in client
                                                          order with its key, the gap before it, and for a variable
                                                          out of order the key window the client gives it
    python tools/re/bsskey.py guards OBJ [--exe E]        the $S numbers that put each guard in its client window
    python tools/re/bsskey.py write [--exe E]             docs/data/bss-order.md and .json: diagnose as a work board
    python tools/re/bsskey.py names LO HI WORD...         which candidate names have a key in LO..HI

diagnose's `= 0 tail` line on an undecorated static is a guess: check its type (one with a constructor is never there).
A key is 10 bits: a window of w keys admits w / 1024 of all wrong names. It refutes a name well and proves one badly:
a name taken by it alone must describe the variable and is NAME 2 "order-fit" (D319).
"""
import argparse
import bisect
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)

BUCKETS = 0x400


def name_hash(name):
    """C1XX's 32-bit hash of an identifier (0x104084AF)."""
    h = 0
    for c in name.encode('latin1'):
        h = ((h >> 4) + 4 * h + c) & 0xFFFFFFFF
    return h


def key(name):
    """The .bss key of NAME (an identifier, or a decorated name starting with '?')."""
    h = name_hash(name)
    return ((h >> 16) ^ h) & (BUCKETS - 1)


def hashed_name(symbol):
    """What VC6 hashes for an object file's symbol (see the module's docstring)."""
    s = symbol[1:] if symbol.startswith('_') else symbol
    m = re.match(r'^\?([\w$]+)@@3', s)          # a global of the global scope: its identifier
    return m.group(1) if m else s


def symbol_key(symbol):
    return key(hashed_name(symbol))


def increasing(keys):
    """Indices of a longest non-decreasing subsequence of KEYS (the variables taken as rightly named)."""
    tails, at, back = [], [], [None] * len(keys)
    for i, k in enumerate(keys):
        j = bisect.bisect_right(tails, k)
        if j == len(tails):
            tails.append(k)
            at.append(i)
        else:
            tails[j], at[j] = k, i
        back[i] = at[j - 1] if j else None
    out, i = [], at[-1] if at else None
    while i is not None:
        out.append(i)
        i = back[i]
    return out[::-1]


def split_tail(keys):
    """The length of the hash-ordered head: the first descent (the zero-initialised rest stands behind it)."""
    for i in range(1, len(keys)):
        if keys[i] < keys[i - 1]:
            return i
    return len(keys)


def tail_eligible(symbol):
    """Whether SYMBOL can stand in the zero-initialised tail: not a guard or an initialiser's flag ($S<n>), and not
    of a class type by its decorated name (those have constructors); an undecorated static may be either."""
    if re.search(r'\$S\d', symbol):
        return False
    m = re.search(r'@@?[0-4]([^@]*)', symbol[1:]) if symbol.lstrip('_').startswith('?') else None
    return not re.search(r'@@?[0-4][VU]', symbol) if m else True


def fit(symbols, keys):
    """(n, keep): the best reading of a client order: SYMBOLS[:n] the hash-ordered head with KEEP its rightly placed
    members, the rest the zero-initialised tail (any order: it is definition order). The fewest head variables out of
    order win, then the shortest tail."""
    best = None
    for n in range(len(keys), 0, -1):
        if n < len(keys) and not tail_eligible(symbols[n]):
            break
        keep = increasing(keys[:n])
        cost = (n - len(keep), len(keys) - n)
        if best is None or cost < best[0]:
            best = (cost, n, keep)
    return best[1], best[2]


def windows(keys, keep):
    """{index: (lo, hi)}: for each variable not in KEEP, the keys its kept neighbours allow."""
    keep = sorted(keep)
    out = {}
    for i in range(len(keys)):
        j = bisect.bisect_left(keep, i)
        if j < len(keep) and keep[j] == i:
            continue
        out[i] = (keys[keep[j - 1]] if j else 0, keys[keep[j]] if j < len(keep) else BUCKETS - 1)
    return out


def cmd_key(a):
    for n in a.names:
        print(f'{symbol_key(n):5}  {n}')


def cmd_names(a):
    for n in a.names:
        if a.lo <= symbol_key(n) <= a.hi:
            print(f'{symbol_key(n):5}  {n}')


def cmd_validate(a):
    from bssorder import coff_bss
    objs = heads = vars_ = tail = 0
    for p in sorted(glob.glob(os.path.join(a.build, '*', 'obj', '*.obj'))):
        with open(p, 'rb') as f:
            secs = coff_bss(f.read())
        for _, size, ch, sy in secs:
            if ch & 0x1000 or len(sy) < 2:        # a COMDAT holds one variable
                continue
            ks = [symbol_key(s) for _, s, _ in sy]
            n = split_tail(ks)
            objs += 1
            vars_ += len(ks)
            heads += n == len(ks)
            tail += len(ks) - n
            if n < len(ks) and a.verbose:
                print(os.path.basename(p), n, len(ks), ' '.join(f'{s}:{k}' for (_, s, _), k in zip(sy, ks))[:600])
    print(f'{objs} objects with 2+ .bss variables ({vars_} variables): {heads} wholly in key order, '
          f'{objs - heads} with a rest after the first descent ({tail} variables: zero-initialised ones belong there)')


def client_rows(entry, pr):
    """[(client VA, our symbol, key)] of one placed object in client order."""
    _, _, _, base, syms = entry
    return sorted((pr[base + o], s, symbol_key(s)) for o, s in syms if base + o in pr)


def cmd_diagnose(a):
    import bssorder
    pr = bssorder.pairs(a.exe)
    for e in bssorder.placed_objects(a.exe, pr):
        if a.objs and e[1].lower() not in [o.lower() for o in a.objs]:
            continue
        ours, client = bssorder.object_view(e, pr)
        if len(client) < 2 or (not a.objs and bssorder.order_matches(ours, client)):
            continue
        rows = client_rows(e, pr)
        ks = [k for _, _, k in rows]
        n, keep = fit([s for _, s, _ in rows], ks)
        win = windows(ks[:n], keep)
        seen = {s for _, s, _ in rows}
        mine = [s for _, s in sorted(e[4])]
        in_tail = set(mine[split_tail([symbol_key(s) for s in mine]):])
        moves = [s for i, (_, s, _) in enumerate(rows) if (i >= n) != (s in in_tail) and i not in win]
        print(f'\n{e[0]} {e[1]}: {len(rows)} placed, {len(win)} name(s) or guard(s) off their key, '
              f'{len(moves)} on the wrong side of the zero-initialised tail')
        last = None
        for i, (va, s, k) in enumerate(rows):
            w = f'   <-- window {win[i][0]}..{win[i][1]}' if i in win else ''
            if i >= n:
                w = '   = 0 tail' + ('' if s in in_tail else ' (ours: hash-ordered; give it an explicit zero initialiser)')
            elif s in in_tail and i not in win:
                w = '   (ours: in the tail; the client has no explicit zero initialiser here)'
            print(f'  0x{va:X} {"" if last is None else "+0x%X" % (va - last):>7} {k:5}  {s}{w}')
            last = va
        for _, s in sorted(e[4]):
            if s not in seen:
                print(f'  {"(no address)":>16} {symbol_key(s):5}  {s}')


def cmd_write(a):
    import json
    import bssorder
    pr = bssorder.pairs(a.exe)
    objects, right, total = [], 0, 0
    for e in bssorder.placed_objects(a.exe, pr):
        ours, client = bssorder.object_view(e, pr)
        if len(client) < 2:
            continue
        total += 1
        if bssorder.order_matches(ours, client):
            right += 1
            continue
        rows = client_rows(e, pr)
        ks = [k for _, _, k in rows]
        n, keep = fit([s for _, s, _ in rows], ks)
        win = windows(ks[:n], keep)
        objects.append({'name': e[1], 'lib': e[0], 'variables': [
            {'client': f'0x{va:X}', 'symbol': s, 'key': k, 'tail': i >= n, 'window': win.get(i)}
            for i, (va, s, k) in enumerate(rows)]})
    data = os.path.join(REPO, 'docs', 'data')
    with open(os.path.join(data, 'bss-order.json'), 'w', encoding='utf-8', newline='\n') as f:
        json.dump({'right': right, 'total': total, 'objects': objects}, f, indent=1)
        f.write('\n')
    out = ["# Objects whose `.bss` is not in the client's order", '',
           'Generated by `tools/re/bsskey.py write` (never edit by hand).', '',
           f"**{right} of {total} objects** have the client's order. Each object below is one work item "
           '(`python tools/claims.py claim bss NAME`).', '',
           "VC6 orders these variables by a 10-bit key of the name (`bsskey.py`'s docstring), so each misplaced one has a key",
           'window. A fix is one of: the name the client had (it must describe the variable, D319), the `$S` number of a guard',
           '(a static member or an initialiser more or less before it), or an explicit zero initialiser for a plain variable in',
           'the tail. `python tools/re/bsskey.py names LO HI WORD...` tests names without the client or VC6.', '']
    for o in sorted(objects, key=lambda o: sum(v['window'] is not None for v in o['variables'])):
        out += [f'## {o["name"]} ({o["lib"]})', '', '| Client | Key | Window | Variable |', '|---|---|---|---|']
        for v in o['variables']:
            w = f'**{v["window"][0]}..{v["window"][1]}**' if v['window'] else 'zero-initialised tail' if v['tail'] else ''
            out.append(f'| {v["client"]} | {v["key"]} | {w} | `{v["symbol"][:150]}` |')
        out.append('')
    with open(os.path.join(data, 'bss-order.md'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(out))
    print(f'{right} of {total} objects in order; {len(objects)} on the board')


def cmd_guards(a):
    import bssorder
    pr = bssorder.pairs(a.exe)
    rows = client_rows(bssorder.find_entry(a.obj, a.exe, pr), pr)
    ks = [k for _, _, k in rows]
    n = fit([s for _, s, _ in rows], ks)[0]
    rows, ks = rows[:n], ks[:n]
    plain = [i for i, r in enumerate(rows) if '$S' not in r[1]]
    keep = {plain[j] for j in increasing([ks[i] for i in plain])}
    win = windows(ks, keep)
    for i, (va, s, k) in enumerate(rows):
        m = re.search(r'\$S(\d+)', s)
        if m:
            lo, hi = win[i]
            n = int(m.group(1))
            fit = [d for d in range(-a.max, a.max + 1)
                   if n + d > 0 and lo <= symbol_key(s.replace(m.group(0), f'$S{n + d}', 1)) <= hi]
            print(f'0x{va:X} {s} window {lo}..{hi}; shifts that fit: {" ".join("%+d" % d for d in fit)}')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    exe = os.path.join(REPO, 'build', 'programs', 'client-exact', 'client-exact.exe')
    p = sub.add_parser('key')
    p.add_argument('names', nargs='+')
    p = sub.add_parser('names')
    p.add_argument('lo', type=int)
    p.add_argument('hi', type=int)
    p.add_argument('names', nargs='+')
    p = sub.add_parser('validate')
    p.add_argument('--build', default=os.path.join(REPO, 'build'))
    p.add_argument('--verbose', action='store_true')
    p = sub.add_parser('diagnose')
    p.add_argument('objs', nargs='*')
    p.add_argument('--exe', default=exe)
    p = sub.add_parser('write')
    p.add_argument('--exe', default=exe)
    p = sub.add_parser('guards')
    p.add_argument('obj')
    p.add_argument('--max', type=int, default=40)
    p.add_argument('--exe', default=exe)
    a = ap.parse_args()
    globals()['cmd_' + a.cmd](a)


if __name__ == '__main__':
    main()
