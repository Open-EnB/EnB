"""Current-name signature pass (S2, 2026-12-04; CN made it a tool): every symbols.json name that is not a placeholder
and sits at a thunk slot the state calls off / unnamed is tested under ONE signature edit (access, const, virtual,
static, calling convention, an int kind, pointer cv / reference, parameter / return class relatives, ...; sigeng.py
tiers A + B; `--pairs` adds pairs of edits). A hit = the edited decorated name's LINK bucket lies in the slot's near
part (gapguess.near_part), which a wrong name does with about 7 / 16,384. Expected hits = the sum of the near shares
(gapguess.prob); the null shifts every slot's candidates by one random bucket offset and counts again.

  python tools/re/thunknames/sigpass.py run [--pairs] [--out DIR] [--null K] [--symbols-only] [--refresh]
      Our signatures come from the build's objects (build/<lib>/obj: sigaudit.ours_by_address, its objmatch results
      cached in .work/sigaudit/; `--refresh` redoes them) when that exists, so a row that has been applied does not
      come back; else from symbols.json (`--symbols-only` forces it). The source used is printed.
      DIR (default .work/names/sigpass/): hits.tsv (every slot with a near hit, graded), families.tsv (class x kind x
      edit keys with 2+ hits: C(n,k) p^k x keys tried), tree.tsv (one edit over the whole tree: hits / expected /
      null), xfam.tsv (the cross-class families of XFAMS below), summary.txt (the counts and the expected false
      rows per grade); the headline is printed.
  python tools/re/thunknames/sigpass.py null [--k 20]    the shift null alone (expected false hits per tier / kind)

Grades (S2's, hits.tsv column 1): `current name holds (state stale)` (the slot's own name already lies in its near
part: the state lacks it, not a hit); `proven (class family)` (the class's key chance x keys < 1e-3);
`proven (family)` / `probable (family)` (an XFAMS pattern: cross-class, chosen after looking, so its figure is
multiplied by ~1e4 for the look-elsewhere factor); `probable (class family)` (< 0.02); `probable` (one edit, whose
kind's tree hits >= 3 and expected <= 20 % of them); `probable, tail open`; `lead` (everything else). Leads are
chance-level singles: do not apply them. Apply order and the compile rules: S2's report (an access change that
breaks a caller's compile is evidence against the row; int kinds through trybatch first).

Reuses gapguess (State, prob, bk, near_part windows), the stx state (below: the state + the current names that
already lie in their near part), dname.py (decorated-name parser / encoder) and sigeng.py (the variants).
"""
import argparse
import collections
import glob
import json
import math
import os
import re
import subprocess
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import paths  # noqa: E402
import gapguess  # noqa: E402
from gapguess import prob, bk, NB, MAXP  # noqa: E402
import dname as dn  # noqa: E402
import sigeng as eng  # noqa: E402
from linklayout import LHASH_PRIME  # noqa: E402

M32 = np.uint64(0xFFFFFFFF)
SKIP_KINDS = ('scope-hier', 'free', 'drop', 'add')

# Cross-class families (fam2.py of S2): (title, pattern on our decorated name, (kind, edit), grade if it holds).
# Chosen after looking at the single-edit hits: the figure printed is multiplied by ~1e4 for the look-elsewhere factor.
XFAMS = [
    ('virtual dtor / ??_G protected', r'^\?\?(1|_G)\w+@@UAE', ('access', 'U>M'), 'proven (family)'),
    ('ctor / dtor protected', r'^\?\?[01]\w+@@QAE', ('access', 'Q>I'), 'proven (family)'),
    ('effect ctor arg2 int', r'^\?\?0\w+EffectClass@@QAE@PAVClientClass@@IIII', ('int', 'arg I>H'), 'proven (family)'),
    ('ctor ClientClass * -> SpaceClientClass *', r'^\?\?0.*@@QAE@PAVClientClass@@',
     ('hier', 'arg ClientClass>SpaceClientClass'), 'proven (family)'),
    ('ctor SpaceClientClass * -> ClientClass *', r'^\?\?0.*@@QAE@PAVSpaceClientClass@@',
     ('hier', 'arg SpaceClientClass>ClientClass'), 'probable (family)'),
    ('interface ctor LayerClass &', r'^\?\?0\w+@@QAE@PAVUIViewClass@@PAVLayerClass@@', ('ptrref', 'arg PA>AA'),
     'proven (family)'),
    ('ctor non-const LayerClass &', r'^\?\?0.*ABVLayerClass@@', ('ptrcv', 'arg AB>AA'), 'probable (family)'),
    ('GroupInterface private', r'@GroupInterface@@Q', ('access', 'Q>A'), 'proven (family)'),
]
GRADES = ['proven (class family)', 'proven (family)', 'probable (family)', 'probable (class family)', 'probable',
          'probable, tail open', 'lead', 'current name holds (state stale)']


def nbuckets(names):
    """LINK hash bucket of many decorated names at once (numpy; equals gapguess.bk on each)."""
    L = max(len(s) for s in names)
    a = np.zeros((len(names), L), dtype=np.uint8)
    ln = np.array([len(s) for s in names])
    for i, s in enumerate(names):
        a[i, :len(s)] = np.frombuffer(s.encode('latin1'), dtype=np.uint8)
    h = np.zeros(len(names), dtype=np.uint64)
    for j in range(L):
        c = a[:, j].astype(np.uint64)
        nh = (h + ((c << np.uint64(18)) & M32) + c + ((h >> np.uint64(1)) ^ h)) & M32
        h = np.where(ln > j, nh, h)
    h = h % np.uint64(LHASH_PRIME)
    b = h % np.uint64(MAXP)
    return np.where(b < gapguess.P, h % np.uint64(2 * MAXP), b).astype(np.int64)


def hash_all(names):
    return np.concatenate([nbuckets(names[c:c + 200000]) for c in range(0, len(names), 200000)])


SOURCE = 'symbols.json'


def symbols_by_address():
    sym = collections.defaultdict(list)
    for s in json.load(open(paths.SYMBOLS)):
        if s['kind'] == 'function' and s['symbol'].startswith('?'):
            sym[int(s['address'], 16)].append(s['symbol'])
    return sym


def objects_by_address(refresh=False):
    """Our signatures from the build's objects (sigaudit.ours_by_address: the objects' exact symbols, then
    symbols.json's other names) as symbols_by_address()'s mapping, or None when build/<lib>/obj does not exist."""
    build = os.path.join(paths.REPO, 'build')
    if not glob.glob(os.path.join(build, '*', 'obj', '*.obj')):
        return None
    import sigaudit
    sym = collections.defaultdict(list)
    for a, v in sigaudit.ours_by_address(build, refresh).items():
        if a is not None and v[0].startswith('?'):
            sym[a].append(v[0])
    return sym


def choose_source(symbols_only=False, refresh=False):
    """Switch symbols_by_address() to the objects' signatures when there are any; prints the source used."""
    global SOURCE, symbols_by_address
    sym = None if symbols_only else objects_by_address(refresh)
    if sym is None:
        print('signatures: symbols.json' + (' (--symbols-only)' if symbols_only else ' (no build/<lib>/obj)'))
        return
    SOURCE = 'build objects'
    symbols_by_address = lambda: sym  # noqa: E731
    print(f'signatures: build objects (sigaudit.ours_by_address, {len(sym)} addresses; the rest from symbols.json)')


_ST = None


def stx_state():
    """gapguess.State() + the current symbols.json names that already lie in their near part (S2's stx.py): the
    state file lags the source, and those names (a few expected by chance) bound the windows too."""
    global _ST
    if _ST is not None:
        return _ST
    st = gapguess.State()
    sym = symbols_by_address()
    add = []
    for i in range(st.n - 7):
        w = st.window(i)
        if i in st.onset or not w:
            continue
        for nm in sym.get(st.table[i][1], []):
            if 'Unknown' in nm or nm == st.names[i]:
                continue
            if w[2] <= bk(nm) <= w[3]:
                add.append((i, nm))
                break
    before = len(st.ai)
    for i, nm in add:
        st.names[i] = nm
        st.how[i] = ''
    st.recompute()
    st.added = add
    print(f'stx: {len(add)} current names added; confirmed anchors {before} -> {len(st.ai)}, on {len(st.onset)}',
          file=sys.stderr)
    _ST = st
    return st


def hierarchy():
    """class -> relatives (bases up to 4 levels, then derived classes when <= 15), from the sources' declarations."""
    fs = subprocess.run(['git', 'ls-files', '*.h', '*.cpp', '*.inl'], capture_output=True, text=True,
                        cwd=paths.REPO).stdout.split()
    bases = collections.defaultdict(set)
    declared = set()
    pat = re.compile(r'^\s*(?:class|struct)\s+([A-Za-z_]\w*)\s*(?::\s*([^{;]*))?\s*(?:\{|$)', re.M)
    for f in fs:
        if f.startswith(('docs/', 'tests/', 'tools/')):
            continue
        try:
            t = re.sub(r'//.*', '', open(os.path.join(paths.REPO, f), encoding='latin1').read())
        except OSError:
            continue
        for m in pat.finditer(t):
            declared.add(m.group(1))
            if m.group(2):
                for b in m.group(2).split(','):
                    b = re.sub(r'\b(public|protected|private|virtual)\b', '', b).strip()
                    if re.fullmatch(r'[A-Za-z_]\w*', b):
                        bases[m.group(1)].add(b)
    derived = collections.defaultdict(set)
    for c, bs in bases.items():
        for b in bs:
            derived[b].add(c)
    rel = {}
    for c in declared | set(derived):
        out, front = [], [c]
        for _ in range(4):
            front = [b for x in front for b in sorted(bases.get(x, ()))]
            out += [b for b in front if b not in out and b != c]
        dv = sorted(derived.get(c, ()))
        if len(dv) <= 15:
            out += [x for x in dv if x not in out]
        if out:
            rel[c] = out
    return rel


def norm(det):
    return re.sub(r'\barg\d+ ', 'arg ', det)


def candidates(st, sym, ctx, pairs):
    """slotinfo[k] = (slot, our name, class, window); variants (names, meta=(kind, edit), sidx) over every off slot."""
    names, meta, sidx, slotinfo = [], [], [], []
    for i in range(st.n - 7):
        w = st.window(i)
        if i in st.onset or not w:
            continue
        for nm in sym.get(st.table[i][1], []):
            if 'Unknown' in nm:
                continue
            d = dn.parse(nm)
            if d is None or (d['scope'] and not isinstance(d['scope'][0], str)):
                continue
            k = len(slotinfo)
            slotinfo.append((i, nm, d['scope'][0] if d['scope'] else '(free)', w))
            seen = set()
            ss = eng.singles(d, ctx)
            forms = [(kind, norm(det), t) for kind, det, t in ss if kind not in SKIP_KINDS]
            if pairs:
                for kind, det, t in ss:
                    if kind not in eng.PAIRABLE:
                        continue
                    for k2, det2, t2 in eng.singles(t, ctx):
                        if k2 in eng.PAIRABLE:
                            a, b = sorted([(kind, norm(det)), (k2, norm(det2))])
                            forms.append((a[0] + '+' + b[0], a[1] + ' & ' + b[1], t2))
            for kind, det, t in forms:
                try:
                    s = dn.enc(t)
                except Exception:
                    continue
                if s in seen or s == nm:
                    continue
                seen.add(s)
                names.append(s)
                meta.append((kind, det))
                sidx.append(k)
            break
    return names, meta, np.array(sidx), slotinfo


def shift_null(b, sidx, nslot, nl, nh_, keyinv, nkeys, K, seed=1):
    """Mean near hits per key when every slot's candidates move by one random bucket offset (S2's null)."""
    rng = np.random.default_rng(seed)
    out = np.zeros(nkeys)
    for _ in range(K):
        sh = rng.integers(NB, size=nslot)[sidx]
        bb = (b - sh) % NB
        out += np.bincount(keyinv, weights=(bb >= nl) & (bb <= nh_), minlength=nkeys) / K
    return out


def poisson_tail(h, e):
    return sum(math.exp(-e) * e ** x / math.factorial(x) for x in range(h, h + 40))


def run(args):
    choose_source(args.symbols_only, args.refresh)
    st = stx_state()
    sym = symbols_by_address()
    ctx = dict(hier=hierarchy(), fileclasses=[])
    names, meta, sidx, slotinfo = candidates(st, sym, ctx, args.pairs)
    print('slots', len(slotinfo), 'candidates', len(names))
    b = hash_all(names)
    W = np.array([s[3] for s in slotinfo])
    nl, nh_ = W[sidx, 2], W[sidx, 3]
    near = (b >= nl) & (b <= nh_)
    ps = np.array([prob(s[3][2], s[3][3]) for s in slotinfo])
    expected = float(ps[sidx].sum())
    keys = [m for m in meta]
    uk = sorted(set(keys))
    kid = {k: j for j, k in enumerate(uk)}
    keyinv = np.array([kid[m] for m in meta])
    nullk = shift_null(b, sidx, len(slotinfo), nl, nh_, keyinv, len(uk), args.null)
    nvar = collections.Counter(sidx.tolist())
    # whole-tree table: per (kind, edit): slots tested / hit, expected, null
    kt = collections.defaultdict(float)
    kh = collections.defaultdict(set)
    ktested = collections.defaultdict(set)
    for j, m in enumerate(meta):
        k = int(sidx[j])
        kt[m] += ps[k]
        ktested[m].add(k)
        if near[j]:
            kh[m].add(k)
    nullm = dict(zip(uk, nullk))
    os.makedirs(args.out, exist_ok=True)
    hit_slots = collections.defaultdict(list)
    for j in np.nonzero(near)[0]:
        hit_slots[int(sidx[j])].append(int(j))
    single_hit = {k for k, js in hit_slots.items() if any('+' not in meta[j][0] for j in js)}
    nsingle = sum(1 for j in np.nonzero(near)[0] if '+' not in meta[j][0])
    esingle = float(sum(ps[sidx[j]] for j in range(len(names)) if '+' not in meta[j][0]))
    nullsingle = sum(v for m, v in nullm.items() if '+' not in m[0])
    # class keys (class, kind, edit)
    ctest = collections.defaultdict(set)
    chit = collections.defaultdict(set)
    for j, m in enumerate(meta):
        k = int(sidx[j])
        key = (slotinfo[k][2],) + m
        ctest[key].add(k)
        if near[j]:
            chit[key].add(k)
    nck = len(ctest)
    cfam = []
    for key, hs in chit.items():
        n = len(ctest[key])
        kk = len(hs)
        if kk < 2:
            continue
        p = float(np.mean([ps[x] for x in ctest[key]]))
        ch = math.comb(n, kk) * p ** kk
        cfam.append((ch * nck, ch, key, kk, n, sorted(hs)))
    cfam.sort()
    with open(os.path.join(args.out, 'families.tsv'), 'w') as f:
        f.write('chance x keys\tclass\tkind\tedit\thit / tested\tslots hit\n')
        for cm, ch, key, kk, n, hs in cfam:
            f.write(f'{cm:.2g}\t{key[0]}\t{key[1]}\t{key[2]}\t{kk} / {n}\t' +
                    ' ; '.join(f'0x{st.table[slotinfo[x][0]][1]:X} {slotinfo[x][1]}' for x in hs) + '\n')
    famc = {(k[0], k[1], k[2]): cm for cm, ch, k, kk, n, hs in cfam if cm < 1e-3}
    clsch = collections.defaultdict(list)
    for cm, ch, k, kk, n, hs in cfam:
        for x in hs:
            clsch[(x, k[1], k[2])].append(cm)
    # cross-class families, live figures
    xrows = []
    xfhit = {}
    for title, pat, key, grade in XFAMS:
        tested = collections.defaultdict(list)
        for j, m in enumerate(meta):
            if m == key and re.search(pat, slotinfo[int(sidx[j])][1]):
                tested[int(sidx[j])].append(bool(near[j]))
        n = len(tested)
        hs = [k for k, v in tested.items() if any(v)]
        if not n:
            continue
        p = sum(ps[k] * len(v) for k, v in tested.items()) / n
        ch = math.comb(n, len(hs)) * p ** len(hs)
        xrows.append((title, len(hs), n, ch))
        for k in hs:
            xfhit.setdefault((k, key), (title, ch, len(hs), n, grade))
    with open(os.path.join(args.out, 'xfam.tsv'), 'w') as f:
        f.write('family\thit / tested\tchance (x ~1e4 look-elsewhere)\n')
        for t, h, n, ch in xrows:
            f.write(f'{t}\t{h} / {n}\t{ch:.2g}\n')
    # tree table
    trows = []
    for m in uk:
        h = len(kh.get(m, ()))
        trows.append((h - kt[m], m, len(ktested[m]), h, kt[m], nullm[m]))
    trows.sort(key=lambda r: -r[0])
    with open(os.path.join(args.out, 'tree.tsv'), 'w') as f:
        f.write('kind\tedit\tslots tested\tslots hit\texpected\tshift null\n')
        for d_, m, n, h, e, nu in trows:
            f.write(f'{m[0]}\t{m[1]}\t{n}\t{h}\t{e:.2f}\t{nu:.2f}\n')
    kh_tree = {}
    for kind in {m[0] for m in uk}:
        kh_tree[kind] = None
    # per-kind aggregate for grading (kind-level hits / expected over every edit of that kind)
    kkh = collections.Counter()
    kke = collections.defaultdict(float)
    for m in uk:
        kkh[m] += len(kh.get(m, ()))
        kke[m] += kt[m]
    # slot rows
    rows = []
    for k, js in hit_slots.items():
        i, nm, cls, w = slotinfo[k]
        d = dn.parse(nm)
        meth = d['name'] if isinstance(d['name'], str) else ({'0': cls, '1': '~' + cls}.get(d.get('special'), 'operator'))
        ms = sorted({meta[j] for j in js})
        single_ms = [m for m in ms if '+' not in m[0]]
        chance = nvar[k] * ps[k]
        fam_keys = [f'{famc[(cls,) + m]:.2g}' for m in ms if (cls,) + m in famc]
        xf = [xfhit[(k, m)] for m in ms if (k, m) in xfhit]
        cc = [x for m in ms for x in clsch.get((k, m[0], m[1]), [])]
        if w[2] <= bk(nm) <= w[3]:
            grade, fam = 'current name holds (state stale)', ''
        elif not single_ms:
            m = min(ms, key=lambda m: poisson_tail(len(kh[m]), kt[m]))
            pk = poisson_tail(len(kh[m]), kt[m]) * len(uk)
            grade = 'probable (family)' if len(kh[m]) >= 2 and pk < 0.05 else 'lead'
            fam = f'pair key {pk:.2g}'
        elif fam_keys:
            grade, fam = 'proven (class family)', ' '.join(fam_keys)
        elif xf:
            grade, fam = xf[0][4], f'{xf[0][0]} {xf[0][1]:.2g} ({xf[0][2]} of {xf[0][3]})'
        elif cc and min(cc) < 0.02:
            grade, fam = 'probable (class family)', f'{cls} {min(cc):.2g}'
        elif len(single_ms) == 1 and len(js) == 1 and len(kh[single_ms[0]]) >= 3 and \
                kt[single_ms[0]] / len(kh[single_ms[0]]) <= 0.2:
            grade, fam = 'probable', ''
        elif len(single_ms) > 1 and all(len(kh[m]) >= 3 and kt[m] / len(kh[m]) <= 0.2 for m in single_ms):
            grade, fam = 'probable, tail open', ''
        else:
            grade, fam = 'lead', ''
        rows.append(dict(grade=grade, slot=f'0x{st.table[i][0]:X}', target=f'0x{st.table[i][1]:X}', cls=cls, meth=meth,
                         ours=nm, forms=' | '.join(f'{meta[j][0]} {meta[j][1]}: {names[j]}' for j in js),
                         kind=' ; '.join(f'{m[0]} {m[1]} {len(kh[m])}/{kt[m]:.2f}' for m in ms),
                         near=f'{w[2]}-{w[3]} / {w[0]}-{w[1]}', chance=f'{chance:.2g}', fam=fam))
    rows.sort(key=lambda r: (GRADES.index(r['grade']), r['cls'], r['target']))
    cols = ['grade', 'slot', 'target', 'cls', 'meth', 'ours', 'forms', 'kind', 'near', 'chance', 'fam']
    with open(os.path.join(args.out, 'hits.tsv'), 'w') as f:
        f.write('\t'.join(['grade', 'slot', 'target', 'class', 'method', 'ours (symbols.json)',
                           'the form(s) that hit', 'kind: tree slots hit / expected', 'near / window',
                           'chance per slot (variants x near share)', 'family']) + '\n')
        for r in rows:
            f.write('\t'.join(r[c] for c in cols) + '\n')
    cnt = collections.Counter(r['grade'] for r in rows)
    lines = [f'slots {len(slotinfo)}, candidates {len(names)} ({"singles + pairs" if args.pairs else "single edits"}), '
             f'state: {len(st.ai)} anchors, {len(st.onset)} on order',
             f'near hits (all candidates) {int(near.sum())}, expected {expected:.1f}; single-edit candidates: '
             f'{nsingle} vs {esingle:.1f} expected, shift null {nullsingle:.1f} (K={args.null}); '
             f'~{nsingle - esingle:.0f} real',
             f'slots with a hit {len(rows)}; class keys tried {nck}, with 2+ hits {len(cfam)}, '
             f'chance x keys < 1e-3: {len(famc)}']
    lines.append('grade\trows\texpected false (sum of per-slot chances)')
    for g in GRADES:
        rs = [r for r in rows if r['grade'] == g]
        lines.append(f'{g}\t{len(rs)}\t{sum(float(r["chance"]) for r in rs):.2f}')
    for t, h, n, ch in xrows:
        lines.append(f'family {t}: {h} / {n}, chance {ch:.1e}')
    open(os.path.join(args.out, 'summary.txt'), 'w').write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
    print('written to', args.out)


def null_only(args):
    """The shift null by kind, without the families (cheap check of the engine's false-hit rate)."""
    st = stx_state()
    ctx = dict(hier=hierarchy(), fileclasses=[])
    names, meta, sidx, slotinfo = candidates(st, symbols_by_address(), ctx, False)
    b = hash_all(names)
    W = np.array([s[3] for s in slotinfo])
    nl, nh_ = W[sidx, 2], W[sidx, 3]
    near = (b >= nl) & (b <= nh_)
    ps = np.array([prob(s[3][2], s[3][3]) for s in slotinfo])
    kinds = sorted({m[0] for m in meta})
    ki = {k: j for j, k in enumerate(kinds)}
    inv = np.array([ki[m[0]] for m in meta])
    nul = shift_null(b, sidx, len(slotinfo), nl, nh_, inv, len(kinds), args.k)
    hits = np.bincount(inv, weights=near, minlength=len(kinds))
    exp = np.bincount(inv, weights=ps[sidx], minlength=len(kinds))
    print(f'{"kind":10s} {"cands":>8s} {"hits":>6s} {"expected":>9s} {"shift null":>11s}')
    for j in np.argsort(-(hits - exp)):
        print(f'{kinds[j]:10s} {int((inv == j).sum()):8d} {int(hits[j]):6d} {exp[j]:9.2f} {nul[j]:11.2f}')
    print(f'{"all":10s} {len(names):8d} {int(near.sum()):6d} {ps[sidx].sum():9.2f} {nul.sum():11.2f}')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('--pairs', action='store_true', help='also pairs of edits (about 2x the candidates)')
    r.add_argument('--out', default=os.path.join(paths.WORK, 'sigpass'))
    r.add_argument('--null', type=int, default=20, help='shift-null draws')
    r.add_argument('--symbols-only', action='store_true', help='our signatures from symbols.json, not the objects')
    r.add_argument('--refresh', action='store_true', help='redo the objects\' objmatch (cached in .work/sigaudit/)')
    n = sub.add_parser('null')
    n.add_argument('--k', type=int, default=20)
    args = ap.parse_args()
    run(args) if args.cmd == 'run' else null_only(args)


if __name__ == '__main__':
    main()
