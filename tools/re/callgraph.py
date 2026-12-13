#!/usr/bin/env python3
"""The call-graph diff: every caller -> callee edge of client.exe against our objects' (CG, 2026-12-12).

    python tools/re/callgraph.py [--objs DIR ...] [--out DIR] [--no-cache] [--top N] [--exact]

Client side: uncalled.py's decode (cached in the main tree's .work/uncalled/decode.pickle): every call / jmp / jcc
rel32 of a function to another function's start (through the incremental-link thunks) is a `rel` edge, every
.reloc HIGHLOW site inside a function holding another function's start (or its thunk) an `abs` edge (push offset,
a function pointer stored). Our side: the COFF relocations of the code sections of build/<lib>/obj (REL32 = `rel`,
DIR32 = `abs`) from a function to a function symbol, each attributed to the function symbol defined at or before
it in its section (EH funclets and local labels skipped). An inline function COMDAT-defined in many objects counts
once (its first object).

Names: a caller is placed by docs/data/symbols.json (a decorated name at one address). A callee is placed by
symbols.json, else by its positions: an exact caller's relocated field is the client's at the same offset, so the
client's target there is the callee's address (per object for statics, by majority otherwise).

Exact callers are not diffed by default (objmatch compared their bytes, relocaudit / behaudit their targets);
`--exact` diffs them too. For every not-exact caller both sides know, the edge multisets are compared; each
difference is a row with a class:
  missing     the client makes the call, we do not (we inline the callee's body or write it out, or call another)
  extra       we make the call, the client does not (the client inlines it, or calls another)
  fold        a missing / extra pair in one caller whose callees have the same masked body (identical-COMDAT
              folding: the client calls a byte-identical copy; benign)
  unplaced    a missing edge paired with our call of a symbol nothing places (our callee may be that client
              function under another name)
  extra-unplaced  our call of a symbol nothing places, with no missing edge left to pair it with
Callers are ranked by the number of differing calls.

Writes OUT/edges.tsv (every differing edge), OUT/callers.tsv (one row per caller with a difference), OUT/callees.tsv
(per callee: client calls against ours, summed over the diffed callers) and OUT/summary.txt; prints the summary.
OUT defaults to .work/callgraph. Run on a fresh build (build.py build, or --incremental): a stale object reports its
old form.
"""
import argparse
import collections
import glob
import json
import os
import struct
import sys
import types

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)

import uncalled as U  # noqa: E402

LIBS = ('app', 'wlib', 'wnet', 'ww3d2', 'wwaudio', 'wwdebug', 'wwlib', 'wwmath', 'wwsaveload', 'wwshade')
SKIP_PREFIX = ('__unwindfunclet$', '__ehhandler$', '$L', '__tryend$', '__catch$')
FUNCLET, EHHANDLER = '__unwindfunclet$', '__ehhandler$'
IMAGE_REL_I386_DIR32 = 0x06
IMAGE_REL_I386_REL32 = 0x14


# ---------------------------------------------------------------------------------------------- our objects
def coff_edges(path, names=None):
    """[(caller symbol, callee symbol, kind, offset in the caller)] of one object's code sections."""
    with open(path, 'rb') as f:
        d = f.read()
    if len(d) < 20:
        return []
    _, nsec, _, symoff, nsym, opt = struct.unpack_from('<HHIIIH', d, 0)
    strtab = symoff + nsym * 18
    syms, defs, i = {}, collections.defaultdict(list), 0
    while i < nsym:
        raw, value, sec, typ, cls, naux = struct.unpack_from('<8sIhHBB', d, symoff + i * 18)
        if raw[:4] == b'\0\0\0\0':
            o = strtab + struct.unpack_from('<I', raw, 4)[0]
            name = d[o:d.index(b'\0', o)].decode('latin-1')
        else:
            name = raw.rstrip(b'\0').decode('latin-1')
        isfunc = (typ & 0xF0) == 0x20
        syms[i] = (name, isfunc)
        if sec > 0 and isfunc:
            if not name.startswith(SKIP_PREFIX):
                defs[sec].append((value, name))
            elif name.startswith(FUNCLET):
                defs[sec].append((value, name[len(FUNCLET):].rsplit('$', 1)[0]))   # its parent's
            elif name.startswith(EHHANDLER):
                defs[sec].append((value, name[len(EHHANDLER):]))
        i += 1 + naux
    for v in defs.values():
        v.sort()
    if names is not None:
        names.update(nm for k, v in defs.items() for _, nm in v)
    out = []
    for k in range(nsec):
        h = 20 + opt + 40 * k
        if not struct.unpack_from('<I', d, h + 36)[0] & 0x20:
            continue
        own = defs.get(k + 1)
        if not own:
            continue
        nrel_off = struct.unpack_from('<I', d, h + 24)[0]
        nrel = struct.unpack_from('<H', d, h + 32)[0]
        for j in range(nrel):
            off, si, typ = struct.unpack_from('<IIH', d, nrel_off + 10 * j)
            if typ not in (IMAGE_REL_I386_DIR32, IMAGE_REL_I386_REL32):
                continue
            n, isfunc = syms.get(si, (None, False))
            if not n or not (isfunc or n.startswith(EHHANDLER)) or n.startswith(('$L', '__tryend$', '__catch$', '__imp_')):
                continue
            caller, cv = None, 0
            for v, nm in own:
                if v <= off:
                    caller, cv = nm, v
                else:
                    break
            if caller is None or caller == n:
                continue
            out.append((caller, n, 'rel' if typ == IMAGE_REL_I386_REL32 else 'abs', off - cv))
    return out


def our_graph(objdirs):
    """{caller symbol: [(object, Counter((callee, kind)), [(callee, kind, offset)])]}: every object's copy (an inline
    function's COMDAT differs by object when its callees inline in one and not another; the best match is taken)."""
    graph = {}
    for od in objdirs:
        for p in sorted(glob.glob(os.path.join(od, '*.obj'))):
            try:
                defined = set()
                edges = coff_edges(p, defined)
            except (struct.error, ValueError):
                continue
            obj = os.path.relpath(p, os.path.join(ROOT, 'build'))
            local = collections.defaultdict(collections.Counter)
            sites = collections.defaultdict(list)
            for c, n, kind, off in edges:
                local[c][(n, kind)] += 1
                sites[c].append((n, kind, off))
            for c in defined | set(local):      # a copy with no edges competes too (it inlines every callee)
                graph.setdefault(c, []).append((obj, local.get(c, collections.Counter()), sites.get(c, [])))
    return graph


# ---------------------------------------------------------------------------------------------- the client
def ehstub(img, va):
    """An __ehhandler stub (`mov eax, offset funcinfo; jmp ___CxxFrameHandler`): our objects reference it through a
    local label ($L), so neither side counts it."""
    try:
        o = img.offset(va)
        return o is not None and img.data[o] == 0xB8 and img.data[o + 5] == 0xE9
    except Exception:
        return False


def client_graph(img, starts, thunks, dec):
    """{caller start: Counter((callee, kind))}: a branch or .reloc value leaving the caller's own range (to the
    next start) for .text; a target that is no verified start (an atexit helper, a jump into a function) is kept
    as the address."""
    import bisect
    tt = set(thunks)
    fstarts = sorted(s for s in starts if s not in tt)
    fset = set(fstarts)
    g = collections.defaultdict(collections.Counter)
    text_s, text_e, _ = img.section('.text')
    nxt = {s: (fstarts[i + 1] if i + 1 < len(fstarts) else text_e) for i, s in enumerate(fstarts)}
    relocs = [r for r in U.reloc_sites(img) if text_s <= r < text_e]
    in_dword = {r + k for r in relocs for k in range(4)}
    reloc_set = set(relocs)
    for s, d in dec.items():
        e = nxt.get(s, s)
        if d.get('last'):
            e = min(e, d['last'][1])    # the body ends at its int3 padding: an atexit helper after it has no start
        for site, tgt, m in d['branches']:
            if site >= e:
                continue            # past the body, or past a start the cached sweep did not know
            if site in in_dword:
                continue            # a "branch" decoded inside a switch's jump table (a .reloc dword)
            t = thunks.get(tgt, tgt)
            if text_s <= t < text_e and not s <= t < e:
                g[s][(t, 'rel')] += 1
    for site in relocs:
        i = bisect.bisect_right(fstarts, site) - 1
        if i < 0:
            continue
        s = fstarts[i]
        try:
            v = img.u32(site)
        except Exception:
            continue
        t = thunks.get(v, v)
        if t in reloc_set or (t not in fset and any(t - k in reloc_set for k in range(0, 36, 4))):
            continue                # a switch's jump table (or the byte index table after one): data, not code
        if text_s <= t < text_e and not s <= t < nxt[s] and not ehstub(img, t):
            g[s][(t, 'abs')] += 1
    return g, nxt


# ---------------------------------------------------------------------------------------------- main
def run(args):
    os.makedirs(args.out, exist_ok=True)
    ns = types.SimpleNamespace(no_cache=args.no_cache)
    img, starts, thunks, dec = U.load(ns, os.path.join(U.main_tree(), '.work', 'uncalled'))

    objdirs = args.objs or [os.path.join(ROOT, 'build', lib, 'obj') for lib in LIBS]
    objdirs = [o for o in objdirs if os.path.isdir(o)]
    og = our_graph(objdirs)
    addrs = collections.defaultdict(set)
    info = {}
    for path in (args.symbols or []) + [os.path.join(ROOT, 'docs', 'data', 'symbols.json')]:
        with open(path, encoding='utf-8') as f:
            syms = json.load(f)
        for x in syms:
            if x.get('kind') != 'function':
                continue
            a = int(x['address'], 16)
            if a in info:
                continue            # an earlier map's name for the address wins
            addrs[x['symbol']].add(a)
            info[a] = (x.get('name') or x['symbol'], 'exact' if x.get('source') == 'exact' else 'not-exact')
    addr_of = {s: next(iter(v)) for s, v in addrs.items() if len(v) == 1}
    # a name spelling its address (Unknown_5A0D00) places itself when no map places it
    import re
    spelled = re.compile(r'Unknown_([0-9A-F]{6})@')
    named_here = set(addr_of)
    for name in set(og) | {n for copies in og.values() for _, cnt, _ in copies for n, _ in cnt}:
        m = spelled.search(name)
        if m and name not in named_here:
            a = int(m.group(1), 16)
            if a in info or a in set(starts):
                addr_of.setdefault(name, a)
                info.setdefault(a, (name, 'not-exact'))


    # a placed caller no verified start covers (library code symbols.json places): decoded here, to the next start
    tt = set(thunks)
    extra = sorted(a for a in info if a not in dec and a not in tt)
    if extra:
        allst = sorted(set(starts) | set(extra))
        pos = {a: i for i, a in enumerate(allst)}
        sub = U.decode(img, sorted(set(extra) | {allst[pos[a] + 1] for a in extra if pos[a] + 1 < len(allst)}), thunks)
        for a in extra:
            if a in sub:
                dec[a] = sub[a]
        starts = allst
    cg, nxt = client_graph(img, starts, thunks, dec)
    paired, unplaced_callers = {}, 0
    for c, copies in og.items():
        a = addr_of.get(c)
        if a is None:
            unplaced_callers += 1
            continue
        if a not in paired:
            paired[a] = (c, copies)

    # positions: an exact caller's relocated field is the client's at the same offset
    learned_obj = collections.defaultdict(collections.Counter)
    learned = collections.defaultdict(collections.Counter)
    for a, (csym, copies) in paired.items():
        if info.get(a, ('', ''))[1] != 'exact':
            continue
        for obj, cnt, sites in copies:      # several copies: each object's statics; externals from one copy only
            for n, kind, off in sites:
                site = a + off
                try:
                    v = img.u32(site)
                except Exception:
                    continue
                t = (site + 4 + v) & 0xFFFFFFFF if kind == 'rel' else v
                t = thunks.get(t, t)
                learned_obj[(obj, n)][t] += 1
                if len(copies) == 1:
                    learned[n][t] += 1

    def resolve(n, obj):
        t = addr_of.get(n)
        if t is not None:
            return t
        c = learned_obj.get((obj, n))
        if c:
            return c.most_common(1)[0][0]
        c = learned.get(n)
        if c:
            t, k = c.most_common(1)[0]
            if k * 2 > sum(c.values()):
                return t
        return None
    mismatch = sum(1 for n, c in learned.items() if n in addr_of and c.most_common(1)[0][0] != addr_of[n])

    # placements: a function we define that no map places, whose exact callers' positions name one client address
    # (a lead for the ledger / symbols_named.json; `contested` when the votes disagree)
    defined = {c: copies[0][0] for c, copies in og.items()}
    nplace = 0
    with open(os.path.join(args.out, 'placements.tsv'), 'w', encoding='utf-8', newline='') as f:
        f.write('symbol\tobject\taddress\tvotes\tof\tverdict\tclient_name\n')
        for n in sorted(set(learned) & set(defined)):
            if n in addr_of or n.startswith(('_$E', '??_C', '__')):
                continue
            c = learned[n]
            t, k = c.most_common(1)[0]
            tot = sum(c.values())
            verdict = 'placed' if k == tot else 'contested'
            nplace += verdict == 'placed'
            f.write('%s\t%s\t0x%X\t%d\t%d\t%s\t%s\n' % (n, defined[n], t, k, tot, verdict,
                                                          info.get(t, ('', ''))[0]))

    tokens = {s: tuple(d['tokens']) for s, d in dec.items()}
    edges, callers, callee_tot = [], [], collections.defaultdict(lambda: [0, 0])
    totals = collections.Counter()
    for a, (csym, copies) in sorted(paired.items()):
        if info.get(a, ('', ''))[1] == 'exact' and not args.exact:
            totals['callers-exact-skipped'] += 1
            continue
        theirs = cg.get(a, collections.Counter())
        best = None
        for obj, cnt, _ in copies:
            ours, unres = collections.Counter(), collections.Counter()
            for (n, kind), k in cnt.items():
                t = resolve(n, obj)
                if t is None:
                    unres[(n, kind)] += k
                elif not a <= t < nxt.get(a, a):       # inside the caller's client range: not an edge there either
                    ours[(t, kind)] += k
            score = sum(((ours - theirs) + (theirs - ours)).values()) + sum(unres.values())
            if best is None or score < best[0]:
                best = (score, obj, cnt, ours, unres)
        _, obj, cnt, ours, unres = best
        for key in set(ours) | set(theirs):
            ent = callee_tot[key[0]]
            ent[0] += theirs.get(key, 0)
            ent[1] += ours.get(key, 0)
        miss = {k: theirs[k] - ours.get(k, 0) for k in theirs if theirs[k] > ours.get(k, 0)}
        extra = {k: ours[k] - theirs.get(k, 0) for k in ours if ours[k] > theirs.get(k, 0)}
        rows = []
        for mk in list(miss):
            for ek in list(extra):
                if mk[1] == ek[1] and miss.get(mk) and extra.get(ek) and tokens.get(mk[0]) \
                        and tokens.get(mk[0]) == tokens.get(ek[0]):
                    k = min(miss[mk], extra[ek])
                    rows.append(('fold', mk[0], mk[1], k, 0, '0x%X' % ek[0]))
                    rows.append(('fold', ek[0], ek[1], 0, k, '0x%X' % mk[0]))
                    miss[mk] -= k
                    extra[ek] -= k
        for uk in list(unres):
            for mk in list(miss):
                if mk[1] == uk[1] and miss.get(mk) and unres.get(uk):
                    k = min(miss[mk], unres[uk])
                    rows.append(('unplaced', mk[0], mk[1], k, 0, uk[0]))
                    miss[mk] -= k
                    unres[uk] -= k
                    break
        for k, v in miss.items():
            if v:
                rows.append(('missing', k[0], k[1], v, 0, ''))
        for k, v in extra.items():
            if v:
                rows.append(('extra', k[0], k[1], 0, v, ''))
        for k, v in unres.items():
            if v:
                rows.append(('extra-unplaced', 0, k[1], 0, v, k[0]))
        totals['callers'] += 1
        totals['client-edges'] += sum(theirs.values())
        totals['our-edges'] += sum(cnt.values())
        if not rows:
            totals['callers-equal'] += 1
            continue
        nm, st = info.get(a, (csym, '?'))
        real = [r for r in rows if r[0] != 'fold']
        totals['callers-differ' if real else 'callers-fold-only'] += 1
        for r in rows:
            totals['rows-' + r[0]] += 1
            cn = info.get(r[1], ('', ''))[0] if r[1] else r[5]
            edges.append(('0x%X' % a, st, obj, nm, r[0], r[2], '0x%X' % r[1] if r[1] else '', cn, r[3], r[4],
                          r[5] if r[0] in ('fold', 'unplaced') else ''))
        if real:
            callers.append(('0x%X' % a, st, obj, nm, sum(r[3] for r in real), sum(r[4] for r in real),
                            ' | '.join('%s %s x%d' % (r[0], info.get(r[1], ('', ''))[0] if r[1] else r[5],
                                                     r[3] or r[4]) for r in real)[:600]))
    callers.sort(key=lambda r: -(r[4] + r[5]))

    with open(os.path.join(args.out, 'edges.tsv'), 'w', encoding='utf-8', newline='') as f:
        f.write('caller\tstatus\tobject\tcaller_name\tclass\tkind\tcallee\tcallee_name\tclient\tours\tpaired_with\n')
        for r in edges:
            f.write('\t'.join(str(x) for x in r) + '\n')
    with open(os.path.join(args.out, 'callers.tsv'), 'w', encoding='utf-8', newline='') as f:
        f.write('caller\tstatus\tobject\tcaller_name\tclient_only\tours_only\tdiffs\n')
        for r in callers:
            f.write('\t'.join(str(x) for x in r) + '\n')
    with open(os.path.join(args.out, 'callees.tsv'), 'w', encoding='utf-8', newline='') as f:
        f.write('callee\tstatus\tname\tclient_calls\tour_calls\tdelta\n')
        rows = []
        for t, (ct, co) in callee_tot.items():
            if ct != co:
                nm, st = info.get(t, ('', 'unnamed'))
                rows.append((ct - co, '0x%X' % t, st, nm, ct, co))
        rows.sort(key=lambda r: -abs(r[0]))
        for d_, t, st, nm, ct, co in rows:
            f.write('%s\t%s\t%s\t%d\t%d\t%+d\n' % (t, st, nm, ct, co, d_))

    lines = [
        'objects: %s' % ' '.join(os.path.relpath(o, ROOT) for o in objdirs),
        'our callers %d (not placed by symbols.json %d), paired with a client start %d; client callers with edges %d'
        % (len(og), unplaced_callers, len(paired), len(cg)),
        'exact callers skipped %d (objmatch / relocaudit / behaudit compare them); callee symbols learned from exact '
        'positions %d (differing from symbols.json %d)' % (totals['callers-exact-skipped'], len(learned), mismatch),
        'diffed callers %d: equal %d, fold only %d, differing %d; edges client %d, ours %d' % (
            totals['callers'], totals['callers-equal'], totals['callers-fold-only'], totals['callers-differ'],
            totals['client-edges'], totals['our-edges']),
        'placement leads (unplaced functions we define, placed by exact callers\' positions): %d' % nplace,
        'rows: ' + ', '.join('%s %d' % (k[5:], v) for k, v in sorted(totals.items()) if k.startswith('rows-')),
        'written: %s/{edges,callers,callees}.tsv' % os.path.relpath(args.out, ROOT),
    ]
    with open(os.path.join(args.out, 'summary.txt'), 'w', encoding='utf-8') as f:
        f.write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
    for r in callers[:args.top]:
        print('%s %-9s %-34s %-50s -%d +%d' % (r[0], r[1], r[2][-34:], r[3][:50], r[4], r[5]))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--objs', nargs='*')
    ap.add_argument('--out', default=os.path.join(ROOT, '.work', 'callgraph'))
    ap.add_argument('--no-cache', action='store_true')
    ap.add_argument('--top', type=int, default=20)
    ap.add_argument('--exact', action='store_true', help='diff exact callers too')
    ap.add_argument('--symbols', action='append', help='a fresher symbols.json, read before docs/data/symbols.json '
                    '(symbols.py --objs ... --out DIR, then --apply-named); repeatable')
    run(ap.parse_args(argv))


if __name__ == '__main__':
    main()
