"""The symbols of one section of an object (COFF symbol table), by value: what lies where in the section
objsec.py numbers (image builder, 2026-12-09).

    python tools/re/objsyms.py FILE.obj SECTION_NUMBER
"""
import argparse
import struct


def symbols(d, section):
    """[(value, storage class, name)] of the symbols defined in section number SECTION, sorted."""
    symoff, nsym = struct.unpack_from('<II', d, 8)
    strtab = symoff + nsym * 18
    i, rows = 0, []
    while i < nsym:
        name, value, sec, _, cls, naux = struct.unpack_from('<8sIhHBB', d, symoff + i * 18)
        if name[:4] == b'\0\0\0\0':
            o = strtab + struct.unpack_from('<I', name, 4)[0]
            name = d[o:d.index(b'\0', o)]
        else:
            name = name.rstrip(b'\0')
        if sec == section:
            rows.append((value, cls, name.decode('latin-1')))
        i += 1 + naux
    return sorted(rows)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('obj')
    ap.add_argument('section', type=int)
    a = ap.parse_args()
    for v, c, n in symbols(open(a.obj, 'rb').read(), a.section):
        print('%4d (0x%X) class %d %s' % (v, v, c, n))


if __name__ == '__main__':
    main()
