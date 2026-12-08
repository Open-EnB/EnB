#!/usr/bin/env python3
"""Stale and invented declarations in app headers: what c1xx numbers (a key each, workflow.md 3.4) with no reason to exist.

    python tools/re/staledecl.py compile --host IP     # every app .cpp on a leased VM (~5 min), once per tree state
    python tools/re/staledecl.py list [--targets] [--kind K,..] [--tsv OUT]

compile: each app .cpp is compiled verify's way through a wrapper (`#include` of the file by its alias name, then
`#pragma warning(1:4514 4505)`: VC6 gives C4514 at the unit's end, so the pragma undoes wwlib's disable). Writes
.work/staledecl/unref.json ({"header:line:name": [units that never referenced the inline function there]}) and
.work/staledecl/symbols.json (every external name the objects define or use). Never touches the tree or the lock.

list: one row per suspect declaration of an app header, by kind:
  proto      a member function or free prototype with no external symbol in any object: defined nowhere, called nowhere
  overload   as proto, but the class has symbols of that name: more overloads declared than symbols seen
  copyguard  an undefined copy constructor / operator= (the private "not copyable" idiom: a judgement, not stale by itself)
  inline     an inline function no including unit references (C4514 in each of them)
  extern     an extern variable or static data member no object defines or uses
  typedef    a typedef whose name no other code uses
  class      a class no code names outside its own body (packet and factory classes a macro makes may show: check)
  enum       an enum whose name and enumerators no other code uses
  fwddup     a second forward declaration of a class in the same header
  fwdunused  a forward declaration the rest of its header never uses
  fwdgone    a forward declaration of a class nothing defines and nothing else names (a retired name)

A row is a lead, never a proof: the evidence column gives what the declaring line cites (an address, a `NAME 5` tag)
and any docs/data/symbols.json address of the name, and code in tests/ and programs/ counts as a use. Virtual functions are
left out (a vtable slot is the client's). --targets: only headers reached from the files of docs/data/pad-held.json,
with the target units that see each header (an include walk honouring #ifdef). Origin: builder SD, run 2026-12-06.
"""
import argparse
import collections
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import declcensus  # noqa: E402

WORK = os.path.join(ROOT, '.work', 'staledecl')
BS = '\\'
DEFS0 = {'_MSC_VER', 'WIN32', '_WIN32', '__cplusplus', 'NDEBUG', '_WINDOWS', '_X86_', '_M_IX86'}
SEE = re.compile(r"^\s+(\S.*?)\((\d+)\) : see declaration of '(.*)'")
IDENT = re.compile(r'[A-Za-z_]\w*')


# -- sources

def tracked(*pats):
    return subprocess.check_output(['git', 'ls-files', *pats], cwd=ROOT, text=True).split()


def read(rel):
    with open(os.path.join(ROOT, rel), encoding='latin-1') as f:
        return f.read()


class Walk:
    """The include walk of one unit, honouring #define / #ifdef / #if defined (other #if expressions count as true)."""

    def __init__(self, files):
        self.files = set(files)
        self.by_base = collections.defaultdict(list)
        for f in files:
            self.by_base[os.path.basename(f).lower()].append(f)
        self.cache = {}

    def resolve(self, name, frm):
        cand = os.path.normpath(os.path.join(os.path.dirname(frm), name)).replace(BS, '/')
        if cand in self.files:
            return cand
        b = self.by_base.get(os.path.basename(name.replace(BS, '/')).lower(), [])
        return ([x for x in b if x.startswith('app/')] or b or [None])[0]

    def directives(self, f):
        if f not in self.cache:
            clean = declcensus_strip(read(f))
            self.cache[f] = [m.groups() for m in re.finditer(r'^[ \t]*#[ \t]*(\w+)[ \t]*([^\n]*)', clean, re.M)]
        return self.cache[f]

    @staticmethod
    def true(kind, expr, defs):
        expr = expr.strip()
        if kind in ('ifdef', 'ifndef'):
            return ((expr.split() or [''])[0] in defs) == (kind == 'ifdef')
        if expr == '0':
            return False
        m = re.fullmatch(r'(!?)\s*defined\s*\(?\s*(\w+)\s*\)?', expr)
        return (m.group(2) in defs) != bool(m.group(1)) if m else True

    def unit(self, f):
        seen, defs = set(), set(DEFS0)

        def go(f):
            if f in seen:
                return
            seen.add(f)
            stack = []
            for d, rest in self.directives(f):
                active = all(s[0] for s in stack)
                if d in ('ifdef', 'ifndef', 'if'):
                    t = active and self.true(d, rest, defs)
                    stack.append([t, t])
                elif d in ('elif', 'else') and stack:
                    s = stack[-1]
                    t = not s[1] and all(x[0] for x in stack[:-1]) and (d == 'else' or self.true('if', rest, defs))
                    stack[-1] = [t, s[1] or t]
                elif d == 'endif' and stack:
                    stack.pop()
                elif active and d == 'define' and rest.split():
                    defs.add(re.match(r'\w*', rest).group(0))
                elif active and d == 'undef':
                    defs.discard(rest.strip())
                elif active and d == 'include':
                    m = re.match(r'[<"]([^">]+)[">]', rest)
                    r = m and self.resolve(m.group(1), f)
                    if r:
                        go(r)
        go(f)
        return seen


def declcensus_strip(text):
    """TEXT without comments, line count kept (strings kept: an #include needs its name)."""
    def blank(m):
        s = m.group(0)
        return s if s[0] in '"\'' else re.sub(r'[^\n]', ' ', s)
    return re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/', blank, text, flags=re.S)


# -- declarations

class Decls(declcensus.Census):
    """declcensus's parser, keeping what the census drops: definitions, virtual / friend, forward declarations, externs."""

    def __init__(self, path, text):
        self.out = []       # dicts: kind, name, cls, line, ...
        super().__init__(path, text)

    def note(self, kind, name, line, **kw):
        self.out.append(dict(kind=kind, name=name, cls=self.cls(), line=line, **kw))

    def statement(self, stmt):
        toks = self.strip_template(stmt)
        words = [t[0] for t in toks]
        if self.scope() in ('ns', 'class') and toks:
            template = len(toks) != len(stmt)
            if words[0] in ('class', 'struct', 'union') and len(toks) == 2:
                self.note('fwd', words[1], toks[1][1], template=template)
            elif words[0] == 'typedef':
                before = len(self.decls)
                super().statement(stmt)
                for d in self.decls[before:]:
                    self.note('typedef', d.name, d.line)
                return
            elif '(' not in words and '=' not in words and words[0] == ('static' if self.cls() else 'extern'):
                ids = [t for t in toks if declcensus.is_ident(t[0])]
                name = next((toks[i - 1] for i, w in enumerate(words) if w == '[' and i), ids[-1] if ids else None)
                if name:
                    self.note('extern', name[0], name[1])
        super().statement(stmt)

    def function(self, toks, info, definition):
        words = [t[0] for t in toks]
        params = [p for p in declcensus.split_top(info[2])] if info[2] else []
        params = [[t[0] for t in p] for p in params if p]
        if not (toks is None or self.scope() not in ('ns', 'class')):
            idx = info[3]
            qual = toks[idx - 2][0] if idx >= 2 and words[idx - 1] == '::' else None
            self.note('function', info[0], info[1], definition=definition, qual=qual, virtual='virtual' in words,
                      static='static' in words, params=params, pure=words[-2:] == ['=', '0'])
        super().function(toks, info, definition)

    def open_brace(self, stmt, i):
        before = len(self.decls)
        enum = 'enum' in [t[0] for t in self.strip_template(stmt)] and self.scope() in ('ns', 'class')
        line = stmt[0][1] if stmt else 0
        super().open_brace(stmt, i)
        if self.scope() == 'class' and self.stack[-1][1] and len(stmt) == len(self.strip_template(stmt)):
            name, depth, j = self.stack[-1][1], 1, i + 1
            while j < len(self.toks) and depth:
                depth += {'{': 1, '}': -1}.get(self.toks[j][0], 0)
                j += 1
            self.out.append(dict(kind='class', name=name, cls=None, line=line,
                                 own=1 + sum(t[0].lstrip('~') == name for t in self.toks[i:j])))
        if enum:
            self.enum_row = dict(kind='enum', name=self.decls[before].name if len(self.decls) > before else None,
                                 cls=None, line=line, members=[])
            self.out.append(self.enum_row)

    def enumerators(self, toks):
        before = len(self.decls)
        super().enumerators(toks)
        if getattr(self, 'enum_row', None):
            self.enum_row['members'] += [d.name for d in self.decls[before:]]


def mangled_key(sym):
    """(class or None, name) of a decorated external, templates and nested scopes left out (None)."""
    m = re.match(r'\?\?([0-9A-Z]|_[0-9A-Z])(\w+)@', sym)
    if m and not sym.startswith('??$'):
        copy = m.group(1) == '0' and re.search(r'AE@AB[VU]0@@Z$', sym)
        return m.group(2), '??0copy' if copy else '??' + m.group(1)
    m = re.match(r'\?(\w+)@(?:(\w+)@)?(?:\w+@)*@', sym)
    if m:
        return m.group(2), m.group(1)
    m = re.match(r'_(\w+)(?:@\d+)?$', sym)
    return (None, m.group(1)) if m else None


OPERATORS = {'=': '4', '>>': '5', '<<': '6', '!': '7', '==': '8', '!=': '9', '[]': 'A', '->': 'C', '*': 'D', '++': 'E',
             '--': 'F', '-': 'G', '+': 'H', '&': 'I', '/': 'K', '%': 'L', '<': 'M', '<=': 'N', '>': 'O', '>=': 'P',
             '()': 'R', '~': 'S', '^': 'T', '|': 'U', '&&': 'V', '||': 'W', '*=': 'X', '+=': 'Y', '-=': 'Z',
             '/=': '_0', '%=': '_1', '|=': '_5', '&=': '_4', '^=': '_6', 'new': '2', 'delete': '3'}


def symbol_names(row):
    """The decorated-name key a function row's symbol would carry."""
    name, cls = row['name'], row['cls']
    if cls and name == cls:
        return '??0copy' if is_copy(row) else '??0'
    if cls and name.lstrip('~') == cls:
        return '??1'
    if name.startswith('operator'):
        return '??' + OPERATORS.get(name[8:].strip(), 'B')
    return name


def is_copy(row):
    cls, p = row['cls'], row['params']
    return bool(cls) and (row['name'] == cls or row['name'] == 'operator=') and len(p) == 1 and cls in p[0] and '&' in p[0]


def uses(text):
    """Identifier counts of code text (comments and strings out, macros kept)."""
    clean = re.sub(r'"(?:\.|[^"\
])*"', '""', declcensus_strip(text))
    return collections.Counter(IDENT.findall(clean))


def suspects(decls, symbols, counts, own, unref, includers, classes, defined=frozenset()):
    """The suspect rows of one header's DECLS. symbols: {(class, name): number of symbols}; counts: the tree's identifier
    counts; own: the header's; unref: {(line, name): units with C4514}; includers: the units that include it; classes: the
    names some file defines; defined: (class, name) of the function definitions in the .cpp files (an inline one
    there leaves no symbol)."""
    rows = []
    over = collections.Counter((d['cls'], symbol_names(d)) for d in decls
                               if d['kind'] == 'function' and not d['virtual'] and not d['definition'])
    inline_defined = defined | {(d['qual'] or d['cls'], d['name']) for d in decls
                                if d['kind'] == 'function' and d['definition']}
    fwd = collections.Counter()
    for d in decls:
        k, name = d['kind'], d['name']
        if k == 'function':
            key = (d['cls'], symbol_names(d))
            if name.startswith('STDMETHOD'):
                continue
            if d['definition']:
                u = unref.get((d['line'], name.replace('operator', '') or name), ())
                if u and includers <= set(u):
                    rows.append(('inline', d))
            elif not d['virtual'] and not d['static' if not d['cls'] else 'pure'] \
                    and (d['cls'], name) not in inline_defined:
                n = symbols.get(key, 0)
                if not n:
                    rows.append(('copyguard' if is_copy(d) else 'proto', d))
                elif over[key] > n:
                    rows.append(('copyguard' if is_copy(d) else 'overload', d))
        elif k == 'extern' and not symbols.get((d['cls'], name)):
            rows.append(('extern', d))
        elif k == 'class' and counts[name] <= d['own']:
            rows.append(('class', d))
        elif k == 'typedef' and counts[name] <= 1:
            rows.append(('typedef', d))
        elif k == 'enum' and all(counts[m] <= 1 for m in d['members'] + ([name] if name else [])):
            rows.append(('enum', d))
        elif k == 'fwd':
            fwd[name] += 1
            if fwd[name] > 1:
                rows.append(('fwddup', d))
            elif name not in classes and counts[name] <= 1:
                rows.append(('fwdgone', d))
            elif own[name] <= 1:
                rows.append(('fwdunused', d))
    return rows


def evidence(line, key, addresses):
    ev = re.findall(r'0x[0-9A-F]{6}\b', line)[:3]
    m = re.search(r'NAME 5[^;]*', line)
    if m:
        ev.append(m.group(0).strip()[:60])
    if addresses.get(key):
        ev.append('symbols.json ' + ','.join(addresses[key][:3]))
    return ' '.join(ev) or '-'


# -- commands

def cmd_compile(a):
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'vc6'))
    import libdefs
    import objmatch
    import vc6
    vc6.use_host(a.host)
    app = libdefs.APP_LIBS['app']
    src, obj = os.path.join(WORK, 'src'), os.path.join(WORK, 'obj')
    os.makedirs(src, exist_ok=True)
    rels = tracked('app/*.cpp')
    sync = [d for d, _, _ in os.walk(libdefs.dest('app'))] + libdefs.late_sync()
    unref, names, failed = collections.defaultdict(set), set(), []
    for at in range(0, len(rels), a.chunk):
        part = rels[at:at + a.chunk]
        groups = collections.defaultdict(list)
        for r in part:
            p = os.path.join(src, os.path.basename(r))
            with open(p, 'w', newline='\n') as f:
                f.write(f'#include "{app["file_root"]}{BS}{r.replace("/", BS)}"\n#pragma warning(1:4514 4505)\n')
            groups[libdefs.flags_of(os.path.join(ROOT, r))].append(p)
        rc, text = 0, ''
        for fl, ps in groups.items():
            r_rc, t = vc6.compile_sources(ps, libdefs.tree_includes(), defines=app['defines'], out=obj, extra_sync=sync,
                                          flags=fl, source_alias=(ROOT, app['file_root']))
            rc, text = rc or r_rc, text + t
        read_warnings(text, app['file_root'], unref)
        for r in part:
            o = os.path.join(obj, os.path.splitext(os.path.basename(r))[0] + '.obj')
            if not os.path.exists(o):
                failed.append(r)
                continue
            names.update(external_names(objmatch.CoffObject(o)))
        print(f'{at + len(part)}/{len(rels)} rc {rc}', flush=True)
    with open(os.path.join(WORK, 'unref.json'), 'w') as f:
        json.dump({k: sorted(v) for k, v in sorted(unref.items())}, f, indent=0)
    with open(os.path.join(WORK, 'symbols.json'), 'w') as f:
        json.dump(sorted(names), f, indent=0)
    print(f'{len(unref)} inline functions unreferenced somewhere, {len(names)} external names, failed: {failed}')
    return 1 if failed else 0


def read_warnings(text, file_root, unref):
    """C4514's "see declaration" lines of one cl run into UNREF {"app/x.h:line:name": {unit}} (app headers only)."""
    unit = None
    root = file_root.lower().rstrip(BS) + BS
    for line in text.splitlines():
        if re.fullmatch(r'[\w.]+\.cpp', line.strip(), re.I):
            unit = os.path.splitext(line.strip())[0].lower()
            continue
        m = SEE.match(line)
        if m and m.group(1).lower().startswith(root):
            rel = os.path.normpath(m.group(1)[len(root):].replace(BS, '/')).replace(BS, '/')
            if rel.lower().startswith('app/'):
                unref[f'{rel.lower()}:{m.group(2)}:{m.group(3).split("::")[-1]}'].add(unit)


def external_names(o):
    """The external symbol names (defined and undefined) of a CoffObject."""
    for s in o.symbols:
        if s['class'] == 2:
            yield s['name']


def cmd_list(a):
    with open(os.path.join(WORK, 'unref.json')) as f:
        unref = collections.defaultdict(dict)
        for k, v in json.load(f).items():
            h, ln, name = k.split(':', 2)
            unref[h][int(ln), name] = v
    with open(os.path.join(WORK, 'symbols.json')) as f:
        symbols = collections.Counter(mangled_key(s) for s in json.load(f))
    code = [f for f in tracked() if f.lower().endswith(('.h', '.hpp', '.cpp', '.inl', '.c', '.tlh', '.tli'))]
    headers = [f for f in code if f.startswith('app/') and f.endswith('.h')]
    per = {f: uses(read(f)) for f in code}
    counts = collections.Counter()
    for c in per.values():
        counts.update(c)
    parsed, defined = {}, set()
    classes = set()
    for f in code:
        if f.startswith('app/'):
            d = Decls(f, read(f))
            classes.update(x.name for x in d.decls if x.kind == 'type')
            defined.update((x['qual'] or x['cls'], x['name']) for x in d.out if x['kind'] == 'function' and x['definition'])
            if f in headers:
                parsed[f] = d.out
        else:
            classes.update(re.findall(r'\b(?:class|struct|union|enum)\s+(\w+)\s*[:{]', declcensus_strip(read(f))))
    walk = Walk(code)
    includers, seen_by = collections.defaultdict(set), collections.defaultdict(list)
    with open(os.path.join(ROOT, 'docs', 'data', 'pad-held.json')) as f:
        targets = {p['file'] for p in json.load(f)['pairs']}
    for f in code:
        if f.startswith('app/') and f.endswith('.cpp'):
            unit = os.path.splitext(os.path.basename(f))[0].lower()
            for h in walk.unit(f):
                includers[h].add(unit)
                if unit in targets:
                    seen_by[h].append(unit)
    with open(os.path.join(ROOT, 'docs', 'data', 'symbols.json')) as f:
        addresses = symbol_index(json.load(f))
    out = []
    for h in headers:
        if a.targets and not seen_by[h]:
            continue
        lines = read(h).split('\n')
        for kind, d in suspects(parsed[h], symbols, counts, per[h], unref[h.lower()], includers[h], classes,
                                defined):
            if a.kind and kind not in a.kind.split(','):
                continue
            text = lines[d['line'] - 1].strip()
            name = '::'.join(x for x in (d['cls'], d['name'] or '(enum)') if x)
            key = (d['cls'], symbol_names(d) if d['kind'] == 'function' else d['name'])
            out.append((h, d['line'], kind, name, evidence(text, key, addresses), counts[d['name']],
                        ' '.join(sorted(seen_by[h])), text))
    if a.tsv:
        with open(a.tsv, 'w', encoding='utf-8', newline='\n') as f:
            f.write('header\tline\tkind\tname\tevidence\ttokens\ttargets\ttext\n')
            f.writelines('\t'.join(map(str, r)) + '\n' for r in out)
    else:
        for r in out:
            print(f'{r[0]}:{r[1]}\t{r[2]}\t{r[3]}\t{r[4]}')
    print(dict(collections.Counter(r[2] for r in out)), len(out), 'rows')
    return 0


def symbol_index(rows):
    """{(class, name): [addresses]} of docs/data/symbols.json's rows (a thunk's j_ name counts)."""
    idx = collections.defaultdict(list)
    for r in rows:
        key = mangled_key(re.sub(r'^j_', '', r.get('symbol') or ''))
        if key:
            idx[key].append(r['address'])
    return idx


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    c = sub.add_parser('compile')
    c.add_argument('--host', required=True)
    c.add_argument('--chunk', type=int, default=64)
    c.set_defaults(fn=cmd_compile)
    ls = sub.add_parser('list')
    ls.add_argument('--targets', action='store_true')
    ls.add_argument('--kind')
    ls.add_argument('--tsv')
    ls.set_defaults(fn=cmd_list)
    a = ap.parse_args(argv)
    return a.fn(a)


if __name__ == '__main__':
    sys.exit(main())
