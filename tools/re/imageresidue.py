"""What is left of the exact image, by kind and by function (the completion worklist, 2026-12-13).

    python tools/re/imageresidue.py [--ours EXE] [--client EXE] [--tsv FILE] [--top N]

Compares our exact image (default build/programs/client-exact/client-exact.exe, as imageloop.py / imagediff.py
--exact leave it) with the client byte for byte at the same address and splits the unequal bytes three ways:
  1. the thunk table (0x401000-0x419650) and every reference into it elsewhere (rel32 calls / jumps, dword pointers
     in vtables and EH data): these wait on the function names (the table is LINK's hash order of the decorated
     names, binary.md 5.11), not on code;
  2. per function of symbols.json (.text), the unequal bytes outside thunk references: a body that differs or one
     displaced by an order or size difference before it in its object (a displaced body counts whole);
  3. the rest per section (.rdata, .data, .idata, .reloc).
Unlike imagediff.py's masked figure this is raw (the 11 Net-7 URL ranges of .data count when --client is the
Net-7-era image; the default is EA's client, D312). --tsv writes every function with residue (residue, size,
address, the residue's bytes inside absolute address operands (base-relocated dwords: data or code placed at
another address, not a code difference), name), worst first. No VM.
"""
import argparse
import bisect
import json
import os
import struct
import sys

import pefile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
EA_CLIENT = r'C:\EnBDevelopment\ClientPOC_EA\release\client.exe'
THUNKS = (0x401000, 0x419650)
REGIONS = [('app code', 0x419650, 0x8C1B64), ('libraries', 0x8C1B64, 0xA420AC),
           ('.text tail (CRT asm, EH funclets)', 0xA420AC, 0xAE7000), ('.rdata', 0xAE7000, 0xB6C000),
           ('.data', 0xB6C000, 0xC43000), ('.idata', 0xC43000, 0xC47000), ('.reloc', 0xC49000, 0xCA6000)]


def image(path):
    pe = pefile.PE(path, fast_load=True)
    return pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase


def relocated(path):
    """Image offsets of the bytes of every dword the base relocations patch (absolute address operands)."""
    pe = pefile.PE(path, fast_load=True)
    pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_BASERELOC']])
    out = set()
    for block in getattr(pe, 'DIRECTORY_ENTRY_BASERELOC', []):
        for e in block.entries:
            if e.type == 3:
                out.update(range(e.rva, e.rva + 4))
    return out


def thunk_refs(c, base, lo, hi):
    """Offsets (into the image) of bytes that hold a reference into the thunk table in the client."""
    t0, t1 = THUNKS
    out = set()
    for i in range(lo - base, hi - base - 4):
        if c[i] in (0xE8, 0xE9):
            t = base + i + 5 + struct.unpack_from('<i', c, i + 1)[0]
            if t0 <= t < t1:
                out.update(range(i + 1, i + 5))
                continue
        if t0 <= struct.unpack_from('<I', c, i)[0] < t1:
            out.update(range(i, i + 4))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--ours', default=os.path.join(REPO, 'build', 'programs', 'client-exact', 'client-exact.exe'))
    ap.add_argument('--client', default=EA_CLIENT)
    ap.add_argument('--tsv')
    ap.add_argument('--top', type=int, default=30)
    a = ap.parse_args()
    c, base = image(a.client)
    o, _ = image(a.ours)
    t0, t1 = THUNKS
    table = sum(1 for i in range(t0 - base, t1 - base) if c[i] != o[i])
    refs = {}
    total_ref = table
    print(f'{"region":36s} {"unequal":>9s} {"thunk refs":>11s} {"other":>9s}')
    print(f'{"thunk table":36s} {table:>9,} {table:>11,} {0:>9,}')
    ref_all = set()
    for name, lo, hi in REGIONS:
        r = thunk_refs(c, base, lo, hi)
        ref_all |= r
        diff = [i for i in range(lo - base, min(hi - base, len(c), len(o))) if c[i] != o[i]]
        n_ref = sum(1 for i in diff if i in r)
        total_ref += n_ref
        refs[name] = (len(diff), n_ref)
        print(f'{name:36s} {len(diff):>9,} {n_ref:>11,} {len(diff) - n_ref:>9,}')
    total = table + sum(v[0] for v in refs.values())
    print(f'{"total":36s} {total:>9,} {total_ref:>11,} {total - total_ref:>9,}  (thunk share {100 * total_ref / total:.1f} %)')

    syms = json.load(open(os.path.join(REPO, 'docs', 'data', 'symbols.json')))
    syms = syms if isinstance(syms, list) else list(syms.values())
    fn = sorted((int(v['address'], 16), v) for v in syms if v.get('kind') == 'function')
    starts = [x for x, _ in fn]
    absops = relocated(a.client) - ref_all
    rows = []
    for k, (addr, v) in enumerate(fn):
        if not (t1 <= addr < 0xAE7000):
            continue
        nxt = starts[k + 1] if k + 1 < len(starts) else addr + (v.get('length') or 16)
        n = min(v.get('length') or (nxt - addr), nxt - addr)
        lo = addr - base
        d = [i for i in range(lo, lo + n) if c[i] != o[i] and i not in ref_all]
        if d:
            ops = sum(1 for i in d if i in absops)
            rows.append((len(d), n, addr, v.get('name', ''), ops))
    rows.sort(key=lambda r: (-r[0], r[2]))
    ops = sum(r[4] for r in rows)
    print(f'\nfunctions with residue outside thunk references: {len(rows):,}, {sum(r[0] for r in rows):,} bytes '
          f'({ops:,} of them in absolute address operands: data placed elsewhere; {sum(r[0] for r in rows) - ops:,} code)')
    for lim in (300, 100, 30, 10):
        sel = [r for r in rows if r[0] >= lim]
        print(f'  >= {lim:4d} bytes: {len(sel):5,} functions, {sum(r[0] for r in sel):8,} bytes')
    for r in rows[:a.top]:
        print(f'  {r[0]:6,} of {r[1]:6,} (addr ops {r[4]:5,})  0x{r[2]:X}  {r[3][:80]}')
    if a.tsv:
        with open(a.tsv, 'w', encoding='utf-8', newline='\n') as f:
            f.write('residue\tsize\taddress\taddress_operand_bytes\tname\n')
            f.writelines(f'{r[0]}\t{r[1]}\t0x{r[2]:X}\t{r[4]}\t{r[3]}\n' for r in rows)
        print(f'-> {a.tsv}')


if __name__ == '__main__':
    sys.exit(main())
