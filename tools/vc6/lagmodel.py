"""VC6's emission order for header inlines that "lag" in a /YX precompiled-header creator: a model, its checks and a
fit for real units. The rules behind it have been read out of the compiler since: start with emitorder.py. Host VC6 only (vc6config's vc6_root); plain cl runs in .work/lagmodel, no machine lock, no E:.

    python tools/vc6/lagmodel.py check                        the model's rules against the host compiler (synthetic)
    python tools/vc6/lagmodel.py order UNIT.cpp               the unit's object order with client addresses
    python tools/vc6/lagmodel.py sweep UNIT.cpp K1,K2,.. [--before LINE] [--watch S1,S2]
    python tools/vc6/lagmodel.py weigh UNIT.cpp 'inc1|inc2,inc3' [--watch SYMBOL]
    python tools/vc6/lagmodel.py reorder UNIT.cpp [--all] [--partial] [--text VARIANT.cpp] [--depth 2]
                                    each #include moved to each earlier slot: per move the out-of-order functions it
                                    fixes (+) and breaks (-), each with its place (@own<k>: behind the unit's k-th own
                                    function; after <the client address of the row before it>)

THE MODEL (image builder IM7, run 2026-12-13; every rule measured on VC6 SP4 with `check`'s cases):
* Mass. Every function body the front end parses has a mass: its IL (statements and expressions; dead code such
  as `if (0) {...}` counts, declarations without initialisers, comments, whitespace and name length do not, and an
  inline expanded into the body adds nothing). Function templates and uninstantiated class-template members have
  none; an instantiated template member gets its mass on the main side when it is generated.
* Two streams. In a unit that CREATES its .pch (/YX), the bodies parsed inside the .pch region form the PCH stream
  and every body parsed after it (the unit's own functions, later headers' inlines, template instances as they are
  generated) the main stream. Each stream counts its mass from its own start. An inline's offset is the mass of
  the PCH bodies parsed before its definition (out-of-class definitions count where they are written): bodies of
  inlines nobody uses count, bodies after it do not. A class's compiler-generated ??_G has its offset at the
  class's end (after its in-class bodies), so an unused in-class constructor or copy constructor moves it later.
* Emission. A PCH inline used by the unit comes out right behind the main-stream function whose cumulative mass
  first passes the inline's offset, or behind its first user if that comes later: max(first use, threshold). The
  threshold does not depend on the use (an inline used in the unit's first function and one used in its tenth come
  out at the same place), several inlines of one class come out spaced by their own masses, and a threshold past
  the unit's last function falls among the template instances, which keep counting on the main side (the "lag
  behind the instances"). A later #include that parses new inline bodies adds their mass on the main side, so a
  large one empties the queue (the "flush").
* Without a .pch, or in a unit that USES one, both streams are one and an inline comes out behind its first user.
* Reading a real unit: a lagging inline's place gives an inequality on (PCH mass ahead of it) - (main mass ahead
  of the place); `sweep` puts K one-line pads ahead (a "pad" = `inline int f(int a){return a*K;}`, the unit
  pchorder.py's weights use) and finds the K window in which the object has the client's order; `weigh` reads the
  pad weight of include lines moved first. One K window for every lagging inline means a uniform deficit ahead
  of them (an include missing or in another order); disjoint windows for two inlines of one class mean the mass
  BETWEEN them differs (another text of that header), which no include order supplies.
Template instances (measured, not a predictor): they come out after the unit's functions in rounds; inside a round
class-template members follow the order their classes were instantiated, then declaration order, whatever order the
code references them in (`check` tests it); member-template instances of a non-template class come after the
class-template members of their round. Not modelled: what puts a template constructor's callees a round early
(unique_design_id_lookup's basic_ios() / basic_iostream(sb*)), the per-type place of a class template's member
template (unknown_79d250's Get_Value_Map<T> before, in the client after, its hashtable<T>'s find_or_insert / erase:
neither member order nor completing hash_map<T> early moves it) and the creation order of a no-PCH unit's virtual
groups (encode: in-class constructors give ~R ??_GR U4 U8 ??_GLeaf ~Leaf ??_GComp ~Comp, ours, in every placement
of the constructors and ~R; only implicit constructors give the client's ??_GLeaf ??_GComp ~Leaf ~Comp).
"""
import argparse
import atexit
import bisect
import json
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path[:0] = [HERE, os.path.join(REPO, 'tools', 're')]
from objmatch import CoffObject  # noqa: E402

WORK = os.path.join(REPO, '.work', 'lagmodel')
SYN_FLAGS = '/nologo /c /MT /W3 /O2 /Ob2 /GX /D NDEBUG /D WIN32 /D _WINDOWS'


# ------------------------------------------------------------------------------------------------------ the model
def predict(pch, main):
    """The emission order of a /YX creator's functions under the model.

    pch:  [(name, mass)] the PCH stream's bodies in parse order (used or not).
    main: [(name, mass, uses)] the main stream's own functions in parse order; uses names PCH inlines it references.
    Returns the names in object order: each main function, and behind it the PCH inlines whose turn has come.
    A PCH inline nobody uses is not emitted. Ties keep PCH order."""
    offset, total = {}, 0
    for name, mass in pch:
        offset[name] = total
        total += mass
    first_use = {}
    for j, (_, _, uses) in enumerate(main):
        for u in uses:
            first_use.setdefault(u, j)
    cum, out, done = 0, [], set()
    pending = [n for n, _ in pch if n in first_use]
    for j, (name, mass, _) in enumerate(main):
        out.append(name)
        cum += mass
        for n in pending:
            if n not in done and first_use[n] <= j and offset[n] < cum:
                out.append(n)
                done.add(n)
    out += [n for n in pending if n not in done]
    return out


# --------------------------------------------------------------------------------------------- the host compiler
def vc6_root():
    import vc6config
    return vc6config.load()['vc6_root']


def cl_env():
    root = vc6_root()
    e = dict(os.environ)
    e['PATH'] = os.path.join(root, 'Common', 'msdev98', 'BIN') + ';' + os.path.join(root, 'VC98', 'BIN') + ';' + e['PATH']
    e['INCLUDE'] = os.path.join(root, 'VC98', 'ATL', 'INCLUDE') + ';' + os.path.join(root, 'VC98', 'INCLUDE') + ';' + os.path.join(root, 'VC98', 'MFC', 'INCLUDE')
    e['LIB'] = os.path.join(root, 'VC98', 'LIB')
    # a TMP of this process's own: VC6 names its intermediate files in TMP, and these runs of cl outside the
    # machine lock beside a build or verify in the shared TEMP failed its cl with C1083 (run 2026-12-13, IM4)
    # (a short path: VC6 fails a long TMP with C1076 / C1001 on heavy units)
    t = os.path.join(os.environ.get('TEMP') or os.environ.get('TMP') or WORK, 'lm%d' % os.getpid())
    if not os.path.isdir(t):
        os.makedirs(t)
        atexit.register(shutil.rmtree, t, True)
    e['TMP'] = e['TEMP'] = t
    return e


def object_order(path):
    """[(name, own, size)] in object order (section, then offset); own = not a COMDAT that the linker may fold."""
    o = CoffObject(path)
    return [(n, o.own(sec), b - a) for n, sec, a, b in sorted(o.functions(), key=lambda f: (f[1], f[2]))]


def compile_files(tag, files, cpp, flags, base=SYN_FLAGS):
    """Write files into .work/lagmodel/<tag>, compile cpp there, return the object's function names in order."""
    d = os.path.join(WORK, tag)
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    for fn, text in files.items():
        open(os.path.join(d, fn), 'w', newline='\n').write(text)
    r = subprocess.run(f'cl {base} {flags} {cpp}', cwd=d, env=cl_env(), capture_output=True, text=True, shell=True)
    obj = os.path.join(d, cpp[:-4] + '.obj')
    if not os.path.exists(obj):
        raise RuntimeError(r.stdout[-2000:] + r.stderr[-1000:])
    return [n for n, _, _ in object_order(obj)]


def short(name):
    return name[1:].split('@@')[0] if name.startswith('?') else name.lstrip('_')


# -------------------------------------------------------------------------------------------- synthetic checks
def pads(n, body='return a*%d;', tag='p'):
    return ''.join('inline int %s%d(int a){%s}\n' % (tag, k, body % k) for k in range(n))


M1 = 'int m1(int a){ return ext(a+x)+ext(a*x)+ext(x); }'
M2 = 'int m2(int a){ return ext(a-x)+ext(x*3); }'


def header(before='', members=M1, after=''):
    return '#ifndef H_H\n#define H_H\nint ext(int);\n%s\nstruct C { int x; %s };\n%s#endif\n' % (before, members, after)


def unit(n=120, uses=(('m1', 0),), body='ext(a+%d);', include_at=None):
    out = '#include "h.h"\n'
    for k in range(n):
        if include_at is not None and k == include_at:
            out += '#include "h2.h"\n'
        extra = ''.join(' typedef int (C::*T%s)(int); static T%s p%s; p%s = &C::%s;' % (m, m, m, m, m)
                        for m, u in uses if u == k)
        out += 'int f%d(int a){ %s%s return 0; }\n' % (k, body % k, extra)
    return out


def emitted_after(order, name):
    """Index of the plain function f<k> the first symbol starting with name follows (-1: none before it)."""
    names = [short(n) for n in order]
    i = next(i for i, n in enumerate(names) if n.startswith(name))
    prev = [int(n[1:]) for n in names[:i] if n[:1] == 'f' and n[1:].isdigit()]
    return prev[-1] if prev else -1


def syn(tag, h, c, flags='/YX', extra_files=None):
    files = {'h.h': h, 'a.cpp': c}
    files.update(extra_files or {})
    return compile_files(tag, files, 'a.cpp', flags)


def check():
    """The model's rules on the host compiler. Returns [(rule, ok, detail)]."""
    res = []

    def t(rule, ok, detail):
        res.append((rule, bool(ok), detail))

    at = {}
    for n in (0, 10, 40, 80):
        at[n] = emitted_after(syn(f'pads{n}', header(pads(n)), unit()), 'm1')
    t('threshold grows with the PCH mass ahead', at[0] < at[10] < at[40] < at[80], at)
    slope = (at[80] - at[0]) / 80.0
    pred40 = round(at[0] + 40 * slope)
    t('threshold is linear in the mass ahead (40 pads from the 0/80 fit, +-1)', abs(pred40 - at[40]) <= 1,
      (pred40, at[40]))
    nopch = emitted_after(syn('nopch', header(pads(40)), unit(uses=(('m1', 5),)), flags=''), 'm1')
    t('without /YX an inline follows its first user', nopch == 5, nopch)
    uses = {u: emitted_after(syn(f'use{u}', header(pads(40)), unit(uses=(('m1', u),))), 'm1') for u in (0, 20, 60)}
    t('emission = max(first use, threshold): independent of an earlier use', uses[0] == uses[20] == at[40]
      and uses[60] == 60, uses)
    after = emitted_after(syn('padsafter', header('', M1, pads(40)), unit()), 'm1')
    t('bodies after the inline do not count', after == at[0], (after, at[0]))
    o = syn('chain', header(pads(40), M1 + ' ' + M2), unit(uses=(('m1', 0), ('m2', 0))))
    o2 = syn('chain2', header(pads(40), M1 + ' ' + M2), unit(uses=(('m2', 0),)))
    t('members of a class chain by their own masses; an unused one still counts',
      emitted_after(o, 'm1') == at[40] < emitted_after(o, 'm2') == emitted_after(o2, 'm2'),
      (emitted_after(o, 'm1'), emitted_after(o, 'm2'), emitted_after(o2, 'm2')))
    big = emitted_after(syn('pads3', header(pads(40, 'ext(a); ext(%d); return a*3;')), unit()), 'm1')
    dead = emitted_after(syn('padsdead', header(pads(40, 'if (0) { ext(a); ext(%d); } return a*3;')), unit()), 'm1')
    t('mass is IL: bigger bodies weigh more, dead code counts', big > at[40] and dead > at[40], (big, dead, at[40]))
    lag = {}
    for form, body in (('plain', 'ext(a+%d);'), ('comment', '/*' + 'x' * 200 + '*/ ext(a+%d);'),
                       ('names', 'int ' + 'v' * 120 + ' = ext(a+%d); ext(' + 'v' * 120 + ');'),
                       ('shortnames', 'int v = ext(a+%d); ext(v);'), ('decls', 'int b,c,d,e,g; ext(a+%d);'),
                       ('inlined', 'q(a+%d);')):
        h = header(pads(40)) + 'inline int q(int a){ return ext(a)+ext(a+1)+ext(a+2); }\n'
        lag[form] = emitted_after(syn('main_' + form, h, unit(body=body)), 'm1')
    t('main mass ignores comments, name length, plain declarations and inlined callees',
      lag['plain'] == lag['comment'] == lag['decls'] == lag['inlined'] and lag['names'] == lag['shortnames'], lag)
    h2 = {'h2.h': '#ifndef H2\n#define H2\n' + pads(60, tag='z') + '#endif\n'}
    flush = emitted_after(syn('flush', header(pads(80)), unit(include_at=10), extra_files=h2), 'm1')
    t('a later include adds its inline bodies on the main side (the flush)', flush < at[80], (flush, at[80]))
    tpl = ('template <class T> struct V { T *p; int n; V():p(0),n(0){} virtual ~V(){ delete [] p; } '
           'virtual int Add(T x){ p[n++]=x; return n; } };\n')
    c = unit(n=20).replace('int f3(int a){ ', 'int f3(int a){ V<int> v; v.Add(a); ')
    o = syn('tpl', header(tpl + pads(400)), c)
    im1 = next(i for i, n in enumerate(o) if short(n).startswith('m1'))
    t('a threshold past the last function falls behind the template instances',
      im1 > max(i for i, n in enumerate(o) if '?$V@' in n), [short(n)[:12] for n in o[-6:]])
    vc = 'struct C { int x; C(int a); %s virtual ~C(){ ext(x); } virtual int g(){ return ext(x+1); } ' + M1 + ' };'
    hv = '#ifndef H_H\n#define H_H\nint ext(int);\n' + pads(10) + vc + '\n#endif\n'
    cv = '#include "h.h"\nC::C(int a){ x = a; }\n' + unit(n=40).split('\n', 1)[1]
    g0 = syn('vg', hv % '', cv)
    g1 = syn('vgcc', hv % 'C(const C &o){ x = o.x; }', cv)
    t('??_G lags with the in-class virtuals; an unused in-class copy constructor moves it later',
      emitted_after(g1, '?_GC') > emitted_after(g0, '?_GC') and emitted_after(g0, '?_GC') >= emitted_after(g0, 'g@C'),
      (emitted_after(g0, 'g@C'), emitted_after(g0, '?_GC'), emitted_after(g1, '?_GC')))
    big = 'ext(v+%d)+ext(2)+ext(3)+ext(4)+ext(5)+ext(6)+ext(7)+ext(8)+ext(9)'
    tw = ('int ext(int);\n#pragma inline_depth(0)\n'
          'template <class T> struct A { T v; int a1(){ return %s; } int a2(){ return %s; } };\n'
          'template <class T> struct B { T v; int b1(){ return %s; } int b2(){ return %s; } };\n'
          % (big % 1, big % 2, big % 3, big % 4))
    use = 'int f0(int x){ return gb.b2() + ga.a2() + gb.b1() + ga.a1(); }\n'
    oa = [short(n)[:2] for n in compile_files('waveA', {'a.cpp': tw + 'A<int> ga; B<int> gb;\n' + use}, 'a.cpp', '')]
    ob = [short(n)[:2] for n in compile_files('waveB', {'a.cpp': tw + 'B<int> gb; A<int> ga;\n' + use}, 'a.cpp', '')]
    t('inside a round, class-template members follow class instantiation order, then declaration order',
      oa[-4:] == ['a1', 'a2', 'b1', 'b2'] and ob[-4:] == ['b1', 'b2', 'a1', 'a2'], (oa[-4:], ob[-4:]))
    # the pure model against the compiler: masses fitted from two runs predict a third
    f_mass = 1.0
    p_mass = (at[80] - at[0]) / 80.0
    c0 = at[0] + 0.5
    pch = [('pad', c0 + 40 * p_mass), ('m1', 1)]
    main = [('f%d' % k, f_mass, ['m1'] if k == 0 else []) for k in range(120)]
    got = predict(pch, main)
    t('predict() reproduces the compiler within one function (40 pads, masses fitted on 0 and 80)',
      abs(got.index('m1') - 1 - at[40]) <= 1, (got.index('m1') - 1, at[40]))
    return res


# ------------------------------------------------------------------------------------------------- real units
def unit_flags(path, first_includes=()):
    import libdefs
    f = libdefs.FILE_FLAGS.get(('app', os.path.basename(path).lower()), libdefs.LIB_FLAGS['app'])
    d = ' '.join('/D ' + x for x in libdefs.APP_LIBS['app']['defines'])
    inc = list(first_includes) + [os.path.dirname(path)] + libdefs.tree_includes() + [os.path.join(REPO, 'app')]
    return f + ' ' + d + ' ' + ' '.join('/I"%s"' % p for p in inc)


def compile_unit(path, text, tag, extra='', first_includes=()):
    """Compile a variant text of an app unit beside a copy (its quoted includes resolve from the unit's folder,
    which is on /I first, after first_includes: folders of header variants); return the object path. __FILE__
    differs from the build's: read the order only."""
    d = os.path.join(WORK, 'units')
    os.makedirs(d, exist_ok=True)
    src = os.path.join(d, tag + '.cpp')
    open(src, 'w', newline='\n').write(text)
    obj = os.path.join(d, tag + '.obj')
    for p in (obj, os.path.join(d, tag + '.pch')):
        if os.path.exists(p):
            os.remove(p)
    cmd = 'cl %s %s /Fo"%s" /Fp"%s" "%s"' % (unit_flags(path, first_includes), extra, obj, os.path.join(d, tag + '.pch'), src)
    r = subprocess.run(cmd, cwd=d, env=cl_env(), capture_output=True, text=True, shell=True)
    if not os.path.exists(obj):
        raise RuntimeError(r.stdout[-2000:] + r.stderr[-1000:])
    return obj


def client_addresses():
    out = {}
    for e in json.load(open(os.path.join(REPO, 'docs', 'data', 'symbols.json'))):
        if e.get('kind') != 'thunk' and e.get('symbol'):
            out.setdefault(e['symbol'], []).append(int(e['address'], 16))
    return out


def out_of_order(rows, addresses):
    """Names outside the longest increasing run of client addresses, inside the unit's window (fnorder's rule: a
    symbol with one client address there takes part)."""
    owns = [addresses.get(n, []) for n, own, _ in rows if own]
    owns = [a[0] for a in owns if len(a) == 1]
    if not owns:
        return []
    lo, hi = min(owns), max(owns) + 0x4000
    seq = []
    for n, _, _ in rows:
        a = [x for x in addresses.get(n, []) if lo <= x < hi]
        if len(a) == 1:
            seq.append((n, a[0]))
    tails, prev = [], [None] * len(seq)
    for i, (_, x) in enumerate(seq):
        j = bisect.bisect_left([seq[k][1] for k in tails], x)
        prev[i] = tails[j - 1] if j else None
        if j == len(tails):
            tails.append(i)
        else:
            tails[j] = i
    keep, i = set(), tails[-1] if tails else None
    while i is not None:
        keep.add(i)
        i = prev[i]
    return [seq[i][0] for i in range(len(seq)) if i not in keep]


def with_pads(text, k, before=None, padpath=None):
    lines = text.split('\n')
    if before:
        j = next(i for i, l in enumerate(lines) if l.startswith(before))
    else:
        j = next(i for i, l in enumerate(lines) if l.startswith('#include'))
    if k:
        lines.insert(j, '#include "%s"' % padpath.replace('\\', '/'))
    return '\n'.join(lines)


def write_pads(k):
    d = os.path.join(WORK, 'units')
    os.makedirs(d, exist_ok=True)
    p = os.path.join(d, 'lagpad%d.h' % k)
    open(p, 'w').write('#ifndef LAGPAD%d_H\n#define LAGPAD%d_H\n' % (k, k) + pads(k, tag='lagpad%d_' % k) + '#endif\n')
    return p


def placement(rows, watch):
    """{w: (index in object, index of the own function it follows)} for the first symbol containing w."""
    own, res = -1, {}
    for i, (n, o, _) in enumerate(rows):
        if o:
            own += 1
        for w in watch:
            if w in n and w not in res:
                res[w] = (i, own)
    return res


def cmd_order(a):
    addrs = client_addresses()
    path = os.path.abspath(a.unit)
    rows = object_order(compile_unit(path, open(path).read(), os.path.basename(path)[:-4] + '__order'))
    bad = set(out_of_order(rows, addrs))
    for i, (n, own, size) in enumerate(rows):
        print('%3d %-3s %-9s %5d %s%s' % (i, 'own' if own else 'cd', ' '.join('%X' % x for x in addrs.get(n, [])[:2]),
                                         size, n[:100], '  <- out of order' if n in bad else ''))


def cmd_sweep(a):
    addrs = client_addresses()
    path = os.path.abspath(a.unit)
    text = open(path).read()
    stem = os.path.basename(path)[:-4]
    watch = a.watch.split(',') if a.watch else []
    fits = []
    for k in [int(x) for x in a.ks.split(',')]:
        obj = compile_unit(path, with_pads(text, k, a.before, write_pads(k)), f'{stem}__k{k}')
        rows = object_order(obj)
        bad = out_of_order(rows, addrs)
        pl = placement(rows, watch)
        if not bad:
            fits.append(k)
        print(k, len(bad), ' '.join('%s@own%d' % (w, pl[w][1]) for w in watch if w in pl),
              ' '.join(b[:40] for b in bad[:6]), flush=True)
    print('fit (0 out of order):', fits or 'none')


def cmd_weigh(a):
    addrs = client_addresses()
    path = os.path.abspath(a.unit)
    text = open(path).read()
    stem = os.path.basename(path)[:-4]
    for gi, grp in enumerate(a.groups.split(',')):
        lines = text.split('\n')
        moved = []
        for h in [h for h in grp.split('|') if h]:
            i = next(i for i, l in enumerate(lines) if l.startswith('#include') and h in l)
            moved.append(lines.pop(i))
        j = next(i for i, l in enumerate(lines) if l.startswith('#include'))
        lines[j:j] = moved
        rows = object_order(compile_unit(path, '\n'.join(lines), f'{stem}__w{gi}'))
        bad = out_of_order(rows, addrs)
        pl = placement(rows, [a.watch]) if a.watch else {}
        print(grp or '(as is)', 'out of order', len(bad), '%s@own%d' % (a.watch, pl[a.watch][1]) if pl else '',
              ' '.join(b[:40] for b in bad[:6]), flush=True)


def include_moves(text):
    """(label, text) for every one of the unit's own leading #include lines moved to every earlier include slot."""
    lines = text.split('\n')
    inc = [i for i, l in enumerate(lines) if l.startswith('#include')]
    out = []
    for a in range(len(inc)):
        for b in range(a):
            L = list(lines)
            moved = L.pop(inc[a])
            L.insert(inc[b], moved)
            out.append(('%s before %s' % (lines[inc[a]][9:].strip(), lines[inc[b]][9:].strip()), '\n'.join(L)))
    return out


def landing(rows, names, addresses=None):
    """{name: (index in object, index of the own function it follows (-1: none), the symbol just before it, the
    client address of the nearest earlier row that has exactly one)} for each of NAMES the object holds: where a
    symbol lands, for the reorder report."""
    want, own, res, last_addr = set(names), -1, {}, None
    for i, (n, o, _) in enumerate(rows):
        if n in want and n not in res:
            res[n] = (i, own, rows[i - 1][0] if i else None, last_addr)
        if o:
            own += 1
        a = (addresses or {}).get(n, [])
        if len(a) == 1:
            last_addr = a[0]
    return res


def move_report(base_bad, bad):
    """(fixed, broken) for one candidate: the out-of-order names a move puts in order, and those it puts out of
    order, each in the order of the list they come from."""
    b0, b1 = set(base_bad), set(bad)
    return [n for n in base_bad if n not in b1], [n for n in bad if n not in b0]


def format_move(label, base_bad, bad, rows, addresses, width=40):
    """One report line for a move: label, fixed / broken / left counts, then each fixed or broken symbol and the
    place it lands (`@own<k>` behind the k-th own function, `after <client address of the previous placed row>`)."""
    fixed, broken = move_report(base_bad, bad)
    land = landing(rows, fixed + broken, addresses)
    parts = []
    for tag, names in (('+', fixed), ('-', broken)):
        for n in names:
            i, own, _, prev = land.get(n, (None, None, None, None))
            parts.append('%s%s@own%s%s' % (tag, short(n)[:width], own, ' after %X' % prev if prev else ''))
    return '%-60s fixed %d broken %d left %d  %s' % (label, len(fixed), len(broken), len(bad), ' '.join(parts))


def cmd_reorder(a):
    addrs = client_addresses()
    path = os.path.abspath(a.unit)
    text = open(a.text).read() if a.text else open(path).read()
    stem = os.path.basename(path)[:-4]

    def order_of(t, tag):
        rows = object_order(compile_unit(path, t, tag))
        return rows, out_of_order(rows, addrs)

    rows0, base = order_of(text, f'{stem}__r')
    print('as is: %d out of order %s' % (len(base), ' '.join(short(b)[:40] for b in base)), flush=True)
    better = []
    for i, (label, t) in enumerate(include_moves(text)):
        try:
            rows, bad = order_of(t, f'{stem}__r{i}')
        except RuntimeError:
            print('%-60s does not compile' % label)
            continue
        fixed, broken = move_report(base, bad)
        if len(bad) < len(base):
            better.append((label, t, bad))
        if len(bad) < len(base) or (a.partial and fixed) or a.all:
            print(format_move(label, base, bad, rows, addrs), flush=True)
    if a.depth > 1:
        for j, (label1, t1, bad1) in enumerate(better):
            for i, (label2, t2) in enumerate(include_moves(t1)):
                try:
                    rows, bad = order_of(t2, f'{stem}__r{j}_{i}')
                except RuntimeError:
                    continue
                if len(bad) < len(bad1):
                    print(format_move('%s; %s' % (label1, label2), base, bad, rows, addrs), flush=True)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    s = p.add_subparsers(dest='cmd', required=True)
    s.add_parser('check')
    o = s.add_parser('order')
    o.add_argument('unit')
    w = s.add_parser('sweep')
    w.add_argument('unit')
    w.add_argument('ks')
    w.add_argument('--before', help='insert the pads before the line that starts with this (default: the first #include)')
    w.add_argument('--watch', help='symbols (substrings) whose place to print')
    g = s.add_parser('weigh')
    g.add_argument('unit')
    g.add_argument('groups', help="include groups to move first: 'a.h|b.h,c.h' (an empty group: as is)")
    g.add_argument('--watch')
    r = s.add_parser('reorder')
    r.add_argument('unit')
    r.add_argument('--all', action='store_true', help='print every move, not only those with fewer out of order')
    r.add_argument('--partial', action='store_true', help='print also the moves that fix some and break as many')
    r.add_argument('--text', help='start from this variant text of UNIT (its flags and folder stay UNIT\'s)')
    r.add_argument('--depth', type=int, default=1, help='2: every move again on top of each move with fewer out of order')
    a = p.parse_args()
    if a.cmd == 'check':
        bad = 0
        for rule, ok, detail in check():
            bad += not ok
            print('%-4s %s  %s' % ('ok' if ok else 'FAIL', rule, detail))
        sys.exit(1 if bad else 0)
    {'order': cmd_order, 'sweep': cmd_sweep, 'weigh': cmd_weigh, 'reorder': cmd_reorder}[a.cmd](a)


if __name__ == '__main__':
    main()
