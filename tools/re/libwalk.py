"""The library region of the exact image against client.exe: its levels, and each library's member order.

The Westwood libraries, the STL and the CRT sit packed behind the app region (binary.md 5): their bytes are in place
only where every contribution before them has the client's size, and a library's members stand in the order LINK
pulled them. Three views (image builder IM1, run 2026-12-13):

    python tools/re/libwalk.py levels  [--layout TSV] [--lo VA] [--hi VA]
    python tools/re/libwalk.py members LIB [LIB ...] [--map MAP]
    python tools/re/libwalk.py why     LIB [--map MAP] [--objs ROOT]

levels   Each change of displacement in [lo, hi) (default 0x980000 to .text's end) from imagediff's layout table
         (`imagediff.py --out` / `imageloop.py`'s `.work/imageloop/<tag>/layout.tsv`): the client address, the level
         after it, the step, and the row before it with its extent on both sides. A step and its opposite a few rows
         on are one contribution placed elsewhere (an order); a step that stays is a size (a not-exact body, a
         missing or extra function, a different library build).
members  LIB's members (`LIB:member.obj` rows of our link map) in our order against the client's (the lowest
         symbols.json address of a member's publics); prints the members off the longest common order.
why      For each member off the client's order: where the client's member order puts its first direct reference
         (between the first references of its client neighbours, in our link's object order) and the objects that
         would move it there. LINK pulls a library's members in the order their symbols were first seen (object
         order, then each object's symbol table); a call through an OLDNAMES spelling (strlwr() for _strlwr(),
         stricmp, strdup, stat, unlink, itoa ...) is resolved only after OLDNAMES, so its member stands among the
         last (synthetic VC6 links, run 2026-12-13). A public P of a member is an OLDNAMES spelling when '_' + P is
         also one of its publics. Objects are read from ROOT/<lib>/obj (default build/), app objects from
         ROOT/app/obj.

MAP defaults to build/programs/client-exact/client-exact.map. No VM.
"""
import argparse
import bisect
import collections
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
SYMBOLS = os.path.join(REPO, 'docs', 'data', 'symbols.json')
MAP = os.path.join(REPO, 'build', 'programs', 'client-exact', 'client-exact.map')
MAPLINE = re.compile(r'^\s*0001:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$')


def read_map(path):
    """[(va, name, object)] of the map's .text publics, in the map's order."""
    out = []
    for line in open(path, encoding='latin1'):
        m = MAPLINE.match(line)
        if m:
            out.append((int(m.group(2), 16), m.group(1), m.group(3)))
    return out


def object_order(rows):
    """Objects in the order of their first .text address (the link's order: command line, then pulled members)."""
    first = {}
    for va, _name, obj in rows:
        if obj not in first or va < first[obj]:
            first[obj] = va
    return sorted(first, key=lambda o: first[o])


def members_of(rows, lib):
    """(members of LIB in our order, {member: [publics]})."""
    pre = lib + ':'
    order, names, at = [], collections.defaultdict(list), {}
    for va, name, obj in rows:
        if obj.startswith(pre):
            if obj not in at or va < at[obj]:
                at[obj] = va
            if name not in names[obj]:
                names[obj].append(name)
    order = sorted(at, key=lambda o: at[o])
    return order, names


def client_addresses(names, symbols):
    """{member: lowest client address of a public symbols.json has once}."""
    by = collections.defaultdict(list)
    for va, sym in symbols:
        by[sym].append(va)
    out = {}
    for o, ns in names.items():
        vs = [by[n][0] for n in ns if len(by.get(n, ())) == 1]
        if vs:
            out[o] = min(vs)
    return out


def lnds(seq):
    """Indexes of one longest increasing subsequence of seq."""
    tails, tails_i, prev = [], [], [None] * len(seq)
    for i, x in enumerate(seq):
        k = bisect.bisect_left(tails, x)
        if k == len(tails):
            tails.append(x)
            tails_i.append(i)
        else:
            tails[k] = x
            tails_i[k] = i
        prev[i] = tails_i[k - 1] if k else None
    out, i = [], tails_i[-1] if tails_i else None
    while i is not None:
        out.append(i)
        i = prev[i]
    return out[::-1]


def off_order(order, caddr):
    """(known members in our order, the client's order, members off the longest common order)."""
    known = [o for o in order if o in caddr]
    corder = sorted(known, key=lambda o: caddr[o])
    cpos = {o: i for i, o in enumerate(corder)}
    keep = {known[i] for i in lnds([cpos[o] for o in known])}
    return known, corder, [o for o in known if o not in keep]


def oldnames(names):
    """The publics of a member that are OLDNAMES spellings: P with '_' + P also a public."""
    s = set(names)
    return {p for p in names if '_' + p in s}


def coff_undefs(path):
    """The undefined external symbols of a COFF object, in symbol-table order."""
    d = open(path, 'rb').read()
    if len(d) < 20 or d[:2] == b'\0\0':
        return []
    off, n = struct.unpack_from('<II', d, 8)
    strtab = off + n * 18
    out, i = [], 0
    while i < n:
        o = off + i * 18
        raw = d[o:o + 8]
        if raw[:4] == b'\0\0\0\0':
            so = strtab + struct.unpack_from('<I', raw, 4)[0]
            name = d[so:d.index(b'\0', so)].decode('latin1')
        else:
            name = raw.rstrip(b'\0').decode('latin1')
        value, sec, _typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        if sec == 0 and cls == 2 and value == 0:
            out.append(name)
        i += 1 + naux
    return out


def object_path(root, obj):
    if ':' in obj:
        lib, member = obj.split(':', 1)
        return os.path.join(root, lib, 'obj', member)
    return os.path.join(root, 'app', 'obj', obj)


def references(objects, undefs_of, owner):
    """{member: [(object index, symbol index, object, symbol)]} of every reference to a member's publics."""
    refs = collections.defaultdict(list)
    for k, o in enumerate(objects):
        for j, s in enumerate(undefs_of(o)):
            m = owner.get(s)
            if m:
                refs[m].append((k, j, o, s))
    return refs


def first_direct(refs, old):
    """{member: its first reference by a direct (not OLDNAMES) spelling}."""
    out = {}
    for m, rs in refs.items():
        d = [r for r in rs if r[3] not in old.get(m, ())]
        if d:
            out[m] = d[0]
    return out


def why(member, corder, first, refs, old):
    """The client's window for member's first direct reference and what would put it there: a dict with
    'window' (after, before: (object index, symbol index) bounds or None), 'ours' (our first direct reference),
    'oldname' (our direct references before the window: the client spells them through OLDNAMES), 'candidates'
    (references inside the window: one of them is direct in the client), 'late' (no member after it in the client
    has a first direct reference: it may be an OLDNAMES pull)."""
    k = corder.index(member)
    after = next((first[o][:2] for o in reversed(corder[:k]) if o in first), None)
    before = next((first[o][:2] for o in corder[k + 1:] if o in first), None)
    rs = refs.get(member, [])
    ours = first.get(member)
    lo = after or (-1, -1)
    hi = before or (10 ** 9, 0)
    return {'window': (after, before), 'ours': ours,
            'oldname': [r for r in rs if r[3] not in old.get(member, ()) and r[:2] <= lo],
            'candidates': [r for r in rs if lo < r[:2] < hi],
            'late': before is None}


def layout_rows(path, lo, hi):
    rows = []
    for line in open(path):
        p = line.rstrip('\n').split('\t')
        if len(p) < 5 or p[0] == 'client_va' or p[3] != '.text':
            continue
        c, o = int(p[0], 16), int(p[1], 16)
        if lo <= c < hi:
            rows.append((c, o, int(p[2]), p[4]))
    return sorted(rows)


def steps(rows):
    """[(client va, level, step, previous row, client extent, our extent)] at each change of displacement."""
    out = []
    for prev, r in zip(rows, rows[1:]):
        if r[2] != prev[2]:
            out.append((r[0], r[2], r[2] - prev[2], prev, r[0] - prev[0], r[1] - prev[1], r[3]))
    return out


def cmd_levels(a):
    rows = layout_rows(a.layout, a.lo, a.hi)
    st = steps(rows)
    print('rows %d, steps %d' % (len(rows), len(st)))
    for c, lev, step, prev, ce, oe, name in st:
        print('%06X %+8d (step %+6d)  after %06X ext client %d ours %d  %s -> %s' % (
            c, lev, step, prev[0], ce, oe, prev[3][:60], name[:60]))
    return 0


def load(a):
    rows = read_map(a.map)
    symbols = [(int(s['address'], 16), s['symbol']) for s in json.load(open(SYMBOLS)) if s.get('kind') != 'thunk']
    return rows, symbols


def cmd_members(a):
    rows, symbols = load(a)
    bad = 0
    for lib in a.lib:
        order, names = members_of(rows, lib)
        caddr = client_addresses(names, symbols)
        known, corder, off = off_order(order, caddr)
        print('%s: members %d, with a client address %d, on the common order %d' % (
            lib, len(order), len(known), len(known) - len(off)))
        for o in off:
            k = corder.index(o)
            print('  %-28s ours #%-4d client #%-4d %06X  (client after %s)' % (
                o, known.index(o), k, caddr[o], corder[k - 1] if k else '-'))
        bad += len(off)
    return 1 if bad else 0


def cmd_why(a):
    rows, symbols = load(a)
    order, names = members_of(rows, a.lib)
    caddr = client_addresses(names, symbols)
    known, corder, off = off_order(order, caddr)
    owner = {}
    for o in order:
        for n in names[o]:
            owner.setdefault(n, o)
    old = {o: oldnames(names[o]) for o in order}
    objects = [o for o in object_order(rows) if not o.startswith(a.lib + ':')]
    cache = {}

    def undefs_of(o):
        if o not in cache:
            p = object_path(a.objs, o)
            cache[o] = coff_undefs(p) if os.path.exists(p) else []
        return cache[o]

    refs = references(objects, undefs_of, owner)
    first = first_direct(refs, old)
    print('%s: members %d, off the client\'s order %d; objects read %d of %d' % (
        a.lib, len(order), len(off), sum(1 for o in objects if cache.get(o)), len(objects)))

    def ref(r):
        return '#%d.%d %s %s' % r if r else '-'
    for m in off:
        w = why(m, corder, first, refs, old)
        print('%s (client %06X): first direct reference ours %s; the client\'s between %s and %s%s' % (
            m, caddr[m], ref(w['ours']), '#%d.%d' % w['window'][0] if w['window'][0] else 'start',
            '#%d.%d' % w['window'][1] if w['window'][1] else 'end', ' (no client neighbour after it has an object reference: pulled by another member, or through OLDNAMES)' if w['late'] else ''))
        for r in w['oldname']:
            print('    before the window, direct in ours: %s' % ref(r))
        for r in w['candidates'][:12]:
            print('    in the window: %s' % ref(r))
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('levels')
    p.add_argument('--layout', default=os.path.join(REPO, '.work', 'imagediff', 'layout.tsv'))
    p.add_argument('--lo', type=lambda s: int(s, 16), default=0x980000)
    p.add_argument('--hi', type=lambda s: int(s, 16), default=0xAE7000)
    p = sub.add_parser('members')
    p.add_argument('lib', nargs='+')
    p.add_argument('--map', default=MAP)
    p = sub.add_parser('why')
    p.add_argument('lib')
    p.add_argument('--map', default=MAP)
    p.add_argument('--objs', default=os.path.join(REPO, 'build'))
    a = ap.parse_args(argv)
    return {'levels': cmd_levels, 'members': cmd_members, 'why': cmd_why}[a.cmd](a)


if __name__ == '__main__':
    sys.exit(main())
