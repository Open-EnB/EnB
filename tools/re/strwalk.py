"""The .data displacement of a linked image against retail, by string literal and per object (image builder,
2026-12-09; docs/binary.md section 5): each `??_C@` symbol of our map whose bytes (read from our image) occur exactly
once in retail's .data gives one displacement (ours - retail); runs of one displacement in our address order are the
levels, and the object where a level changes is the next .data correction to look for.

    python tools/re/strwalk.py OURS.exe OURS.map [--inputs FILE] [--min-run N] [--top N] [--client PATH]

--inputs: the link's inputs in line order (`app/obj/x.obj` a line), to print each object's link position; default
build.py's exact order (client-exact).
"""
import argparse
import collections
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'vc6'))

import clientimage  # noqa: E402


def pe_sections(data):
    """{name: (va, vsize, rsize, raw offset)} of a PE image's sections."""
    pe = struct.unpack_from('<I', data, 0x3C)[0]
    n = struct.unpack_from('<H', data, pe + 6)[0]
    opt = struct.unpack_from('<H', data, pe + 20)[0]
    base = struct.unpack_from('<I', data, pe + 24 + 28)[0]
    out = {}
    for i in range(n):
        o = pe + 24 + opt + 40 * i
        vs, va, rs, ro = struct.unpack_from('<IIII', data, o + 8)
        out[data[o:o + 8].rstrip(b'\0').decode()] = (base + va, vs, rs, ro)
    return out


def link_positions(inputs):
    """{object file name: 1-based link position}."""
    if inputs:
        lines = [l.strip() for l in open(inputs) if l.strip()]
    else:
        import build
        lines = [f'{lib}/obj/{stem}.obj' for lib, stem in build.exact_order()]
    return {l.replace('\\', '/').split('/')[-1]: i + 1 for i, l in enumerate(lines)}


def paired_strings(ours, map_path, client):
    """[(our va, retail va, object, first bytes)] for the map's string literals found once in retail's .data."""
    ova, _, ors, oro = pe_sections(ours)['.data']
    cva, _, crs, cro = pe_sections(client)['.data']
    cblob = client[cro:cro + crs]
    rows = []
    for line in open(map_path, encoding='latin-1'):
        p = line.split()
        if len(p) >= 4 and p[0].startswith('0003:') and p[1].startswith('??_C@') and re.fullmatch(r'[0-9a-f]{8}', p[2]):
            va = int(p[2], 16)
            if va - ova >= ors:
                continue
            off = oro + va - ova
            s = ours[off:ours.index(b'\0', off) + 1]
            if len(s) < 8:
                continue
            k = cblob.find(b'\0' + s)
            if k < 0 or cblob.find(b'\0' + s, k + 1) >= 0:
                continue
            rows.append((va, cva + k + 1, p[-1], s[:30]))
    rows.sort()
    return rows, crs, ors


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('exe')
    ap.add_argument('map')
    ap.add_argument('--inputs')
    ap.add_argument('--min-run', type=int, default=3)
    ap.add_argument('--top', type=int, default=60)
    ap.add_argument('--client', default=clientimage.DEFAULT_CLIENT)
    a = ap.parse_args()
    idx = link_positions(a.inputs)
    rows, crs, ors = paired_strings(open(a.exe, 'rb').read(), a.map, open(a.client, 'rb').read())
    print('strings paired once', len(rows), '; retail .data raw 0x%X ours 0x%X' % (crs, ors))
    runs = []
    for va, cv, ob, s in rows:
        d = va - cv
        if runs and runs[-1][0] == d:
            runs[-1][1] += 1
        else:
            runs.append([d, 1, va, cv, ob, s])
    merged = []
    for r in (r for r in runs if r[1] >= a.min_run):
        if merged and merged[-1][0] == r[0]:
            merged[-1][1] += r[1]
        else:
            merged.append(r)
    for d, k, va, cv, ob, s in merged[:a.top]:
        print('%+6d x%-4d from retail %X ours %X #%s %s %r' % (d, k, cv, va, idx.get(ob, '?'), ob, s))
    lev = collections.Counter(va - cv for va, cv, _, _ in rows)
    print('levels by strings:', sorted(lev.items(), key=lambda kv: -kv[1])[:10])


if __name__ == '__main__':
    main()
