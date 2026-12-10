"""An object's sections of one name: number, size, alignment, COMDAT or plain, relocation count and first bytes
(image builder, 2026-12-09: what an object contributes to .data / .rdata / .bss and in which order).

    python tools/re/objsec.py FILE.obj [--name .data] [--comdat]

--comdat lists the COMDAT sections too (string literals, inline statics); the default is the plain ones.
"""
import argparse
import struct


def sections(d):
    """[(1-based number, name, raw size, alignment, comdat, relocations, raw offset)] of a COFF object."""
    out = []
    for i in range(struct.unpack_from('<H', d, 2)[0]):
        off = 20 + 40 * i
        name = d[off:off + 8].rstrip(b'\0').decode('latin-1')
        _, _, rs, ro, _, _, nr, _, ch = struct.unpack_from('<IIIIIIHHI', d, off + 8)
        al = (ch >> 20) & 0xF
        out.append((i + 1, name, rs, 1 << (al - 1) if al else 0, bool(ch & 0x1000), nr, ro))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('obj')
    ap.add_argument('--name', default='.data')
    ap.add_argument('--comdat', action='store_true')
    a = ap.parse_args()
    d = open(a.obj, 'rb').read()
    for no, name, rs, al, comdat, nr, ro in sections(d):
        if name != a.name or (comdat and not a.comdat):
            continue
        print('#%d %s size %d align %d %s relocs %d : %r'
              % (no, name, rs, al, 'COMDAT' if comdat else 'plain', nr, d[ro:ro + 24] if ro else b''))


if __name__ == '__main__':
    main()
