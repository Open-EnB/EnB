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

Two more modes (both read only):

    python tools/re/thunknames/tryname.py 0x67C920 --name '?Queue_Speech@CharacterViewClass@@QAEXXZ' [--name ...]
    python tools/re/thunknames/tryname.py --class AvatarPipClass AvatarPIPClass [Candidate ...]

  --name   whole decorated names for the function's slots (also a slot with no name of ours, a template or a free
           function): each name, with tier2_eval's forms, is `NEAR` (lands in the near part: a hit), `window only`
           (inside the window but outside the near part: no evidence) or `miss`; the chance of a false hit is
           names x forms x the near part's share.
  --class  every off-order slot that spells class Ours (qualifier, template argument or parameter: mangle.py's
           spelling) renamed to each candidate; per candidate hits / slots, the expected hits by chance and the joint
           chance as tier2_eval.score computes it (x the candidates tried). `Unknown_XX` methods are left out as in
           tier2_eval (`--all-slots` keeps them).

A function with no thunk (inlined, or never called through the table) has no slot: nothing to test.
By method name only the method name is varied (the identifier after `?`, or after `??$` of a template): the
signature is the one the state holds, with tier2_eval's variants (const, access). `chance` = candidates x forms x
the near part's share of the buckets: every extra candidate tried raises it, so try the names you would choose,
not a list. Reads only; changes nothing.
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import paths  # noqa: E402,F401  (puts tools/re on sys.path)
import tier2_eval  # noqa: E402
import mangle  # noqa: E402
from gapguess import State, bk, class_of, prob  # noqa: E402

DECOR = re.compile(r'^\?(?P<m>[A-Za-z_]\w*?)@(?:(?P<c>[A-Za-z_]\w*)@)?@(?P<rest>.*)$')
METH = re.compile(r'^\?(?:\?\$)?([A-Za-z_]\w*)@')   # the method identifier: `?Foo@`, or `??$Foo@` of a template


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


def whole_names(st, slots, names):
    """--name: complete decorated names against each slot of the function (also unnamed ones)."""
    hit_any = False
    for i in slots:
        nm = st.names[i]
        head = f'slot 0x{st.table[i][0]:X} -> 0x{st.table[i][1]:X} {nm or "(unnamed)"}'
        win = st.window(i)
        if not win:
            print(f'{head}\n  ' + ('on order: the current name is the client\'s' if nm and i in st.onset else
                                   'not testable: no window'))
            continue
        lo, hi, nlo, nhi = win
        names = list(dict.fromkeys(names))
        forms = sum(len(tier2_eval.variants(n)) for n in names)
        chance = forms * prob(nlo, nhi)
        grade = ' (on order: the current name is the client\'s)' if nm and i in st.onset else ''
        print(f'{head}{grade}\n  testable: {len(names)} names, {forms} forms, chance of a false near hit {chance:.2g}')
        for n in names:
            vs = tier2_eval.variants(n)
            near = next((v for v in vs if nlo <= bk(v) <= nhi), None)
            wide = next((v for v in vs if lo <= bk(v) <= hi), None)
            hit_any |= bool(near)
            print(f'  {n}: ' + (f'NEAR {near}' if near else f'window only {wide}' if wide else 'miss'))
    return hit_any


def class_names(st, ours, cands, all_slots):
    """--class: every off-order slot spelling `ours` renamed to each candidate (tier2_eval.score's rule)."""
    slots = [i for i, n in enumerate(st.names)
             if n and i not in st.onset and st.window(i) and mangle.contains(n, ours)
             and (all_slots or not n.startswith('?Unknown_'))]
    if not slots:
        print(f'{ours}: no off-order slot spells it: nothing to test')
        return False
    cands = [c for c in dict.fromkeys(cands) if re.fullmatch(r'[A-Za-z_]\w*', c) and c != ours]
    print(f'{ours}: {len(slots)} off-order slots, {len(cands)} candidates (const forms on)')
    print('candidate                          hits/slots  expected  chance (joint, x candidates tried)')
    best = False
    for x in cands:
        ch, hits = tier2_eval.score(st, slots, ours, x, len(cands))
        exp = 0.0
        for i in slots:
            nlo, nhi = st.window(i)[2:]
            exp += min(1.0, len(tier2_eval.variants(mangle.rename(st.names[i], ours, x))) * prob(nlo, nhi))
        print(f'{x:34s} {len(hits):3d}/{len(slots):<3d}     {exp:6.2f}    {ch:.2g}')
        for i, v in hits:
            print(f'    0x{st.table[i][0]:X} {v}')
        best |= len(hits) >= 2 and ch < 1e-4
    return best


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('function', nargs='?', help='address, Class::Method or Function')
    ap.add_argument('names', nargs='*', help='candidate method names')
    ap.add_argument('--name', action='append', default=[], help='a complete decorated name (repeatable)')
    ap.add_argument('--class', dest='cls', nargs='+', metavar=('OURS', 'CANDIDATE'),
                    help='class mode: our class name, then the candidates')
    ap.add_argument('--all-slots', action='store_true', help='with --class: keep Unknown_XX methods')
    ap.add_argument('--state', default=paths.STATE)
    a = ap.parse_args()
    tier2_eval.CONST = True
    st = State(a.state)
    if a.cls:
        if len(a.cls) < 2:
            ap.error('--class takes our class name and at least one candidate')
        return 0 if class_names(st, a.cls[0], a.cls[1:], a.all_slots) else 1
    if not a.function:
        ap.error('a function (or --class) is required')
    known = {class_of(st.names[i]) for i in st.ai}
    slots = slots_for(st, a.function)
    if not slots:
        print(f'{a.function}: no thunk slot (inlined, never called through the table, or not in the state): '
              f'nothing to test')
        return 2
    if a.name:
        return 0 if whole_names(st, slots, a.name + [n for n in a.names if n.startswith('?')]) else 1
    hit_any = False
    for i in slots:
        nm = st.names[i]
        head = f'slot 0x{st.table[i][0]:X} -> 0x{st.table[i][1]:X} {nm or "(unnamed)"}'
        if nm and i in st.onset:
            grade = 'probable' if i in st.probable else 'confirmed'
            print(f'{head}\n  on order ({grade}): the current name is the client\'s; do not rename')
            continue
        m = nm and METH.match(nm)
        win = st.window(i)
        if not m or not win:
            print(f'{head}\n  not testable: ' + ('no decorated name of ours to vary' if not m else 'no window'))
            continue
        cm = DECOR.match(nm)
        cls = cm.group('c') if cm else None
        if cls and (cls not in known or 'Unknown' in cls):
            print(f'{head}\n  not testable: class {cls} has no confirmed anchor (its own name is unproven)')
            continue
        lo, hi, nlo, nhi = win
        cands = [c for c in dict.fromkeys(a.names) if c != m.group(1)]
        forms = len(tier2_eval.variants(nm))
        chance = len(cands) * forms * prob(nlo, nhi)
        print(f'{head}\n  testable: {len(cands)} candidates x {forms} forms, chance of a false hit {chance:.2g}')
        for c in cands:
            if not re.fullmatch(r'[A-Za-z_]\w*', c):
                print(f'  {c}: not an identifier')
                continue
            new = nm[:m.start(1)] + c + nm[m.end(1):]
            hit = next((v for v in tier2_eval.variants(new) if nlo <= bk(v) <= nhi), None)
            hit_any |= bool(hit)
            print(f'  {c}: ' + (f'HIT {hit}' if hit else 'miss'))
    return 0 if hit_any else 1


if __name__ == '__main__':
    sys.exit(main())
