"""Which of our types carry the wrong class key: `class X` where the client says `struct X`, or the reverse.

VC6 writes the key into every decorated name that mentions the type (PAVFoo@@ / PAUFoo@@), but not into the names of
the type's own members (??1Foo@@QAE@XZ): a type can have its destructor confirmed and every container of it off order
(NavNodeStruct, 2026-12-22). A key also moves the `.bss` place of a template's static member (docs/data/bss-order.md).

For each type that a thunk name mentions with a key, every mention is flipped at once and each slot tested:

    gain   slots off order whose flipped name lies in the near part of their window (gapguess.near_part)
    of     slots off order that mention the type (with a window)
    held   confirmed slots that mention it with our key: each speaks against the flip

    python tools/re/thunknames/keyflip.py run [--all]        the types with a gain and their chance, the shift null's best
    python tools/re/thunknames/keyflip.py show TYPE...       each slot of a type: near / miss under the flip

The chance is binomial over the slots (tier-1 access and const forms of the method are tried too, and counted), times
the number of types tested. The null shifts every near part by a random bucket offset, 200 times, and reports the best
chance a draw reached. The rename itself is a source edit (`struct` for `class`) that the app verify has to pass; the
naming pass tags it `thunk confirmed`.
"""
import argparse
import collections
import os
import random
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gapguess  # noqa: E402
from bounty import tail  # noqa: E402

MENTION = re.compile(r'(?<=[A-Z0-9@?$])([VU])((?:\?\$)?[A-Za-z_]\w*)@')
OTHER = {'V': 'U', 'U': 'V'}
METHOD = re.compile(r'^(\?\??[\w$?]+?(?:@[\w$?]+)*?@@)([AIQ])(AE|BE)')


def flip(name, typ):
    """NAME with the key of every mention of TYP turned over."""
    return re.sub(r'(?<=[A-Z0-9@?$])([VU])(?=' + re.escape(typ) + '@)', lambda m: OTHER[m.group(1)], name)


def flips(name, typ):
    """The flipped spellings of NAME: a back-reference (PAV3@) shows the key again but only a digit for the type, so where
    one with the old key is left, the name with those turned over as well."""
    out = [flip(name, typ)]
    for key in 'VU':
        if re.search(r'(?<=[A-Z0-9@?$])' + key + '(?:' + re.escape(typ) + '@)', name):
            more = re.sub(r'(?<=[A-Z])' + key + r'(?=\d@)', OTHER[key], out[0])
            if more != out[0]:
                out.append(more)
    return out


def forms(name):
    """NAME, and for a non-virtual, non-static member its other access levels and constness."""
    out = [name]
    m = METHOD.match(name)
    if m and not name.startswith(('??0', '??1', '??_')):
        out = [name[:m.start(2)] + a + c + name[m.end(3):] for a in 'QIA' for c in ('AE', 'BE')]
    return out


def collect():
    st = gapguess.State()
    off, held = collections.defaultdict(list), collections.Counter()
    good = {i for i, _ in st.anchors}
    for i, name in enumerate(st.names):
        if not name:
            continue
        types = {(m.group(1), m.group(2)) for m in MENTION.finditer(name)}
        if i in good:
            held.update(types)
            continue
        w = st.window(i)
        if w:
            for key, typ in types:
                off[key, typ].append((i, name, w[2], w[3]))
    return st, off, held


def tests(slots, typ):
    """[(slot index, the flipped forms' buckets, near_lo, near_hi, chance)]."""
    out = []
    for i, name, lo, hi in slots:
        fs = [f for n in flips(name, typ) for f in forms(n)]
        out.append((i, [gapguess.bk(f) for f in fs], lo, hi, min(1.0, len(fs) * gapguess.prob(lo, hi)), fs))
    return out


def chance(ts, shift=0):
    k = sum(any(lo <= (b + shift * (n + 1)) % gapguess.NB <= hi for b in bs)
            for n, (_, bs, lo, hi, _, _) in enumerate(ts))
    return k, tail([t[4] for t in ts], k) if k else 1.0


def cmd_run(a):
    st, off, held = collect()
    all_ts = {t: tests(s, t[1]) for t, s in off.items()}
    rows = []
    for (key, typ), ts in all_ts.items():
        k, c = chance(ts)
        if k:
            rows.append((c * len(all_ts), typ, key, k, len(ts), held[key, typ], held[OTHER[key], typ]))
    rows.sort()
    rng = random.Random(1)
    best = []
    for _ in range(200):
        s = rng.randrange(1, gapguess.NB)
        best.append(min(chance(ts, s)[1] for ts in all_ts.values()) * len(all_ts))
    best.sort()
    print(f'{len(all_ts)} types; shift null: best chance of 200 draws {best[0]:.1e}, median draw {best[100]:.1e}')
    print(f'{"type":44s} ours   gain/of  held (our key, the other)  chance x types')
    for c, typ, key, k, n, h, o in rows:
        if a.all or c < 1:
            print(f'{typ:44s} {"class " if key == "V" else "struct"} {k:4d}/{n:<4d} {h:4d} {o:4d}   {c:.1e}')


def cmd_show(a):
    st, off, held = collect()
    for want in a.types:
        for (key, typ), slots in off.items():
            if typ != want:
                continue
            print(f'{typ}: ours {"class" if key == "V" else "struct"}, confirmed slots with our key {held[key, typ]}, '
                  f'with the other {held[OTHER[key], typ]}')
            for i, bs, lo, hi, p, fs in tests(slots, typ):
                hit = [f for f, b in zip(fs, bs) if lo <= b <= hi]
                print(f'  0x{st.table[i][0]:X} -> 0x{st.table[i][1]:X} {"NEAR" if hit else "miss"} {(hit or fs)[0]}')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('run')
    p.add_argument('--all', action='store_true')
    p = sub.add_parser('show')
    p.add_argument('types', nargs='+')
    a = ap.parse_args()
    (cmd_run if a.cmd == 'run' else cmd_show)(a)


if __name__ == '__main__':
    main()
