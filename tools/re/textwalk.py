"""The .text walk and the surplus account of the exact build's app region against client.exe.

    python tools/re/textwalk.py walk    [OURS.exe OURS.map] [--n 60] [--all] [--out events.tsv]
    python tools/re/textwalk.py account [OURS.exe OURS.map] [--out DIR]
    python tools/re/textwalk.py range LO HI [OURS.exe OURS.map]

OURS.exe / OURS.map default to build/programs/client-exact/client-exact.{exe,map} of the tree the tool is in
(`build.py link --program client-exact`); `--client` another client.exe. No VM.

The app region is the stretch of .text behind the thunk table's reserve that the thunks reach (client
0x429630-0x8C1B64): every contribution there has a slot of up16(size + size / 4) (binary.md 5). Contributions are
the functions the map (ours) or the verified starts (client) name, plus the unnamed ones found by their slot's pad.
They are paired by name: a symbols.json name at the client's address that our map has once.

walk     Every event that changes our displacement against the client, in the client's address order: a paired
         contribution whose slot differs (`slot`), and a stretch between two anchors whose contents differ in
         total extent (`gap`, with both sides' contributions as va:size:thunks:name). Anchors are the pairs whose
         order agrees on both sides (longest increasing subsequence). A pair of gaps with opposite deltas inside
         one object is one function emitted at another place (the COMDAT order: fnorder.py); the code between the
         two is displaced by the first one's delta.
account  The region's size difference (ours - client) by cause: the client's update marks normalised to the full
         link's rule (a guest costs 0, a long slot its hole, a short slot its shortfall), paired contributions
         whose slot differs, and the unpaired ones in four passes: the same size behind the same pair, the same
         size anywhere (>= 24 bytes), the same count in the same stretch taken in order (the same functions with
         another body size: a not-exact body, or a name symbols.json lacks), and what is left (a function only one
         side has). Then the thunk counts, and each left-over contribution that has a thunk. --out writes
         acc-paired.tsv, acc-position.tsv and acc-left.tsv.
range    The contributions of one image in [LO, HI) with the slot-rule class (rule, host and its guests, long,
         short), size, pad, thunk count and name: the client's, or ours when an exe and map are given.

From the image builders' notebooks (.work/imb/walk2.py, account.py, crange.py, cledger.py; run 2026-12-09)."""
import argparse
import bisect
import collections
import difflib
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import clientimage  # noqa: E402
import imagediff  # noqa: E402
import linklayout  # noqa: E402

EXACT = os.path.join(REPO, 'build', 'programs', 'client-exact', 'client-exact')


def pe_sections(data):
    """{name: (va, vsize, rawsize, rawoffset)} of a PE image."""
    pe = struct.unpack_from('<I', data, 0x3C)[0]
    n = struct.unpack_from('<H', data, pe + 6)[0]
    opt = struct.unpack_from('<H', data, pe + 20)[0]
    base = struct.unpack_from('<I', data, pe + 24 + 28)[0]
    out = {}
    for i in range(n):
        o = pe + 24 + opt + 40 * i
        name = data[o:o + 8].rstrip(b'\0').decode()
        vs, va, rs, ro = struct.unpack_from('<IIII', data, o + 8)
        out[name] = (base + va, vs, rs, ro)
    return out


def app_start(body, ts):
    """(first app slot, thunk table, thunk targets) of a .text laid out as the client's."""
    table = linklayout.thunk_table(body, ts)
    t1 = table[-1][0] + 5
    m = re.compile(rb'\xCC+').match(body, t1 - ts)
    return ts + m.end(), table, sorted({t for _, t in table})


def hidden_slots(body, base, lo, hi, starts):
    """16-aligned addresses in [lo, hi) preceded by int3 and not int3 themselves, not already starts: every padded
    slot's start (the map names no static initialiser, and one behind an adjustor thunk's jmp escapes
    linklayout.hidden_starts)."""
    known = sorted(s for s in set(starts) if lo <= s < hi)
    have = set(known)
    out = []
    last = lo
    for m in re.finditer(rb'\xCC+', body[lo - base:hi - base]):
        b0, e = lo + m.start(), lo + m.end()
        if e % 16 or e >= hi:
            continue
        if e in have:
            last = e
            continue
        i = bisect.bisect_right(known, b0) - 1
        prev = max(last, known[i] if i >= 0 else lo)
        if e - b0 >= max(1, (b0 - prev) // 4):          # a pad of the slot rule: a quarter of the code before it
            out.append(e)
            last = e
    return out


def extents(body, ts, starts, lo, hi):
    """[(start, extent to the next start, size without the int3 behind it)]."""
    ss = sorted(s for s in set(starts) if lo <= s < hi) + [hi]
    return [(a, b - a, len(body[a - ts:b - ts].rstrip(b'\xCC'))) for a, b in zip(ss, ss[1:])]


class Side(object):
    """One image's app region: body, bounds, starts, thunk counts, names."""


def load_client(path):
    s = Side()
    ci = clientimage.ClientImage(path)
    s.ts, te, raw = ci.section('.text')
    s.body = ci.data[raw:raw + te - s.ts]
    starts, _ = ci.function_starts()
    s.app, s.table, targets = app_start(s.body, s.ts)
    s.lib = min(x for x in starts if x > max(targets))
    s.starts = list(starts) + hidden_slots(s.body, s.ts, s.app, s.lib, starts)
    s.thunks = collections.Counter(t for _, t in s.table)
    s.names = collections.defaultdict(list)
    s.at = collections.defaultdict(list)
    s.obj = {}
    for va, name, _kind in imagediff.client_symbols():
        s.names[name].append(va)
        s.at[va].append(name)
    return s


def load_ours(exe, mapf):
    s = Side()
    data = open(exe, 'rb').read()
    s.ts, vs, _rs, ro = pe_sections(data)['.text']
    s.body = data[ro:ro + vs]
    rows = imagediff.read_map(mapf)
    starts = {va for va, _, _ in rows if s.ts <= va < s.ts + vs}
    s.app, s.table, targets = app_start(s.body, s.ts)
    s.lib = min(x for x in starts if x > max(targets))
    s.starts = list(starts) + hidden_slots(s.body, s.ts, s.app, s.lib, starts)
    s.thunks = collections.Counter(t for _, t in s.table)
    s.names = collections.defaultdict(list)
    s.at = collections.defaultdict(list)
    s.obj = {}
    for va, name, obj in rows:
        s.names[name].append(va)
        s.at[va].append(name)
        s.obj[va] = obj
    return s


def pair_by_name(c, o, cstarts, ostarts):
    """{client start: our start}: a name at the client's start that both sides have once, each of ours used once."""
    pairs, used = {}, set()
    for x in cstarts:
        for name in c.at.get(x, []):
            h = o.names.get(name)
            if len(c.names[name]) == 1 and h and len(h) == 1 and h[0] in ostarts and h[0] not in used:
                pairs[x] = h[0]
                used.add(h[0])
                break
    return pairs


def first_name(side, va, width=70):
    return (side.at.get(va) or [''])[0][:width]


def anchors_of(pairs):
    """The pairs [(client, ours)] (in the client's order) whose order agrees on both sides: the longest increasing
    subsequence on our address."""
    tails, idx, prevs = [], [], [None] * len(pairs)
    for i, (_cv, ov) in enumerate(pairs):
        k = bisect.bisect_left(tails, ov)
        if k == len(tails):
            tails.append(ov)
            idx.append(i)
        else:
            tails[k] = ov
            idx[k] = i
        prevs[i] = idx[k - 1] if k else None
    anchors = []
    i = idx[-1] if idx else None
    while i is not None:
        anchors.append(pairs[i])
        i = prevs[i]
    anchors.reverse()
    return anchors


def walk(c, o, args):
    cext = extents(c.body, c.ts, c.starts, c.app, c.lib)
    oext = extents(o.body, o.ts, o.starts, o.app, o.lib)
    oby = {x[0]: x for x in oext}
    by_name = pair_by_name(c, o, [x[0] for x in cext], oby)
    pairs = [(x[0], by_name[x[0]]) for x in cext if x[0] in by_name]
    anchors = anchors_of(pairs)
    print('paired %d, anchors (orders agree) %d' % (len(pairs), len(anchors)))
    cix = {x[0]: k for k, x in enumerate(cext)}
    oix = {x[0]: k for k, x in enumerate(oext)}

    def item(side, x):
        return '%X:%d:%d:%s' % (x[0], x[2], side.thunks.get(x[0], 0), first_name(side, x[0]))

    disp = o.app - c.app
    events = [(c.app, 'start', disp, disp, '', 'first app slot', '')]
    pc, po = -1, -1
    for cv, ov in anchors + [(None, None)]:
        kc = cix[cv] if cv is not None else len(cext)
        ko = oix[ov] if ov is not None else len(oext)
        gc, go = cext[pc + 1:kc], oext[po + 1:ko]
        d = sum(x[1] for x in go) - sum(x[1] for x in gc)
        same = len(gc) == len(go) and all(x[2] == y[2] for x, y in zip(gc, go))
        if d or (args.all and not same and (gc or go)):
            disp += d
            events.append((gc[0][0] if gc else (cv or c.lib), 'gap', d, disp, o.obj.get(go[0][0], '') if go else '',
                           ' '.join(item(c, x) for x in gc), ' '.join(item(o, x) for x in go)))
        if cv is None:
            break
        d = oby[ov][1] - cext[kc][1]
        if d:
            disp += d
            events.append((cv, 'slot', d, disp, o.obj.get(ov, ''),
                           '%d(%d) %s' % (cext[kc][1], cext[kc][2], first_name(c, cv, 80)), '%d(%d)' % (oby[ov][1], oby[ov][2])))
        pc, po = kc, ko
    print('events %d; final displacement %+d (library start %X -> %X: %+d)' % (len(events), disp, c.lib, o.lib, o.lib - c.lib))
    for e in events[:args.n]:
        print('%06X %-5s %+7d => %+7d  %-28s | %s | %s' % (e[0], e[1], e[2], e[3], e[4][:28], e[5][:150], e[6][:150]))
    if args.out:
        with open(args.out, 'w', newline='\n') as f:
            f.write('client_va\tkind\tdelta\tdisp_after\tobject\tretail\tours\n')
            for e in events:
                f.write('%X\t%s\t%d\t%d\t%s\t%s\t%s\n' % e)
    return 0


def account(c, o, args):
    ccls = linklayout.classify(linklayout.contributions(c.body, c.ts, c.starts, c.app, c.lib))
    ocls = linklayout.classify(linklayout.contributions(o.body, o.ts, o.starts, o.app, o.lib))
    print('client classes', dict(collections.Counter(r['cls'] for r in ccls)), 'ours', dict(collections.Counter(r['cls'] for r in ocls)))
    slot = linklayout.slot
    R, upd = [], collections.Counter()                   # client items (start, size, cost, kind)
    for r in ccls:
        R.append((r['start'], r['size'], slot(r['size']), r['cls']))
        if r['cls'] in ('rule', 'host'):
            for g, gs, _gp in r['guests']:
                R.append((g, gs, 0, 'guest'))
        else:
            upd[r['cls']] += r['excess']
    O = []
    for r in ocls:
        O.append((r['start'], r['size'], r['size'] + r['pad'] + sum(g[1] + g[2] for g in r['guests']), r['cls']))
        for g, gs, _gp in r['guests']:
            O.append((g, gs, 0, 'guest'))
    off = [(hex(r['start']), r['size'], r['pad'], r['cls']) for r in ocls if r['cls'] != 'rule']
    print('ours off the rule: %d %s' % (len(off), off[:8]))
    print('client update: holes (long slots) %+d, short slots %+d' % (upd['long'], upd['short']))
    print('client app %d (check %d), ours %d (check %d)' % (sum(x[2] for x in R) + upd['long'] + upd['short'], c.lib - c.app,
                                                           sum(x[2] for x in O), o.lib - o.app))
    Oby = {x[0]: x for x in O}
    Rby = {x[0]: x for x in R}
    pair = pair_by_name(c, o, [x[0] for x in R], Oby)
    used = set(pair.values())
    sums = collections.Counter()
    rows = []
    for cv, ov in pair.items():
        d = Oby[ov][2] - Rby[cv][2]
        if Rby[cv][3] == 'guest':
            sums['paired: client guest, ours its own slot'] += d
            rows.append(('guest', cv, ov, d, Rby[cv][1], Oby[ov][1], o.obj.get(ov, ''), first_name(c, cv, 200)))
        elif d:
            sums['paired: size differs'] += d
            rows.append(('size', cv, ov, d, Rby[cv][1], Oby[ov][1], o.obj.get(ov, ''), first_name(c, cv, 200)))
    Ru = [x for x in R if x[0] not in pair]
    Ou = [x for x in O if x[0] not in used]
    print('paired %d; unpaired client %d (cost %d, guests %d) ours %d (cost %d)' % (
        len(pair), len(Ru), sum(x[2] for x in Ru), sum(1 for x in Ru if x[3] == 'guest'), len(Ou), sum(x[2] for x in Ou)))
    pk, ok = sorted(pair), sorted(used)
    rev = {ov: cv for cv, ov in pair.items()}
    gr, go = collections.defaultdict(list), collections.defaultdict(list)
    for x in Ru:                                          # grouped by the pair before them, on each side
        i = bisect.bisect_right(pk, x[0]) - 1
        gr[pk[i] if i >= 0 else 0].append(x)
    for x in Ou:
        i = bisect.bisect_right(ok, x[0]) - 1
        go[rev[ok[i]] if i >= 0 else 0].append(x)
    thunk_diff = []

    def note(x, y, key):
        if c.thunks.get(x[0], 0) != o.thunks.get(y[0], 0):
            thunk_diff.append((x, y))
        if y[2] - x[2]:
            sums[key] += y[2] - x[2]

    matched = 0
    left_r, left_o = collections.defaultdict(list), collections.defaultdict(list)
    for key in sorted(set(gr) | set(go)):
        r, q = gr.get(key, []), go.get(key, [])
        sm = difflib.SequenceMatcher(None, [x[1] for x in r], [x[1] for x in q], autojunk=False)
        mr, mo = set(), set()
        for blk in sm.get_matching_blocks():
            for k in range(blk.size):
                mr.add(blk.a + k)
                mo.add(blk.b + k)
                note(r[blk.a + k], q[blk.b + k], 'unpaired, same size behind the same pair: cost differs (client guest)')
        matched += len(mr)
        left_r[key] = [x for k, x in enumerate(r) if k not in mr]
        left_o[key] = [x for k, x in enumerate(q) if k not in mo]
    print('unpaired, same size behind the same pair: %d' % matched)
    bysize = collections.defaultdict(list)                # pass 2: the same size anywhere, the nearest
    for q in left_o.values():
        for x in q:
            bysize[x[1]].append(x)
    taken, gone, m2 = set(), set(), 0
    for key in sorted(left_r):
        for x in left_r[key]:
            cand = [y for y in bysize.get(x[1], []) if y[0] not in taken]
            if cand and x[1] >= 24:
                y = min(cand, key=lambda y: abs(y[0] - x[0]))
                taken.add(y[0])
                gone.add(x[0])
                m2 += 1
                note(x, y, 'unpaired, same size elsewhere: cost differs (client guest)')
    print('unpaired, same size (>= 24 bytes) anywhere: %d' % m2)
    pos, l3r, l3o = [], [], []                             # pass 3: the same count in the same stretch, in order
    for key in sorted(set(left_r) | set(left_o)):
        r = [x for x in left_r.get(key, []) if x[0] not in gone]
        q = [x for x in left_o.get(key, []) if x[0] not in taken]
        if r and len(r) == len(q):
            for x, y in zip(r, q):
                pos.append((x, y))
                note(x, y, 'unpaired, same place and count, size differs (a not-exact body or a name symbols.json lacks)')
        else:
            l3r += r
            l3o += q
    print('unpaired, same count in the same stretch (taken in order): %d; left client %d (cost %d) ours %d (cost %d)' % (
        len(pos), len(l3r), sum(x[2] for x in l3r), len(l3o), sum(x[2] for x in l3o)))
    sums['unpaired left: ours'] = sum(x[2] for x in l3o)
    sums['unpaired left: client'] = -sum(x[2] for x in l3r)
    sums['client update holes (long slots)'] = -upd['long']
    sums['client update short slots'] = -upd['short']
    print('app region: ours - client = %+d' % ((o.lib - o.app) - (c.lib - c.app)))
    for k, v in sorted(sums.items()):
        print('  %+8d  %s' % (v, k))
    print('  %+8d  sum' % sum(sums.values()))
    if args.out:
        os.makedirs(args.out, exist_ok=True)
        with open(os.path.join(args.out, 'acc-paired.tsv'), 'w', newline='\n') as f:
            f.write('kind\tclient\tours\tdelta\tclient_size\tour_size\tobject\tname\n')
            for r in sorted(rows, key=lambda r: r[1]):
                f.write('%s\t%X\t%X\t%d\t%d\t%d\t%s\t%s\n' % r)
        with open(os.path.join(args.out, 'acc-position.tsv'), 'w', newline='\n') as f:
            f.write('client\tours\tdelta\tclient_size\tour_size\tclient_thunks\tour_thunks\tobject\tclient_name\tour_name\n')
            for x, y in pos:
                f.write('%X\t%X\t%d\t%d\t%d\t%d\t%d\t%s\t%s\t%s\n' % (x[0], y[0], y[2] - x[2], x[1], y[1], c.thunks.get(x[0], 0),
                                                                    o.thunks.get(y[0], 0), o.obj.get(y[0], ''), first_name(c, x[0], 200), first_name(o, y[0], 200)))
        with open(os.path.join(args.out, 'acc-left.tsv'), 'w', newline='\n') as f:
            f.write('side\tva\tsize\tcost\tkind\tthunks\tobject\tname\n')
            for x in l3r:
                i = bisect.bisect_right(pk, x[0]) - 1
                f.write('client\t%X\t%d\t%d\t%s\t%d\t~%s\t%s\n' % (x[0], x[1], x[2], x[3], c.thunks.get(x[0], 0),
                                                                 o.obj.get(pair[pk[i]], '') if i >= 0 else '', first_name(c, x[0], 200)))
            for x in l3o:
                f.write('ours\t%X\t%d\t%d\t%s\t%d\t%s\t%s\n' % (x[0], x[1], x[2], x[3], o.thunks.get(x[0], 0), o.obj.get(x[0], ''), first_name(o, x[0], 200)))
    print('thunks: client %d ours %d; first app slot client %X ours %X' % (len(c.table), len(o.table), c.app, o.app))
    print('unpaired contributions matched by size or place whose thunk counts differ: %d' % len(thunk_diff))
    for x, y in thunk_diff:
        print('   client %X (%d bytes) thunks %d | ours %X (%d bytes) thunks %d %s %s' % (
            x[0], x[1], c.thunks.get(x[0], 0), y[0], y[1], o.thunks.get(y[0], 0), o.obj.get(y[0], ''), first_name(o, y[0], 90)))
    print('left-over contributions: client %d (%d with a thunk), ours %d (%d with a thunk)' % (
        len(l3r), sum(1 for x in l3r if c.thunks.get(x[0], 0)), len(l3o), sum(1 for x in l3o if o.thunks.get(x[0], 0))))
    for x in l3r:
        print('   client %X %d bytes thunks %d %s' % (x[0], x[1], c.thunks.get(x[0], 0), first_name(c, x[0], 80)))
    for x in l3o:
        print('   ours %X %d bytes thunks %d %s %s' % (x[0], x[1], o.thunks.get(x[0], 0), o.obj.get(x[0], ''), first_name(o, x[0], 80)))
    return 0


def show_range(side, lo, hi):
    for r in linklayout.classify(linklayout.contributions(side.body, side.ts, side.starts, side.app, side.lib)):
        if not lo <= r['start'] < hi:
            continue
        obj = side.obj.get(r['start'], '')
        print('%X size %5d pad %5d %-5s excess %+5d thunks %d %s%s' % (
            r['start'], r['size'], r['pad'], r['cls'], r['excess'], side.thunks.get(r['start'], 0), first_name(side, r['start'], 110),
            ' [%s]' % obj if obj else ''))
        for g, gs, gp in r['guests']:
            print('   guest %X size %5d pad %5d thunks %d %s' % (g, gs, gp, side.thunks.get(g, 0), first_name(side, g, 110)))
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--client', default=clientimage.DEFAULT_CLIENT)
    sub = ap.add_subparsers(dest='cmd', required=True)
    w = sub.add_parser('walk')
    w.add_argument('exe', nargs='?', default=EXACT + '.exe')
    w.add_argument('map', nargs='?', default=EXACT + '.map')
    w.add_argument('--out')
    w.add_argument('--n', type=int, default=60, help='events to print (all go to --out)')
    w.add_argument('--all', action='store_true', help='also the stretches whose totals agree but whose contents differ')
    a = sub.add_parser('account')
    a.add_argument('exe', nargs='?', default=EXACT + '.exe')
    a.add_argument('map', nargs='?', default=EXACT + '.map')
    a.add_argument('--out')
    r = sub.add_parser('range')
    r.add_argument('lo', type=lambda s: int(s, 16))
    r.add_argument('hi', type=lambda s: int(s, 16))
    r.add_argument('exe', nargs='?')
    r.add_argument('map', nargs='?')
    args = ap.parse_args(argv)
    if args.cmd == 'range':
        side = load_ours(args.exe, args.map) if args.exe else load_client(args.client)
        return show_range(side, args.lo, args.hi)
    c, o = load_client(args.client), load_ours(args.exe, args.map)
    return walk(c, o, args) if args.cmd == 'walk' else account(c, o, args)


if __name__ == '__main__':
    sys.exit(main())
