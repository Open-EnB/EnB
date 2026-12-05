"""tools/re/symbols_named.json rows: a row-by-row three-way merge and the `replaces` check (TL, run 2026-12-04).

    python tools/re/namedrows.py check [--root DIR] [--since REV]
        every row whose name symbols.py --apply-named would not put in place: the symbol docs/data/symbols.json
        holds at its address is an exact or vtable proof's other name, and the row's `replaces` (or an earlier
        row's at that address) is not it; exit 1 with the rows listed. --since REV: only the rows added or changed
        since REV (the preflight's form: a branch's own rows)
    python tools/re/namedrows.py merge [--write]
        during a stopped rebase / cherry-pick with tools/re/symbols_named.json conflicted: the row merge of the
        index's stages (1 base, 2 the target's side, 3 the commit being picked); --write writes and stages it

The merge (wt.py's resolve_batch runs it, then symbols.py --apply-named): rows keyed by (address, kind, n-th row of
that address and kind); the result is the target's rows with every row the branch added or changed against the base
applied (the branch's row wins where only it changed one), the branch's new rows appended after the target's; a row
removed on one side and left alone on the other is removed. Refused, rows listed, only where both sides changed one
row (or both added one for one address) to different symbols, or one side removed a row the other changed. A row
both sides changed keeps the branch's unless only the target changed its symbol.
"""
import argparse
import io
import json
import os
import subprocess
import sys

NAMED = 'tools/re/symbols_named.json'
SYMBOLS = 'docs/data/symbols.json'
WEAK = ('strings', 'thunk', 'named')        # sources --apply-named replaces in place (symbols.py put_named)
RANK = {'exact': 0, 'vtable': 1, 'named': 2, 'strings': 3, 'thunk': 4}


def addr_of(row):
    return int(row['address'], 16)


def keyed(rows):
    """[(key, row)]: key (address, kind, n) with n counting earlier rows of that address and kind."""
    seen, out = {}, []
    for r in rows:
        k = (addr_of(r), r.get('kind', 'function'))
        n = seen.get(k, 0)
        seen[k] = n + 1
        out.append((k + (n,), r))
    return out


def same_symbol(x, y):
    """symbols.py's `same`: ??_E and ??_G of one class are one slot-0 function."""
    return x == y or (x[:4] in ('??_E', '??_G') and y[:4] in ('??_E', '??_G') and x[4:] == y[4:])


def merge(base, ours, theirs):
    """(rows, conflicts): BASE, OURS (the target's side) and THEIRS (the branch's) are row lists (BASE may be None:
    added on both sides). conflicts: human lines, one per row refused; rows is None when there is any."""
    b, o, t = dict(keyed(base or [])), keyed(ours), keyed(theirs)
    od, td = dict(o), dict(t)
    conflicts = []
    out = []
    for k, r in o:                                  # the target's rows, in its order, the branch's changes applied
        if k in b:
            if k not in td:                         # the branch removed it
                if r != b[k]:
                    conflicts.append(f'{r["address"]}: removed by the branch, changed on the target to {r["symbol"]}')
                continue
            m, s0 = td[k], b[k]['symbol']
            if m == b[k]:
                out.append(r)
            elif r == b[k] or r['symbol'] in (s0, m['symbol']):
                out.append(m)                       # the branch's change (a new name, or the same one re-argued)
            elif m['symbol'] == s0:
                out.append(r)                       # only the target renamed it; the branch touched other fields
            else:
                conflicts.append(f'{r["address"]}: changed on both sides, target {r["symbol"]} | branch {m["symbol"]}')
        else:
            out.append(r)
    for k, m in t:
        if k in b:
            if k not in od and m != b[k]:
                conflicts.append(f'{m["address"]}: removed on the target, changed by the branch to {m["symbol"]}')
            continue
        if k in od:
            if od[k]['symbol'] != m['symbol']:
                conflicts.append(f'{m["address"]}: added on both sides, target {od[k]["symbol"]} | branch '
                                 f'{m["symbol"]}')
            else:
                out[out.index(od[k])] = m
            continue
        out.append(m)
    # a new row for an address the other side also gave a new row (another kind or index): one name must win
    newo = {addr_of(r): r['symbol'] for k, r in o if k not in b}
    for k, m in t:
        a = addr_of(m)
        if k not in b and k not in od and a in newo and not same_symbol(newo[a], m['symbol']):
            conflicts.append(f'{m["address"]}: new rows on both sides, target {newo[a]} | branch {m["symbol"]}')
    return (None if conflicts else out), conflicts


def dumps(rows, like):
    """The file text in the form LIKE (the target's text) has: indent 1, ASCII-escaped or not, LF."""
    ascii_ = like is None or all(ord(c) < 128 for c in like)
    return json.dumps(rows, indent=1, ensure_ascii=ascii_) + '\n'


def merge_text(base, ours, theirs):
    """merge() on file texts: (text, conflicts)."""
    rows, conflicts = merge(json.loads(base) if base else None, json.loads(ours), json.loads(theirs))
    return (None if rows is None else dumps(rows, ours)), conflicts


def check(named, symbols, only=None):
    """The rows --apply-named would not put in place, as lines. NAMED: the rows; SYMBOLS: symbols.json's rows;
    ONLY: a set of keyed() keys to report (None: all). An address's rows are applied in order from what
    symbols.json holds (symbols.py put_named: a weaker source is replaced, a stronger one only when the row's
    `replaces` names it); a row whose address ends up holding another name is reported."""
    held = {addr_of(r): r for r in symbols}
    state = {}
    last = {}
    for k, r in keyed(named):
        a = addr_of(r)
        e = state.get(a, held.get(a))
        if e is None or e['source'] in WEAK or e['symbol'] == r.get('replaces'):
            state[a] = {'symbol': r['symbol'], 'source': 'named'}
        else:
            state[a] = e
        last[a] = (k, r)
    bad = []
    for a, (k, r) in sorted(last.items()):
        if only is not None and not any(x[0] == a for x in only):
            continue
        e = state[a]
        if not same_symbol(e['symbol'], r['symbol']):
            h = held.get(a)
            bad.append(f'{r["address"]} {r["symbol"]}: replaces {r.get("replaces")!r}, but symbols.json holds '
                       f'{h["symbol"]} ({h["source"]}) there')
    return bad


def changed_keys(old_rows, new_rows):
    """The keyed() keys of NEW_ROWS added or changed against OLD_ROWS."""
    old = dict(keyed(old_rows or []))
    return {k for k, r in keyed(new_rows) if old.get(k) != r}


def git_blob(root, spec):
    r = subprocess.run(['git', 'show', spec], cwd=root, capture_output=True)
    return r.stdout.decode('utf-8') if r.returncode == 0 else None


def load(root, rel):
    with io.open(os.path.join(root, *rel.split('/')), encoding='utf-8') as f:
        return json.load(f)


def check_tree(root, since=None):
    """check() on the tree at ROOT; SINCE: a revision whose rows are left out unless changed."""
    named = load(root, NAMED)
    only = None
    if since:
        old = git_blob(root, f'{since}:{NAMED}')
        only = changed_keys(json.loads(old) if old else [], named)
    return check(named, load(root, SYMBOLS), only)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    c = sub.add_parser('check')
    c.add_argument('--root', default=os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')))
    c.add_argument('--since')
    m = sub.add_parser('merge')
    m.add_argument('--root', default='.')
    m.add_argument('--write', action='store_true')
    a = ap.parse_args(argv)
    if a.cmd == 'check':
        bad = check_tree(a.root, a.since)
        for line in bad:
            print(line)
        print(f'{len(bad)} row(s) whose `replaces` is not what symbols.json holds' if bad else 'replaces: ok')
        return 1 if bad else 0
    text, conflicts = merge_text(*(git_blob(a.root, f':{n}:{NAMED}') for n in (1, 2, 3)))
    for line in conflicts:
        print('conflict', line)
    if text is None:
        print('refused: rows changed on both sides to different symbols')
        return 1
    if a.write:
        with io.open(os.path.join(a.root, *NAMED.split('/')), 'w', encoding='utf-8', newline='') as f:
            f.write(text)
        subprocess.run(['git', 'add', '--', NAMED], cwd=a.root, check=True)
        print('merged and staged; now python tools/re/symbols.py --apply-named')
    else:
        print(f'merges cleanly ({len(json.loads(text))} rows); --write to write it')
    return 0


if __name__ == '__main__':
    sys.exit(main())
