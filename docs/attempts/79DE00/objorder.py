import struct, sys
def order(path):
    d = open(path, 'rb').read()
    nsec, = struct.unpack_from('<H', d, 2)
    symptr, nsym = struct.unpack_from('<II', d, 8)
    opt, = struct.unpack_from('<H', d, 16)
    secs = []
    for i in range(nsec):
        o = 20 + opt + 40 * i
        secs.append((d[o:o+8].rstrip(b'\0'), struct.unpack_from('<I', d, o + 36)[0]))
    strtab = symptr + 18 * nsym
    names = {}
    i = 0
    while i < nsym:
        o = symptr + 18 * i
        raw = d[o:o+8]
        if raw[:4] == b'\0\0\0\0':
            off, = struct.unpack_from('<I', raw, 4)
            name = d[strtab+off:d.index(b'\0', strtab+off)].decode('latin1')
        else:
            name = raw.rstrip(b'\0').decode('latin1')
        val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        if sec > 0 and typ == 0x20 and cls == 2 and sec not in names:
            names[sec] = name
        i += 1 + naux
    for idx, (n, ch) in enumerate(secs, 1):
        if n.startswith(b'.text') and idx in names:
            print(names[idx])
order(sys.argv[1])
