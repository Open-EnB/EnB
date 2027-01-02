"""Compare the sets of (library, file, address) pairs of two ledgers (docs/data/imports).

The fix loop (docs/workflow.md) keeps a change only if it gains pairs and loses none, and totals
hide swaps, so the check is on the sets themselves. A pair is one client function address that a
library file reproduces byte for byte (the file's `in_tree` list in its ledger shard).

    python tools/vc6/ledger.py export -o .work/imports.before.json
    ... change the tree, run  python tools/vc6/verify.py --lib LIB --pool K ...
    python tools/vc6/pairs_cmp.py .work/imports.before.json docs/data/imports

A and B are each a shard directory, a single-file snapshot (ledger.py export; the old imports.json)
or a git revision (ledger.load).

Prints `gained [...]` (in B, not in A) and `lost [...]` (in A, not in B). Each entry is
(lib, file, address). A pair found by D166's caller tie-break (the file's `tiebreak` list, also in
`in_tree`) is listed apart: `gained tie-break [...]`, `lost tie-break [...]`, and a lost tie-break
pair whose caller also lost its pair is named `lost tie-break with its caller (D66 vii)`; the
other lost tie-break pairs are in `lost` too (so an empty `lost` is the D66 test; `gained` leaves
tie-break pairs out). Then, for D66(v) / D117:
`lost outright [...]` : addresses of lost pairs that no file holds in B (sorted hex strings);
                        D66(v) needs this list empty.
`moves [...]`         : lost pairs whose address another file holds in B, as
                        (lib, from_file, [(lib, to_file), ...], addr); never a shared address (below).
Shared pairs (D183): an address two or more files hold (each file's `shared` list, or, in a copy written before
that list existed, any address two files of one library hold) is not placement evidence, so:
`gained shared [...]`  : gained pairs at a shared address of B (also in `gained`);
`gained short at a known address [...]` : gained pairs of B's `short_known` lists (D188; also in `gained`);
`lost the short name [...]` : pairs kept, whose file no longer knows the short function by name (`short_known`): a
                        renamed virtual without a row in tools/re/symbols_named.json. Not a loss, but add the row.
`lost shared holder [...]` : lost pairs at an address shared in A or B that another file still holds in B, as
                        (lib, file, [(lib, other_file), ...], addr): one holder of a shared address less, not a
                        move and not lost outright (still in `lost`).
Accepted corrections (D173): docs/data/accepted-corrections.json lists pairs the user ruled false (hand-maintained,
one entry per decision: {address, lib, file, moved_to, decision, note}). When such a pair is lost AND the same
file gains `moved_to` in the same comparison, it is printed as `corrected (accepted: D173) [...]` and left out of
`lost`, `lost outright` and `moves`; otherwise it is a loss as before. An entry with `moved_to: null` is a decided
loss (D175): the pair's loss from that lib and file is accepted with no gain asked for, printed the same way with
`None` as its target.
Exit status is 0 either way; read the `lost` and `lost outright` lists.
"""
import json
import os
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
CORRECTIONS = os.path.join(ROOT, 'docs', 'data', 'accepted-corrections.json')
PAD_HELD = os.path.join(ROOT, 'docs', 'data', 'pad-held.json')      # D279


def load(src):
    """A ledger as imports.json's dict: a shard directory, a snapshot file or a git revision."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import ledger
    return ledger.load(src)


def pairs(data, key='in_tree'):
    """All (lib, file, address) triples of a ledger (`in_tree`, or the `tiebreak` list)."""
    out = set()
    for lib, entry in data.items():
        for f, v in entry.get('files', {}).items():
            for a in v.get(key, []):
                out.add((lib, f, a if isinstance(a, str) else str(a)))
    return out


def shared_addresses(data):
    """D183: {(lib, address)} held by two or more files of a library under one symbol: the files' `shared` lists,
    or (a copy written before they existed) every address two files of the library hold."""
    marked = any('shared' in v for e in data.values() for v in e.get('files', {}).values())
    out, count = set(), {}
    for lib, entry in data.items():
        for f, v in entry.get('files', {}).items():
            for a in v.get('shared' if marked else 'in_tree', []):
                k = (lib, a if isinstance(a, str) else str(a))
                count[k] = count.get(k, 0) + 1
                if marked or count[k] > 1:
                    out.add(k)
    return out


def load_corrections(path=CORRECTIONS):
    """The accepted corrections (a list of entries), [] when the file is missing."""
    try:
        with open(path, encoding='utf-8') as f:
            return json.load(f)['corrections']
    except FileNotFoundError:
        return []


def load_pad_held(path=PAD_HELD):
    """D279's pairs as a set of (lib, file stem, address int); empty when the file is missing."""
    try:
        with open(path, encoding='utf-8') as f:
            return {(e['lib'], e['file'], int(e['address'], 16)) for e in json.load(f)['pairs']}
    except FileNotFoundError:
        return set()


STALE = int(os.environ.get('ENB_PAD_HELD_STALE', '20'))     # commits to the measured sources since the measurement


def pad_held_status(path=PAD_HELD, repo=ROOT, stale=None):
    """One line on pad-held.json's measurement (tools/vc6/residue.py write: its `measured` record): the measuring
    commit and how many commits changed the measured sources since (in REPO's HEAD); a warning past STALE (a
    landing is usually 1-5 such commits) or when the commit is not an ancestor of HEAD. Never fails."""
    import subprocess
    stale = STALE if stale is None else stale
    try:
        with open(path, encoding='utf-8') as f:
            m = json.load(f).get('measured')
    except (OSError, ValueError):
        return 'pad-held.json: missing or unreadable'
    if not m:
        return 'pad-held.json: hand-maintained (no measurement; tools/vc6/residue.py run, then write)'
    commit = m['commit'] if isinstance(m['commit'], str) else m['commit'][0]

    def git(*a):
        return subprocess.run(['git'] + list(a), cwd=repo, capture_output=True, text=True)
    if git('merge-base', '--is-ancestor', commit, 'HEAD').returncode != 0:
        return (f'WARNING pad-held.json measured at {commit[:10]}, not an ancestor of HEAD: the pad-held list may be '
                f'stale (re-measure at the handoff: residue.py run --pool 7, then write)')
    n = git('rev-list', '--count', f'{commit}..HEAD', '--', *m.get('paths', ['app'])).stdout.strip() or '?'
    line = f'pad-held.json measured at {commit[:10]} ({m.get("date", "?")}); {n} commits to {",".join(m.get("paths", ["app"]))} since'
    if n.isdigit() and int(n) > stale:
        return (f'WARNING {line}: stale past {stale} (ENB_PAD_HELD_STALE); a pair outside the list may now be '
                f'residue-sensitive: re-measure at the handoff (residue.py run --pool 7, then write)')
    return line


def split_pad_held(lost, pad_held=None):
    """(held, rest): the LOST pairs D279 lists (exact only inside a window of their file's symbol pad, which no
    landing tunes: the handoff's sweep brings them back) and the other lost pairs."""
    ph = load_pad_held() if pad_held is None else pad_held
    held = [x for x in sorted(lost) if (x[0], os.path.splitext(x[1])[0], int(x[2], 16)) in ph]
    return held, [x for x in sorted(lost) if x not in set(held)]


def split_corrections(lost, gained, corrections):
    """([(entry, pair)], rest): the LOST pairs an accepted correction explains (its lib, file and address lost,
    its moved_to gained by the same lib and file in GAINED, or moved_to null: a decided loss, D175), and the other
    lost pairs."""
    gained_at = {(lib, f, int(a, 16)) for lib, f, a in gained}
    by_pair = {(e['lib'], e['file'], int(e['address'], 16)): e for e in corrections}
    corrected, rest = [], []
    for x in sorted(lost):
        e = by_pair.get((x[0], x[1], int(x[2], 16)))
        if e and (e['moved_to'] is None or (x[0], x[1], int(e['moved_to'], 16)) in gained_at):
            corrected.append((e, x))
        else:
            rest.append(x)
    return corrected, rest


def compare(da, db, corrections=None, pad_held=None):
    """Every list main prints, from two loaded ledgers, as a dict. `lost` is lost_outright's pairs, the
    moves and the shared holders together; corrections: the accepted list to judge by (default the file's)."""
    ta, tb = pairs(da, 'tiebreak'), pairs(db, 'tiebreak')
    a, b = pairs(da) - ta, pairs(db) - tb          # plain pairs
    # a pair that was plain in A and is a tie-break in B (or the reverse) is neither gained nor lost
    gained_t, lost_t = tb - pairs(da), ta - pairs(db)
    lost = a - pairs(db)
    # D66 (vii): the tie-break pair went with its caller. A caller is a pair of the same file in A that
    # B no longer has (any lost pair of the file: the check cannot see which function calls which)
    lost_files = {(lib, f) for lib, f, _ in lost}
    with_caller = {x for x in lost_t if (x[0], x[1]) in lost_files}
    lost |= lost_t - with_caller
    corrected, rest = split_corrections(lost, pairs(db) - pairs(da),
                                        load_corrections() if corrections is None else corrections)
    pad, rest = split_pad_held(rest, pad_held)
    lost = set(rest)
    allb = pairs(db)
    holders = {}
    for lib, f, addr in allb:
        holders.setdefault(addr, set()).add((lib, f))
    sa, sb = shared_addresses(da), shared_addresses(db)
    held = [x for x in lost if x[2] in holders]
    return {
        'gained': sorted(b - a - (pairs(da))),
        'gained_tiebreak': sorted(gained_t),
        'corrected': corrected,
        'pad_held': pad,
        'lost': sorted(lost),
        'lost_tiebreak': sorted((lost_t - with_caller) & lost),
        'with_caller': sorted(with_caller),
        'gained_shared': sorted(x for x in pairs(db) - pairs(da) if (x[0], x[2]) in sb),
        'gained_short': sorted(pairs(db, 'short_known') - pairs(da)),
        'lost_short': sorted((pairs(da, 'short_known') - pairs(db, 'short_known')) & pairs(db)),
        'lost_outright': sorted({x[2] for x in lost if x[2] not in holders}),
        'shared_holders': sorted((lib, f, sorted(holders[addr]), addr) for lib, f, addr in held if (lib, addr) in sa | sb),
        'moves': sorted((lib, f, sorted(holders[addr]), addr) for lib, f, addr in held if (lib, addr) not in sa | sb),
    }


def main(argv):
    if len(argv) != 3:
        sys.exit(__doc__)
    r = compare(load(argv[1]), load(argv[2]))
    print('gained', r['gained'])
    print('gained tie-break', r['gained_tiebreak'])
    for dec in sorted({e['decision'] for e, _ in r['corrected']}):
        print(f'corrected (accepted: {dec})',
              sorted((lib, f, a, e['moved_to']) for e, (lib, f, a) in r['corrected'] if e['decision'] == dec))
    print(pad_held_status())
    print('pad-held (D279: residue-sensitive by measurement, not a loss)', r['pad_held'])
    print('lost', r['lost'])
    print('lost tie-break (counted in lost)', r['lost_tiebreak'])
    print('lost tie-break with its caller (D66 vii, not a loss)', r['with_caller'])
    print('gained shared', r['gained_shared'])
    print('gained short at a known address (D188; also in gained)', r['gained_short'])
    print('lost the short name (not in lost: a rename without its symbols_named.json row)', r['lost_short'])
    print('lost outright', r['lost_outright'])
    print('lost shared holder (counted in lost, not a move)', r['shared_holders'])
    print('moves', r['moves'])


if __name__ == '__main__':
    main(sys.argv)
