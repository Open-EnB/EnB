"""The table of retail's functions against EA's 2002 client: every pair the tools can make, its difference classed by
machine, and the names the 2002 body gives that retail's has lost.

match2002.py pairs one changed function at a time, with bodymatch's unique equal bodies as its anchors. This tool runs
it over the whole image in rounds: equal twins are told apart by the window their neighbours give, and every pair found
becomes an anchor (known to its callers and its callees) of the next round. A changed pair must be the best of both sides.

    python tools/re/thunknames/table2002.py build [--tsv F]   make the pairs, write the table, print the summary
    python tools/re/thunknames/table2002.py test file|hidden|null   the controls and the null (below)
    python tools/re/thunknames/table2002.py names [--tsv F]   2a: the asserts and strings only the 2002 body has
    python tools/re/thunknames/table2002.py control           2a's control: the names both builds' asserts give, and its null
    python tools/re/thunknames/table2002.py shifts [--tsv F]  2c: the member offsets that moved, by object file
    python tools/re/thunknames/table2002.py bodies ADDR [OLD] both bodies side by side, by the table's pair

The classes of a changed pair, the first that fits:
    asserts     equal once the assert calls are taken out of both (an assert more or less, a line or a text changed)
    offsets     the same instructions, other immediates or displacements (a class or an enum grew)
    inlining    the calls of one side that the other lacks are functions whose own calls or constants the other holds
                instead: a hint by machine, to be read before it is used
    calls       the calls differ
    code        the same calls, other code
Controls: `file` pairs the functions without any string and asks whether the __FILE__ of their asserts agrees (the
strings then being an independent witness); `hidden` is match2002.py's. The null takes the true counterpart away.

Needs the 2002 image (ENB_CLIENT2002) and capstone. Reads both images and docs/data only.
"""
import argparse
import bisect
import collections
import difflib
import glob
import json
import os
import pickle
import random
import re
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bodymatch  # noqa: E402
import match2002  # noqa: E402
import paths  # noqa: E402

CACHE = os.path.join(paths.WORK, 'client2002', 'table2002.pickle')
TABLE = os.path.join(paths.DATA, 'pairs-2002.tsv')
ASSERTS = {'new': (0x4E9450, 0x4E9410), 'old': (0x4DEB20, 0x4DEAE0)}    # the two assert handlers of each image


def text(pe, va):
    """The C string at va, whole and of any length, else None."""
    try:
        raw = pe.at(va, 2000).split(b'\0')[0]
    except KeyError:
        return None
    return raw.decode('ascii') if raw and all(32 <= c < 127 or c in (9, 10, 13) for c in raw) else None


def trim(rows):
    """The function alone: what stands behind its padding (statics without a thunk, a jump table) is cut off."""
    for i in range(1, len(rows)):
        if rows[i][1].startswith('int3') and rows[i - 1][1].split(' ')[0] in ('ret', 'jmp', 'nop', 'int3'):
            rows = rows[:i]
            break
    while rows and rows[-1][1].startswith('nop'):
        rows = rows[:-1]
    return rows


def asserts(pe, rows, side):
    """([(row indices, line, file, expression)]) of the body's assert calls: push line / push file / push text / call."""
    out = []
    for i, r in enumerate(rows):
        if r[2] != 'call' or r[3] not in ASSERTS[side]:
            continue
        pushes = [j for j in range(max(0, i - 6), i) if rows[j][1].startswith('push ')][-3:]
        if len(pushes) < 3:
            continue
        vals = []
        for j in pushes:
            raw = pe.at(rows[j][0], 5)
            vals.append(raw[1] if raw[0] == 0x6A else int.from_bytes(raw[1:5], 'little') if raw[0] == 0x68 else 0)
        file, expr = text(pe, vals[1]) if vals[1] > pe.ib else None, text(pe, vals[2]) if vals[2] > pe.ib else None
        if file and re.search(r'\.(cpp|h|inl)$', file, re.I):
            out.append((pushes + [i], vals[0], file.split('\\G\\')[-1].lower(), expr or ''))
    return out


class Data:
    def __init__(self):
        self.raw = match2002.load()
        self.pe = {'new': bodymatch.PE(paths.CLIENT_EXE), 'old': bodymatch.PE(bodymatch.CLIENT2002)}
        self.rows = {s: {a: trim(r) for a, r in self.raw[s].items()} for s in ('new', 'old')}
        self.raw['new'], self.raw['old'] = self.rows['new'], self.rows['old']
        self.asserts = {s: {a: asserts(self.pe[s], r, s) for a, r in self.rows[s].items()} for s in ('new', 'old')}


class Fast(match2002.Matcher):
    """match2002.Matcher with the same score, its bags as sorted feature numbers: a whole round takes seconds. A feature
    a body holds k times is k features, so that the overlap of two bags is a sum over the numbers both have."""
    fixed = {}      # {id of a side's rows: (rows, {address: (numbers of its strings, constants and shapes)})}
    number, first = {}, []

    def __init__(self, raw, pairs):
        self.data, self.pairs = raw, pairs
        self.back = {b: a for a, b in pairs.items()}
        self.run = match2002.longest_run(sorted(pairs.items()))
        self.order = sorted(raw['old'])
        self.callers = {s: self.called(raw[s]) for s in ('new', 'old')}
        bags = {b: self.numbers('old', b, self.back) for b in self.order}
        flat = np.concatenate([bags[b] for b in self.order])
        owner = np.repeat(np.arange(len(self.order)), [len(bags[b]) for b in self.order])
        self.mine = {a: self.numbers('new', a, None) for a in raw['new']}
        n = len(self.number)
        by = np.argsort(flat, kind='stable')
        self.post, count = owner[by], np.bincount(flat, minlength=n)
        self.at = np.concatenate([[0], np.cumsum(count)])
        one = count[np.array(self.first)]           # a feature weighs by the bodies that hold it at all
        self.w = np.log(len(self.order) / np.maximum(one, 1))
        self.total = np.bincount(owner, weights=self.w[flat], minlength=len(self.order))
        self.place = np.array(self.order)

    def numbers(self, side, a, names):
        rows = self.data[side]
        if id(rows) not in self.fixed:
            self.fixed[id(rows)] = (rows, {})
        cache = self.fixed[id(rows)][1]
        if a not in cache:
            cache[a] = self.count(self.still(rows[a]))
        seen = collections.Counter()
        for r in rows[a]:
            if r[2] == 'call':
                v = names.get(r[3]) if side == 'old' else (r[3] if r[3] in self.pairs else None)
                if v is not None:
                    seen[('call', v)] += 1
        for c in self.callers[side].get(a, ()):
            v = names.get(c) if side == 'old' else (c if c in self.pairs else None)
            if v is not None:
                seen[('caller', v)] += 1
        return np.concatenate([cache[a], self.count(seen)]) if seen else cache[a]

    @staticmethod
    def called(rows):
        out = collections.defaultdict(set)
        for a, body in rows.items():
            for r in body:
                if r[2] == 'call' and r[3] in rows:
                    out[r[3]].add(a)
        return out

    @staticmethod
    def still(rows):
        """The features no pairing changes (Matcher.bag's without the calls)."""
        return match2002.Matcher.bag([r if r[2] != 'call' else (r[0], r[1], None, None) for r in rows], {}, 'new')

    def count(self, bag):
        out = []
        for f, k in bag.items():
            for i in range(k):
                v = self.number.get((f, i))
                if v is None:
                    v = self.number[(f, i)] = len(self.first)
                    self.first.append(self.number[(f, 0)])
                out.append(v)
        return np.array(out, dtype=np.int64)

    def rank(self, a, without=()):
        mine = self.mine[a]
        both = np.zeros(len(self.order))
        for f in mine:
            lo, hi = self.at[f], self.at[f + 1]
            if hi > lo:
                both[self.post[lo:hi]] += self.w[f]
        score = 2 * both / np.maximum(self.w[mine].sum() + self.total, 1e-9)
        low, high = self.window(a)
        top = np.argpartition(-score, 5)[:5]
        return sorted(((float(score[i]), int(self.place[i]), bool(low <= self.place[i] <= high)) for i in top), reverse=True)


def rounds(data, hide=(), strings=True, limit=8, log=print):
    """{retail: (2002, kind, score)}; kind is equal, twin (equal bodies told apart by place) or changed."""
    raw = dict(data.raw)
    if not strings:
        drop = lambda rows: [(v, s, None if k == 'str' else k, x) for v, s, k, x in rows]  # noqa: E731
        raw['new'] = {a: drop(r) for a, r in raw['new'].items()}
        raw['old'] = {a: drop(r) for a, r in raw['old'].items()}
    got = {a: (b, 'equal', 1.0) for a, b in raw['unique'].items() if a not in hide}
    twins = collections.defaultdict(lambda: ([], []))
    for a, old in raw['same'].items():
        if a not in raw['unique'] and old and a not in hide:
            twins[tuple(old)][0].append(a)
    left = [a for a, old in raw['same'].items() if not old or a in hide]
    for turn in range(limit):
        before = len(got)
        m = Fast(raw, {a: p[0] for a, p in got.items()})
        for old, (news, _) in twins.items():
            free = [b for b in old if b not in m.back]
            spot = collections.defaultdict(list)
            for a in news:
                if a not in got:
                    low, high = m.window(a)
                    for b in free:
                        if low < b < high:
                            spot[b].append(a)
            hits = collections.Counter(a for v in spot.values() for a in v)
            for b, v in spot.items():
                if len(v) == 1 and hits[v[0]] == 1:
                    got[v[0]] = (b, 'twin', 1.0)
        best = {}
        for a in left:
            if a in got or len(raw['new'][a]) < 4:
                continue
            b, score, inside, _ = m.find(a)
            if b is not None and b not in m.back and (b not in best or best[b][1] < score):
                best[b] = (a, score)
        for b, (a, score) in best.items():
            got[a] = (b, 'changed', score)
        log(f'round {turn + 1}: {len(got)} pairs (+{len(got) - before})')
        if len(got) - before < 5:
            break
    return got


def classify(data, pairs, back, a, b):
    """(class, detail)."""
    new, old = data.rows['new'][a], data.rows['old'][b]
    new = [r for i, r in enumerate(new) if i not in {j for x in data.asserts['new'][a] for j in x[0]}]
    old = [r for i, r in enumerate(old) if i not in {j for x in data.asserts['old'][b] for j in x[0]}]
    def same(p, q):
        """Two rows, 2002's and retail's: 2 equal, 1 equal but for a number, 0 different. A callee without a pair is no
        difference when the other side's has none either."""
        if p[2] != q[2] and 'const' not in (p[2], q[2]):
            return 0
        if p[2] == 'call':
            return 2 * (p[1] == q[1] and (pairs.get(q[3], q[3]) == p[3] or q[3] not in pairs and p[3] not in back))
        if p[2] == 'str' and p[3] != q[3]:
            return 0
        if p[1] == q[1]:
            return 2
        mask = lambda t: re.sub(r'\b(0x[0-9a-f]+|\d+)\b', 'N', t)  # noqa: E731
        return int(mask(p[1]) == mask(q[1]))
    x, y = old, new
    if len(x) == len(y):
        like = [same(p, q) for p, q in zip(x, y)]
        if min(like, default=2) == 2:
            return 'asserts', ''
        if min(like) == 1:
            return 'offsets', f'{like.count(1)} of {len(x)}'
    # a callee both images have is ('both', its 2002 address); one without a pair belongs to its own side
    token = {'new': lambda f: ('both', pairs[f]) if f in pairs else ('new', f),
             'old': lambda f: ('both', f) if f in back else ('old', f)}
    cn, co = (collections.Counter(token[s](r[3]) for r in rows if r[2] == 'call') for s, rows in (('new', new), ('old', old)))
    more, less = cn - co, co - cn
    lone = sum(k for (s, _), k in more.items() if s == 'new'), sum(k for (s, _), k in less.items() if s == 'old')
    if not more and not less:
        return 'code', f'{len(x)} / {len(y)}'
    if sum(more.values()) == lone[0] == lone[1] == sum(less.values()):
        return 'code', f'{len(x)} / {len(y)}, {lone[0]} callees without a pair'
    leaves = []

    def inner(f, side):
        """The calls inside callee f, read in the image whose body still calls it."""
        kind, v = f
        v = back.get(v) if kind == 'both' and side == 'new' else v
        body = data.rows[side].get(v)
        return None if body is None else (collections.Counter(token[side](r[3]) for r in body if r[2] == 'call'), len(body))

    def expanded(extra, other, side):
        """Every callee of `extra` is one whose own calls the other body makes itself."""
        nested = collections.Counter()
        for f in extra:
            got = inner(f, side)
            if got:
                nested += got[0]
        for f in extra:
            got = inner(f, side)
            if got is None or any(c not in other for c in got[0]):
                return False
            if not got[0]:
                leaves.append(f)
                if got[1] > 40:
                    return False
        return True

    def without_nested(extra, by, side):
        """`extra` less the calls that stand there because a callee of `by` was expanded."""
        inside = {c for f in by for c in (inner(f, side) or ({}, 0))[0]}
        return {f for f in extra if f not in inside}
    if expanded(without_nested(more, less, 'old'), co, 'new') and expanded(without_nested(less, more, 'new'), cn, 'old'):
        leaf = f', {len(leaves)} leaf' if leaves else ''
        return 'inlining', f'+{sum(more.values())} -{sum(less.values())}{leaf}'
    return 'calls', f'+{sum(more.values())} -{sum(less.values())}'


def units():
    """{address: (object file, our name)}, from the ledger's shards and symbols.json."""
    unit = {}
    for f in glob.glob(os.path.join(paths.DATA, 'imports', '**', '*.json'), recursive=True):
        d = json.load(open(f, encoding='utf-8'))
        rel = os.path.relpath(f, os.path.join(paths.DATA, 'imports')).replace(os.sep, '/')[:-5]
        for x in d.get('in_tree', ()) if isinstance(d, dict) else ():
            unit[int(x, 16)] = rel
    out = {}
    for s in json.load(open(os.path.join(paths.DATA, 'symbols.json'), encoding='utf-8')):
        a = int(s['address'], 16)
        out[a] = (unit.get(a, ''), s['name'])
    for a, u in unit.items():
        out.setdefault(a, (u, ''))
    return out


def load(fresh=False):
    """(data, {retail: (2002, kind, score)}), cached."""
    data = Data()
    if not fresh and os.path.exists(CACHE) and os.path.getmtime(CACHE) > os.path.getmtime(__file__):
        return data, pickle.load(open(CACHE, 'rb'))
    pairs = rounds(data)
    pickle.dump(pairs, open(CACHE, 'wb'))
    return data, pairs


def table(data, got):
    """[(retail, 2002, kind, class, detail, score, unit, name)]."""
    where = units()
    pairs = {a: p[0] for a, p in got.items()}
    back = {b: a for a, b in pairs.items()}
    out = []
    for a in sorted(data.rows['new']):
        unit, name = where.get(a, ('', ''))
        if a in got:
            b, kind, score = got[a]
            cls, detail = ('equal', '') if kind != 'changed' else classify(data, pairs, back, a, b)
            out.append((a, b, kind, cls, detail, score, unit, name))
        else:
            twins = len(data.raw['same'].get(a, ()))
            out.append((a, 0, '-', 'twins' if twins else 'unpaired', str(twins or ''), 0.0, unit, name))
    return out


def cmd_build(a):
    data, got = load(fresh=True)
    rows = table(data, got)
    with open(a.tsv, 'w', encoding='utf-8', newline='\n') as f:
        f.write('# written by tools/re/thunknames/table2002.py build: retail functions whose 2002 body differs\n')
        f.write('retail\t2002\tclass\tdetail\tsizes\tscore\tunit\n')
        for x, b, kind, cls, detail, score, unit, name in rows:
            if kind == 'changed':
                f.write(f'{x:#x}\t{b:#x}\t{cls}\t{detail}\t{match2002.size(data.rows["new"][x])} / '
                        f'{match2002.size(data.rows["old"][b])}\t{score:.2f}\t{unit}\n')
    kinds = ['equal', 'twins', 'asserts', 'offsets', 'inlining', 'calls', 'code', 'unpaired']
    print('all', dict(collections.Counter(r[3] for r in rows)))
    per = collections.defaultdict(collections.Counter)
    for r in rows:
        per[r[6]][r[3]] += 1
    with open(os.path.join(paths.WORK, 'client2002', 'by-object.tsv'), 'w', encoding='utf-8') as f:
        f.write('unit\t' + '\t'.join(kinds) + '\n')
        for u in sorted(per):
            f.write(u + '\t' + '\t'.join(str(per[u][k]) for k in kinds) + '\n')


def agree(data, got, kinds=('changed',)):
    """How many pairs with asserts on both sides name a common __FILE__."""
    same = differ = 0
    wrong = []
    for a, (b, kind, _) in got.items():
        if kind not in kinds:
            continue
        x, y = ({r[2] for r in data.asserts[s][v] if r[2].endswith('.cpp')} for s, v in (('new', a), ('old', b)))
        if x and y:
            if x & y:
                same += 1
            else:
                differ += 1
                wrong.append((a, b))
    return same, differ, wrong


def cmd_test(a):
    """The parts are independent: run them side by side."""
    data = Data()
    quiet = lambda *_: None  # noqa: E731
    random.seed(a.seed)
    if a.part == 'file':
        got = rounds(data, strings=False, log=quiet)
        same, differ, wrong = agree(data, got)
        keys = [x for x, p in got.items() if p[1] == 'changed']
        print(f'file control: {len(keys)} changed pairs made without strings; of those with a .cpp assert on both sides '
              f'{same} name the same file, {differ} another: {" ".join("%x/%x" % w for w in wrong[:12])}')
        texts = [{v: {r[3] for r in data.asserts[s][v]} - {''} for v in data.rows[s]} for s in ('new', 'old')]
        files = [{v: {r[2] for r in data.asserts[s][v]} for v in data.rows[s]} for s in ('new', 'old')]
        order = [b for b in sorted(data.rows['old']) if texts[1][b]]
        place = {b: i for i, b in enumerate(order)}
        hit = miss = near = total = 0
        for x in keys:
            b = got[x][0]
            if not texts[0][x] or not texts[1][b]:
                continue
            hit, miss = hit + bool(texts[0][x] & texts[1][b]), miss + (not texts[0][x] & texts[1][b])
            i = place[b] + 1
            if i < len(order) and files[1][order[i]] & files[0][x]:
                total += 1
                near += bool(texts[0][x] & texts[1][order[i]])
        print(f'  of those with assert texts on both sides {hit} share one, {miss} none; against the next function of the same '
              f'file {near} of {total} share one')
        mixed = [got[x][0] for x in keys]
        random.shuffle(mixed)
        same, differ, _ = agree(data, {k: (b, 'changed', 0) for k, b in zip(keys, mixed)})
        print(f'  the same pairs shuffled: {same} the same file, {differ} another')
        return
    pool = [x for x in sorted(data.raw['unique']) if match2002.size(data.rows['new'][x]) >= 64]
    pick = random.sample(pool, a.n)
    if a.part == 'null':
        cut = {data.raw['unique'][x] for x in pick}
        data.raw['old'] = {b: r for b, r in data.raw['old'].items() if b not in cut}
        data.raw['same'] = {x: [b for b in v if b not in cut] for x, v in data.raw['same'].items()}
        null = rounds(data, hide=set(pick), log=quiet)
        print(f'null: {a.n} equal pairs with the counterpart taken away: accepted {sum(x in null for x in pick)}')
        return
    hidden = rounds(data, hide=set(pick), log=quiet)
    right = sum(hidden[x][0] == data.raw['unique'][x] for x in pick if x in hidden)
    found = sum(x in hidden for x in pick)
    print(f'hidden control: {a.n} equal pairs hidden: right {right}, wrong {found - right}, refused {a.n - found}')


def cmd_control(a):
    """2a's control: every assert of a changed 2002 body, set against the retail assert at the same place of the aligned
    bodies (the texts hidden from the alignment). The names of the 2002 text must be the retail text's. The nulls set
    the 2002 body against the next function of the same file, and the pairs at random."""
    data, got = load()
    word = re.compile(r'[A-Za-z_]\w+')
    tagged = collections.defaultdict(set)   # {our name tagged 5 by an assert or a string: the files that declare it}
    for root, _, files in os.walk(os.path.join(paths.REPO, 'app')):
        for f in files:
            if f.endswith(('.cpp', '.h')):
                for row in open(os.path.join(root, f), encoding='utf-8', errors='replace'):
                    if re.search(r'// NAME 5 (assert|string)', row):
                        for w in word.findall(row.split('//')[0]):
                            tagged[w].add(f)

    def places(x, b):
        """[(the 2002 text, the retail text or None)]."""
        shape = []
        for side, v in (('old', b), ('new', x)):
            sites = {r[0][-1]: r for r in data.asserts[side][v]}
            hide = {j for r in sites.values() for j in r[0][:-1]}
            shape.append([('ASSERT' if i in sites else r[1].split(' ')[0], sites.get(i))
                          for i, r in enumerate(data.rows[side][v]) if i not in hide])
        out = []
        m = difflib.SequenceMatcher(None, [r[0] for r in shape[0]], [r[0] for r in shape[1]], False)
        for i, j, n in m.get_matching_blocks():
            if n >= 6:
                out += [(shape[0][i + k][1][3], shape[1][j + k][1][3]) for k in range(n) if shape[0][i + k][1]]
        return out

    def score(pairs):
        same = total = names = right = 0
        for x, b in pairs:
            for was, now in places(x, b):
                if not was or not now:
                    continue
                total, same = total + 1, same + (was == now)
                for w in set(word.findall(now)) & tagged.keys():
                    names, right = names + 1, right + (w in word.findall(was))
        return f'{total} aligned asserts, {same} with the same text; names our source carries at 5: {names}, {right} of them given by 2002'
    keys = [(x, p[0]) for x, p in got.items() if p[1] == 'changed' and data.asserts['new'][x] and data.asserts['old'][p[0]]]
    print('control:', score(keys))
    file = collections.defaultdict(list)
    for x, b in sorted(keys):
        file[data.asserts['old'][b][0][2]].append((x, b))
    other = [(v[i][0], v[(i + 1) % len(v)][1]) for v in file.values() if len(v) > 1 for i in range(len(v))]
    print('null 1 (the next function of the file):', score(other))
    random.seed(2002)
    mixed = [b for _, b in keys]
    random.shuffle(mixed)
    print('null 2 (the pairs shuffled):', score(list(zip([x for x, _ in keys], mixed))))


def cmd_names(a):
    """The assert expressions and strings of a 2002 body that the retail body lacks."""
    data, got = load()
    where = units()
    out = []
    for x, (b, kind, score) in sorted(got.items()):
        if kind != 'changed':
            continue
        new, old = data.asserts['new'][x], data.asserts['old'][b]
        have = {r[3] for r in new}
        used = {data.rows['old'][b][j][0] for r in old for j in r[0]}
        for _, line, file, expr in old:
            if expr not in have:
                out.append((x, b, 'assert', expr, f'{file}:{line}', score))
        have = {r[3] for r in data.rows['new'][x] if r[2] == 'str'}
        for r in data.rows['old'][b]:
            if r[2] == 'str' and r[0] not in used and r[3] not in have and not r[3].startswith('e:\\build'):
                out.append((x, b, 'string', r[3], '', score))
    everywhere = {s: {r[3] for rows in data.rows[s].values() for r in rows if r[2] == 'str'} | {
        r[3] for v in data.asserts[s].values() for r in v} for s in ('new', 'old')}
    with open(a.tsv, 'w', encoding='utf-8', newline='\n') as f:
        f.write('retail\t2002\tkind\ttext\tat\tscore\tin retail elsewhere\tunit\tours\n')
        for x, b, kind, t, at, score in out:
            unit, name = where.get(x, ('', ''))
            f.write(f'{x:#x}\t{b:#x}\t{kind}\t{t!r}\t{at}\t{score:.2f}\t{"yes" if t in everywhere["new"] else "no"}\t{unit}\t{name}\n')
    seen = {t for _, _, _, t, _, _ in out}
    lost = everywhere['old'] - everywhere['new']
    lone = sorted(t for t in lost if t not in seen)
    print(f'{len(out)} texts in {len({r[0] for r in out})} pairs -> {a.tsv}; {len(lost)} texts only the 2002 image has, '
          f'{len(lone)} of them in no pair')
    for side_b, rows in data.asserts['old'].items():
        for r in rows:
            if r[3] in lone:
                print(f'  unpaired 2002 {side_b:#x} {r[2]}:{r[1]} {r[3]}')


def cmd_shifts(a):
    """For the offsets class: every [reg + X] of 2002 that stands at [reg + Y] in retail."""
    data, got = load()
    where = units()
    pairs = {x: p[0] for x, p in got.items()}
    back = {b: x for x, b in pairs.items()}
    per = collections.defaultdict(collections.Counter)
    for x, (b, kind, _) in got.items():
        if kind != 'changed' or classify(data, pairs, back, x, b)[0] != 'offsets':
            continue
        skip = {s: {j for r in data.asserts[s][v] for j in r[0]} for s, v in (('new', x), ('old', b))}
        rows = [[r for i, r in enumerate(data.rows[s][v]) if i not in skip[s]] for s, v in (('old', b), ('new', x))]
        for p, q in zip(*rows):
            if p[1] != q[1]:
                f, g = (re.findall(r'\[e(?!sp|bp)\w\w \+ (0x[0-9a-f]+|\d+)\]', r[1]) for r in (p, q))
                if f and g and f != g:
                    per[where.get(x, ('', ''))[0]][(int(f[0], 0), int(g[0], 0))] += 1
    with open(a.tsv, 'w', encoding='utf-8', newline='\n') as f:
        f.write('unit\t2002\tretail\tshift\tuses\n')
        for u in sorted(per):
            for (p, q), n in sorted(per[u].items()):
                f.write(f'{u}\t{p:#x}\t{q:#x}\t{q - p:+#x}\t{n}\n')
    print(f'{sum(map(len, per.values()))} moved offsets in {len(per)} objects -> {a.tsv}')


def cmd_bodies(a):
    data, got = load()
    x = int(a.addr, 16)
    b = int(a.old, 16) if a.old else got[x][0]
    m = match2002.Matcher(dict(data.raw, unique={k: p[0] for k, p in got.items()}))
    old, new = match2002.lines(m, data.rows['old'][b], 'old'), match2002.lines(m, data.rows['new'][x], 'new')
    print(f'retail {x:#x} against 2002 {b:#x}')
    for s in difflib.unified_diff(old, new, '2002', 'retail', lineterm='', n=a.context):
        print(s)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    out = os.path.join(paths.WORK, 'client2002')
    for name, default, fn in (('build', TABLE, cmd_build), ('names', os.path.join(out, 'names2002.tsv'), cmd_names),
                              ('shifts', os.path.join(out, 'shifts2002.tsv'), cmd_shifts)):
        p = sub.add_parser(name)
        p.add_argument('--tsv', default=default)
        p.set_defaults(fn=fn)
    p = sub.add_parser('test')
    p.add_argument('part', choices=('file', 'hidden', 'null'))
    p.add_argument('--n', type=int, default=400)
    p.add_argument('--seed', type=int, default=2002)
    p.set_defaults(fn=cmd_test)
    sub.add_parser('control').set_defaults(fn=cmd_control)
    p = sub.add_parser('bodies')
    p.add_argument('addr')
    p.add_argument('old', nargs='?')
    p.add_argument('--context', type=int, default=3)
    p.set_defaults(fn=cmd_bodies)
    a = ap.parse_args()
    a.fn(a)


if __name__ == '__main__':
    main()
