#!/usr/bin/env python3
"""Inline originals of the budget devices: client functions nothing calls, found inlined in a device's function (DZ).

VC6 emits an out-of-line copy of a plain member even when every caller inlined it, and the client was linked without
/OPT:REF: so a client function with no call, no vtable slot and no address taken (unref.py's test, its incremental-link
thunk included) is one whose callers, if it has any, all inlined it. Where our source spells such a body by hand and
makes up the inline budget with dead reads (D302), calling the member is the original form and the reads go
(GD1 / GD2, run 2026-12-06: ui_shipcust, ui_ship_cust, ui_combobox, ui_guild).

    python tools/re/zerocaller.py [--kinds dead-read,...] [--file PART] [--address 0x...[,0x...]] [--min 0.75]
                                  [--accessors] [--uncalled] [--json OUT]

For each row of docs/data/budget-devices.json (default kinds: dead-read, inline-helper; only functions with an address)
the candidates are the uncalled functions of the row's file (docs/data/app-functions.json) and of its class
(symbols.json: the same class name, wherever it is defined). Each side's instructions become tokens: registers and
stack slots masked, member displacements, immediates, globals and call targets (through the thunks) kept; frame and
register saves, `ret` and unconditional jumps dropped. The score is the part of the candidate's tokens found in order
in the best window of the device's function, calls, displacements and globals counting 3 and the rest 1.

  --address    these functions, registered or not
  --accessors  also candidates with under 3 weighty tokens (getters: they match nearly anywhere)
  --uncalled   only the candidates whose name the function's source does not call yet (by name, a text test)
  --min        lowest score listed (default 0.75)

One line per candidate, ranked by score times weight, then by the dead reads the row holds: score, weighty tokens,
the window's address, the candidate and its symbol, `in-source` when the function's text names it. A row is a lead,
never a result: trybatch / verify decide. A body spelled like a common idiom (a list walk) can match by chance.
"""
import argparse
import bisect
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))

REG = re.compile(r'\b(e?[abcd]x|e?[sd]i|[abcd][lh]|e?[sb]p)\b')
STACK = re.compile(r'\[(?:esp|ebp)[^\]]*\]')
MEM = re.compile(r'\[([^\]]*)\]')
HEAVY = 3


def token(mnemonic, ops, resolve=lambda a: a, image=(0x400000, 0xE00000)):
    """(text, weight) of one instruction, or None for one that inlining drops or adds."""
    if mnemonic in ('ret', 'nop', 'jmp', 'leave', 'int3') or (mnemonic in ('push', 'pop') and REG.fullmatch(ops)):
        return None
    if mnemonic in ('sub', 'add') and ops.startswith('esp'):
        return None
    if mnemonic == 'call':
        if re.fullmatch(r'0x[0-9a-f]+', ops):
            return ('call 0x%X' % resolve(int(ops, 16)), HEAVY)
        return ('call ' + REG.sub('r', ops), HEAVY)
    if mnemonic.startswith('j'):
        return ('jcc', 1)
    ops = STACK.sub('[stack]', ops)
    heavy = any(re.search(r'0x[0-9a-f]+|\+ \d', m) for m in MEM.findall(ops))
    heavy = heavy or any(image[0] <= int(v, 16) < image[1] for v in re.findall(r'0x[0-9a-f]+', ops))
    return (mnemonic + ' ' + REG.sub('r', ops), HEAVY if heavy else 1)


def best_window(body, func, slack=1.6, extra=8):
    """(matched weight, index in func) of BODY's tokens found in order in the best window of FUNC.

    Each window starts at an occurrence of one of the body's weighty tokens and is an LCS by weight."""
    if not body:
        return 0, 0
    size = int(len(body) * slack) + extra
    want = {t for t, w in body if w == HEAVY} or {t for t, _ in body}
    best, where, last = 0, 0, -10
    for i, (t, _) in enumerate(func):
        if t not in want or i - last < 3:
            continue
        last = i
        start = max(0, i - 4)
        window = func[start:start + size]
        if best and sum(w for x, w in window if x in want) <= best - sum(w for _, w in body if w == 1):
            continue
        row = [0] * (len(window) + 1)
        for bt, bw in body:
            prev = 0
            for j, (ft, _) in enumerate(window, 1):
                keep = row[j]
                row[j] = prev + bw if bt == ft else max(row[j], row[j - 1])
                prev = keep
        if row[-1] > best:
            best, where = row[-1], i
    return best, where


def class_of(name):
    """The class part of a demangled or mangled name ('' for a free function)."""
    name = name or ''
    m = re.match(r'\?(?:\?[0-9_][A-Z]?)?(?:\w+@)??(\w+)@@[A-Z]', name) if name.startswith('??') else \
        re.match(r'\?\w+@(\w+)@@', name)
    if m:
        return m.group(1)
    m = re.match(r'(?:.*\s)?(\w+)::~?\w+', name)
    return m.group(1) if m else ''


def member_of(name):
    m = re.match(r'\?(\w+)@', name or '') or re.search(r'(~?\w+)(?:\(.*)?$', name or '')
    return m.group(1) if m else ''


class Client(object):
    def __init__(self):
        from clientimage import ClientImage
        from unref import references
        self.img = ClientImage()
        self.starts, self.thunks = self.img.function_starts()
        inverse = {}
        for t, target in self.thunks.items():
            inverse.setdefault(target, []).append(t)
        called, data, text = references(self.img, set(self.starts) | set(self.thunks))
        used = called | data | text
        self.free = {s for s in self.starts if not any(x in used for x in [s] + inverse.get(s, []))}
        self.cache = {}

    def tokens(self, va):
        if va not in self.cache:
            i = bisect.bisect_right(self.starts, va)
            end = self.starts[i] if i < len(self.starts) else va + 0x400
            out, where = [], []
            for ins in self.img.disasm(va, end - va):
                if ins.mnemonic == 'int3':
                    break
                t = token(ins.mnemonic, ins.op_str, lambda a: self.thunks.get(a, a))
                if t:
                    out.append(t)
                    where.append(ins.address)
            self.cache[va] = out, where
        return self.cache[va]


def source_text(path, lines, cache={}):
    """The function's text around a device line: from the last `}` at column 0 to the next one."""
    if path not in cache:
        with open(os.path.join(ROOT, path), encoding='latin-1') as f:
            cache[path] = f.read().split('\n')
    text = cache[path]
    if not lines or lines[0] > len(text):
        return ''
    a = b = lines[0] - 1
    while a > 0 and not text[a - 1].startswith('}'):
        a -= 1
    while b < len(text) - 1 and not text[b].startswith('}'):
        b += 1
    return '\n'.join(re.sub(r'//.*', '', s) for s in text[a:b + 1])


def dead_reads(row):
    """The reads a row holds: its mark's `xN`, else the statements its source shows."""
    m = re.search(r' x(\d+)', (row.get('marked') or {}).get('kind') or '')
    return int(m.group(1)) if m else len([s for s in (row.get('source') or '').split(';') if s.strip()])


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0], epilog=__doc__.split('\n', 1)[1],
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--kinds', default='dead-read,inline-helper')
    ap.add_argument('--file', default='')
    ap.add_argument('--address', default='')
    ap.add_argument('--min', type=float, default=0.75)
    ap.add_argument('--accessors', action='store_true')
    ap.add_argument('--uncalled', action='store_true')
    ap.add_argument('--json')
    a = ap.parse_args(argv)

    from claims import Index
    with open(os.path.join(ROOT, 'docs', 'data', 'budget-devices.json'), encoding='utf-8') as f:
        rows = json.load(f)['rows']
    with open(os.path.join(ROOT, 'docs', 'data', 'symbols.json'), encoding='utf-8') as f:
        names = {int(s['address'], 16): s['symbol'] or s['name'] for s in json.load(f) if s.get('kind') != 'thunk'}
    by_file = Index().by_file
    client = Client()
    by_class = {}
    for va in client.free:
        by_class.setdefault(class_of(names.get(va)), []).append(va)

    only = {int(x, 16) for x in a.address.split(',') if x}
    work = {}
    for r in rows:
        va = int(r['address'], 16) if r.get('address') else 0
        if not va or (va not in only if only else r['kind'] not in a.kinds.split(',')) or a.file not in r['file']:
            continue
        w = work.setdefault(va, dict(address=va, file=r['file'], function=r['function'], kinds=[], reads=0,
                                     lines=r.get('lines') or []))
        w['kinds'].append(r['kind'])
        w['reads'] += dead_reads(r) if r['kind'] == 'dead-read' else 0
    for va in only - set(work):
        home = next((k for k, v in by_file.items() if va in v), '')
        work[va] = dict(address=va, file=home.replace('\\', '/'), function=names.get(va, ''), kinds=[], reads=0, lines=[])

    out = []
    for va, w in sorted(work.items()):
        func, where = client.tokens(va)
        cls = class_of(w['function']) or class_of(names.get(va))
        cands = set(by_file.get(w['file'].replace('/', '\\').lower(), ())) & client.free
        cands |= set(by_class.get(cls, ())) if cls else set()
        text = source_text(w['file'], w['lines']) if w['lines'] else ''
        for c in sorted(cands - {va}):
            body, _ = client.tokens(c)
            heavy = sum(1 for _, x in body if x == HEAVY)
            if not body or len(body) > len(func) or (heavy < 3 and not a.accessors):
                continue
            got, at = best_window(body, func)
            total = sum(x for _, x in body)
            member = member_of(names.get(c))
            named = bool(member) and re.search(r'\b%s\s*\(' % re.escape(member), text) is not None
            if got < a.min * total or (a.uncalled and named):
                continue
            out.append(dict(w, candidate=c, symbol=names.get(c, ''), score=round(got / total, 2), heavy=heavy,
                            at=where[at], in_source=named))
    out.sort(key=lambda o: (-o['score'] * min(o['heavy'], 12), -o['reads'], o['address']))
    for o in out:
        print('%.2f w%-3d 0x%X %s reads %d at 0x%X <- 0x%X %s%s' % (
            o['score'], o['heavy'], o['address'], os.path.basename(o['file']), o['reads'], o['at'], o['candidate'],
            o['symbol'], ' in-source' if o['in_source'] else ''))
    print('%d leads for %d of %d functions (%d uncalled client functions)' % (
        len(out), len({o['address'] for o in out}), len(work), len(client.free)))
    if a.json:
        with open(a.json, 'w', encoding='utf-8', newline='\n') as f:
            json.dump(out, f, indent=1)


if __name__ == '__main__':
    main()
