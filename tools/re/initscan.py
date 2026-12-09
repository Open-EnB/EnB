"""Per app object, the CRT initialisers (.CRT$XCU) retail has against ours, by kind: include evidence (PI1, run 2026-12-09).

An object's dynamic initialisers come from the headers its source reached (permstr.h's PermStringInit, <string>'s
guarded ctype id, a class static's constructor), so a set that differs from retail's names a header too many or too
few. Kind of an initialiser: CTYPE (reads the ctype<unsigned short>::id guard 0xC416FC), else `call:<symbol>` (the
first call that is not atexit, through incremental thunks and one level into an unnamed / $E helper), else `data` (a
store only). Retail's entries come from the XCU table (clientimage.XCU_TABLE, app region below crtseq.LIB_LO), each
assigned to the object whose home (the densest cluster of its ledger's unshared in_tree addresses) holds it; an entry
between two homes goes to whichever neighbour lacks its kind, and a retail-only / ours-only pair of the same kind on
neighbours is traded. Prints, per object, the kinds only ours has and only retail has (with retail's addresses).
Within one object the table's order need not follow the addresses (0x448BE0 before 0x448BB0); the CRT table's zero
slots do not mark object boundaries.

    initscan.py OBJDIR [--all] [--order]     OBJDIR: a verify's objects (.work/<agent>/tmp/enb_import/verify-app)
    initscan.py --route HEADER FILE...       the first include chain from each FILE to HEADER (a tree header's
                                             basename, or a standard one: `string` for <string>); quoted includes
                                             resolved beside the includer, else by basename over the tree

--all prints every object's two lists; --order also reports objects whose kinds agree in a different table order.
Run from the repository root. Residue: objects nobody has rebuilt (0x8B5500-0x8C0660) leave gap entries on their
neighbours; a home of one or two addresses (a large not-exact function) is unreliable.
"""
import collections
import glob
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)


# ------------------------------------------------------------------------------------------------ include routes

def route_main(target, files):
    idx = {}
    for r in os.listdir('.'):
        if os.path.isdir(r) and not r.startswith('.') and r not in ('docs', 'tools', 'build', 'tests'):
            for p in glob.glob(r + '/**/*.h', recursive=True):
                idx.setdefault(os.path.basename(p).lower(), []).append(p)
    inc = re.compile(r'^\s*#\s*include\s*[<"]([^">]+)[">]')
    target = target.lower()

    def resolve(cur, name):
        p = os.path.normpath(os.path.join(os.path.dirname(cur), name.replace('\\', '/')))
        if os.path.exists(p):
            return p
        c = idx.get(os.path.basename(name.replace('\\', '/')).lower())
        return c[0] if c else None

    def dfs(f, chain, seen):
        if f in seen:
            return None
        seen.add(f)
        try:
            lines = open(f, encoding='latin1').read().splitlines()
        except OSError:
            return None
        for i, l in enumerate(lines):
            m = inc.match(l)
            if not m:
                continue
            here = chain + ['%s:%d' % (f, i + 1)]
            if m.group(1).lower() == target:
                return here + ['<%s>' % target]
            r = resolve(f, m.group(1))
            if not r:
                continue
            if os.path.basename(r).lower() == target:
                return here + [r]
            got = dfs(r, here, seen)
            if got:
                return got
        return None

    for f in files:
        c = dfs(f, [], set())
        print(f, '->', ' > '.join(c) if c else 'NOT REACHED')
    return 0


# ------------------------------------------------------------------------------------------------ the scan

def scan_main(objdir, show_all, show_order):
    import capstone
    import clientimage
    import crtseq
    img = clientimage.ClientImage()
    names = {}
    for s in json.load(open('docs/data/symbols.json', encoding='utf-8')):
        if s.get('kind') != 'thunk':
            names.setdefault(int(s['address'], 16), s['symbol'])
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

    def follow(t):
        o = img.offset(t)
        if o is not None and img.data[o] == 0xE9:
            return t + 5 + struct.unpack_from('<i', img.data, o + 1)[0]
        return t

    def rkey(va, depth=0):
        o = img.offset(va)
        writes = False
        for ins in md.disasm(bytes(img.data[o:o + 400]), va):
            if '0x%x' % crtseq.CTYPE_GUARD in ins.op_str:
                return 'CTYPE'
            if ins.mnemonic == 'call':
                try:
                    t = follow(int(ins.op_str, 16))
                except ValueError:
                    return 'indirect'
                n = names.get(t)
                if n and 'atexit' in n:
                    continue
                if (not n or '$E' in n) and depth < 2 and t < crtseq.LIB_LO:
                    k = rkey(t, depth + 1)
                    if k != 'empty':
                        return k
                    continue
                return 'call:' + (n[2:] if n and n.startswith('j_') else n or hex(t))
            if '[0x' in ins.op_str or (ins.mnemonic.startswith('mov') and ins.op_str.split(',')[0].endswith(']')):
                writes = True
            if ins.mnemonic == 'ret':
                break
        return 'data' if writes else 'empty'

    def okeys(data):
        secs, syms = crtseq.coff(data)

        def key(sec, depth=0):
            frels = sorted(secs[sec - 1][1])
            if any(syms[s][0].startswith(crtseq.CTYPE_ID) for _, s, _ in frels):
                return 'CTYPE'
            datas = False
            for _, s, t in frels:
                n, sc, _ = syms[s]
                if t == crtseq.REL32:
                    if 'atexit' in n:
                        continue
                    if '$E' in n and sc > 0 and depth < 2:
                        k = key(sc, depth + 1)
                        if k != 'empty':
                            return k
                        continue
                    return 'call:' + n
                datas = True
            return 'data' if datas else 'empty'

        out = []
        for name, rels in secs:
            if name == b'.CRT$XCU':
                for _, si, _ in sorted(rels):
                    fn, sec, _ = syms[si]
                    out.append(key(sec) if sec > 0 else 'extern:' + fn)
        return out

    freq = collections.Counter()
    shards = {os.path.basename(j)[:-5]: json.load(open(j)) for j in glob.glob('docs/data/imports/app/*.json')}
    for d in shards.values():
        freq.update(set(d.get('in_tree', [])))

    def home(stem):
        d = shards.get(stem)
        if not d:
            return None
        adds = sorted(int(a, 16) for a in d.get('in_tree', []) if 0x401000 < int(a, 16) < crtseq.LIB_LO and freq[a] == 1)
        if not adds:
            return None
        clusters, cur = [], [adds[0]]
        for a in adds[1:]:
            if a - cur[-1] > 0x3000:
                clusters.append(cur)
                cur = [a]
            else:
                cur.append(a)
        clusters.append(cur)
        c = max(clusters, key=len)
        return c[0], c[-1]

    ours, homes = {}, {}
    for p in sorted(glob.glob(objdir + '/*.obj')):
        stem = os.path.basename(p)[:-4]
        ours[stem] = okeys(open(p, 'rb').read())
        h = home(stem)
        if h:
            homes[stem] = h
    order = sorted(homes, key=lambda s: homes[s][0])

    def count(lst):
        return collections.Counter(lst)

    retail = collections.defaultdict(list)
    slot = {}
    gaps = []
    for t in img.crt_initialisers():
        f = follow(t)
        slot.setdefault(f, len(slot))
        if f >= crtseq.LIB_LO or f < 0x401000:
            continue
        k = rkey(f)
        inside = [s for s in order if homes[s][0] <= f <= homes[s][1]]
        if inside:
            retail[max(inside, key=lambda s: homes[s][0])].append((k, f, False))
            continue
        prev = [s for s in order if homes[s][1] < f]
        nxt = [s for s in order if homes[s][0] > f]
        gaps.append((k, f, prev[-1] if prev else None, nxt[0] if nxt else None))

    def need(stem, k):
        return stem and count(ours.get(stem, []))[k] > count(x for x, _, _ in retail[stem])[k]

    for k, f, a, b in gaps:
        na, nb = need(a, k), need(b, k)
        if nb and not na:
            retail[b].append((k, f, True))
        elif na and not nb:
            retail[a].append((k, f, True))
        elif na and nb:
            retail[b if homes[b][0] - f < f - homes[a][1] else a].append((k, f, True))
        else:
            retail[b if (b and homes[b][0] - f <= 0x400) else a].append((k, f, True))

    for i in range(len(order) - 1):
        a, b = order[i], order[i + 1]
        for x, y in ((a, b), (b, a)):
            for j in range(len(retail[x]) - 1, -1, -1):
                k = retail[x][j][0]
                if count(ours.get(x, []))[k] < count(q for q, _, _ in retail[x])[k] and need(y, k):
                    retail[y].append(retail[x].pop(j))

    for stem in order:
        rs = [k for k, f, _ in sorted(retail[stem], key=lambda e: slot.get(e[1], 0))]
        oo = ours.get(stem, [])
        extra_ours, extra_retail = count(oo) - count(rs), count(rs) - count(oo)
        if not (extra_ours or extra_retail):
            if show_order and rs != oo:
                print('%-36s ORDER retail %s\n%-36s       ours   %s' % (stem, rs, '', oo))
            if not show_all:
                continue
        print('%-36s home %06X-%06X' % (stem, homes[stem][0], homes[stem][1]))
        if extra_ours:
            print('    ours only  : %s' % dict(extra_ours))
        if extra_retail:
            print('    retail only: %s' % ['%s@%06X%s' % (k, f, ' gap' if g else '') for k, f, g in retail[stem]
                                         if k in extra_retail])
        if show_all:
            print('    retail %s\n    ours   %s' % (rs, oo))
    no_home = [s for s in ours if s not in homes and ours[s]]
    print('objects with initialisers but no home: %d %s' % (len(no_home), no_home[:20]))
    return 0


def main(argv):
    if argv[:1] == ['--route']:
        if len(argv) < 3:
            print(__doc__)
            return 2
        return route_main(argv[1], argv[2:])
    args = [a for a in argv if not a.startswith('--')]
    if len(args) != 1:
        print(__doc__)
        return 2
    return scan_main(args[0], '--all' in argv, '--order' in argv)


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
