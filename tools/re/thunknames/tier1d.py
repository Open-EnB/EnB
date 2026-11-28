"""Tier 1d (no model): class-name candidates from string literals TIED to a class, for tier2_eval.py to score.

The dictionary search (classsearch2.py) tries every identifier of client.exe on every class, so its multiplier
(1.86M candidates) drowns any class with few open slots. Here a literal is a candidate only for the classes the
binary itself ties it to, so a class gets tens to a few thousand candidates. Four ties, each written to its own
proposal directory (its own multiplier and its own salted null in tier2_eval.py):
  own     a string one of the class's own functions references (assert conditions, `__FILE__`, log text)
  table   a string pointer in .data / .rdata within 3 dwords of a pointer to one of the class's functions, thunks
          or vtables (registration and name tables: {char *, function}, {char *, ..., vtable})
  arg     a string pushed at most 24 bytes before a call of one of the class's functions (constructor and
          registration arguments), in another class's code
  callee  a string of a function that calls the class anywhere in its body (loose; another class's code)
Candidates per string: a path gives its stem (`ui_item_info` -> UiItemInfo, UIItemInfo, ItemInfo); other text gives
its identifier tokens, the camel-case joins of 1-4 adjacent words and the word subsets of its title (the text
before a format's `{`); assert conditions also give the tokens with `m_` / `p` / `the` prefixes stripped. Each base x SUFFIXES (--suffixes small|full). A class's bases are ranked by
the number of distinct ties and capped (--cap).

No disassembler: references are imm32 matches behind an opcode that takes one (strrefs.py's rule); calls are
`E8 rel32` whose destination is a known function start or thunk slot.

Usage: python tools/re/thunknames/tier1d.py [--state F] [--cap 150] [--suffixes small|full] [--out DIR]
       then, per tie:  python tools/re/thunknames/tier2_eval.py --props DIR/<tie> --out DIR/<tie>/eval --perm 1000
Writes DIR/<tie>/t1d_<tie>.tsv (CLASS lines) and DIR/ties.tsv (class, tie, base, count, an example string);
DIR defaults to .work/names/t1d-<suffixes>.
"""
import argparse
import bisect
import collections
import csv
import json
import os
import re
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import paths  # noqa: E402  (also puts tools/re on sys.path)
from clientimage import ClientImage  # noqa: E402
from gapguess import State, class_of  # noqa: E402
from tier2_eval import open_slots  # noqa: E402

SMALL = ['', 'Class', 'Struct']
FULL = SMALL + ['Interface', 'InterfaceClass', 'Manager', 'ManagerClass', 'Mgr', 'MgrClass', 'Packet', 'PacketClass',
                'Window', 'WindowClass', 'Gadget', 'GadgetClass', 'View', 'ViewClass', 'Object', 'ObjectClass',
                'Obj', 'ObjClass', 'Data', 'DataClass', 'Info', 'InfoClass', 'Node', 'NodeClass', 'Handler',
                'HandlerClass', 'Task', 'TaskClass', 'Effect', 'EffectClass']
STOP = {'the', 'and', 'for', 'not', 'with', 'from', 'this', 'that', 'have', 'has', 'was', 'are', 'you', 'your',
        'can', 'cannot', 'null', 'true', 'false', 'int', 'char', 'void', 'float', 'bool', 'const', 'static',
        'cast', 'size', 'sizeof', 'unsigned', 'long', 'short', 'double', 'return', 'failed', 'error', 'invalid',
        'unable', 'could', 'should', 'into', 'will', 'does', 'did', 'but', 'its', 'too', 'out', 'beta', 'build',
        'app', 'cpp', 'std', 'string', 'begin', 'end', 'second', 'first', 'get', 'set'}
WORD = re.compile(r'[A-Za-z][A-Za-z0-9]*')
IDENT = re.compile(r'[A-Za-z_][A-Za-z0-9_]{2,}')
OK = re.compile(r'[A-Za-z_]\w*\Z')


def cap1(w):
    return w[:1].upper() + w[1:]


def bases_of(s):
    """The class-name bases one string suggests."""
    out = set()
    s = s.strip()
    if not s or len(s) > 200:
        return out
    if re.search(r'\.(cpp|h|hpp|c|inl)\Z', s, re.I) or '\\' in s:
        stem = re.split(r'[\\/]', s)[-1].rsplit('.', 1)[0]
        parts = [p for p in re.split(r'[_\W]+', stem) if p]
        if not parts:
            return out
        out.add(stem)
        out.add(''.join(cap1(p) for p in parts))
        if parts[0].lower() in ('ui', 'fp', 'bw', 'ww', 'net'):
            out.add(parts[0].upper() + ''.join(cap1(p) for p in parts[1:]))
            if len(parts) > 1:
                out.add(''.join(cap1(p) for p in parts[1:]))
        return {b for b in out if OK.match(b)}
    for m in IDENT.finditer(s):
        t = m.group()
        if t.lower() in STOP:
            continue
        out.add(t)
        out.add(cap1(t))
        u = re.sub(r'\A(?:m_|_+)', '', t)
        u = re.sub(r'\A(?:p|the|my|g_|s_)(?=[A-Z])', '', u)
        if len(u) > 2 and u != t:
            out.add(cap1(u))
        if '_' in t.strip('_'):
            out.add(''.join(cap1(p) for p in t.split('_') if p))
    # a title (the text before a format's first `{ : % = (`), split at case changes too: every order-preserving
    # subset of its words, and each with its first word moved to the end or its last to the front
    # ("Request Gadget Control" -> RequestGadget; "Request Rescue" -> RescueRequest)
    title = [w for t in WORD.findall(re.split(r'[{:%=(]', s)[0])
             for w in re.findall(r'[A-Z]+(?=[A-Z][a-z])|[A-Z]?[a-z]+|[A-Z]+|[0-9]+', t)]
    if 1 <= len(title) <= 5:
        for mask in range(1, 1 << len(title)):
            seq = [cap1(w) for k, w in enumerate(title) if mask >> k & 1]
            out.add(''.join(seq))
            if len(seq) > 1:
                out.add(''.join(seq[1:] + seq[:1]))
                out.add(''.join(seq[-1:] + seq[:-1]))
    words = [w for w in WORD.findall(s)]
    if len(words) <= 6:
        for n in (2, 3, 4):
            for i in range(len(words) - n + 1):
                seq = words[i:i + n]
                if any(w.lower() in STOP for w in (seq[0], seq[-1])):
                    continue
                out.add(''.join(cap1(w) for w in seq))
    return {b for b in out if OK.match(b) and 3 <= len(b) <= 40 and b.lower() not in STOP}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--state', default=paths.STATE)
    ap.add_argument('--cap', type=int, default=150, help='bases kept per class and tie')
    ap.add_argument('--suffixes', choices=('small', 'full'), default='small')
    ap.add_argument('--out', default=None)
    a = ap.parse_args()
    out_dir = a.out or paths.workdir('t1d-' + a.suffixes)
    suffixes = SMALL if a.suffixes == 'small' else FULL

    st = State(a.state)
    open_by = open_slots(st)
    ci = ClientImage(paths.CLIENT_EXE, check=False)
    data = ci.data

    # function / thunk / vtable address -> our class
    target_of_slot = dict(st.table)
    cls_at = {}
    for i, (slot, target) in enumerate(st.table):
        c = st.names[i] and class_of(st.names[i])
        if c:
            cls_at[target] = c
            cls_at[slot] = c
    func_starts = set(target_of_slot.values())
    for x in json.load(open(paths.SYMBOLS)):
        ad = int(x['address'], 16)
        if x['kind'] == 'function':
            func_starts.add(ad)
            c = class_of(x['name'])
            if c:
                cls_at.setdefault(ad, c)
        elif x['kind'] == 'vtable':
            m = re.match(r'\?\?_7([A-Za-z_]\w*)@@6B', x['name'])
            if m:
                cls_at.setdefault(ad, m.group(1))
    # a class renamed by an anchor keeps one spelling per slot; only classes with open slots matter below
    want = set(open_by)
    starts = sorted(func_starts)

    strings = {}
    for sec in ('.rdata', '.data'):
        s0, s1, raw = ci.section(sec)
        blob = data[raw:raw + (s1 - s0)]
        for m in re.finditer(rb'[\x20-\x7e\t\r\n]{4,}\x00', blob):
            strings[s0 + m.start()] = m.group()[:-1].decode('latin1')
    sv = np.array(sorted(strings), dtype=np.uint32)

    ties = collections.defaultdict(lambda: collections.defaultdict(set))   # tie -> (class, base) -> {evidence}
    example = {}

    def add(tie, cls, sva, ev):
        if cls not in want:
            return
        for b in bases_of(strings[sva]):
            if b == cls:
                continue
            ties[tie][(cls, b)].add(ev)
            example.setdefault((tie, cls, b), strings[sva][:80])

    # .text: string references and calls per function
    t0, t1, traw = ci.section('.text')
    body = data[traw:traw + (t1 - t0)]
    arr = np.frombuffer(body, dtype=np.uint8)
    n = len(arr) - 4
    v = (arr[0:n].astype(np.uint32) | (arr[1:n + 1].astype(np.uint32) << 8) |
         (arr[2:n + 2].astype(np.uint32) << 16) | (arr[3:n + 3].astype(np.uint32) << 24))
    refs = []                                             # (va of the imm32, string va, is push)
    for off in np.nonzero(np.isin(v, sv))[0]:
        off = int(off)
        if off < 1:
            continue
        op = body[off - 1]
        ok = op == 0x68 or 0xB8 <= op <= 0xBF or (off >= 2 and body[off - 2] in (0xC7, 0x8D, 0x8B, 0xA1)) \
            or (off >= 3 and body[off - 3] == 0xC7) or (off >= 4 and body[off - 4] == 0xC7)
        if ok:
            refs.append((t0 + off, int(v[off]), op == 0x68))
    dest_ok = np.array(sorted(func_starts | set(target_of_slot)), dtype=np.uint32)
    e8 = np.nonzero(arr[:n] == 0xE8)[0]
    dst = (v[e8 + 1].astype(np.int64) + e8 + 5 + t0) & 0xFFFFFFFF
    keep = np.isin(dst.astype(np.uint32), dest_ok)
    calls = [(t0 + int(o), target_of_slot.get(int(d), int(d))) for o, d in zip(e8[keep], dst[keep])]
    # a pushed function address (`68 imm32` of a thunk or function start) counts as a call for the arg tie:
    # Register("name", &Class::Handler)
    p68 = np.nonzero(arr[:n] == 0x68)[0]
    pk = np.isin(v[p68 + 1], dest_ok)
    calls += [(t0 + int(o), target_of_slot.get(int(d), int(d))) for o, d in zip(p68[pk], v[p68 + 1][pk])]
    calls.sort()
    call_vas = [c[0] for c in calls]

    def func_of(va):
        j = bisect.bisect_right(starts, va) - 1
        return starts[j] if j >= 0 else None

    def func_end(f):
        j = bisect.bisect_right(starts, f)
        return starts[j] if j < len(starts) else t1

    by_func = collections.defaultdict(list)
    for va, sva, push in refs:
        f = func_of(va)
        if f is None:
            continue
        by_func[f].append(sva)
        c = cls_at.get(f)
        if c:
            add('own', c, sva, f)
        if push:
            j = bisect.bisect_left(call_vas, va)
            while j < len(calls) and calls[j][0] - va <= 24 and calls[j][0] < func_end(f):
                d = cls_at.get(calls[j][1])
                if d and d != c:
                    add('arg', d, sva, va)
                j += 1
    for f, svas in by_func.items():
        c = cls_at.get(f)
        j = bisect.bisect_left(call_vas, f)
        e = func_end(f)
        seen = set()
        while j < len(calls) and calls[j][0] < e:
            d = cls_at.get(calls[j][1])
            if d and d != c and d not in seen:
                seen.add(d)
                for sva in set(svas):
                    add('callee', d, sva, f)
            j += 1

    # .data / .rdata: a string pointer within 3 dwords of a pointer to a class's function, thunk or vtable
    for sec in ('.rdata', '.data'):
        s0, s1, raw = ci.section(sec)
        m = (s1 - s0) // 4
        w = np.frombuffer(data, dtype='<u4', count=m, offset=raw)
        is_str = np.isin(w, sv)
        for k in np.nonzero(is_str)[0]:
            k = int(k)
            sva = int(w[k])
            for d in range(-3, 4):
                if d == 0 or not 0 <= k + d < m:
                    continue
                p = int(w[k + d])
                c = cls_at.get(p)
                if c:
                    add('table', c, sva, s0 + 4 * k)

    rows = []
    for tie in ('own', 'table', 'arg', 'callee'):
        per = collections.defaultdict(list)
        for (cls, b), ev in ties[tie].items():
            per[cls].append((len(ev), b))
        d = os.path.join(out_dir, tie)
        os.makedirs(d, exist_ok=True)
        n_c = n_cand = 0
        with open(os.path.join(d, f't1d_{tie}.tsv'), 'w') as fo:
            for cls in sorted(per):
                best = sorted(per[cls], key=lambda t: (-t[0], t[1]))[:a.cap]
                seen = set()
                for cnt, b in best:
                    rows.append((cls, tie, b, cnt, example[(tie, cls, b)]))
                    stems = {b}
                    for suf in ('Class', 'Struct'):
                        if b.endswith(suf) and len(b) > len(suf):
                            stems.add(b[:-len(suf)])
                    for s in sorted(stems):
                        for suf in suffixes:
                            x = s + suf
                            if x != cls and x not in seen:
                                seen.add(x)
                                fo.write(f'CLASS\t{cls}\t{x}\n')
                n_c += 1
                n_cand += len(seen)
        print(f'{tie}: classes {n_c}, candidates {n_cand} (median per class '
              f'{int(np.median([min(len(x), a.cap) for x in per.values()])) if per else 0} bases)')
    with open(os.path.join(out_dir, 'ties.tsv'), 'w', newline='') as fo:
        wr = csv.writer(fo, delimiter='\t')
        wr.writerow(['class', 'tie', 'base', 'count', 'example'])
        wr.writerows(rows)
    print(f'string refs {len(refs)}, calls {len(calls)}, strings {len(strings)}, classes with open slots {len(want)}; '
          f'wrote {out_dir}')


if __name__ == '__main__':
    main()
