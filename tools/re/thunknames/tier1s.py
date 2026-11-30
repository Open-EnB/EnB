"""Tier 1s (no model): class-name candidates from the strings only ANOTHER build has (docs/binary.md §5.13), tied
to retail's classes through the function pairing, for tier2_eval.py to score. open-bfme's sibling-binary lever:
the other build is a source of strings (debug text, asserts, names removed by 2004), not a second hash order.

A sibling string (its text occurs nowhere in retail's .rdata / .data) referenced by sibling function F' becomes a
candidate for retail class C through one of three ties, each its own proposal directory:
  own     F' is paired with a retail function of C
  callee  F' calls a sibling function paired with a retail function of C (F' itself is usually unpaired: the
          code that used the string is what changed)
  vt      F' sits in a sibling vtable (a run of >= 3 function pointers in .rdata) whose paired members are of C
Candidates per string and suffixes: tier1d.py's (`bases_of`, --suffixes).

Siblings (files not in git, copied from the workstation's .work/):
  2002    .work/eadata/tree2002/release/client.exe, pairs .work/names/client2002/bodymatch.tsv (bodymatch.py; unique)
  csc     .work/csc/CSC.exe, pairs .work/csc/cscmap.json, function starts .work/csc/ghidra/funcs.tsv

Usage: python tools/re/thunknames/tier1s.py --sibling 2002|csc [--suffixes small|full] [--cap 300] [--out DIR]
       then per tie: python tools/re/thunknames/tier2_eval.py --props DIR/<tie> --out DIR/<tie>/eval --perm 200 --no-cross
Writes DIR/<tie>/t1s_<tie>.tsv and DIR/ties.tsv; DIR defaults to .work/names/t1s-<sibling>-<suffixes>.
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
from bodymatch import PE, CLIENT2002  # noqa: E402
from gapguess import State, class_of  # noqa: E402
from tier1d import bases_of, SMALL, FULL  # noqa: E402
from tier2_eval import open_slots  # noqa: E402

STR = re.compile(rb'[\x20-\x7e\t\r\n]{4,}\x00')


def sec(pe, name):
    """(start VA, bytes) of a section."""
    for n, va, vs, rp, rs in pe.secs:
        if n == name:
            return pe.ib + va, pe.d[rp:rp + min(vs, rs)]
    raise KeyError(name)


def strings_of(pe):
    out = {}
    for name in (b'.rdata', b'.data'):
        try:
            s0, blob = sec(pe, name)
        except KeyError:
            continue
        for m in STR.finditer(blob):
            out[s0 + m.start()] = m.group()[:-1].decode('latin1')
    return out


def retail_classes(st):
    """Retail function / thunk address -> our class."""
    cls_at = {}
    for i, (slot, target) in enumerate(st.table):
        c = st.names[i] and class_of(st.names[i])
        if c:
            cls_at[target] = c
    for x in json.load(open(paths.SYMBOLS)):
        if x['kind'] == 'function':
            c = class_of(x['name'])
            if c:
                cls_at.setdefault(int(x['address'], 16), c)
    return cls_at


def load_sibling(which):
    """(PE, sorted function starts, {thunk slot: target}, {sibling function: retail function})."""
    if which == '2002':
        pe = PE(CLIENT2002)
        th = dict(pe.thunks())
        pairs = {}
        for r in csv.DictReader(open(os.path.join(paths.WORK, 'client2002', 'bodymatch.tsv')), delimiter='\t'):
            if r['kind'] == 'unique':
                pairs[int(r['old_va'], 16)] = int(r['new_va'], 16)
        return pe, sorted(set(th.values())), th, pairs
    root = os.path.join(paths.REPO, '.work', 'csc')
    pe = PE(os.path.join(root, 'CSC.exe'))
    starts = sorted({int(line.split('\t')[0], 16) for line in open(os.path.join(root, 'ghidra', 'funcs.tsv'))
                     if re.match(r'[0-9a-fA-F]+\t', line)})
    pairs = {int(p['csc'], 16): int(p['client'], 16)
             for p in json.load(open(os.path.join(root, 'cscmap.json')))['pairs']}
    return pe, starts, {}, pairs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--sibling', choices=('2002', 'csc'), required=True)
    ap.add_argument('--state', default=paths.STATE)
    ap.add_argument('--cap', type=int, default=300)
    ap.add_argument('--suffixes', choices=('small', 'full'), default='full')
    ap.add_argument('--out', default=None)
    a = ap.parse_args()
    out_dir = a.out or paths.workdir(f't1s-{a.sibling}-{a.suffixes}')
    suffixes = SMALL if a.suffixes == 'small' else FULL

    st = State(a.state)
    want = set(open_slots(st))
    cls_at = retail_classes(st)
    retail_text = set(strings_of(PE(paths.CLIENT_EXE)).values())

    pe, starts, th, pairs = load_sibling(a.sibling)
    cls_sib = {f: cls_at[r] for f, r in pairs.items() if r in cls_at}
    strings = strings_of(pe)
    only = {va: s for va, s in strings.items() if s not in retail_text}
    sv = np.array(sorted(only), dtype=np.uint32)
    t0, body = sec(pe, b'.text')
    arr = np.frombuffer(body, dtype=np.uint8)
    n = len(arr) - 4
    v = (arr[0:n].astype(np.uint32) | (arr[1:n + 1].astype(np.uint32) << 8) |
         (arr[2:n + 2].astype(np.uint32) << 16) | (arr[3:n + 3].astype(np.uint32) << 24))

    def func_of(va):
        j = bisect.bisect_right(starts, va) - 1
        return starts[j] if j >= 0 else None

    by_func = collections.defaultdict(set)                 # sibling function -> its sibling-only strings
    for off in np.nonzero(np.isin(v, sv))[0]:
        off = int(off)
        if off < 1:
            continue
        op = body[off - 1]
        ok = op == 0x68 or 0xB8 <= op <= 0xBF or (off >= 2 and body[off - 2] in (0xC7, 0x8D, 0x8B, 0xA1)) \
            or (off >= 3 and body[off - 3] == 0xC7) or (off >= 4 and body[off - 4] == 0xC7)
        f = func_of(t0 + off) if ok else None
        if f is not None:
            by_func[f].add(int(v[off]))

    dest_ok = np.array(sorted(set(starts) | set(th)), dtype=np.uint32)
    e8 = np.nonzero(arr[:n] == 0xE8)[0]
    dst = ((v[e8 + 1].astype(np.int64) + e8 + 5 + t0) & 0xFFFFFFFF).astype(np.uint32)
    keep = np.isin(dst, dest_ok)
    callees = collections.defaultdict(set)
    for o, d in zip(e8[keep], dst[keep]):
        f = func_of(t0 + int(o))
        if f is not None:
            callees[f].add(th.get(int(d), int(d)))

    # vtables: runs of >= 3 function pointers in .rdata; an unpaired member takes the paired members' one class
    vt_cls = {}
    r0, rblob = sec(pe, b'.rdata')
    w = np.frombuffer(rblob, dtype='<u4', count=len(rblob) // 4)
    isf = np.isin(w, dest_ok)
    k = 0
    n_vt = 0
    while k < len(w):
        if not isf[k]:
            k += 1
            continue
        e = k
        while e < len(w) and isf[e]:
            e += 1
        if e - k >= 3:
            mem = [th.get(int(x), int(x)) for x in w[k:e]]
            cs = collections.Counter(cls_sib[m] for m in mem if m in cls_sib)
            if len(cs) == 1:
                n_vt += 1
                c = next(iter(cs))
                for m in mem:
                    if m not in cls_sib:
                        vt_cls.setdefault(m, c)
        k = e

    ties = collections.defaultdict(lambda: collections.defaultdict(set))
    example = {}

    def add(tie, cls, sva, ev):
        if cls not in want:
            return
        for b in bases_of(only[sva]):
            if b != cls:
                ties[tie][(cls, b)].add(ev)
                example.setdefault((tie, cls, b), only[sva][:80])

    n_ref_paired = 0
    for f, svas in by_func.items():
        c = cls_sib.get(f)
        n_ref_paired += f in pairs
        for sva in svas:
            if c:
                add('own', c, sva, f)
            if f in vt_cls:
                add('vt', vt_cls[f], sva, f)
            for d in {cls_sib[x] for x in callees.get(f, ()) if x in cls_sib}:
                if d != c:
                    add('callee', d, sva, f)

    rows = []
    for tie in ('own', 'vt', 'callee'):
        per = collections.defaultdict(list)
        for (cls, b), ev in ties[tie].items():
            per[cls].append((len(ev), b))
        d = os.path.join(out_dir, tie)
        os.makedirs(d, exist_ok=True)
        n_cand = 0
        with open(os.path.join(d, f't1s_{tie}.tsv'), 'w') as fo:
            for cls in sorted(per):
                seen = set()
                for cnt, b in sorted(per[cls], key=lambda t: (-t[0], t[1]))[:a.cap]:
                    rows.append((cls, tie, b, cnt, example[(tie, cls, b)]))
                    stems = {b} | {b[:-len(s)] for s in ('Class', 'Struct') if b.endswith(s) and len(b) > len(s)}
                    for s in sorted(stems):
                        for suf in suffixes:
                            if s + suf != cls and s + suf not in seen:
                                seen.add(s + suf)
                                fo.write(f'CLASS\t{cls}\t{s + suf}\n')
                n_cand += len(seen)
        print(f'{tie}: classes {len(per)}, candidates {n_cand}')
    with open(os.path.join(out_dir, 'ties.tsv'), 'w', newline='') as fo:
        wr = csv.writer(fo, delimiter='\t')
        wr.writerow(['class', 'tie', 'base', 'count', 'example'])
        wr.writerows(rows)
    print(f'{a.sibling}: strings {len(strings)}, only in the sibling {len(only)} '
          f'({len(set(only.values()))} distinct), referenced by code {len(set().union(*by_func.values()) if by_func else ())} '
          f'in {len(by_func)} functions ({n_ref_paired} of them paired); pairs {len(pairs)} ({len(cls_sib)} with a class), '
          f'single-class vtables {n_vt}, unpaired members given a class {len(vt_cls)}; wrote {out_dir}')


if __name__ == '__main__':
    main()
