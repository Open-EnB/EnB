"""Template finder (N24, run 2026-12-05): ranked candidates for templates our source writes as copies, from three
markers, and the thunk-order test that confirms one.

Markers (combined; a candidate's score counts how many agree):
  (a) clones   client.exe functions whose bodies are identical with relocated fields and call targets masked
               (bodymatch.bodies: every thunk target, so every member has a slot). A group whose members' names
               differ only by one type is one template instantiated per type (or written as overloads); a group
               whose method names differ (Remove_Radar_Data / Remove_Gutter_Data) is a class template's member or
               copy-pasted code: the thunk test tells which.
  (b) tail     the member's client address lies in its object's COMDAT tail: after the last plain (own,
               non-COMDAT) function of that object, among the instances VC6 defers to the end of the unit (N7 /
               N17, 2026-12-05). A plain inline's copy sits right after its first caller instead.
  (c) source   our source writes the members as separate definitions (different names or files), or a
               normalised-token twin of a function body exists in another file (file-local helpers repeated:
               the auxdata finds were this).
Measured (2026-12-05, exact functions of the ledger): 4,789 of 5,652 template-named COMDATs lie in their
object's tail (85 %), 620 of 3,421 other COMDATs (18 %): the tail is worth about 4.7 to 1 for a template.
Refuters: every member's plain name on order (separate functions, proven); members differing only in string
literals (a macro or copy-paste); members in the object's own code, not its tail (the bitflag converters).

Testing (d):
  propagate   no hypothesis needed: the rules a clone group's on-order members suggest (a method name, an access
              / const code) applied to each off-order member of the group; k hits of n slots against the
              Poisson-binomial chance (x the rules tried). 2026-12-05: Create_Get -> Create_NEW 19 of 23
              (5.6e-66): our `Create_Get(new X)` sites are Westwood's Create_NEW.
  test        a hypothesis over a group: each member's current decorated name rewritten into the template form
              and counted per candidate (K, M): form class `K<T>::M` (a free function becomes a public static,
              a member keeps its kind), free `M(.. T ..)`, member `C::M`, type (T itself searched: a class whose
              retail name is unknown, e.g. Create_NEW<K>). Candidates from --tpl (or @FILE) or --dict (1.85M words,
              ~10 s per 100k words x code x slot). VC6 leaves a function template's arguments out of its decorated
              name (T1, 2026-12-03): a free / member function template and a set of overloads have the same names,
              so the order confirms the name and signature there and the identical bodies the template; a class
              template's K is in every member's name and is what a family test can prove.

Usage:
  python tools/re/templfind.py scan [--min-size 24] [--top 40] [--all] [--out TSV]
  python tools/re/templfind.py source [--min-tokens 25] [--top 40]
  python tools/re/templfind.py show GROUP|ADDR
  python tools/re/templfind.py propagate [--max-chance 0.01] [--show 8]
  python tools/re/templfind.py test ADDR[=T] ... --form class|free|member|type [--tpl K,K2|@FILE|--dict]
         [--names M,M2] [--code S,Q,QB] [--cv] [--scope C] [--keep-scope]
     ADDR=T gives a member's type argument (a class name; `enum:Name`, `struct:Name`, `prim:H`); without it the
     type that varies across the members' current names is used. --names: candidate method names (default:
     each member's own).
Reads only: client.exe, docs/data/thunk-names.tsv, symbols.json, the ledger, build/<lib>/obj. Output to stdout
(and --out). Results of the first run: N24's report, run 2026-12-05 (.work/run-2026-12-05/plan.md).
"""
import argparse
import bisect
import collections
import csv
import glob
import json
import math
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, 'thunknames'))
import paths  # noqa: E402
import bodymatch  # noqa: E402
import dname  # noqa: E402

REPO = paths.REPO
APP_LO, APP_HI = 0x401000, 0x8C1B50
KNOWN_FUNC_TPL = re.compile(r'^\?(Create_NEW|Create_Get|Create_Peek|Find|Find_Valid|Find_Changed|safe_cast|'
                            r'_Construct|_Destroy|swap|uninitialized_copy|uninitialized_fill_n|fill|copy|'
                            r'copy_backward|find|sort|__\w+)@')
STL = re.compile(r'@std@@|\?\$(hash_map|hashtable|vector|list|_Tree|map|set|basic_string|pair|deque|'
                 r'allocator|__hashtable_node|_Bucket_allocator)@')


# ---------------------------------------------------------------- data
def load_names():
    state = {}
    for r in csv.DictReader(open(paths.STATE), delimiter='\t'):
        state[int(r['target'], 16)] = (r['name'], r['on_order'] == 'on')
    sym = {}
    for e in json.load(open(paths.SYMBOLS)):
        if e.get('kind') == 'thunk':
            continue
        try:
            sym.setdefault(int(e['address'], 16), e.get('symbol') or e.get('name') or '')
        except (ValueError, KeyError, TypeError):
            pass
    return state, sym


def name_of(a, state, sym):
    n = state.get(a, ('', False))[0] or sym.get(a, '')
    return n


def ledger_files():
    """{address: (lib, file)} for every exact (in_tree) address of the tree's ledger."""
    sys.path.insert(0, os.path.join(REPO, 'tools', 'vc6'))
    import ledger  # noqa: E402
    st = ledger.load()
    out = {}
    for lib, block in st.items():
        if not isinstance(block, dict) or 'files' not in block:
            continue
        for key, f in block['files'].items():
            for a in f.get('in_tree', []):
                out[int(a, 16)] = (lib, f.get('name', key))
    return out


def source_addresses():
    """{address: (file, line, text)} from `// 0xADDR` comments on definition / declaration lines of app/."""
    out = {}
    rx = re.compile(r'//[^\n]*?\b0x([0-9A-Fa-f]{6})\b')
    for f in glob.glob(os.path.join(REPO, 'app', '**', '*.*'), recursive=True):
        if not f.endswith(('.cpp', '.h')):
            continue
        rel = os.path.relpath(f, REPO).replace('\\', '/')
        try:
            lines = open(f, encoding='latin1').read().split('\n')
        except OSError:
            continue
        for i, ln in enumerate(lines):
            m = rx.search(ln)
            if m and '(' in ln.split('//')[0]:
                a = int(m.group(1), 16)
                out.setdefault(a, (rel, i + 1, ln.strip()[:120]))
    return out


def own_ends(files_of, sym):
    """{(lib, file): highest client address of a plain (own, non-COMDAT) function of that object}, from the
    built objects' COMDAT selections (objmatch.CoffObject.own) and symbols.json's names of exact addresses."""
    from objmatch import CoffObject
    by_file = collections.defaultdict(list)
    for a, lf in files_of.items():
        by_file[lf].append(a)
    ends, comdat = {}, {}
    roots = [REPO]
    common = os.path.join(REPO, '.git')
    if os.path.isfile(common):  # a worktree: its build/ may be empty, the main checkout's objects stand in
        m = re.search(r'gitdir:\s*(.+)', open(common).read())
        if m:
            roots.append(os.path.dirname(os.path.dirname(os.path.dirname(m.group(1).strip()))))
    for (lib, f), addrs in by_file.items():
        base = os.path.splitext(os.path.basename(f))[0] + '.obj'
        obj = next((p for p in (os.path.join(r, 'build', lib, 'obj', base) for r in roots) if os.path.exists(p)),
                   None)
        if not obj:
            continue
        try:
            o = CoffObject(obj)
        except (OSError, ValueError):
            continue
        own = {}
        for nm, sec, _, _ in o.functions():
            own[nm] = o.own(sec)
        best = None
        for a in addrs:
            s = sym.get(a)
            if s in own:
                comdat[a] = not own[s]
                if own[s]:
                    best = a if best is None else max(best, a)
        if best is not None:
            ends[(lib, f)] = best
    return ends, comdat


def region_of(a, sorted_exact, files_of):
    """The object a client address lies in: the file of its exact neighbours when both agree, else the nearer one."""
    k = bisect.bisect_left(sorted_exact, a)
    if k < len(sorted_exact) and sorted_exact[k] == a:
        return files_of[a], 'exact'
    lo = files_of[sorted_exact[k - 1]] if k > 0 else None
    hi = files_of[sorted_exact[k]] if k < len(sorted_exact) else None
    if lo and lo == hi:
        return lo, 'between'
    return (lo or hi), 'edge'


# ---------------------------------------------------------------- the varying type
def _diff(x, y, out):
    if x == y:
        return
    if isinstance(x, tuple) and isinstance(y, tuple) and len(x) == len(y) and x and y and x[0] == y[0] \
            and x[0] not in ('cls', 'enum', 'prim'):
        for u, v in zip(x, y):
            _diff(u, v, out)
        return
    out.append((x, y))


def varying(trees):
    """(kind, [T per member]) where kind is 'type' (one subtree differs, the same in every differing place),
    'name' (the method name differs), 'scope' (the class differs), 'mixed' or 'same'."""
    base = trees[0]
    kinds = set()
    per = [None] * len(trees)
    for j, t in enumerate(trees):
        if t['name'] != base['name'] or t['special'] != base['special']:
            kinds.add('name')
        if t['scope'] != base['scope']:
            kinds.add('scope')
        d = []
        for key in ('ret', 'args'):
            _diff(base[key], t[key], d)
        if d:
            subs = {y for _, y in d}
            olds = {x for x, _ in d}
            if len(subs) == 1 and len(olds) == 1:
                kinds.add('type')
                per[j] = next(iter(subs))
            else:
                kinds.add('mixed')
    if 'type' in kinds:
        # member 0's own type: the subtree it has where the others differ
        for j, t in enumerate(trees):
            if per[j] is not None:
                d = []
                for key in ('ret', 'args'):
                    _diff(base[key], t[key], d)
                per[0] = d[0][0]
                break
    if not kinds:
        return 'same', per
    return '+'.join(sorted(kinds)), per


def tname(t):
    return str(_tname(t))


def _tname(t):
    if t is None:
        return '?'
    if t[0] in ('cls', 'enum'):
        return '::'.join(f if isinstance(f, str) else f[1] + '<>' for f in reversed(t[-1]))
    if t[0] == 'prim':
        return {'H': 'int', 'M': 'float', 'N': 'double', '_N': 'bool', 'D': 'char', 'E': 'uchar', 'I': 'uint',
                'J': 'long', 'K': 'ulong', 'F': 'short', 'G': 'ushort', 'C': 'schar'}.get(t[1], t[1])
    if t[0] == 'ptr':
        return _tname(t[3]) + ('*' if t[1] in 'PQ' else '&')
    return t[0]


# ---------------------------------------------------------------- scan
_PE = []
SLOT_OF = {}     # thunk target -> its slot indexes (the table is in LINK's hash-bucket order)
NEAR_SLOTS = 64


def client_pe():
    if not _PE:
        _PE.append(bodymatch.PE(paths.CLIENT_EXE))
    return _PE[0]


def fields(a, size):
    """[(kind, value)] of a client function's masked fields in order: ('abs', target) for a .reloc dword,
    ('call', target) for an E8 / E9 rel32."""
    import struct
    pe = client_pe()
    raw = pe.at(a, size)
    out = []
    k = 0
    while k < len(raw) - 3:
        if a + k in pe.rel:
            out.append(('abs', struct.unpack_from('<I', raw, k)[0]))
            k += 4
        elif raw[k] in (0xE8, 0xE9) and k + 5 <= len(raw):
            out.append(('call', a + k + 5 + struct.unpack_from('<i', raw, k + 1)[0]))
            k += 5
        else:
            k += 1
    return out


def is_cstring(va):
    pe = client_pe()
    try:
        b = pe.at(va, 64)
    except KeyError:
        return False
    n = b.find(bytes(1))
    return n >= 1 and all(32 <= c < 127 or c in (9, 10, 13) for c in b[:n])


def differences(members, size):
    """What the members' masked fields differ in: a set of 'string', 'call', 'data' (another absolute address:
    a vtable, a type id, a static)."""
    fs = [fields(a, size) for a in members]
    kinds = set()
    if len({len(f) for f in fs}) != 1:
        return {'layout'}
    for col in zip(*fs):
        if len({v for _, v in col}) == 1:
            continue
        if col[0][0] == 'call':
            kinds.add('call')
        elif all(is_cstring(v) for _, v in col):
            kinds.add('string')
        else:
            kinds.add('data')
    return kinds


def groups(min_size):
    pe = client_pe()
    th, bod = bodymatch.bodies(pe)
    for i, (_, t) in enumerate(th):
        SLOT_OF.setdefault(t, []).append(i)
    g = collections.defaultdict(list)
    for a, k in bod.items():
        if APP_LO <= a < APP_HI:
            g[k].append(a)
    out = [(k[0], sorted(v)) for k, v in g.items() if len(v) > 1]
    out.sort(key=lambda kv: (-kv[0] * len(kv[1]), kv[1][0]))   # stable group ids: G<n> is the n-th of these
    return [(gi, size, v) for gi, (size, v) in enumerate(out) if size >= min_size]


def classify(size, members, state, sym, files_of, sorted_exact, ends, srcaddr):
    names = [name_of(a, state, sym) for a in members]
    trees = [dname.parse(n) if n.startswith('?') else None for n in names]
    on = [state.get(a, ('', False))[1] for a in members]
    tpl_named = [bool(n) and (bool(STL.search(n)) or '?$' in n or bool(KNOWN_FUNC_TPL.match(n))) for n in names]
    row = {'size': size, 'n': len(members), 'members': members, 'names': names, 'on': on}
    if all(trees):
        row['vary'], row['T'] = varying(trees)
    else:
        row['vary'], row['T'] = 'unparsed', [None] * len(members)
    row['diff'] = differences(members, size)
    # (b) placement
    tail = 0
    files = []
    for a in members:
        lf, how = region_of(a, sorted_exact, files_of)
        files.append(lf[1] if lf else '?')
        e = ends.get(lf)
        if e is not None and a > e:
            tail += 1
    row['files'] = files
    row['tail'] = tail
    # (c) source: how our tree writes the members
    src = [srcaddr.get(a) for a in members]
    row['src'] = src
    srcfiles = {s[0] for s in src if s}
    if all(tpl_named) and all(on):
        written = 'template, on order'
    elif all(tpl_named):
        written = 'template'
    elif any(tpl_named):
        written = 'part template'
    elif row['vary'] in ('type',) and len({t['name'] for t in trees if t}) == 1:
        written = 'overloads' if len(srcfiles) <= 1 else 'overloads in %d files' % len(srcfiles)
    else:
        written = 'copies' if len(srcfiles) <= 1 else 'copies in %d files' % len(srcfiles)
    row['written'] = written
    # score: markers that agree a template is unwritten
    special = all(t is not None and t['special'] in ('0', '1', '_G', '_E', '4') for t in trees)
    sites = {(s[0], s[1]) for s in src if s}
    score = 0
    why = []
    if not all(tpl_named):
        score += 1
        why.append('a:clones-not-template')
        if row['vary'] in ('type', 'name', 'name+type', 'scope', 'scope+type') and not special:
            score += 1
            why.append('a:varies-by-' + row['vary'])
    if tail * 2 >= len(members) and tail:
        score += 1
        why.append('b:tail %d/%d' % (tail, len(members)))
    if len(sites) >= 2 and not all(tpl_named):
        score += 1
        why.append('c:%d source definitions' % len(sites))
    if special:
        score -= 1
        why.append('special members (layout-identical, compiler-made)')
    if row['diff'] == {'string'}:
        score -= 2
        why.append('differ in string literals only (a macro or copy, not a type)')
    elif row['diff']:
        why.append('differ in ' + '+'.join(sorted(row['diff'])))
    else:
        why.append('byte-identical (same callees and data)')
    plain_on = [o and not t for o, t in zip(on, tpl_named)]
    if all(plain_on):
        score = min(score, 0)
        why.append('every name on order as a plain function (refuted)')
    elif any(plain_on) and row['vary'] in ('scope', 'name', 'name+scope'):
        score -= 1
        why.append('%d plain names on order' % sum(plain_on))
    # (e) neighbours in the thunk table: the table is in hash-bucket order, so members of different objects whose
    # slots sit within a few dozen of each other have names that hash alike: one name and class differing only
    # at the end (overloads / one template's instances over int, float, char ...)
    sl = sorted(i for m in members for i in SLOT_OF.get(m, [])[:1])
    run = max((sum(1 for y in sl if 0 <= y - x <= NEAR_SLOTS) for x in sl), default=0)
    row['adjacent'] = run
    if run >= 2:
        score += 1
        why.append('e:%d slots within %d' % (run, NEAR_SLOTS))
    if not all(on) and not all(tpl_named):
        why.append('d:testable (%d off order)' % sum(1 for x in on if not x))
    row['score'] = score
    row['why'] = why
    return row


def scan(a):
    state, sym = load_names()
    files_of = ledger_files()
    sorted_exact = sorted(files_of)
    ends, _ = own_ends(files_of, sym)
    srcaddr = source_addresses()
    rows = []
    for gi, size, members in groups(a.min_size):
        r = classify(size, members, state, sym, files_of, sorted_exact, ends, srcaddr)
        r['id'] = gi
        rows.append(r)
    keep = rows if a.all else [r for r in rows if r['score'] >= 2]
    keep.sort(key=lambda r: (-r['score'], -r['size'] * r['n']))
    if a.out:
        with open(a.out, 'w', newline='') as f:
            w = csv.writer(f, delimiter='\t')
            w.writerow(['group', 'score', 'size', 'n', 'vary', 'written', 'tail', 'why', 'members'])
            for r in keep:
                w.writerow([r['id'], r['score'], r['size'], r['n'], r['vary'], r['written'], r['tail'],
                            '; '.join(r['why']),
                            ' '.join('%X=%s' % (m, n) for m, n in zip(r['members'], r['names']))])
    print(f'{len(rows)} clone groups (size >= {a.min_size}), {len(keep)} listed'
          + ('' if a.all else ' (score >= 2: not all named as templates, and another marker agrees)'))
    for r in keep[:a.top]:
        print(f"G{r['id']} score {r['score']} size {r['size']} x{r['n']} vary {r['vary']} written: {r['written']}"
              f" | {'; '.join(r['why'])}")
        for m, n, o, t, f in list(zip(r['members'], r['names'], r['on'], r['T'], r['files']))[:a.show]:
            print(f"   {m:X} {'on ' if o else 'off'} T={tname(t):<28.28} {f[:34]:<34} {n[:100]}")
        if r['n'] > a.show:
            print(f"   ... {r['n'] - a.show} more")


def show(a):
    state, sym = load_names()
    files_of = ledger_files()
    sorted_exact = sorted(files_of)
    ends, _ = own_ends(files_of, sym)
    srcaddr = source_addresses()
    gs = groups(0)
    target = a.what.upper().lstrip('G')
    for gi, size, members in gs:
        if (a.what.upper().startswith('G') and str(gi) == target) or \
                (not a.what.upper().startswith('G') and int(a.what, 16) in members):
            r = classify(size, members, state, sym, files_of, sorted_exact, ends, srcaddr)
            print(f"G{gi} score {r['score']} size {size} x{len(members)} vary {r['vary']} written: {r['written']} | {'; '.join(r['why'])}")
            for m, n, o, t, f, s in zip(members, r['names'], r['on'], r['T'], r['files'], r['src']):
                print(f"   {m:X} {'on ' if o else 'off'} T={tname(t)} [{f}] {n}")
                if s:
                    print(f'        source {s[0]}:{s[1]}')
            return 0
    print('no group')
    return 1


# ---------------------------------------------------------------- source twins (c)
TOK = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|0[xX][0-9A-Fa-f]+|\d+\.?\d*[fF]?|->|::|'
                 r'[<>=!&|+\-*/%^]=?|[{}()\[\];,.?:~#]')
CONTROL = {'if', 'while', 'for', 'switch', 'catch', 'return', 'sizeof', 'defined'}


def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group().count('\n'), t, flags=re.S)
    t = re.sub(r'//[^\n]*', '', t)
    t = re.sub(r'^\s*#[^\n]*(\\\n[^\n]*)*', '', t, flags=re.M)
    return t


def type_names():
    out = set()
    for f in glob.glob(os.path.join(REPO, 'app', '**', '*.h'), recursive=True):
        for m in re.finditer(r'\b(?:class|struct|enum|union|typedef\s+[\w\s<>,*:]+?)\s+([A-Za-z_]\w*)\s*[{;:<]',
                             open(f, encoding='latin1').read()):
            out.add(m.group(1))
    return out


def functions_in(path):
    """[(name, line, params tokens, body tokens)] for every function body in a file, nested bodies left out."""
    text = strip_comments(open(path, encoding='latin1').read())
    toks, lines = [], []
    for m in TOK.finditer(text):
        toks.append(m.group())
        lines.append(text.count('\n', 0, m.start()) + 1)
    out = []
    i = 0
    n = len(toks)
    while i < n:
        if toks[i] == '{':
            j = i - 1
            while j >= 0 and toks[j] in ('const', 'throw'):
                j -= 1
            if j >= 0 and toks[j] == ')':
                depth, k = 0, j
                while k >= 0:
                    depth += toks[k] == ')'
                    depth -= toks[k] == '('
                    if depth == 0:
                        break
                    k -= 1
                name = toks[k - 1] if k > 0 else ''
                if re.match(r'[A-Za-z_]\w*$', name) and name not in CONTROL:
                    depth, e = 0, i
                    while e < n:
                        depth += toks[e] == '{'
                        depth -= toks[e] == '}'
                        if depth == 0:
                            break
                        e += 1
                    q = k - 2
                    while q >= 0 and toks[q] == '::':
                        q -= 2
                    out.append((name, lines[i], toks[k:j + 1], toks[i:e + 1],
                                ' '.join(toks[max(q, 0):k])))
                    i = e + 1
                    continue
        i += 1
    return out


def norm(tokens, types, own):
    out = []
    for t in tokens:
        if t in types:
            out.append('$T')
        elif t == own:
            out.append('$F')
        elif t[0] in '"\'':
            out.append('$S')
        else:
            out.append(t)
    return tuple(out)


def source(a):
    types = type_names()
    srcfun = collections.defaultdict(list)
    for f in glob.glob(os.path.join(REPO, 'app', '**', '*.*'), recursive=True):
        if not f.endswith(('.cpp', '.h')):
            continue
        rel = os.path.relpath(f, REPO).replace('\\', '/')
        for name, line, params, body, head in functions_in(f):
            if len(body) < a.min_tokens:
                continue
            key = (norm(params, types, name), norm(body, types, name))
            srcfun[key].append((rel, line, name, head, tuple(body)))
    rows = []
    for key, defs in srcfun.items():
        files = {d[0] for d in defs}
        bodies = {d[4] for d in defs}
        if len(defs) < 2:
            continue
        rows.append((len(files) > 1, len(bodies) > 1, len(defs) * len(key[1]), defs))
    rows.sort(key=lambda r: (-r[0], -r[2]))
    print(f'{len(rows)} source twin groups (bodies of >= {a.min_tokens} tokens equal once type names, the '
          f'function\'s own name and string literals are masked)')
    for cross, differ, w, defs in rows[:a.top]:
        print(f"{'several files' if cross else 'one file'}, {'types differ' if differ else 'identical text'}, "
              f'{len(defs)} definitions, weight {w}')
        for rel, line, name, head, _ in defs[:6]:
            print(f'   {rel}:{line} {head[-40:]} {name}')


# ---------------------------------------------------------------- test (d)
def nbuckets(names):
    import numpy as np
    from linklayout import LHASH_PRIME
    from gapguess import MAXP, P as SPLIT
    m32 = np.uint64(0xFFFFFFFF)
    L = max(len(s) for s in names)
    arr = np.zeros((len(names), L), dtype=np.uint8)
    ln = np.array([len(s) for s in names])
    for i, s in enumerate(names):
        arr[i, :len(s)] = np.frombuffer(s.encode('latin1'), dtype=np.uint8)
    h = np.zeros(len(names), dtype=np.uint64)
    for j in range(L):
        c = arr[:, j].astype(np.uint64)
        nh = (h + ((c << np.uint64(18)) & m32) + c + ((h >> np.uint64(1)) ^ h)) & m32
        h = np.where(ln > j, nh, h)
    h = h % np.uint64(LHASH_PRIME)
    b = h % np.uint64(MAXP)
    return np.where(b < SPLIT, h % np.uint64(2 * MAXP), b).astype(np.int64)


M32 = 0xFFFFFFFF


def _step(h, c):
    import numpy as np
    m = np.uint64(M32)
    return (h + ((c << np.uint64(18)) & m) + c + ((h >> np.uint64(1)) ^ h)) & m


def kmatrix(words):
    """(byte matrix, lengths) of the candidate names, for frame_buckets."""
    import numpy as np
    L = max(len(w) for w in words)
    arr = np.zeros((len(words), L), dtype=np.uint8)
    for i, w in enumerate(words):
        arr[i, :len(w)] = np.frombuffer(w.encode('latin1'), dtype=np.uint8)
    return arr, np.array([len(w) for w in words])


def _signed(c):
    import numpy as np
    # LINK hashes bytes as signed chars: c - 0x100 for c >= 0x80, taken modulo 2^32
    c = c.astype(np.uint64)
    return np.where(c >= 0x80, (c + np.uint64(M32 + 1 - 0x100)) & np.uint64(M32), c)


def frame_buckets(pieces, kmat):
    """The bucket of pieces[0] + K + pieces[1] + K + ... for every K of kmat (LINK's hash run over the frame)."""
    import numpy as np
    from linklayout import LHASH_PRIME
    from gapguess import MAXP, P as SPLIT
    h0 = 0
    for c in pieces[0].encode('latin1'):
        if c >= 0x80:
            c -= 0x100
        h0 = (h0 + ((c << 18) & M32) + c + ((h0 >> 1) ^ h0)) & M32
    arr, ln = kmat
    h = np.full(len(ln), h0, dtype=np.uint64)
    for piece in pieces[1:]:
        for j in range(arr.shape[1]):
            nh = _step(h, _signed(arr[:, j]))
            h = np.where(ln > j, nh, h)
        for c in piece.encode('latin1'):
            h = _step(h, np.uint64((c - 0x100) & M32 if c >= 0x80 else c))
    h = h % np.uint64(LHASH_PRIME)
    b = h % np.uint64(MAXP)
    return np.where(b < SPLIT, h % np.uint64(2 * MAXP), b).astype(np.int64)


def parse_type(s):
    if s.startswith('prim:'):
        return ('prim', s[5:])
    if s.startswith('enum:'):
        return ('enum', '4', tuple(reversed(s[5:].split('::'))))
    if s.startswith('struct:'):
        return ('cls', 'U', tuple(reversed(s[7:].split('::'))))
    return ('cls', 'V', tuple(reversed(s.split('::'))))


def forms_of(d, a):
    """The access / static codes tried: the given one, else public / protected / private of the same kind."""
    if a.code:
        return a.code.split(',')
    c = d['code']
    if c in 'QAI':
        return ['Q', 'A', 'I']
    if c in 'SKC':
        return ['S', 'K', 'C']
    if c in 'UME':
        return ['U', 'M', 'E']
    return [c]


def dictionary():
    pkl = os.path.join(REPO, '.work', 'run-2026-12-03-eve', 'T1', 'dict.pkl')
    if os.path.exists(pkl):
        import pickle
        return pickle.load(open(pkl, 'rb'))
    import classsearch2
    return sorted(classsearch2.dictionary())


def test(a):
    import numpy as np
    from gapguess import State, prob
    st = State()
    state, sym = load_names()
    byt = collections.defaultdict(list)
    for i, (_, t) in enumerate(st.table):
        byt[t].append(i)
    members, given = [], {}
    for x in a.members:
        addr, _, t = x.partition('=')
        v = int(addr, 16)
        members.append(v)
        if t:
            given[v] = parse_type(t)
    trees = []
    for v in members:
        n = name_of(v, state, sym)
        d = dname.parse(n) if n.startswith('?') else None
        if d is None:
            raise SystemExit(f'{v:X}: no parsable current name ({n!r})')
        trees.append(d)
    _, per = varying(trees)
    T = [given.get(v, per[j]) for j, v in enumerate(members)]
    slots = []
    for j, v in enumerate(members):
        for i in byt.get(v, []):
            w = st.window(i)
            if w is None:
                print(f'{v:X}: slot 0x{st.table[i][0]:X} has no window (an anchor or unbounded): left out')
                continue
            slots.append((j, i, w))
    if not slots:
        raise SystemExit('no testable slot')
    ps = [prob(w[2], w[3]) for _, _, w in slots]
    if a.form in ('class', 'type') or (a.form == 'member' and (a.dict or a.tpl)):
        if a.dict:
            ks = dictionary()
        else:
            src = a.tpl or ''
            if src.startswith('@'):
                src = ','.join(open(src[1:]).read().split())
            ks = [k for k in src.split(',') if k]
        if not ks:
            raise SystemExit('--form class needs --tpl or --dict')
    else:
        ks = [None]
    ms = [m for m in (a.names or '').split(',') if m] or [None]

    def build(d, j, k, m, code):
        e = dict(d)
        e['args'] = tuple(e['args'])
        old = None
        if T[j] is not None and per[j] is not None and T[j] != per[j]:
            old = per[j]
        if m:
            e['name'] = m
        if a.form == 'class':
            outer = list(d['scope']) if a.keep_scope else []
            e['scope'] = [('tpl', k, (T[j],))] + outer
            e['code'] = code[0]
            if code[0] in 'SKC':
                e['conv'] = 'A'
                e['cv'] = None
            elif len(code) > 1 or e['cv'] is None:
                e['cv'] = code[1] if len(code) > 1 else 'A'
                e['conv'] = 'E'
        elif a.form == 'free':
            e['scope'] = []
            e['code'] = 'Y'
            e['cv'] = None
            e['conv'] = 'A'
        elif a.form == 'type':
            if k is not None and T[j] is not None:
                e = _subst(e, T[j], ('cls', T[j][1] if T[j][0] == 'cls' else 'V', (k,)))
        elif a.form == 'member':
            e['scope'] = [k] if k is not None else ([a.scope] if a.scope else list(d['scope']))
            e['code'] = code[0]
            if code[0] in 'SKC':
                e['conv'] = 'A'
                e['cv'] = None
            elif len(code) > 1 or e['cv'] is None:
                e['cv'] = code[1] if len(code) > 1 else 'A'
                e['conv'] = 'E'
        if old is not None:
            e = _subst(e, old, T[j])
        return dname.enc(e)

    codes = forms_of(trees[0], a) if a.form != 'free' else ['Y']
    if a.form == 'class' and not a.code:
        codes = ['S', 'Q', 'A', 'I'] if trees[0]['code'] in 'YSKC' else forms_of(trees[0], a)
    if a.cv and a.form != 'free':
        codes = [c[0] + cv for c in codes for cv in 'AB' if c[0] not in 'SKCY'] +             [c for c in codes if c[0] in 'SKCY']
    cands = [(k, m) for m in ms for k in ks]      # index = m_index * len(ks) + k_index
    N = len(cands)
    hits = np.zeros(N, dtype=np.int64)
    which = [[] for _ in range(N)] if N <= 20000 else None
    kmat = kmatrix(ks) if ks[0] is not None else None
    # Dependent slots: names that differ only in their last DEP_TAIL characters (overloads over int / float /
    # char ...: `...PAH@Z`, `...PAM@Z`) hash a fixed distance apart, so one prefix that lands one of them lands
    # all of them (their real names sit next to each other in the order for the same reason). Such slots count
    # as one test: a cluster hits when any of its slots does.
    cur = [build(trees[j], j, SENT_K if ks[0] is not None else None, ms[0], codes[0]) for j, _, _ in slots]
    cl = list(range(len(slots)))
    for x in range(len(slots)):
        for y in range(x):
            n0 = os.path.commonprefix([cur[x], cur[y]])
            if len(n0) >= max(len(cur[x]), len(cur[y])) - DEP_TAIL:
                cl[x] = cl[y]
                break
    clusters = sorted(set(cl))
    cps = [max(p for c2, p in zip(cl, ps) if c2 == c) for c in clusters]
    clhit = {c: np.zeros(N, dtype=bool) for c in clusters}
    for (j, i, w), p, c in zip(slots, ps, cl):
        lo, hi, nl, nh = w
        d = trees[j]
        for mi, m in enumerate(ms):
            best = np.zeros(len(ks), dtype=bool)
            for code in codes:
                # the name is a fixed frame around K: hashed once up to K, then K's characters for every
                # candidate at once, then the rest (a K equal to another name of the frame would back-reference
                # it in the real name: rare, and such a candidate is only missed)
                f = build(d, j, SENT_K if kmat is not None else None, m, code)
                if kmat is None:
                    b = nbuckets([f])
                else:
                    b = frame_buckets(f.split(SENT_K), kmat)
                best |= (b >= nl) & (b <= nh)
            clhit[c][mi * len(ks):(mi + 1) * len(ks)] |= best
            if which is not None:
                for q in np.nonzero(best)[0]:
                    which[mi * len(ks) + q].append(members[j])
    for c in clusters:
        hits += clhit[c]
    kf = len(codes)
    dist = np.zeros(len(clusters) + 1)
    dist[0] = 1
    for p in cps:
        q = min(1.0, p * kf)
        dist = np.concatenate([dist * (1 - q), [0]]) + np.concatenate([[0], dist * q])
    obs = collections.Counter(hits.tolist())
    if len(clusters) < len(slots):
        print(f'{len(slots)} slots in {len(clusters)} independent clusters (names differing only in their last '
              f'{DEP_TAIL} characters count once)')
    print(f'{len(slots)} slots of {len(members)} members, form {a.form}, {N} candidates x {kf} codes '
          f'({"".join(codes)}); near-part chance per slot {min(ps):.1e}..{max(ps):.1e}')
    for j, v in enumerate(members):
        print(f'   {v:X} T={tname(T[j])}  current: {name_of(v, state, sym)[:110]}')
    tailp = np.cumsum(dist[::-1])[::-1]
    for h in range(len(clusters) + 1):
        if obs.get(h) or dist[h] * N > 1e-3:
            print(f'   {h} hits: observed {obs.get(h, 0)}, expected by chance {dist[h] * N:.3g}')
    order = np.argsort(-hits, kind='stable')[:a.top]
    for q in order:
        if hits[q] == 0:
            break
        k, m = cands[q]
        chance = tailp[hits[q]] * N
        ex = ''
        if which is not None:
            ex = ' at ' + ','.join('%X' % x for x in which[q])
        j0 = slots[0][0]
        sample = build(trees[j0], j0, k, m, codes[0])
        print(f'   {hits[q]} / {len(clusters)} clusters hit, chance of as many over all candidates {chance:.2g}: '
              f'K={k} M={m or "(own)"}{ex}  e.g. {sample}')
    return 0


SENT_K = 'Kqzxw'
DEP_TAIL = 12


def _subst(e, old, new):
    def walk(x):
        if x == old:
            return new
        if isinstance(x, tuple):
            return tuple(walk(y) for y in x)
        if isinstance(x, list):
            return [walk(y) for y in x]
        return x
    e = dict(e)
    e['ret'] = walk(e['ret'])
    e['args'] = walk(e['args'])
    return e


def leaves(t, out):
    """Every class / enum / primitive subtree of a parsed name (args, ret, template arguments of the scope)."""
    if isinstance(t, tuple) and t and t[0] in ('cls', 'enum', 'prim'):
        out.add(t)
        if t[0] == 'cls':
            for f in t[2]:
                if isinstance(f, tuple) and f[0] == 'tpl':
                    for x in f[2]:
                        leaves(x, out)
        return out
    if isinstance(t, (tuple, list)):
        for x in t:
            leaves(x, out)
    return out


def tree_leaves(d):
    out = set()
    leaves(d['ret'], out)
    leaves(d['args'], out)
    for f in d['scope']:
        if isinstance(f, tuple) and f[0] == 'tpl':
            for x in f[2]:
                leaves(x, out)
        elif isinstance(f, str):
            out.add(('cls', 'V', (f,)))
    return out


def _subst_all(d, old, new):
    def walk(x):
        if x == old:
            return new
        if isinstance(x, tuple):
            return tuple(walk(y) for y in x)
        if isinstance(x, list):
            return [walk(y) for y in x]
        return x
    e = dict(d)
    e['ret'] = walk(e['ret'])
    e['args'] = walk(e['args'])
    sc = []
    for f in e['scope']:
        if isinstance(f, str) and old[0] == 'cls' and old[2] == (f,) and new[0] == 'cls' and len(new[2]) == 1                 and isinstance(new[2][0], str):
            sc.append(new[2][0])
        else:
            sc.append(walk(f))
    e['scope'] = sc
    return e


def propagate(a):
    """(d) without a hypothesis: the rules a clone group's on-order members suggest, each tested on every
    off-order member of the group with a slot. A rule is a method-name change to an on-order member's name, or
    an access / const change to an on-order member's code; k hits among n slots are judged by the Poisson-binomial
    chance of k or more (times the rules tried in the group)."""
    import numpy as np
    from gapguess import State, bk, prob
    st = State()
    state, sym = load_names()
    byt = collections.defaultdict(list)
    for i, (_, t) in enumerate(st.table):
        byt[t].append(i)
    rows = []
    ntested = 0
    for gi, size, members in groups(a.min_size):
        names = {m: name_of(m, state, sym) for m in members}
        trees = {m: dname.parse(names[m]) for m in members if names[m].startswith('?')}
        ons = [m for m in members if state.get(m, ('', False))[1] and trees.get(m)]
        offs = []
        for m in members:
            if m in ons or not trees.get(m):
                continue
            for i in byt.get(m, []):
                w = st.window(i)
                if w is not None:
                    offs.append((m, i, w))
        if not ons or not offs:
            continue
        rules = set()
        for m in ons:
            d = trees[m]
            if d['special'] is None:
                rules.add(('name', d['name']))
            rules.add(('code', d['code'] + (d['cv'] or '')))
            if d['scope'] and isinstance(d['scope'][0], tuple) and d['scope'][0][0] == 'tpl':
                rules.add(('tpl', d['scope'][0][1]))
        rules = sorted(rules)
        for r in rules:
            k, ps, hit, built = 0, [], [], []
            for m, i, w in offs:
                d = dict(trees[m])
                if r[0] == 'name':
                    if d['special'] is not None or d['name'] == r[1]:
                        continue
                    d['name'] = r[1]
                elif r[0] == 'tpl':
                    sc = list(d['scope'])
                    if not sc or not isinstance(sc[0], tuple) or sc[0][0] != 'tpl' or sc[0][1] == r[1]:
                        continue
                    sc[0] = ('tpl', r[1], sc[0][2])
                    d['scope'] = sc
                else:
                    if d['code'] + (d['cv'] or '') == r[1] or d['code'] in 'YSKC' or r[1][0] in 'YSKC':
                        continue
                    d['code'], d['cv'] = r[1][0], (r[1][1:] or None)
                try:
                    nm = dname.enc(d)
                except Exception:
                    continue
                p = prob(w[2], w[3])
                ok = w[2] <= bk(nm) <= w[3]
                if ok:
                    hit.append((m, nm))
                # a slot whose name differs from an earlier one's only at the end hashes a fixed distance from
                # it: one test, not two (see test())
                for c in built:
                    n0 = os.path.commonprefix([c[0], nm])
                    if len(n0) >= max(len(c[0]), len(nm)) - DEP_TAIL:
                        c[1] = max(c[1], p)
                        c[2] = c[2] or ok
                        break
                else:
                    built.append([nm, p, ok])
            ps = [c[1] for c in built]
            k = sum(1 for c in built if c[2])
            ntested += len(ps)
            if not k:
                continue
            dist = np.zeros(len(ps) + 1)
            dist[0] = 1
            for p in ps:
                dist = np.concatenate([dist * (1 - p), [0]]) + np.concatenate([[0], dist * p])
            chance = float(dist[k:].sum()) * len(rules)
            rows.append((chance, gi, r, k, len(ps), hit))
    rows.sort(key=lambda x: x[0])
    total = sum(1 for x in rows)
    print(f'{ntested} (rule, slot) tests; {total} rules with a hit; rules with chance <= {a.max_chance} below '
          f'(chance: of as many hits by luck, times the rules tried in the group)')
    for chance, gi, r, k, n, hit in rows:
        if chance > a.max_chance:
            break
        print(f'G{gi} rule {r[0]} -> {r[1]}: {k} of {n} independent slots, chance {chance:.2g}')
        for m, nm in hit[:a.show]:
            print(f'   {m:X} {nm[:150]}')
        if len(hit) > a.show:
            print(f'   ... {len(hit) - a.show} more')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    s = sub.add_parser('scan', help='ranked clone groups with markers (a), (b), (c)')
    s.add_argument('--min-size', type=int, default=24)
    s.add_argument('--top', type=int, default=40)
    s.add_argument('--show', type=int, default=6, help='members printed per group')
    s.add_argument('--all', action='store_true', help='every group, the known templates included')
    s.add_argument('--out')
    s = sub.add_parser('source', help='normalised-token twins among app/ function bodies (marker c)')
    s.add_argument('--min-tokens', type=int, default=25)
    s.add_argument('--top', type=int, default=40)
    s = sub.add_parser('show', help='one clone group (G<n> or a member address)')
    s.add_argument('what')
    s = sub.add_parser('propagate', help='off-order members renamed into an on-order member\'s form, one type '
                       'swapped (d)')
    s.add_argument('--min-size', type=int, default=0)
    s.add_argument('--max-chance', type=float, default=0.01)
    s.add_argument('--show', type=int, default=8)
    s = sub.add_parser('test', help='a template hypothesis against the thunk order')
    s.add_argument('members', nargs='+', help='ADDR or ADDR=T')
    s.add_argument('--form', choices=('class', 'free', 'member', 'type'), required=True,
                   help='class: K<T>::M; free: function M(.. T ..); member: C::M with C from --scope / --tpl / '
                   '--dict; type: the type argument itself searched (--tpl / --dict), the name kept or --names')
    s.add_argument('--tpl', help='candidate class-template names (form class) or class names (form member, type), '
                   'comma separated, or @FILE (one per line)')
    s.add_argument('--dict', action='store_true', help='the --tpl candidates from the dictionary')
    s.add_argument('--names', help='candidate method names, comma separated (default: each member\'s own)')
    s.add_argument('--code', help='access codes to try, comma separated, each a code and optionally its cv (S,Q,QB);'
                   ' default: the kind of the current name')
    s.add_argument('--cv', action='store_true', help='members: try const and non-const')
    s.add_argument('--scope', help='form member: the class (default: the current one)')
    s.add_argument('--keep-scope', action='store_true', help='form class: nest the template in the current scope')
    s.add_argument('--top', type=int, default=12)
    a = ap.parse_args()
    return {'scan': scan, 'source': source, 'show': show, 'test': test, 'propagate': propagate}[a.cmd](a) or 0


if __name__ == '__main__':
    sys.exit(main())
