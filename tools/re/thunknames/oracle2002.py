"""A second thunk-order oracle: the 2002 build's thunk table (docs/binary.md, "Other builds of the client").

Retail's confirmed anchor names are carried to the 2002 table's slots through bodymatch.py's unique matches. The
2002 anchors are the longest non-decreasing bucket run over those names under the 2002 table's own split pointer
P2 (fitted: [5974, 5985] on 2026-11-28; retail's is 6,856). Every retail slot with a counterpart then gets a second
window from different neighbours. Same hash as retail's table: a second window narrows positions, it does not make
a wrong name's chance independent (joint() counts both tables over h mod 16384).

Reports (nothing written to docs/data):
  fit     P2's range and the carried names on the run
  loo     leave-one-out coverage of the 2002 anchors' near parts (88.2 % on 2026-11-28; retail's 99.7 %)
  gain    retail slots with both windows: chance of a random name in retail's near part vs in both
  extra   slots with no retail window that get one here
  test    retail names that are not confirmed anchors (probable anchors, off-run names) in their 2002 near part,
          against the chance expected
Options: --offrun lists the carried confirmed names off the 2002 run (wrong twins of the body match, mostly);
--test SLOT=NAME (repeatable) tests given names at given retail slots; --dump writes every row.
Usage: python tools/re/thunknames/oracle2002.py [--other EXE] [--match TSV] [--p2 N] [--dump TSV] [--offrun]
       [--test 0x402964=?Name@Class@@...]
"""
import argparse
import bisect
import collections
import csv
import os
import statistics
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import paths  # noqa: E402
import gapguess as G  # noqa: E402
from bodymatch import CLIENT2002, DEFAULT_OUT as DEFAULT_MATCH  # noqa: E402
from linklayout import lhash, bucket, lnds_members, thunk_table, pe_text  # noqa: E402

MAXP = 8192
FULL = 2 * MAXP
DEFAULT_DUMP = os.path.join(paths.WORK, 'client2002', 'oracle2002.tsv')


class Mass:
    """gapguess's mass axis for a table with split pointer p."""

    def __init__(self, p):
        self.p = p
        nb = MAXP + p
        self.cum = [0] * (nb + 1)
        for b in range(nb):
            self.cum[b + 1] = self.cum[b] + (2 if p <= b < MAXP else 1)
        self.mid = [(self.cum[b] + self.cum[b + 1]) / 2 for b in range(nb)]

    def bk(self, h):
        return bucket(h, MAXP, self.p)

    def near(self, i, i0, b0, i1, b1, r=G.R_NEAR):
        x = self.mid[b0] + (i - i0) * (self.mid[b1] - self.mid[b0]) / (i1 - i0)
        return max(b0, bisect.bisect_left(self.mid, x - r)), min(b1, bisect.bisect_right(self.mid, x + r) - 1)


RET = Mass(G.P)


def lnds_len(seq):
    t = []
    for x in seq:
        k = bisect.bisect_right(t, x)
        if k == len(t):
            t.append(x)
        else:
            t[k] = x
    return len(t)


def single(lo, hi, m):
    return sum(1 for x in range(FULL) if lo <= m.bk(x) <= hi) / FULL


def joint(wr, wo, mo):
    return sum(1 for x in range(FULL) if wr[0] <= RET.bk(x) <= wr[1] and wo[0] <= mo.bk(x) <= wo[1]) / FULL


class Oracle:
    def __init__(self, other, match, p2=None, log=print):
        self.st = st = G.State()
        log('retail: ' + st.summary())
        body, base = pe_text(other)
        self.otab = thunk_table(body, base)
        log('2002 table: %d slots' % len(self.otab))
        t2s = collections.defaultdict(list)
        for i, (_, t) in enumerate(st.table):
            t2s[t].append(i)
        r2o = {}
        for r in csv.DictReader(open(match), delimiter='\t'):
            sl = t2s.get(int(r['new_va'], 16), [])
            if r['kind'] == 'unique' and len(sl) == 1:
                r2o[sl[0]] = int(r['old_slot'])
        n = collections.Counter(r2o.values())
        self.r2o = {i: j for i, j in r2o.items() if n[j] == 1}
        log('retail slots with a unique counterpart: %d' % len(self.r2o))
        self.conf = set(st.ai)
        car = [(self.r2o[i], lhash(st.names[i]), i) for i in self.conf if i in self.r2o]
        car.sort()
        if p2 is None:
            sc = [(lnds_len([bucket(h, MAXP, p) for _, h, _ in car]), p) for p in range(0, MAXP, 4)]
            lo = min(p for s, p in sc if s == max(sc)[0])
            hi = max(p for s, p in sc if s == max(sc)[0])
            fine = [(lnds_len([bucket(h, MAXP, p) for _, h, _ in car]), p) for p in range(max(0, lo - 4), min(MAXP, hi + 4))]
            good = [p for s, p in fine if s == max(fine)[0]]
            p2 = good[len(good) // 2]
            log('fit: P2 in [%d, %d], using %d' % (min(good), max(good), p2))
        self.mo = Mass(p2)
        seq = [self.mo.bk(h) for _, h, _ in car]
        on = lnds_members(seq)
        self.anch = [(car[k][0], seq[k], car[k][2]) for k in on]
        self.aj = [x[0] for x in self.anch]
        onk = set(on)
        self.offrun = [car[k] for k in range(len(car)) if k not in onk]
        log('carried confirmed names: %d, on the 2002 run %d, off it %d' % (len(car), len(self.anch), len(self.offrun)))

    def owin(self, j, leave_out=False):
        """(lo, hi, near_lo, near_hi) of 2002 slot j, or None."""
        k = bisect.bisect_left(self.aj, j)
        lo_k, hi_k = k - 1, k
        if k < len(self.aj) and self.aj[k] == j:
            if not leave_out:
                return None
            hi_k = k + 1
        if lo_k < 0 or hi_k >= len(self.aj):
            return None
        (j0, b0, _), (j1, b1, _) = self.anch[lo_k], self.anch[hi_k]
        return (b0, b1) + self.mo.near(j, j0, b0, j1, b1)

    def loo(self):
        inn = 0
        for k in range(1, len(self.anch) - 1):
            j, b, _ = self.anch[k]
            w = self.owin(j, leave_out=True)
            inn += w[2] <= b <= w[3]
        return inn, len(self.anch) - 2

    def test(self, i, name):
        """(2002 slot, 2002 bucket, 2002 window, in near part, chance of the near part) for retail slot i, or None."""
        j = self.r2o.get(i)
        if j is None:
            return None
        wo = self.owin(j)
        if not wo:
            return (j, None, None, None, None)
        b = self.mo.bk(lhash(name))
        return (j, b, wo, wo[2] <= b <= wo[3], single(wo[2], wo[3], self.mo))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--other', default=CLIENT2002)
    ap.add_argument('--match', default=DEFAULT_MATCH)
    ap.add_argument('--p2', type=int)
    ap.add_argument('--dump', default=DEFAULT_DUMP)
    ap.add_argument('--offrun', action='store_true')
    ap.add_argument('--test', action='append', default=[])
    a = ap.parse_args()
    if not os.path.exists(a.match):
        raise SystemExit(f'{a.match}: missing; run bodymatch.py first')
    o = Oracle(a.other, a.match, a.p2)
    st, mo = o.st, o.mo
    inn, tot = o.loo()
    print('loo: %d of %d anchors in their near part (%.1f %%)' % (inn, tot, 100.0 * inn / tot))

    if a.offrun:
        for j, h, i in o.offrun:
            print('  off-run %#x  2002 slot %d  bucket %d  %s' % (st.table[i][0], j, mo.bk(h), st.names[i]))
    for t in a.test:
        s, name = t.split('=', 1)
        i = st.index.get(int(s, 16))
        if i is None:
            print('  test %s: not a retail slot' % s)
            continue
        r = o.test(i, name)
        wr = st.window(i)
        rb = RET.bk(lhash(name))
        print('  test %s %s: retail bucket %d, retail window %s' % (s, name, rb, wr))
        if r is None:
            print('    no unique 2002 counterpart')
        elif r[2] is None:
            print('    2002 slot %d has no window' % r[0])
        else:
            j, b, wo, hit, p = r
            print('    2002 slot %d: bucket %d, window %d-%d, near part %d-%d -> %s (chance %.5f)'
                  % (j, b, wo[0], wo[1], wo[2], wo[3], 'HIT' if hit else 'miss', p))

    gains, extra, rows = [], 0, []
    tests = collections.defaultdict(lambda: [0, 0, 0.0])
    for i, j in sorted(o.r2o.items()):
        if i in o.conf:
            continue
        wo = o.owin(j)
        if not wo:
            continue
        wr = st.window(i)
        if wr:
            gains.append((single(wr[2], wr[3], RET), joint(wr[2:], wo[2:], mo)))
        else:
            extra += 1
        nm = st.names[i]
        ho = None
        kind = 'unnamed'
        if nm and 'Unknown' not in nm:
            kind = ('probable: ' + st.probable[i].split(':')[0]) if i in st.probable else (
                'on-run, ungraded' if i in st.onset else 'off-run named')
            ho = wo[2] <= mo.bk(lhash(nm)) <= wo[3]
            t = tests[kind]
            t[0] += 1
            t[1] += ho
            t[2] += single(wo[2], wo[3], mo)
        rows.append((st.table[i][0], j, nm or '', kind, wr, wo, ho))
    if gains:
        rat = sorted(q / p for p, q in gains if p > 0)
        print('gain: %d slots with both windows; near-part chance median retail %.5f -> both %.6f (ratio quartiles %.3f / %.3f / %.3f)'
              % (len(gains), statistics.median(p for p, _ in gains), statistics.median(q for _, q in gains),
                 rat[len(rat) // 4], rat[len(rat) // 2], rat[3 * len(rat) // 4]))
    print('extra: %d slots get a window only here; unnamed retail slots with a 2002 window: %d'
          % (extra, sum(1 for r in rows if r[3] == 'unnamed')))
    print('test (kind: names, in 2002 near part, expected by chance):')
    for k, t in sorted(tests.items()):
        print('  %-48s %5d %5d %7.2f' % (k, t[0], t[1], t[2]))
    os.makedirs(os.path.dirname(os.path.abspath(a.dump)), exist_ok=True)
    with open(a.dump, 'w') as f:
        f.write('retail_slot\tother_slot\tname\tkind\tretail_window\tother_window\tin_other_near\n')
        for s, j, nm, kind, wr, wo, ho in rows:
            f.write('%#x\t%d\t%s\t%s\t%s\t%s\t%s\n' % (s, j, nm, kind, wr and '%d-%d/%d-%d' % wr, '%d-%d/%d-%d' % wo,
                                                       '' if ho is None else int(ho)))
    print('rows -> %s' % a.dump)


if __name__ == '__main__':
    main()
