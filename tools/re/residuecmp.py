"""Per function, what changed between two exact images: two imageresidue.py --tsv files compared.

    python tools/re/residuecmp.py BASE.tsv NEW.tsv [--top N]

The residue is a function's unequal bytes outside thunk references (imageresidue.py). One line for every function
whose residue changed, worse ones first, the largest change first in each group, then the totals. It reports and
never judges: the exit status is 0 whatever changed. verify_image.py (the vc6-verify service's report) uses
read / compare / line / total. Both files must come from the same symbols.json.
"""
import argparse
import csv
import sys


def read(path):
    """{address (int): (residue, name)} of an imageresidue.py --tsv file."""
    with open(path, encoding='utf-8', newline='') as f:
        return {int(r['address'], 16): (int(r['residue']), r['name'])
                for r in csv.DictReader(f, delimiter='\t', quoting=csv.QUOTE_NONE)}


def compare(base, new):
    """(worse, better): [(address, bytes before, bytes after, name)], the largest change first."""
    worse, better = [], []
    for a in sorted(set(base) | set(new)):
        was, now = base.get(a, (0, ''))[0], new.get(a, (0, ''))[0]
        if was != now:
            (worse if now > was else better).append((a, was, now, (new.get(a) or base.get(a))[1]))
    for rows in (worse, better):
        rows.sort(key=lambda r: (-abs(r[2] - r[1]), r[0]))
    return worse, better


def total(residues):
    """(functions with residue, their bytes)."""
    return len(residues), sum(n for n, _ in residues.values())


def line(word, row):
    a, was, now, name = row
    return f'{word:6s} 0x{a:X} {was:,} -> {now:,}  {name}'


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('base')
    ap.add_argument('new')
    ap.add_argument('--top', type=int, default=0, help='lines printed of each group (default: all)')
    a = ap.parse_args(argv)
    base, new = read(a.base), read(a.new)
    worse, better = compare(base, new)
    for word, rows in (('WORSE', worse), ('better', better)):
        for r in rows[:a.top or None]:
            print(line(word, r))
        if a.top and len(rows) > a.top:
            print(f'{word:6s} ... {len(rows) - a.top} more')
    (n0, b0), (n1, b1) = total(base), total(new)
    print(f'{len(worse)} worse, {len(better)} better; residue {b0:,} bytes in {n0:,} functions -> {b1:,} in {n1:,}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
