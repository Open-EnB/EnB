"""Uncalled client functions: view the dead ones, explain the rest (the user's report, 2026-12-11).

Reads uncalled.py's table (`.work/uncalled/uncalled.tsv`, written by `python tools/re/uncalled.py`; with the
builders' outcomes merged from `--results`), or `--table docs/data/uncalled.tsv`.

    python tools/re/uncalled_report.py dead [--file SUBSTR] [--grep REGEX] [--tsv] [--sort file|address|size]
        The client's dead functions as a table: address, size, our file, full signature (undecorated by
        Windows' dbghelp), our status. Dead = no call / jmp from any code to the body or its thunk, no .reloc
        site holding either address (client.exe's .reloc is complete, so that is a proof), no fall-through,
        and no inlined copy of the body in another function (uncalled.py's verdict `dead`, plus `inlined`
        rows a builder found to be a chance match: `not-a-match`, and the `twin` rows: also unreferenced with no
        inlined copy found, their body equal to another function's).
    python tools/re/uncalled_report.py explain [--file SUBSTR] [--grep REGEX]
        Every function that is not dead (the client inlines it into another function), with its explanation
        (where the client uses it and how our source does it).
    python tools/re/uncalled_report.py report [--out .work/uncalled/report.md]
        Both, as one Markdown report, plus `dead.tsv` beside it.
"""
import argparse
import csv
import ctypes
import os
import re
import sys
from collections import Counter, defaultdict

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
DEFAULT_TABLE = os.path.join(REPO, '.work', 'uncalled', 'uncalled.tsv')

_buf = ctypes.create_string_buffer(4096)
try:
    _dbghelp = ctypes.windll.dbghelp
except (AttributeError, OSError):  # not Windows
    _dbghelp = None


def signature(sym, name):
    """Full C++ signature of a decorated name (dbghelp's UnDecorateSymbolName), else our short name."""
    if sym and sym.startswith('?') and _dbghelp is not None:
        if _dbghelp.UnDecorateSymbolName(sym.encode('ascii', 'replace'), _buf, len(_buf), 0):
            return _buf.value.decode('ascii', 'replace')
    return name or sym or '?'


def load(path):
    rows = list(csv.DictReader(open(path, encoding='utf-8'), delimiter='\t'))
    for r in rows:
        r['signature'] = signature(r.get('symbol', ''), r.get('name', ''))
        r['outcome'] = r.get('outcome', '') or ''
    return rows


def is_dead(r, twins=False):
    if r['verdict'] == 'dead':
        return True
    if r['verdict'] == 'inlined' and r['outcome'] == 'not-a-match':
        return True
    return r['verdict'] == 'twin'


def dead_kind(r):
    if r['verdict'] == 'dead':
        return 'dead'
    if r['verdict'] == 'twin':
        return 'dead (twin)'
    return 'dead (inline match refuted)'


def _result_detail(ev):
    m = re.search(r'\| result: (.*)$', ev)
    return m.group(1).strip() if m else ''


def _hosts(r, n=4):
    ev = r.get('evidence', '')
    named = re.findall(r'(0x[0-9A-F]+) ([^;:|]+?) (?:exact|not-exact):', ev)
    if named:
        hs = [f'{a} {nm}' for a, nm in named]
    else:
        hs = r.get('hosts', '').split()
    return ', '.join(hs[:n]) + (', ...' if len(hs) > n else '')


def explain(r):
    """One paragraph: why a function the client never calls out of line is not dead."""
    ev = r.get('evidence', '')
    detail = _result_detail(ev)
    hosts = _hosts(r)
    keep = ('The out-of-line copy stays in client.exe only because retail links /OPT:NOREF and the function is '
            'a non-inline .cpp function, so its thunk and body are kept although no code calls them.')
    if r['verdict'] == 'inlined':
        head = f'The client inlines its body into {hosts}.'
        o = r['outcome']
        if o == 'called':
            how = 'Our source calls it by name from the host(s), as the original did; VC6 inlines the call.'
        elif o == 'device-removed':
            how = ('Our host held a D302 helper device in its place; the device was removed and the host now calls '
                   'the function by name.')
        elif o == 'kept-spelled':
            how = ('Our host still spells the body out: calling it by name changes the host\'s inline budget '
                   '(measured), so the call form is parked.')
        else:  # no lead: the host already calls it, or its source was not located
            if 'host calls' in ev:
                how = 'Our source already calls it by name from the host(s) (no rewrite needed).'
            elif 'device' in ev:
                how = 'A D302 device sits in a host; the host already reaches the function by another path.'
            else:
                how = 'The matched host has no located source of ours yet (an unnamed or not-yet-placed function).'
        m = re.search(r'null ([0-9.]+%)', ev)
        conf = ''
        if m:
            low = float(m.group(1).rstrip('%')) >= 1.0
            conf = (f' Match confidence: chance level {m.group(1)} for a body of its size'
                    + (' (LOW: a short body; builders found most such matches were chance).' if low else '.'))
        return f'{head} {how} {keep}{conf}' + (f' Builder: {detail}' if detail else '')
    if r['verdict'] == 'twin':
        m = re.search(r'same masked body \(([0-9]+) tokens\) as (.*)$', ev.split(' | result:')[0])
        twin = m.group(2) if m else ev
        return ('No code references it and no inlined copy was found; its body is the same as ' + twin +
                '. A shared helper written twice or an identical template / accessor instance: any inlined copy '
                'of it cannot be told from its twin\'s. ' + keep)
    return ev


def cmd_dead(a, rows):
    sel = [r for r in rows if is_dead(r, a.twins)]
    if a.file:
        sel = [r for r in sel if a.file.lower() in r['file'].lower()]
    if a.grep:
        rx = re.compile(a.grep, re.I)
        sel = [r for r in sel if rx.search(r['signature']) or rx.search(r['name'])]
    key = {'file': lambda r: (r['file'], int(r['address'], 16)), 'address': lambda r: int(r['address'], 16),
           'size': lambda r: -int(r['size'] or 0)}[a.sort]
    sel.sort(key=key)
    if a.tsv:
        w = csv.writer(sys.stdout, delimiter='\t', lineterminator='\n')
        w.writerow(['address', 'size', 'file', 'signature', 'status', 'kind'])
        for r in sel:
            w.writerow([r['address'], r['size'], r['file'], r['signature'], r['status'], dead_kind(r)])
        return
    fw = max([len(r['file']) for r in sel] + [4])
    print(f'{"address":<10} {"size":>5}  {"file":<{fw}}  signature')
    for r in sel:
        flag = '' if r['verdict'] == 'dead' else f'   [{dead_kind(r)}]'
        print(f'{r["address"]:<10} {r["size"]:>5}  {r["file"]:<{fw}}  {r["signature"]}{flag}')
    print(f'-- {len(sel)} function(s)')


def cmd_explain(a, rows):
    sel = [r for r in rows if not is_dead(r, twins=False)]
    if a.file:
        sel = [r for r in sel if a.file.lower() in r['file'].lower()]
    if a.grep:
        rx = re.compile(a.grep, re.I)
        sel = [r for r in sel if rx.search(r['signature']) or rx.search(r['name'])]
    for r in sorted(sel, key=lambda r: int(r['address'], 16)):
        print(f'{r["address"]}  {r["file"]}  {r["signature"]}')
        print(f'    [{r["verdict"]}{"/" + r["outcome"] if r["outcome"] else ""}] {explain(r)}')
    print(f'-- {len(sel)} function(s)')


def cmd_report(a, rows):
    out = a.out
    os.makedirs(os.path.dirname(out), exist_ok=True)
    dead = sorted([r for r in rows if is_dead(r)], key=lambda r: (r['file'], int(r['address'], 16)))
    live = sorted([r for r in rows if not is_dead(r)], key=lambda r: int(r['address'], 16))
    tsv = os.path.join(os.path.dirname(out), 'dead.tsv')
    with open(tsv, 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow(['address', 'size', 'file', 'signature', 'status', 'kind', 'evidence'])
        for r in dead:
            w.writerow([r['address'], r['size'], r['file'], r['signature'], r['status'], dead_kind(r), r['evidence']])
    vc = Counter((r['verdict'], r['outcome'] or '-') for r in rows)
    byfile = Counter(r['file'] for r in dead)
    L = []
    L.append('# Uncalled client functions (client.exe, app region)\n')
    L.append(f'Source table: `{os.path.relpath(a.table, REPO)}` (tools/re/uncalled.py). {len(rows)} app functions '
             'have no caller: no call / jmp from any code to the body or its incremental-link thunk, no `.reloc` '
             'site holding either address (client.exe carries a complete `.reloc`: 147,591 HIGHLOW sites), no '
             'fall-through. Retail links `/OPT:NOREF`, so every non-inline function stays in the image whether '
             'or not anything calls it.\n')
    L.append('| verdict | outcome | functions |\n|---|---|---|')
    for (v, o), n in sorted(vc.items()):
        L.append(f'| {v} | {o} | {n} |')
    L.append('')
    L.append(f'**Dead: {len(dead)}** (verdict `dead`; `twin`: unreferenced, its body equal to another function\'s; `inlined` rows whose host '
             f'match a builder refuted). **Not dead: {len(live)}** (the client inlines the body into another function). '
             'View the dead ones with `python tools/re/uncalled_report.py dead [--file F] [--grep RE]`; '
             f'the full table is `{os.path.relpath(tsv, REPO)}`.\n')
    L.append('## Dead functions by file\n')
    L.append('| file | dead |\n|---|---|')
    for f_, n in byfile.most_common():
        L.append(f'| {f_} | {n} |')
    L.append('')
    L.append('## Not dead: explanations\n')
    groups = defaultdict(list)
    for r in live:
        groups[(r['verdict'], r['outcome'] or '-')].append(r)
    title = {('inlined', 'called'): 'Inlined; our host now calls it by name',
             ('inlined', 'device-removed'): 'Inlined; a D302 device in our host was this function',
             ('inlined', 'kept-spelled'): 'Inlined; our host still spells it out (inline budget)',
             ('inlined', '-'): 'Inlined; no rewrite lead (our host already calls it, or its source is not located)',
             ('twin', '-'): 'Twin body (unreferenced; same body as another function)'}
    for k in [('inlined', 'called'), ('inlined', 'device-removed'), ('inlined', 'kept-spelled'),
              ('inlined', '-'), ('twin', '-')]:
        g = groups.get(k, [])
        if not g:
            continue
        L.append(f'### {title[k]} ({len(g)})\n')
        for r in g:
            L.append(f'- **{r["address"]}** `{r["signature"]}` ({r["file"]}, {r["status"]}): {explain(r)}')
        L.append('')
    with open(out, 'w', encoding='utf-8') as f:
        f.write('\n'.join(L) + '\n')
    print(f'wrote {out} ({len(live)} explained, {len(dead)} dead) and {tsv}')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=('dead', 'explain', 'report'))
    ap.add_argument('--table', default=DEFAULT_TABLE)
    ap.add_argument('--file')
    ap.add_argument('--grep')
    ap.add_argument('--twins', action='store_true', help=argparse.SUPPRESS)
    ap.add_argument('--tsv', action='store_true')
    ap.add_argument('--sort', choices=('file', 'address', 'size'), default='file')
    ap.add_argument('--out', default=os.path.join(REPO, '.work', 'uncalled', 'report.md'))
    a = ap.parse_args()
    rows = load(a.table)
    {'dead': cmd_dead, 'explain': cmd_explain, 'report': cmd_report}[a.cmd](a, rows)


if __name__ == '__main__':
    main()
