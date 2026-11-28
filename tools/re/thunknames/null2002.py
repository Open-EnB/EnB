"""Nulls for oracle2002.py's name test, on the rows of its --dump whose kind starts with --kind (default probable).

  salted       each name plus two salt characters (400 salts) in the name's 2002 near part: the chance of a
               RANDOM name. The wrong null for retail's anchors: they already lie in retail's window.
  conditional  every hash value (mod 16384) that lands in the slot's retail near part (the confirmed anchors around
               it, the slot left out), counted in the 2002 near part: the chance that a name which passed retail's
               test passes 2002's too. The right null for grading a retail anchor; the 2002 test adds evidence only
               where the real hit rate is above it.
Usage: python tools/re/thunknames/null2002.py [--dump TSV] [--kind probable] [--p2 5980]
"""
import argparse
import bisect
import csv
import itertools
import os
import string
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import paths  # noqa: E402,F401
import gapguess as G  # noqa: E402
from oracle2002 import Mass, RET, DEFAULT_DUMP, FULL  # noqa: E402
from linklayout import lhash  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--dump', default=DEFAULT_DUMP)
    ap.add_argument('--kind', default='probable')
    ap.add_argument('--p2', type=int, default=5980)
    a = ap.parse_args()
    mo = Mass(a.p2)
    st = G.State()
    rows = [r for r in csv.DictReader(open(a.dump), delimiter='\t') if r['kind'].startswith(a.kind)]
    salts = [x + y for x, y in itertools.product(string.ascii_letters[:20], repeat=2)]
    real = salted = 0
    cond_exp = 0.0
    cond_rows = 0
    for r in rows:
        lo, hi = map(int, r['other_window'].split('/')[1].split('-'))
        nm = r['name']
        real += lo <= mo.bk(lhash(nm)) <= hi
        salted += sum(lo <= mo.bk(lhash(nm + s)) <= hi for s in salts)
        i = st.index[int(r['retail_slot'], 16)]
        j = bisect.bisect_left(st.ai, i)
        if j == 0 or j >= len(st.ai):
            continue
        (i0, b0), (i1, b1) = st.anchors[j - 1], st.anchors[j]
        rlo, rhi = G.near_part(i, i0, b0, i1, b1)
        xs = [x for x in range(FULL) if rlo <= RET.bk(x) <= rhi]
        if xs:
            cond_rows += 1
            cond_exp += sum(lo <= mo.bk(x) <= hi for x in xs) / len(xs)
    print('%s: %d names, real hits %d' % (a.kind, len(rows), real))
    print('  salted (random names): %d of %d, %.3f expected per %d names' % (salted, len(rows) * len(salts),
                                                                            salted / len(salts), len(rows)))
    print('  conditional (names already in retail\'s near part): %.1f expected over %d names' % (cond_exp, cond_rows))


if __name__ == '__main__':
    main()
