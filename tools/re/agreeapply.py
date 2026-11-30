#!/usr/bin/env python3
"""Apply a name vote's agree.tsv (namevote.py export: cross-model agreement names) to app/ (D292, the census's §4).

    python tools/re/agreeapply.py plan    --agree TSV --out DIR [--tree DIR] [--exclude TSV ...] [--skip TSV]
    python tools/re/agreeapply.py apply   --agree TSV --out DIR --batch NAME [--batch NAME ...] [--skip TSV]
    python tools/re/agreeapply.py named   --out DIR --batch NAME ...   # symbols_named.json `replaces` rows + --apply-named
    python tools/re/agreeapply.py refused --out DIR --batch NAME ... --skip TSV   # compile errors -> skip rows

The loop per batch: apply, named, verify.py, refused (on compile errors: revert, apply again with --skip),
pairs_cmp.py (0 pairs moved), commit; then plan again (offsets move).

`plan` reads the tree (app/, stubs/, programs/, tests/ to edit; the EA libraries read only), decides every row
(applied or parked with a reason) and writes, under --out: plan.tsv (one line per row: status, reason, the
normalised name, the entity, the edit count, the batch), parked-<reason>.tsv per park reason, batches.tsv and
counts.txt. `apply` recomputes the same plan on the current tree and writes the edits of the named batches only
(token renames, then the NAME tags of the declaring lines). Rerun `plan` after a batch lands: offsets move.

Rules (brief §4):
  * keep rows (kind builder / score1): no rename, the declaration's tag rises to `NAME 3 agree qwen+sonnet`;
  * rename rows (strength all / cross): `NAME 3 agree qwen+sonnet; was <old>`, the new name normalised to
    conventions.md §1 by the declaration's kind;
  * parked: hash = miss (signature leads), hash hit for another class, ambiguous keys, the old name tagged
    NAME 5, a new name already in the scope, two old names of one scope onto one new name, rows that disagree on
    one entity, names hash-hit rows rename (--exclude, BB2's list), declarations in generator-written files or
    named by a generator's input, and every case the scan cannot resolve safely (listed by reason).
Scope-aware: a parameter / local renames inside its function (prototype and definitions together, positions
matched, so header and .cpp names agree); a member through its class hierarchy (slotrename.py's type
resolution for `x.m` / `p->m`, the enclosing class for unqualified uses); a global everywhere, only when no other
declaration anywhere has the name. Comments and strings are not renamed, except the tag brackets and `Q::old`
mentions (and every comment mention of a name no other declaration shares).
"""
import argparse
import bisect
import collections
import csv
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT0 = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT0, 'tools', 're'))
import declcensus as dc  # noqa: E402
import nametag  # noqa: E402
import slotrename as sr  # noqa: E402

EDIT_DIRS = ('app', 'stubs', 'programs', 'tests')
EA_DIRS = ('ww3d2', 'wwaudio', 'wwdebug', 'wwlib', 'wwmath', 'wwsaveload', 'wwshade', 'binkmovie', 'libs')
SDK_DIRS = ('directx8', 'stl-3.3', 'radtools')
EXTS = ('.h', '.hpp', '.cpp', '.inl', '.c')
SHARED = ('app/client/sclient.h', 'app/client/client.h', 'app/packets/pk.h')
GEN_INPUTS = ('tools/re/auxroots_names.json', 'docs/data/packet-factory.txt')    # the names generators write
GEN_OUTPUTS = ('app/packets/pk.cpp', 'tests/udpreplay/pk_ctor_stubs.cpp')       # besides the GENERATED-headed files
VOTERS = 'qwen+sonnet'
MAX_BATCH = 350
ASSERT_RE = re.compile(r'(?i)assert|^FAIL_IF|^VERIFY|^WWVERIFY')    # G_ASSERT, WWASSERT, FAIL_IF: they stringise
IDENT = re.compile(r'[A-Za-z_]\w*')
CPP_WORDS = set('''asm auto bool break case catch char class const const_cast continue default delete do double
dynamic_cast else enum explicit export extern false float for friend goto if inline int long mutable namespace new
operator private protected public register reinterpret_cast return short signed sizeof static static_cast struct
switch template this throw true try typedef typeid typename union unsigned using virtual void volatile wchar_t
while and or not xor bitand bitor compl __asm __int8 __int16 __int32 __int64 __cdecl __stdcall __fastcall
__declspec __inline __forceinline small near far pascal cdecl interface min max IN OUT OPTIONAL TRUE FALSE NULL
DELETE ERROR CONST VOID BOOL BYTE WORD DWORD UINT LONG HANDLE errno stdin stdout stderr'''.split())
# Win32 names that are macros (A/W pairs and others) in VC6's SDK headers, which are not in the tree
WIN_MACROS = set('''GetObject SendMessage PostMessage LoadString CreateFont DrawText GetMessage PeekMessage
DispatchMessage CreateWindow CreateWindowEx GetClassName CopyFile DeleteFile MoveFile FindResource LoadImage LoadIcon
LoadCursor LoadBitmap LoadMenu GetCurrentTime Yield GetFreeSpace TextOut SetProp GetProp RemoveProp CreateEvent
CreateMutex CreateSemaphore GetUserName GetComputerName RegisterClass UnregisterClass GetCommandLine
GetModuleFileName GetModuleHandle CreateFile FindWindow CreateDirectory RemoveDirectory GetTempPath GetTempFileName
ReportEvent PlaySound MessageBox GetVersion GetVersionEx FindFirstFile FindNextFile GetFileAttributes
SetFileAttributes GetCurrentDirectory SetCurrentDirectory GetWindowText SetWindowText GetWindowLong SetWindowLong
DefWindowProc CallWindowProc RegisterWindowMessage CreateDialog DialogBox GetDlgItemText SetDlgItemText
GetPrivateProfileString WritePrivateProfileString GetProfileString LoadLibrary GetEnvironmentVariable
SetEnvironmentVariable OutputDebugString CreateProcess ExpandEnvironmentStrings FormatMessage CharUpper CharLower
CompareString GetTextExtentPoint32 GetTextMetrics EnumFonts CreateFontIndirect AppendMenu InsertMenu ModifyMenu
GetDateFormat GetTimeFormat GetNumberFormat RegOpenKey RegOpenKeyEx RegQueryValue RegQueryValueEx RegSetValue
RegSetValueEx RegCreateKey RegCreateKeyEx RegDeleteKey RegDeleteValue RegEnumKey RegEnumValue StartDoc
GetObjectType SetWindowsHookEx GetClassInfo GetClassLong SetClassLong IsDialogMessage TranslateAccelerator
LoadAccelerators GetMonitorInfo EnumDisplaySettings ChangeDisplaySettings CreateDC GetFullPathName
GetShortPathName GetLongPathName SearchPath GetDriveType GetDiskFreeSpace GetVolumeInformation lstrcpy lstrcat
lstrlen lstrcmp lstrcmpi wsprintf wvsprintf CopyMemory ZeroMemory FillMemory MoveMemory GetFirstChild
GetNextSibling GetPrevSibling GetNextWindow FreeModule MAKEINTRESOURCE TEXT RGB'''.split())


# --------------------------------------------------------------------------------------------- reading the tree

def read(root, rel):
    with open(os.path.join(root, rel), 'r', encoding='latin-1', newline='') as f:
        return f.read()


def masks(text):
    """(code: comments and strings blanked; strs: True at the offsets inside string / char literals). Same length."""
    code = sr.mask(text)
    strs = bytearray(len(text))
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if c == '/' and text.startswith('//', i):
            j = text.find('\n', i)
            i = n if j < 0 else j
        elif c == '/' and text.startswith('/*', i):
            j = text.find('*/', i + 2)
            i = n if j < 0 else j + 2
        elif c in '"\'':
            j = i + 1
            while j < n and text[j] != c and text[j] != '\n':
                j += 2 if text[j] == '\\' else 1
            for k in range(i, min(j + 1, n)):
                strs[k] = 1
            i = j + 1
        else:
            i += 1
    return code, strs


def blank_preproc(code):
    """Preprocessor lines (with continuations) blanked, offsets kept: the census's input."""
    out = list(code)
    lines = code.split('\n')
    off, cont = 0, False
    for ln in lines:
        if cont or ln.lstrip().startswith('#'):
            for k in range(off, off + len(ln)):
                out[k] = ' '
            cont = ln.rstrip().endswith('\\')
        off += len(ln) + 1
    return ''.join(out)


class ODecl(dc.Decl):
    pass


class OCensus(dc.Census):
    """declcensus.Census with offsets: every declaration's offset, every function's parameter span, body span and
    signature, every brace scope's span."""

    def __init__(self, path, text):
        self.path, self.text = path, text
        self.code, self.strs = masks(text)
        clean = blank_preproc(self.code)
        self.tags = {}
        for i, line in enumerate(text.split('\n'), 1):
            if 'NAME' in line and '//' in line:
                found = nametag.parse(line)[1]
                if found:
                    self.tags[i] = found
        self.starts = [0] + [m.end() for m in re.finditer(r'\n', text)]
        self.toks = []
        for m in dc.TOKEN.finditer(clean):
            k = m.lastgroup
            if k in ('nl', 'ws', 'other'):
                continue
            self.toks.append((m.group(), self.line(m.start()), m.start()))
        self.decls, self.stack, self.spans, self.funcs, self.meta = [], [], [], [], []
        self._lastfunc, self._cur = None, 0
        self.run()

    def line(self, off):
        return bisect.bisect_right(self.starts, off)

    def run(self):
        toks = self.toks
        n = len(toks)
        i, stmt, paren = 0, [], 0
        while i < n:
            t = toks[i]
            s = t[0]
            self._cur = i
            if s in ('(', '['):
                paren += 1
                stmt.append(t)
            elif s in (')', ']'):
                paren -= 1
                stmt.append(t)
            elif paren > 0:
                stmt.append(t)
            elif s == '{':
                self.open_brace(stmt, i)
                stmt = []
            elif s == '}':
                self.close_brace(stmt)
                stmt = []
                if i + 1 < n and toks[i + 1][0] == ';':
                    i += 1
            elif s == ';':
                self.statement(stmt)
                stmt = []
            elif s == ':' and stmt and stmt[-1][0] in ('public', 'private', 'protected') and not stmt[:-1]:
                stmt = []
            elif s == ':' and self.scope() == 'func' and stmt and stmt[0][0] in ('case', 'default'):
                stmt = []
            else:
                stmt.append(t)
            i += 1

    def open_brace(self, stmt, i):
        n0 = len(self.stack)
        self._lastfunc = None
        words = [t[0] for t in stmt]
        if words and words[-1] == '=' and len(words) > 2:
            sc = self.scope()
            body = self.strip_template(stmt[:-1])
            if sc in ('ns', 'class'):
                if '(' not in words:
                    self.variables(body, 'member' if sc == 'class' else 'global')
            elif sc in ('func', 'block'):
                self.local(body)
        dc.Census.open_brace(self, stmt, i)
        if len(self.stack) > n0:
            kind = self.stack[-1][0]
            self.meta.append((self.toks[i][2], self._lastfunc if kind == 'func' else None))

    def close_brace(self, stmt):
        if self.stack:
            kind, name = self.stack[-1][0], self.stack[-1][1]
            off, f = self.meta[-1]
            close = self.toks[self._cur][2]
            self.spans.append((kind, name, off, close))
            if kind == 'func' and f is not None:
                f.body = (off, close)
            dc.Census.close_brace(self, stmt)
            self.meta.pop()

    def enclosing_func(self):
        for ent, m in zip(reversed(self.stack), reversed(self.meta)):
            if ent[0] == 'func':
                return m[1]
        return None

    def add(self, kind, tok, qual=None):
        d = ODecl(kind, tok[0], tok[1], qual or self.cls(), self.path)
        d.off = tok[2] if len(tok) > 2 else None
        d.inclass = self.scope() == 'class'
        d.enum = self.scope() == 'enum'
        d.fn = self.enclosing_func() if kind == 'local' else None
        d.body, d.pos = None, None
        self.decls.append(d)
        return d

    def function(self, toks, info, definition):
        name, line, group, idx, _ = info
        qual = None
        if idx >= 2 and toks[idx - 1][0] == '::' and dc.is_ident(toks[idx - 2][0]):
            qual = toks[idx - 2][0]
        tok = toks[idx] if not name.startswith('operator') else (name, line, toks[idx][2])
        d = self.add('function', tok, qual)
        d.cls = qual if qual else self.cls()
        d.qualified = qual is not None
        d.definition = definition
        po = next((k for k in range(idx + 1, len(toks)) if toks[k][0] == '('), None)
        if po is None:
            d.pspan, d.pline, d.sig, d.nparams = (d.off, d.off), d.line, (), 0
        else:
            pc = dc.match_close(toks, po)
            d.pspan, d.pline = (toks[po][2], toks[pc][2]), toks[pc][1]
            parts = dc.split_top(group) if group else []
            if len(parts) == 1 and [t[0] for t in parts[0]] in (['void'], []):
                parts = []
            sig = []
            for k, p in enumerate(parts):
                nm = dc.param_name(p)
                cut = next((j for j, t in enumerate(p) if t[0] == '='), len(p))
                sig.append(' '.join(t[0] for t in p[:cut] if t is not nm))
                if nm:
                    pd = self.add('param', nm, None)
                    pd.func, pd.pos = d, k
            d.sig, d.nparams = tuple(sig), len(parts)
        words = [t[0] for t in toks[:idx]]
        d.static = 'static' in words
        d.virtual = 'virtual' in words
        self._lastfunc = d
        self.funcs.append(d)


class Tree:
    def __init__(self, root):
        self.root = root
        self.files = {}      # rel -> OCensus (EDIT_DIRS and EA_DIRS)
        self.edit = []       # rels of EDIT_DIRS
        for dirs, edit in ((EDIT_DIRS, True), (EA_DIRS, False)):
            for d in dirs:
                for base, _, names in os.walk(os.path.join(root, d)):
                    for nm in sorted(names):
                        if nm.lower().endswith(EXTS):
                            rel = os.path.relpath(os.path.join(base, nm), root).replace('\\', '/')
                            self.files[rel] = OCensus(rel, read(root, rel))
                            if edit:
                                self.edit.append(rel)
        dc.score_all([self.files[r] for r in self.edit if r.startswith('app/')])
        self.ea_tokens = set()
        for r, c in self.files.items():
            if not r.startswith(EDIT_DIRS):
                self.ea_tokens.update(IDENT.findall(c.code))
        self.macros = set(WIN_MACROS)
        for r, c in self.files.items():
            self.macros.update(re.findall(r'(?m)^\s*#\s*define\s+(\w+)', c.text))
        for d in SDK_DIRS:
            for base, _, names in os.walk(os.path.join(root, d)):
                for nm in names:
                    if nm.lower().endswith(('.h', '.hpp', '.inl')) or '.' not in nm:
                        try:
                            self.macros.update(re.findall(r'(?m)^\s*#\s*define\s+(\w+)', read(root, os.path.join(base, nm))))
                        except OSError:
                            pass
        # identifier index of the editable trees: name -> [(rel, offset, where)] where: code / pre / comment / string
        self.idx = collections.defaultdict(list)
        for r in self.edit:
            c = self.files[r]
            clean = blank_preproc(c.code)
            for m in IDENT.finditer(c.text):
                o = m.start()
                if o and (c.text[o - 1].isalnum() or c.text[o - 1] == '_'):
                    continue
                if c.code[o] == ' ':
                    where = 'string' if c.strs[o] else 'comment'
                elif clean[o] == ' ':
                    where = 'pre'
                else:
                    where = 'code'
                self.idx[m.group()].append((r, o, where))
        # declarations by name (every tree), classes
        self.decls = collections.defaultdict(list)
        self.members = collections.defaultdict(set)     # class -> names declared in its body
        self.class_files = collections.defaultdict(set)  # class -> rels declaring its body
        self.class_spans = collections.defaultdict(list)  # class -> [(rel, open, close)]
        self.funcs = collections.defaultdict(list)      # (cls, name) -> [function decl]
        self.funcs_by_cls = collections.defaultdict(list)
        for r, c in self.files.items():
            for d in c.decls:
                self.decls[d.name].append(d)
                if d.inclass and d.cls and d.kind != 'param':
                    self.members[d.cls].add(d.name.lstrip('~'))
                if d.kind == 'function':
                    self.funcs[d.cls, d.name].append(d)
                    self.funcs_by_cls[d.cls].append(d)
            for kind, name, o, cl in c.spans:
                if kind == 'class' and name:
                    self.class_files[name].add(r)
                    self.class_spans[name].append((r, o, cl))
        # slotrename's index for the hierarchy and the static types of expressions
        old = sr.DIRS
        sr.DIRS = EDIT_DIRS + EA_DIRS
        try:
            self.si = sr.Index(root)
        finally:
            sr.DIRS = old
        self.si_files = {s.rel: s for s in self.si.files}
        self._closure = {}
        self.by_base = collections.defaultdict(list)
        for r in self.files:
            self.by_base[os.path.basename(r).lower()].append(r)

    def includes_closure(self, rel):
        """Base names (lower case) of the files rel includes, directly or not, itself included."""
        if rel in self._closure:
            return self._closure[rel]
        seen, todo = set(), [os.path.basename(rel).lower()]
        while todo:
            b = todo.pop()
            if b in seen:
                continue
            seen.add(b)
            for r in self.by_base.get(b, ()):
                s = self.si_files.get(r)
                if s:
                    todo.extend(s.includes)
        self._closure[rel] = seen
        return seen

    def is_ea(self, rel):
        return not rel.startswith(EDIT_DIRS)


# --------------------------------------------------------------------------------------------- names

def words(name):
    out = []
    for chunk in re.sub(r'^m_', '', name).split('_'):
        out += re.findall(r'[A-Z]+(?![a-z])|[A-Z][a-z0-9]*|[a-z][a-z0-9]*|\d+', chunk)
    return [w for w in out if w]


METHOD = re.compile(r'[A-Z][A-Za-z0-9]*(?:_[A-Z0-9][A-Za-z0-9]*)*\Z')
CAMEL = re.compile(r'[A-Z][A-Za-z0-9]*\Z')
LCAMEL = re.compile(r'[a-z][A-Za-z0-9]*\Z')
SNAKE = re.compile(r'[a-z][a-z0-9]*(?:_[a-z0-9]+)*\Z')
UPPER = re.compile(r'[A-Z][A-Z0-9]*(?:_[A-Z0-9]+)*\Z')


def cap(w):
    return w[:1].upper() + w[1:]


def normalise(new, old, role, tree, file):
    """The agreed name in conventions.md §1's pattern for the declaration's role."""
    w = words(new)
    if not w:
        return new
    if role == 'method':
        if file.startswith('app/wwudp/') and (LCAMEL.match(old) or LCAMEL.match(new)):
            return new if LCAMEL.match(new) else w[0].lower() + ''.join(cap(x) for x in w[1:])
        return new if METHOD.match(new) else '_'.join(cap(x) for x in w)
    if role == 'member':
        if old.startswith('m_'):
            body = new[2:] if new.startswith('m_') else new
            return 'm_' + (body if CAMEL.match(body) else ''.join(cap(x) for x in w))
        return new if CAMEL.match(new) else ''.join(cap(x) for x in w)
    if role == 'local':
        return new if SNAKE.match(new) else '_'.join(x.lower() for x in w)
    if role == 'enum':
        return new if UPPER.match(new) else '_'.join(x.upper() for x in w)
    if role == 'class':
        n = new if CAMEL.match(new) else ''.join(cap(x) for x in w)
        if not re.search(r'(Class|Struct)$', n):
            if old.endswith('Class'):
                n += 'Class'
            elif old.endswith('Struct'):
                n += 'Struct'
        return n
    if role == 'type':
        return new if CAMEL.match(new) else ''.join(cap(x) for x in w)
    return new      # global variables: the voters' spelling (best_spelling took the old name's shape)


# --------------------------------------------------------------------------------------------- entities

class Park(Exception):
    def __init__(self, reason, detail=''):
        Exception.__init__(self, reason)
        self.reason, self.detail = reason, detail


def prev_char(code, o):
    k = o - 1
    while k >= 0 and code[k] in ' \t\r\n':
        k -= 1
    return k


def qualifier(code, o):
    """('.', None) / ('->', None) / ('::', Q or '') / (None, None) for the token at o."""
    k = prev_char(code, o)
    if k < 0:
        return None, None
    if code[k] == '.':
        return '.', None
    if k >= 1 and code[k - 1:k + 1] == '->':
        return '->', None
    if k >= 1 and code[k - 1:k + 1] == '::':
        q = prev_char(code, k - 1)
        e = q + 1
        while q >= 0 and (code[q].isalnum() or code[q] == '_'):
            q -= 1
        return '::', code[q + 1:e]
    if code[k] == '~':
        return qualifier(code, k)
    return None, None


def in_assert(code, o):
    """True when offset o sits inside the parentheses of an assert-like macro's call."""
    depth = 0
    k = o - 1
    lim = max(0, o - 4000)
    while k >= lim:
        ch = code[k]
        if ch == ')':
            depth += 1
        elif ch == '(':
            if depth == 0:
                e = prev_char(code, k) + 1
                b = e - 1
                while b >= 0 and (code[b].isalnum() or code[b] == '_'):
                    b -= 1
                if ASSERT_RE.search(code[b + 1:e] or '-'):
                    return True
            else:
                depth -= 1
        elif ch in ';{}' and depth == 0:
            return False
        k -= 1
    return False


def span_has(tree, name, rel, a, b, where=('code', 'pre')):
    return any(r == rel and a <= o <= b and w in where for r, o, w in tree.idx.get(name, ()))


def hierarchy_up(tree, cls):
    return tree.si.ancestors(cls) if cls in tree.si.bases else [cls]


def tag_line_of(d):
    return d.pline if d.kind == 'function' else d.line


class Entity:
    """One thing a row names. kind: local (params / locals of a set of functions), member (a class hierarchy's
    member), global."""

    def __init__(self, kind, key):
        self.kind, self.key = kind, key
        self.edits = set()        # (rel, offset, old, new)
        self.tagops = []          # (rel, line, op, old, new)
        self.scope = None
        self.region = []          # (rel, a, b): where the new name would hide another of the same name
        self.role = None
        self.decls = []


def param_group(tree, f):
    """Every prototype / definition of function f's signature: [function decl]."""
    cands = [g for g in tree.funcs.get((f.cls, f.name), ()) if g.nparams == f.nparams]
    same = [g for g in cands if g.sig == f.sig]
    if len(same) >= 2 or len(cands) == len(same):
        return same
    # the signature's spelling differs between header and .cpp (a typedef, `const`): match by the count when
    # no other overload has it
    return cands if len({g.sig for g in cands}) <= 2 and len(cands) <= 2 else same


def plan_local(tree, row, decls, new, keep=False):
    """Parameters and locals called old in the pair: rename each in its function(s)."""
    old = row['old']
    ent = Entity('local', None)
    ent.role = 'local'
    funcs_done = set()
    spans = []      # (rel, a, b, from offset, name in that function)
    for d in decls:
        if d.kind == 'param':
            f = d.func
            grp = param_group(tree, f)
            if not grp:
                raise Park('parameter group not found')
            for g in grp:
                if id(g) in funcs_done:
                    continue
                funcs_done.add(id(g))
                p = next((x for x in tree.files[g.path].decls if x.kind == 'param' and x.func is g and x.pos == d.pos), None)
                if p is None:
                    continue        # unnamed there
                if tree.is_ea(g.path):
                    raise Park('a library declares the function')
                end = g.body[1] if g.body else g.pspan[1]
                spans.append((g.path, g.pspan[0], end, g.pspan[0], p.name, g))
        else:
            f = d.fn
            if f is None or not f.body:
                raise Park('local outside a function body')
            spans.append((d.path, f.pspan[0], f.body[1], d.off, old, f))
    # merge spans of one function: the earliest start
    merged = {}
    for rel, a, b, frm, nm, g in spans:
        k = (rel, a, nm)
        if k in merged:
            merged[k] = (rel, a, b, min(frm, merged[k][3]), nm, g)
        else:
            merged[k] = (rel, a, b, frm, nm, g)
    for rel, a, b, frm, nm, g in merged.values():
        c = tree.files[rel]
        if nm != new and span_has(tree, new, rel, g.off if g.off is not None else a, b):
            raise Park('new name already used in the function', '%s:%d' % (rel, c.line(a)))
        if g.cls and new != old:
            for k in hierarchy_up(tree, g.cls):
                if new in tree.members.get(k, ()):
                    raise Park('new name is a member of the class', k)
        for r, o, w in (() if keep else tree.idx.get(nm, ())):
            if r != rel or not (frm <= o <= b):
                continue
            if w == 'pre':
                raise Park('used in a preprocessor line', '%s:%d' % (rel, c.line(o)))
            if w != 'code':
                continue
            q, _ = qualifier(c.code, o)
            if q is not None:
                continue
            if in_assert(c.code, o):
                raise Park('used in an assert expression', '%s:%d' % (rel, c.line(o)))
            ent.edits.add((rel, o, nm, new))
        if nm != old:
            ent.mismatch = True
    if not keep:
        for rel in {m[0] for m in merged.values()}:
            c = tree.files[rel]
            for r, o, w in tree.idx.get(old, ()):
                if r == rel and w == 'comment' and quoted(c.text, o, len(old)):
                    raise Park("a comment quotes it (the client's text)", '%s:%d' % (rel, c.line(o)))
    ent.scope = tuple(sorted((rel, a) for rel, a, b, frm, nm, g in merged.values()))
    ent.region = [(rel, a, b) for rel, a, b, frm, nm, g in merged.values()]
    ent.decls = decls
    # tags: the function's tagged declaration takes an entry; other declarations' tags mentioning the name too
    for d in decls:
        if d.kind == 'param':
            grp = param_group(tree, d.func)
            prim = primary_decl(tree, grp)
            for g in grp:
                ln = g.pline
                mentions = any(old in (t.subjects + [e[0] for e in t.extra]) for t in tree.files[g.path].tags.get(ln, ()))
                if g is prim or mentions:
                    ent.tagops.append((g.path, ln, 'entry', old, new))
        else:
            ln = d.line
            same_line = [x for x in tree.files[d.path].decls if x.line == ln and x.kind not in ('param',)]
            ent.tagops.append((d.path, ln, 'self' if len(same_line) == 1 else 'entry', old, new))
    return ent


def primary_decl(tree, grp):
    """The declaration a function's tag sits on: in a class body, else a prototype in a header, else the first
    definition (app/ first)."""
    app = [g for g in grp if g.path.startswith('app/')] or grp
    for test in (lambda g: g.inclass, lambda g: not g.definition and g.path.endswith(('.h', '.hpp', '.inl')),
                 lambda g: not g.definition, lambda g: True):
        hit = [g for g in app if test(g)]
        if hit:
            return hit[0]
    return None


def code_uses(tree, name):
    return [(r, o, w) for r, o, w in tree.idx.get(name, ()) if w in ('code', 'pre')]


def check_occurrence(tree, rel, o, w):
    c = tree.files[rel]
    if w == 'pre':
        raise Park('used in a preprocessor line', '%s:%d' % (rel, c.line(o)))
    if in_assert(c.code, o):
        raise Park('used in an assert expression', '%s:%d' % (rel, c.line(o)))


def plan_member(tree, row, decls, new, exclude, keep=False):
    old = row['old']
    classes = {d.cls for d in decls}
    # the hierarchy group: the topmost class declaring the name above each, and everything derived from it
    roots = set()
    for cl in classes:
        top = cl
        for a in hierarchy_up(tree, cl):
            if old in tree.members.get(a, ()):
                top = a
        roots.add(top)
    if len(roots) > 1:
        raise Park('several classes declare it (not one hierarchy)', ' '.join(sorted(classes)))
    root = roots.pop()
    group = tree.si.derived(root) if root in tree.si.bases else {root}
    declaring = sorted(k for k in group if old in tree.members.get(k, ()))
    for k in declaring:
        if (k, old) in exclude:
            raise Park('hash-hit list renames it (BB2)', k)
        for r in tree.class_files.get(k, ()):
            if tree.is_ea(r):
                raise Park('a library class declares it', k)
    above = [a for a in hierarchy_up(tree, root) if a != root]
    for a in above:
        for r in tree.class_files.get(a, ()):
            if tree.is_ea(r) and (old in tree.members.get(a, ()) or old in tree.ea_tokens and False):
                raise Park('a library base declares it', a)
    # every declaration of the name in the group, NAME 5 check
    gdecls = [d for d in tree.decls.get(old, []) + tree.decls.get('~' + old, [])
              if d.cls in group and d.kind in ('function', 'member', 'type', 'global')]
    for d in gdecls:
        if getattr(d, 'score', None) == 5:
            raise Park('old name tagged NAME 5', '%s:%d' % (d.path, d.line))
    # collisions: the new name in the group or above it
    if new != old:
        for k in sorted(group) + above:
            if new in tree.members.get(k, ()):
                raise Park('new name already in the class', k)
            for r in tree.class_files.get(k, ()):
                if tree.is_ea(r) and new in tree.ea_tokens:
                    for rr, o, cl in tree.class_spans.get(k, ()):
                        if new in IDENT.findall(tree.files[rr].code[o:cl]):
                            raise Park('new name already in a library base', k)
        for k in group:
            for rr, o, cl in tree.class_spans.get(k, ()):
                if span_has(tree, new, rr, o, cl):
                    raise Park('new name used in the class', '%s %s' % (k, rr))
        for d in tree.decls_by_cls_def(group):
            if d.body and span_has(tree, new, d.path, d.pspan[0], d.body[1]):
                raise Park('new name used in a member function', '%s:%d' % (d.path, d.line))
    # shadowing: a local / parameter called old inside the group's functions
    for d in tree.decls.get(old, ()):
        if d.kind == 'param' and d.func is not None and d.func.cls in group:
            raise Park('a parameter of the class shares the name', '%s:%d' % (d.path, d.line))
        if d.kind == 'local' and d.fn is not None and d.fn.cls in group:
            raise Park('a local of the class shares the name', '%s:%d' % (d.path, d.line))
    ent = Entity('member', root)
    ent.scope = ('member', root)
    ent.region = [sp for k in group for sp in tree.class_spans.get(k, ())] + [
        (d.path, d.off if d.off is not None else d.pspan[0], d.body[1]) for d in tree.decls_by_cls_def(group) if d.body]
    ent.decls = gdecls
    is_fn = any(d.kind == 'function' for d in gdecls)
    is_type = any(d.kind == 'type' for d in gdecls)
    is_enum = any(getattr(d, 'enum', False) for d in gdecls)
    ent.role = 'method' if is_fn else 'class' if is_type else 'enum' if is_enum else 'member'
    others = [d for d in tree.decls.get(old, []) if d not in gdecls]
    unique = not others
    occ = () if keep else tree.idx.get(old, ())
    strings, quotes = [], []
    heads = {}
    for k in group:
        for r in tree.class_files.get(k, ()):
            heads.setdefault(os.path.basename(r).lower(), k)
    for r, o, w in occ:
        c = tree.files[r]
        if w in ('string',):
            strings.append((r, o))
            continue
        q, qual = qualifier(c.code if w != 'comment' else c.text, o)
        if w == 'comment':
            if quoted(c.text, o, len(old)):
                quotes.append((r, o))
            elif (q == '::' and qual in group) or unique:
                ent.edits.add((r, o, old, new))
            continue
        if unique:
            check_occurrence(tree, r, o, w)
            ent.edits.add((r, o, old, new))
            continue
        s = tree.si_files[r]
        if q == '::':
            if qual in group:
                check_occurrence(tree, r, o, w)
                ent.edits.add((r, o, old, new))
            continue
        if q in ('.', '->'):
            k = prev_char(c.code, o)
            start = k if q == '.' else k - 1
            typ = tree.si.object_type(s, start)
            if typ in ('iterator', 'const_iterator'):
                typ = tree.si.var_type(s, start, element=True)     # `std::list<T>::iterator it`: it-> is a T
            if typ is None:
                if not (tree.includes_closure(r) & set(heads)):
                    continue
                raise Park('unresolved use', '%s:%d' % (r, c.line(o)))
            if typ in group:
                check_occurrence(tree, r, o, w)
                ent.edits.add((r, o, old, new))
            elif not declares(tree, typ, old):
                # the scan's type has no such member: it read the expression wrong (an operator[], a
                # constructor-style local), so the use may be ours
                if tree.includes_closure(r) & set(heads):
                    raise Park('unresolved use', '%s:%d (read as %s)' % (r, c.line(o), typ))
            continue
        kind_, owner = owner_at(tree, r, o)
        if kind_ == 'func' and owner is None:
            # a free function's body: a local or a global of the name, not the member
            if not local_or_global(tree, r, o, old) and tree.includes_closure(r) & set(heads):
                raise Park('unresolved use', '%s:%d (in a free function)' % (r, c.line(o)))
            continue
        if owner is None:
            # file scope outside any class: the member only through a macro
            if not (tree.includes_closure(r) & set(heads)):
                continue
            if any(d.path == r for d in others):
                continue
            raise Park('unresolved use', '%s:%d' % (r, c.line(o)))
        if owner in group:
            check_occurrence(tree, r, o, w)
            ent.edits.add((r, o, old, new))
        elif not declares(tree, owner, old) and not local_or_global(tree, r, o, old):
            if tree.includes_closure(r) & set(heads):
                raise Park('unresolved use', '%s:%d (in %s)' % (r, c.line(o), owner))
    string_check(tree, row, ent, strings, quotes)
    # tags: each declaration in a class body; an out-of-line definition only when its line has a tag
    for d in gdecls:
        ln = tag_line_of(d)
        c = tree.files[d.path]
        if not d.path.startswith('app/'):
            continue
        if d.inclass or ln in c.tags:
            same_line = [x for x in c.decls if x.line == d.line and x.kind not in ('param',)]
            ent.tagops.append((d.path, ln, 'self' if len(same_line) <= 1 or d.kind == 'function' else 'entry', old, new))
    return ent


def plan_global(tree, row, decls, new, exclude, keep=False):
    old = row['old']
    alld = tree.decls.get(old, []) + tree.decls.get('~' + old, [])
    is_type = any(d.kind == 'type' for d in decls)
    mine = []
    for d in alld:
        if d.cls is None or (is_type and d.kind == 'function' and d.cls == old):
            mine.append(d)
    others = [d for d in alld if d not in mine]
    if others:
        o = others[0]
        raise Park('the name is declared elsewhere too', '%s:%d %s' % (o.path, o.line, o.kind))
    if ('', old) in exclude:
        raise Park('hash-hit list renames it (BB2)')
    if not keep and old in tree.ea_tokens:
        raise Park('a library names it', 'e.g. a friend declaration')    # the libraries are not renamed
    for d in mine:
        if tree.is_ea(d.path):
            raise Park('a library declares it', d.path)
        if getattr(d, 'score', None) == 5:
            raise Park('old name tagged NAME 5', '%s:%d' % (d.path, d.line))
    # file-local only when every declaration says `static` (a type declared in a .cpp is still seen through
    # forward declarations elsewhere); then only the row's own file's entity is renamed
    def is_static(d):
        if d.kind == 'function':
            return getattr(d, 'static', False)
        line = tree.files[d.path].code.split('\n')[d.line - 1]
        return d.kind == 'global' and re.search(r'\bstatic\b', line[:max(0, line.find(d.name))]) is not None
    file_local = all(is_static(d) for d in mine)
    if file_local:
        mine = [d for d in mine if d.path == decls[0].path]
    static_files = {d.path for d in mine}
    if new != old:
        if code_uses(tree, new) or new in tree.ea_tokens:
            raise Park('new name already exists', new)
    ent = Entity('global', old)
    ent.scope = ('global',)
    ent.decls = mine
    is_fn = any(d.kind == 'function' for d in mine)
    is_enum = any(getattr(d, 'enum', False) for d in mine)
    if is_type:
        kw = [d for d in mine if d.kind == 'type']
        line = tree.files[kw[0].path].text.split('\n')[kw[0].line - 1]
        ent.role = 'class' if re.search(r'\b(class|struct)\b', line) and not re.search(r'\btypedef\b', line) else 'type'
    else:
        ent.role = 'method' if is_fn else 'enum' if is_enum else 'global'
    strings, quotes = [], []
    for r, o, w in (() if keep else tree.idx.get(old, ())):
        c = tree.files[r]
        if file_local and r != next(iter(static_files)):
            continue
        if w == 'string':
            strings.append((r, o))
            continue
        if w == 'comment':
            if quoted(c.text, o, len(old)):
                quotes.append((r, o))
            else:
                ent.edits.add((r, o, old, new))
            continue
        q, qual = qualifier(c.code, o)
        if q in ('.', '->') or (q == '::' and qual and not (is_type and qual == old)):
            raise Park('used as a member somewhere', '%s:%d' % (r, c.line(o)))
        check_occurrence(tree, r, o, w)
        ent.edits.add((r, o, old, new))
    string_check(tree, row, ent, strings, quotes)
    # tags: the header declaration (else every declaration) and every tagged one
    heads = [d for d in mine if d.path.endswith(('.h', '.hpp', '.inl')) and d.path.startswith('app/')]
    prim = heads[:1] or [d for d in mine if d.path.startswith('app/')][:1]
    for d in mine:
        if not d.path.startswith('app/') or (is_type and d.kind == 'function'):
            continue
        ln = tag_line_of(d)
        c = tree.files[d.path]
        if d in prim or ln in c.tags:
            same_line = [x for x in c.decls if x.line == d.line and x.kind not in ('param',)]
            ent.tagops.append((d.path, ln, 'self' if len(same_line) <= 1 or d.kind == 'function' else 'entry', old, new))
    return ent


def decls_by_cls_def(self, group):
    out = []
    for k in group:
        out.extend(self.funcs_by_cls.get(k, ()))
    return out


Tree.decls_by_cls_def = decls_by_cls_def


def quoted(text, o, n):
    """True when the name at o is quoted ('Name', "Name", '!Name ...'): a comment citing the client's own text."""
    a = text[o - 1] if o else ''
    a2 = text[o - 2] if o > 1 else ''
    b = text[o + n] if o + n < len(text) else ''
    return a in '\'"' and a != '' or (a == '!' and a2 in '\'"' and a2 != '') or (b in '\'"' and b != '' and a in ' (!*&\'"')


def string_check(tree, row, ent, strings, quotes=()):
    """A string holding the name in a file the rename edits (or the row's own pair): the name may be the data's
    (an INI key, a table of names), so it is not replaced by a vote. The same for a comment there that quotes
    the name: an assert's or a string's text, the client naming it."""
    files = {e[0] for e in ent.edits} | {os.path.splitext(row['file'])[0] + x for x in ('.h', '.cpp')} | {
        d.path for d in ent.decls}
    for r, o in strings:
        if r in files:
            raise Park('the name is in a string', '%s:%d' % (r, tree.files[r].line(o)))
    for r, o in quotes:
        if r in files:
            raise Park("a comment quotes it (the client's text)", '%s:%d' % (r, tree.files[r].line(o)))


def declares(tree, cls, name):
    """True when cls or a base of it declares name in its body (the scan's view)."""
    return any(name in tree.members.get(a, ()) for a in hierarchy_up(tree, cls))


def owner_fn(tree, rel, o):
    best = None
    for f in tree.files[rel].funcs:
        if f.body and (f.off if f.off is not None else f.pspan[0]) <= o <= f.body[1]:
            if best is None or f.body[0] > best.body[0]:
                best = f
    return best


def local_or_global(tree, rel, o, name):
    """True when name, used unqualified at o, is a parameter or local of the enclosing function, or a global."""
    f = owner_fn(tree, rel, o)
    for d in tree.decls.get(name, ()):
        if d.kind == 'param' and f is not None and d.func is f:
            return True
        if d.kind == 'local' and f is not None and d.fn is f:
            return True
        if d.kind in ('function', 'global', 'type') and not d.cls:
            return True
        if d.kind == 'member' and not d.cls:
            return True
    return False


def owner_at(tree, rel, o):
    """('func', class or None) for the innermost function (its name to its closing brace, initialisers
    included) holding offset o; ('class', name) inside a class body only; (None, None) at file scope."""
    c = tree.files[rel]
    best = None
    for f in c.funcs:
        if f.body and (f.off if f.off is not None else f.pspan[0]) <= o <= f.body[1]:
            if best is None or f.body[0] > best.body[0]:
                best = f
    if best is not None:
        return 'func', best.cls
    cl = None
    for kind, name, a, b in c.spans:
        if kind == 'class' and a < o < b and (cl is None or a > cl[1]):
            cl = (name, a)
    return ('class', cl[0]) if cl else (None, None)


def entity_by_use(tree, row):
    """The declarations a name used (not declared) in the row's pair stands for: [decl] or raises Park."""
    old = row['old']
    alld = [d for d in tree.decls.get(old, []) if d.kind not in ('param', 'local')]
    if not alld:
        raise Park('declaration not found' if old in tree.idx else 'old name no longer in the tree')
    if all(d.cls is None or (d.kind == 'function' and d.cls == old) for d in alld):
        return alld
    pair = [row['file']] + ([pair_of(tree, row['file'])] if pair_of(tree, row['file']) else [])
    found = set()
    for r, o, w in tree.idx.get(old, ()):
        if r not in pair or w != 'code':
            continue
        c = tree.files[r]
        q, qual = qualifier(c.code, o)
        if q == '::':
            cls = qual
        elif q in ('.', '->'):
            k = prev_char(c.code, o)
            cls = tree.si.object_type(tree.si_files[r], k if q == '.' else k - 1)
            if cls is None:
                raise Park('unresolved use in the file', '%s:%d' % (r, c.line(o)))
        else:
            kind_, cls = owner_at(tree, r, o)
            if cls is None:
                g = [d for d in alld if d.cls is None]
                if g:
                    found.add(None)
                    continue
                raise Park('unresolved use in the file', '%s:%d' % (r, c.line(o)))
        decl_cls = next((a for a in hierarchy_up(tree, cls) if old in tree.members.get(a, ())), None)
        if decl_cls is None:
            if any(d.cls is None for d in alld):
                found.add(None)
                continue
            raise Park('unresolved use in the file', '%s:%d' % (r, c.line(o)))
        found.add(decl_cls)
    if len(found) != 1:
        raise Park('uses in the file resolve to several things' if found else 'declaration not found',
                   ' '.join(sorted(str(x) for x in found)))
    k = found.pop()
    return [d for d in alld if d.cls == k] if k else [d for d in alld if d.cls is None]


def pair_of(tree, rel):
    base, ext = os.path.splitext(rel)
    p = base + ('.h' if ext == '.cpp' else '.cpp')
    return p if p in tree.files else None


def resolve(tree, row, new, exclude, generated, keep=False):
    """-> Entity (edits and tag ops) or raises Park."""
    old = row['old']
    pair = [row['file']] + ([pair_of(tree, row['file'])] if pair_of(tree, row['file']) else [])
    pair = [p for p in pair if p in tree.files]
    decls = [d for p in pair for d in tree.files[p].decls if d.name == old]
    if not decls:
        decls = entity_by_use(tree, row)
    for d in decls:
        if getattr(d, 'score', None) == 5:
            raise Park('old name tagged NAME 5', '%s:%d' % (d.path, d.line))
    loc = [d for d in decls if d.kind in ('param', 'local')]
    rest = [d for d in decls if d.kind not in ('param', 'local')]
    if loc and rest:
        raise Park('one key, several kinds (member / local)')
    if loc:
        ent = plan_local(tree, row, loc, new, keep)
    elif keep:
        ent = keep_entity(tree, row, rest)
    else:
        types = [d for d in rest if d.kind == 'type']
        if types and all(d.cls is None for d in types):
            ent = plan_global(tree, row, types, new, exclude, keep)
        elif all(d.cls for d in rest):
            ent = plan_member(tree, row, rest, new, exclude, keep)
        elif all(not d.cls for d in rest):
            ent = plan_global(tree, row, rest, new, exclude, keep)
        else:
            raise Park('one key, several kinds (member / global)')
    files = {e[0] for e in ent.edits} | {t[0] for t in ent.tagops}
    gen = sorted(files & generated)
    if gen:
        raise Park('generator-written file', gen[0])
    return ent


# --------------------------------------------------------------------------------------------- tags

def keep_entity(tree, row, decls):
    """A keep row of a member / global / type: no rename, so no scope to search; the tags of the row's own
    declarations rise (an out-of-line definition only when it carries a tag or nothing else declares it)."""
    ent = Entity('keep', None)
    # the scope key the renaming planners give the same entity, so a keep row and a rename row of one entity
    # (seen from two files) are compared as votes
    clss = sorted({d.cls for d in decls if d.cls})
    if clss and not any(d.kind == 'type' and d.cls is None for d in decls):
        top = clss[0]
        for a in hierarchy_up(tree, clss[0]):
            if row['old'] in tree.members.get(a, ()):
                top = a
        ent.scope = ('member', top) if len(clss) == 1 else ('keep', row['file'], row['old'])
    else:
        ent.scope = ('global',)
    ent.decls = decls
    is_fn = any(d.kind == 'function' for d in decls)
    ent.role = 'method' if is_fn else 'member'
    for d in decls:
        if not d.path.startswith('app/'):
            continue
        c = tree.files[d.path]
        ln = tag_line_of(d)
        if d.kind == 'function' and not d.inclass and ln not in c.tags:
            others = [g for g in tree.funcs.get((d.cls, d.name), ()) if g is not d and g.path.startswith('app/')
                      and (g.inclass or not g.definition)]
            if others:
                g = primary_decl(tree, others)
                gl = tag_line_of(g)
                if (g.path, gl) not in [(t[0], t[1]) for t in ent.tagops]:
                    ent.tagops.append((g.path, gl, 'self', row['old'], row['old']))
                continue
        if d.kind == 'function' and d.cls == row['old']:
            continue            # a constructor of the type the row keeps
        same_line = [x for x in c.decls if x.line == d.line and x.kind not in ('param',)]
        ent.tagops.append((d.path, ln, 'self' if len(same_line) <= 1 or d.kind == 'function' else 'entry',
                           row['old'], row['old']))
    if not ent.tagops:
        raise Park('declaration not found')
    return ent


def old5_kind(t):
    s = (t.text or '').lower()
    for k, w in (('assert', 'assert'), ('rtti', 'rtti'), ('file', '__file__'), ('string', 'string'), ('thunk', 'thunk')):
        if w in s:
            return k
    return None


def norm_entry(score, kind, qual):
    if kind is None:
        if score in (3, 4):
            return 2, 'net7' if score == 4 else 'builder', ''
        kind = nametag.DEFAULT_KIND.get(score)
    return score, kind, qual or ''


def render_tag(line, ops, decl_names):
    """The line with its tag rewritten for ops [(op, old, new)]: None when the tag cannot be rewritten safely."""
    col, tags = nametag.parse(line)
    own, entries, texts, was_own = None, collections.OrderedDict(), [], ''
    for t in tags:
        kind, qual = t.kind, t.qual
        if t.old and t.score == 5 and not kind:
            kind = old5_kind(t)
            if not kind:
                return None
        s, k, q = norm_entry(t.score, kind, qual)
        if t.text:
            texts.append(t.text)
        if t.subjects:
            for n in t.subjects:
                entries[n] = (s, k, q)
            if t.was:
                texts.append('was ' + t.was)
        else:
            if own is not None:
                return None
            own = (s, k, q)
            was_own = t.was
        for n, es, ek, eq in t.extra:
            entries[n] = norm_entry(es, ek, eq)
    # an own tag on a line of several declarators stands for each of them
    entry_ops = [o for o in ops if o[0] == 'entry']
    if own is not None and entry_ops and len(decl_names) > 1:
        for n in decl_names:
            entries.setdefault(n, own)
        own = None
    renamed = []
    for op, old, new in ops:
        if op == 'self':
            if own is not None and own[0] == 5:
                return None
            for n in (old, new):        # the old form's `// NAME 1 [Self]`: the line's own name as a subject
                e = entries.pop(n, None)
                if e is not None and e[0] == 5:
                    return None
            if own is not None and own[0] == 2 and own[1] in ('d24', 'net7', 'user', 'gen'):
                texts.insert(0, '(2 %s)' % own[1])     # whose name it was, kept with its evidence
            own = (3, 'agree', VOTERS)
            if new != old and not was_own:
                was_own = old
        else:
            cur = entries.get(old)
            if cur is not None and cur[0] == 5:
                return None
            if cur is not None:         # in place: the bracket list keeps its order
                entries = collections.OrderedDict(((new, (3, 'agree', '')) if k == old else (k, v))
                                                  for k, v in entries.items())
            else:
                entries[new] = (3, 'agree', '')
            if new != old:
                renamed.append(old)
    if own is not None:
        head = 'NAME %d %s%s' % (own[0], own[1], (' ' + own[2]) if own[2] else '')
        lst = ['%s %d %s%s' % (n, s, k, (' ' + q) if q else '') for n, (s, k, q) in entries.items()]
        was = was_own
    else:
        subj = [n for n, e in entries.items() if e[:2] == (3, 'agree')]
        rest = [(n, e) for n, e in entries.items() if e[:2] != (3, 'agree')]
        head = 'NAME 3 agree ' + VOTERS
        lst = subj + ['%s %d %s%s' % (n, s, k, (' ' + q) if q else '') for n, (s, k, q) in rest]
        was = ', '.join(renamed)
    tag = '// ' + head
    if lst:
        tag += ' [' + ', '.join(lst) + ']'
    if was:
        tag += '; was ' + was
    text = ' / '.join(dict.fromkeys(x for x in texts if x))
    if text:
        tag += ': ' + text
    nl = '\r' if line.endswith('\r') else ''
    body = line[:-1] if nl else line
    if col is not None:
        pre = body[:col]
        if body[col] == ';':
            return pre.rstrip() + '; ' + tag[3:] + nl
        return pre + tag + nl       # the separator before the old tag kept
    if body.rstrip().endswith('\\'):
        return None
    return body.rstrip() + '\t' + tag + nl


# --------------------------------------------------------------------------------------------- the plan

def load_exclude(paths):
    out = set()
    for p in paths:
        if not os.path.exists(p):
            print('exclude list %s not found' % p)
            continue
        for r in csv.DictReader(open(p, encoding='utf-8'), delimiter='\t'):
            if r.get('old'):
                out.add((r.get('class') or r.get('cls') or '', r['old']))
    return out


def generated_files(tree):
    out = set()
    for r in tree.edit:
        head = '\n'.join(tree.files[r].text.split('\n')[:12])
        if re.search(r'(?i)generated by|do not edit', head):
            out.add(r)
    return out | set(GEN_OUTPUTS)


def batch_of(rel, edits_files):
    for s in SHARED:
        if s in edits_files:
            return 'shared:' + s
    parts = rel.split('/')
    return '/'.join(parts[:2]) if parts[1] != 'client' else '/'.join(parts[:3]) if len(parts) > 3 else 'app/client'


def make_plan(root, agree, exclude_paths, log=print, skip=None):
    rows = list(csv.DictReader(open(agree, encoding='utf-8'), delimiter='\t'))
    log('rows %d' % len(rows))
    tree = Tree(root)
    log('tree read: %d files, %d editable' % (len(tree.files), len(tree.edit)))
    exclude = load_exclude(exclude_paths)
    generated = generated_files(tree)
    gen_text = ''
    for g in GEN_INPUTS:
        p = os.path.join(root, g)
        if os.path.exists(p):
            gen_text += open(p, encoding='latin-1').read()
    gen_tokens = set(IDENT.findall(gen_text))
    log('generated files %d, generator-input names %d' % (len(generated), len(gen_tokens)))
    res = []
    for i, row in enumerate(rows):
        r = dict(row, n=i, status='parked', reason='', detail='', norm=row['new'], entity=None)
        res.append(r)
        try:
            if skip and (row['file'], row['old']) in skip:
                raise Park('verify: ' + skip[row['file'], row['old']])
            if row['strength'] not in ('all', 'cross'):
                raise Park('strength %s' % row['strength'])
            if row['hash'] == 'miss' and row['action'] == 'rename':
                raise Park('hash miss (signature lead)')
            if row['hash'].startswith('hit for another') and row['action'] == 'rename':
                raise Park('hash hit for another class')
            if row['ambiguous']:
                raise Park('ambiguous key', row['ambiguous'])
            if not IDENT.fullmatch(row['old']) or not IDENT.fullmatch(row['new']):
                raise Park('not one identifier')
            if ('', row['old']) in exclude and row['action'] == 'rename':
                raise Park('hash-hit list renames it (BB2)')
            keep = row['action'] == 'keep'
            # the role decides the spelling; resolve once with the voters' name to learn it
            ent = resolve(tree, row, row['old'] if keep else row['new'], exclude, generated, keep)
            new = row['old'] if keep else normalise(row['new'], row['old'], ent.role, tree, row['file'])
            if not keep and new == row['old']:
                keep = True
            if new != (row['old'] if keep else row['new']):
                ent = resolve(tree, row, new, exclude, generated, keep)
            if not keep and (new in CPP_WORDS or new in tree.macros):
                raise Park('new name is a keyword or macro', new)
            if keep:
                ent.edits = set()
                ent.tagops = [(p, ln, op, o, o) for p, ln, op, o, n in ent.tagops]
            r.update(status='keep' if keep else 'rename', norm=new, entity=ent)
        except Park as e:
            r['reason'], r['detail'] = e.reason, e.detail
        if i % 1000 == 999:
            log('  %d rows decided' % (i + 1))
    # cross-row checks. One entity named by several rows (a global seen from many files, a parameter from its
    # header's and its .cpp's job): the rows agree when their names fold together (namevote's canon); the most
    # common spelling wins. Rows that disagree: a 3/4 majority of at least 3 rows names it, else all are parked.
    groups = collections.OrderedDict()
    for r in res:
        if r['entity'] is not None:
            groups.setdefault((str(r['entity'].scope), r['old']), []).append(r)
    for key, rr in groups.items():
        if len(rr) == 1:
            continue
        votes = collections.Counter(canon(r['norm']) for r in rr)
        top, n = votes.most_common(1)[0]
        if len(votes) > 1 and not (n >= 3 and n * 4 >= len(rr) * 3):
            for r in rr:
                r.update(status='parked', reason='rows disagree on one entity',
                         detail='; '.join('%s x%d' % kv for kv in votes.most_common()), entity=None)
            continue
        win = [r for r in rr if canon(r['norm']) == top]
        spell = collections.Counter(r['norm'] for r in win).most_common(1)[0][0]
        rep_row = next(r for r in win if r['norm'] == spell)
        for r in rr:
            if r is rep_row:
                continue
            if canon(r['norm']) != top:
                r.update(status='parked', reason='outvoted on one entity', detail='%s (%d of %d rows)' % (
                    spell, n, len(rr)), entity=None)
            else:
                r.update(status='same entity', reason='', detail='row %d applies it' % rep_row['n'], entity=None)
        if len(votes) > 1:
            rep_row['detail'] = 'majority %d of %d rows' % (n, len(rr))
    by_scope = collections.defaultdict(set)
    for r in res:
        if r['entity'] is not None and r['status'] == 'rename':
            by_scope[str(r['entity'].scope), r['norm']].add(r['old'])
    by_edit = collections.defaultdict(set)
    for r in res:
        if r['entity'] is not None and r['status'] == 'rename':
            for e in r['entity'].edits:
                by_edit[e[0], e[1]].add((e[2], e[3]))
    for r in res:
        ent = r['entity']
        if ent is None or r['status'] != 'rename':
            continue
        if len(by_scope[str(ent.scope), r['norm']]) > 1:
            r.update(status='parked', reason='two old names of one scope onto one new name',
                     detail=' '.join(sorted(by_scope[str(ent.scope), r['norm']])), entity=None)
            continue
        clash = [k for k in ((e[0], e[1]) for e in ent.edits) if len(by_edit[k]) > 1]
        if clash:
            r.update(status='parked', reason='two entities rename one token', detail='%s@%d' % clash[0], entity=None)
    # two entities given one new name: the one whose unqualified uses fall where the other would hide them
    by_new = collections.defaultdict(list)
    for r in res:
        if r['entity'] is not None and r['status'] == 'rename':
            by_new[r['norm']].append(r)
    for new, rr in by_new.items():
        if len(rr) < 2:
            continue
        bad = set()
        for x in rr:
            for y in rr:
                if x is y or not y['entity'].region:
                    continue
                reg = collections.defaultdict(list)
                for rel, a, b in y['entity'].region:
                    reg[rel].append((a, b))
                for rel, o, old, nw in x['entity'].edits:
                    if rel not in reg or tree.files[rel].code[o] == ' ':
                        continue
                    if qualifier(tree.files[rel].code, o)[0] in ('.', '->'):
                        continue
                    if any(a <= o <= b for a, b in reg[rel]):
                        bad.add(id(x))
                        bad.add(id(y))
                        break
        for r in rr:
            if id(r) in bad:
                r.update(status='parked', reason='two entities take one new name where one hides the other',
                         detail=new, entity=None)
    return tree, res


def canon(name):
    n = re.sub(r'\Am_', '', name or '')
    n = re.sub(r'(Class|Struct)\Z', '', n)
    return n.replace('_', '').lower()


def apply_entities(tree, chosen, log=print):
    """Write the token edits and the tag rewrites of the chosen rows. Returns {rel: (renames, tag lines)}."""
    edits = collections.defaultdict(dict)
    tagops = collections.defaultdict(lambda: collections.defaultdict(list))
    for r in chosen:
        ent = r['entity']
        for rel, o, old, new in ent.edits:
            edits[rel][o] = (old, new)
        for rel, ln, op, old, new in ent.tagops:
            if (op, old, new) not in tagops[rel][ln]:
                tagops[rel][ln].append((op, old, new))
    stats = {}
    failed = []
    for rel in sorted(set(edits) | set(tagops)):
        c = tree.files[rel]
        text = c.text
        for o in sorted(edits.get(rel, {}), reverse=True):
            old, new = edits[rel][o]
            if text[o:o + len(old)] != old:
                failed.append((rel, o, old))
                continue
            text = text[:o] + new + text[o + len(old):]
        lines = text.split('\n')
        nt = 0
        for ln, ops in sorted(tagops.get(rel, {}).items()):
            names = [d.name for d in c.decls if d.line == ln and d.kind not in ('param',)]
            for op, old, new in ops:
                if op == 'entry':
                    names = [new if n == old else n for n in names]
            out = render_tag(lines[ln - 1], ops, names)
            if out is None:
                failed.append((rel, ln, 'tag'))
                continue
            lines[ln - 1] = out
            nt += 1
        with open(os.path.join(tree.root, rel), 'w', encoding='latin-1', newline='') as f:
            f.write('\n'.join(lines))
        stats[rel] = (len(edits.get(rel, {})), nt)
    return stats, failed


def tag_check(tree, res):
    """Park rows whose tag lines cannot be rewritten (an old-form 5 without a kind, a macro continuation)."""
    for r in res:
        ent = r['entity']
        if ent is None:
            continue
        for rel, ln, op, old, new in ent.tagops:
            c = tree.files[rel]
            line = c.text.split('\n')[ln - 1] if ln - 1 < len(c.starts) else ''
            names = [d.name for d in c.decls if d.line == ln and d.kind not in ('param',)]
            if render_tag(line, [(op, old, new)], names) is None:
                r.update(status='parked', reason='tag line cannot be rewritten', detail='%s:%d' % (rel, ln), entity=None)
                break


def write_outputs(out, tree, res):
    os.makedirs(out, exist_ok=True)
    for r in res:
        ent = r['entity']
        if ent is None:
            r['batch'] = ''
            continue
        files = {e[0] for e in ent.edits} | {t[0] for t in ent.tagops}
        r['batch'] = batch_of(r['file'], files)
    by_reason = collections.defaultdict(list)
    for r in res:
        if r['status'] == 'parked':
            by_reason[r['reason']].append(r)
    for f in os.listdir(out):
        if f.startswith('parked-'):
            os.remove(os.path.join(out, f))
    for reason, rr in by_reason.items():
        slug = re.sub(r'[^a-z0-9]+', '-', reason.lower()).strip('-')
        with open(os.path.join(out, 'parked-%s.tsv' % slug), 'w', newline='', encoding='utf-8') as fo:
            w = csv.writer(fo, delimiter='\t', lineterminator='\n')
            w.writerow(['file', 'old', 'kind', 'action', 'new', 'detail', 'hash', 'strength', 'agreeing', 'others'])
            for r in rr:
                w.writerow([r['file'], r['old'], r['kind'], r['action'], r['new'], r['detail'], r['hash'], r['strength'],
                            r['agreeing'], r['others']])
    # a folder of more than MAX_BATCH rows splits by file name (whole files), so a failure stays cheap to bisect
    by_folder = collections.OrderedDict()
    for r in sorted((r for r in res if r['entity'] is not None),
                    key=lambda r: (r['batch'].startswith('shared:'), r['batch'], r['file'])):
        by_folder.setdefault(r['batch'], []).append(r)
    with open(os.path.join(out, 'signature-leads.tsv'), 'w', newline='', encoding='utf-8') as fo:
        # every hash-miss row: the function has a testable slot and the agreed name (a rename's, or the current name
        # a keep row confirms) does not hash onto it, so the name or our signature is wrong
        w = csv.writer(fo, delimiter='\t', lineterminator='\n')
        w.writerow(['file', 'old', 'kind', 'action', 'new', 'status', 'agreeing'])
        for r in res:
            if r['hash'] == 'miss':
                w.writerow([r['file'], r['old'], r['kind'], r['action'], r['new'], r['status'], r['agreeing']])
    batches = collections.OrderedDict()
    small = [b for b, rr in by_folder.items() if len(rr) < 40 and not b.startswith('shared:')]
    if len(small) > 1:      # the small folders go together (one verify), before the shared headers
        merged = [r for b in small for r in by_folder.pop(b)]
        for r in merged:
            r['batch'] = 'app/small'
        rest = [(b, rr) for b, rr in by_folder.items()]
        by_folder = collections.OrderedDict([x for x in rest if not x[0].startswith('shared:')] + [('app/small', merged)]
                                            + [x for x in rest if x[0].startswith('shared:')])
    for b, rr in by_folder.items():
        if len(rr) <= MAX_BATCH or b.startswith('shared:'):
            batches[b] = rr
            continue
        part, cur = 1, []
        for k, r in enumerate(rr):
            cur.append(r)
            last = k + 1 == len(rr)
            if last or (len(cur) >= MAX_BATCH and rr[k + 1]['file'] != r['file']):
                name = '%s#%d' % (b, part)
                batches[name] = cur
                for x in cur:
                    x['batch'] = name
                part, cur = part + 1, []
    # a frozen map (the first plan's row file -> batch) keeps the batches fixed while applied rows drop out
    bmap = os.path.join(out, 'batchmap.tsv')
    if os.path.exists(bmap):
        fixed = collections.OrderedDict(((f, o), b) for f, o, b in csv.reader(open(bmap, encoding='utf-8'), delimiter='\t'))
        order = list(dict.fromkeys(fixed.values()))
        grouped = collections.OrderedDict((b, []) for b in order)
        for b, rr in batches.items():
            for r in rr:
                r['batch'] = b if b.startswith('shared:') else fixed.get((r['file'], r['old']), b)
                grouped.setdefault(r['batch'], []).append(r)
        batches = collections.OrderedDict((b, rr) for b, rr in grouped.items() if rr)
    else:
        with open(bmap, 'w', newline='', encoding='utf-8') as fo:
            w = csv.writer(fo, delimiter='\t', lineterminator='\n')
            for b, rr in batches.items():
                for r in rr:
                    w.writerow([r['file'], r['old'], b])
    with open(os.path.join(out, 'batches.tsv'), 'w', newline='', encoding='utf-8') as fo:
        w = csv.writer(fo, delimiter='\t', lineterminator='\n')
        w.writerow(['order', 'batch', 'rows', 'renames', 'keeps', 'token edits', 'files touched'])
        for k, (b, rr) in enumerate(batches.items(), 1):
            files = set()
            for r in rr:
                files |= {e[0] for e in r['entity'].edits} | {t[0] for t in r['entity'].tagops}
            w.writerow([k, b, len(rr), sum(r['status'] == 'rename' for r in rr), sum(r['status'] == 'keep' for r in rr),
                        sum(len(r['entity'].edits) for r in rr), len(files)])
    cols = ['n', 'file', 'old', 'kind', 'action', 'new', 'norm', 'status', 'reason', 'detail', 'batch', 'role', 'edits',
            'files', 'hash', 'strength', 'agreeing']
    with open(os.path.join(out, 'plan.tsv'), 'w', newline='', encoding='utf-8') as fo:
        w = csv.writer(fo, delimiter='\t', lineterminator='\n')
        w.writerow(cols)
        for r in res:
            ent = r['entity']
            w.writerow([r['n'], r['file'], r['old'], r['kind'], r['action'], r['new'], r['norm'], r['status'], r['reason'],
                        r['detail'], r['batch'], ent.role if ent else '', len(ent.edits) if ent else '',
                        len({e[0] for e in ent.edits}) if ent else '', r['hash'], r['strength'], r['agreeing']])
    c = collections.Counter((r['status'], r['reason']) for r in res)
    lines = ['rows %d' % len(res)]
    for st in ('rename', 'keep', 'same entity'):
        lines.append('%-7s %5d' % (st, c[st, '']))
        for kind in ('score1', 'builder'):
            lines.append('   %-8s %5d' % (kind, sum(1 for r in res if r['status'] == st and r['kind'] == kind)))
    nnorm = sum(1 for r in res if r['status'] == 'rename' and r['norm'] != r['new'])
    lines.append('renames normalised to conventions.md 1: %d' % nnorm)
    lines.append('parked  %5d' % sum(n for (st, _), n in c.items() if st == 'parked'))
    for (st, reason), n in sorted(c.items(), key=lambda kv: -kv[1]):
        if st == 'parked':
            lines.append('   %5d  %s' % (n, reason))
    lines.append('batches %d' % len(batches))
    open(os.path.join(out, 'counts.txt'), 'w').write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
    return batches


def named_rows(root, a):
    """symbols_named.json `replaces` rows for every function, static member, global or class the batches renamed whose
    old decorated name symbols.json holds (a stale name drops short / empty inline functions' pairs, workflow.md
    3.3), then `symbols.py --apply-named`."""
    import json
    import subprocess
    sym = json.load(open(os.path.join(root, 'docs', 'data', 'symbols.json'), encoding='utf-8'))
    npath = os.path.join(root, 'tools', 're', 'symbols_named.json')
    named = json.load(open(npath, encoding='utf-8'))
    have = {r['symbol'] for r in named}
    meth, free, cls = {}, {}, {}
    for b in a.batch:
        f = os.path.join(a.out, 'applied-%s.tsv' % re.sub(r'[^A-Za-z0-9]+', '_', b))
        for r in csv.DictReader(open(f, encoding='utf-8'), delimiter='\t'):
            if r['status'] != 'rename' or r['role'] == 'local':
                continue
            if r['role'] == 'class' or (r['role'] == 'type' and not r['classes']):
                cls[r['old']] = r['norm']
            elif r['classes']:
                for c in r['classes'].split():
                    meth[c, r['old']] = r['norm']
            else:
                free[r['old']] = r['norm']
    SIMPLE = re.compile(r'^\?(\w+)@(\w+)@@(.*)$')
    FREE = re.compile(r'^\?(\w+)@@(.*)$')
    cls_re = re.compile(r'(?:(?<=[?@0-9$])|(?<=[A-Z?@][VUWT])|(?<=\?\?_[0-9A-Z]))(%s)(?=@)' % '|'.join(
        re.escape(k) for k in sorted(cls, key=len, reverse=True))) if cls else None
    rows = []
    for e in sym:
        s0 = e.get('symbol') or ''
        if not s0.startswith('?'):
            continue
        ns = s0
        m = SIMPLE.match(ns)
        if m and (m.group(2), m.group(1)) in meth:
            ns = '?' + meth[m.group(2), m.group(1)] + '@' + m.group(2) + '@@' + m.group(3)
        else:
            m = FREE.match(ns)
            if m and m.group(1) in free:
                ns = '?' + free[m.group(1)] + '@@' + m.group(2)
        if cls_re is not None:
            ns = cls_re.sub(lambda mo: cls[mo.group(1)], ns)
        if ns == s0 or ns in have:
            continue
        row = {'address': e['address'], 'symbol': ns,
               'evidence': 'agreement name (D292 3: agree qwen+sonnet), the 2026-11-29 name census; was ' + (
                   e.get('name') or s0),
               'replaces': s0}
        if e.get('kind') == 'vtable':
            row['kind'] = 'vtable'
        rows.append(row)
        have.add(ns)
    named.extend(rows)
    with open(npath, 'w', encoding='utf-8', newline='\n') as fo:
        json.dump(named, fo, indent=1, ensure_ascii=False)
        fo.write('\n')
    print('symbols_named.json: %d replaces rows added' % len(rows))
    if rows:
        subprocess.run([sys.executable, os.path.join(root, 'tools', 're', 'symbols.py'), '--apply-named'], cwd=root,
                       check=True)
    return 0


def refused(root, a):
    """After a verify of applied batches: the rows a compile error names (its quoted identifiers against the
    applied rows' old and new names, in the erring file or its pair) go to --skip with the error as reason."""
    import json
    lib = json.load(open(os.path.join(root, 'docs', 'data', 'imports', 'app', 'library.json'), encoding='utf-8'))
    errs = lib.get('compile_errors', [])
    applied = []
    for b in a.batch:
        f = os.path.join(a.out, 'applied-%s.tsv' % re.sub(r'[^A-Za-z0-9]+', '_', b))
        applied += list(csv.DictReader(open(f, encoding='utf-8'), delimiter='\t'))
    have = {}
    if a.skip and os.path.exists(a.skip):
        for r in csv.DictReader(open(a.skip, encoding='utf-8'), delimiter='\t'):
            have[r['file'], r['old']] = r['reason']
    hit = 0
    for e in errs:
        m = re.match(r'.*\\app\\(.+?)\((\d+)\) : (?:fatal )?error (C\d+): (.*)', e)
        names = set(re.findall(r"[A-Za-z_]\w*", e.split(' : ', 1)[-1]))
        efile = ('app/' + m.group(1).replace('\\', '/')).lower() if m else ''
        cands = [r for r in applied if r['status'] == 'rename' and (r['old'] in names or r['norm'] in names)]
        local = [r for r in cands if os.path.splitext(r['file'])[0].lower() == os.path.splitext(efile)[0]]
        for r in local or cands:
            if True:
                key = (r['file'], r['old'])
                if key not in have:
                    have[key] = (m.group(3) + ' ' + m.group(4))[:150] if m else e[:150]
                    hit += 1
    with open(a.skip, 'w', newline='', encoding='utf-8') as fo:
        w = csv.writer(fo, delimiter='\t', lineterminator='\n')
        w.writerow(['file', 'old', 'reason'])
        for (f, o), why in sorted(have.items()):
            w.writerow([f, o, why])
    print('%d compile errors; %d rows newly refused; %d in %s' % (len(errs), hit, len(have), a.skip))
    return 0 if hit or not errs else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cmd', choices=('plan', 'apply', 'refused', 'named'))
    ap.add_argument('--tree', default=ROOT0)
    ap.add_argument('--agree', default=os.path.join(ROOT0, '.work', 'namevote', 'apply', 'agree.tsv'))
    ap.add_argument('--exclude', action='append', default=None,
                    help="TSV(s) with columns class, old: the hash-hit apply list (default: BB2's rows.tsv, else hits.tsv)")
    ap.add_argument('--out', default=os.path.join(ROOT0, '.work', 'agreeapply'))
    ap.add_argument('--batch', action='append', default=[])
    ap.add_argument('--skip', help="TSV with columns file, old, reason: rows a verify refused (parked, not applied)")
    a = ap.parse_args()
    root = os.path.abspath(a.tree)
    if a.cmd == 'refused':
        return refused(root, a)
    if a.cmd == 'named':
        return named_rows(root, a)
    if a.exclude is None:
        a.exclude = [os.path.join(os.path.dirname(os.path.abspath(a.agree)), 'hits.tsv')]
    print('exclude: %s' % ', '.join(a.exclude))
    skip = {}
    if a.skip and os.path.exists(a.skip):
        for r in csv.DictReader(open(a.skip, encoding='utf-8'), delimiter='\t'):
            skip[r['file'], r['old']] = r.get('reason') or 'refused'
    tree, res = make_plan(root, a.agree, a.exclude, skip=skip)
    tag_check(tree, res)
    batches = write_outputs(a.out, tree, res)
    if a.cmd == 'apply':
        chosen = []
        for b in a.batch:
            if b not in batches:
                print('no batch %s' % b)
                return 2
            chosen += batches[b]
        stats, failed = apply_entities(tree, chosen)
        print('applied %d rows: %d files, %d token renames, %d tag lines' % (
            len(chosen), len(stats), sum(s[0] for s in stats.values()), sum(s[1] for s in stats.values())))
        for f in failed[:20]:
            print('FAILED %s %s %s' % f)
        with open(os.path.join(a.out, 'applied-%s.tsv' % re.sub(r'[^A-Za-z0-9]+', '_', '+'.join(a.batch))), 'w',
                  newline='', encoding='utf-8') as fo:
            w = csv.writer(fo, delimiter='\t', lineterminator='\n')
            w.writerow(['n', 'file', 'old', 'norm', 'status', 'role', 'classes'])
            for r in chosen:
                ent = r['entity']
                w.writerow([r['n'], r['file'], r['old'], r['norm'], r['status'], ent.role,
                            ' '.join(sorted({d.cls for d in ent.decls if d.cls}))])
        return 1 if failed else 0
    return 0


if __name__ == '__main__':
    sys.exit(main())
