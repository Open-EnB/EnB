"""Linkage and virtuals against retail's thunk table and vtables (IMG2, run 2026-12-09-day; IMG's thunkdiff /
vtslots made a tool).

The client was linked /INCREMENTAL: every function with external linkage is reached through a five-byte
`jmp rel32` thunk at the start of .text, a file-static one through none (binary.md §5). So, for each function
paired between retail and our trial link (symbols.json's name against our map's, unique on both sides):

  static   ours has a thunk, retail none: retail's function has internal linkage (file-static, or an inline
           whose out-of-line copy the caller's object owns); ours is external
  extern   retail has a thunk, ours none: the reverse

And each vtable both images hold (??_7 names), slot by slot (targets through the thunks), up to the shorter of
the two (each ends at the next symbol of its image):

  pure      retail's slot is _purecall, ours is a body: the virtual is pure in the client
  notpure   ours is _purecall, retail's slot is a body
  override  the slot holds another function than ours: retail's target pairs with our function Y (often the base
            class's: the derived class has no override) while our slot holds X; or our X pairs with another retail
            address than the slot's
  differ    (--differ) both targets named, no name shared, neither pairing settles it: mostly naming (identical
            template copies named for another instance, access or const in the name), a lead for sigaudit

Each row is a lead, not a verdict: symbols.json may name a retail vtable or function wrongly (NavLineClass's table
0xAE8754 is Unknown_466920Class's), and an app copy of a library inline is named for the first class that used it.

Coordinator's evidence rules (D246, run 2026-12-09-day): a retail app function with no thunk has internal
linkage; a retail slot at _purecall is a pure virtual; a slot holding the base's function means no override.
Give it the exact build (build.py link --program client-exact), whose map lists every public and static:

    python tools/re/linkcheck.py [--ours build/programs/client-exact/client-exact.exe] [--all] [--tsv FILE]

--all also prints the library region's rows (retail >= 0x8C1B64); by default only the app's.
"""
import argparse
import bisect
import collections
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clientimage  # noqa: E402

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SYMBOLS = os.path.join(REPO, 'docs', 'data', 'symbols.json')
EXACT = os.path.join(REPO, 'build', 'programs', 'client-exact', 'client-exact.exe')
LIB_LO = 0x8C1B64                                 # retail's library region starts here (binary.md §5)
MAPLINE = re.compile(r'^ (\d{4}):([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8}) (.)(?: (.))?\s+(\S+)?')


def read_map(path):
    """[(va, name, member, section number)] of a link map's publics and statics."""
    out = []
    for line in open(path, encoding='latin1'):
        m = MAPLINE.match(line)
        if m and m.group(1) != '0000':
            out.append((int(m.group(4), 16), m.group(3), m.group(7) or '', int(m.group(1))))
    return out


class Image:
    def __init__(self, img):
        self.img = img
        self.thunks = img.incremental_thunks()           # thunk va -> target
        self.targets = set(self.thunks.values())
        lo, hi, _ = img.section('.text')
        self.text = (lo, hi)

    def code(self, va):
        return va is not None and self.text[0] <= va < self.text[1]

    def slot(self, va):
        try:
            v = self.img.u32(va)
        except Exception:
            return None
        return self.thunks.get(v, v) if self.code(v) else None


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--ours', default=EXACT)
    ap.add_argument('--map', help='default: the exe with .map')
    ap.add_argument('--client', default=clientimage.DEFAULT_CLIENT)
    ap.add_argument('--all', action='store_true', help='library region rows too')
    ap.add_argument('--tsv', help='write every row here')
    ap.add_argument('--differ', action='store_true',
                    help='also slots whose two targets are named and share no name, neither pairing (mostly naming)')
    a = ap.parse_args()
    mapf = a.map or os.path.splitext(a.ours)[0] + '.map'
    R = Image(clientimage.ClientImage(a.client))
    O = Image(clientimage.ClientImage(a.ours, check=False))

    syms = json.load(open(SYMBOLS))
    rname = collections.defaultdict(set)              # retail va -> names
    raddrs = collections.defaultdict(set)             # name -> retail vas
    rvt = {}
    for s in syms:
        va = int(s['address'], 16)
        if s.get('kind') == 'function':
            rname[va].add(s['symbol']); raddrs[s['symbol']].add(va)
        elif s.get('kind') == 'vtable':
            rvt[s['symbol']] = va
    rbounds = sorted(int(s['address'], 16) for s in syms)

    rows = read_map(mapf)
    oname = collections.defaultdict(list)             # our va -> names
    omember = {}
    oaddrs = collections.defaultdict(set)
    ovt = {}
    for va, n, m, sec in rows:
        oname[va].append(n); omember.setdefault(va, m); oaddrs[n].add(va)
        if n.startswith('??_7'):
            ovt[n] = va
    obounds = sorted({va for va, _, _, _ in rows})

    # Function pairs: a name one address on each side.
    r2o, o2r = {}, {}
    for n, vas in raddrs.items():
        ov = oaddrs.get(n)
        if len(vas) == 1 and ov and len(ov) == 1:
            r, o = next(iter(vas)), next(iter(ov))
            if O.code(o):
                r2o[r] = o; o2r[o] = r
    rpure = next(iter(raddrs.get('__purecall', {0})))
    opure = next(iter(oaddrs.get('__purecall', {0})))

    out = []
    for r, o in sorted(r2o.items()):
        rt, ot = r in R.targets, o in O.targets
        if rt != ot:
            out.append(('extern' if rt else 'static', r, o, omember.get(o, ''), oname[o][0], ''))

    def nxt(bounds, va):
        i = bisect.bisect_right(bounds, va)
        return bounds[i] if i < len(bounds) else va + 4 * 400

    for name in sorted(set(rvt) & set(ovt)):
        rv, ov = rvt[name], ovt[name]
        n = min((nxt(rbounds, rv) - rv) // 4, (nxt(obounds, ov) - ov) // 4)
        for k in range(n):
            rs, os_ = R.slot(rv + 4 * k), O.slot(ov + 4 * k)
            if rs is None or os_ is None:
                break
            kind = None
            if rs == rpure and os_ != opure:
                kind = 'pure'
            elif os_ == opure and rs != rpure:
                kind = 'notpure'
            elif rs != rpure and os_ != opure:
                mine = set(oname.get(os_, []))
                theirs = rname.get(rs, set())
                if rs in r2o and r2o[rs] != os_ and not (mine & theirs):
                    kind = 'override'
                elif theirs and mine and not (mine & theirs) and os_ in o2r and o2r[os_] != rs:
                    kind = 'override'
                elif a.differ and theirs and mine and not (mine & theirs):
                    kind = 'differ'
            if kind:
                want = oname.get(r2o[rs], [''])[0] if rs in r2o else sorted(rname.get(rs, {'?'}))[0]
                out.append((kind, rs, os_, omember.get(os_, ''), oname.get(os_, ['?'])[0],
                            f'{name} +{4 * k:#x} retail {want}'))

    if a.tsv:
        with open(a.tsv, 'w') as f:
            f.write('kind\tretail\tours\tmember\tours_name\tdetail\n')
            for k, r, o, m, n, d in out:
                f.write(f'{k}\t{r:#x}\t{o:#x}\t{m}\t{n}\t{d}\n')
    count = collections.Counter()
    for k, r, o, m, n, d in out:
        app = r < LIB_LO
        count[k, app] += 1
        if app or a.all:
            print(f'{k:8} retail {r:#x} ours {o:#x} {m:30} {n}{("  " + d) if d else ""}')
    print('pairs', len(r2o), 'vtables', len(set(rvt) & set(ovt)), 'thunks retail', len(R.thunks), 'ours', len(O.thunks))
    print('counts (app / library):', ', '.join(f'{k} {count[k, True]} / {count[k, False]}'
                                              for k in ('static', 'extern', 'pure', 'notpure', 'override', 'differ')))


if __name__ == '__main__':
    main()
