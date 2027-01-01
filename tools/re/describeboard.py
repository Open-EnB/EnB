#!/usr/bin/env python3
"""The naming board: which files still hold placeholder names, one claimable row per file.

    python tools/re/describeboard.py write            docs/data/describe.md and docs/data/describe.json
    python tools/re/describeboard.py show UNIT        UNIT's open placeholders (app/client/ui_friends; .cpp / .h also accepted)
    python tools/re/describeboard.py show UNIT --since REV     and how many of those REV had are settled

A unit is a source file with the header of the same path: `app/client/ui_friends` is ui_friends.cpp and ui_friends.h.
An open placeholder is a function, member, global, enumerator, parameter or local of app/ whose name holds `Unknown` and
that nobody has looked at: it has no tag, or a `NAME 1 neutral` tag whose text gives no reason (`a placeholder kept`). It is settled by a name that
describes it (NAME 2 and up) or by a neutral tag that says what was seen and why no name follows from it.
Types are left out: their names are the bounty board's (docs/data/name-bounties.md). Files a generator writes are left
out too. The declarations come from declcensus.py (a lexical census), a name once however many files restate it.
Standard library only; needs neither the client nor Visual C++ 6.0.
"""
import argparse
import collections
import json
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import declcensus  # noqa: E402

ROOT = declcensus.ROOT
OUT = os.path.join(ROOT, 'docs', 'data', 'describe')
KINDS = ('function', 'member', 'global', 'enumerator', 'param', 'local')
NO_REASON = re.compile(r'^\s*(neutral)?\s*(\(D\d+\))?\s*[.:;]*\s*$', re.I)
FILLER = re.compile(r"place ?holder (is )?kept|placeholder or filler|not examined|after its address|neutral address|"
                    r"(as in )?the header's?$|as in the header$|\.h's$|^neutral[:; ]*(\(D\d+\))?[:; ]*neutral\b", re.I)
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
MANY = 10       # a header more files than this include is renamed in a pull request of its own


def unit_of(path):
    return re.sub(r'\.(cpp|hpp|h|inl|c)$', '', path.replace('\\', '/'), flags=re.I)


def generated(text):
    return bool(re.search(r'do not edit', '\n'.join(text.splitlines()[:12]), re.I))


def reasoned(census):
    """{(line, name or None)} of the census's score-1 tags that state a reason."""
    out = set()
    for line, found in census.tags.items():
        for t in found:
            ev = (t.evidence() or '').strip()
            if t.score == 1 and not NO_REASON.match(ev) and not FILLER.search(ev):
                out.update((line, s and s.split('::')[-1]) for s in t.subjects or [None])
                out.update((line, name) for name, score, _, _ in t.extra if score == 1)
    return out


def key(d):
    if d.kind == 'param' and d.func is not None:
        return ('param', d.func.cls, d.func.name, d.name)
    if d.kind == 'local':
        return ('local', d.path, d.line, d.name)
    return ('name', d.cls, d.name, '' if d.cls else d.path)


def collect(texts):
    """{unit: [declaration]} of the open placeholders in {path: text}."""
    cs = declcensus.score_all([declcensus.Census(p, t) for p, t in sorted(texts.items())])
    settled, found = set(), {}
    for c in cs:
        why = reasoned(c)
        for d in c.decls:
            if (d.line, d.name) in why or ((d.line, None) in why and d.kind != 'param'):
                settled.add(key(d))
    # a header first: the class body is where a member or a function is declared
    for c in sorted(cs, key=lambda c: (not c.path.endswith('.h'), c.path)):
        if generated(texts[c.path]):
            continue
        for d in c.decls:
            if d.name.lstrip('~') == (d.cls or '').split('::')[-1]:
                continue        # a constructor or destructor has its class's name: the bounty board's
            if d.kind in KINDS and d.score == 1 and declcensus.UNKNOWN.search(d.name) and key(d) not in settled:
                found.setdefault(key(d), d)
    units = collections.defaultdict(list)
    for d in found.values():
        units[unit_of(d.path)].append(d)
    return units


def read_tree(rev=None):
    texts = {}
    if rev is None:
        for p in declcensus.file_list(declcensus.EB_DIRS):
            data = declcensus.read_worktree(p)
            if data is not None:
                texts[p] = data.decode('utf-8', 'replace')
        return texts
    paths = declcensus.file_list(declcensus.EB_DIRS, rev)
    r = subprocess.run(['git', 'cat-file', '--batch'], cwd=ROOT, capture_output=True, check=True,
                       input='\n'.join('%s:%s' % (rev, p) for p in paths).encode() + b'\n').stdout
    at = 0
    for p in paths:
        end = r.index(b'\n', at)
        size = int(r[at:end].split()[2])
        texts[p] = r[end + 1:end + 1 + size].decode('utf-8', 'replace')
        at = end + size + 2
    return texts


def users(texts):
    """{header's base name: number of app/ files that include it}."""
    n = collections.Counter()
    for t in texts.values():
        n.update({i.replace('\\', '/').split('/')[-1].lower() for i in INCLUDE.findall(t)})
    return n


def rows(texts):
    used = users(texts)
    out = []
    for unit, ds in collect(texts).items():
        k = collections.Counter(d.kind for d in ds)
        out.append({'name': unit, 'functions': k['function'], 'members': k['member'] + k['enumerator'],
                    'globals': k['global'], 'parameters': k['param'], 'locals': k['local'], 'open': len(ds),
                    'included_by': used[unit.split('/')[-1].lower() + '.h']})
    return sorted(out, key=lambda r: (-r['open'], r['name']))


def write(texts):
    rs = rows(texts)
    with open(OUT + '.json', 'w', encoding='utf-8', newline='\n') as f:
        json.dump({'note': 'Generated by tools/re/describeboard.py write (never edit by hand)', 'files': rs}, f, indent=1)
        f.write('\n')
    total = sum(r['open'] for r in rs)
    text = ['# Naming board: placeholders nobody has looked at yet', '',
            'Generated by `tools/re/describeboard.py write` (never edit by hand). How to work a row, and what may not be',
            'renamed freely: [naming-guide.md](../naming-guide.md).', '',
            '**%s open placeholders in %s units.** A unit is a `.cpp` with its `.h`. Claim one:' % (format(total, ','), format(len(rs), ',')),
            '`python tools/claims.py claim describe app/client/ui_friends`; list its names: `python tools/re/describeboard.py',
            'show app/client/ui_friends`. `Included by` counts the files that include the header: above %d, its renames are' % MANY,
            'a pull request of their own.', '',
            '| Unit | Open | Functions | Members | Globals | Parameters | Locals | Included by |',
            '|---|---|---|---|---|---|---|---|']
    text += ['| `%s` | %d | %d | %d | %d | %d | %d | %d |' % (r['name'], r['open'], r['functions'], r['members'], r['globals'],
                                                             r['parameters'], r['locals'], r['included_by']) for r in rs]
    with open(OUT + '.md', 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(text) + '\n')
    print('describe: %d open placeholders in %d units; docs/data/describe.md' % (total, len(rs)))


def show(unit, texts, since):
    unit = unit_of(unit)
    if not any(unit_of(p).lower() == unit.lower() for p in texts):
        sys.exit('describeboard: no source file %s under app/' % unit)
    now = next((ds for u, ds in collect(texts).items() if u.lower() == unit.lower()), [])
    for d in sorted(now, key=lambda d: (d.path, d.line)):
        of = (d.func.name + '()' if d.kind == 'param' and d.func is not None else d.cls) or ''
        print('%s:%d %-10s %s%s' % (d.path, d.line, d.kind, of + '::' if of else '', d.name))
    print('%s: %d open placeholders' % (unit, len(now)))
    if since:
        was = next((ds for u, ds in collect(read_tree(since)).items() if u.lower() == unit.lower()), [])
        left = {key(d)[1:] for d in now}
        gone = sum(1 for d in was if (key(d)[1:] not in left if d.kind != 'local' else False))
        loc = max(0, sum(d.kind == 'local' for d in was) - sum(d.kind == 'local' for d in now))
        print('%s had %d: %d settled' % (since, len(was), gone + loc))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    sub.add_parser('write')
    p = sub.add_parser('show')
    p.add_argument('unit')
    p.add_argument('--since', metavar='REV')
    a = ap.parse_args()
    texts = read_tree()
    if a.cmd == 'write':
        write(texts)
    else:
        show(a.unit, texts, a.since)


if __name__ == '__main__':
    main()
