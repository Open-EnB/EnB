"""Try names for ONE function against the thunk order (docs/binary.md §5.11): the builders' check before a
function takes a name (the `naming` skill).

    python tools/re/thunknames/tryname.py 0x67C920 Queue_Speech Play_Speech
    python tools/re/thunknames/tryname.py CharacterViewClass::Unknown_67C920 Queue_Speech Play_Speech

The function is given by its address (the thunk's target) or by `Class::Method` / `Function` as the state
(docs/data/thunk-names.tsv) spells it. For each of its slots the tool says one of:

  on order      the current name already hashes into its place: it is the client's (NAME 5). Do not rename it.
  not testable  no window (no confirmed anchors around it), or its class has no confirmed anchor: the hash can
                say nothing here; name it by what it does (NAME 2).
  HIT           a candidate's decorated name lands in the slot's near part. The name is the client's:
                `// NAME 5 thunk probable` (one slot; an override group that hits together is `confirmed`).
  miss          none of the candidates lands. With the signature right the client's name would have: the name is
                a description (NAME 2), or our signature is wrong.

A function with no thunk (inlined, or never called through the table) has no slot: nothing to test.
Only the method name is varied: the signature is the one the state holds, with tier2_eval's variants (const,
access). `chance` = candidates x forms x the near part's share of the buckets: every extra candidate tried
raises it, so try the names you would choose, not a list. Reads only; changes nothing.
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import paths  # noqa: E402,F401  (puts tools/re on sys.path)
import tier2_eval  # noqa: E402
from gapguess import State, bk, class_of, prob  # noqa: E402

DECOR = re.compile(r'^\?(?P<m>[A-Za-z_]\w*?)@(?:(?P<c>[A-Za-z_]\w*)@)?@(?P<rest>.*)$')


def slots_for(st, what):
    """Slot indexes of the function `what` (an address, `Class::Method` or `Function`)."""
    if re.fullmatch(r'(0[xX])?[0-9A-Fa-f]{6,8}', what):
        va = int(what, 16)
        return [i for i, (slot, target) in enumerate(st.table) if target == va or slot == va]
    cls, _, method = what.rpartition('::')
    out = []
    for i, n in enumerate(st.names):
        m = n and DECOR.match(n)
        if m and m.group('m') == method and (m.group('c') or '') == cls:
            out.append(i)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('function', help='address, Class::Method or Function')
    ap.add_argument('names', nargs='*', help='candidate method names')
    ap.add_argument('--state', default=paths.STATE)
    a = ap.parse_args()
    tier2_eval.CONST = True
    st = State(a.state)
    known = {class_of(st.names[i]) for i in st.ai}
    slots = slots_for(st, a.function)
    if not slots:
        print(f'{a.function}: no thunk slot (inlined, never called through the table, or not in the state): '
              f'nothing to test')
        return 2
    hit_any = False
    for i in slots:
        nm = st.names[i]
        head = f'slot 0x{st.table[i][0]:X} -> 0x{st.table[i][1]:X} {nm or "(unnamed)"}'
        if nm and i in st.onset:
            grade = 'probable' if i in st.probable else 'confirmed'
            print(f'{head}\n  on order ({grade}): the current name is the client\'s; do not rename')
            continue
        m = nm and DECOR.match(nm)
        win = st.window(i)
        if not m or not win:
            print(f'{head}\n  not testable: ' + ('no decorated name of ours to vary' if not m else 'no window'))
            continue
        if m.group('c') and (m.group('c') not in known or 'Unknown' in m.group('c')):
            print(f'{head}\n  not testable: class {m.group("c")} has no confirmed anchor (its own name is unproven)')
            continue
        lo, hi, nlo, nhi = win
        cands = [c for c in dict.fromkeys(a.names) if c != m.group('m')]
        forms = len(tier2_eval.variants(nm))
        chance = len(cands) * forms * prob(nlo, nhi)
        print(f'{head}\n  testable: {len(cands)} candidates x {forms} forms, chance of a false hit {chance:.2g}')
        for c in cands:
            if not re.fullmatch(r'[A-Za-z_]\w*', c):
                print(f'  {c}: not an identifier')
                continue
            new = '?' + c + nm[m.end('m'):]
            hit = next((v for v in tier2_eval.variants(new) if nlo <= bk(v) <= nhi), None)
            hit_any |= bool(hit)
            print(f'  {c}: ' + (f'HIT {hit}' if hit else 'miss'))
    return 0 if hit_any else 1


if __name__ == '__main__':
    sys.exit(main())
