"""Builds a symbol map of client.exe from everything proven so far, and a coverage report.

    python symbols.py --objs DIR [--objs DIR...] [--out ../../docs/data]
    python symbols.py --no-objs         regenerate without any object directory (every objmatch and vtable name
                                        is dropped: rarely what you want; plain `symbols.py` refuses)
    python symbols.py --apply-named     only apply symbols_named.json to the existing symbols.json
                                        (no regeneration: a regeneration is not neutral, workflow.md §3.4)

Sources, best first (a name from a better source wins):
  exact     functions proven byte-identical: docs/data/bytematch-*.json (EA copies and the
            Microsoft libraries) plus objmatch over the given object directories
  vtable    client vtables located from the objects' vtables; slots aligned with ours name
            functions that have no bytes of their own to match (e.g. inline virtuals compiled
            into E&B's code), and each vtable itself is named
  named     a name given by hand with its evidence (tools/re/symbols_named.json; `kind` defaults to
            function; `replaces` names the symbol a correction overrides, even an exact or vtable one: a constructor's
            `new` size and vtable store, a caller's assert...); it overrides a wrong strings match
  strings   string-anchored matches (docs/data/funcmatch.json, high/medium confidence)
  thunk     incremental-link thunks named after their target (j_<name>; a deleting destructor's data-referenced
            thunk `j_??_E`, thunk_symbol)

An exact entry lying strictly inside another exact entry of the same symbol (a stale mid-function
match left by a version without E&B's early-out guard) is dropped (D189(1)).

Writes:
  symbols.json        [{address, name, symbol, kind, source[, proof][, length]}]; `proof` (D114(c)) is the
                      non-exact evidence (vtable, strings) an exact name also has
  ghidra_symbols.py   a Ghidra script that labels the program with these names
  coverage.md         how much of .text is identified, by region and source
"""
import argparse
import bisect
import collections
import glob
import json
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from clientimage import ClientImage  # noqa: E402
from objmatch import CoffObject, demangle, match_objects  # noqa: E402
import rttile  # noqa: E402
from vtables import confident, find_in_client, vptr_stored, vtables_in  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
DATA = os.path.normpath(os.path.join(HERE, '..', '..', 'docs', 'data'))
RANK = {'exact': 0, 'vtable': 1, 'named': 2, 'strings': 3, 'thunk': 4}
NAMED = os.path.join(HERE, 'symbols_named.json')
LIB_START = 0x8C1B50


def vptr_stores(img, objs, results):
    """{vtable symbol: {client addresses}} that the exact functions' vptr stores give (a constructor or
    destructor writing `??_7X` at its exact address: the client's own word for where X's table is, D188's
    `vptr`). Objects whose basename two folders share are left out (results name objects by basename)."""
    exact = {}
    for r in results:
        if r['status'] == 'exact':
            exact.setdefault((r['object'], r['symbol']), int(r['addresses'][0], 16))
    names = [os.path.basename(p) for p in objs]
    out = {}
    for p in objs:
        b = os.path.basename(p)
        if names.count(b) != 1:
            continue
        try:
            obj = CoffObject(p)
            funcs = obj.functions()
        except Exception:
            continue
        for name, sec, s, e in funcs:
            a = exact.get((b, name))
            if a is None:
                continue
            for k, n, typ, sym, addend in obj.reloc_targets(sec, s, e - s):
                if n != 4 or typ != 0x06 or sym is None or not sym['name'].startswith('??_7'):
                    continue
                o = img.offset(a + k)
                if o is None:
                    continue
                v = (struct.unpack_from('<I', img.data, o)[0] - struct.unpack('<I', addend)[0]) & 0xFFFFFFFF
                out.setdefault(sym['name'], set()).add(v)
    return out


def thunk_symbol(target_symbol, in_data):
    """The name of a thunk to a function named `target_symbol`: `j_` + the symbol, except a deleting destructor's
    (TN2). VC6 emits the scalar body `??_G` and makes the vector `??_E` a weak external defaulting to it (checked in
    the objects' COFF symbol tables); a vtable references `??_E`, a `delete p` references `??_G`. LINK keys each
    thunk by the name its referrer used, so a thunk whose address sits in the image's data (a vtable slot,
    `in_data`) is `??_E`, the same function's other thunk (reached by calls only) `??_G`
    (docs/binary.md 5.11: 580 of the 598 slots the order checks move onto it)."""
    if in_data and target_symbol.startswith('??_G'):
        return 'j_??_E' + target_symbol[4:]
    return 'j_' + target_symbol


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument('--objs', action='append', default=[], help='object directories (vtables, exact names)')
    ap.add_argument('--out', default=DATA)
    ap.add_argument('--apply-named', action='store_true',
                    help='apply symbols_named.json to the existing symbols.json only (no regeneration)')
    ap.add_argument('--no-objs', action='store_true',
                    help='regenerate with no object directory (drops every name the objects prove)')
    ap.add_argument('--coverage-only', action='store_true',
                    help='rewrite coverage.md from the existing symbols.json (keeps its vtable count); no regeneration')
    a = ap.parse_args(argv)
    if a.coverage_only:
        img = ClientImage()
        starts, thunks = img.function_starts()
        rows = json.load(open(os.path.join(a.out, 'symbols.json')))
        path = os.path.join(a.out, '..', 'coverage.md')
        m = re.search(r'through vtables in this run: (\d+)', open(path, encoding='utf-8').read()) \
            if os.path.exists(path) else None
        write_coverage(img, starts, thunks, rows, path, int(m.group(1)) if m else 0)
        print(f'{os.path.normpath(path)} written')
        return 0
    if not a.objs and not a.apply_named and not a.no_objs:
        ap.error('nothing to do: a regeneration needs every library\'s --objs DIR (without them it rewrites '
                 'symbols.json wholesale, workflow.md 3.4); --apply-named only applies symbols_named.json; '
                 '--no-objs regenerates without objects on purpose')
    if a.no_objs and (a.objs or a.apply_named):
        ap.error('--no-objs goes alone')
    img = ClientImage()
    starts, thunks = img.function_starts()
    t0, t1, _ = img.section('.text')
    syms = {}   # address -> entry
    if a.apply_named:
        for r in json.load(open(os.path.join(a.out, 'symbols.json'))):
            syms[int(r['address'], 16)] = r

    def same(x, y):
        # a vtable's slot 0 is named `??_E` (vector deleting destructor) where VC6 emits `??_G` (scalar)
        # for a class never new[]'d: the same function, so the slot's proof stays with the exact `??_G`
        # (objmatch's self names read either name, D88)
        return x == y or (x[:4] in ('??_E', '??_G') and y[:4] in ('??_E', '??_G') and x[4:] == y[4:])

    def put(addr, symbol, kind, source, length=None):
        if symbol.startswith(('_$E', 'j__$E')):
            return      # D94(b): compiler-generated, numbered per translation unit (P-H7-2)
        e = syms.get(addr)
        if e and RANK[e['source']] <= RANK[source]:
            # D114(c): an exact name keeps the best non-exact proof of the same symbol (a vtable slot, a
            # string) in `proof`, so objmatch's self-name round (D88) still sees that evidence
            if e['source'] == 'exact' and source in ('vtable', 'named', 'strings') and same(e['symbol'], symbol) \
                    and RANK[source] < RANK[e.get('proof', 'thunk')]:
                e['proof'] = source
            return
        new = {'address': f'0x{addr:06X}', 'symbol': symbol, 'name': demangle(symbol) if symbol.startswith(('?', '_')) else symbol,
               'kind': kind, 'source': source}
        if e and source == 'exact' and same(e['symbol'], symbol) and e['source'] in ('vtable', 'named', 'strings'):
            new['proof'] = e['source']
        syms[addr] = new
        if length:
            syms[addr]['length'] = length

    objs_exact = {}     # address -> symbols our objects match exactly there (step 1 fills it; empty for --apply-named)

    def put_named():
        rows = json.load(open(NAMED))
        final = {int(m['address'], 16): m['symbol'] for m in rows}   # an address's last row is its name
        settled = {x for x, s in final.items() if a.apply_named and x in syms and syms[x]['symbol'] == s}
        for m in rows:
            addr = int(m['address'], 16)
            if addr in settled:
                continue    # replaying its older rows would demote an exact entry to named
            e = syms.get(addr)
            if a.apply_named and e and e['source'] in ('strings', 'thunk', 'named'):
                del syms[addr]      # a hand-given name replaces a weaker one in place
            elif e and e['symbol'] == m.get('replaces'):
                del syms[addr]      # a correction of a stronger proof's name, stated with the name it replaces
            # our objects prove the corrected name exact here (a bytematch report's collision named the address
            # first, cg-shd 2026-12-12: 0xA0B9B0): the name keeps its exact source. Only where the row's
            # `replaces` deleted the entry: an exact entry still in place takes the row as its `proof` (D114(c))
            if addr not in syms and m['symbol'] in objs_exact.get(addr, ()):
                put(addr, m['symbol'], m.get('kind', 'function'), 'exact')
                if addr in syms:
                    syms[addr]['proof'] = 'named'
            else:
                put(addr, m['symbol'], m.get('kind', 'function'), 'named')

    def put_thunks():
        in_data = img.data_refs(thunks)
        for th, target in thunks.items():
            if target in syms and syms[target]['kind'] == 'function':
                e = syms.get(th)
                name = thunk_symbol(syms[target]['symbol'], th in in_data)
                if a.apply_named and e and e['source'] == 'thunk' and e['symbol'] != name:
                    del syms[th]    # the target was renamed
                put(th, name, 'thunk', 'thunk')

    if a.apply_named:
        put_named()
        put_thunks()
        finish(a, img, starts, thunks, syms, 0)
        return

    # 1. exact: report JSONs
    for f in sorted(glob.glob(os.path.join(DATA, 'bytematch-*.json'))):
        for addr, v in json.load(open(f)).items():
            e = next(iter(v.values()))
            put(int(addr, 16), e.get('symbol') or e['function'], 'function', 'exact', e.get('length'))
    # ... and the given objects (the repository's own compiled libraries)
    objs = [p for d in a.objs for p in sorted(glob.glob(os.path.join(d, '*.obj')))]
    known = {}
    results = match_objects(img, objs) if objs else []
    tables = {}
    for p in objs:
        try:
            for vt, slots in vtables_in(CoffObject(p)).items():
                if len(slots) > len(tables.get(vt, [])):
                    tables[vt] = slots
        except Exception:
            continue
    rejected = slot_count_rejects(img, thunks, results, tables)
    for addr, sym, n, got in rejected:
        print(f'rejected 0x{addr:06X} {sym}: our vtable has {n} slots, the client\'s with it in slot 0 {got} (SY1)')
    rejected = {(addr, sym) for addr, sym, _, _ in rejected}
    at = {}
    exact_at = set()   # every exact address, `_$E` initialisers too (put skips their names)
    for r in results:
        if r['status'] == 'exact':
            addr = int(r['addresses'][0], 16)
            if (addr, r['symbol']) in rejected:
                continue
            exact_at.add(addr)
            at.setdefault(addr, set()).add(r['symbol'])
            objs_exact.setdefault(addr, set()).add(r['symbol'])
            put(addr, r['symbol'], 'function', 'exact', r['length'])
            known.setdefault(r['symbol'], addr)
    for addr, e in syms.items():
        known.setdefault(e['symbol'], addr)

    # 2. vtables
    rdata = img.section('.rdata')
    vt_named = 0
    stores = vptr_stores(img, objs, results)
    for vt, slots in tables.items():
        base, score, score_own, rarest = find_in_client(img, slots, known, rdata, vt[4:].split('@@')[0])
        # an exact function's vptr store places the table outright (D188's `vptr`); the slot alignment can
        # prefer another class's table with the same inherited slots (StarmapPipSupportClass's RefCountClass
        # table is 0xB06D60, where its exact constructor stores it, not 0xAE8754 with no slot of its own;
        # DeltaTemplate<Vector3>'s is 0xB00A00, not 0xB016DC)
        st = stores.get(vt, set())
        if len(st) == 1:
            base = next(iter(st))
        elif st and base not in st:
            continue
        elif not base or score < 2 or not confident(score_own, rarest):
            continue
        stored = vptr_stored(img, [base + 4 * k for k in range(-4, 5)])
        if stored and base not in stored:
            continue        # slots were inserted/removed before the anchors: don't trust the alignment
        put(base, vt, 'vtable', 'vtable')
        client = []
        for i in range(len(slots)):
            o = img.offset(base + 4 * i)
            v = struct.unpack_from('<I', img.data, o)[0]
            if not (t0 <= v < t1):
                break
            client.append(v)
        if len(client) != len(slots):
            continue        # different length: alignment not safe slot by slot
        # all anchored slots must agree before naming the others
        if any(known.get(s) not in (None, thunks.get(c, c)) and known.get(s) != c for s, c in zip(slots, client)):
            continue
        for s, c in zip(slots, client):
            target = thunks.get(c, c)
            if s != 'purecall' and not s.startswith('__purecall'):
                if target not in syms:
                    vt_named += 1
                put(target, s, 'function', 'vtable')

    # D88's self name assumes one address per symbol: a symbol exact at several addresses (a class two
    # files define, aux_roots' DeltaContainer 0x7058C0 and 0x4A3CD0; template callbacks whose bytes
    # are alike) gives no self name, so a vtable slot's proof on one copy is not kept
    where = {}
    for addr, e in syms.items():
        if e['kind'] == 'function':
            where.setdefault(e['symbol'], []).append(addr)
    for sym, addrs in where.items():
        if len(addrs) > 1:
            for addr in addrs:
                syms[addr].pop('proof', None)
    # ... nor does an address the objects credit to several symbols (D193's linker-folded COMDATs: radar's and
    # ui_scan's Event_Type callbacks are one function 0x6101C0): the one name kept there is not the others' denial
    for addr, names in at.items():
        if len(names) > 1 and addr in syms:
            syms[addr].pop('proof', None)

    # 3. named by hand, with evidence
    put_named()

    # 4. string-anchored
    try:
        for m in json.load(open(os.path.join(DATA, 'funcmatch.json'))):
            if m['confidence'] in ('high', 'medium') and int(m['client'], 16) not in exact_at:
                # an address the objects match exactly is theirs even when put() skips the name (`_$E`:
                # 0xA049C0 is definitionmgr's initialiser, not DefinitionMgrClass::Name; D242)
                put(int(m['client'], 16), m['function'], 'function', 'strings')
    except OSError:
        pass

    # 5. thunks
    put_thunks()
    finish(a, img, starts, thunks, syms, vt_named)


def slot_count_rejects(img, thunks, results, tables):
    """SY1 (D173's lead): [(address, symbol, our slot counts, the client's)] of the exact `??_G` / `??_E` names
    whose address is slot 0 of client vtables all shorter than every `??_7` of the class
    (aux_roots' `??_G KVAccessorClass<UnknownB016DCType>` 0x723AB0: slot 0 of 0xB02C84, 2 slots, where our
    table has 4; its body is 0x4B2AA0). A name with no client vtable at its address, or no table of ours, stays."""
    from objmatch import _client_vtable_slots
    vt = _client_vtable_slots(img, thunks)
    own = {}
    for t, slots in tables.items():
        if '@@6B' in t:
            own.setdefault(t[4:t.index('@@6B') + 2], set()).add(len(slots))
    out = []
    for r in results:
        sym = r['symbol']
        if r['status'] != 'exact' or not sym.startswith(('??_G', '??_E')):
            continue
        cls = next((c for c in own if sym[4:].startswith(c)), None)
        if cls is None:
            continue
        addr = int(r['addresses'][0], 16)
        got = {vt['len'][V] for V, off in vt['at'].get(addr, ()) if off == 0}
        # the client's length runs to the next stored table, so it can only overcount (an unstored table, data
        # after it): a client table shorter than every table of ours is the one safe disagreement
        if got and max(got) < min(own[cls]):
            out.append((addr, sym, sorted(own[cls]), sorted(got)))
    return out


def drop_nested(syms):
    """D189(1): an exact entry strictly inside another exact entry of the same symbol is a stale
    mid-function match (a version without E&B's early-out guard: WW3D::Render 0x917C5C inside
    0x917C50); it goes. Returns the dropped [(address, outer address, name)]."""
    by = {}
    for addr, e in syms.items():
        if e['source'] == 'exact' and e['kind'] == 'function':
            by.setdefault(e['symbol'], []).append(addr)
    out = []
    for sym, addrs in by.items():
        for outer in addrs:
            n = syms[outer].get('length') or 0
            for inner in addrs:
                if outer < inner < outer + n and inner in syms:
                    out.append((inner, outer, syms[inner]['name']))
    for inner, _, _ in out:
        syms.pop(inner, None)
    return out


def finish(a, img, starts, thunks, syms, vt_named):
    for inner, outer, name in drop_nested(syms):
        print(f'dropped 0x{inner:06X} {name}: inside its exact 0x{outer:06X} (D189(1))')
    rows = [syms[k] for k in sorted(syms)]
    os.makedirs(a.out, exist_ok=True)
    # one entry per line, compact separators (a diff shows one changed symbol per line; 2026-11-03)
    with open(os.path.join(a.out, 'symbols.json'), 'w', newline='\n') as f:
        f.write('[\n' + ',\n'.join(json.dumps(r, separators=(',', ':')) for r in rows) + '\n]\n')
    write_ghidra(rows, os.path.join(a.out, 'ghidra_symbols.py'))
    if not a.apply_named:   # its vtable count belongs to the last regeneration
        write_coverage(img, starts, thunks, rows, os.path.join(a.out, '..', 'coverage.md'), vt_named)
    by = {}
    for r in rows:
        by[(r['kind'], r['source'])] = by.get((r['kind'], r['source']), 0) + 1
    print(f'{len(rows)} symbols; ' + ', '.join(f'{k[0]}/{k[1]}={v}' for k, v in sorted(by.items())))


def write_ghidra(rows, path):
    with open(path, 'w', newline='\n', encoding='utf-8') as f:
        f.write('# Ghidra script (Jython): labels client.exe with the names in symbols.json.\n'
                '# Generated by tools/re/symbols.py. Run it from the Script Manager on client.exe\n'
                '# (SHA-256 249f8524...51c4).\n'
                '# @category EnB\n'
                'from ghidra.program.model.symbol import SourceType\n'
                'SYMBOLS = [\n')
        for r in rows:
            name = r['name'].replace('::', '__').replace('~', 'dtor_').replace(' ', '_')
            name = ''.join(c if (c.isalnum() or c == '_') else '_' for c in name)[:200]
            f.write(f"    (0x{int(r['address'], 16):08X}, {name!r}, {r['kind']!r}),\n")
        f.write(']\n'
                'st = currentProgram.getSymbolTable()\n'
                'for addr, name, kind in SYMBOLS:\n'
                '    a = toAddr(addr)\n'
                '    if kind in ("function", "thunk") and getFunctionAt(a) is None:\n'
                '        createFunction(a, None)\n'
                '    st.createLabel(a, name, SourceType.IMPORTED)\n'
                'print("labelled %d addresses" % len(SYMBOLS))\n')


def write_coverage(img, starts, thunks, rows, path, vt_named):
    t0, t1, _ = img.section('.text')
    func_rows = [r for r in rows if r['kind'] == 'function']
    named = {int(r['address'], 16): r for r in func_rows}

    fills = img.fill_runs()
    eh_lo, eh_hi, eh_owner = img.eh_stub_area()
    bounds = sorted(set(starts) | {lo for lo, _ in fills})

    def flen(a):
        k = bisect.bisect_right(bounds, a)
        return min((bounds[k] if k < len(bounds) else t1) - a, 0x4000)

    regions = {'app (E&B, 0x401000-0x8C1B50)': (t0, LIB_START), 'libraries (0x8C1B50-end)': (LIB_START, t1)}
    lines = ['# client.exe coverage (generated by tools/re/symbols.py)', '',
             'Functions named so far, by region and by the kind of evidence. "Exact" means proven byte '
             'for byte; "vtable" named through an aligned vtable; "strings" matched by shared strings '
             '(lower confidence; the column includes the few names given by hand with evidence, '
             'tools/re/symbols_named.json). Thunks (the incremental-link table) are not counted as functions.', '',
             '| Region | Functions found | Named | Exact | vtable | strings | Named bytes (approx.) |',
             '|---|---|---|---|---|---|---|']
    thunk_set = set(thunks)
    for label, (lo, hi) in regions.items():
        fs = [s for s in starts if lo <= s < hi and s not in thunk_set and not eh_lo <= s < eh_hi]
        nm = [named[s] for s in fs if s in named]
        cnt = {k: sum(1 for r in nm if r['source'] == k) for k in ('exact', 'vtable', 'strings', 'named')}
        cnt['strings'] += cnt['named']
        nbytes = sum(r.get('length') or flen(int(r['address'], 16)) for r in nm)
        lines.append(f"| {label} | {len(fs)} | {len(nm)} | {cnt['exact']} | {cnt['vtable']} | {cnt['strings']} | {nbytes // 1024} KB |")
    lines += ['', f'Functions first named through vtables in this run: {vt_named}.', '']
    # the /GX stub area and the int3 fill: compiler / linker output, counted apart (2026-11-11)
    eh_starts = [s for s in starts if eh_lo <= s < eh_hi]
    lib_fill = [(lo, hi) for lo, hi in fills if lo >= LIB_START]
    owners = collections.Counter()
    owner_funcs = collections.defaultdict(set)
    for site in eh_owner.values():
        if site is None:
            owners['none'] += 1
            continue
        f = starts[bisect.bisect_right(starts, site) - 1]
        reg = 'app' if site < LIB_START else 'libraries'
        owners[reg] += 1
        owner_funcs[reg].add(f)
    lines += ['| Compiler / linker output in the library region | Starts | Bytes |', '|---|---|---|',
              f'| /GX stubs 0x{eh_lo:X}-0x{eh_hi:X} (unwind funclets, frame-handler thunks) | {len(eh_starts)} '
              f'| {(eh_hi - eh_lo) // 1024} KB |',
              f'| int3 fill ({", ".join(f"0x{lo:X}-0x{hi:X}" for lo, hi in lib_fill)}) | 0 '
              f'| {sum(hi - lo for lo, hi in lib_fill) // 1024} KB |', '',
              f'The /GX stub area holds {len(eh_owner)} frame-handler thunks; the function that installs each '
              f'(`push offset thunk`, or `mov eax` before `__EH_prolog`) owns its frame: '
              f'{owners["app"]} thunks of {len(owner_funcs["app"])} application functions, '
              f'{owners["libraries"]} of {len(owner_funcs["libraries"])} library functions, {owners["none"]} with no '
              'installer found. Neither the stubs nor the fill are functions to name; they are not in the '
              'table above (docs/library-matching.md §3.7).', '']
    rt = rttile.counts(os.path.join(os.path.dirname(path), 'data', rttile.NAME), set(named))
    if rt is not None:
        lines += ['| Runtime libraries (open entries of 0x8E3600-0x909300 and 0xA17E50-0xA420AC) | Open entries | '
                  'Explained by the .lib | Bytes | Explained bytes |', '|---|---|---|---|---|']
        for lib, (n, ex, nb, eb) in sorted(rt.items()):
            lines.append(f'| {lib} | {n} | {ex} | {nb} | {eb} |')
        tot = [sum(r[i] for r in rt.values()) for i in range(4)]
        lines += [f'| **all** | {tot[0]} | {tot[1]} | {tot[2]} | {tot[3]} |', '',
                  '"Explained by the .lib": the entry is tiled end to end by functions of the library objects '
                  '(d3dx8, libcpmt, libcmt, comsupp; tools/re/rttile.py, docs/data/rtlib-tiling.json). They are '
                  'Microsoft code, not the tree\'s: unproven by name only because the pieces are short, repeated '
                  'or not at a verified start (docs/library-matching.md §3.7).', '']
    open(path, 'w', newline='\n', encoding='utf-8').write('\n'.join(lines) + '\n')


if __name__ == '__main__':
    main()
