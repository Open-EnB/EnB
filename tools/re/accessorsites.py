"""Accessor sites of the dead-read budget devices (NX7, run 2026-11-30; the lever NX6 found).

VC6's inline budget (/Ob2, workflow.md 3.1.1) counts every inline call it expands. A dead read (budgetdev.py's
`dead-read` kind: `x.size();` and the like, kept only to spend the budget) leaves no bytes; neither does an inline
accessor that returns a member (`int Get_Selected() { return(Selected); }`). So where an exact function reads a member
directly and the member's class has a non-virtual inline accessor for it, reading it through the accessor may spend the
budget a dead read spent, with identical code, and the dead read goes (NX6: 14 devices in 7 functions).

This tool lists those sites: for each dead-read row of docs/data/budget-devices.json it finds the function's direct
member reads (`expr->M`, `expr.M`, and a bare `M` of the function's own class), resolves the member's class from the
expression's declared type (parameters, locals, the function's class and its bases, casts, member and method types, file
statics and extern globals, from the class bodies in the tree's headers and the row's own .cpp), and lists that class's
inline accessors that return exactly that member: `return(M);` / `return M;` / `return this->M;`, no arguments,
non-virtual (neither the accessor nor a same-named method of a base is virtual), defined in the class body or as an
`inline C::f()` after it, visible to the file (a header, or the row's own .cpp). A read whose expression type cannot be
resolved is matched lexically (every class declaring M that has such an accessor) and marked `lexical`.

    python tools/re/accessorsites.py [--status held,unmeasured,all] [--all-rows] [--skip-files A,B] [--skip-addresses X,Y]
                                     [--file PATH] [--address 0x...] [--json OUT] [--accessors]

  --status      the rows' measure status to take: held (budget-held), unmeasured, both (default: held,unmeasured)
  --all-rows    also the rows of functions not exact
  --skip-files  file stems to mark out of fence (listed under `fenced`, not as candidates)
  --accessors   print the accessor table (class, member, accessor, file) and stop

Each candidate line: the row's address, file:line, the expression, `class::member -> accessor()`, how the class was
resolved (param, local, member, cast, this, global, lexical), the accessor's use count elsewhere in the tree's .cpp
files (`uses N`: the client's own code calls it), and `object` when the member is a class-type value (an accessor
returning it by value copies it: not a drop-in). Exact rows come first. A candidate is a lead, never a result: each
form is measured (trybatch.py, the device count swept, D272) and kept only with identical code and a control that loses
the function without the accessor.

Trap (NX6): an accessor whose inline body changes the frame or a relocation is not a drop-in (StarbaseViewClass's
Get_Client() for SBaseView->Client); trybatch decides.

Function mode (N26, run 2026-12-02; N22's lever for NOT EXACT functions with a register residue: an accessor cut can
also expose an order residue, so re-run the function's old best forms on the new base):

    python tools/re/accessorsites.py --function 0x5A0D00[,UiInvClass::Foo,...] [--file PATH]
    python tools/re/accessorsites.py --blocker register [--rows any|last|older] [--json OUT]

  --function  addresses or names: an address is found by its `// 0xADDR` comment at file scope in the tree's .cpp
              files (the first function definition after it), a name by its definition; --file limits the search
  --blocker   every NOT EXACT function (progress.py's list) with an attempts.csv row whose blocker contains the word;
              --rows: any row (default), only the latest row, or only older rows (the latest row's blocker lacks it)
Both list every direct member read of the function that has an inline accessor (the line format above), whatever
budget-devices.json says.
"""
import argparse
import collections
import glob
import io
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))

SRC_DIRS = ['app', 'wwlib', 'ww3d2', 'wwmath', 'wwaudio', 'wwdebug', 'wwsaveload', 'wwshade', 'binkmovie', 'libs']
KEYWORDS = set('''return if else while for do switch case default break continue goto sizeof new delete this
    operator typedef static const volatile mutable virtual inline extern friend public private protected class struct
    union enum template typename using namespace throw try catch unsigned signed int char short long float double void
    bool true false NULL register auto'''.split())
# kinds: '' returns M, '&' returns &M (a member object's address), 'Peek' returns M.Peek()
ACC_BODY = re.compile(r'^\s*return\s*\(?\s*(&?)\s*(?:this\s*->\s*)?([A-Za-z_]\w*)\s*(\.\s*Peek\s*\(\s*\))?\s*\)?\s*;\s*$')
KIND_TAG = {'': '', '&': ' [&]', 'Peek': ' [Peek]'}
LVALUE_AFTER = re.compile(r'\s*(?:=(?!=)|\+\+|--|[-+*/%&|^]=|<<=|>>=|\()')


# ----------------------------------------------------------------------------------------------------------------
# text helpers

def read(path):
    return io.open(path, encoding='latin-1', newline='').read().replace('\r\n', '\n')


def strip(s):
    """Comments, string and char literals and preprocessor lines blanked (newlines and offsets kept)."""
    out = list(s)
    i, n = 0, len(s)
    bol = True
    while i < n:
        c = s[i]
        if bol and c == '#':
            j = i
            while j < n:
                if s[j] == '\n' and s[j - 1] != '\\':
                    break
                j += 1
            for k in range(i, j):
                if out[k] != '\n':
                    out[k] = ' '
            i = j
            continue
        if c == '\n':
            bol = True
            i += 1
            continue
        if not c.isspace():
            bol = False
        if s.startswith('//', i):
            j = s.find('\n', i)
            j = n if j < 0 else j
            for k in range(i, j):
                out[k] = ' '
            i = j
        elif s.startswith('/*', i):
            j = s.find('*/', i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] != '\n':
                    out[k] = ' '
            i = j
        elif c in '"\'':
            j = i + 1
            while j < n and s[j] != c and s[j] != '\n':
                j += 2 if s[j] == '\\' else 1
            for k in range(i + 1, min(j, n)):
                out[k] = ' '
            i = j + 1
        else:
            i += 1
    return ''.join(out)


def match_close(s, i, op='{', cl='}'):
    """Index of the bracket closing s[i] (an `op`)."""
    d = 0
    n = len(s)
    while i < n:
        c = s[i]
        if c == op:
            d += 1
        elif c == cl:
            d -= 1
            if d == 0:
                return i
        i += 1
    return -1


def match_open(s, i, op='(', cl=')'):
    d = 0
    while i >= 0:
        c = s[i]
        if c == cl:
            d += 1
        elif c == op:
            d -= 1
            if d == 0:
                return i
        i -= 1
    return -1


def split_top(s, sep=','):
    parts, d, cur = [], 0, []
    for c in s:
        if c in '<([':
            d += 1
        elif c in '>)]':
            d -= 1
        if c == sep and d == 0:
            parts.append(''.join(cur))
            cur = []
        else:
            cur.append(c)
    parts.append(''.join(cur))
    return parts


def norm_type(t):
    """(base type name, pointer level, template argument text or None)."""
    t = re.sub(r'\b(const|volatile|class|struct|union|enum|typename|static|mutable|register|inline|extern|virtual)\b', ' ', t)
    ptr = t.count('*')
    t = t.replace('*', ' ').replace('&', ' ').strip()
    targ = None
    m = re.match(r'^(.*?)<(.*)>\s*$', t)
    if m:
        t, targ = m.group(1).strip(), m.group(2).strip()
    t = t.split('::')[-1].strip() if t else t
    t = re.sub(r'\s+', ' ', t)
    return t, ptr, targ


# ----------------------------------------------------------------------------------------------------------------
# class index

class Klass(object):
    def __init__(self, name, path, line):
        self.name = name
        self.path = path
        self.line = line
        self.bases = []
        self.members = {}                     # name -> (type text, array dims)
        self.methods = collections.defaultdict(list)   # name -> [(ret type, virtual, static, nparams, body or None, line, path)]


class Index(object):
    def __init__(self, root):
        self.root = root
        self.classes = collections.defaultdict(list)   # name -> [Klass]
        self.typedefs = {}
        self.globals = collections.defaultdict(list)   # name -> [(type, path)]
        self.calls = collections.Counter()             # accessor name -> call count in .cpp files
        self.call_files = collections.defaultdict(set)

    # -- parsing
    def add_file(self, path):
        rel = os.path.relpath(path, self.root).replace('\\', '/')
        try:
            s = strip(read(path))
        except Exception:
            return
        self._scope(s, 0, len(s), rel, None)
        for m in re.finditer(r'\btypedef\s+([^;{}()]+?)\s+\**\s*(\w+)\s*;', s):
            base, ptr, _ = norm_type(m.group(1))
            if base and base != m.group(2):
                self.typedefs.setdefault(m.group(2), base)
        if rel.endswith('.cpp'):
            for m in re.finditer(r'(?:\.|->)\s*(\w+)\s*\(', s):
                self.calls[m.group(1)] += 1
                self.call_files[m.group(1)].add(rel)
        # out-of-class inline accessors: inline T C::f() [const] { return M; }
        for m in re.finditer(r'\binline\b([^;{}()]*?)\b(\w+)\s*::\s*(\w+)\s*\(\s*(?:void)?\s*\)\s*(?:const\s*)?\{', s):
            b = m.end() - 1
            e = match_close(s, b)
            if e < 0:
                continue
            for k in self.classes.get(m.group(2), []):
                k.methods[m.group(3)].append((m.group(1).strip(), False, False, 0, s[b + 1:e], s.count('\n', 0, m.start()) + 1, rel))
                break

    def _scope(self, s, a, z, rel, owner):
        """Walk a namespace / file scope (owner None) or a class body (owner Klass) between a and z."""
        i = a
        start = a
        while i < z:
            c = s[i]
            if c == ';':
                self._stmt(s[start:i], s, start, rel, owner)
                start = i + 1
            elif c == '{':
                head = s[start:i]
                e = match_close(s, i)
                if e < 0 or e > z:
                    return
                hm = re.search(r'\b(class|struct|union)\s+(?:\w+\s+)*?(\w+)?\s*(:[^{]*)?$', head.strip()) if not re.search(r'\(', head) else None
                if hm and not re.search(r'\benum\b', head):
                    name = hm.group(2)
                    k = None
                    if name:
                        k = Klass(name, rel, s.count('\n', 0, start) + 1)
                        if hm.group(3):
                            for b in split_top(hm.group(3)[1:]):
                                b = re.sub(r'\b(public|private|protected|virtual)\b', ' ', b)
                                bn, _, _ = norm_type(b)
                                if bn:
                                    k.bases.append(bn)
                        self.classes[name].append(k)
                        self._scope(s, i + 1, e, rel, k)
                    else:
                        # anonymous struct / union: its members belong to the owner (for a union) or to its declarator
                        tmp = Klass('<anon>', rel, 0)
                        self._scope(s, i + 1, e, rel, tmp)
                        if owner is not None and hm.group(1) == 'union':
                            owner.members.update(tmp.members)
                    # a declarator after the closing brace: struct X {...} a, b[3];
                    j = s.find(';', e)
                    decl = s[e + 1:j] if j >= 0 else ''
                    if owner is not None and name and decl.strip() and '{' not in decl:
                        for d in split_top(decl):
                            dm = re.match(r'^\s*([\*&\s]*)(\w+)\s*((?:\[[^\]]*\]\s*)*)', d)
                            if dm:
                                owner.members[dm.group(2)] = ((dm.group(1) or '') + name, dm.group(3).strip())
                    i = (j if j >= 0 and '{' not in decl else e) + 1
                    start = i
                    continue
                if re.search(r'\bnamespace\b', head) or re.search(r'extern\s*$', head.strip()):
                    self._scope(s, i + 1, e, rel, owner)
                elif owner is not None and '(' in head:
                    self._method(head, s[i + 1:e], s, start, rel, owner)
                # enums, function bodies at file scope, initializers: skipped
                i = e + 1
                init = '=' in head and '(' not in head      # an initializer; a default argument or operator= is a function head
                if re.match(r'\s*;', s[i:i + 50]) or init:
                    j = s.find(';', i)
                    if init and j >= 0:
                        i = j
                start = i
                continue
            elif c == '}':
                return
            i += 1

    def _method(self, head, body, s, start, rel, owner):
        h = re.sub(r'\b(public|private|protected)\s*:', ' ', head).strip()
        p = h.find('(')
        if p < 0:
            return
        nm = re.search(r'(~?\w+)\s*$', h[:p])
        if not nm:
            return
        q = match_close(h, p, '(', ')')
        params = h[p + 1:q] if q > 0 else ''
        nparams = 0 if params.strip() in ('', 'void') else len(split_top(params))
        ret = h[:nm.start()]
        owner.methods[nm.group(1)].append((ret.strip(), bool(re.search(r'\bvirtual\b', ret)), bool(re.search(r'\bstatic\b', ret)),
                                           nparams, body, s.count('\n', 0, start) + 1 + head[:len(head) - len(head.lstrip())].count('\n'), rel))

    def _stmt(self, st, s, start, rel, owner):
        st = re.sub(r'\b(public|private|protected)\s*:', ' ', st).strip()
        if not st or re.match(r'(typedef|friend|using|template|enum)\b', st):
            return
        if owner is None:
            # file-scope globals: [extern|static] Type *name [= ...];
            if '(' in st.split('=')[0]:
                return
            dm = re.match(r'^(?:extern\s+|static\s+)?([A-Za-z_][\w:<>,\s]*?)\s*([\*&\s]*)\b(\w+)\s*(\[[^\]]*\])?\s*(=.*)?$', st, re.S)
            if dm and dm.group(1).strip() not in KEYWORDS and dm.group(3) not in KEYWORDS:
                self.globals[dm.group(3)].append((dm.group(1) + (dm.group(2) or ''), rel))
            return
        pre = st.split('=')[0]
        if '(' in pre and not re.search(r'\(\s*\*\s*\w+\s*\)', pre):
            self._method(st, None, s, start, rel, owner)
            return
        st = re.sub(r'\b(static|mutable)\b', ' ', st)
        parts = split_top(st)
        fm = re.match(r'^(.*?)([\*&\s]*)\b(\w+)\s*((?:\[[^\]]*\]\s*)*)(?::\s*\w+)?\s*$', parts[0].split('=')[0].strip(), re.S)
        if not fm:
            return
        base = fm.group(1).strip()
        if not base or base in ('return',):
            return
        owner.members[fm.group(3)] = (base + (fm.group(2) or '').replace(' ', ''), fm.group(4).strip())
        for d in parts[1:]:
            dm = re.match(r'^\s*([\*&\s]*)(\w+)\s*((?:\[[^\]]*\]\s*)*)', d.split('=')[0])
            if dm:
                owner.members[dm.group(2)] = (base + (dm.group(1) or '').replace(' ', ''), dm.group(3).strip())

    # -- queries
    def resolve_name(self, t):
        seen = 0
        while t in self.typedefs and seen < 8 and t not in self.classes:
            t = self.typedefs[t]
            seen += 1
        return t

    def chain(self, cname, seen=None):
        """The class and its bases (by name), nearest first."""
        out = []
        seen = seen or set()
        cname = self.resolve_name(cname)
        if cname in seen:
            return out
        seen.add(cname)
        for k in self.classes.get(cname, []):
            out.append(k)
        for k in self.classes.get(cname, []):
            for b in k.bases:
                out += self.chain(b, seen)
        return out

    def member(self, cname, mname):
        for k in self.chain(cname):
            if mname in k.members:
                return k, k.members[mname]
        return None, None

    def method_ret(self, cname, mname):
        for k in self.chain(cname):
            if mname in k.methods:
                return k.methods[mname][0][0]
        return None

    def is_virtual(self, cname, mname):
        for k in self.chain(cname):
            for m in k.methods.get(mname, []):
                if m[1]:
                    return True
        return False

    def accessors(self, cname, mname, path, kinds=('',)):
        """Non-virtual inline accessors in cname's chain returning member mname (declared in that chain); kinds: '' = M,
        '&' = &M, 'Peek' = M.Peek(). Each entry ends with its kind."""
        out = []
        dk, _ = self.member(cname, mname)
        if dk is None:
            return out
        for k in self.chain(cname):
            for an, ms in k.methods.items():
                for (ret, virt, static, npar, body, line, mpath) in ms:
                    if body is None or npar or static:
                        continue
                    bm = ACC_BODY.match(body)
                    kind = 'Peek' if bm and bm.group(3) else (bm.group(1) if bm else None)
                    if not bm or bm.group(2) != mname or kind not in kinds or (kind == '&' and bm.group(3)):
                        continue
                    # the member it names must be the one the read reaches (not a same-named member of a derived class)
                    mk, _ = self.member(k.name, mname)
                    if mk is not dk:
                        continue
                    if self.is_virtual(k.name, an):
                        continue
                    if not (mpath.endswith('.h') or mpath == path):
                        continue
                    out.append((k.name, an, ret, mpath, line, kind))
        return out


def build_index(root):
    ix = Index(root)
    files = []
    for d in SRC_DIRS:
        files += glob.glob(os.path.join(root, d, '**', '*.h'), recursive=True)
    for f in sorted(files):
        ix.add_file(f)
    for f in sorted(glob.glob(os.path.join(root, 'app', '**', '*.cpp'), recursive=True)):
        ix.add_file(f)
    return ix


# ----------------------------------------------------------------------------------------------------------------
# functions and their member reads

def definitions(s, fname):
    """[(sig start, body open, body close)] of fname's definitions in stripped text s (file scope)."""
    out = []
    pat = re.compile(r'(?<![\w:~])' + re.escape(fname).replace('::', r'\s*::\s*') + r'\s*\(')
    for m in pat.finditer(s):
        p = m.end() - 1
        q = match_close(s, p, '(', ')')
        if q < 0:
            continue
        j = q + 1
        # const, a constructor's initializer list, then the body
        k = j
        while k < len(s) and s[k] not in '{;':
            if s[k] == '(':
                k = match_close(s, k, '(', ')')
            k += 1
        if k >= len(s) or s[k] != '{':
            continue
        tail = s[j:k].strip()
        if tail and not (tail.startswith('const') or tail.startswith(':')):
            continue
        e = match_close(s, k)
        ls = s.rfind('\n', 0, m.start()) + 1
        out.append((ls, p, k, e))
    return out


DECL = r'(?:\b(?:const|class|struct|unsigned|signed)\s+)*\b([A-Za-z_]\w*(?:\s*::\s*\w+)*(?:\s*<[^;(){}]*?>)?)\s*([\*&\s]*?)\s*\b{v}\s*(?=[=;,)\[:(]|$)'


def local_type(text, v, upto):
    """The declared type of v in text before offset upto (the nearest declaration), or None."""
    best = None
    for m in re.finditer(DECL.replace("{v}", re.escape(v)), text[:upto]):
        t = m.group(1)
        if t.split('::')[-1].strip() in KEYWORDS - {'int', 'char', 'short', 'long', 'float', 'double', 'bool', 'unsigned', 'signed', 'void'}:
            continue
        best = t + (m.group(2) or '')
    return best


class Resolver(object):
    def __init__(self, ix, s, path, cls, sig_start, body_end, file_text):
        self.ix, self.s, self.path, self.cls = ix, s, path, cls
        self.sig_start, self.body_end = sig_start, body_end
        self.ftext = file_text

    def ident_type(self, v, at):
        """(type text, how) of identifier v used at offset at."""
        if v == 'this':
            return (self.cls + '*', 'this') if self.cls else (None, None)
        t = local_type(self.s[self.sig_start:self.body_end], v, at - self.sig_start)
        if t:
            return t, 'local'
        if self.cls:
            k, mt = self.ix.member(self.cls, v)
            if mt:
                return mt[0] + ('[]' if mt[1] else ''), 'member'
        t = local_type(self.ftext, v, self.sig_start)       # a file static earlier in the file
        if t:
            return t, 'global'
        g = self.ix.globals.get(v)
        if g:
            return g[0][0], 'global'
        return None, None

    def expr_type(self, e, at):
        """(base class name or None, how) of expression text e (a postfix chain)."""
        e = e.strip()
        how = None
        # primary
        m = re.match(r'^(\w+)', e)
        if e.startswith('('):
            q = match_close(e, 0, '(', ')')
            inner = e[1:q]
            rest = e[q + 1:]
            cm = re.match(r'^\s*\(\s*([A-Za-z_][\w:\s<>]*?\s*\*+)\s*\)\s*(.*)$', inner, re.S)
            if cm:
                t, how = cm.group(1), 'cast'
            else:
                cm2 = re.match(r'^\s*([A-Za-z_][\w:\s<>]*?\s*\*+)\s*\)\s*$', '')
                b, how = self.expr_type(inner, at)
                t = b + '*' if b else None
                if t and inner.strip().startswith('('):
                    how = 'cast'
            if not t:
                return None, None
        elif re.match(r'^(static_cast|reinterpret_cast|const_cast|dynamic_cast)\s*<', e):
            lt = e.index('<')
            gt = match_close(e, lt, '<', '>')
            t, how = e[lt + 1:gt], 'cast'
            q = match_close(e, e.index('(', gt), '(', ')')
            rest = e[q + 1:]
        elif m:
            v = m.group(1)
            rest = e[m.end():]
            if rest.lstrip().startswith('('):
                # a call: a method of the function's class, or a global function
                p = rest.index('(')
                q = match_close(rest, p, '(', ')')
                t = self.ix.method_ret(self.cls, v) if self.cls else None
                rest = rest[q + 1:]
                how = 'method'
            else:
                t, how = self.ident_type(v, at)
            if not t:
                return None, None
        else:
            return None, None
        base, ptr, targ = norm_type(t.replace('[]', ''))
        arr = '[]' in t
        # postfix
        while rest.strip():
            rest = rest.lstrip()
            if rest.startswith('['):
                q = match_close(rest, 0, '[', ']')
                rest = rest[q + 1:]
                if arr:
                    arr = False
                elif targ and base in ('vector', 'deque', 'DynamicVectorClass', 'VectorClass', 'SimpleDynVecClass', 'SimpleVecClass'):
                    base, ptr, targ = norm_type(targ)
                elif targ and base in ('map', 'hash_map'):
                    base, ptr, targ = norm_type(split_top(targ)[1])
                elif ptr:
                    ptr -= 1
                continue
            mm = re.match(r'^(->|\.)\s*(\w+)\s*', rest)
            if not mm:
                return None, None
            name = mm.group(2)
            rest = rest[mm.end():]
            if rest.startswith('('):
                q = match_close(rest, 0, '(', ')')
                rest = rest[q + 1:]
                t = self.ix.method_ret(base, name)
            else:
                _, mt = self.ix.member(base, name)
                t = (mt[0] + ('[]' if mt[1] else '')) if mt else None
            if not t:
                return None, None
            base, ptr, targ = norm_type(t.replace('[]', ''))
            arr = '[]' in t
        return self.ix.resolve_name(base), how


def expr_before(s, i):
    """Start offset of the postfix-expression ending just before offset i (s[i] begins '->' or '.')."""
    j = i - 1
    while j >= 0:
        while j >= 0 and s[j] in ' \t':
            j -= 1
        if j < 0:
            break
        c = s[j]
        if c == ')':
            j = match_open(s, j, '(', ')') - 1
            # a cast's or call's name before it
            k = j
            while k >= 0 and s[k] in ' \t':
                k -= 1
            if k >= 0 and (s[k].isalnum() or s[k] == '_' or s[k] == '>'):
                j = k
                continue
        elif c == ']':
            j = match_open(s, j, '[', ']') - 1
            continue
        elif c == '>' and j > 0 and s[j - 1] != '-':
            # a template argument list (static_cast<T *>)
            d = 0
            while j >= 0:
                if s[j] == '>':
                    d += 1
                elif s[j] == '<':
                    d -= 1
                    if d == 0:
                        break
                j -= 1
            j -= 1
            continue
        elif c.isalnum() or c == '_':
            while j >= 0 and (s[j].isalnum() or s[j] == '_'):
                j -= 1
        else:
            return j + 1
        # a link: '->', '.', '::'
        k = j
        while k >= 0 and s[k] in ' \t':
            k -= 1
        if k >= 1 and s[k - 1:k + 1] in ('->', '::'):
            j = k - 2
            continue
        if k >= 0 and s[k] == '.' and not (k >= 1 and s[k - 1].isdigit()):
            j = k - 1
            continue
        return j + 1
    return 0


def after_full(s, i):
    return s[i:i + 12]


def site_ctx(pre, after):
    """The accessor kinds a read can be replaced with: `&x->M` takes a '&' accessor, `x->M.Peek(` a 'Peek' one, `x->M.f` /
    `x->M[` either the plain accessor or a '&' one (`x->Get()->f`), a plain read the plain accessor."""
    if pre.endswith('&') and not pre.endswith('&&'):
        return ('&',)
    if re.match(r'\s*\.\s*Peek\s*\(', after):
        return ('Peek',)
    if re.match(r'\s*(\.|\[)', after):
        return ('', '&')
    return ('',)


def reads(ix, path, ftext, s, sig_start, body_open, body_close, cls):
    """[(offset, expression, class, member, how, accessors, object?)] of the function's direct member reads."""
    out = []
    rv = Resolver(ix, s, path, cls, sig_start, body_close, s)
    body = s[body_open:body_close]
    for m in re.finditer(r'(->|\.)\s*([A-Za-z_]\w*)', body):
        a = body_open + m.start()
        name = m.group(2)
        after = s[body_open + m.end():body_open + m.end() + 6]
        if LVALUE_AFTER.match(after):
            continue
        if m.group(1) == '.' and a > 0 and s[a - 1].isdigit():
            continue
        st = expr_before(s, a)
        e = s[st:a]
        if not e.strip():
            continue
        pre = s[max(0, st - 3):st].rstrip()
        if pre.endswith('++') or pre.endswith('--'):
            continue
        out.append((a, st, e.strip(), name, site_ctx(pre, after_full(s, body_open + m.end()))))
    if cls:
        for m in re.finditer(r'(?<![\w.>:~])([A-Za-z_]\w*)\b', body):
            name = m.group(1)
            if name in KEYWORDS:
                continue
            k, mt = ix.member(cls, name)
            if not mt:
                continue
            a = body_open + m.start()
            after = s[body_open + m.end():body_open + m.end() + 6]
            if LVALUE_AFTER.match(after):
                continue
            if s[max(0, a - 2):a] == '->' or s[max(0, a - 1):a] == '.':
                continue
            if local_type(s[sig_start:body_close], name, a - sig_start):
                continue
            pre = s[max(0, a - 3):a].rstrip()
            if pre.endswith('++') or pre.endswith('--'):
                continue
            out.append((a, a, 'this', name, site_ctx(pre, after_full(s, body_open + m.end()))))
    res = []
    for (a, st, e, name, ctx) in out:
        if e == 'this' and st == a:
            base, how = cls, 'this'
        else:
            base, how = rv.expr_type(e, st)
        accs = []
        objv = False
        if base:
            accs = ix.accessors(base, name, path, ctx)
            _, mt = ix.member(base, name)
            if mt:
                b, p, _ = norm_type(mt[0])
                objv = (p == 0 and not mt[1] and b in ix.classes)
        else:
            how = 'lexical'
            decl = [cn for cn in ix.classes if any(name in k.members for k in ix.classes[cn])]
            if len(decl) > 3:       # a common member name: no lead without the expression's type
                continue
            for cn in sorted(decl):
                for k in ix.classes[cn]:
                    if name in k.members:
                        for acc in ix.accessors(cn, name, path, ctx):
                            if acc not in accs:
                                accs.append(acc)
                        break
        if accs:
            res.append((a, e, base, name, how, accs, objv))
    return res


CPP_DIRS = SRC_DIRS


def cpp_files(root, only=None):
    """The tree's .cpp files, then its headers (inline definitions), or only the one file."""
    if only:
        return [only.replace('\\', '/')]
    out = []
    for ext in ('*.cpp', '*.h'):
        fs = []
        for d in CPP_DIRS:
            fs += glob.glob(os.path.join(root, d, '**', ext), recursive=True)
        out += sorted(os.path.relpath(f, root).replace('\\', '/') for f in fs)
    return out


HEAD = re.compile(r'(~?[A-Za-z_][\w~]*(?:\s*::\s*~?[\w]+)*)\s*\(')
def depth_at(s, pos):
    return s.count('{', 0, pos) - s.count('}', 0, pos)


LEAD = r'^\s*//\s*@?(?:\(?NOT EXACT\)?[:\s]*)?0x0*{hex}\b'


def attempts_symbol(root, addr):
    """The latest attempts.csv symbol of addr ('' when none)."""
    import csv
    p = os.path.join(root, 'docs', 'data', 'attempts.csv')
    best = ('', '')
    if os.path.exists(p):
        with io.open(p, newline='', encoding='utf-8') as f:
            for r in csv.DictReader(f):
                if int(r['address'], 16) == addr and r['symbol'] and r['date'] >= best[0]:
                    best = (r['date'], r['symbol'])
    return best[1]


def locate(root, target, only=None, cache=None):
    """[(path, name, (sig start, body open, body close))] of the function named or addressed by target.

    An address: a definition whose head line carries `// 0xADDR` first, else the first definition after a comment
    line led by the address (`// 0xADDR ...`, `// NOT EXACT 0xADDR ...`); a comment that only mentions the address
    (a caller, a neighbour) is no anchor. Neither found, or a name that is not attempts.csv's: its symbol's definition.
    """
    cache = {} if cache is None else cache

    def load(p):
        if p not in cache:
            full = os.path.join(root, p)
            if not os.path.exists(full):
                cache[p] = None
            else:
                t = read(full)
                cache[p] = (t, strip(t))
        return cache[p]

    def by_name(name):
        out = []
        for p in cpp_files(root, only):
            ld = load(p)
            if not ld:
                continue
            text, s = ld
            if name.split('::')[-1] not in s:
                continue
            for d in definitions(s, name):
                out.append((p, name, d))
        return out

    if not re.match(r'^(0x)?[0-9A-Fa-f]{5,8}$', target):
        return by_name(target)
    addr = int(target, 16)
    hexs = '%X' % addr
    lead = re.compile(LEAD.format(hex=hexs), re.I | re.M)
    tail = re.compile(r'//[^\n]*\b0x0*' + hexs + r'\b', re.I)
    cands = []
    for p in cpp_files(root, only):
        ld = load(p)
        if not ld:
            continue
        text, s = ld
        if hexs.lower() not in text.lower():
            continue
        for m in tail.finditer(text):
            ls = text.rfind('\n', 0, m.start()) + 1
            if depth_at(s, ls) > 1:
                continue
            code = s[ls:m.start()]
            hm = None
            for h in HEAD.finditer(code):
                if re.sub(r'\s+', '', h.group(1)) not in KEYWORDS:
                    hm = h
                    break
            if hm:
                name = re.sub(r'\s+', '', hm.group(1))
                defs = [d for d in definitions(s, name) if d[1] == ls + hm.end() - 1]
                if defs:
                    cands.append((0, p, name, defs[0]))
                continue
            if not lead.match(text, ls):
                continue
            pos = m.end()
            for h in HEAD.finditer(s, pos):
                if h.start() - pos > 3000:
                    break
                name = re.sub(r'\s+', '', h.group(1))
                if name in KEYWORDS:
                    continue
                defs = [d for d in definitions(s, name) if d[1] == h.end() - 1]
                if defs:
                    cands.append((1, p, name, defs[0]))
                    break
    sym = attempts_symbol(root, addr)
    if sym:
        same = [c for c in cands if c[2].split('::')[-1] == sym.split('::')[-1]]
        if same:
            cands = same
        else:
            found = by_name(re.sub(r'<[^<>]*>', '', sym))
            if not found and only:      # a template's member, defined in its class body
                found = by_name(sym.split('::')[-1])
            if len(found) == 1:
                return found
    cands.sort(key=lambda c: c[0])
    return [cands[0][1:]] if cands else []


def blocker_targets(root, word, rows='any'):
    """[(address, file)] of the NOT EXACT functions whose attempts rows' blocker contains word (rows: any/last/older)."""
    import csv
    sys.path.insert(0, os.path.join(root, 'tools'))
    import progress
    src = progress.Src(None)
    tab = progress.Tables(src)
    sets = progress.Sets(src)
    located, _ = progress.locate_notexact(tab, sets)
    att = collections.defaultdict(list)
    with io.open(os.path.join(root, 'docs', 'data', 'attempts.csv'), newline='', encoding='utf-8') as f:
        for r in csv.DictReader(f):
            att[int(r['address'], 16)].append(r)
    word = word.lower()
    out = []
    for a in sorted(located):
        rs = sorted(att.get(a, []), key=lambda r: r['date'])
        if not rs:
            continue
        hit = [word in (r['blocker'] or '').lower() for r in rs]
        if rows == 'last':
            ok = hit[-1]
        elif rows == 'older':
            ok = any(hit[:-1]) and not hit[-1]
        else:
            ok = any(hit)
        if ok:
            f = (tab.app_funcs.get(a) or {}).get('file') or rs[-1].get('file') or ''
            out.append(('0x%X' % a, f.replace('\\', '/')))
    return out


def function_mode(ix, root, targets, json_out=None):
    """targets: [(target, file or None)]. Prints every accessor site of each function."""
    cache = {}
    res = []
    nfun = 0
    for tgt, only in targets:
        found = locate(root, tgt, only, cache)
        if not found and only:
            found = locate(root, tgt, None, cache)
        if not found:
            print('== %s %s: not found' % (tgt, only or ''))
            continue
        for (path, name, d) in found:
            nfun += 1
            text, s = cache[path]
            cls = '::'.join(name.split('::')[:-1]).split('::')[-1] if '::' in name else None
            if cls and cls not in ix.classes:
                r = ix.resolve_name(cls)
                cls = r if r in ix.classes else None
            sites = reads(ix, path, text, s, d[0], d[2], d[3], cls)
            print('== %s %s:%d %s: %d sites' % (tgt, path, s.count('\n', 0, d[0]) + 1, name, len(sites)))
            for (off, e, base, member, how, accs, objv) in sites:
                ln = s.count('\n', 0, off) + 1
                acc = ', '.join('%s::%s()%s uses %d' % (x[0], x[1], KIND_TAG[x[5]], ix.calls[x[1]]) for x in accs)
                print('   %5d  %-40s %s::%s -> %s  (%s%s)' % (ln, (e + '->' + member)[-40:], base or '?', member, acc, how,
                                                           ', object' if objv else ''))
                res.append({'target': tgt, 'file': path, 'function': name, 'line': ln, 'expression': e, 'class': base,
                            'member': member, 'how': how, 'object': objv,
                            'accessors': [{'class': c, 'name': n, 'returns': rt, 'file': f, 'line': l, 'kind': kd, 'uses': ix.calls[n]}
                                          for (c, n, rt, f, l, kd) in accs]})
    if json_out:
        json.dump(res, open(json_out, 'w'), indent=1)
    print('%d functions located, %d accessor sites in %d functions' % (nfun, len(res), len(set((r['file'], r['function']) for r in res))))
    return 0


def row_status(r):
    st = r.get('status') or ''
    if st.startswith('budget-held'):
        return 'held'
    if st.startswith('unmeasured'):
        return 'unmeasured'
    if st.startswith('both exact'):
        return 'free'
    return st.split(' ')[0]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--root', default=ROOT)
    ap.add_argument('--status', default='held,unmeasured')
    ap.add_argument('--all-rows', action='store_true')
    ap.add_argument('--skip-files', default='')
    ap.add_argument('--skip-addresses', default='')
    ap.add_argument('--file')
    ap.add_argument('--address')
    ap.add_argument('--json')
    ap.add_argument('--accessors', action='store_true')
    ap.add_argument('--keep-gone', action='store_true', help='also rows whose dead reads are no longer in the function')
    ap.add_argument('--function', help='addresses or names (comma list): list the accessor sites of these functions')
    ap.add_argument('--blocker', help='the NOT EXACT functions whose attempts rows name this blocker')
    ap.add_argument('--rows', default='any', choices=['any', 'last', 'older'])
    a = ap.parse_args(argv)
    root = a.root
    ix = build_index(root)
    if a.function or a.blocker:
        targets = [(x.strip(), a.file) for x in (a.function or '').split(',') if x.strip()]
        if a.blocker:
            targets += [(ad, f or None) for (ad, f) in blocker_targets(root, a.blocker, a.rows)]
        return function_mode(ix, root, targets, a.json)
    if a.accessors:
        n = 0
        for cn in sorted(ix.classes):
            for k in ix.classes[cn]:
                for an, ms in sorted(k.methods.items()):
                    for (ret, virt, static, npar, body, line, mpath) in ms:
                        bm = ACC_BODY.match(body or '')
                        if bm and not npar and ix.member(cn, bm.group(2))[1]:
                            print('%-32s %-24s %-28s %s%s:%d uses %d' % (cn, bm.group(2), an + '()' + KIND_TAG['Peek' if bm.group(3) else bm.group(1)], 'virtual ' if ix.is_virtual(cn, an) else '',
                                                                       mpath, line, ix.calls[an]))
                            n += 1
        print(n, 'accessors')
        return 0
    rows = json.load(open(os.path.join(root, 'docs', 'data', 'budget-devices.json')))['rows']
    want = set(a.status.split(','))
    skipf = set(x for x in a.skip_files.split(',') if x)
    skipa = set(int(x, 16) for x in a.skip_addresses.split(',') if x)
    groups = collections.OrderedDict()
    for r in rows:
        if r['kind'] != 'dead-read':
            continue
        if 'all' not in want and row_status(r) not in want:
            continue
        if not a.all_rows and not r['exact']:
            continue
        if a.file and r['file'] != a.file.replace('\\', '/'):
            continue
        if a.address and (not r['address'] or int(r['address'], 16) != int(a.address, 16)):
            continue
        groups.setdefault((r['file'], r['function']), []).append(r)
    cache = {}
    out = []
    nfun = 0
    for (path, fn), rs in sorted(groups.items(), key=lambda kv: (not kv[1][0]['exact'], kv[0])):
        full = os.path.join(root, path)
        if not os.path.exists(full):
            continue
        if path not in cache:
            t = read(full)
            cache[path] = (t, strip(t))
        text, s = cache[path]
        name = fn.split('(')[0].strip()
        defs = definitions(s, name)
        if not defs:
            continue
        lines = [ln for r in rs for ln in (r.get('lines') or [])]
        pick = None
        for d in defs:
            l0, l1 = s.count('\n', 0, d[0]) + 1, s.count('\n', 0, d[3]) + 1
            if any(l0 <= ln <= l1 for ln in lines):
                pick = d
                break
        pick = pick or defs[0]
        cls = '::'.join(name.split('::')[:-1]).split('::')[-1] if '::' in name else None
        if cls and cls not in ix.classes:
            cls = ix.resolve_name(cls) if ix.resolve_name(cls) in ix.classes else None
        nfun += 1
        sites = reads(ix, path, text, s, pick[0], pick[2], pick[3], cls)
        if not sites:
            continue
        # the dead reads still in the function now (the table may be older than the tree)
        body = text[pick[2]:pick[3]]
        stmts = set(x.strip() for r in rs for x in (r.get('source') or '').split(';;') if x.strip().endswith(';'))
        live = sum(body.count(x) for x in stmts)
        if not live and not a.keep_gone:
            continue
        stem = os.path.splitext(os.path.basename(path))[0]
        fenced = stem in skipf or any(r['address'] and int(r['address'], 16) in skipa for r in rs)
        for (off, e, base, member, how, accs, objv) in sites:
            ln = s.count('\n', 0, off) + 1
            out.append({'addresses': sorted(set(r['address'] or '?' for r in rs)), 'file': path, 'function': fn, 'line': ln,
                        'exact': rs[0]['exact'], 'status': sorted(set(row_status(r) for r in rs)),
                        'devices': live, 'expression': e, 'class': base,
                        'member': member, 'how': how, 'object': objv, 'fenced': fenced,
                        'accessors': [{'class': c, 'name': n, 'returns': rt, 'file': f, 'line': l, 'kind': kd, 'uses': ix.calls[n]}
                                      for (c, n, rt, f, l, kd) in accs]})
    if a.json:
        json.dump(out, open(a.json, 'w'), indent=1)
    last = None
    nc = nf = 0
    for c in out:
        key = (c['file'], c['function'])
        if key != last:
            print('== %s %s %s [%s] %s, %d dead reads in the function%s' % (' '.join(c['addresses']), c['file'], c['function'],
                  'exact' if c['exact'] else 'not exact', '/'.join(c['status']), c['devices'], '  FENCED' if c['fenced'] else ''))
            last = key
        acc = ', '.join('%s::%s()%s uses %d' % (x['class'], x['name'], KIND_TAG[x.get('kind', '')], x['uses']) for x in c['accessors'])
        print('   %5d  %-40s %s::%s -> %s  (%s%s)' % (c['line'], (c['expression'] + '->' + c['member'])[-40:],
              c['class'] or '?', c['member'], acc, c['how'], ', object' if c['object'] else ''))
        if c['fenced']:
            nf += 1
        else:
            nc += 1
    print('%d functions scanned, %d candidate reads (%d fenced) in %d functions' % (nfun, nc + nf, nf, len(set((c['file'], c['function']) for c in out))))
    return 0


if __name__ == '__main__':
    sys.exit(main())
