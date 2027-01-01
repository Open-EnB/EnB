"""Find a retail function's counterpart in EA's 2002 client when its body changed (bodymatch.py pairs equal bodies).

An earlier body of the same function is a second target for a reconstruction: a form that compiles to both bodies is
better evidence than one that compiles to retail's alone (app/shared/symbol_substitution.cpp, 0x4FDE10).

Each function becomes a bag of features: the strings it references (by text), the functions it calls (through the
thunk; by pair, once the callee is paired), its constants and its instruction shapes in threes. Two functions score by
the weighted overlap of their bags (rare features weigh more). bodymatch's unique pairs are the anchors; the longest
increasing run of them gives the window of 2002 addresses a retail function should lie in (both links keep the object
order). A counterpart is accepted when its score is at least MIN and beats the runner-up by MARGIN; lying in the
window is printed, and lets a lower score (MIN_IN) pass.

    python tools/re/thunknames/match2002.py find ADDR...        the counterpart, score, runner-up, sizes
    python tools/re/thunknames/match2002.py rows [--tsv F]      every function of docs/data/budget-devices.json
    python tools/re/thunknames/match2002.py diff ADDR [OLD]     both bodies, normalised, side by side (unified diff)
    python tools/re/thunknames/match2002.py test [--n N] [--seed S]  the control (changed twins of known pairs: anchors left
                                                                out of the anchor list) and the null (the same
                                                                functions with the true counterpart taken away)

Needs the 2002 image (bodymatch.py's --other / ENB_CLIENT2002) and capstone. Reads both images only.
"""
import argparse
import bisect
import collections
import difflib
import json
import math
import os
import pickle
import random
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bodymatch  # noqa: E402
import paths  # noqa: E402

MIN, MIN_IN, MARGIN = 0.80, 0.45, 1.25
CACHE = os.path.join(paths.WORK, 'client2002', 'match2002.pickle')


def text_at(pe, va):
    """The printable C string at va (4 characters or more), else None."""
    try:
        raw = pe.at(va, 200)
    except KeyError:
        return None
    s = raw.split(b'\0')[0]
    if len(s) >= 4 and all(32 <= c < 127 or c in (9, 10, 13) for c in s):
        return s.decode('ascii')
    return None


def disassemble(pe):
    """{start: [(va, shape, kind, value)]}: shape is the instruction with its relocated operands masked; kind is 'call'
    (value: the target behind the thunk), 'str' (value: the text), 'const' or None."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    thunks = dict(pe.thunks())
    sizes = {a: n for a, (n, _) in bodymatch.bodies(pe)[1].items()}
    out = {}
    for a, n in sizes.items():
        rows = []
        for va, size, mn, ops in md.disasm_lite(pe.at(a, n), a):
            kind = value = None
            if mn == 'call' or mn[0] == 'j':
                if ops.startswith('0x'):
                    t = int(ops, 16)
                    t = thunks.get(t, t)
                    if mn == 'call' or (mn == 'jmp' and not a <= t < a + n):
                        kind, value, ops = 'call', t, 'FUNC'
                    else:
                        ops = 'L'
            else:
                for k in range(va + 1, va + size - 3):
                    if k in pe.rel:
                        d = struct.unpack('<I', pe.at(k, 4))[0]
                        s = text_at(pe, d)
                        ops = ops.replace(hex(d), 'DATA')
                        if s is not None:
                            kind, value = 'str', s
                        elif d in thunks or d in sizes:
                            kind, value = 'call', thunks.get(d, d)
                if kind is None and '0x' in ops and 'DATA' not in ops and 'ebp' not in ops and 'esp' not in ops:
                    v = ops[ops.rindex('0x'):].split(']')[0]
                    if len(v) > 4:
                        kind, value = 'const', v
            rows.append((va, mn + ' ' + ops, kind, value))
        out[a] = rows
    return out


def load():
    if os.path.exists(CACHE) and os.path.getmtime(CACHE) > os.path.getmtime(__file__):
        return pickle.load(open(CACHE, 'rb'))
    if not os.path.exists(bodymatch.CLIENT2002):
        raise SystemExit(f'{bodymatch.CLIENT2002}: missing (set ENB_CLIENT2002)')
    new, old = bodymatch.PE(paths.CLIENT_EXE), bodymatch.PE(bodymatch.CLIENT2002)
    bn, bo = bodymatch.bodies(new)[1], bodymatch.bodies(old)[1]
    byhash, count = {}, collections.Counter(bn.values())
    for a, key in bo.items():
        byhash.setdefault(key, []).append(a)
    unique = {a: byhash[key][0] for a, key in bn.items()
              if count[key] == 1 and len(byhash.get(key, ())) == 1 and key[0] >= 32}
    data = {'new': disassemble(new), 'old': disassemble(old), 'unique': unique,
            'same': {a: byhash.get(key, []) for a, key in bn.items()}}
    os.makedirs(os.path.dirname(CACHE), exist_ok=True)
    pickle.dump(data, open(CACHE, 'wb'))
    return data


def longest_run(pairs):
    """The longest run of (new, old) pairs increasing in both."""
    tails, back, last = [], {}, []
    for a, b in pairs:
        i = bisect.bisect_left(tails, b)
        back[a] = last[i - 1] if i else None
        if i == len(tails):
            tails.append(b)
            last.append(a)
        else:
            tails[i], last[i] = b, a
    out, a = [], last[-1] if last else None
    while a is not None:
        out.append(a)
        a = back[a]
    return out[::-1]


class Matcher:
    def __init__(self, data, hide=()):
        self.data = data
        self.pairs = {a: b for a, b in data['unique'].items() if a not in hide}
        self.back = {b: a for a, b in self.pairs.items()}
        self.run = longest_run(sorted(self.pairs.items()))
        self.bag_new = {}
        self.bags = {b: self.bag(rows, self.back, 'old') for b, rows in data['old'].items()}
        df = collections.Counter(f for bag in self.bags.values() for f in bag)
        n = len(self.bags)
        self.weight = collections.defaultdict(lambda: math.log(n), {f: math.log(n / c) for f, c in df.items()})
        self.index = collections.defaultdict(list)
        for b, bag in self.bags.items():
            for f in bag:
                if df[f] <= 400:
                    self.index[f].append(b)
        self.total = {b: self.mass(bag) for b, bag in self.bags.items()}

    def mass(self, bag):
        return sum(self.weight[f] * k for f, k in bag.items())

    @staticmethod
    def bag(rows, names, side):
        bag = collections.Counter()
        shapes = [r[1].split(' ')[0] + ('[' if '[' in r[1] else '') for r in rows]
        for i in range(len(shapes) - 2):
            bag[('shape',) + tuple(shapes[i:i + 3])] += 1
        for _, _, kind, value in rows:
            if kind == 'call':
                value = names.get(value) if side == 'old' else (value if value in names else None)
                if value is None:
                    continue
            if kind:
                bag[(kind, value)] += 1
        return bag

    def window(self, a):
        """(low, high): the 2002 addresses between the anchors around a."""
        i = bisect.bisect_left(self.run, a)
        low = self.pairs[self.run[i - 1]] if i else 0
        if i < len(self.run) and self.run[i] == a:
            i += 1
        return low, self.pairs[self.run[i]] if i < len(self.run) else 1 << 32

    def rank(self, a, without=()):
        """[(score, old address, in the window)], best first."""
        bag = self.bag(self.data['new'][a], self.pairs, 'new')
        low, high = self.window(a)
        mine = self.mass(bag)
        cand = {b for f in bag for b in self.index.get(f, ())}
        cand |= {b for b in self.bags if low < b < high}
        out = []
        for b in cand:
            if b in without:
                continue
            other = self.bags[b]
            both = sum(self.weight[f] * min(k, other[f]) for f, k in bag.items() if f in other)
            out.append((2 * both / (mine + self.total[b] or 1), b, low <= b <= high))
        return sorted(out, reverse=True)[:5]

    def find(self, a, without=()):
        """(old address or None, score, in window, runner-up score)."""
        got = self.rank(a, without)
        if not got:
            return None, 0.0, False, 0.0
        score, b, inside = got[0]
        second = got[1][0] if len(got) > 1 else 0.0
        taken = self.back.get(b, a) != a
        ok = not taken and score >= (MIN_IN if inside else MIN) and score >= MARGIN * second
        return (b if ok else None), score, inside, second


def size(rows):
    return rows[-1][0] - rows[0][0] + 1 if rows else 0


def describe(m, a):
    if a not in m.data['new']:
        return f'{a:#x}\t-\tnot a thunk target'
    same = m.data['same'].get(a, [])
    if a in m.data['unique']:
        return f'{a:#x}\t{m.data["unique"][a]:#x}\tequal body\t{size(m.data["new"][a])}'
    b, score, inside, second = m.find(a)
    got = m.rank(a)
    old = m.data['old'].get(got[0][1]) if got else None
    return (f'{a:#x}\t{b:#x}' if b else f'{a:#x}\t-') + (
        f'\t{"changed body" if b else "refused"}\t{size(m.data["new"][a])} / {size(old) if old else 0}'
        f'\tscore {score:.2f} next {second:.2f}{" in window" if inside else ""}'
        + (f' best {got[0][1]:#x}' if got and not b else '') + (f' equal twins {len(same)}' if same else ''))


def lines(m, rows, side):
    """The body as comparable lines: a call by its retail address, a string by its text."""
    names = m.back if side == 'old' else {a: a for a in m.pairs}
    out = []
    for _, shape, kind, value in rows:
        if kind == 'call':
            shape = shape.replace('FUNC', hex(names[value]) if value in names else '?')
        elif kind == 'str':
            shape += f'  "{value[:60]}"'
        out.append(shape)
    return out


def cmd_diff(m, a, old):
    b = old or m.data['unique'].get(a) or m.find(a)[0]
    if not b:
        raise SystemExit(describe(m, a))
    new, was = m.data['new'][a], m.data['old'][b]
    print(f'retail {a:#x} ({size(new)}) against 2002 {b:#x} ({size(was)})')
    x, y = lines(m, was, 'old'), lines(m, new, 'new')
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, x, y, False).get_opcodes():
        if tag == 'equal':
            print(f'   = {i2 - i1} equal ({was[i1][0]:#x} / {new[j1][0]:#x})')
            continue
        for k in range(i1, i2):
            print(f'2002   {was[k][0]:#x}  {x[k]}')
        for k in range(j1, j2):
            print(f'retail {new[k][0]:#x}  {y[k]}')


def cmd_test(data, n, seed):
    """The control hides known pairs (64 bytes or more) from the matcher's anchors and asks for them; the null asks for
    the same functions once their counterpart is taken out of the 2002 image."""
    random.seed(seed)
    pool = [a for a in sorted(data['unique']) if size(data['new'][a]) >= 64]
    pick = random.sample(pool, n)
    m = Matcher(data, hide=set(pick))
    right = wrong = none = false = 0
    for a in pick:
        b = m.find(a)[0]
        right, wrong, none = right + (b == data['unique'][a]), wrong + (b not in (None, data['unique'][a])), none + (b is None)
        f = m.find(a, without={data['unique'][a]})[0]
        if f is not None:
            false += 1
    print(f'control: {n} known pairs hidden: found {right}, wrong {wrong}, refused {none}')
    print(f'null: the same {n} without their counterpart: accepted {false}')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('find')
    p.add_argument('addr', nargs='+')
    p = sub.add_parser('rows')
    p.add_argument('--tsv')
    p = sub.add_parser('diff')
    p.add_argument('addr')
    p.add_argument('old', nargs='?')
    p = sub.add_parser('test')
    p.add_argument('--n', type=int, default=200)
    p.add_argument('--seed', type=int, default=2002)
    a = ap.parse_args()
    data = load()
    if a.cmd == 'test':
        return cmd_test(data, a.n, a.seed)
    m = Matcher(data)
    if a.cmd == 'find':
        for x in a.addr:
            print(describe(m, int(x, 16)))
    elif a.cmd == 'diff':
        cmd_diff(m, int(a.addr, 16), int(a.old, 16) if a.old else None)
    else:
        reg = json.load(open(os.path.join(paths.DATA, 'budget-devices.json'), encoding='utf-8'))
        held = collections.defaultdict(set)
        for r in reg['rows'] if isinstance(reg, dict) else reg:
            if r['kind'] in ('copy-operator', 'class-view'):
                continue
            for x in [r.get('address')] + list(r.get('held') or ()):
                if x:
                    x = x if isinstance(x, str) else hex(x)
                    held[int(x, 16)].add(f'{r["kind"]} {r["file"].split("/")[-1]} {r.get("function") or ""}')
        out = [describe(m, x) + '\t' + '; '.join(sorted(held[x])) for x in sorted(held)]
        if a.tsv:
            open(a.tsv, 'w', encoding='utf-8').write('\n'.join(out) + '\n')
        print('\n'.join(out))


if __name__ == '__main__':
    main()
