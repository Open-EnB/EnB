"""The not-exact functions that block the exact image, in the client's address order (builder IB, 2026-12-10).

    python tools/re/imageblockers.py [OURS.exe OURS.map] [--out .work/imageblockers.tsv] [--md FILE] [--n 40] [--all]

OURS.exe / OURS.map default to build/programs/client-exact/client-exact.{exe,map} of the tree (the two-stage link:
`build.py build`, then `imageloop.py --no-build --stage1 TREE`; binary.md 5.15). `--client` another client.exe.

The app region's contributions on both sides (textwalk.py's extents: start to the next start, the body without its
int3) are paired by name (textwalk.pair_by_name), then the unpaired ones behind the same pair by size and by place (the
same count in order). A blocker is a client function that is not byte-exact (symbols.json `source` other than
`exact`) whose contribution differs from ours: its extent (`slot`: the bytes it moves everything behind it by), its
body size within the same extent (`body`), or a thunk ours has and the client lacks (`thunk`: it grows stage 1's
thunk table, 3 bytes of slack at 0x41962D); plus each contribution only ours has (`extra`: an inline called out of
line, a function the client does not have; at the client address of the pair before it, written ~) and each not-exact
one only the client has (`missing`). `--all` also lists the exact client functions whose contribution differs.

Columns: client address, kind, unit (our object, else app-functions.json's file), name, client extent and body, ours,
delta (our extent - the client's), level (our displacement against the client at the anchor at or before the
address: textwalk's anchors, the pairs whose order agrees), thunks (client / ours), the not-exact marker's residue
(not-exact.md: `res N`, `residue N`, `N masked rows`) or attempts.csv's, and the newest attempts.csv row when parked
or blocked, and for `extra` / `thunk` rows their callers in ours (each `call rel32` to the function or a thunk of
it, as name@client address): an `extra` row stands at its first caller's client address, with that caller's
residue and parked row (the function that calls the inline out of line). The summary reconciles the deltas with the app region's size difference."""
import argparse
import bisect
import collections
import difflib
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import attempts  # noqa: E402
import clientimage  # noqa: E402
import textwalk  # noqa: E402

DATA = os.path.join(REPO, 'docs', 'data')
OUT = os.path.join(REPO, '.work', 'imageblockers.tsv')
SLACK = 0x41962D
NEAR = 0x2000                                            # a small body's same-size match reaches this far
NAMED = re.compile(r'Unknown_([0-9A-Fa-f]{6})(?![0-9A-Za-z])')

Row = collections.namedtuple('Row', 'start extent size thunks name unit')
COLUMNS = ('client', 'kind', 'unit', 'name', 'client_extent', 'client_size', 'our_extent', 'our_size', 'delta', 'level',
           'client_thunks', 'our_thunks', 'ours', 'residue', 'parked', 'callers')


def match(crows, orows, pairs):
    """[(client row, our row, how)] and the leftovers (client rows, [(key, our row)]): `pairs` {client start: our
    start} by name; the rest grouped behind the pair before them on each side, matched by size, then in order when
    the counts left agree; what is left after that by the client address our name carries (Unknown_5FBD30), then by
    body size anywhere (>= 24 bytes, or within NEAR bytes; the nearest: a function emitted at another place)."""
    cby, oby = {r.start: r for r in crows}, {r.start: r for r in orows}
    out = [(cby[cv], oby[ov], 'name') for cv, ov in sorted(pairs.items())]
    pk, ok = sorted(pairs), sorted(pairs.values())
    rev = {ov: cv for cv, ov in pairs.items()}
    used = set(pairs.values())
    gr, go = collections.defaultdict(list), collections.defaultdict(list)
    for r in crows:
        if r.start not in pairs:
            i = bisect.bisect_right(pk, r.start) - 1
            gr[pk[i] if i >= 0 else 0].append(r)
    for r in orows:
        if r.start not in used:
            i = bisect.bisect_right(ok, r.start) - 1
            go[rev[ok[i]] if i >= 0 else 0].append(r)
    left_c, left_o = [], []
    for key in sorted(set(gr) | set(go)):
        r, q = gr.get(key, []), go.get(key, [])
        sm = difflib.SequenceMatcher(None, [x.size for x in r], [x.size for x in q], autojunk=False)
        mr, mo = set(), set()
        for blk in sm.get_matching_blocks():
            for k in range(blk.size):
                mr.add(blk.a + k)
                mo.add(blk.b + k)
                out.append((r[blk.a + k], q[blk.b + k], 'size'))
        r = [x for k, x in enumerate(r) if k not in mr]
        q = [x for k, x in enumerate(q) if k not in mo]
        if len(r) == len(q):
            out += [(x, y, 'place') for x, y in zip(r, q)]
        else:
            left_c += r
            left_o += [(key, y) for y in q]
    taken, gone = set(), set()
    lc = {x.start: x for x in left_c}
    for key, y in left_o:                                  # our name carries the client's address (Unknown_5FBD30)
        for h in NAMED.findall(y.name):
            x = lc.get(int(h, 16))
            if x and x.start not in gone:
                taken.add(y.start)
                gone.add(x.start)
                out.append((x, y, 'named'))
                break
    bysize = collections.defaultdict(list)                # the same body size anywhere (>= 24 bytes) or near, the nearest
    for key, y in left_o:
        if y.start not in taken:
            bysize[y.size].append((key, y))
    cands = []                                            # every same-size pair, nearest first over the whole list (IM5:
    for x in left_c:                                      # in client order a far client row took a near one's copy)
        if x.start in gone:
            continue
        for key, y in bysize.get(x.size, []):
            dist = abs(y.start - x.start)
            if x.size >= 24 or dist <= NEAR:
                cands.append((dist, x.start, y.start, x, y))
    moved = []
    for dist, _cs, _os, x, y in sorted(cands, key=lambda t: t[:3]):
        if x.start in gone or y.start in taken:
            continue
        taken.add(y.start)
        gone.add(x.start)
        moved.append((x, y))
    bysz = collections.defaultdict(list)                  # same-size copies close together keep their order: within a
    for x, y in moved:                                    # run of client rows NEAR apart, ours in the same order
        bysz[x.size].append((x, y))
    for run_rows in bysz.values():
        run_rows.sort(key=lambda xy: xy[0].start)
        k = 0
        while k < len(run_rows):
            j = k + 1
            while j < len(run_rows) and run_rows[j][0].start - run_rows[j - 1][0].start <= NEAR:
                j += 1
            ys = sorted((y for _x, y in run_rows[k:j]), key=lambda r: r.start)
            out += [(x, y, 'moved') for (x, _y), y in zip(run_rows[k:j], ys)]
            k = j
    return (sorted(out), [x for x in left_c if x.start not in gone],
            [(key, y) for key, y in left_o if y.start not in taken])


def find_blockers(crows, orows, pairs, start_disp, exact, residue=None, parked=None, include_exact=False, callers=None):
    """(blocker rows as dicts sorted by client address, stats). crows / orows: Row lists of the two app regions;
    pairs {client start: our start}; start_disp: our first app slot - the client's; exact: the client's byte-exact
    starts; residue / parked: {client start: text}; callers {our start: [our caller starts]}: an `extra` or `thunk`
    row lists its callers, and an `extra` one takes the client address of its first caller the client has (the
    function that calls the inline out of line), with that caller's residue and parked row."""
    residue, parked, callers = residue or {}, parked or {}, callers or {}
    anchors = textwalk.anchors_of(sorted(pairs.items()))
    akeys = [cv for cv, _ in anchors]

    def level(cv):
        i = bisect.bisect_right(akeys, cv) - 1
        return anchors[i][1] - anchors[i][0] if i >= 0 else start_disp

    matched, left_c, left_o = match(crows, orows, pairs)
    rows, st = [], collections.Counter()

    def add(cv, kind, c, o, unit, name, approx=False):
        d = (o.extent if o else 0) - (c.extent if c else 0)
        rows.append({'client': cv, 'approx': approx, 'kind': kind, 'unit': unit, 'name': name,
                     'client_extent': c.extent if c else 0, 'client_size': c.size if c else 0,
                     'our_extent': o.extent if o else 0, 'our_size': o.size if o else 0, 'delta': d, 'level': level(cv),
                     'client_thunks': c.thunks if c else 0, 'our_thunks': o.thunks if o else 0,
                     'ours': o.start if o else None, 'residue': '' if approx else residue.get(cv, ''),
                     'parked': '' if approx else parked.get(cv, ''),
                     'exact': cv in exact and not approx})

    for c, o, _how in matched:
        d = o.extent - c.extent
        st['delta all'] += d
        if not (d or o.size != c.size or o.thunks > c.thunks):
            continue
        if c.start in exact:
            st['delta exact'] += d
            if not include_exact:
                continue
        kind = 'slot' if d else ('thunk' if o.thunks > c.thunks else 'body')
        add(c.start, kind, c, o, o.unit or c.unit, c.name or o.name)
    for key, o in left_o:
        st['delta all'] += o.extent
        add(key, 'extra', None, o, o.unit, o.name, approx=True)
    for c in left_c:
        st['delta all'] -= c.extent
        if c.start in exact:
            st['delta exact'] -= c.extent
            if not include_exact:
                continue
        add(c.start, 'missing', c, None, c.unit, c.name)
    to_client = {o.start: c.start for c, o, _how in matched}
    oname = {r.start: r.name for r in orows}
    for r in rows:
        r['callers'] = ''
        if r['kind'] not in ('extra', 'thunk') or r['ours'] is None:
            continue
        cs = sorted(set(callers.get(r['ours'], [])), key=lambda ov: (to_client.get(ov) is None, to_client.get(ov, ov)))
        r['callers'] = ' '.join('%s@%s' % (oname.get(ov) or '?', '%X' % to_client[ov] if ov in to_client else 'ours %X' % ov)
                                for ov in cs)
        if r['kind'] == 'extra' and cs and cs[0] in to_client:
            cv = to_client[cs[0]]
            r.update(client=cv, level=level(cv), residue=residue.get(cv, ''), parked=parked.get(cv, ''))
    rows.sort(key=lambda r: (r['client'], r['approx'], r['ours'] or 0))
    st['region'] = sum(r.extent for r in orows) - sum(r.extent for r in crows)
    st['delta listed'] = sum(r['delta'] for r in rows if not r['exact'])
    st['thunks extra'] = sum(max(0, r['our_thunks'] - r['client_thunks']) for r in rows)
    return rows, st


RES = re.compile(r'\bres(?:idue)?\s+(\d+)|(\d+) masked rows')
ADDR = re.compile(r'\b0x([0-9A-Fa-f]{6})\b')


def marker_residues(path, names):
    """{client start: 'res N (file:line)'} from not-exact.md: by an address in the comment, else by the function's
    name (symbols.json's `name`)."""
    by_name = collections.defaultdict(list)
    for va, n in names.items():
        by_name[n].append(va)
    out = {}
    if not os.path.exists(path):
        return out
    with open(path, encoding='utf-8') as f:
        lines = f.readlines()
    for line in lines:
        if not line.startswith('| `'):
            continue
        cells = [x.strip() for x in line.strip().strip('|').split(' | ')]
        if len(cells) < 4:
            continue
        where, func, form, text = cells[0].strip('`'), cells[1].strip('`'), cells[2], cells[3]
        m = RES.search(text)
        note = ('res %s ' % (m.group(1) or m.group(2)) if m else '') + where
        vas = [int(a, 16) for a in ADDR.findall(text)][:None if form == 'marker' else 1] or by_name.get(func, [])
        for va in vas:
            out.setdefault(va, note)
    return out


def attempt_notes():
    """({client start: 'residue N' / 'score N'}, {client start: 'parked DATE'}) from attempts.csv's newest rows."""
    rows = attempts.load()
    res, park = {}, {}
    for a, r in attempts.latest(rows).items():
        try:
            va = int(a, 16)
        except ValueError:
            continue
        n = attempts.residue_of(r)
        if n is not None:
            res[va] = 'residue %d (attempts)' % n
        elif r.get('score'):
            res[va] = 'score %s (attempts)' % r['score']
        if r['status'] in ('parked', 'blocked'):
            why = attempts.limit_reached([x for x in rows if x['address'] == a])
            park[va] = '%s %s%s' % (r['status'], r['date'][:10], ' (%s)' % why if why else '')
    return res, park


def side_rows(side, units):
    """Row per contribution; a start without a unit of its own takes the one of the nearest start before it that has
    one (~unit)."""
    ext = textwalk.extents(side.body, side.ts, side.starts, side.app, side.lib)
    known = dict(units)
    known.update(side.obj)
    keys = sorted(known)
    out = []
    for a, e, s in ext:
        u = known.get(a, '')
        if not u:
            i = bisect.bisect_right(keys, a) - 1
            u = '~' + known[keys[i]] if i >= 0 else ''
        out.append(Row(a, e, s, side.thunks.get(a, 0), textwalk.first_name(side, a, 200), u))
    return out


def call_sites(body, base, lo, hi, starts, targets, table=()):
    """{target: [caller start]}: each `call rel32` (E8) in [lo, hi) whose destination is a target or a thunk of the
    table [(thunk, target)] that jumps to one; the caller is the start at or before the call."""
    via = collections.defaultdict(set)
    for t in targets:
        via[t].add(t)
    for th, t in table:
        if t in via:
            via[th].add(t)
    ss = sorted(starts)
    out = collections.defaultdict(list)
    for m in re.finditer(b'\xE8', body[lo - base:hi - base]):
        at = lo + m.start()
        if at + 5 > hi:
            break
        dest = (at + 5 + struct.unpack_from('<i', body, at - base + 1)[0]) & 0xFFFFFFFF
        for t in via.get(dest, ()):
            i = bisect.bisect_right(ss, at) - 1
            if i >= 0 and ss[i] != t:
                out[t].append(ss[i])
    return out


def fmt(r):
    return '%s%06X\t%s\t%s\t%s\t%d\t%d\t%d\t%d\t%+d\t%+d\t%d\t%d\t%s\t%s\t%s\t%s' % (
        '~' if r['approx'] else '', r['client'], r['kind'] + (' (exact)' if r['exact'] else ''), r['unit'], r['name'],
        r['client_extent'], r['client_size'], r['our_extent'], r['our_size'], r['delta'], r['level'],
        r['client_thunks'], r['our_thunks'], '%X' % r['ours'] if r['ours'] else '', r['residue'], r['parked'],
        r.get('callers', ''))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('exe', nargs='?', default=textwalk.EXACT + '.exe')
    ap.add_argument('map', nargs='?', default=textwalk.EXACT + '.map')
    ap.add_argument('--client', default=clientimage.DEFAULT_CLIENT)
    ap.add_argument('--out', default=OUT, help='the whole list as TSV (default .work/imageblockers.tsv)')
    ap.add_argument('--md', help='also as a markdown table')
    ap.add_argument('--n', type=int, default=40, help='rows to print')
    ap.add_argument('--all', action='store_true', help='also the exact client functions whose contribution differs')
    a = ap.parse_args(argv)
    c, o = textwalk.load_client(a.client), textwalk.load_ours(a.exe, a.map)
    syms = json.load(open(os.path.join(DATA, 'symbols.json')))
    exact = {int(s['address'], 16) for s in syms if s['source'] == 'exact'}
    names = {int(s['address'], 16): s.get('name') or s['symbol'] for s in syms if s.get('kind') == 'function'}
    units = {}
    for f in json.load(open(os.path.join(DATA, 'app-functions.json')))['functions']:
        if f.get('file'):
            units[int(f['address'], 16)] = f['file'].replace('\\', '/')
    crows, orows = side_rows(c, units), side_rows(o, {})
    pairs = textwalk.pair_by_name(c, o, [r.start for r in crows], {r.start for r in orows})
    res, park = attempt_notes()
    res.update(marker_residues(os.path.join(DATA, 'not-exact.md'), names))
    rows, st = find_blockers(crows, orows, pairs, o.app - c.app, exact, res, park, a.all)
    want = {r['ours'] for r in rows if r['kind'] in ('extra', 'thunk') and r['ours']}
    cs = call_sites(o.body, o.ts, o.app, o.lib, [r.start for r in orows], want, o.table)
    rows, st = find_blockers(crows, orows, pairs, o.app - c.app, exact, res, park, a.all, cs)
    kinds = collections.Counter(r['kind'] for r in rows if not r['exact'])
    print('blockers %d (%s); delta %+d bytes; parked %d; with a marker or residue %d' % (
        sum(kinds.values()), ', '.join('%s %d' % kv for kv in sorted(kinds.items())), st['delta listed'],
        sum(1 for r in rows if r['parked'] and not r['exact']), sum(1 for r in rows if r['residue'] and not r['exact'])))
    print('app region ours - client %+d = listed %+d + exact functions %+d + the rest (equal-body pairs, extents) %+d' % (
        st['region'], st['delta listed'], st['delta exact'], st['region'] - st['delta listed'] - st['delta exact']))
    print('thunks: client %d ours %d (%+d); thunks on listed rows ours has beyond the client %d; stage 1 slack 3 bytes at %X' % (
        len(c.table), len(o.table), len(o.table) - len(c.table), st['thunks extra'], SLACK))
    head = '\t'.join(COLUMNS)
    print(head)
    for r in rows[:a.n]:
        print(fmt(r)[:220])
    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    with open(a.out, 'w', encoding='utf-8', newline='\n') as f:
        f.write(head + '\n')
        for r in rows:
            f.write(fmt(r) + '\n')
    print('wrote %d rows to %s' % (len(rows), a.out))
    if a.md:
        with open(a.md, 'w', encoding='utf-8', newline='\n') as f:
            f.write('| ' + ' | '.join(COLUMNS) + ' |\n|' + '---|' * len(COLUMNS) + '\n')
            for r in rows:
                f.write('| ' + ' | '.join(x.replace('|', '\\|') for x in fmt(r).split('\t')) + ' |\n')
        print('wrote', a.md)
    return 0


if __name__ == '__main__':
    sys.exit(main())
