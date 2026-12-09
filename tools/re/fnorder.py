"""Function order survey: which functions do our objects emit in another order than client.exe has them?

    python tools/re/fnorder.py OBJDIR [--unit STEM] [--out FILE.tsv] [--list]

OBJDIR holds one library's objects. `--lib NAME` takes build/NAME/obj (build.py build) instead; with neither, every
library under build/. Needs no VM.

The linker places an object's functions in section order, so an object's order should be the client's address order.
A function is placed when symbols.json gives its symbol one address inside the unit's window: from the unit's lowest
own (non-inline, COMDAT selection 1 or no COMDAT) function to the next unit's. Functions outside the longest
increasing run of addresses are "out of order". A symbol with several client addresses in symbols.json (two
identical-code instances, or one name guessed for two bodies) is placed by its in-window address but takes no part in
the run: if it does not fit, it is listed as "ambiguous" (fix the name with symbols_named.json's `replaces` where the
thunk order shows the right one: thunknames/tryname.py ADDR --name SYMBOL). The likely cause comes from the symbol's kind alone: a lead, no proof.
Header inlines that the client has after all the unit's own functions are no matter of source order: VC6 emits them
so when the headers are in a precompiled header (wwshade's /YX, libdefs.LIB_FLAGS).
"""
import argparse
import bisect
import collections
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)


def cause(symbol):
    """The likely cause class of an out-of-order function, from its mangled name."""
    if re.match(r'\?\?_E.*@@[WO]', symbol):
        return 'adjustor thunk'
    if re.search(r'hashtable|hash_map', symbol):
        return 'hash_map instance'
    if re.match(r'\?+.*?@?\?\$(vector|list|_Tree|map|pair|deque|basic_string)@', symbol) or '@std@@YA' in symbol:
        return 'other STL instance'
    if re.match(r'\?Create_(Peek|Get|NEW)@@', symbol) or 'RefCountPtr@' in symbol[:25]:
        return 'RefCountPtr instance'
    if '?$' in symbol[:22]:
        return 'template instance'
    if re.match(r'\?\?[014]|\?\?_[GE]', symbol):
        return 'special member'
    if re.match(r'\?\w+@\w+@@[EMU]', symbol):
        return 'virtual'
    return 'plain definition or inline'


def in_order(addresses):
    """Indexes of one longest increasing run of ADDRESSES."""
    tails, idx, prev = [], [], []
    for k, a in enumerate(addresses):
        p = bisect.bisect_left(tails, a)
        prev.append(idx[p - 1] if p else None)
        if p == len(tails):
            tails.append(a)
            idx.append(k)
        else:
            tails[p], idx[p] = a, k
    keep, k = set(), idx[-1] if idx else None
    while k is not None:
        keep.add(k)
        k = prev[k]
    return keep


def read_object(path):
    """[(symbol, own)] in section order; own: not an inline or generated (pick-any) COMDAT."""
    from objmatch import CoffObject
    obj = CoffObject(path)
    return [(n, obj.own(sec)) for n, sec, _, _ in sorted(obj.functions(), key=lambda f: (f[1], f[2]))]


def symbol_addresses(path=None):
    out = collections.defaultdict(list)
    for e in json.load(open(path or os.path.join(REPO, 'docs', 'data', 'symbols.json'), encoding='utf-8')):
        if e.get('kind') not in ('thunk', 'vtable'):
            out[e['symbol']].append(int(e['address'], 16))
    return out


def survey(units, addresses):
    """UNITS {name: [(symbol, own)]} -> [(name, window start, placed, [(address, symbol)] out of order,
    [(address, symbol)] ambiguous)].

    A symbol symbols.json gives two or more addresses (identical-code COMDATs of other instances, or a name guessed
    for two bodies) is placed by its address inside the unit's window, but it does not choose the order: the
    longest increasing run is taken over the one-address symbols, and such a symbol that does not fit between its
    kept neighbours is reported as ambiguous (its in-window address may be another instance's), not out of order."""
    start = {}
    holders = collections.Counter(n for rows in units.values() for n, own in rows if own)   # _$E4 is in many units
    for name, rows in units.items():
        own = sorted(addresses[n][0] for n, o in rows if o and holders[n] == 1 and not n.startswith('_$E')
                     and len(addresses.get(n, ())) == 1)
        if own:
            start[name] = own[0]
    starts = sorted(start.values())
    out = []
    for name, lo in start.items():
        i = bisect.bisect_right(starts, lo)
        hi = starts[i] if i < len(starts) else 1 << 32
        out.append((name, lo) + place(units[name], lo, hi, addresses))
    return sorted(out, key=lambda r: (-len(r[3]), r[1]))


def place(rows, lo, hi, addresses):
    """One object's ROWS [(symbol, own)] in the window [LO, HI) -> (placed, [(address, symbol)] out of order,
    [(address, symbol)] ambiguous): survey's rule for one unit."""
    placed, multi = [], set()
    for n, _ in rows:
        if n.startswith('_$E'):
            continue
        a = [x for x in addresses.get(n, ()) if lo <= x < hi]
        if len(a) == 1:
            if len(addresses[n]) > 1:
                multi.add(len(placed))
            placed.append((a[0], n))
    single = [k for k in range(len(placed)) if k not in multi]
    keep = {single[k] for k in in_order([placed[k][0] for k in single])}
    bad, ambiguous = [], []
    for k, r in enumerate(placed):
        if k in keep:
            continue
        if k not in multi:
            bad.append(r)
            continue
        before = [placed[j][0] for j in keep if j < k]
        after = [placed[j][0] for j in keep if j > k]
        if (before and max(before) > r[0]) or (after and min(after) < r[0]):
            ambiguous.append(r)
    return len(placed), bad, ambiguous


def survey_dir(objdir, addresses):
    units = {f[:-4].lower(): read_object(os.path.join(objdir, f))
             for f in sorted(os.listdir(objdir)) if f.lower().endswith('.obj')}
    return survey(units, addresses)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('objdir', nargs='?')
    ap.add_argument('--lib', action='append', help='build/LIB/obj (repeatable)')
    ap.add_argument('--unit', help='only this unit, its functions listed')
    ap.add_argument('--list', action='store_true', help='list every out-of-order function')
    ap.add_argument('--out', help='write unit, functions out, placed, window start, causes, addresses as TSV')
    a = ap.parse_args()
    build = os.path.join(REPO, 'build')
    if a.objdir:
        dirs = [(os.path.basename(os.path.normpath(a.objdir)), a.objdir)]
    else:
        libs = a.lib or sorted(os.listdir(build) if os.path.isdir(build) else [])
        dirs = [(x, os.path.join(build, x, 'obj')) for x in libs if os.path.isdir(os.path.join(build, x, 'obj'))]
    if not dirs:
        sys.exit('fnorder: no objects (give OBJDIR, or build the library first)')
    addresses, table = symbol_addresses(), []
    for lib, path in dirs:
        rows = survey_dir(path, addresses)
        bad = [r for r in rows if r[3]]
        amb = [r for r in rows if r[4]]
        print(f'{lib}: {sum(len(r[3]) for r in bad)} of {sum(r[2] for r in rows)} placed functions out of order, '
              f'in {len(bad)} of {len(rows)} units; {sum(len(r[4]) for r in amb)} ambiguous (a symbol with '
              f'several client addresses) in {len(amb)} units')
        for name, lo, placed, out, ambiguous in rows:
            if (a.unit and name != a.unit.lower()) or not (out or ambiguous):
                continue
            kinds = '; '.join(f'{k} {n}' for k, n in collections.Counter(cause(n) for _, n in out).most_common())
            if out:
                table.append((lib, name, str(len(out)), str(placed), f'0x{lo:06X}', kinds,
                              ' '.join(f'0x{x:06X}' for x, _ in out),
                              ' '.join(f'0x{x:06X}' for x, _ in ambiguous)))
            if a.unit or a.list:
                print(f'  {name}: {len(out)} of {placed} ({kinds})' + (f', {len(ambiguous)} ambiguous' if ambiguous else ''))
                for x, n in out:
                    print(f'    0x{x:06X} {n}')
                for x, n in ambiguous:
                    print(f'    0x{x:06X} {n}  (ambiguous: {" ".join(f"0x{y:06X}" for y in addresses[n])})')
    if a.out:
        with open(a.out, 'w', encoding='utf-8', newline='\n') as f:
            f.write('library\tunit\tout_of_order\tplaced\twindow_start\tlikely_causes\taddresses\tambiguous\n')
            f.writelines('\t'.join(r) + '\n' for r in table)


if __name__ == '__main__':
    main()
