"""The /GX unwind map (EH states) of a function, ours against the client's (U1, run 2026-12-03-day).

Byte matching compares a function's own code only. VC6 puts the rest of its C++ exception frame elsewhere: the
FuncInfo (magic 0x19930520, the unwind map, the try map) in `.xdata$x`, the unwind funclets (one per state with a
destructor to run) and the frame-handler thunk (`mov eax, offset FuncInfo; jmp ___CxxFrameHandler`) in `.text$x`,
which the linker gathers after the library code (client.exe 0xAA1C00-0xAE2830). So a function can be credited exact
while its states differ: CordCon::CordCon 0x84F640 was, with 6 states in the client (a NULL-action state from a
folded, always-false branch) and fewer in ours (F5, run 2026-12-03-night). This module reads both maps and lists
the differences: the state count, each state's parent (toState), a NULL action on one side only, each funclet's
code (relocations masked; a relocated target checked against symbols.json where it names the symbol), the try
blocks (low / high / catchHigh / catch count).

  python tools/re/unwind.py client 0xADDR                  the client's map
  python tools/re/unwind.py obj OBJ SYMBOL                 ours
  python tools/re/unwind.py cmp OBJ SYMBOL 0xADDR          the differences (exit 1 when any)
  python tools/re/unwind.py audit [OBJ ...] [--objs DIR] [--out FILE]
                                                           every exact function (trybatch's exact_set) with a
                                                           map on either side whose maps differ

trybatch.py prints `UNWIND n` on a form whose map differs (exact forms included); explain.py adds an
`unwind map:` line. Tests: test_unwind.py (no VM, no client.exe needed).
"""
import argparse
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

MAGIC = 0x19930520
PROLOG_SPAN = 24        # the handler's push / mov sits in the first instructions (after push ebp / mov ebp, esp)
DIR32, REL32 = 0x06, 0x14


def _s32(v):
    return v - (1 << 32) if v >= 0x80000000 else v


# ------------------------------------------------------------------ the client's side

def client_handler(img, va, length=None):
    """The frame-handler thunk a client function installs, or None: `push -1; push offset thunk` (the inline
    prologue) or `mov eax, offset thunk; call __EH_prolog`, within the first PROLOG_SPAN bytes (and within LENGTH,
    the function's length when known: an 8-byte adjustor thunk is followed by another function's prologue)."""
    o = img.offset(va)
    if o is None:
        return None
    head = img.data[o:o + min(PROLOG_SPAN + 5, length or PROLOG_SPAN + 5)]
    m = re.search(rb'\x6A\xFF\x68(....)|\xB8(....)\xE8', head, re.S)
    if not m:
        return None
    return struct.unpack('<I', m.group(1) or m.group(2))[0]


def client_funcinfo(img, handler):
    """The FuncInfo address a handler thunk loads (`mov eax, offset FuncInfo; jmp ...`), or None."""
    o = img.offset(handler)
    if o is None:
        return None
    m = re.match(rb'\xB8(....)[\xE9\xEB]', img.data[o:o + 8], re.S)
    if not m:
        return None
    fi = struct.unpack('<I', m.group(1))[0]
    fo = img.offset(fi)
    if fo is None or struct.unpack_from('<I', img.data, fo)[0] != MAGIC:
        return None
    return fi


def client_map(img, va, length=None):
    """{'funcinfo', 'states': [(toState, action VA or 0)], 'tries': [(low, high, catchHigh, nCatches)]} of the
    client function at VA, or None when it installs no C++ frame handler."""
    h = client_handler(img, va, length)
    fi = client_funcinfo(img, h) if h is not None else None
    if fi is None:
        return None
    _, n, umap, ntry, tmap = [img.u32(fi + 4 * i) for i in range(5)]
    if n > 1000 or ntry > 1000:
        return None
    states = [(_s32(img.u32(umap + 8 * s)), img.u32(umap + 8 * s + 4)) for s in range(n)]
    tries = [tuple(_s32(img.u32(tmap + 20 * t + 4 * k)) for k in range(4)) for t in range(ntry)]
    return {'funcinfo': fi, 'handler': h, 'states': states, 'tries': tries}


# ------------------------------------------------------------------ our side (a COFF object)

class _Obj:
    """Relocation lookups on a CoffObject."""

    def __init__(self, obj):
        self.obj = obj
        self.by_index = {s['index']: s for s in obj.symbols}
        self.rel = {}
        for k, sec in enumerate(obj.sections):
            self.rel[k] = {va: (si, typ) for va, si, typ in sec['relocs']}

    def u32(self, sec, off):
        info = self.obj.sections[sec]
        return struct.unpack_from('<I', self.obj.data, info['raw'] + off)[0]

    def target(self, sec, off):
        """(symbol dict, section index or None, offset in it or None, addend) of the relocation at (sec, off)."""
        r = self.rel[sec].get(off)
        if r is None:
            return None
        sym = self.by_index[r[0]]
        add = self.u32(sec, off)
        if r[1] == REL32:
            add += 4
            add = _s32(add & 0xFFFFFFFF)
        if sym['section'] > 0:
            return sym, sym['section'] - 1, sym['value'] + (add if r[1] == DIR32 else 0), add
        return sym, None, None, add


def obj_map(obj, sec, start, end=None):
    """Our map of the function at (sec, start): the same dict as client_map, actions as (section, offset) or 0, plus
    'funclets' {(section, offset): (start, end)}; None when it installs no C++ frame handler."""
    o = _Obj(obj)
    info = obj.sections[sec]
    head = obj.data[info['raw'] + start:info['raw'] + start + PROLOG_SPAN + 5]
    m = re.search(rb'\x6A\xFF\x68....|\xB8....\xE8', head, re.S)
    if not m:
        return None
    at = start + m.start() + (3 if head[m.start()] == 0x6A else 1)
    t = o.target(sec, at)
    if not t or t[1] is None:
        return None
    hsec, hoff = t[1], t[2]
    hinfo = obj.sections[hsec]
    if obj.data[hinfo['raw'] + hoff] != 0xB8:
        return None
    t = o.target(hsec, hoff + 1)
    if not t or t[1] is None:
        return None
    fsec, foff = t[1], t[2]
    if o.u32(fsec, foff) != MAGIC:
        return None
    n, ntry = o.u32(fsec, foff + 4), o.u32(fsec, foff + 12)
    states, tries = [], []
    if n:
        t = o.target(fsec, foff + 8)
        usec, uoff = t[1], t[2]
        for s in range(n):
            to = _s32(o.u32(usec, uoff + 8 * s))
            a = o.target(usec, uoff + 8 * s + 4)
            states.append((to, (a[1], a[2]) if a and a[1] is not None else 0))
    if ntry:
        t = o.target(fsec, foff + 16)
        tsec, toff = t[1], t[2]
        tries = [tuple(_s32(o.u32(tsec, toff + 20 * k + 4 * j)) for j in range(4)) for k in range(ntry)]
    # a funclet runs to the next funclet or the handler thunk in its section, else to the section's end
    acts = sorted({a for _, a in states if a})
    funclets = {}
    for a in acts:
        bounds = [x[1] for x in acts if x[0] == a[0] and x[1] > a[1]]
        if a[0] == hsec and hoff > a[1]:
            bounds.append(hoff)
        e = min(bounds) if bounds else obj.sections[a[0]]['size']
        funclets[a] = (a[1], e)
    return {'funcinfo': (fsec, foff), 'handler': (hsec, hoff), 'states': states, 'tries': tries,
            'funclets': funclets, '_obj': o}


def _thunks(img):
    """The client's incremental-link thunks {thunk: target} (a funclet's call goes through one), cached."""
    t = getattr(img, '_unwind_thunks', None)
    if t is None:
        t = img.incremental_thunks() if hasattr(img, 'incremental_thunks') else {}
        img._unwind_thunks = t
    return t


def _same_code(img, a, b, limit=96):
    """True when the client's functions at a and b have the same bytes up to the first ret (identical template
    instances: every RefCountPtr<T>::~RefCountPtr is the same code, and symbols.json's names for them are a guess
    among equals, so a funclet calling another one of them is no evidence of a different T)."""
    if a == b:
        return True
    oa, ob = img.offset(a), img.offset(b)
    if oa is None or ob is None:
        return False
    x, y = img.data[oa:oa + limit], img.data[ob:ob + limit]
    for k, (p, q) in enumerate(zip(x, y)):
        if p != q:
            return False
        if p in (0xC3, 0xC2):
            return True
    return False


def _funclet_diff(ours, a, img, va, known=None):
    """'' when our funclet a's code (relocations masked) is the client's at va, else a short reason."""
    o = ours['_obj']
    sec, (s, e) = a[0], ours['funclets'][a]
    info = o.obj.sections[sec]
    body = o.obj.data[info['raw'] + s:info['raw'] + e]
    off = img.offset(va)
    if off is None:
        return 'no client code'
    theirs = img.data[off:off + len(body)]
    if len(theirs) < len(body):
        return 'client code short'
    wild = set()
    for r_off in o.rel[sec]:
        if s <= r_off < e:
            wild.update(range(r_off - s, r_off - s + 4))
    for k, (x, y) in enumerate(zip(body, theirs)):
        if k not in wild and x != y:
            return f'code differs at +{k}'
    for r_off, (si, typ) in o.rel[sec].items():     # the code agrees: now the relocated targets
        if s <= r_off < e:
            sym = o.by_index[si]
            want = (known or {}).get(sym['name'])
            if want:
                k = r_off - s
                v = struct.unpack_from('<I', theirs, k)[0]
                got = (va + k + 4 + _s32(v)) & 0xFFFFFFFF if typ == REL32 else v
                got = _thunks(img).get(got, got)
                if got not in want and not any(_same_code(img, got, w) for w in want):
                    return f'calls 0x{got:X}, ours {sym["name"][:40]}'
    return ''


def compare(ours, theirs, img=None, known=None):
    """The differences between our map and the client's (strings; [] = the same). Either may be None."""
    if ours is None and theirs is None:
        return []
    if ours is None:
        return [f'client has {len(theirs["states"])} states, ours no frame handler']
    if theirs is None:
        return [f'ours has {len(ours["states"])} states, client no frame handler']
    out = []
    so, sc = ours['states'], theirs['states']
    if len(so) != len(sc):
        out.append(f'states {len(so)}/{len(sc)}')
    for s, (a, b) in enumerate(zip(so, sc)):
        if a[0] != b[0]:
            out.append(f'state {s} parent {a[0]}/{b[0]}')
        if bool(a[1]) != bool(b[1]):
            out.append(f'state {s} action {"funclet" if a[1] else "NULL"}/{"funclet" if b[1] else "NULL"}')
        elif a[1] and img is not None:
            why = _funclet_diff(ours, a[1], img, b[1], known)
            if why:
                out.append(f'state {s} funclet {why}')
    if ours['tries'] != theirs['tries']:
        out.append(f'tries {ours["tries"]}/{theirs["tries"]}')
    return out


def fmt_map(m, name=lambda a: f'0x{a:X}' if isinstance(a, int) else f'{a[0]}:{a[1]:X}'):
    if m is None:
        return ['no C++ frame handler']
    lines = [f'states {len(m["states"])} tries {len(m["tries"])}']
    for s, (to, act) in enumerate(m['states']):
        lines.append(f'  {s:2d} -> {to:2d}  ' + (name(act) if act else 'NULL'))
    for t in m['tries']:
        lines.append(f'  try {t[0]}-{t[1]} catchHigh {t[2]} catches {t[3]}')
    return lines


# ------------------------------------------------------------------ entry points for trybatch / explain

def diff_function(obj_path, symbol, addr, img=None, obj=None):
    """compare() for one function of an object: SYMBOL picked as explain.py picks it (the first candidate)."""
    from objmatch import CoffObject, symbol_addresses
    import explain as X
    from clientimage import ClientImage
    obj = obj or CoffObject(obj_path)
    cands = X.pick(obj.functions(), symbol)
    if not cands:
        return None
    _, sec, s, e = cands[0]
    img = img or ClientImage()
    return compare(obj_map(obj, sec, s, e), client_map(img, addr, e - s), img, symbol_addresses())


def summary_line(diffs):
    """trybatch's flag text: '' when the maps agree."""
    if not diffs:
        return ''
    return f' UNWIND {len(diffs)} ({diffs[0][:40]})'


def audit(objs, img, log=print):
    """[(object, symbol, address, diffs)] for every exact function of the objects whose maps differ."""
    from objmatch import CoffObject, symbol_addresses
    import trybatch as T
    known = symbol_addresses()
    out, checked = [], 0
    for path in objs:
        try:
            obj = CoffObject(path)
            exact = T.exact_set(path, img)
        except (ValueError, OSError, struct.error) as ex:
            log(f'{os.path.basename(path)}: skipped ({ex})')
            continue
        funcs = {f[0]: f for f in obj.functions()}
        for sym, addr in sorted(exact):
            f = funcs.get(sym)
            if not f:
                continue
            try:
                ours = obj_map(obj, f[1], f[2], f[3])
                theirs = client_map(img, addr, f[3] - f[2])
            except (struct.error, KeyError, TypeError, IndexError) as ex:
                out.append((path, sym, addr, [f'unreadable: {ex!r}'[:60]]))
                continue
            if ours is None and theirs is None:
                continue
            checked += 1
            d = compare(ours, theirs, img, known)
            if d:
                out.append((path, sym, addr, d))
    return out, checked


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    c = sub.add_parser('client')
    c.add_argument('addr')
    o = sub.add_parser('obj')
    o.add_argument('obj')
    o.add_argument('symbol')
    m = sub.add_parser('cmp')
    m.add_argument('obj')
    m.add_argument('symbol')
    m.add_argument('addr')
    u = sub.add_parser('audit')
    u.add_argument('objs', nargs='*')
    u.add_argument('--objs', dest='objdir')
    u.add_argument('--out')
    a = ap.parse_args(argv)
    from clientimage import ClientImage
    from objmatch import CoffObject
    import explain as X
    if a.cmd == 'client':
        img = ClientImage()
        cm = client_map(img, int(a.addr, 16))
        print('\n'.join(fmt_map(cm)))
        return 0
    if a.cmd == 'obj':
        obj = CoffObject(a.obj)
        cands = X.pick(obj.functions(), a.symbol)
        if not cands:
            raise SystemExit('no such symbol')
        _, sec, s, e = cands[0]
        print(cands[0][0])
        print('\n'.join(fmt_map(obj_map(obj, sec, s, e))))
        return 0
    if a.cmd == 'cmp':
        d = diff_function(a.obj, a.symbol, int(a.addr, 16))
        if d is None:
            raise SystemExit('no such symbol')
        print('unwind maps ' + ('agree' if not d else 'differ: ' + '; '.join(d)))
        return 1 if d else 0
    objs = list(a.objs)
    if a.objdir:
        objs += sorted(os.path.join(a.objdir, f) for f in os.listdir(a.objdir) if f.endswith('.obj'))
    if not objs:
        objs = sorted(os.path.join(HERE, '..', '..', 'build', 'app', 'obj', f)
                      for f in os.listdir(os.path.join(HERE, '..', '..', 'build', 'app', 'obj')) if f.endswith('.obj'))
    img = ClientImage()
    rows, checked = audit(objs, img, log=lambda s: print(s, file=sys.stderr))
    text = [f'0x{addr:06X}\t{os.path.basename(p)}\t{sym}\t' + '; '.join(d) for p, sym, addr, d in rows]
    if a.out:
        with open(a.out, 'w') as f:
            f.write(f'# unwind.py audit: {checked} exact functions with a frame handler on either side, '
                    f'{len(rows)} differ\n' + '\n'.join(text) + '\n')
    print(f'{checked} exact functions with a frame handler checked, {len(rows)} differ')
    for t in text[:20]:
        print(t[:200])
    return 0


if __name__ == '__main__':
    sys.exit(main())
