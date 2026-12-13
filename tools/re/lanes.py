"""Lane A of the exact image's residue: the incremental-link thunk table and every reference into it (binary.md 5.11).
Shared by imageresidue.py (the worklist's split) and imagediff.py (the figure without lane A, D318), so both count
the same bytes. The addresses are the client's (either retail image, D287), and the lane is read from the client
alone: it is the same for every build of ours.
"""
import struct

THUNKS = (0x401000, 0x419650)     # the client's table: 5 int3 and 19,983 jmp rel32
CODE_START = 0x429630             # the first app slot: from THUNKS[1] to here is the table's int3 reserve
REGIONS = [('app code', 0x419650, 0x8C1B64), ('libraries', 0x8C1B64, 0xA420AC),
           ('.text tail (CRT asm, EH funclets)', 0xA420AC, 0xAE7000), ('.rdata', 0xAE7000, 0xB6C000),
           ('.data', 0xB6C000, 0xC43000), ('.idata', 0xC43000, 0xC47000), ('.reloc', 0xC49000, 0xCA6000)]


def thunk_refs(c, base, lo, hi):
    """Offsets (into the image) of bytes that hold a reference into the thunk table in the client: the operand of a
    rel32 call / jmp whose target is in the table, or a dword (vtable slot, EH / unwind data) pointing into it.
    Every byte offset of [lo, hi) is tried, C being the client's mapped image."""
    t0, t1 = THUNKS
    out = set()
    for i in range(lo - base, min(hi - base, len(c)) - 4):
        if c[i] in (0xE8, 0xE9):
            t = base + i + 5 + struct.unpack_from('<i', c, i + 1)[0]
            if t0 <= t < t1:
                out.update(range(i + 1, i + 5))
                continue
        if t0 <= struct.unpack_from('<I', c, i)[0] < t1:
            out.update(range(i, i + 4))
    return out


def lane_a(c, base):
    """Offsets into C (the client's mapped image) of the whole lane: the table with its reserve, [0x401000,
    CODE_START), and every byte of a reference into it in REGIONS."""
    out = set(range(THUNKS[0] - base, min(CODE_START - base, len(c))))
    for _, lo, hi in REGIONS:
        out |= thunk_refs(c, base, lo, hi)
    return out
