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
    python tools/re/bsskey.py classes [--all] [--exe E]   the objects whose plain guards the client numbers in the other
                                                          class (below 100, or 100 and up): no name of ours is needed
    python tools/re/bsskey.py sizes [--all] [--exe E]     how large the client's .bss of each object was: LINK gives a
                                                          contribution of S bytes a slot of S + S/5, so the spacing of
                                                          the client's objects tells S to about 4 bytes, names aside
    python tools/re/bsskey.py steps [--exe E]             where the section slides: each stretch between two objects whose
                                                          client start is known and that takes another length in the
                                                          client, with the running displacement, and #703's three addresses
    python tools/re/bsskey.py write [--exe E]             docs/data/bss-order.md and .json: diagnose as a work board
    python tools/re/bsskey.py names LO HI WORD...         which candidate names have a key in LO..HI

A variable a dynamic initialiser of our object touches is never read as zero-initialised tail. A placeholder
(Unknown_BE8C28) never bounds a window. The key of a function
static or guard hashes its function's name too: while that name is unproven the window tests both.
A key is 10 bits: a window of w keys admits w / 1024 of all wrong names. It refutes a name well and proves one badly:
a name taken by it alone must describe the variable and is NAME 2 "order-fit" (D319).
"""
import argparse
import bisect
import glob
import math
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(REPO, 'tools', 'vc6'))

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


def placeholder(symbol):
    """Whether SYMBOL's own name is one of ours for "not known" (Unknown_BE8C28): its key says nothing."""
    return bool(re.match(r'[_?]*Unknown', symbol))


def dynamic_variables(data):
    """The variables a COFF object's dynamic initialisers (_$E<n>) touch: constructed or computed at run time, so an
    explicit zero initialiser is not a form they can have."""
    nsec = struct.unpack_from('<H', data, 2)[0]
    opt = struct.unpack_from('<H', data, 16)[0]
    symp, nsym = struct.unpack_from('<II', data, 8)
    strt, names, code, i = symp + nsym * 18, {}, set(), 0
    while i < nsym:
        e = data[symp + 18 * i: symp + 18 * i + 18]
        if e[:4] == b'\0\0\0\0':
            at = strt + struct.unpack_from('<I', e, 4)[0]
            name = data[at: data.index(b'\0', at)].decode('latin1')
        else:
            name = e[:8].rstrip(b'\0').decode('latin1')
        names[i] = name
        if re.fullmatch(r'_\$E\d+', name):
            code.add(struct.unpack_from('<h', e, 12)[0])
        i += 1 + e[17]
    out = set()
    for sec in code:
        h = 20 + opt + 40 * (sec - 1)
        ptr, n = struct.unpack_from('<I', data, h + 24)[0], struct.unpack_from('<H', data, h + 32)[0]
        for j in range(n):
            out.add(names.get(struct.unpack_from('<I', data, ptr + 10 * j + 4)[0]))
    return out


def dynamic_of(entry):
    with open(entry[2], 'rb') as f:
        return dynamic_variables(f.read())


def fit(symbols, keys, dynamic=()):
    """(n, keep): the best reading of a client order: SYMBOLS[:n] the hash-ordered head with KEEP its rightly placed
    members, the rest the zero-initialised tail (any order: it is definition order). The fewest head variables out of
    order win, then the shortest tail. DYNAMIC: the variables with a run-time initialiser, which are never there."""
    best = None
    for n in range(len(keys), 0, -1):
        if n < len(keys) and (symbols[n] in dynamic or not tail_eligible(symbols[n])):
            break
        named = [i for i in range(n) if not placeholder(symbols[i])]
        keep = [named[j] for j in increasing([keys[i] for i in named])]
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
        n, keep = fit([s for _, s, _ in rows], ks, dynamic_of(e))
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


def proven_names():
    """The decorated function names the thunk order confirms (docs/data/thunk-names.tsv)."""
    import csv
    with open(os.path.join(REPO, 'docs', 'data', 'thunk-names.tsv'), encoding='utf-8', newline='') as f:
        return {r['name'] for r in csv.DictReader(f, delimiter='\t') if r['grade'].startswith('confirmed')}


def owner_function(symbol):
    """The decorated name of the function a function static or its guard belongs to, else None."""
    m = re.match(r'_\?[$\w]+@\?(?:\d|\w+@)\?(\?.*)@4', symbol)
    return m.group(1) if m else None


def cmd_classes(a):
    """Does the client's place of each object's plain guards (_$S<n>) say n < 100 or n >= 100? The two classes have
    keys 953..994 and 15..211, so this needs no name of ours to be right."""
    import bssorder
    pr, out = bssorder.pairs(a.exe), []
    for e in bssorder.placed_objects(a.exe, pr):
        rows = client_rows(e, pr)
        syms = [s for _, s, _ in rows]
        if len(syms) < 2:
            continue
        syms = syms[:fit(syms, [k for _, _, k in rows], dynamic_of(e))[0]]
        guards = [i for i, s in enumerate(syms) if re.fullmatch(r'_\$S\d+', s)]
        plain = [i for i, s in enumerate(syms) if not GUARD.search(s)]
        if not guards or not plain:
            continue
        before = sum(i < guards[0] for i in plain)
        # a wrong name lands below a guard < 100 with chance .945, below one >= 100 with about .10
        odds = before * math.log10(.10 / .945) + (len(plain) - before) * math.log10(.90 / .055)
        out.append((odds, e[0], e[1], min(int(syms[i][3:]) for i in guards), before, len(plain) - before))
    for odds, lib, name, n, before, after in sorted(out, key=lambda t: -t[0]):
        wrong = (odds > 0) != (n >= 100) and abs(odds) >= 1
        if wrong or a.all:
            print(f'{lib} {name}: first plain guard ours $S{n}; {before} variable(s) before it, {after} after: '
                  f'10^{odds:+.1f} for >= 100{"   <-- ours is in the other class" if wrong else ""}')


def contributions(build):
    """[(lib, stem, size, alignment, comdat)] of every .bss section the link places by the slot rule, in link order."""
    import bssorder
    import build as builder
    out, seen = [], set()
    for path in builder.exact_objects(build):
        lib = os.path.basename(os.path.dirname(os.path.dirname(path)))
        stem = os.path.splitext(os.path.basename(path))[0]
        with open(path, 'rb') as f:
            secs = bssorder.coff_bss(f.read())
        for _, size, ch, sy in secs:
            if not size:
                continue
            if ch & 0x1000:
                name = tuple(n for _, n, c in sy if c == 2)
                if name in seen:
                    continue
                seen.add(name)
            out.append((lib, stem, size, bssorder.alignment(ch), bool(ch & 0x1000)))
    return out


def sizes_that_fit(start, following, align, most=0x4000):
    """(lo, hi): the .bss sizes whose slot, from START, puts a section of alignment ALIGN at FOLLOWING; None if none."""
    import bssorder
    fits = [n for n in range(1, most) if (start + bssorder.slot(n) + align - 1) & ~(align - 1) == following]
    return (fits[0], fits[-1]) if fits else None


def size_rows(exe):
    """[(lib, stem, our size, (lo, hi) or None, client address, next object)]: the size the client's spacing gives each
    object's .bss. Only neighbours in the link whose every variable has a client address are compared, so both starts are
    known (they are the lowest addresses); a section between two known starts that is not theirs ends the reading."""
    import bssorder
    pr, start = bssorder.pairs(exe), {}
    for lib, stem, _, base, syms in bssorder.placed_objects(exe, pr):
        at = [pr.get(base + o) for o, _ in syms]
        if at and None not in at:
            start[(lib, stem)] = min(at)
    rows, seq = [], contributions(os.path.join(REPO, 'build'))
    for one, two in zip(seq, seq[1:]):
        a, b = start.get(one[:2]), start.get(two[:2])
        if one[4] or two[4] or a is None or b is None or not 0 < b - a < 0x8000:
            continue
        rows.append((one[0], one[1], one[2], sizes_that_fit(a, b, two[3]), a, two[1]))
    return rows


def cmd_sizes(a):
    rows = size_rows(a.exe)
    good = 0
    for lib, stem, ours, fit_, at, after in rows:
        ok = fit_ is not None and fit_[0] <= ours <= fit_[1]
        good += ok
        if a.all or not ok:
            want = f'0x{fit_[0]:X}..0x{fit_[1]:X}' if fit_ else 'no single size'
            print(f'0x{at:X} {lib} {stem}: ours 0x{ours:X}, the client\'s {want} (next: {after}){"" if ok else "   <--"}')
    print(f'{good} of {len(rows)} readable objects have the client\'s .bss size')


def step_rows(starts):
    """[(client start, [objects], step, running)] from STARTS, [(name, our start, client start or None)] in link order:
    STEP is how much longer the client's stretch from one known start to the next is than ours."""
    out, run, held = [], None, []
    last = None
    for name, ours, client in starts:
        if client is None:
            held.append(name)
            continue
        d = client - ours
        if last is not None and d != run:
            out.append((last[1], [last[0]] + held, d - run, d))
        last, run, held = (name, client), d, []
    return out


# the addresses issue #703 names, in the client: the LOGIN buffer, the interface's active view, the particles' randomizer
WATCHED = (('LOGIN buffer (udpconn)', 0xBE96B8), ('_ActiveUI', 0xBE66C0), ('Vector3Randomizer::Randomizer', 0xC40B10))


def cmd_steps(a):
    import bssorder
    pr, starts = bssorder.pairs(a.exe), []
    for lib, stem, _, base, syms in bssorder.placed_objects(a.exe, pr):
        at = [pr.get(base + o) for o, _ in syms]
        whole = at and None not in at and max(at) - min(at) < 0x8000
        starts.append((stem, base, min(at) if whole else None))
    for va, names, step, run in step_rows(starts):
        print(f'0x{va:X} {" ".join(names[:6])}{" ..." if len(names) > 6 else ""}: {step:+#x}, from there {run:+#x}')
    back = {}
    for ours, client in pr.items():
        back.setdefault(client, ours)
    for name, va in WATCHED:
        print(f'{name}: client 0x{va:X}, ours ' + (f'0x{back[va]:X} ({va - back[va]:+#x})' if va in back else 'not paired'))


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
        n, keep = fit([s for _, s, _ in rows], ks, dynamic_of(e))
        win = windows(ks[:n], keep)
        objects.append({'name': e[1], 'lib': e[0], 'variables': [
            {'client': f'0x{va:X}', 'symbol': s, 'key': k, 'tail': i >= n, 'window': win.get(i)}
            for i, (va, s, k) in enumerate(rows)]})
    proven, sizes = proven_names(), {row[:2]: row[2:4] for row in size_rows(a.exe)}
    for o in objects:
        if sizes.get((o['lib'], o['name']), (0, None))[1]:
            o['size'], o['client_size'] = sizes[(o['lib'], o['name'])]
        for v in o['variables']:
            f = owner_function(v['symbol'])
            if f:
                v['function_proven'] = f in proven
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
           'the tail (never one with a constructor or a run-time value: those stay in key order). `python tools/re/bsskey.py names',
           'LO HI WORD...` tests names without the client or VC6.', '',
           "**Name?** marks a function static or guard whose function's name the thunk order does not confirm: its key hashes that",
           'name too, so the name may be what is wrong, not the number or the variable.', '',
           "**Size** is the object's `.bss` in the client, read from the spacing of its neighbours (`bsskey.py sizes`). A guard is one",
           'byte and pads what follows it, so the right order usually brings the right size: a fix that gives both is a good one.', '']
    for o in sorted(objects, key=lambda o: sum(v['window'] is not None for v in o['variables'])):
        out += [f'## {o["name"]} ({o["lib"]})', '']
        if 'size' in o:
            lo, hi = o['client_size']
            out += [f'Size: ours 0x{o["size"]:X}, the client\'s 0x{lo:X}..0x{hi:X}'
                    f'{" (equal)" if lo <= o["size"] <= hi else ""}.', '']
        out += ['| Client | Key | Window | Name? | Variable |', '|---|---|---|---|---|']
        for v in o['variables']:
            w = f'**{v["window"][0]}..{v["window"][1]}**' if v['window'] else 'zero-initialised tail' if v['tail'] else ''
            doubt = 'yes' if v.get('function_proven') is False else ''
            out.append(f'| {v["client"]} | {v["key"]} | {w} | {doubt} | `{v["symbol"][:150]}` |')
        out.append('')
    with open(os.path.join(data, 'bss-order.md'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(out))
    print(f'{right} of {total} objects in order; {len(objects)} on the board')


def guard_fits(symbols, most):
    """([(index, (lo, hi), shifts)], uniform): for each guard of SYMBOLS (the hash-ordered head, in client order) the key
    window its rightly placed plain neighbours give and the changes of its $S number up to MOST that fit it; and the
    changes that, made to every guard alike, put the whole head in order."""
    ks = [symbol_key(s) for s in symbols]
    plain = [i for i, s in enumerate(symbols) if not GUARD.search(s)]
    win = windows(ks, {plain[j] for j in increasing([ks[i] for i in plain])})
    out = []
    for i, s in enumerate(symbols):
        if GUARD.search(s):
            lo, hi = win[i]
            out.append((i, win[i], [d for d in range(-most, most + 1)
                                    if shifted(s, d) and lo <= symbol_key(shifted(s, d)) <= hi]))
    uniform = []
    for d in range(-most, most + 1):
        moved = [shifted(s, d) for s in symbols]
        if out and None not in moved:
            keys = [symbol_key(s) for s in moved]
            if keys == sorted(keys):
                uniform.append(d)
    return out, uniform


GUARD = re.compile(r'\$S(\d+)')


def shifted(symbol, d):
    """SYMBOL with its $S number changed by D (unchanged without one); None when no such number exists."""
    m = GUARD.search(symbol)
    if not m:
        return symbol
    n = int(m.group(1)) + d
    return symbol[:m.start()] + f'$S{n}' + symbol[m.end():] if n > 0 else None


def cmd_guards(a):
    import bssorder
    pr = bssorder.pairs(a.exe)
    e = bssorder.find_entry(a.obj, a.exe, pr)
    rows = client_rows(e, pr)
    n, _ = fit([s for _, s, _ in rows], [k for _, _, k in rows], dynamic_of(e))
    guards, uniform = guard_fits([s for _, s, _ in rows[:n]], a.max)
    for i, (lo, hi), shifts in guards:
        print(f'0x{rows[i][0]:X} {rows[i][1]} window {lo}..{hi}; shifts that fit: {" ".join("%+d" % d for d in shifts)}')
    print(f'one shift for every guard that orders the whole object: {" ".join("%+d" % d for d in uniform) or "none"}')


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
    p = sub.add_parser('sizes')
    p.add_argument('--all', action='store_true')
    p.add_argument('--exe', default=exe)
    p = sub.add_parser('steps')
    p.add_argument('--exe', default=exe)
    p = sub.add_parser('classes')
    p.add_argument('--all', action='store_true')
    p.add_argument('--exe', default=exe)
    p = sub.add_parser('guards')
    p.add_argument('obj')
    p.add_argument('--max', type=int, default=40)
    p.add_argument('--exe', default=exe)
    a = ap.parse_args()
    globals()['cmd_' + a.cmd](a)


if __name__ == '__main__':
    main()
