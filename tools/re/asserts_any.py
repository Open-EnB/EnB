"""Assert sites of any PE image by __FILE__ substring: `push LINE; push FILE` (68 imm32 / 6A imm8 before 68 addr).

    python tools/re/asserts_any.py EXE SUBSTR...
Prints per file string: line -> count of sites, and the expression string pushed next when there is one.
"""
import collections
import re
import struct
import sys

data = open(sys.argv[1], 'rb').read()
pe = struct.unpack_from('<I', data, 0x3C)[0]
nsec = struct.unpack_from('<H', data, pe + 6)[0]
opt = struct.unpack_from('<H', data, pe + 20)[0]
base = struct.unpack_from('<I', data, pe + 24 + 28)[0]
secs = []
for i in range(nsec):
    o = pe + 24 + opt + 40 * i
    name = data[o:o + 8].rstrip(b'\0').decode()
    vsize, va, rsize, raw = struct.unpack_from('<IIII', data, o + 8)
    secs.append((name, base + va, max(vsize, rsize), raw, rsize))


def off(va):
    for name, sva, size, raw, rsize in secs:
        if sva <= va < sva + rsize:
            return raw + va - sva
    return None


def va_of(o):
    for name, sva, size, raw, rsize in secs:
        if raw <= o < raw + rsize:
            return sva + o - raw
    return None


def cstr(va):
    o = off(va)
    if o is None:
        return None
    e = data.find(b'\0', o, o + 200)
    try:
        return data[o:e].decode('ascii')
    except Exception:
        return None


tname, tva, tsize, traw, trsize = [s for s in secs if s[0] == '.text'][0]
text = data[traw:traw + trsize]
for sub in sys.argv[2:]:
    for m in re.finditer(rb'[\x20-\x7e]*' + re.escape(sub.encode()) + rb'\0', data):
        sva = va_of(m.start())
        if sva is None:
            continue
        s = m.group()[:-1].decode()
        pat = b'\x68' + struct.pack('<I', sva)
        lines = collections.Counter()
        exprs = collections.defaultdict(set)
        p = 0
        while True:
            p = text.find(pat, p)
            if p < 0:
                break
            line = None
            if p >= 5 and text[p - 5] == 0x68:
                line = struct.unpack_from('<I', text, p - 4)[0]
            if (line is None or line > 100000) and p >= 2 and text[p - 2] == 0x6A:
                line = text[p - 1]
            if text[p + 5] == 0x68:
                e = cstr(struct.unpack_from('<I', text, p + 6)[0])
                if e is not None:
                    exprs[line].add(e)
            lines[line] += 1
            p += 5
        if lines:
            print('%s @0x%X:' % (s, sva), ', '.join('%s x%d %s' % (k, v, sorted(exprs[k])[:3]) for k, v in sorted(lines.items(), key=lambda kv: (kv[0] is None, kv[0]))))
