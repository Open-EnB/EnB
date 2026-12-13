#!/usr/bin/env python3
"""The app region's unequal .text bytes by what the differing operand points at (image builder IM3, run 2026-12-13).

Every function body of the app region (0x429630-0x980000) is exact or the same size, so most of its unequal bytes
are operands whose target moved: an absolute address (a fixup of the client's .reloc) into .data, .bss, .rdata or
.text (jump tables, vtables, function pointers), or a rel32 branch into the thunk table, the app region or the
library region. Each unequal byte gets one class:

  abs <section>    inside a 4-byte fixup of the client's .reloc (target = the client's dword; .bss is .data past
                   its file-backed bytes); `level` = our dword - the client's
  rel32 <region>   inside the rel32 of a call / jmp / jcc decoded from the containing function's start
  moved            any byte in a client function whose bytes our map gives to another function, or to the same one at
                   another start, when one of the two sits at another address on the other side: the function is
                   emitted elsewhere in its object (any class: its operands move with it). A function one side lacks
                   (no client symbol at its start) stays `code`
  code             a client fixup our image lacks, or any other byte of a decoded instruction (an immediate, a displacement, an opcode: a body that is
                   not exact, or a fixup we lack)
  fill             outside every decoded instruction (alignment fill, data in code without a fixup)

Commands:
  classify [--out TSV]     the table: class, bytes, sites, the levels that cover most bytes
  objects [--top N]        the objects by moved bytes, each with its functions out of the client's order (the
                           complement of the longest run in the client's order; our map's publics)
  levels SECTION           the classes `abs SECTION` / `rel32 SECTION` in the client target's address order: one
                           row per run of one level (target from..to, level, sites, bytes, our map's name at the
                           first target), so a level that starts at one object's contribution shows as one step

Inputs: the client (clientimage.IMAGE_CLIENT, EA's) and our exact build (build/programs/client-exact) with its map.
"""
import argparse
import bisect
import collections
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clientimage  # noqa: E402
from imagediff import Image, read_map  # noqa: E402

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
EXACT = os.path.join(REPO, 'build', 'programs', 'client-exact', 'client-exact.exe')
SYMBOLS = os.path.join(REPO, 'docs', 'data', 'symbols.json')
APP_LO, APP_HI = 0x429630, 0x980000
THUNK_LO = 0x401000
LIB_LO = 0x980000


def relocs(img):
    """Set of VAs of the image's HIGHLOW fixups."""
    rva, size = img.fields['dir basereloc']
    out = set()
    data, _ = img.at_rva(rva, size)
    at = 0
    while at + 8 <= len(data):
        page, block = struct.unpack_from('<II', data, at)
        if block < 8:
            break
        for i in range(8, block, 2):
            e = struct.unpack_from('<H', data, at + i)[0]
            if e >> 12 == 3:
                out.add(img.base + page + (e & 0xFFF))
        at += block
    return out


class Regions:
    """Name of the place a client VA lies in: a section, .bss for .data past its file bytes, the .text regions."""

    def __init__(self, img):
        self.img = img
        self.text = img.section('.text')

    def of(self, va):
        rva = va - self.img.base
        t = self.text
        if t and t.rva <= rva < t.rva + max(t.vsize, t.rsize):
            if va < APP_LO:
                return 'thunks'
            return 'app' if va < LIB_LO else 'lib'
        for s in self.img.sections:
            if s.rva <= rva < s.rva + max(s.vsize, s.rsize):
                if s.name == '.data' and rva >= s.rva + self.img.backed(s):
                    return '.bss'
                return s.name
        return 'outside'


def branch_operand(code, size):
    """(offset of the rel32 in the instruction, rel32) for call / jmp / jcc rel32, else None."""
    if size == 5 and code[0] in (0xE8, 0xE9):
        return 1, struct.unpack_from('<i', code, 1)[0]
    if size == 6 and code[0] == 0x0F and 0x80 <= code[1] <= 0x8F:
        return 2, struct.unpack_from('<i', code, 2)[0]
    return None


def classify(client, ours, lo, hi, starts, decoder):
    """Yields (client_va, length, cls, target_client, level) for every unequal stretch of [lo, hi), cut by operand."""
    base_rva = lo - client.base
    a, _ = client.at_rva(base_rva, hi - lo)
    b, have = ours.at_rva(base_rva, hi - lo)
    creloc = {r for r in relocs(client) if lo <= r < hi}
    oreloc = relocs(ours)
    regions = Regions(client)
    diff = bytearray(x != y or not h for x, y, h in zip(a, b, have))
    done = bytearray(hi - lo)
    out = []
    for r in sorted(creloc):
        i = r - lo
        if i + 4 > hi - lo or not any(diff[i:i + 4]):
            continue
        tc = struct.unpack_from('<I', a, i)[0]
        to = struct.unpack_from('<I', b, i)[0]
        n = sum(1 for k in range(4) if diff[i + k] and not done[i + k])
        for k in range(4):
            done[i + k] = 1
        if r in oreloc:
            out.append((r, n, 'abs ' + regions.of(tc), tc, to - tc))
        else:                                          # our code has no fixup there: a different instruction
            out.append((r, n, 'code', None, None))
    # the rest: decode the containing function from its start
    cache = {}
    i = 0
    n = hi - lo
    while i < n:
        if not diff[i] or done[i]:
            i += 1
            continue
        va = lo + i
        k = bisect.bisect_right(starts, va) - 1
        fs = starts[k] if k >= 0 else lo
        ins = cache.get(fs)
        if ins is None:
            fe = starts[k + 1] if k + 1 < len(starts) else hi
            fe = min(fe, hi)
            got = decoder(a[fs - lo:fe - lo], fs)
            ins = cache[fs] = (got, [x for x, _ in got])
            if len(cache) > 64:
                cache.pop(next(iter(cache)))
        ins, ikeys = ins
        j = bisect.bisect_right(ikeys, va) - 1
        if j >= 0 and ins[j][0] <= va < ins[j][0] + ins[j][1]:
            ia, isz = ins[j]
            code = a[ia - lo:ia - lo + isz]
            ocode = b[ia - lo:ia - lo + isz]
            br = branch_operand(code, isz)
            if br and ia + br[0] <= va < ia + br[0] + 4:
                at = ia + br[0]
                tc = ia + isz + br[1]
                obr = branch_operand(ocode, isz)
                to = ia + isz + obr[1] if obr else None
                cls = 'rel32 ' + regions.of(tc) if obr else 'code'
                cnt = sum(1 for q in range(4) if diff[at - lo + q] and not done[at - lo + q])
                for q in range(4):
                    done[at - lo + q] = 1
                out.append((at, cnt, cls, tc, (to - tc) if to is not None else None))
                i = at - lo + 4
                continue
            cnt = 0
            for q in range(ia - lo, ia - lo + isz):
                if diff[q] and not done[q]:
                    cnt += 1
                done[q] = 1
            out.append((ia, cnt, 'code', None, None))
            i = ia - lo + isz
            continue
        e = i
        while e < n and diff[e] and not done[e]:
            done[e] = 1
            e += 1
        out.append((va, e - i, 'fill', None, None))
        i = e
    return out


def capstone_decoder():
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.skipdata = True

    def decode(code, va):
        return [(x[0], x[1]) for x in md.disasm_lite(bytes(code), va)]
    return decode


def split_moved(rows, client_functions, our_map):
    """Rows inside a client function whose bytes our map gives to another function (by mangled name) or to the same
    one at another start become
    `moved`: a function emitted at another place in its object, not an operand or a body difference."""
    cf = sorted(client_functions)
    ck = [v for v, _ in cf]
    om = sorted((v, n) for v, n, _ in our_map)
    ok = [v for v, _ in om]
    cat, oat = {}, {}
    for v, n in cf:
        cat.setdefault(n, v)
    for v, n in om:
        oat.setdefault(n, v)
    out = []
    for va, n, cls, tc, level in rows:
        i = bisect.bisect_right(ck, va) - 1
        j = bisect.bisect_right(ok, va) - 1
        if i >= 0 and j >= 0 and (cf[i][1] != om[j][1] or cf[i][0] != om[j][0]) and \
                (oat.get(cf[i][1], cf[i][0]) != cf[i][0] or cat.get(om[j][1], om[j][0]) != om[j][0]):
            cls, tc, level = 'moved', None, None
        out.append((va, n, cls, tc, level))
    return out


def client_functions(path=SYMBOLS):
    return [(int(s['address'], 16), s['symbol']) for s in json.load(open(path)) if s.get('kind') == 'function']


def function_starts(path=SYMBOLS):
    return sorted({int(s['address'], 16) for s in json.load(open(path)) if s.get('kind') == 'function'})


def summary(rows):
    by = collections.OrderedDict()
    for _, n, cls, _, level in rows:
        d = by.setdefault(cls, {'bytes': 0, 'sites': 0, 'levels': collections.Counter()})
        d['bytes'] += n
        d['sites'] += 1
        if level is not None:
            d['levels'][level] += n
    return sorted(by.items(), key=lambda kv: -kv[1]['bytes'])


def out_of_order(names, client_at):
    """Our functions (in our order) whose client addresses leave the longest increasing run: the ones to move."""
    seq = [(n, client_at[n]) for n in names if n in client_at]
    tails, idx, prev = [], [], [None] * len(seq)
    for i, (_, x) in enumerate(seq):
        j = bisect.bisect_left(tails, x)
        if j == len(tails):
            tails.append(x)
            idx.append(i)
        else:
            tails[j] = x
            idx[j] = i
        prev[i] = idx[j - 1] if j else None
    keep, i = set(), idx[-1] if idx else None
    while i is not None:
        keep.add(i)
        i = prev[i]
    return [seq[i] for i in range(len(seq)) if i not in keep]


def objects(rows, client_functions, our_map):
    """[(object, moved bytes, [(name, client address, our address)])] by moved bytes: each object's functions out
    of the client's order (publics of our map; statics are not in it)."""
    om = sorted((v, n, o) for v, n, o in our_map)
    ok = [v for v, _, _ in om]
    moved = collections.Counter()
    for va, n, cls, _, _ in rows:
        if cls == 'moved':
            moved[om[bisect.bisect_right(ok, va) - 1][2]] += n
    cat = {}
    for v, n in client_functions:
        cat.setdefault(n, v)
    oat = {n: v for v, n, _ in om}
    out = []
    for o, b in moved.most_common():
        names = [n for _, n, ob in om if ob == o]
        out.append((o, b, [(n, c, oat[n]) for n, c in out_of_order(names, cat)]))
    return out


def level_runs(rows, cls):
    """Rows of one class in target order, merged while the level stays: [lo, hi, level, sites, bytes]."""
    pts = sorted((tc, level, n) for _, n, c, tc, level in rows if c == cls and tc is not None)
    runs = []
    for tc, level, n in pts:
        if runs and runs[-1][2] == level:
            r = runs[-1]
            r[1] = tc
            r[3] += 1
            r[4] += n
        else:
            runs.append([tc, tc, level, 1, n])
    return runs


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cmd', choices=('classify', 'levels', 'objects'))
    ap.add_argument('section', nargs='?', help='levels: .bss, .data, .rdata, thunks, app, lib')
    ap.add_argument('--ours', default=EXACT)
    ap.add_argument('--map')
    ap.add_argument('--client', default=clientimage.IMAGE_CLIENT)
    ap.add_argument('--lo', type=lambda x: int(x, 0), default=APP_LO)
    ap.add_argument('--hi', type=lambda x: int(x, 0), default=APP_HI)
    ap.add_argument('--out', help='classify: every site as TSV')
    ap.add_argument('--min-sites', type=int, default=1, help='levels: leave out runs with fewer sites')
    ap.add_argument('--top', type=int, default=30, help='objects: how many objects')
    a = ap.parse_args(argv)
    client, ours = Image(a.client), Image(a.ours)
    rows = classify(client, ours, a.lo, a.hi, function_starts(), capstone_decoder())
    our_map = read_map(a.map or os.path.splitext(a.ours)[0] + '.map')
    rows = split_moved(rows, client_functions(), our_map)
    if a.cmd == 'classify':
        total = sum(r[1] for r in rows)
        print(f'unequal bytes in 0x{a.lo:X}-0x{a.hi:X}: {total:,} at {len(rows):,} sites')
        print(f'{"class":14} {"bytes":>9} {"%":>6} {"sites":>7}  top levels (level:bytes)')
        for cls, d in summary(rows):
            top = ' '.join(f'{lv:+d}:{c}' for lv, c in d['levels'].most_common(4))
            print(f'{cls:14} {d["bytes"]:>9,} {100.0 * d["bytes"] / max(total, 1):>6.2f} {d["sites"]:>7,}  {top}')
        if a.out:
            with open(a.out, 'w') as f:
                f.write('client_va\tbytes\tclass\ttarget\tlevel\n')
                for va, n, cls, tc, level in rows:
                    f.write(f'0x{va:X}\t{n}\t{cls}\t{"" if tc is None else f"0x{tc:X}"}\t'
                            f'{"" if level is None else level}\n')
        return 0
    if a.cmd == 'objects':
        for o, b, bad in objects(rows, client_functions(), our_map)[:a.top]:
            print(f'{b:7,} {o}: ' + (', '.join(f'{n} (client 0x{c:X}, ours 0x{v:X})' for n, c, v in bad[:4])
                                       or 'no public function out of order (statics, extents or names)'))
        return 0
    if not a.section:
        ap.error('levels needs a section')
    cls = [c for c in ('abs ' + a.section, 'rel32 ' + a.section)]
    names = sorted(our_map)
    keys = [va for va, _, _ in names]

    def who(va):
        i = bisect.bisect_right(keys, va) - 1
        if i < 0:
            return ''
        s, n, o = names[i]
        return f'{n}+0x{va - s:X} [{o}]' if va != s else f'{n} [{o}]'
    for c in cls:
        runs = level_runs(rows, c)
        if not runs:
            continue
        print(f'{c}: {len(runs)} runs of one level, {sum(r[4] for r in runs):,} bytes')
        print(f'{"from":>10} {"to":>10} {"level":>8} {"sites":>6} {"bytes":>7}  ours at from+level')
        for lo_, hi_, level, sites, n in runs:
            if sites < a.min_sites:
                continue
            print(f'0x{lo_:08X} 0x{hi_:08X} {level:>+8d} {sites:>6} {n:>7}  {who(lo_ + level)}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
