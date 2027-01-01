"""The order VC6 (12.00.8804: C1XX.DLL, C2.DLL) emits a unit's functions in, read out of the compiler, and what the
client's order says about the source with it. Replaces lagmodel.py's 13 measured rules by the two that produce them.
Host VC6 only; plain cl runs in .work/emitorder, no machine lock, no E:. Changes nothing in the VC6 install.

    python tools/vc6/emitorder.py check [N] [--seed S]   both rules on N random template programs, each with its nulls
    python tools/vc6/emitorder.py predict UNIT.cpp...    our object's order from the bodies' offsets, against the object
    python tools/vc6/emitorder.py client UNIT.cpp...     which bodies the client parsed in another order than we do, the
                                                         window each needs, and for a header inline of a /YX creator how
                                                         many bytes of IL its precompiled header has more or fewer
    python tools/vc6/emitorder.py bodies UNIT.cpp [TEXT] the bodies in parse order, each with the bodies that name it
        --flags=-YX        added to the unit's own flags
        --text FILE        compile FILE's text as the unit (a variant; the tree is not touched)
        --include DIR      a folder of header variants, searched first (repeatable; "shared/x.h" is DIR/shared/x.h)

RULE 1, THE BACK END (read: C2.DLL 0x107657E2, the loop over functions; 0x1073227E, the list's insertion).
C1XX writes each body it parses to the IL file "ex" and the body's offset there into the symbol file "gl". C2 keeps the
functions in one list, ascending by that offset (equal offsets: the later symbol first), and repeats:
    take the FIRST function of the list that is needed and not yet emitted; emit it; everything its final code refers to
    is needed from now on, through data too (a vtable's slots, a static's initialiser, the unwind code). A reference the
    optimiser drops afterwards can still have counted: `predict` cannot see it in the object (6 of 29,720 functions).
Needed from the start (bit 0x20 of the symbol's flags): external functions that are not inline, and the initialisers.
So an inline comes out right behind its first user when its body was parsed earlier, else where its own body stands.
The "creator lag" is this rule: in a unit that CREATES its .pch the bodies of the precompiled part have offsets of the
.pch's own stream, those behind it start again at 0, and the two are compared as if they were one file.
lagmodel.py's "mass" is bytes of "ex"; its max(first use, threshold) is the rule for one function.

RULE 2, THE FRONT END (read: C1XX.DLL 0x10410949, the source of tokens when a stream ends; 0x10410C02 the class walk;
0x10442A2F a work item; 0x1043D153 the work list; 0x1041DCA1, who joins it). When a body is parsed (its place in "ex"):
* a function outside templates: at its definition. In-class bodies: behind the outermost class, in declaration order.
* an implicit member (constructor, destructor, operator=, ??_G): behind the body that first needs it, once the pending
  streams are empty. ??_G is needed where the first constructor or destructor BODY of the class is parsed: with one in
  the class, at the class's end; with only implicit ones, or a constructor that is a member template, late.
* template instances: at the end of the unit. Repeat until nothing is left:
    (a) waves: every member defined INSIDE its class template that has been named and has no body yet, by class (the
        order in which instantiation of the classes STARTED: vector<T> ahead of its allocator<T>), then by declaration;
        what these bodies name waits for the next wave;
    (b) when a wave is empty, the work list once, first in first out: a function template's instance (joined when it was
        first deduced), or a class (joined when it was instantiated, or again when a written body names a member of it,
        or when a member defined outside it is parsed): its named members defined OUTSIDE the class, in declaration order.
  In one body all new instances join while it is parsed; members of classes that exist join when it is written.
How to use it: `client` names a body and its window. Later than ours by a wave: nothing outside a template may name it (a
wrapper one level deeper does). Class A ahead of B: something completes A earlier. A member ahead of a function
template's instance: its class must be complete before that instance is deduced.

BYTES OF IL (measured 2027-01-01, inpkeys): a reference to a symbol costs 2 bytes while its index is below 0x8000 and 4 from
there on, so only in a unit near 32,768 symbols does a declaration without a body move an offset. A line record takes 3 bytes
up to line 127, 5 from line 128. The length of the source path and of %TEMP% moves none.

MEASURED (2026-12-22). Rule 1: 683 app units, 29,720 functions, 6 out of place (the offset alone 3,935, shuffled offsets
22,209). Rule 2: 600 of 600 random programs no version of the rule had seen (`check 600 --seed 10000`; its nulls: one
member at a time 408, the work list last in first out 7). The implicit members and the class order by START are read
and seen in real units and small tests, not covered by `check`: rule 2 is not proven on whole units.
INFERRED: that the client's functions refer to what ours do (`client` uses our references); that a symbol without a
client address is emitted when the rule asks for it.
NOT THREAD-SAFE: compile_unit names its folders after the process; run variants with include folders in processes of their own.
NOT MODELLED: bodies parsed inside a namespace, explicit instantiation, a unit that uses another's .pch, local classes.
"""
import argparse
import bisect
import contextlib
import heapq
import os
import random
import re
import shutil
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path[:0] = [HERE, os.path.join(REPO, 'tools', 're')]
import lagmodel  # noqa: E402
from objmatch import CoffObject  # noqa: E402

WORK = os.path.join(REPO, '.work', 'emitorder')
NEEDED, IN_PCH = 0x20, 0x01

# ------------------------------------------------------------------------------ keeping the IL files between the passes
# CL runs C1XX, then C2, and deletes the IL files between them. A stand-in C2.DLL beside a COPY of the compiler copies
# them to %ILDUMP% and calls the real one.
PROXY = r'''
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef int (__stdcall *PASS)(int, char **, void *);
typedef void (__stdcall *ABORT)(int);
__declspec(dllexport) int __stdcall InvokeCompilerPass(int argc, char **argv, void *x)
{
	static char *kinds[] = { "gl", "ex", 0 };
	char path[MAX_PATH], from[MAX_PATH], to[MAX_PATH], *dump = getenv("ILDUMP");
	int i, k;
	for (i = 0; dump && i < argc; i++) if (argv[i] && !strncmp(argv[i], "-il", 3)) {
		char *base = argv[i][3] ? argv[i] + 3 : argv[i + 1];
		for (k = 0; kinds[k]; k++) {
			sprintf(from, "%s%s", base, kinds[k]);
			sprintf(to, "%s\\il.%s", dump, kinds[k]);
			CopyFile(from, to, FALSE);
		}
	}
	GetModuleFileName(GetModuleHandle("C2.DLL"), path, MAX_PATH);
	strcpy(strrchr(path, '\\') + 1, "C2X.DLL");
	return ((PASS)GetProcAddress(LoadLibrary(path), "_InvokeCompilerPass@12"))(argc, argv, x);
}
__declspec(dllexport) void __stdcall AbortCompilerPass(int a)
{
	HMODULE h = GetModuleHandle("C2X.DLL");
	if (h) ((ABORT)GetProcAddress(h, "_AbortCompilerPass@4"))(a);
}
'''


def compiler():
    """The folder of the compiler copy with the stand-in C2.DLL; made on first use, each process in folders of its
    own, so that runs started side by side in a fresh tree do not write into each other's."""
    d = os.path.join(WORK, 'bin')
    if os.path.exists(os.path.join(d, 'C2.DLL')):
        return d
    src = os.path.join(lagmodel.vc6_root(), 'VC98', 'BIN')
    tmp = f'{d}.new{os.getpid()}'
    shutil.rmtree(tmp, ignore_errors=True)
    os.makedirs(tmp)
    for f in os.listdir(src):
        if f.lower().endswith(('.exe', '.dll', '.err')):
            shutil.copy(os.path.join(src, f), os.path.join(tmp, 'C2X.DLL' if f.lower() == 'c2.dll' else f))
    p = os.path.join(WORK, f'proxy{os.getpid()}')
    os.makedirs(p, exist_ok=True)
    open(os.path.join(p, 'proxy.c'), 'w').write(PROXY)
    open(os.path.join(p, 'proxy.def'), 'w').write('LIBRARY C2\n')
    r = subprocess.run('cl /nologo /LD /MT proxy.c proxy.def /FeC2.DLL', cwd=p, env=lagmodel.cl_env(),
                       capture_output=True, text=True, shell=True)
    if r.returncode:
        raise RuntimeError(r.stdout + r.stderr)
    shutil.copy(os.path.join(p, 'C2.DLL'), tmp)
    shutil.rmtree(p, ignore_errors=True)
    try:
        os.rename(tmp, d)
    except OSError:     # another run finished its copy first: use that one
        if not os.path.exists(os.path.join(d, 'C2.DLL')):
            raise
        shutil.rmtree(tmp, ignore_errors=True)
    return d


@contextlib.contextmanager
def keeping_il(folder):
    """cl runs of lagmodel inside this block use the compiler copy and leave their IL files in FOLDER."""
    bin_, plain = compiler(), lagmodel.cl_env

    def env():
        e = plain()
        e['PATH'] = bin_ + ';' + e['PATH']
        e['ILDUMP'] = folder
        return e
    os.makedirs(folder, exist_ok=True)
    for f in ('il.gl', 'il.ex'):
        if os.path.exists(os.path.join(folder, f)):
            os.remove(os.path.join(folder, f))
    lagmodel.cl_env = env
    try:
        yield
    finally:
        lagmodel.cl_env = plain


# ---------------------------------------------------------------------------------------------------- the symbol file
def _num(b, i):
    return (struct.unpack_from('<i', b, i + 1)[0], i + 5) if b[i] == 0x80 else (struct.unpack_from('<b', b, i)[0], i + 1)


def _num16(b, i):
    return (struct.unpack_from('<h', b, i + 1)[0], i + 3) if b[i] == 0x80 else (struct.unpack_from('<b', b, i)[0], i + 1)


def _flags(b, i):
    v = b[i] | b[i + 1] << 8
    return (v | b[i + 2] << 16 | b[i + 3] << 24, i + 4) if b[i + 1] & 0x80 else (v, i + 2)


SYMBOL = re.compile(rb'\x0e((?:.[\0-\x7f])|(?:.[\x80-\xff]..))\0([\x21-\x7e]+)\0', re.S)


def read_gl(data):
    """[(name, index bytes, offset of the body in "ex", flags)] of the functions with a body, in the file's order
    (C2.DLL 0x1073268C reads them)."""
    out = []
    for m in SYMBOL.finditer(data):
        i = m.end() + 3
        try:
            if data[i] > 15 or data[m.end()] < 0x80:
                continue
            _, i = _num(data, i + 1)
            kind, i = _flags(data, i)
            if kind & 0x180:            # inline assembly: one more field
                i += 2
            at, i = _num(data, i)
            _, i = _num(data, i)
            _, i = _num16(data, i)
            fl, i = _flags(data, i)
        except (struct.error, IndexError):
            continue
        out.append((m[2].decode('latin1'), m[1], at, fl))
    return out


def reference_graph(o):
    """({function: functions its code, or the data and unwind code it reaches, refers to}, the initialisers) of a
    CoffObject."""
    by_section = {}
    for s in o.symbols:
        if s['section'] > 0 and not s['name'].startswith('.') and (
                s['class'] in (2, 3) or o.sections[s['section'] - 1]['name'].startswith('.text$')):
            by_section.setdefault(s['section'] - 1, []).append(s)
    functions = o.functions()
    names = {f[0] for f in functions}

    def extent(s):
        sec = s['section'] - 1
        after = [x['value'] for x in by_section.get(sec, []) if x['value'] > s['value']]
        return sec, s['value'], min(after) if after else o.sections[sec]['size']

    def reach(sec, a, b, seen):
        out = set()
        for va, index, _ in o.sections[sec]['relocs']:
            if not a <= va < b:
                continue
            s = o.symbol_at(index)
            if s is None:
                continue
            n = s['name']
            if n.startswith('??_E') and n not in names:       # a weak external for ??_G
                n = '??_G' + n[4:]
            if n in names:
                out.add(n)
            elif s['section'] > 0 and s['index'] not in seen:
                seen.add(s['index'])
                out |= reach(*extent(s), seen)
        return out
    start = [o.symbol_at(x)['name'] for s in o.sections if s['name'].startswith('.CRT') for _, x, _ in s['relocs']]
    return {n: reach(sec, a, b, set()) for n, sec, a, b in functions}, [n for n in start if n in names]


# ------------------------------------------------------------------------------------------------- rule 1: the back end
def emit(offsets, refs, needed):
    """Rule 1. offsets: {name: sort key}; refs: {name: names}; needed: names. Returns the order of emission."""
    out, done, heap, queued = [], set(), [], set()

    def need(n):
        if n in offsets and n not in queued:
            queued.add(n)
            heapq.heappush(heap, (offsets[n], n))
    for n in needed:
        need(n)
    while heap:
        _, n = heapq.heappop(heap)
        if n not in done:
            done.add(n)
            out.append(n)
            for x in sorted(refs.get(n, ())):
                need(x)
    return out


def misplaced(real, predicted):
    """How many functions of REAL stand outside the longest run PREDICTED has in the same order, or are missing."""
    at = {n: i for i, n in enumerate(predicted)}
    seq, tails = [at[n] for n in real if n in at], []
    for x in seq:
        j = bisect.bisect_left(tails, x)
        tails[j:j + 1] = [x]
    return len(real) - len(tails)


class Unit:
    """One compiled unit: its object order, each function's body offset and flags, and who refers to whom."""

    def __init__(self, folder, obj):
        self.folder, self.obj = folder, obj
        self.rows = lagmodel.object_order(obj)
        self.real = [n for n, _, _ in self.rows]
        self.gl = read_gl(open(os.path.join(folder, 'il.gl'), 'rb').read())
        table = {}
        for i, (n, _, at, fl) in enumerate(self.gl):
            table[n] = ((at, -i), fl)
        find = {n: table.get(n) or table.get(n[1:] if n.startswith('_') else n) for n in self.real}
        self.unknown = [n for n, v in find.items() if v is None]
        self.at = {n: v[0] for n, v in find.items() if v}
        self.flags = {n: v[1] for n, v in find.items() if v}
        self.refs, start = reference_graph(CoffObject(obj))
        self.needed = [n for n in self.at if self.flags[n] & NEEDED] + start

    def predicted(self):
        return emit(self.at, self.refs, self.needed)

    def bodies(self):
        """[(offset, name, [functions with a body it names])] of the main stream in parse order. A body's references are
        found by pattern (0x26, the symbol's index, a known next opcode): a two-byte index can hit by chance."""
        ex = open(os.path.join(self.folder, 'il.ex'), 'rb').read()
        fs = sorted((at, n, ix) for n, ix, at, fl in self.gl if not fl & IN_PCH)
        by_index = {ix: n for _, n, ix in fs}
        out = []
        for i, (at, n, _) in enumerate(fs):
            end, named = fs[i + 1][0] if i + 1 < len(fs) else len(ex), []
            for m in re.finditer(rb'(?=\x26((?:.[\0-\x7f])|(?:.[\x80-\xff]..))[\x26\x3e\x2c\x32\x9b\x55])', ex[at:end], re.S):
                x = by_index.get(m[1])
                if x and x != n and x not in named:
                    named.append(x)
            out.append((at, n, named))
        return out


def compile_unit(path, text=None, tag=None, extra='', includes=()):
    path = os.path.abspath(path)
    tag = tag or os.path.basename(path)[:-4]
    folder = os.path.join(WORK, 'units', tag)
    with keeping_il(folder):
        obj = lagmodel.compile_unit(path, text if text is not None else open(path).read(), tag + '__emit', extra, includes)
    kept = os.path.join(folder, 'unit.obj')
    shutil.copy(obj, kept)
    return Unit(folder, kept)


# ----------------------------------------------------------------------------------------------- the client's order
def client_places(unit, addresses):
    """{function: client address}: one address inside the window of the unit's own functions (fnorder's rule)."""
    own = [addresses.get(n, []) for n, o, _ in unit.rows if o]
    own = [a[0] for a in own if len(a) == 1]
    if not own:
        return {}
    lo, hi = min(own), max(own) + 0x4000
    out = {}
    for n in unit.real:
        a = [x for x in addresses.get(n, []) if lo <= x < hi]
        if len(a) == 1 and n in unit.at:
            out[n] = a[0]
    return out


def client_pairs(unit, places):
    """The client's order in lockstep with rule 1. Returns ([(a, b)]: the client emitted a while b was needed too, so
    a's body stands before b's; [functions the client emits before anything of ours refers to them])."""
    pairs, early, done, heap, queued = [], [], set(), [], set()

    def need(n):
        if n in unit.at and n not in queued:
            queued.add(n)
            heapq.heappush(heap, (unit.at[n], n))

    def out(n):
        done.add(n)
        for x in sorted(unit.refs.get(n, ())):
            need(x)
    for n in unit.needed:
        need(n)
    for n in sorted(places, key=places.get):
        held = []
        while heap:
            at, x = heap[0]
            if x in done:
                heapq.heappop(heap)
            elif x == n or (n in queued and at > unit.at[n]):
                break
            elif x not in places:                   # no client address: emitted when the rule picks it
                heapq.heappop(heap)
                out(x)
            else:
                held.append(heapq.heappop(heap))    # the rule wants a function the client has later
        for h in held:
            heapq.heappush(heap, h)
        if n not in queued:
            early.append(n)
            queued.add(n)
        pairs += [(n, x) for x in queued if x in places and x not in done and x != n]
        out(n)
    return pairs, early


def movers(unit, pairs):
    """A small set of functions whose bodies stand elsewhere in the client: {name: (after, before)}, the bodies of ours
    it must follow and precede (None: open)."""
    wrong = [(a, b) for a, b in pairs if unit.at[a] > unit.at[b]]
    found = []
    while wrong:
        count = {}
        for p in wrong:
            for n in p:
                count[n] = count.get(n, 0) + 1
        n = max(sorted(count), key=count.get)
        found.append(n)
        wrong = [p for p in wrong if n not in p]
    res = {}
    for n in found:
        lo = [a for a, b in pairs if b == n and a not in found]
        hi = [b for a, b in pairs if a == n and b not in found]
        res[n] = (max(lo, key=unit.at.get, default=None), min(hi, key=unit.at.get, default=None))
    return res


def pch_shifts(unit, pairs):
    """{header inline of a /YX creator: (low, high)}: the bytes of IL the client has more ahead of it in the .pch."""
    w = {}
    for a, b in pairs:
        d = unit.at[b][0] - unit.at[a][0]
        pa, pb = unit.flags[a] & IN_PCH, unit.flags[b] & IN_PCH
        if pa and not pb:
            w.setdefault(a, [None, None])
            w[a][1] = d if w[a][1] is None else min(w[a][1], d)
        if pb and not pa:
            w.setdefault(b, [None, None])
            w[b][0] = -d if w[b][0] is None else max(w[b][0], -d)
    return w


# ------------------------------------------------------------------------------------ rule 2 on random template programs
INLINES = 6


def program(seed, classes=5, functions=5, users=6):
    """A random program: class templates C<k> with members defined inside ('i') or outside ('o'), function templates
    f<k>, member templates m<k> of a plain class P, plain inline functions g<k>, and plain functions u<k> that call
    them all; nothing is expanded inline.
    Returns (text, {class: [(member, 'i' / 'o')]}, {template: templates its body calls}, [[(template, type)] per u<k>])."""
    r = random.Random(seed)
    cs, fs, ms = ['C%d' % k for k in range(classes)], ['f%d' % k for k in range(functions)], ['m%d' % k for k in range(4)]
    members = {c: [('%s_%d' % (c.lower(), j), r.choice('iio')) for j in range(4)] for c in cs}
    every = [(c, m) for c in cs for m, _ in members[c]] + [(None, f) for f in fs] + [('P', m) for m in ms]
    refs = {t: r.sample(every, r.choice([0, 0, 1, 2])) for t in every}
    for m in ms:
        refs['P', m] = []

    def call(t, ty):
        c, m = t
        return {None: '%s((%s)a)' % (m, ty), 'P': 'gp.%s((%s)a)' % (m, ty)}.get(c, '((%s<%s> *)gv)->%s(a)' % (c, ty, m))

    def body(t):
        return '{ return ext(a)%s; }' % ''.join('+' + call(x, 'T') for x in refs[t])
    h = ['#pragma inline_depth(0)', 'int ext(int);', 'extern void *gv;',
         'struct P { ' + ' '.join('template<class T> int %s(T a){ return ext(a); }' % m for m in ms) + ' };', 'extern P gp;']
    h += ['template<class T> struct %s;' % c for c in cs] + ['template<class T> int %s(T a);' % f for f in fs]
    for c in cs:
        h.append('template<class T> struct %s { %s };' % (c, ' '.join(
            'int %s(int a)%s' % (m, body((c, m)) if k == 'i' else ';') for m, k in members[c])))
    for c in cs:
        h += ['template<class T> int %s<T>::%s(int a)%s' % (c, m, body((c, m))) for m, k in members[c] if k == 'o']
    shuffled = fs[:]
    r.shuffle(shuffled)
    h += ['template<class T> int %s(T a)%s' % (f, body((None, f))) for f in shuffled]
    uses = [[(r.choice(every), r.choice(['int', 'char', 'short'])) for _ in range(r.choice([0, 1, 2, 3]))]
            for _ in range(users)]
    h += ['inline int g%d(int a){ return ext(a)%s; }' % (k, '+g%d(a)' % r.randrange(k) if k and r.random() < .4 else '')
          for k in range(INLINES)]
    h += ['int u%d(int a){ return ext(a)%s%s; }' % (k, ''.join('+g%d(a)' % r.randrange(INLINES) for _ in range(r.choice([0, 1, 2]))),
                                                  ''.join('+' + call(t, ty) for t, ty in us)) for k, us in enumerate(uses)]
    return '\n'.join(h) + '\n', members, refs, uses


def parse_order(members, refs, uses, rule='read'):
    """Rule 2: the order of the bodies. rule: 'read', or a null: 'no waves' (one member at a time), 'stack' (the work
    list last in first out)."""
    out, classes, work, named, done, deduced = [], [], [], set(), set(), set()

    def join(x):
        if x not in work:
            work.append(x)

    def names(calls):
        for t, ty in calls:                         # the parse: instances are made
            if t[0] in (None, 'P'):
                if (t, ty) not in deduced:
                    deduced.add((t, ty))
                    join((t, ty))
            elif (t[0], ty) not in classes:
                classes.append((t[0], ty))
                join((t[0], ty))
        for t, ty in calls:                         # the body is written: its references are recorded
            named.add((t, ty))
            if t[0] not in (None, 'P'):
                join((t[0], ty))

    def parse(k):
        out.append(k)
        t, ty = k
        if t[0] not in (None, 'P') and (t[1], 'o') in members[t[0]]:
            join((t[0], ty))
        names([(x, ty) for x in refs[t]])
    for k, calls in enumerate(uses):
        out.append('u%d' % k)
        names(calls)
    while True:
        while True:
            wave = [((c, m), ty) for c, ty in classes for m, kind in members[c]
                    if kind == 'i' and ((c, m), ty) in named and ((c, m), ty) not in done]
            if not wave:
                break
            if rule == 'no waves':
                wave = wave[:1]
            done.update(wave)
            for k in wave:
                parse(k)
        items = work[::-1] if rule == 'stack' else work[:]
        work.clear()
        batch = []
        for it in items:
            for k in [it] if isinstance(it[0], tuple) else [((it[0], m), it[1]) for m, kind in members[it[0]] if kind == 'o']:
                if k in named and k not in done:
                    done.add(k)
                    batch.append(k)
        if not batch:
            return out
        for k in batch:
            parse(k)


def program_symbol(n):
    """A decorated name of `program` as parse_order writes it."""
    m = re.match(r'\?+\$?(\w+)@', n)[1]
    if m[0] == 'u':
        return m
    letter = re.search(r'\?\$C\d@(\w)@', n)[1] if m[0] == 'c' else re.search(r'(\w)@Z$', n)[1]
    owner = 'C' + m[1] if m[0] == 'c' else 'P' if m[0] == 'm' else None
    return (owner, m), {'H': 'int', 'D': 'char', 'F': 'short'}[letter]


def check(count, seed=0):
    """[(rule, programs right, programs, {null: programs right})] on COUNT random programs."""
    right = stack = wave = back = offset = 0
    for s in range(seed, seed + count):
        text, members, refs, uses = program(s)
        folder = os.path.join(WORK, 'check')
        with keeping_il(folder):
            lagmodel.compile_files('emitorder', {'a.cpp': text}, 'a.cpp', '')
        u = Unit(folder, os.path.join(lagmodel.WORK, 'emitorder', 'a.obj'))
        got = [program_symbol(n) for _, n in sorted((at, n) for n, _, at, _ in u.gl) if not n.startswith('?g')]
        right += got == parse_order(members, refs, uses)
        stack += got == parse_order(members, refs, uses, 'stack')
        wave += got == parse_order(members, refs, uses, 'no waves')
        back += not u.unknown and u.predicted() == u.real
        offset += sorted(u.at, key=u.at.get) == u.real
    return [('rule 2, the front end (the bodies in "ex")', right, count, {'no waves': wave, 'work list last in first out': stack}),
            ('rule 1, the back end (the object)', back, count, {'the offset alone': offset})]


# ---------------------------------------------------------------------------------------------------------- the commands
def build(a, path):
    text = open(a.text).read() if a.text else None
    tag = os.path.basename(a.text or path).rsplit('.', 1)[0]
    return compile_unit(path, text, tag, a.flags, [os.path.abspath(d) for d in a.include])


def cmd_check(a):
    bad = 0
    for rule, ok, n, nulls in check(a.count, a.seed):
        print('%s: %d of %d programs right; nulls: %s' % (rule, ok, n, ', '.join('%s %d' % x for x in nulls.items())))
        bad += ok != n
    return 1 if bad else 0


def cmd_predict(a):
    for path in a.unit:
        try:
            u = build(a, path)
        except RuntimeError as e:       # a unit lagmodel's flags do not cover (ATL's include folder)
            print('%-32s not compiled: %s' % (os.path.basename(path), str(e).strip().split('\n')[-1][-160:]), flush=True)
            continue
        order = sorted(u.at, key=u.at.get)
        mixed = order[:]
        random.Random(0).shuffle(mixed)
        print('%-32s %4d functions, out of place: rule %d; nulls: the offset alone %d, shuffled offsets %d%s' % (
            os.path.basename(path), len(u.real), misplaced(u.real, u.predicted()), misplaced(u.real, order),
            misplaced(u.real, emit({n: i for i, n in enumerate(mixed)}, u.refs, u.needed)),
            '; not in the symbol file: ' + ' '.join(u.unknown) if u.unknown else ''), flush=True)


def cmd_client(a):
    addresses = lagmodel.client_addresses()
    for path in a.unit:
        u = build(a, path)
        places = client_places(u, addresses)
        pairs, early = client_pairs(u, places)
        moved = movers(u, pairs)

        def show(n):
            return '(open)' if n is None else '%X (body at %X%s) %s' % (
                places[n], u.at[n][0], ' of the .pch' if u.flags[n] & IN_PCH else '', n)
        print('%s: %d of %d functions have a client address; %d bodies stand elsewhere in the client' % (
            os.path.basename(path), len(places), len(u.real), len(moved)), flush=True)
        for n in early:
            print('  emitted before anything of ours refers to it: ' + show(n))
        for n, (lo, hi) in sorted(moved.items(), key=lambda x: places[x[0]]):
            print('  ' + show(n))
            print('      the client parses it after %s' % show(lo))
            print('                      and before %s' % show(hi))
        for n, (lo, hi) in sorted(pch_shifts(u, pairs).items(), key=lambda x: u.at[x[0]]):
            if (lo is not None and lo >= 0) or (hi is not None and hi <= 0):
                print('  the client\'s .pch has %s .. %s more bytes of IL ahead of %s' % (
                    '?' if lo is None else lo, '?' if hi is None else hi, show(n)))


def cmd_bodies(a):
    u = build(a, a.unit[0])
    bodies, by = u.bodies(), {}
    for _, n, named in bodies:
        for x in named:
            by.setdefault(x, []).append(n)
    for at, n, _ in bodies:
        if a.symbol in n:
            print('%6X %s\n         named by: %s' % (at, n, ' | '.join(by.get(n, [])[:6]) or 'no body of the main stream'))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    s = p.add_subparsers(dest='cmd', required=True)
    c = s.add_parser('check')
    c.add_argument('count', nargs='?', type=int, default=40)
    c.add_argument('--seed', type=int, default=0)
    c.set_defaults(f=cmd_check)
    for name, f, many in (('predict', cmd_predict, True), ('client', cmd_client, True), ('bodies', cmd_bodies, False)):
        c = s.add_parser(name)
        c.add_argument('unit', nargs='+' if many else 1)
        if not many:
            c.add_argument('symbol', nargs='?', default='')
        c.add_argument('--flags', default='')
        c.add_argument('--text')
        c.add_argument('--include', action='append', default=[])
        c.set_defaults(f=f)
    a = p.parse_args()
    return a.f(a)


if __name__ == '__main__':
    sys.exit(main())
