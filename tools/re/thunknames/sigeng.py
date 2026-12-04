"""sigpass.py variant engine (SL, S2; 2026-12-04): a renamed function's decorated name under a family of signature corrections.

singles(d, ctx) -> [(kind, detail, tree)]; all(d, ctx) -> {decorated: (tier, kind, detail)} (first label wins:
tier A before B before P). ctx: dict(hier={class: [relatives]}, fileclasses=[...]) (optional).
Tiers: A = thunkname.py's kinds (access, const, virtual, static, callconv, int, ptrcv, ptrref, classkey) and the
plain rename (asis); B = SL's further single edits (ptrconst, byval / byref, enum2int, strform, hier, retset, drop,
add, scope-hier, free / member); P = pairs of the pairable single edits (const, access, ptrcv, ptrref, ptrconst, int,
byref); C = a class of the row's file in a class position (cls-file, scope-file).
"""
import dname as dn

SWAPS = {
    'H': ['I', 'J', 'K', '_N'], 'I': ['H', 'K', 'J'], 'J': ['H', 'K', 'I'], 'K': ['I', 'J', 'H'],
    '_N': ['H', 'E'], 'D': ['E', 'C'], 'E': ['D', 'C', '_N'], 'C': ['D', 'E'], 'F': ['G', 'H'], 'G': ['F', 'K'],
    'M': ['N'], 'N': ['M'],
}
ACCESS = {'A': 'AIQ', 'I': 'AIQ', 'Q': 'AIQ', 'E': 'EMU', 'M': 'EMU', 'U': 'EMU', 'C': 'CKS', 'K': 'CKS', 'S': 'CKS'}
VIRTUAL = {'A': 'E', 'I': 'M', 'Q': 'U', 'E': 'A', 'M': 'I', 'U': 'Q'}
STATIC = {'A': 'C', 'I': 'K', 'Q': 'S', 'C': 'A', 'K': 'I', 'S': 'Q'}
PCHAR = ('ptr', 'P', 'B', ('prim', 'D'))
PWCHAR = ('ptr', 'P', 'B', ('prim', 'G'))


def C(n, key='V'):
    return ('cls', key, (n,))


STD = ('cls', 'V', (('tpl', 'basic_string', (('prim', 'D'), ('cls', 'U', (('tpl', 'char_traits', (('prim', 'D'),)), 'std')),
                                             ('cls', 'V', (('tpl', 'allocator', (('prim', 'D'),)), 'std')))), 'std'))
STRFORMS = [PCHAR, PWCHAR, ('ptr', 'P', 'A', ('prim', 'D')), ('ptr', 'A', 'B', C('StringClass')),
            ('ptr', 'A', 'B', C('WideStringClass')), ('ptr', 'A', 'B', STD), ('ptr', 'A', 'A', C('StringClass')),
            ('ptr', 'A', 'A', C('WideStringClass')), C('StringClass'), C('WideStringClass')]
RETSET = [('prim', x) for x in ('X', 'H', '_N', 'I', 'K', 'M', 'J')] + [PCHAR, ('ptr', 'P', 'A', ('prim', 'D'))]
ADDSET = [('prim', x) for x in ('H', '_N', 'I', 'M', 'K')] + [PCHAR, ('ptr', 'P', 'A', ('prim', 'X'))]
PAIRABLE = {'const', 'access', 'ptrcv', 'ptrref', 'ptrconst', 'int', 'byref'}


def short(t):
    try:
        return dn.E().type(t)
    except Exception:
        return '?'


def tedits(t, ctx, top=True, arg=True):
    """(kind, detail, new type) single edits of one type (and of its pointee)."""
    out = []
    k = t[0]
    if k == 'prim':
        for x in SWAPS.get(t[1], ()):
            out.append(('int', f'{t[1]}>{x}', ('prim', x)))
    elif k == 'enum':
        for x in 'HI':
            out.append(('enum2int', f'enum>{x}', ('prim', x)))
    elif k == 'ptr':
        head, cv, inner = t[1], t[2], t[3]
        if cv in 'AB':
            out.append(('ptrcv', f'{head}{cv}>{head}{"B" if cv == "A" else "A"}', (k, head, 'B' if cv == 'A' else 'A', inner)))
        if head == 'P':
            out.append(('ptrref', f'P{cv}>A{cv}', (k, 'A', cv, inner)))
            out.append(('ptrconst', f'P{cv}>Q{cv}', (k, 'Q', cv, inner)))
        elif head == 'A':
            out.append(('ptrref', f'A{cv}>P{cv}', (k, 'P', cv, inner)))
        elif head == 'Q':
            out.append(('ptrconst', f'Q{cv}>P{cv}', (k, 'P', cv, inner)))
        if top and arg and inner[0] == 'cls':
            out.append(('byval', f'{head}{cv}>value', inner))
        for kk, det, n in tedits(inner, ctx, top=False, arg=arg):
            out.append((kk, det, (k, head, cv, n)))
    elif k == 'cls':
        out.append(('classkey', f'{t[1]}>{"U" if t[1] == "V" else "V"}', (k, 'U' if t[1] == 'V' else 'V', t[2])))
        if top and arg:
            out.append(('byref', 'value>AB', ('ptr', 'A', 'B', t)))
        if len(t[2]) == 1 and isinstance(t[2][0], str):
            for r in ctx.get('hier', {}).get(t[2][0], ()):
                out.append(('hier', f'{t[2][0]}>{r}', (k, t[1], (r,))))
    elif k == 'val':
        for kk, det, n in tedits(t[2], ctx, top=False, arg=False):
            out.append((kk, det, (k, t[1], n)))
    if top and t in STRFORMS:
        for s in STRFORMS:
            if s != t:
                out.append(('strform', f'{short(t)}>{short(s)}', s))
    return out


def with_(d, **kw):
    n = dict(d)
    n.update(kw)
    return n


def set_args(d, args):
    args = tuple(args)
    if not args:
        return with_(d, args=(), end='X')
    return with_(d, args=args, end='Z' if d['end'] == 'Z' else '@')


def singles(d, ctx):
    out = []
    code, special = d['code'], d['special']
    fixed = special in ('_G', '_E')
    for c in ACCESS.get(code, ''):
        if c != code:
            out.append(('access', f'{code}>{c}', with_(d, code=c)))
    if code in VIRTUAL and special != '0':
        out.append(('virtual', f'{code}>{VIRTUAL[code]}', with_(d, code=VIRTUAL[code])))
    if not special:
        if d['cv'] is not None and code in STATIC:
            out.append(('static', 'member>static', with_(d, code=STATIC[code], cv=None, conv='A')))
        if code in 'CKS':
            for cv in 'AB':
                out.append(('static', f'static>member {cv}', with_(d, code=STATIC[code], cv=cv, conv='E')))
    if d['cv'] is not None and special not in ('0', '1', '_G', '_E'):
        x = 'B' if d['cv'] == 'A' else 'A'
        out.append(('const', f'{d["cv"]}>{x}', with_(d, cv=x)))
    if not fixed:
        convs = ('EG' + ('A' if d['end'] == 'Z' else '')) if d['cv'] is not None else 'AGI'
        for x in convs:
            if x != d['conv']:
                out.append(('callconv', f'{d["conv"]}>{x}', with_(d, conv=x)))
        if d['ret'] is not None:
            for k, det, n in tedits(d['ret'], ctx, arg=False):
                out.append((k, 'ret ' + det, with_(d, ret=n)))
            for r in RETSET:
                if r != d['ret']:
                    out.append(('retset', f'ret {short(d["ret"])}>{short(r)}', with_(d, ret=r)))
        args = list(d['args'])
        for i, a in enumerate(args):
            for k, det, n in tedits(a, ctx):
                out.append((k, f'arg{i + 1} ' + det, set_args(d, args[:i] + [n] + args[i + 1:])))
            out.append(('drop', f'arg{i + 1} {short(a)}', set_args(d, args[:i] + args[i + 1:])))
        if d['end'] != 'Z':
            for i in range(len(args) + 1):
                for a in ADDSET:
                    out.append(('add', f'arg{i + 1} +{short(a)}', set_args(d, args[:i] + [a] + args[i:])))
    if not special:
        sc = d['scope']
        if sc and isinstance(sc[0], str):
            for r in ctx.get('hier', {}).get(sc[0], ()):
                out.append(('scope-hier', f'{sc[0]}>{r}', with_(d, scope=(r,) + tuple(sc[1:]))))
        if d['cv'] is not None or code in 'CKS':
            out.append(('free', 'member>free', with_(d, scope=(), code='Y', cv=None, conv='A')))
    return out


def filetier(d, ctx):
    """A class of the row's file in the scope or in a class position of the return / argument types."""
    out = []
    fc = ctx.get('fileclasses', ())
    special = d['special']
    if special in ('_G', '_E'):
        return out
    sc = d['scope']
    if not special:
        if sc and isinstance(sc[0], str):
            for c in fc:
                if c != sc[0]:
                    out.append(('scope-file', f'{sc[0]}>{c}', with_(d, scope=(c,) + tuple(sc[1:]))))
        elif not sc:
            for c in fc:
                out.append(('member-file', f'free>{c} QAE', with_(d, scope=(c,), code='Q', cv='A', conv='E')))
                out.append(('member-file', f'free>{c} SA', with_(d, scope=(c,), code='S', cv=None, conv='A')))

    def sub(t):
        res = []
        if t[0] == 'cls' and len(t[2]) == 1 and isinstance(t[2][0], str):
            for c in fc:
                if c != t[2][0]:
                    res.append((f'{t[2][0]}>{c}', (t[0], t[1], (c,))))
        elif t[0] == 'ptr':
            res += [(det, (t[0], t[1], t[2], n)) for det, n in sub(t[3])]
        elif t[0] == 'val':
            res += [(det, (t[0], t[1], n)) for det, n in sub(t[2])]
        return res
    if d['ret'] is not None:
        for det, n in sub(d['ret']):
            out.append(('cls-file', 'ret ' + det, with_(d, ret=n)))
    args = list(d['args'])
    for i, a in enumerate(args):
        for det, n in sub(a):
            out.append(('cls-file', f'arg{i + 1} ' + det, set_args(d, args[:i] + [n] + args[i + 1:])))
    return out


TIER_A = {'asis', 'access', 'const', 'virtual', 'static', 'callconv', 'int', 'ptrcv', 'ptrref', 'classkey'}


def all_variants(d, ctx, pairs=True, files=True):
    out = {}

    def put(tier, kind, det, t):
        try:
            s = dn.enc(t)
        except Exception:
            return
        if s not in out:
            out[s] = (tier, kind, det)
    put('A', 'asis', '', d)
    ss = singles(d, ctx)
    for k, det, t in ss:
        if k in TIER_A:
            put('A', k, det, t)
    for k, det, t in ss:
        if k not in TIER_A:
            put('B', k, det, t)
    if pairs:
        for k, det, t in ss:
            if k not in PAIRABLE:
                continue
            for k2, det2, t2 in singles(t, ctx):
                if k2 in PAIRABLE:
                    a, b = sorted([(k, det), (k2, det2)])
                    put('P', f'{a[0]}+{b[0]}', f'{a[1]} & {b[1]}', t2)
    if files:
        for k, det, t in filetier(d, ctx):
            put('C', k, det, t)
    return out
