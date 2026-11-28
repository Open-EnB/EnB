"""Match retail's app functions to another incremental build of the client (the 2002 build) by masked body.

Function starts are each image's thunk-table targets; a function runs to the next start, trailing int3 stripped.
Masked: every dword the image's .reloc table covers, and the rel32 after E8 / E9 / 0F 8x (a heuristic applied to
both sides alike). A retail function is `unique` when exactly one function of the other image has its masked body
and length. About 1 % of unique matches pair one-line twins wrongly (packet Encode / Get_Type bodies): the
longest-run step in oracle2002.py drops those.

The other image is not in git: --other, or ENB_CLIENT2002, or the default .work/eadata/tree2002/release/client.exe
(EA's 2002 build, SHA-256 ab7ffd8f..., from eandb_demo.exe or the retail CD's Execs.cab).
Usage: python tools/re/thunknames/bodymatch.py [--other EXE] [--out TSV]
TSV: new_va (retail target), new_slot, size, old_va, old_slot, kind (unique / ambiguous / none).
"""
import argparse
import collections
import hashlib
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import paths  # noqa: E402

CLIENT2002 = (os.environ.get('ENB_CLIENT2002')
              or os.path.join(paths.REPO, '.work', 'eadata', 'tree2002', 'release', 'client.exe'))
DEFAULT_OUT = os.path.join(paths.WORK, 'client2002', 'bodymatch.tsv')


class PE:
    def __init__(self, fn):
        d = self.d = open(fn, 'rb').read()
        e = struct.unpack_from('<I', d, 0x3c)[0]
        ns = struct.unpack_from('<H', d, e + 6)[0]
        opt = e + 24
        self.ib = struct.unpack_from('<I', d, opt + 28)[0]
        so = opt + struct.unpack_from('<H', d, e + 20)[0]
        self.secs = []
        for i in range(ns):
            n, vs, va, rs, rp = struct.unpack_from('<8sIIII', d, so + 40 * i)
            self.secs.append((n.rstrip(b'\0'), va, vs, rp, rs))
        rva, sz = struct.unpack_from('<II', d, opt + 96 + 5 * 8)
        self.rel = set()
        if not rva:
            return
        o = self.off(rva)
        end = o + sz
        while o < end:
            pg, bs = struct.unpack_from('<II', d, o)
            if bs == 0:
                break
            for k in range(8, bs, 2):
                v = struct.unpack_from('<H', d, o + k)[0]
                if v >> 12 == 3:
                    self.rel.add(self.ib + pg + (v & 0xfff))
            o += bs

    def off(self, rva):
        for _, va, vs, rp, rs in self.secs:
            if va <= rva < va + max(vs, rs):
                return rp + rva - va
        raise KeyError(hex(rva))

    def at(self, va, n):
        o = self.off(va - self.ib)
        return self.d[o:o + n]

    def thunks(self):
        out = []
        va = self.ib + 0x1005
        while True:
            b = self.at(va, 5)
            if b[0] != 0xE9:
                break
            out.append((va, va + 5 + struct.unpack('<i', b[1:])[0]))
            va += 5
        return out


def bodies(pe):
    """(thunk table, {start: (length, masked md5)})."""
    th = pe.thunks()
    starts = sorted(set(t for _, t in th))
    text = [x for x in pe.secs if x[0] == b'.text'][0]
    tend = pe.ib + text[1] + text[2]
    res = {}
    for i, a in enumerate(starts):
        b = starts[i + 1] if i + 1 < len(starts) else min(a + 0x10000, tend)
        if b - a > 0x40000:
            continue
        raw = bytearray(pe.at(a, b - a))
        while raw and raw[-1] == 0xCC:
            raw.pop()
        m = bytearray(raw)
        for k in range(len(m)):
            if a + k in pe.rel:
                m[k:k + 4] = b'\0\0\0\0'
        k = 0
        while k < len(m) - 4:
            if raw[k] in (0xE8, 0xE9):
                m[k + 1:k + 5] = b'\0\0\0\0'
                k += 5
            elif raw[k] == 0x0F and 0x80 <= raw[k + 1] <= 0x8F:
                m[k + 2:k + 6] = b'\0\0\0\0'
                k += 6
            else:
                k += 1
        res[a] = (len(raw), hashlib.md5(bytes(m)).hexdigest())
    return th, res


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--other', default=CLIENT2002)
    ap.add_argument('--out', default=DEFAULT_OUT)
    a = ap.parse_args()
    if not os.path.exists(a.other):
        raise SystemExit(f'{a.other}: missing (set ENB_CLIENT2002 or pass --other)')
    tho, bo = bodies(PE(a.other))
    thn, bn = bodies(PE(paths.CLIENT_EXE))
    idx = collections.defaultdict(list)
    for va, key in bo.items():
        idx[key].append(va)
    slot_o = {t: i for i, (_, t) in enumerate(tho)}
    slot_n = {t: i for i, (_, t) in enumerate(thn)}
    kinds = collections.Counter()
    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    with open(a.out, 'w') as f:
        f.write('new_va\tnew_slot\tsize\told_va\told_slot\tkind\n')
        for va, key in sorted(bn.items()):
            c = idx.get(key, [])
            k = 'unique' if len(c) == 1 else ('ambiguous' if c else 'none')
            kinds[k] += 1
            f.write('%x\t%d\t%d\t%s\t%s\t%s\n' % (va, slot_n[va], key[0], ','.join('%x' % x for x in c[:4]),
                                                 ','.join(str(slot_o[x]) for x in c[:4]), k))
    print('other: %d thunks, %d functions | retail: %d thunks, %d functions' % (len(tho), len(bo), len(thn), len(bn)))
    print('retail functions with the same masked body in the other: unique %d, ambiguous %d, none %d -> %s'
          % (kinds['unique'], kinds['ambiguous'], kinds['none'], a.out))


if __name__ == '__main__':
    main()
