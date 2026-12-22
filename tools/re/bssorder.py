"""VC6's order of an object's .bss and the client's: an oracle for names (coordinator call C16, run 2026-12-13).

What decides the order (measured on synthetic VC6 objects, .work/IM1/syn, 2026-12-13):
  - not the source order: `int A; int AA; ... int AAAAAA;` emits AAAAAA first;
  - only the identifiers: the same names give the same order whatever their types, linkage (static or not) or
    decoration, and whatever other declarations come before them (typedefs of any length);
  - a key per identifier, ascending, ties in reverse definition order (a hash table with head insertion): every
    two-character name orders as 4 * c0 + c1 (3,335 names, all ties reversed), three characters as 16 c0 + 4 c1 + c2
    reduced into the same range (AAA ties with Ap and Q0 at 372); longer ones wrap; the reduction is not a plain
    modulus (no N fits, nor LINK's lhash, nor common string hashes), and a class's static member or a function's
    local static keys differently from a global of the same long name (the scope enters it; short names agree).
So the oracle does not model the key: it asks VC6. `check` compiles the unit verify's way (keyshift.py's faithful
preprocessed text: the real compile's flags, defines, includes and __FILE__), with candidate renames applied to
the text, and compares the object's .bss order with the client's.

    python tools/re/bssorder.py client OBJ               our .bss variables of OBJ (stem) with their client addresses
    python tools/re/bssorder.py accuracy [--lib L]...    every object with two or more placed variables: does our
                                                         order equal the client's (hits / total, per library)
    python tools/re/bssorder.py check SRC [--rename OLD=NEW]...  compile SRC (repo-relative .cpp) with the renames,
                                                         print the predicted order and MATCH / DIFFER against the client
    python tools/re/bssorder.py client OBJ --full         the same with full symbols and each slot's size
    python tools/re/bssorder.py guards SRC [--at REGEX] [--max N] [--rename OLD=NEW]...   the $S counter probe: for k = 0..N, k guarded
                                                         function statics inserted before the first line of the
                                                         faithful text matching REGEX (default: the top) shift every
                                                         later $S number by k; prints the guards and MATCH / DIFFER,
                                                         i.e. which counter shift the client's guards fit
    python tools/re/bssorder.py audit [--limit N]          the oracle's fidelity: every app object compiled unchanged
                                                         must reproduce the built object's order
    python tools/re/bssorder.py false-accept SRC [--trials N]    the same with each variable renamed at random: how
                                                         often a random name set gives the client's order

The client's addresses come from the exact image (build/programs/client-exact, imageloop's two-stage link): a site
whose fixup both images have, at the same address, pairs our target with the client's. A variable no code reaches
has no client address and is left out of the comparison (the order of the others still counts). App objects are
placed by the link's slot rule (exact_order, up4(S + S/5), section alignment, a COMDAT at its first object; checked
against the map's publics); a library member by one of its publics. Tests: test_bssorder.py.

Variables are compared by key (`keys`): a global or a class's static by its identifier; a function's local static
(guards included) and a template class's static by their full symbol, since their identifiers repeat in one object
(two functions' `verts`, AutoPoolClass<A>'s and <B>'s `Allocator`), with a guard's number removed; an unscoped
`$S<n>` (a class static's destructor guard) by its rank among the object's unscoped guards in number order.

VC6's $S counter (measured 2026-12-16, bsslib): one number per static data member *declared* in any class body
(defined or not, used or not), 3 per global with a dynamic initialiser (5 with a destructor), 1 per function-static
guard; unused inline functions' statics cost nothing. A guard's number, and so its .bss place, therefore depends on
every header's static members in front of it: `guards` measures the shift the client's TU had.
"""
import argparse
import bisect
import collections
import json
import os
import random
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(REPO, 'tools', 'vc6'))

EXE = os.path.join(REPO, 'build', 'programs', 'client-exact', 'client-exact.exe')
BSS_LO = 0xBDA000
OUT = os.path.join(REPO, '.work', 'bssorder')


# ---------------------------------------------------------------- objects (pure; tested)

def coff_bss(data):
    """[(section number, size, characteristics, [(offset, symbol, storage class)])] of a COFF object's .bss sections."""
    nsec = struct.unpack_from('<H', data, 2)[0]
    opt = struct.unpack_from('<H', data, 16)[0]
    symp, nsym = struct.unpack_from('<II', data, 8)
    strt = symp + nsym * 18
    secs = {}
    for i in range(nsec):
        h = 20 + opt + 40 * i
        if data[h:h + 8].rstrip(b'\0') == b'.bss':
            secs[i + 1] = [struct.unpack_from('<I', data, h + 16)[0], struct.unpack_from('<I', data, h + 36)[0], []]
    i = 0
    while i < nsym:
        e = data[symp + 18 * i: symp + 18 * i + 18]
        if e[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', e, 4)[0]
            name = data[strt + off: data.index(b'\0', strt + off)].decode('latin1')
        else:
            name = e[:8].rstrip(b'\0').decode('latin1')
        val, sec = struct.unpack_from('<Ih', e, 8)
        if sec in secs and name != '.bss':
            secs[sec][2].append((val, name, e[16]))
        i += 1 + e[17]
    return [(k, s, ch, sorted(sy)) for k, (s, ch, sy) in sorted(secs.items())]


def identifier(symbol):
    """The source identifier of a .bss symbol: ?Name@@3HA -> Name, ?Queue@Class@@2PAV.. -> Queue,
    _?href@?1??Click@HTMLViewer@@..@4PADA -> href, _Alpha32 -> Alpha32, _$S5 -> $S5."""
    s = symbol
    if s.startswith('_?'):
        s = s[1:]
    if s.startswith('?'):
        return s[1:].split('@', 1)[0]
    return s[1:] if s.startswith('_') else s


def _scoped(sym):
    """A function's local static (_?name@?N??func@...) or a template class's static (?name@?$Class@...)."""
    return (sym.startswith('_?') and '@?' in sym) or sym.lstrip('_').startswith('?') and '@?$' in sym


def key(sym):
    """The comparison key of one .bss symbol (see the module's docstring); unscoped $S<n> keep their identifier here,
    `keys` ranks them."""
    if _scoped(sym):
        return re.sub(r'\$S\d+', '$S', sym)
    return identifier(sym)


def keys(symbols, back=None):
    """key() of each symbol, unscoped $S<n> as $S#<rank> in number order; BACK ({new: old}) undoes check's renames
    inside full symbols (every @-delimited token, as the renames hit every token of the text)."""
    back = back or {}

    def one(sym):
        if _scoped(sym):
            return key(re.sub(r'(?<=[?@])([A-Za-z_][A-Za-z0-9_]*)(?=@)',
                              lambda m: back.get(m.group(1), m.group(1)), sym))
        return back.get(identifier(sym), identifier(sym))
    un = sorted((int(identifier(x)[2:]), x) for x in symbols
                if not _scoped(x) and re.fullmatch(r'\$S\d+', identifier(x)))
    rank = {x: '$S#%d' % i for i, (_, x) in enumerate(un)}
    return [rank.get(x) or one(x) for x in symbols]


def label(k):
    """A key for printing: identifier, with the function for a function's static."""
    if k.startswith('$S#') or not (k.startswith('_?') or k.startswith('?')):
        return k
    m = re.search(r'@\?[0-9A-Z]*@?\?\?([^@]+)@', k)
    return identifier(k) + ('@' + m.group(1) if m and k.startswith('_?') else '')


def slot(size):
    """A full incremental link's slot for a .data / .bss contribution of SIZE bytes (binary.md 5.15)."""
    return (size + size // 5 + 3) & ~3


def alignment(characteristics):
    n = (characteristics >> 20) & 0xF
    return 1 << (n - 1) if n else 1


def order_matches(ours, client):
    """ours: identifiers in our .bss order; client: {identifier: client address} (variables no code reaches
    absent). True when the variables the client places appear in our order in the client's ascending order."""
    seq = [client[n] for n in ours if n in client]
    return all(a < b for a, b in zip(seq, seq[1:]))


def client_order(client):
    return [n for n, _ in sorted(client.items(), key=lambda kv: kv[1])]


def show(order):
    return ' '.join(label(k) for k in order)


# ---------------------------------------------------------------- the images

def _relocs(img):
    import operandwalk
    return operandwalk.relocs(img)


def pairs(exe=EXE):
    """{our .bss VA: client VA} from the fixups both images have at the same code site (the majority if several)."""
    import clientimage
    from imagediff import Image
    c, o = Image(clientimage.IMAGE_CLIENT), Image(exe)
    cr, orl = _relocs(c), _relocs(o)
    t = c.section('.text')
    lo, hi = c.base + t.rva, c.base + t.rva + t.vsize
    votes = collections.defaultdict(collections.Counter)
    for s in cr:
        if not (lo <= s < hi) or s not in orl:
            continue
        cb, _ = c.at_rva(s - c.base, 4)
        ob, _ = o.at_rva(s - o.base, 4)
        if len(cb) < 4 or len(ob) < 4:
            continue
        ct, ot = struct.unpack('<I', cb)[0], struct.unpack('<I', ob)[0]
        if ct >= BSS_LO and ot >= BSS_LO:
            votes[ot][ct] += 1
    return {ot: v.most_common(1)[0][0] for ot, v in votes.items()}


def placed_objects(exe=EXE, pr=None):
    """[(lib, stem, object path, our .bss base VA, [(offset, symbol)])]: app objects by the slot rule from the map's
    .bss start, library members by a public the map lists."""
    import build
    from imagediff import read_map
    mp = os.path.splitext(exe)[0] + '.map'
    pub = {}
    for va, n, obj in read_map(mp):
        if va >= BSS_LO:
            pub.setdefault(n, va)
    start = min(v for v in pub.values())
    out, seen, at = [], set(), start
    for path in build.exact_objects(os.path.join(REPO, 'build')):
        lib = os.path.basename(os.path.dirname(os.path.dirname(path)))
        stem = os.path.splitext(os.path.basename(path))[0]
        for _, s, ch, sy in coff_bss(open(path, 'rb').read()):
            if s == 0:
                continue
            if ch & 0x1000:
                key = tuple(n for _, n, c in sy if c == 2)
                if key in seen:
                    continue
                seen.add(key)
            a = alignment(ch)
            at = (at + a - 1) & ~(a - 1)
            if not ch & 0x1000:
                out.append((lib, stem, path, at, [(v, n) for v, n, _ in sy]))
            at += slot(s)
    done = {(l, s) for l, s, *_ in out}
    unplaced = []
    for lib in ('ww3d2', 'wwlib', 'wwmath', 'wwaudio', 'wwshade', 'wwsaveload', 'wwdebug', 'binkmovie'):
        d = os.path.join(REPO, 'build', lib, 'obj')
        if not os.path.isdir(d):
            continue
        for f in sorted(os.listdir(d)):
            if not f.lower().endswith('.obj') or (lib, f[:-4]) in done:
                continue
            for _, s, ch, sy in coff_bss(open(os.path.join(d, f), 'rb').read()):
                if s == 0 or ch & 0x1000:
                    continue
                base = next((pub[n] - v for v, n, c in sy if c == 2 and n in pub), None)
                if base is not None:
                    out.append((lib, f[:-4], os.path.join(d, f), base, [(v, n) for v, n, _ in sy]))
                elif pr is not None:
                    unplaced.append((lib, f[:-4], os.path.join(d, f), s, [(v, n) for v, n, _ in sy]))
    if unplaced:
        taken = [(e[3], e[3] + max([v for v, _ in e[4]] + [0]) + 1) for e in out]
        for lib, stem, path, size, sy in unplaced:
            base = fit_base([v for v, _ in sy], size, pr, taken)
            if base is not None:
                out.append((lib, stem, path, base, sy))
    return out


def fit_base(offsets, size, pr, taken):
    """Our base VA of a library object with no public (statics only, e.g. linegrp): the one base at which two or
    more of its offsets, more than at any other base, land on addresses code reaches in both images (PR's keys),
    its SIZE bytes overlapping no object placed by a public (TAKEN: [(lo, hi)])."""
    votes = collections.Counter()
    offs = sorted(set(offsets))
    for o in offs:
        for k in pr:
            votes[k - o] += 1
    free = [(b, n) for b, n in votes.items()
            if n >= 2 and n * 2 > len(offs) and not any(b < hi and lo < b + size for lo, hi in taken)]
    if not free:
        return None
    top = max(n for _, n in free)
    best = [b for b, n in free if n == top]
    return best[0] if len(best) == 1 else None


def object_view(entry, pr):
    """(ours: keys in our order, client: {key: client VA}) of one placed object."""
    _, _, _, base, syms = entry
    syms = sorted(syms)
    ours, client = keys([s for _, s in syms]), {}
    for (off, _), k in zip(syms, ours):
        if base + off in pr:
            client[k] = pr[base + off]
    return ours, client


# ---------------------------------------------------------------- compiling a unit (VC6 as the key function)

def faithful_text(rel, work):
    """keyshift.py's faithful text of REL, cached in WORK/faithful.i (delete it after editing the source)."""
    import keyshift
    os.makedirs(work, exist_ok=True)
    cache = os.path.join(work, 'faithful.i')
    if os.path.exists(cache):
        return open(cache, encoding='latin1').read()
    lines, _, _ = keyshift.faithful(keyshift.preprocess(rel, work))
    text = '\n'.join(lines)
    open(cache, 'w', encoding='latin1', newline='\n').write(text)
    return text


def compile_text(rel, text, work):
    """[(offset, symbol)] of the .bss of TEXT compiled REL's way."""
    import keyshift
    objs, out = keyshift.compile_texts(rel, {'unit': text}, work)
    if 'unit' not in objs:
        raise SystemExit(f'bssorder: {rel} did not compile:\n' + out[-1500:])
    secs = [s for s in coff_bss(open(objs['unit'], 'rb').read()) if not s[2] & 0x1000]
    return [(v, n) for _, _, _, sy in secs for v, n, _ in sy]


def compile_unit(rel, renames, work):
    """keyshift.py's faithful text of REL with RENAMES ({old: new}, whole identifiers) applied, compiled: the
    object's .bss symbols in order [(offset, symbol)]. Each rename must occur in the text."""
    text = faithful_text(rel, work)
    for old, new in renames.items():
        pat = re.compile(r'(?<![A-Za-z0-9_$])' + re.escape(old) + r'(?![A-Za-z0-9_$])')
        if not pat.search(text):
            raise SystemExit(f'bssorder: {old} does not occur in {rel}')
        text = pat.sub(new, text)
    return compile_text(rel, text, work)


# ---------------------------------------------------------------- commands

def find_entry(stem, exe=EXE, pr=None):
    for e in placed_objects(exe, pr):
        if e[1].lower() == stem.lower():
            return e
    raise SystemExit(f'bssorder: no placed object {stem}')


def cmd_client(a):
    pr = pairs(a.exe)
    e = find_entry(a.obj, a.exe, pr)
    ours, client = object_view(e, pr)
    syms = sorted(e[4])
    for i, ((off, sym), k) in enumerate(zip(syms, ours)):
        ca = client.get(k)
        where = '0x%08X' % ca if ca else '(no code reaches it)'
        if a.full:
            size = hex(syms[i + 1][0] - off) if i + 1 < len(syms) else ''
            print(f'  +0x{off:04X} {where:22s} {size:>6s}  {sym[:120]}')
        else:
            print(f'  +0x{off:04X} {label(k):40s} client {where}')
    print('our order equals the client\'s' if order_matches(ours, client) else 'DIFFERS from the client\'s order: '
          + show(client_order(client)))


def cmd_accuracy(a):
    pr = pairs(a.exe)
    per = collections.defaultdict(lambda: [0, 0])
    rows = []
    for e in placed_objects(a.exe, pr):
        if a.lib and e[0] not in a.lib:
            continue
        ours, client = object_view(e, pr)
        if len(client) < 2:
            continue
        ok = order_matches(ours, client)
        per[e[0]][0] += ok
        per[e[0]][1] += 1
        rows.append((e[0], e[1], len(client), ok))
    for lib, (h, t) in sorted(per.items()):
        print(f'{lib:10s} {h:4d} of {t:4d} objects in the client\'s .bss order')
    h = sum(v[0] for v in per.values()); t = sum(v[1] for v in per.values())
    print(f'{"all":10s} {h:4d} of {t:4d}')
    if a.list:
        for lib, stem, n, ok in rows:
            if not ok:
                print(f'  differs: {lib}/{stem} ({n} placed)')


def cmd_check(a):
    renames = dict(r.split('=', 1) for r in a.rename)
    stem = os.path.splitext(os.path.basename(a.src))[0]
    work = os.path.join(OUT, stem)
    got = compile_unit(a.src, renames, work)
    pr = pairs(a.exe)
    _, client = object_view(find_entry(stem, a.exe, pr), pr)
    back = {v: k for k, v in renames.items()}
    ours = keys([s for _, s in got], back)
    print('predicted:', show(keys([s for _, s in got])))
    print('client:   ', ' '.join(re.sub(r'^[^@]+', lambda m: renames.get(m.group(0), m.group(0)), label(n))
                                    for n in client_order(client)))
    print('MATCH' if order_matches(ours, client) else 'DIFFER')
    return order_matches(ours, client)


def source_of(stem):
    """The repo-relative source of an app object (the ledger's file name)."""
    import ledger
    v = ledger.load()['app']['files'].get(stem)
    return 'app/' + v['name'] if v and v.get('name') else None


def cmd_audit(a):
    """The oracle's fidelity: each app object with two or more placed variables compiled unchanged through
    compile_unit; its predicted order must be the built object's, and MATCH / DIFFER the same as accuracy's."""
    pr = pairs(a.exe)
    same = n = agree = 0
    rows = []
    for e in placed_objects(a.exe, pr):
        if e[0] != 'app':
            continue
        ours, client = object_view(e, pr)
        if len(client) < 2:
            continue
        rel = source_of(e[1])
        if not rel or (a.limit and n >= a.limit):
            continue
        try:
            got = keys([s for _, s in compile_unit(rel, {}, os.path.join(OUT, e[1]))])
        except SystemExit as x:
            rows.append((e[1], 'error', str(x)[:80]))
            continue
        n += 1
        same += got == ours
        agree += order_matches(got, client) == order_matches(ours, client)
        if got != ours:
            rows.append((e[1], 'differs from the build', show(got)))
    print(f'audit: {n} app objects compiled; predicted order = the built object\'s in {same}; '
          f'MATCH / DIFFER as the build in {agree}')
    for r in rows:
        print('  ', *r)


def random_name(rng):
    return rng.choice('ABCDEFGHIJKLMNOPQRSTUVWXYZ') + ''.join(
        rng.choice('abcdefghijklmnopqrstuvwxyz_ABCDEFGHIJKLMNOPQRSTUVWXYZ') for _ in range(rng.randint(3, 14)))


def cmd_false_accept(a):
    stem = os.path.splitext(os.path.basename(a.src))[0]
    pr = pairs(a.exe)
    e = find_entry(stem, a.exe, pr)
    _, client = object_view(e, pr)
    names = sorted({identifier(n) for n in client if not identifier(n).startswith('$')})
    rng = random.Random(a.seed)
    hits = 0
    for t in range(a.trials):
        ren = {n: random_name(rng) for n in names}
        got = compile_unit(a.src, ren, os.path.join(OUT, stem))
        ours = keys([s for _, s in got], {v: k for k, v in ren.items()})
        ok = order_matches(ours, client)
        hits += ok
    print(f'{stem}: {hits} of {a.trials} random name sets give the client\'s order ({len(client)} placed variables)')


PROBE = 'static int __bssorder_probe{k}(){{ static int v = __bssorder_probe{k}(); return v; }}\n'


def cmd_guards(a):
    """The $S counter probe: k guarded function statics (one number each) before the anchor line."""
    stem = os.path.splitext(os.path.basename(a.src))[0]
    work = os.path.join(OUT, stem)
    text = faithful_text(a.src, work)
    for r in a.rename:
        old, new = r.split('=', 1)
        text = re.sub(r'(?<![A-Za-z0-9_$])' + re.escape(old) + r'(?![A-Za-z0-9_$])', new, text)
    back = {r.split('=', 1)[1]: r.split('=', 1)[0] for r in a.rename}
    lines = text.split('\n')
    at = 0
    if a.at:
        pat = re.compile(a.at)
        at = next((i for i, l in enumerate(lines) if pat.search(l)), None)
        if at is None:
            raise SystemExit(f'bssorder: nothing in {a.src}\'s faithful text matches {a.at}')
    pr = pairs(a.exe)
    _, client = object_view(find_entry(stem, a.exe, pr), pr)
    print('client:', show(client_order(client)))
    for k in range(a.max + 1):
        text = '\n'.join(lines[:at] + [''.join(PROBE.format(k=j) for j in range(k))] + lines[at:])
        got = [s for _, s in compile_text(a.src, text, work) if '__bssorder_probe' not in s]
        g = [identifier(s) for s in got if identifier(s).startswith('$S')]
        print(f'  +{k:<3d} {" ".join(g):40s} {"MATCH" if order_matches(keys(got, back), client) else "differ"}')


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--exe', default=EXE)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('client'); p.add_argument('obj'); p.add_argument('--full', action='store_true')
    p.set_defaults(fn=cmd_client)
    p = sub.add_parser('accuracy'); p.add_argument('--lib', action='append'); p.add_argument('--list', action='store_true')
    p.set_defaults(fn=cmd_accuracy)
    p = sub.add_parser('check'); p.add_argument('src'); p.add_argument('--rename', action='append', default=[])
    p.set_defaults(fn=cmd_check)
    p = sub.add_parser('audit'); p.add_argument('--limit', type=int, default=0); p.set_defaults(fn=cmd_audit)
    p = sub.add_parser('false-accept'); p.add_argument('src'); p.add_argument('--trials', type=int, default=20)
    p.add_argument('--seed', type=int, default=1); p.set_defaults(fn=cmd_false_accept)
    p = sub.add_parser('guards'); p.add_argument('src'); p.add_argument('--at')
    p.add_argument('--rename', action='append', default=[])
    p.add_argument('--max', type=int, default=12); p.set_defaults(fn=cmd_guards)
    a = ap.parse_args(argv)
    a.fn(a)


if __name__ == '__main__':
    main()
