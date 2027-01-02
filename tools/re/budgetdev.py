"""The budget-device audit (the user, 2026-11-19): every function held by a VC6 inline-budget device, measured.

An exact function may hold its inline budget (/Ob2, workflow.md 3.1.1) by a form other than the client's: dead code
leaves no bytes, so the bytes cannot tell a dead read from the client's own source. This tool lists every device in
app/ by kind, the function it sits in (address, size, exact or not), the source lines and how it was found, then
measures each mechanically removable one: the file compiled without the device (trybatch.py, lock-free, --file-check)
against the unmodified file, so the pairs the device holds are known.

Device kinds (code: found from the code; comment: from a comment that names the budget):
  dead-read        an expression statement whose value is discarded: an accessor read (size, length, c_str, end,
                   begin, Peek, Is_*, Get_*, ...), a bare `std::char_traits<char>::length;`, a find whose result is
                   dropped (any Unknown_Find_*), a bare member read (`p.X;`), every statement after a return up
                   to the block's end, a compare (code; D272, formerly D130); also the
                   left operands of a comma operator (`f(a, (x.size(), y))`, `x.size(), y = 1;`): found `comma ...`
                   and a never-taken block `if (0) { ... }` / `if (false) { ... }`, whatever it calls (one device each,
                   the block its span): found `if (0)`
  dead-call        a call statement repeated identically right after itself on one line (`f(v); f(v);`: the copies
                   after the first, measurable), or a comment naming dead calls ('four dead Set_Level calls')
  dead-store       a local of a scalar type that is set and never read (`bool found = false; ... found = true;`)
                   (code); measurable when every store is a whole statement storing a constant
  auto-inline      a function between `#pragma auto_inline(off)` and `(on)`: kept out of line in its same-file callers
                   (code); the rows are the wrapped function, `held` its same-file callers
  inline-depth     a function between `#pragma inline_depth(N)` and the next `inline_depth()` (or the file's end)
                   (code); `held` the wrapped functions and the addresses the pragma line's comment names
  volatile-read    a site-local volatile cast `*(volatile T *)&x` (a provisional register pin, workflow.md 3.1.2)
                   (code); measured with the cast cut (the plain read kept)
  copy-operator    a user-written `operator=(const T &)` of an app class (code): spends budget the implicit one does not
  inline-helper    an `inline` or `static` file-scope function of a .cpp with no client address (code): a layer the
                   client may not have (invented layer or helper split)
  inline-layer     a comment calling a layer / wrapper / helper / accessor a budget spender (comment)
  direct-read      a comment keeping a member read directly (not through its accessor) for the budget (comment)
  statement-order  a comment tying a statement order to the budget (comment)
  class-view       a class the file defines that another app/ file defines too (matchaudit.py's test)
  interim-forwarder an inline body on a line marked interim (matchaudit.py's test)
  budget-other     any other comment that says a form spends the budget (comment)

    python tools/re/budgetdev.py scan                    the list: .work/budgetdev/scan.json, then the table
    python tools/re/budgetdev.py forms FILE              the measurable devices of FILE as trybatch forms (printed)
    python tools/re/budgetdev.py measure [FILE...] [--top N] [--vms K] [--kinds K,..] [--freeset] [--redo]
                                                         compile each file without each device (trybatch run_spec,
                                                         --file-check), biggest held function first; results to
                                                         .work/budgetdev/measure-<kinds>.json (kept across runs: two
                                                         kind sets may run at once), then the table. --freeset: each
                                                         file once more with every device measured `free` removed
                                                         together (the source change a builder would make). --sweep:
                                                         each holding dead-read row with n reads, only its first / last
                                                         m kept (m = 1..n-1; D272: the count matters). A plain
                                                         measure then runs `nearmiss` on its files (--no-nearmiss:
                                                         not): a free device's not-exact host gets its residue in the
                                                         status, `worsens near miss` when one <= 10 grows (C5, C13)
    python tools/re/budgetdev.py nearmiss [FILE...]      each free device apply keeps for a near miss (a function it
                                                         sits in or holds is not exact), compiled away with the near
                                                         miss as the function: `identical` code or its residue a -> b
    python tools/re/budgetdev.py apply FILE... [--sweep|--nearmiss] write a measured free set (exact functions only, a pragma pair
                                                         shared with a kept row left whole), or with --sweep the fewest
                                                         reads, into the tree (lines kept); then verify as usual
    python tools/re/budgetdev.py table                   docs/data/budget-devices.md and .json (generated)
    python tools/re/budgetdev.py check --since REV [--to REV2] [--repo DIR]
                                                         exit 1 when a dead-code device (dead-read, dead-store,
                                                         auto-inline, inline-depth) was added or moved in app/ between
                                                         REV and REV2 (default: the working tree); the other kinds
                                                         (helpers, copy operators) are printed as notes (D302)
    python tools/re/budgetdev.py eaxscan [--all] [--address A,..] [--out F] [--json F]
                                                         the accessor-into-eax pattern (DV7 / DV8): the client's
                                                         `mov R,[B+off]` .. `mov ecx,R` (R not ecx) in the register's
                                                         functions (--all: every NOT EXACT one too), each offset mapped
                                                         to the function's direct member reads declared at that offset
                                                         (name `Unknown14` or a `+0x14` comment): leads for an inline
                                                         accessor where the source reads the member directly

Every row records the `// device (D302): KIND, holds ADDR` comment on its lines (or in its function) as `marked`
({kind, holds}); a mark takes the rows of its kind on its line (a layer mark the helpers), `KIND xN` the first N
in source order, no count all of them; a mark no scanned device takes becomes a row of its own. `held` of a layer / helper / pragma row
lists the client functions it holds (its callers, through helpers without an address; a header's helper across
app/ when its name is defined once); the table indexes them by function held.

The measured rows survive a re-scan: `table` (and so `scan`) takes each row's measurement from .work/budgetdev's
measure files by row key, else from the committed register by the device's text (kind, file, function, source), so
a bare `scan` on a fresh tree keeps the register's measured rows (a device whose text changed loses its
measurement). `measure`, `forms`, `apply` and `nearmiss` re-scan each file they cut first, so the spans are the
file's current text, never stale offsets.

Measured verdicts (per device row): `holds` (the file without the device loses exact pairs: listed), `free` (nothing
lost: the device is not needed at this state of the file; with client evidence, such as an unwind-map state, the row
says it is kept and `apply` leaves it), `gains` (the file without it gains pairs), `error` (the
form did not compile). `evidence` is the client evidence for keeping the device's form (none found -> `source
unproven`). Only `apply` edits the tree. Standard library plus trybatch / matchaudit (measure needs the VMs).
"""
import argparse
import contextlib
import io
import json
import os
import re
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'vc6'))

WORK = os.path.join(ROOT, '.work', 'budgetdev')
OUT_MD = os.path.join(ROOT, 'docs', 'data', 'budget-devices.md')
OUT_JSON = os.path.join(ROOT, 'docs', 'data', 'budget-devices.json')
SHARDS = os.path.join(ROOT, 'docs', 'data', 'imports')
KINDS = ('dead-read', 'dead-call', 'dead-store', 'auto-inline', 'inline-depth', 'volatile-read', 'copy-operator',
         'inline-helper', 'inline-layer', 'direct-read', 'statement-order', 'class-view', 'interim-forwarder',
         'budget-other')
MEASURABLE = ('dead-read', 'dead-call', 'dead-store', 'auto-inline', 'inline-depth', 'volatile-read')
CHECK_FAIL = ('dead-read', 'dead-call', 'dead-store', 'auto-inline', 'inline-depth')   # D302: never added in new work
CHECK_NOTE = ('inline-helper', 'copy-operator', 'volatile-read')            # may be the client's source: printed
HOLDER_KINDS = ('auto-inline', 'inline-depth', 'inline-helper', 'inline-layer')
NL = '\n'

# ---------------------------------------------------------------- the text

STR = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'')
COMMENT = re.compile(r'//[^\n]*|/\*.*?\*/', re.S)
PP = re.compile(r'^[ \t]*#(?:[^\n\\]|\\\n|\\)*', re.M)     # a directive with its `\` continuation lines


def blank(s):
    return re.sub(r'[^\n]', ' ', s)


def code_of(text):
    """text with comments, string / char literals' insides and preprocessor lines blanked (positions kept)."""
    def lit(m):
        s = m.group(0)
        return s[0] + ' ' * (len(s) - 2) + s[-1]

    out, i = [], 0
    for m in re.finditer(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', text, re.S):
        out.append(text[i:m.start()])
        out.append(lit(m) if m.group(0)[0] in '"\'' else blank(m.group(0)))
        i = m.end()
    out.append(text[i:])
    code = ''.join(out)
    return PP.sub(lambda m: blank(m.group(0)), code)


def line_of(text, pos):
    return text.count(NL, 0, pos) + 1


# ---------------------------------------------------------------- functions of a file

SCOPE_KW = re.compile(r'^(?:template\s*<[^{};]*>\s*)?(?:typedef\s+)?(?:class|struct|union|enum|namespace)\b'
                      r'|^extern\s*"\s*"\s*$|^extern\s*"[^"]*"\s*$')
NAME_BEFORE = re.compile(r'((?:[A-Za-z_~][\w]*(?:\s*<[^()]*?>)?\s*::\s*)*(?:~?[A-Za-z_]\w*|operator\s*(?:\(\s*\)|[^\s(]+)))\s*$')


def first_paren(header):
    """Index of the parameter list's '(' in a function header (not __declspec's or a template's), or -1."""
    depth = 0
    for i, c in enumerate(header):
        if c == '<':
            depth += 1
        elif c == '>' and depth:
            depth -= 1
        elif c == '(' and not depth:
            before = header[:i].rstrip()
            if re.search(r'\b(__declspec|throw|sizeof)$', before):
                continue
            if before.endswith('operator') and header[i + 1:].lstrip().startswith(')'):
                continue              # operator()'s own name
            return i
    return -1


def class_name(header):
    """The name a `class / struct / union` header defines (`template<..> class __declspec(x) N<..> : B` -> N)."""
    h = re.sub(r'^(?:template\s*<[^{};]*>\s*)?(?:typedef\s+)?(?:class|struct|union)\b', '', header)
    h = re.sub(r'__declspec\s*\([^)]*\)', '', h)
    h = re.split(r'<|(?<!:):(?!:)|\{', h, 1)[0]
    ids = re.findall(r'[A-Za-z_]\w*', h)
    return ids[-1] if ids else None


def base_type(t):
    """`ns::S<T>` -> `S`: a type's own name, no scope or template arguments."""
    t = re.sub(r'<.*>', '', t or '').strip()
    return t.rsplit('::', 1)[-1].strip()


def is_copy_operator(f):
    """f is `T::operator=(const T &)` with T its own class (a converting `operator=(const U &)` is no copy; C36).
    A class it cannot tell (no qualifier, no enclosing class) counts as one."""
    if not COPY_OP.search(f['name']):
        return False
    m = re.search(r'operator\s*=\s*\(\s*const\s+([\w:<>, ]+?)\s*&', f['header'])
    if not m:
        return False
    own = f['name'].rsplit('::', 1)[0] if '::' in f['name'] else f.get('cls')
    return not own or base_type(own) == base_type(m.group(1))


def not_a_helper(f):
    """f is no inline-helper candidate (DV5, run 2026-12-09): a class's own constructor or destructor (`C::C`,
    `C::~C`: the class's, not a layer the file added) or a placement operator new / delete (`(size_t, void *)`: a
    declaration the compiler needs and never emits)."""
    parts = f['name'].split('::')
    if len(parts) >= 2 and parts[-1].lstrip('~') == parts[-2].split('<')[0]:
        return True
    return bool(re.match(r'operator\s*(new|delete)', parts[-1]) and re.search(r'\(\s*size_t\s*,\s*void\s*\*', f['header']))


def functions(text, code=None):
    """[{name, start, open, end, header_line, end_line, scope}] of the function bodies in text (members defined in a
    class body included), by brace tracking on the code (comments, strings, preprocessor lines blanked)."""
    code = code if code is not None else code_of(text)
    out, stack, last, cls_names = [], [], 0, {}
    for i, c in enumerate(code):
        if c == ';':
            if not stack or stack[-1][0] in ('scope', 'top'):
                last = i + 1
        elif c == '{':
            if stack and stack[-1][0] in ('func', 'block', 'init'):
                stack.append(('block', i, None))
                continue
            header = code[last:i].strip()
            header = re.sub(r'^(?:(?:public|private|protected)\s*:\s*)+', '', header)
            k = first_paren(header)
            if SCOPE_KW.search(header) and (k < 0 or re.match(r'^(?:template\s*<[^{};]*>\s*)?(?:class|struct|union|'
                                                              r'enum|namespace)\b[^(]*$', header[:k] if k >= 0 else header)):
                is_class = re.match(r'^(?:template\s*<[^{};]*>\s*)?(?:typedef\s+)?(?:class|struct|union)\b', header)
                stack.append(('scope', i, 'class' if is_class else None))
                if is_class:
                    cls_names[i] = class_name(header)
            elif re.match(r'^extern\s*"', header) and k < 0:
                stack.append(('scope', i, None))
            elif k > 0 and '=' not in re.sub(r'operator\s*\S+', '', header[:k]):
                m = NAME_BEFORE.search(header[:k])
                name = re.sub(r'\s+', '', m.group(1)) if m else ''
                if name in ('if', 'while', 'for', 'switch', 'catch'):
                    stack.append(('block', i, None))
                    continue
                hs = last + (len(code[last:i]) - len(code[last:i].lstrip()))
                stack.append(('func', i, {'name': name, 'start': hs, 'open': i, 'header': ' '.join(header.split())[:200],
                                          'scope': [s[2] for s in stack if s[0] == 'scope' and s[2] and s[2] != 'class'],
                                          'in_class': any(s[0] == 'scope' and s[2] == 'class' for s in stack),
                                          'cls': next((cls_names.get(s[1]) for s in reversed(stack)
                                                       if s[0] == 'scope' and s[2] == 'class'), None)}))
            else:
                stack.append(('init', i, None))
            last = i + 1
        elif c == '}':
            if not stack:
                last = i + 1
                continue
            kind, _, f = stack.pop()
            if kind == 'func':
                f['end'] = i
                f['header_line'] = line_of(code, f['start'])
                f['body_line'] = line_of(code, f['open'])
                f['end_line'] = line_of(code, i)
                out.append(f)
            if not stack or stack[-1][0] == 'scope':
                last = i + 1
    return out


ADDR = re.compile(r'\b0x([0-9A-Fa-f]{6})\b')


def comment_above(lines, k):
    """The comment lines directly above line k (1-based) and the definition's own lines' trailing comments."""
    out, j = [], k - 2
    while j >= 0 and k - 2 - j < 16:
        s = lines[j].strip()
        if s.startswith('//') or s.startswith('**') or s.startswith('/*') or s.startswith('*'):
            out.insert(0, s)
        elif s.startswith('#pragma') or not s:
            if not s and out:
                break
        else:
            break
        j -= 1
    return out


MARK_TEXT = re.compile(r'\bdevice\s*\(\s*D302\s*\).*?(?=//|$)', re.I)     # to the next `//`, a note's lone `/` in it


def address_of(f, lines, known):
    """The client address a definition's comment names: the first address in the comment block above it (or on its
    header line) that is a known function start."""
    above = comment_above(lines, f['header_line'])
    own = [lines[n - 1] for n in range(f['header_line'], min(f['body_line'], f['header_line'] + 3) + 1)]
    marker = [l for l in above if re.match(r'//\s*@?0x[0-9A-Fa-f]{6}\b', l)]   # the `// 0xADDR` marker line first
    named = re.search(r'_([0-9A-Fa-f]{6})$', f['name'])                        # then an Unknown_XXXXXX name
    if named and int(named.group(1), 16) in known and not marker:
        return int(named.group(1), 16), ' '.join(above)[:300], 'name'
    own_c = [l.split('//', 1)[1] for l in own if '//' in l]
    if '::' not in f['name'] and not f.get('in_class') and any(
            mark_kind(m.group(1)) in ('inline-helper', 'inline-layer') for c in own_c for m in MARK.finditer(c)):
        return None, ' '.join(above)[:300], None    # a free helper marked as one has no address: the addresses
        # its comments name are its callers' / callees' (N36: ui_starbase.cpp Find_Entry, pdaint.cpp PDA_Window_Active)
    for src, texts in (('marker', marker), ('above', above), ('own', own_c)):
        for text in texts:
            text = MARK_TEXT.sub('', text)      # a D302 mark's `holds ADDR` names the functions held, not this one
            for m in ADDR.finditer(text):
                a = int(m.group(1), 16)
                if a in known:
                    return a, ' '.join(above)[:300], src
    return None, ' '.join(above)[:300], None


def drop_borrowed(funcs):
    """Clear the address a definition took from its own line's trailing comment when that address is another
    definition's in the same file (taken from a marker / name / comment above), or when two definitions share the
    line (`static inline A() {..} static inline B() {..}  // holds 0x741180`, C39; `layer for 0x521C10`, D9): the
    comment then names the function the helper is inlined into, not the helper."""
    by = {}
    for f in funcs:
        if f.get('address'):
            by.setdefault(f['address'], []).append(f)
    for a, fs in by.items():
        if len(fs) < 2:
            continue
        strong = [f for f in fs if f.get('addr_from') != 'own']
        for f in fs:
            if f.get('addr_from') == 'own' and (strong or any(g is not f and g['header_line'] == f['header_line']
                                                              for g in fs)):
                f['address'], f['addr_from'] = None, None


def param_types(header):
    """The parameter types of a function header or declaration, names and default values dropped, spaces removed
    (`(INIClass &ini, const char *section = 0)` -> ['INIClass&', 'constchar*']); None when it has no list."""
    k = first_paren(header)
    if k < 0:
        return None
    depth, j = 0, k
    while j < len(header):
        depth += {'(': 1, ')': -1}.get(header[j], 0)
        if not depth:
            break
        j += 1
    inner, parts, depth, cur = header[k + 1:j], [], 0, ''
    for c in inner:
        if c in '(<[':
            depth += 1
        elif c in ')>]':
            depth -= 1
        if c == ',' and not depth:
            parts.append(cur)
            cur = ''
        else:
            cur += c
    parts.append(cur)
    out = []
    for a in parts:
        a = a.split('=', 1)[0].strip()
        if not a or a == 'void':
            continue
        m = re.match(r'^(.*[\s*&>])([A-Za-z_]\w*)$', a)
        if m and m.group(2) not in ('int', 'char', 'short', 'long', 'float', 'double', 'bool', 'unsigned', 'signed',
                                    'const', 'volatile') and m.group(1).strip() not in (
                '', 'const', 'unsigned', 'signed', 'struct', 'class', 'enum', 'volatile'):
            a = m.group(1)                       # the parameter's name
        out.append(re.sub(r'\s+', '', a))
    return out


def header_slot(hdr_code, hdr_lines, name, known, params=None):
    """The client address a class's header declaration names for a member defined in a .cpp (`virtual void
    Release_Item();  // +0x08 0x7AA7E0`, D18): the declarations of the method inside the class's body, when their
    comments name exactly one known function start. Overloads (soundlib.h's two SoundDefinition constructors,
    0x43D3E0 / 0x43DF90) are told apart by params, the definition's parameter types (param_types)."""
    parts = re.sub(r'\s+', '', name).split('::')
    if len(parts) < 2 or parts[-1].startswith(('operator', '~')):
        return None
    cls, meth = parts[-2], parts[-1]
    m = re.search(r'\b(?:class|struct)\s+' + re.escape(cls) + r'\b[^;{()]*\{', hdr_code)
    if not m:
        return None
    depth, j = 0, m.end() - 1
    while j < len(hdr_code):
        depth += {'{': 1, '}': -1}.get(hdr_code[j], 0)
        if not depth:
            break
        j += 1
    lo, hi = line_of(hdr_code, m.end()), line_of(hdr_code, j)
    code_lines = hdr_code.split('\n')
    got = set()
    for n in range(lo, min(hi, len(hdr_lines)) + 1):
        c = code_lines[n - 1]
        if not re.search(r'(?<![\w~])' + re.escape(meth) + r'\s*\(', c) or '{' in c or ';' not in c:
            continue
        l = hdr_lines[n - 1]
        # a vtable slot, or a comment that opens with the address: not `(inline in 0x5DED10 ...)`, the holder's
        if '//' in l and (re.search(r'\bvirtual\b', c) or re.match(r'\s*(?:\+0x[0-9A-Fa-f]+\s+)?@?0x[0-9A-Fa-f]{6}\b',
                                                                  l.split('//', 1)[1])):
            first = [int(x, 16) for x in ADDR.findall(MARK_TEXT.sub('', l.split('//', 1)[1])) if int(x, 16) in known]
            got |= {(a, tuple(param_types(c) or ())) for a in first[:1]}
    if len({a for a, _ in got}) > 1 and params is not None:
        got = {g for g in got if list(g[1]) == params}
    addrs = {a for a, _ in got}
    return addrs.pop() if len(addrs) == 1 else None


# ---------------------------------------------------------------- devices

ACC = (r'(?:size|max_size|length|c_str|data|empty|begin|end|rbegin|rend|front|back|capacity|Peek|Peek_\w+|Is_\w+|Get_\w+|'
       r'Count|Length|Length2|Num_Records|Num_Refs)')   # Num_Records / Num_Refs: T3's repeats (C24)
DEAD_ACCESS = re.compile(r'^(?:[A-Za-z_(*][\w\s.\->\[\]()*&:<>,]*?(?:\.|->))?' + ACC + r'\s*\(\s*\)$')
DEAD_TRAITS = re.compile(r'^std\s*::\s*char_traits\s*<\s*\w+\s*>\s*::\s*length$')
DEAD_FIND = re.compile(r'^Unknown_Find_\w+\s*(?:<.*>\s*)?\(.*\)$|^[\w.\->\[\]]+(?:\.|->)find\s*\(.*\)$'
                       r'|^(?:::)?(?:Find|Find_Valid|Find_Changed|Unknown_Get_Set_Field)\s*<.*>\s*\(.*\)$')   # auxdata.h's finds under the client's names (C29)
DEAD_MEMBER = re.compile(r'^\(?\s*\*?\s*\w+(?:\s*\[[^\[\]]*\])*\s*\)?(?:\s*(?:\.|->)\s*\w+(?:\s*\[[^\[\]]*\])*)+$')
VOLATILE_CAST = re.compile(r'\*\s*\(\s*(?:const\s+)?[\w:<>]+(?:\s*\*)*\s*(?:const\s+)?volatile\b[\s*]*\*\s*\)\s*&|'
                           r'\*\s*\(\s*volatile\s+(?:const\s+)?[\w:<>]+(?:\s+\w+)?[\s*]*\*\s*\)\s*&')
DEAD_CMP = re.compile(r'^[\w.\->\[\]()*]+\s*(?:==|!=)\s*[\w.\->\[\]()*"\' ]+$')
# a never-taken block (`if (0) { f(); }`, soundlib.cpp's two INI calls in 0x43D3E0): no code, but its calls spend the
# inline budget whatever they are (item 0b (c)); the whole block is the device
IF0 = re.compile(r'\bif\s*\(\s*(?:0|false)\s*\)\s*\{')
LABEL = re.compile(r'(?:^|[;{}])\s*(?!default\b)[A-Za-z_]\w*\s*:(?!:)')   # `name:` as a statement label


def if0_blocks(code, lo, hi):
    """(start, end) of each `if (0) { ... }` block between lo and hi, its braces included."""
    out = []
    for m in IF0.finditer(code, lo, hi):
        depth, j = 0, m.end() - 1
        while j < hi:
            depth += {'{': 1, '}': -1}.get(code[j], 0)
            if not depth:
                break
            j += 1
        if j < hi and LABEL.search(code, m.end() - 1, j):
            continue        # a goto target inside: the block is reached (expr_math_parser_impl.cpp's null_out), not dead
        if j < hi and not any(a <= m.start() < b for a, b in out):
            out.append((m.start(), j + 1))
    return out


STMT_KW = re.compile(r'^(?:return|if|while|for|case|else|do|delete|throw|goto|break|continue|default|typedef|using)\b')


def statements(code, lo, hi):
    """(start, end, text) of the statements between lo and hi at paren depth 0 (for headers' `;` skipped)."""
    out, depth, start = [], 0, lo
    for i in range(lo, hi):
        c = code[i]
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
        elif depth == 0 and c in ';{}':
            if c == ';':
                out.append((start, i, code[start:i]))
            start = i + 1
        elif depth == 0 and c == ':' and code[start:i].strip() in ('default', 'public', 'private', 'protected') \
                or depth == 0 and c == ':' and re.match(r'^\s*case\b', code[start:i]) and code[i + 1:i + 2] != ':' \
                and code[i - 1:i] != ':':
            start = i + 1
    return out


def dead_kind(s):
    s = ' '.join(s.split())
    if not s or STMT_KW.match(s) or s.count('(') != s.count(')'):
        return None
    if re.match(r'^\(\s*void\s*\)\s*\(', s) and not re.search(r'(?<![=!<>])=(?!=)|\+\+|--', s):
        return 'void cast'
    if re.search(r'(?<![=!<>])=(?!=)|\+\+|--|<<|>>|[+|^%/?]|&&', s):
        return None
    if DEAD_TRAITS.match(s):
        return 'char_traits length'
    if DEAD_ACCESS.match(s) and not re.search(r'\bGet_(?:Byte|Char|Next|Line|Token|Word)\s*\(', s):
        return 'accessor ' + re.search(r'(\w+)\s*\(\s*\)$', s).group(1)
    if DEAD_FIND.match(s):
        return 'find'
    if DEAD_MEMBER.match(s) and not re.match(r'^\w+$', s):
        return 'member read'        # a bare `p.X;` / `obj->Field;` (D18): the read is dropped
    if DEAD_CMP.match(s) and top_level_compare(s):
        return 'compare'
    return None


def top_level_compare(s):
    """True when s's == / != sits at paren depth 0 (not inside a macro's or a call's argument list)."""
    depth = 0
    for i, c in enumerate(s):
        if c in '([':
            depth += 1
        elif c in ')]':
            depth -= 1
        elif not depth and s[i:i + 2] in ('==', '!='):
            return True
    return False


def split_top(s, lo, hi, sep=','):
    """[(start, end)] of the parts of s[lo:hi] between its separators at paren / bracket / brace depth 0."""
    out, depth, start = [], 0, lo
    for i in range(lo, hi):
        c = s[i]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
        elif c == sep and not depth:
            out.append((start, i))
            start = i + 1
    out.append((start, hi))
    return out


def comma_cuts(code, parts):
    """[(start, end, kind)] for the dead operands among a comma expression's parts (absolute positions in code): a
    part with a dead_kind, cut with its comma (the one after it, or for the last part the one before it)."""
    if len(parts) < 2:
        return []
    out = []
    for k, (p0, p1) in enumerate(parts):
        kind = dead_kind(code[p0:p1])
        if not kind:
            continue
        st = p0 + len(code[p0:p1]) - len(code[p0:p1].lstrip())
        if k < len(parts) - 1:
            nxt = parts[k + 1][0]
            en = nxt + len(code[nxt:parts[k + 1][1]]) - len(code[nxt:parts[k + 1][1]].lstrip())
            out.append((st, en, 'comma ' + kind))
        else:
            out.append((parts[k - 1][1], p1 - (len(code[p0:p1]) - len(code[p0:p1].rstrip())), 'comma ' + kind))
    if len(out) == len(parts):          # every operand dead: the whole statement's own dead read covers it
        return []
    return out


def comma_dead(code, lo, hi):
    """The dead left operands of the comma expressions inside parentheses between lo and hi (`f(a, (x.size(), y))`,
    `if (x.size(), y)`): a group whose '(' follows no name / call (not an argument list) and holds no ';'."""
    out = []
    for i in range(lo, hi):
        if code[i] != '(':
            continue
        b = code[max(lo, i - 40):i].rstrip()
        if b and (b[-1].isalnum() or b[-1] in '_)]>'):
            if not re.search(r'(?<!\w)(?:if|while|switch|return)$', b):
                continue
        depth, j = 0, i
        while j < hi:
            if code[j] in '([{':
                depth += 1
            elif code[j] in ')]}':
                depth -= 1
                if not depth:
                    break
            j += 1
        if j >= hi or ';' in code[i + 1:j]:
            continue
        out += comma_cuts(code, split_top(code, i + 1, j))
    return out


SCALAR = (r'(?:bool|int|unsigned(?:\s+(?:int|char|short|long))?|signed(?:\s+(?:int|char|short|long))?|char|short|long|'
          r'float|double|DWORD|WORD|BYTE|BOOL|UINT|ULONG|size_t)')
LOCAL_DECL = re.compile(r'(?:^|(?<=[;{}]))\s*(?:const\s+)?' + SCALAR + r'\s+(\w+)\s*(?:=\s*([^;,(){}]+?))?\s*;')
CONSTANT = re.compile(r'^(?:true|false|NULL|TRUE|FALSE|-?\s*\d+[uUlLfF]*|-?\s*\d*\.\d+[fF]?|0[xX][0-9A-Fa-f]+[uUlL]*)$')
STORE_AFTER = re.compile(r'\s*(?:[-+*/|&^%]?=(?!=)|\+\+|--)')


def dead_stores(code, lo, hi, macro_words=frozenset()):
    """[(name, decl (start, end), [(store start, end)], spans or None)]: the scalar locals declared between lo and hi
    that are only ever stored (`=`, `op=`, `++`, `--`), never read; spans when the declaration and every store are
    whole statements of constants (mechanically removable)."""
    out = []
    for m in LOCAL_DECL.finditer(code, lo, hi):
        name, init = m.group(1), m.group(2)
        if name in ('return', 'else', 'case', 'goto', 'delete') or name in macro_words:   # a macro may read it
            continue
        st = m.start(1)
        while st > lo and code[st - 1] not in ';{}':
            st -= 1
        st += len(code[st:m.end()]) - len(code[st:m.end()].lstrip())
        opener = code.rfind('{', lo - 1, st + 1)
        if opener >= 0 and code.count('{', opener, st) > code.count('}', opener, st) and \
                re.search(r'\b(?:struct|class|union)\s*\w*\s*$', code[max(lo, opener - 60):opener]):
            continue                                # a member of a local struct, not a local
        stores, ok = [], True
        for u in re.compile(r'(?<![\w.>:])' + re.escape(name) + r'\b').finditer(code, m.end(), hi):
            prev = code[lo:u.start()].rstrip()
            pre = prev[-1:] if prev else ';'
            after = STORE_AFTER.match(code, u.end())
            op = code[u.end():after.end()].strip() if after else ''
            if op in ('++', '--') or prev.endswith(('++', '--')):
                # an increment: a store only as a statement of its own (`i++;`, a for's `; i++)`), else a read
                p2 = prev[:-2].rstrip() if prev.endswith(('++', '--')) else prev
                nxt = code[after.end() if op in ('++', '--') else u.end():hi].lstrip()[:1]
                if not ((p2[-1:] if p2 else ';') in ';{}' and nxt in (';', ')', ',')):
                    ok = False
                    break
            elif not after:
                ok = False
                break
            # a whole statement `name = CONSTANT;`
            e = code.find(';', u.end())
            rhs = code[after.end():e].strip() if op == '=' else None
            whole = pre in ';{})' or re.search(r'(?<!\w)else$', prev)
            body = pre == ')' or re.search(r'(?<!\w)else$', prev)     # an if / else / loop body: keep its `;`
            stores.append((u.start(), e if body else e + 1, bool(whole and rhs is not None and CONSTANT.match(rhs))))
        if not ok:
            continue
        removable = (init is None or CONSTANT.match(init.strip())) and all(w for _, _, w in stores)
        spans = [[st, m.end()]] + [[s, e] for s, e, _ in stores] if removable else None
        out.append((name, (st, m.end()), [(s, e) for s, e, _ in stores], spans))
    return out


MARK = re.compile(r'\bdevice\s*\(\s*D302\s*\)\s*:\s*((?:[^,;()]|\(\w*\))+)(?:,\s*holds\s+((?:@?0x[0-9A-Fa-f]{6}\b[\s,/+]*'
                  r'(?:and\s+)?)+))?(?=[\s(;,]|$)', re.I)       # holds: the run of addresses after it
MARK_KINDS = (('volatile', 'volatile-read'), ('never read', 'dead-store'), ('dead store', 'dead-store'), ('dead-store', 'dead-store'),
              ('dead call', 'dead-call'), ('dead-call', 'dead-call'), ('dead', 'dead-read'), ('auto_inline', 'auto-inline'), ('auto-inline', 'auto-inline'),
              ('inline_depth', 'inline-depth'), ('inline-depth', 'inline-depth'), ('operator=', 'copy-operator'),
              ('copy', 'copy-operator'), ('direct', 'direct-read'), ('helper', 'inline-helper'),
              ('layer', 'inline-layer'), ('order', 'statement-order'), ('view', 'class-view'),
              ('forwarder', 'interim-forwarder'))


def mark_kind(k):
    """The register kind a `// device (D302): KIND` names (its own when it is one, else by its words)."""
    k = k.strip().lower()
    if k in KINDS:
        return k
    return next((v for w, v in MARK_KINDS if w in k), 'budget-other')


def marks_of(line, known=None, where=None):
    """[(kind as written, [addresses])] of the D302 marks in a source line's comment. A `device (D302)` before the
    line's `//` (in code, a string or a /* */ comment) is not read: warned on stderr, where naming the place (C34)."""
    if MARK.search(line.split('//', 1)[0]):
        print(f'budgetdev: warning: {where or "a line"}: `device (D302)` outside a // comment is not read as a mark: '
              f'{line.strip()[:120]}', file=sys.stderr)
    if '//' not in line:
        return []
    c = line.split('//', 1)[1]
    out = []
    for m in MARK.finditer(c):
        held = [f'0x{int(x, 16):06X}' for x in ADDR.findall(m.group(2) or '') if known is None or int(x, 16) in known]
        out.append((m.group(1).strip(), held))
    return out


BUDGET = re.compile(r'\bbudget\b', re.I)
# a comment naming a layer without the word budget ('inline accessor layer for 0x521C10', D9)
LAYER_WORDS = re.compile(r'\b(?:inline|accessor|invented|extra)\s+(?:\w+\s+)?layers?\b', re.I)
# the renderer's polygon budget, not the inline one (sclient.h's PolyBudget / LandPolyBudget, stars.h; C39)
POLY = re.compile(r'poly\w*[ _]?budget|\bBudget \(\+', re.I)
PRAGMA_AI = re.compile(r'^[ \t]*#[ \t]*pragma[ \t]+auto_inline[ \t]*\(\s*(on|off)\s*\)', re.M)
PRAGMA_ID = re.compile(r'^[ \t]*#[ \t]*pragma[ \t]+inline_depth[ \t]*\(\s*(\d*)\s*\)[^\n]*', re.M)
COPY_OP = re.compile(r'operator\s*=$')
# a comment naming a dead call ('four dead Set_Level calls', ui_mfd.cpp 0x5BDED0; C22): found without the word budget
DEAD_CALL_WORDS = re.compile(r'\bdead[\s-]+(?:[\w:]+\s+){0,2}calls?\b', re.I)
# a call statement (no assignment): `f(a)`, `p->f(a)`, `A::f()`; repeated identically on one line it is a dead call
CALL_STMT = re.compile(r'^[A-Za-z_][\w:]*(?:\s*(?:\.|->)\s*\w+)*\s*\(.*\)$', re.S)


def comment_kind(c):
    lc = c.lower()
    if 'never read' in lc:
        return 'dead-store'
    if DEAD_CALL_WORDS.search(c):
        return 'dead-call'
    if re.search(r'\bdead\b', lc):
        return 'dead-read'
    if 'auto_inline' in lc:
        return 'auto-inline'
    if 'inline_depth' in lc:
        return 'inline-depth'
    if 'operator=' in lc or 'assigned, not constructed' in lc:
        return 'copy-operator'
    if re.search(r'\b(?:read|reads|kept|accessed)\s+directly\b|\bdirect\s+(?:read|reads|access)\b|\bopen-coded\b', lc):
        return 'direct-read'
    if re.search(r'\b(layer|layers|wrapper|helper|accessor)\b', lc):
        return 'inline-layer'
    if re.search(r'\border\b', lc):
        return 'statement-order'
    if re.search(r'\bview\b', lc):
        return 'class-view'
    return 'budget-other'


def scan_file(path, rel, known, ledger_exact, sizes, others=None, sink=None):
    """The device rows of one source file."""
    with open(path, encoding='latin-1') as fh:
        text = fh.read()
    hdr = os.path.splitext(path)[0] + '.h'
    header = None
    if rel.endswith('.cpp') and os.path.exists(hdr):
        with open(hdr, encoding='latin-1') as fh:
            header = fh.read()
    return scan_text(text, rel, known, ledger_exact, sizes, others, sink, header)


def scan_text(text, rel, known, ledger_exact, sizes, others=None, sink=None, header=None):
    """The device rows of one source text (LF line ends); sink (a dict) gets {rel: (funcs, code)} for the layer
    index; header (a .cpp's own .h text) gives a member defined here the address its declaration names."""
    lines = text.splitlines()
    code = code_of(text)
    funcs = functions(text, code)
    for f in funcs:
        f['address'], f['note'], f['addr_from'] = address_of(f, lines, known)
    drop_borrowed(funcs)
    if header is not None:
        hcode, hlines = code_of(header), header.splitlines()
        for f in funcs:
            if not f['address'] and '::' in f['name'] and not f['scope'] and not f.get('in_class'):
                f['address'] = header_slot(hcode, hlines, f['name'], known, param_types(f['header']))
                f['addr_from'] = 'header' if f['address'] else None
    if sink is not None:
        sink[rel] = (funcs, code)
    rows = []

    def func_at(line):
        best = None
        for f in funcs:
            if f['header_line'] <= line <= f['end_line'] and (best is None or f['header_line'] >= best['header_line']):
                best = f
        return best

    def func_below(n):
        """The definition a comment block at line n sits above (comments, blanks and pragmas between)."""
        return next((g for g in funcs if 0 < g['header_line'] - n <= 16 and all(
            lines[j].strip().startswith('//') or not lines[j].strip() or lines[j].strip().startswith('#pragma')
            for j in range(n, g['header_line'] - 1))), None)

    def callers(name):
        return [g for g in holders_of(name, funcs, code) if g['address']]

    def row(kind, f, line_list, src, found, held=None):
        a = f['address'] if f else None
        r = {'kind': kind, 'file': rel, 'function': f['name'] if f else '', 'address': f'0x{a:06X}' if a else None,
             'lines': line_list, 'source': src[:240], 'found': found}
        r['exact'] = bool(a and a in ledger_exact)
        r['size'] = sizes.get(a, 0) if a else 0
        if held is not None:
            r['held'] = held
        rows.append(r)
        return r

    # dead reads: per function, its dead statements (and the dead operands of its comma expressions)
    for f in funcs:
        dead, prev, unreach = [], None, False
        blocks = if0_blocks(code, f['open'] + 1, f['end'])
        for b0, b1 in blocks:
            dead.append((line_of(code, b0), 'if (0)', text[b0:b1], b0, b1))
        for s0, s1, s in statements(code, f['open'] + 1, f['end']):
            if any(b0 <= s0 < b1 for b0, b1 in blocks):
                prev = (s0, s1, s)
                continue
            k = dead_kind(s)
            # unreachable: no code, but it spends the budget (workflow.md 3.1.1); every statement after the return
            # up to the block's end or a label (`} return; a(); b(); c();`: all three, D14), not only the first
            after = prev and (re.match(r'return\b', prev[2].strip()) or unreach) and not code[prev[1] + 1:s0].strip() \
                and s.strip() and not re.match(r'\s*\w+\s*:(?!:)', s)
            if not k and after:
                k = 'after return'
            unreach = bool(after)
            prev = (s0, s1, s)
            if k:
                st = s0 + len(s) - len(s.lstrip())
                dead.append((line_of(code, st), k, text[st:s1 + 1], st, s1 + 1))
            elif not STMT_KW.match(s.strip()):          # `x.size(), y = 1;`: a statement-level comma expression
                for c0, c1, ck in comma_cuts(code, split_top(code, s0, s1)):
                    dead.append((line_of(code, c0), ck, text[c0:c1], c0, c1))
        for c0, c1, ck in comma_dead(code, f['open'] + 1, f['end']):
            if not any(d[3] <= c0 < d[4] for d in dead) and not any(b0 <= c0 < b1 for b0, b1 in blocks):
                dead.append((line_of(code, c0), ck, text[c0:c1], c0, c1))
        dead.sort(key=lambda d: d[3])
        if dead:
            r = row('dead-read', f, sorted({d[0] for d in dead}), '; '.join(f'{d[2].strip()}' for d in dead[:8])
                    + (f' (+{len(dead) - 8})' if len(dead) > 8 else ''),
                    'code: ' + ', '.join(sorted({d[1] for d in dead})) + f' x{len(dead)}')
            r['spans'] = [[d[3], d[4]] for d in dead]
            r['items'] = [' '.join(d[2].split()) for d in dead]
            body = lines[f['body_line']:f['end_line'] - 1]
            if any(re.search(r'\b(G_ASSERT|FAIL_IF|WWASSERT|WWDEBUG_\w+)\s*\(', l) for l in body):
                pad = sum(1 for l in body if not l.strip())
                if pad:     # the client's source had lines here that ours keeps blank for __LINE__: room, not proof
                    r['hint'] = f'{pad} blank lines kept for __LINE__ inside the function'
            if not f['address']:
                r['held'] = [f'0x{g["address"]:06X}' for g in callers(f['name'])]
    # dead calls: a call statement repeated identically right after itself on one line (`f(v); f(v); f(v);`: every
    # copy after the first), its result discarded and the copies doing nothing the client needs (ui_mfd.cpp's four
    # Set_Level calls, C22); a commented case is found by its comment too (DEAD_CALL_WORDS)
    for f in funcs:
        sts, reps = statements(code, f['open'] + 1, f['end']), []
        for (a0, a1, a), (b0, b1, b) in zip(sts, sts[1:]):
            na, nb = ' '.join(a.split()), ' '.join(b.split())
            # the raw text too: code_of blanks literals, and Queue_Speech("..302..") / ("..303..") differ (0x622180, D25)
            if na == nb and ' '.join(text[a0:a1].split()) == ' '.join(text[b0:b1].split()) and CALL_STMT.match(nb) and not STMT_KW.match(nb) and not dead_kind(nb) \
                    and not code[a1 + 1:b0].strip() and line_of(code, a0 + len(a) - len(a.lstrip())) == line_of(code, b0 + len(b) - len(b.lstrip())):
                st = b0 + len(b) - len(b.lstrip())
                reps.append((line_of(code, st), text[st:b1 + 1], st, b1 + 1))
        if reps:
            r = row('dead-call', f, sorted({d[0] for d in reps}), '; '.join(d[1].strip() for d in reps[:8]),
                    f'code: repeated call x{len(reps)}')
            r['spans'] = [[d[2], d[3]] for d in reps]
            r['items'] = [' '.join(d[1].split()) for d in reps]
            if not f['address']:
                r['held'] = [f'0x{g["address"]:06X}' for g in callers(f['name'])]
    # locals set and never read
    macro_words = {w for m in PP.finditer(text) if re.match(r'\s*#\s*define\b', m.group(0))
                   for w in re.findall(r'[A-Za-z_]\w*', m.group(0))}
    for f in funcs:
        for name, (d0, d1), stores, spans in dead_stores(code, f['open'] + 1, f['end'], macro_words):
            r = row('dead-store', f, sorted({line_of(code, d0)} | {line_of(code, s) for s, _ in stores}),
                    ' '.join(text[d0:d1].split()) + (f' (+{len(stores)} stores)' if stores else ' (never used)'),
                    f'code: {name} set, never read' + ('' if spans else ' (not mechanically removable)'))
            r['items'] = [name]
            if spans:
                r['spans'] = spans
            if not f['address']:
                r['held'] = [f'0x{g["address"]:06X}' for g in callers(f['name'])]
    # site-local volatile reads `*(volatile T *)&x` (provisional register pins, workflow.md 3.1.2; 0x5C25C0,
    # 0x6661F0): the cast is cut, the plain read stays
    for f in funcs:
        vs = list(VOLATILE_CAST.finditer(code, f['open'] + 1, f['end']))
        if vs:
            r = row('volatile-read', f, sorted({line_of(code, m.start()) for m in vs}),
                    '; '.join(' '.join(text[m.start():m.end() + 40].split('\n')[0].split()) for m in vs[:4]),
                    f'code: site-local volatile cast x{len(vs)}')
            r['spans'] = [[m.start(), m.end()] for m in vs]
            r['items'] = [' '.join(text[m.start():re.compile(r'\(*[\w.>\-]*').match(code, m.end()).end()].split())
                          for m in vs]
            if not f['address']:
                r['held'] = [f'0x{g["address"]:06X}' for g in callers(f['name'])]
    # #pragma auto_inline(off) ... (on)
    offs = []
    for m in PRAGMA_AI.finditer(text):
        offs.append((m.group(1), line_of(text, m.start()), m.start(), m.end()))
    for k, (state, ln, p0, p1) in enumerate(offs):
        if state != 'off':
            continue
        nxt = next((o for o in offs[k + 1:] if o[0] == 'on'), None)
        hi = nxt[1] if nxt else len(lines) + 1
        inside = [f for f in funcs if ln < f['header_line'] < hi and not f['scope']]
        spans = [[p0, p1]] + ([[nxt[2], nxt[3]]] if nxt else [])
        for f in inside or [None]:
            held = [f'0x{g["address"]:06X}' for g in (callers(f['name']) if f else [])]
            r = row('auto-inline', f, [ln] + ([nxt[1]] if nxt else []),
                    f'#pragma auto_inline(off) .. (on) around {f["name"] if f else "nothing"}', 'code: pragma',
                    held=held)
            r['spans'] = spans
            r['items'] = ['pragma']
    # #pragma inline_depth(N) ... inline_depth() (or the file's end: the templates instantiated there)
    ids = [(m.group(1), line_of(text, m.start()), m.start(), m.start() + len(m.group(0).split('//', 1)[0].rstrip()),
            m.group(0)) for m in PRAGMA_ID.finditer(text)]
    for k, (depth, ln, p0, p1, whole) in enumerate(ids):
        if depth == '':
            continue
        nxt = next((o for o in ids[k + 1:] if o[0] == ''), None)
        hi = nxt[1] if nxt else len(lines) + 1
        inside = [f for f in funcs if ln < f['header_line'] < hi and not f['scope']]
        spans = [[p0, p1]] + ([[nxt[2], nxt[3]]] if nxt else [])
        named = [f'0x{int(x, 16):06X}' for x in ADDR.findall(whole.split('//', 1)[1] if '//' in whole else '')
                 if int(x, 16) in known]
        for f in inside or [None]:
            held = sorted(set(named) | {f'0x{g["address"]:06X}' for g in inside if g['address']})
            r = row('inline-depth', f, [ln] + ([nxt[1]] if nxt else []),
                    f'#pragma inline_depth({depth}) .. () around {f["name"] if f else "nothing (file end)"}',
                    'code: pragma', held=held)
            r['spans'] = spans
            r['items'] = ['pragma']
    # user-written copy operators, inline / static helpers without an address
    for f in funcs:
        if is_copy_operator(f):
            row('copy-operator', f, [f['header_line']], f['header'], 'code: user-written operator=')
        elif rel.endswith('.cpp') and not f['address'] and not f['scope'] and not f.get('in_class') \
                and not not_a_helper(f):
            spec = re.search(r'\b(inline|__inline|__forceinline|static)\b', f['header'].split('(')[0])
            if spec:
                held = [f'0x{g["address"]:06X}' for g in callers(f['name'])]
                r = row('inline-helper', f, [f['header_line']], f['header'],
                        'code: ' + ('static' if spec.group(1) == 'static' and not re.search(
                            r'\b(inline|__inline|__forceinline)\b', f['header'].split('(')[0]) else 'inline')
                        + ' in a .cpp, no client address', held=held)
                r['items'] = [f['name']]
                inst = out_of_line(f['name'], unit_window(funcs, ledger_exact))
                if inst:
                    r['instances'] = inst
    # comments that name the budget (not NOT EXACT notes, not the end-of-file notes block, not D302 marks)
    for n, l in enumerate(lines, 1):
        if '//' not in l:
            continue
        c = l.split('//', 1)[1]
        if not (BUDGET.search(c) or LAYER_WORDS.search(c) or DEAD_CALL_WORDS.search(c)) or 'NOT EXACT' in c or MARK.search(c) \
                or POLY.search(c) and not re.search(r'\binline\b', c, re.I):
            continue
        f = func_at(n) or func_below(n)
        kind = comment_kind(c)
        twin = next((r for r in rows if f is not None and (r['kind'] == kind or (kind, r['kind']) == (
                     'inline-layer', 'inline-helper')) and r['function'] == f['name'] and r['found'].startswith('code')),
                    None)       # a layer comment on a helper the code scan found explains that helper
        if twin:                           # the comment explains a device the code scan found
            twin['found'] += ' + comment'
            twin.setdefault('comment', c.strip()[:240])
            continue
        held = None
        if f is None:
            held = sorted({f'0x{int(m, 16):06X}' for m in ADDR.findall(c) if int(m, 16) in known})
        elif kind in ('inline-layer', 'direct-read') and not f['address']:
            held = [f'0x{g["address"]:06X}' for g in callers(f['name'])]
        row(kind, f, [n], c.strip(), 'comment', held=held)
    # class views and interim forwarders (matchaudit's tests)
    if others is not None:
        import matchaudit
        for kind, n, detail in matchaudit.scan_devices(text, others, rel):
            if kind in ('class-view', 'interim-forwarder'):
                row(kind, func_at(n), [n], detail, 'code: matchaudit ' + kind)
    # the D302 marks: `// device (D302): KIND, holds ADDR` on a device's line (or in its function)
    for n, l in enumerate(lines, 1):
        for wkind, holds in marks_of(l, known, f'{rel}:{n}'):
            mk = mark_kind(wkind)
            f = func_at(n) or func_below(n)
            if not func_at(n) and f and f['address'] and holds and f'0x{f["address"]:06X}' not in holds:
                # a mark in a comment block above a client function it does not hold names a device of the function
                # it holds (camera_manager.cpp's 0x799E40 layer, credited to 0x799DA0 below it 2026-12-03..16)
                f = next((g for g in funcs if g['address'] and f'0x{g["address"]:06X}' in holds), f)
            fname = f['name'] if f else None
            same = [r for r in rows if r['file'] == rel and n in r['lines']]
            # the rows of the mark's kind on its line (a layer mark takes the helpers): `xN` covers the first N of
            # them in source order, no count all of them (two helpers on one line, one mark; C22)
            fam = [r for r in same if r['kind'] == mk or {r['kind'], mk} == {'inline-helper', 'inline-layer'}]
            cnt = re.search(r'\bx\s*(\d+)\b', wkind)
            if fam:
                targets = fam[:int(cnt.group(1))] if cnt else fam
            else:
                cands = same or [r for r in rows if fname is not None and r['function'] == fname and r['kind'] == mk]
                cands = cands or [r for r in rows if fname is not None and r['function'] == fname]
                if cands:
                    targets = [sorted(cands, key=lambda r: (r['kind'] != mk, abs(r['lines'][0] - n)))[0]]
                else:
                    targets = [row(mk, f, [n], l.split('//', 1)[1].strip(), 'comment: D302 mark', held=list(holds))]
            for r in targets:
                mark = r.setdefault('marked', {'kind': wkind, 'holds': [], 'lines': []})
                mark['holds'] = sorted(set(mark['holds']) | set(holds))
                mark['lines'] = sorted(set(mark['lines']) | {n})
    return rows


def holders_of(name, funcs, code):
    """The functions of one file that call name, directly or through functions without a client address (an
    inline layer over a layer)."""
    short = re.sub(r'^.*::', '', name)
    if not short or short.startswith('operator'):
        return []
    out, todo, seen = [], [short], {short}
    while todo:
        s = todo.pop()
        pat = re.compile(r'(?<![\w~])' + re.escape(s) + r'\s*(?:<[^;{}()]*>\s*)?\(')
        if not pat.search(code):
            continue
        for g in funcs:
            if g['name'] == name or g in out or not pat.search(code, g['open'], g['end']):
                continue
            out.append(g)
            gs = re.sub(r'^.*::', '', g['name'])
            if not g.get('address') and gs and gs not in seen and not gs.startswith('operator'):
                seen.add(gs)
                todo.append(gs)
    return out


def index_layers(rows, sink):
    """Each layer / helper row's `held`: the client functions that call it (through helpers without an address),
    in its own file, and for a header's across app/ when its name is defined once (a common name would match
    another class's member)."""
    defs = {}
    for rel, (funcs, _) in sink.items():
        for f in funcs:
            s = re.sub(r'^.*::', '', f['name'])
            defs[s] = defs.get(s, 0) + 1
    for r in rows:
        if r['kind'] not in ('inline-helper', 'inline-layer', 'direct-read') or not r['function'] or r['address']:
            continue
        short = re.sub(r'^.*::', '', r['function'])
        files = [r['file']] if r['file'].endswith('.cpp') or defs.get(short, 0) != 1 else list(sink)
        held = set(r.get('held') or [])
        for rel in files:
            if rel not in sink:
                continue
            funcs, code = sink[rel]
            held |= {f'0x{g["address"]:06X}' for g in holders_of(r['function'], funcs, code) if g.get('address')}
        r['held'] = sorted(held)
    return rows


# ---------------------------------------------------------------- the ledger, the client's functions

def ledger():
    """({rel source path: set(exact addresses)}, {address: lib file key}) from the ledger shards (app only)."""
    import matchaudit
    by_path = {}
    for lib in ('app',):
        d = os.path.join(SHARDS, lib)
        for dirpath, _, names in os.walk(d):
            for n in names:
                if not n.endswith('.json'):
                    continue
                e = json.load(open(os.path.join(dirpath, n), encoding='utf-8'))
                p = matchaudit.source_path(lib, e)
                if p:
                    by_path[p] = {int(x, 16) for x in e.get('in_tree', []) or []}
    return by_path


def known_starts():
    """({function start}, {address: size}) from symbols.json and app-functions.json."""
    known, sizes = set(), {}
    for s in json.load(open(os.path.join(ROOT, 'docs', 'data', 'symbols.json'), encoding='utf-8')):
        if s.get('kind') == 'function':
            a = int(s['address'], 16)
            known.add(a)
            if s.get('length'):
                sizes[a] = s['length']
    fs = json.load(open(os.path.join(ROOT, 'docs', 'data', 'app-functions.json'), encoding='utf-8'))['functions']
    starts = sorted(int(f['address'], 16) for f in fs)
    for a, b in zip(starts, starts[1:] + [0]):
        known.add(a)
        if b and a not in sizes:
            sizes[a] = b - a
    return known, sizes


def unit_window(funcs, own):
    """(low, high) of a unit's object: the largest cluster (gaps under 0x4000) of its known function addresses
    (the definitions' and the ledger's own; the stray ones are callees elsewhere), the high end taken up to the
    next other unit's lowest exact address (the template tail)."""
    mine = sorted({f['address'] for f in funcs if f.get('address')} | set(own or ()))
    if not mine:
        return None
    groups = [[mine[0]]]
    for a in mine[1:]:
        if a - groups[-1][-1] < 0x4000:
            groups[-1].append(a)
        else:
            groups.append([a])
    g = max(groups, key=len)
    lo, hi = g[0], g[-1]
    nxt = [a for a in _CTX.get('allexact', ()) if a > hi and a not in mine]
    return lo, (min(nxt) if nxt else 1 << 32)


def out_of_line(name, window=None):
    """The addresses of the client's named out-of-line instances of a helper (symbols.json functions named `name`):
    a helper without a client address of its own may still be one the client compiled out of line (a template
    helper's instance, Find_Nearest 0x7B1270). A class-qualified name matches anywhere; a bare name only inside
    the unit's own window (another class's same-named function is not its instance)."""
    if 'byname' not in _CTX:
        idx = {}
        for s in json.load(open(os.path.join(ROOT, 'docs', 'data', 'symbols.json'), encoding='utf-8')):
            if s.get('kind') == 'function' and s.get('name'):
                idx.setdefault(s['name'], []).append(s['address'])
                idx.setdefault(s['name'].split('::')[-1], []).append(s['address'])
        _CTX['byname'] = idx
    hits = {int(a, 16) for a in _CTX['byname'].get(name, [])}
    if '::' not in name:
        hits = {a for a in hits if window and window[0] <= a < window[1]}
    return sorted('0x%06X' % a for a in hits)


def source_files():
    out = []
    for d, _, names in os.walk(os.path.join(ROOT, 'app')):
        for n in sorted(names):
            if n.lower().endswith(('.cpp', '.h', '.inl')):
                p = os.path.join(d, n)
                out.append((p, os.path.relpath(p, ROOT).replace(os.sep, '/')))
    return sorted(out, key=lambda x: x[1])


_CTX = {}


def context(classes=True):
    """(known, sizes, ledger by path, all exact, class index or None), loaded once per run."""
    if 'known' not in _CTX:
        _CTX['known'], _CTX['sizes'] = known_starts()
        _CTX['led'] = ledger()
        _CTX['allexact'] = set().union(*_CTX['led'].values()) if _CTX['led'] else set()
    if classes and 'others' not in _CTX:
        import matchaudit
        _CTX['others'] = matchaudit.class_index()
    return _CTX['known'], _CTX['sizes'], _CTX['led'], _CTX['allexact'], _CTX.get('others') if classes else None


def exact_of(rel, led, allexact):
    return led.get(rel, allexact if rel.endswith(('.h', '.inl')) else set())


def cmd_scan(a):
    known, sizes, led, allexact, others = context()
    rows, sink = [], {}
    for p, rel in source_files():
        rows += scan_file(p, rel, known, exact_of(rel, led, allexact), sizes, others, sink)
    index_layers(rows, sink)
    os.makedirs(WORK, exist_ok=True)
    json.dump({'rows': rows}, open(os.path.join(WORK, 'scan.json'), 'w', encoding='utf-8'), indent=0)
    by = {}
    for r in rows:
        by.setdefault(r['kind'], [0, 0])
        by[r['kind']][0] += 1
        by[r['kind']][1] += r['exact']
    print('scan: ' + ', '.join(f'{k} {by[k][0]} ({by[k][1]} in exact functions)' for k in KINDS if k in by))
    marked = sum(1 for r in rows if r.get('marked'))
    print(f'scan: {marked} rows marked `device (D302)`')
    return cmd_table(a)


def refresh(scan, rels):
    """Re-scan the files rels (their text now) and put their measurable rows into scan in place of the stored ones:
    the spans are then the current text's, never offsets a later source edit made stale. A row keeps the stored
    one's `held` when it has none of its own (the cross-file layer index). Saves scan.json when anything moved;
    returns the number of rows whose spans changed."""
    known, sizes, led, allexact, _ = context(classes=False)
    moved = 0
    for rel in rels:
        p = os.path.join(ROOT, rel)
        old = [r for r in scan['rows'] if r['file'] == rel and r['kind'] in MEASURABLE]
        new = [r for r in (scan_file(p, rel, known, exact_of(rel, led, allexact), sizes) if os.path.exists(p) else [])
               if r['kind'] in MEASURABLE]
        by_text = {text_key(r): r for r in old}
        for r in new:
            o = by_text.get(text_key(r))
            if o is not None and 'held' in o and not r.get('held'):
                r['held'] = o['held']
            if o is None or o.get('spans') != r.get('spans'):
                moved += 1
        moved += sum(1 for r in old if text_key(r) not in {text_key(x) for x in new})
        keep = [r for r in scan['rows'] if not (r['file'] == rel and r['kind'] in MEASURABLE)]
        scan['rows'] = keep + new
    if moved:
        os.makedirs(WORK, exist_ok=True)
        with open(os.path.join(WORK, 'scan.json'), 'w', encoding='utf-8') as fh:
            json.dump(scan, fh, indent=0)
        print(f'refresh: {moved} device rows of {len(rels)} files re-located on the current text', flush=True)
    return moved


# ---------------------------------------------------------------- measuring

def load(name, default=None):
    p = os.path.join(WORK, name + '.json')
    return json.load(open(p, encoding='utf-8')) if os.path.exists(p) else default


def load_measures():
    """Every measure-*.json merged (one per kind set measured)."""
    out = {}
    if os.path.isdir(WORK):
        for n in sorted(os.listdir(WORK)):
            if n.startswith('measure') and n.endswith('.json'):
                out.update(json.load(open(os.path.join(WORK, n), encoding='utf-8')))
    return out


def register_measures(path=None):
    """{text key: (measure, sweep)} of the committed register's measured rows (the table's fallback, so a scan on
    a tree without .work/budgetdev keeps them)."""
    path = path or OUT_JSON
    if not os.path.exists(path):
        return {}
    try:
        with open(path, encoding='utf-8') as fh:
            d = json.load(fh)
    except ValueError:
        return {}
    return {text_key(r): (r['measure'], r.get('sweep')) for r in d.get('rows', []) if r.get('measure')}


def row_key(r):
    return f"{r['kind']}|{r['file']}|{r['address'] or r['function']}|{r['lines'][0]}"


def text_key(r):
    """A row's identity by its text, not its line: kind, file, function (address, else name), the device's source."""
    return f"{r['kind']}|{r['file']}|{r['address'] or r['function']}|{' '.join((r.get('source') or '').split())}"


# ---------------------------------------------------------------- the D302 check

def git(repo, *args, ok=(0,)):
    import subprocess
    p = subprocess.run(['git', '-C', repo] + list(args), capture_output=True)
    if p.returncode not in ok:
        raise SystemExit(f'check: git {" ".join(args)}: {p.stderr.decode("latin-1").strip()[:200]}')
    return p.stdout.decode('latin-1'), p.returncode


def device_items(rows, kinds):
    """{(kind, file, holder): Counter(item)} of the rows of kinds: holder the function's address (else its name),
    item each dead statement / local / pragma / helper (so a moved or re-counted one shows as added)."""
    from collections import Counter
    out = {}
    for r in rows:
        if r['kind'] not in kinds or not r['found'].startswith('code'):      # code devices only, not comments
            continue
        key = (r['kind'], r['file'], r['address'] or r['function'] or f'line {r["lines"][0]}')
        out.setdefault(key, Counter()).update(r.get('items') or [' '.join(r['source'].split())])
    return out


def added_devices(old_rows, new_rows, kinds):
    """[(kind, file, holder, item, count, rows)]: the devices new_rows has more of than old_rows."""
    old, new = device_items(old_rows, kinds), device_items(new_rows, kinds)
    out = []
    for key, items in sorted(new.items()):
        more = items - old.get(key, type(items)())
        for item, n in sorted(more.items()):
            out.append(key + (item, n, [r for r in new_rows if (r['kind'], r['file'], r['address'] or r['function']
                                                                 or f'line {r["lines"][0]}') == key]))
    return out


def class_renames(repo, rev=None):
    """{our name: retail name} of docs/data/class-renames.tsv's keep rows, read at rev (else the repo's working
    tree; C32a): a renamed class is the same device on both sides of a check."""
    import csv
    rel = 'docs/data/class-renames.tsv'
    if rev:
        text, rc = git(repo, 'show', f'{rev}:{rel}', ok=(0, 128))
        if rc:
            return {}
    else:
        p = os.path.join(repo, rel)
        if not os.path.exists(p):
            return {}
        with open(p, encoding='utf-8') as fh:
            text = fh.read()
    rows = csv.DictReader(io.StringIO(text), delimiter='\t')
    return {r['ours']: r['retail'] for r in rows
            if r.get('verdict') == 'keep' and r.get('ours') and r.get('retail') and r['ours'] != r['retail']}


MEMBER_RENAMES = {   # a member renamed across the tree by the client's evidence: a device whose text names it is the same
    # device on both sides of a check (as a class-renames.tsv keep row is for a class)
    'Children': 'Items',     # DeltaContainer's vector: the client's assert text 'index < Items.size()' (delta_array.h line 93; run 2026-12-03 eve)
}


def rename_ids(text, mapping):
    """text with each whole identifier in mapping replaced (no line added or removed)."""
    if not mapping:
        return text
    return re.sub(r'\b[A-Za-z_]\w*\b', lambda m: mapping.get(m.group(0), m.group(0)), text)


TOKEN = re.compile(r'->|::|[A-Za-z_]\w*|\S')


def member_diff(a, b):
    """{old: new} when device items a and b differ only in member names (an identifier right after `.` or `->`),
    else None."""
    ta, tb = TOKEN.findall(a), TOKEN.findall(b)
    if len(ta) != len(tb):
        return None
    out = {}
    for i, (x, y) in enumerate(zip(ta, tb)):
        if x == y:
            continue
        if not (i and ta[i - 1] in ('.', '->') and re.match(r'[A-Za-z_]\w*$', x) and re.match(r'[A-Za-z_]\w*$', y)):
            return None
        if out.get(x, y) != y:
            return None
        out[x] = y
    return out or None


def follow_renamed_members(old_rows, new_rows, old_text, new_text, kinds):
    """Give old_rows' device items the new member names of a member renamed in place (G3, run 2026-12-13:
    ui_chat_panel.cpp's Unknown34 -> FontStyle made 0x5629E0's registered dead read look added): an item the new side
    has more of pairs with one the old side has fewer of in the same holder when the two differ only in member names
    (member_diff) and the device's own line reads the same on both sides under that renaming (a rename moves no line
    and adds nothing to it). Only the paired item is renamed: other classes' members of the old name stay as they
    are. Returns the number of items followed."""
    from collections import Counter
    old_lines, new_lines = code_of(old_text).split('\n'), code_of(new_text).split('\n')

    def line_follows(a, b, m):
        d = member_diff(a, b)
        return bool(d) and all(m.get(x) == y for x, y in d.items())
    old, new = device_items(old_rows, kinds), device_items(new_rows, kinds)

    def key_of(r):
        return (r['kind'], r['file'], r['address'] or r['function'] or f'line {r["lines"][0]}')

    done = 0
    for key, items in new.items():
        less = old.get(key, Counter()) - items
        lines = sorted({x for r in new_rows if key_of(r) == key for x in r['lines']})
        for it, n in (items - old.get(key, Counter())).items():
            for jt in list(less):
                m = member_diff(jt, it)
                if not m or not any(0 < ln <= min(len(old_lines), len(new_lines)) and line_follows(
                        old_lines[ln - 1], new_lines[ln - 1], m) for ln in lines):
                    continue
                k = min(n, less[jt])
                for r in old_rows:
                    if k and key_of(r) == key:
                        if r.get('items'):
                            for x, v in enumerate(r['items']):
                                if k and v == jt:
                                    r['items'][x] = it
                                    k -= 1
                                    done += 1
                        elif ' '.join(r['source'].split()) == jt:
                            r['source'] = it
                            k -= 1
                            done += 1
                less[jt] -= min(n, less[jt])
                break
    return done


def named_in_place(d, old_text, new_text):
    """True when added device d is code the old side already had under placeholder names: as many of its lines as it
    adds are the old side's same line with nothing changed but Unknown... identifiers given a name. The old name hid
    the device there (2027-01-01: `UnknownB0->Unknown_69CBE0();` is no dead read by its text, `StarbaseView->
    Is_Interface_Active();` is). follow_renamed_members pairs the devices both sides show."""
    old_lines, new_lines = code_of(old_text).split('\n'), code_of(new_text).split('\n')

    def named(ln):
        if not 0 < ln <= min(len(old_lines), len(new_lines)):
            return False
        a, b = TOKEN.findall(old_lines[ln - 1]), TOKEN.findall(new_lines[ln - 1])
        diff = [(x, y) for x, y in zip(a, b) if x != y]
        return len(a) == len(b) and bool(diff) and all(
            x.startswith('Unknown') and re.match(r'(?!Unknown)[A-Za-z_]\w*$', y) for x, y in diff)
    return sum(1 for ln in {x for r in d[5] for x in r['lines']} if named(ln)) >= d[4]


def follow_renamed_holders(old_rows, new_rows):
    """Give old_rows' devices the new name of a function renamed in place (C29, run 2026-12-03: LookupClass::Is_Set ->
    DeltaLookup::Is_Valid read as two devices added). A holder known by name only (no address) that the new side
    no longer has is a rename when exactly one holder new on the new side carries the same devices: same kinds,
    same lines (a rename moves no line), same text. Anything else stays what it was: added."""
    def groups(rows):
        out = {}
        for r in rows:
            if not r['address'] and r['function'] and r['found'].startswith('code'):
                out.setdefault(r['function'], []).append(r)
        return out

    def shape(rows):
        return sorted((r['kind'], tuple(r['lines']), tuple(r.get('items') or [' '.join(r['source'].split())])) for r in rows)

    old, new = groups(old_rows), groups(new_rows)
    gone = {h: shape(rs) for h, rs in old.items() if h not in new}
    came = {h: shape(rs) for h, rs in new.items() if h not in old}
    for h, sh in gone.items():
        same = [h2 for h2, sh2 in came.items() if sh2 == sh]
        if len(same) == 1 and sum(1 for sh2 in gone.values() if sh2 == sh) == 1:
            for r in old[h]:
                r['function'] = same[0]


def device_changes(repo, since, to=None):
    """The code devices app/ gained and lost between SINCE and TO (default: the repo's working tree), each changed
    file scanned at both revisions: {'files': n, 'fails': the CHECK_FAIL kinds added (D302), 'evident': those in a
    function of the EVIDENCE table, 'notes': the CHECK_NOTE kinds added, 'removed': devices of either set gone}.
    Each device is added_devices' tuple; a device moved to another function is in both an added list and removed."""
    repo = os.path.abspath(repo)
    rng = [since] + ([to] if to else [])
    out, _ = git(repo, 'diff', '--name-status', '-M', '--diff-filter=AMR', *rng, '--', 'app')
    was = {}           # a file renamed between the revisions (D289's file renames) is read at its old path: no new device
    files = []
    for ln in out.splitlines():
        f = ln.split('	')
        if f[0].startswith('R') and len(f) == 3:
            was[f[2]] = f[1]
        if f[-1].lower().endswith(('.cpp', '.h', '.inl')):
            files.append(f[-1])
    known, sizes, _, _, _ = context(classes=False)
    fails, notes, evident, removed = [], [], [], []
    renames = dict(MEMBER_RENAMES, **class_renames(repo, to))
    for rel in files:
        old, rc = git(repo, 'show', f'{since}:{was.get(rel, rel)}', ok=(0, 128))
        old = old if rc == 0 else ''
        if to:
            new, _ = git(repo, 'show', f'{to}:{rel}')
        else:
            with open(os.path.join(repo, rel), encoding='latin-1', newline='') as fh:
                new = fh.read()
        # both sides in retail's class names: a rename between them changes no device's text (C32a)
        old, new = rename_ids(old.replace('\r\n', '\n'), renames), rename_ids(new.replace('\r\n', '\n'), renames)
        o = scan_text(old, rel, known, set(), sizes) if old else []
        n = scan_text(new, rel, known, set(), sizes)
        if old:         # a member renamed in place: its device is the same (as for class renames, C32a)
            follow_renamed_members(o, n, old, new, CHECK_FAIL + CHECK_NOTE)
        follow_renamed_holders(o, n)
        for d in added_devices(o, n, CHECK_FAIL):
            if old and named_in_place(d, old, new):     # a rename adds no code
                continue
            # a device in a function of the EVIDENCE table (a coordinator's call) is the client's own code: a note
            (evident if d[5] and all(evidence_of(r) for r in d[5]) else fails).append(d)
        notes += added_devices(o, n, CHECK_NOTE)
        removed += added_devices(n, o, CHECK_FAIL + CHECK_NOTE)
    return {'files': len(files), 'fails': fails, 'evident': evident, 'notes': notes, 'removed': removed}


def device_line(d):
    """One device of device_changes as text: kind, file and lines, the holding function, the statement."""
    kind, rel, holder, item, cnt, rows = d
    ln = sorted({x for r in rows for x in r['lines']})[:6]
    return f'{kind} {rel}:{",".join(map(str, ln))} {holder}: {item[:110]}' + (f' (x{cnt})' if cnt > 1 else '')


def cmd_check(a):
    """Exit 1 when app/ gained a dead-code device (CHECK_FAIL kinds) between --since and --to (default: the
    repo's working tree); CHECK_NOTE kinds are printed as notes, removed devices are counted."""
    ch = device_changes(a.repo or ROOT, a.since, a.to)
    fails, notes, evident, line = ch['fails'], ch['notes'], ch['evident'], device_line
    for d in evident:
        print('client evidence (EVIDENCE table, not a device): ' + line(d))
    for d in notes:
        print('note (may be the client\'s source; D302 if it holds a budget): ' + line(d))
    for d in fails:
        print('ADDED (D302: no new dead-code budget device): ' + line(d))
    for d in ch['removed']:
        print('removed: ' + line(d))
    print(f'check {a.since}..{a.to or "working tree"}: {ch["files"]} app files changed, {len(fails)} dead-code devices '
          f'added, {len(notes)} notes, {len(ch["removed"])} removed')
    return 1 if fails else 0


def without(text, spans):
    """text with each span blanked on its own lines (line count kept: __LINE__ unchanged)."""
    out, i, touched = [], 0, set()
    for s0, s1 in sorted(spans):
        out.append(text[i:s0])
        out.append(re.sub(r'[^\n]', '', text[s0:s1]))
        touched.add(text.count('\n', 0, s0))
        i = s1
    out.append(text[i:])
    lines = ''.join(out).split('\n')
    for n in touched:               # a line the removal left blank or with a stray space: tidy it
        lines[n] = lines[n].rstrip() if lines[n].strip() else ''
        lines[n] = re.sub(r'^(\t+) +', r'\1', lines[n])         # leading whitespace only (never inside a literal)
    return '\n'.join(lines)


def forms_of(rel, rows):
    """forms_of_text on the tree file rel."""
    raw = open(os.path.join(ROOT, rel), encoding='latin-1', newline='').read()
    return forms_of_text(raw.replace('\r\n', '\n'), rows)


def forms_of_text(text, rows):
    """(text, {form name: (row keys, new text)}) for one file's measurable rows: one form per device (rows sharing
    the same spans, a pragma pair around several functions, are one form); with several, also `all` (every device
    removed). The spans are the scan's, on the text with LF line ends."""
    out, every, by_spans = {}, [], {}
    for k, r in enumerate(rows):
        if r['kind'] not in MEASURABLE or not r.get('spans'):
            continue
        spans = tuple(tuple(s) for s in sorted(r['spans']))
        if spans in by_spans:                  # one pragma pair around several functions: one form, several rows
            out[by_spans[spans]][0].append(row_key(r))
            continue
        name = f"r{k}_{re.sub(r'[^A-Za-z0-9]', '', r['kind'])}_{(r['address'] or 'x').replace('0x', '')}"
        by_spans[spans] = name
        out[name] = ([row_key(r)], without(text, r['spans']))
        every += r['spans']
    if len(out) > 1:
        out['all'] = ([k for v in out.values() for k in v[0]], without(text, list({tuple(s) for s in every})))
    return text, out


def near_misses(scan, meas, led):
    """[(file, spans, rows, near)]: the devices measured free (alone) that apply keeps because a function they sit in
    or hold is not exact; one entry per span set (a pragma pair around several functions is one), near = the not
    exact addresses whose code it may still move."""
    groups = {}
    for r in scan['rows']:
        if r['kind'] in MEASURABLE and r.get('spans'):
            groups.setdefault((r['file'], tuple(tuple(s) for s in sorted(r['spans']))), []).append(r)
    out = []
    for (f, spans), rows in sorted(groups.items()):
        if any((meas.get(row_key(r)) or {}).get('verdict') != 'free' for r in rows):
            continue
        exact = led.get(f) or set()
        near = set()
        for r in rows:
            if r['address'] and int(r['address'], 16) not in exact:
                near.add(r['address'])
            near |= {h for h in r.get('held', []) if int(h, 16) not in exact}
        if near:
            out.append((f, spans, rows, sorted(near)))
    return out


def cmd_nearmiss(a):
    """Each free device kept for a near miss, compiled away with the near miss as trybatch's function: `identical`
    (the near miss's code does not change: the device does nothing there either) or its residue before -> after."""
    import trybatch
    scan, meas, led = load('scan'), load_measures(), ledger()
    refresh(scan, sorted({r['file'] for r in scan['rows'] if r['kind'] in MEASURABLE
                          and (not a.files or r['file'] in a.files)}))
    mine = load('nearmiss', {})
    names = {r['address']: r['function'] for r in scan['rows'] if r['address']}
    todo = [g for g in near_misses(scan, meas, led) if (not a.files or g[0] in a.files)
            and f'{g[0]}|{g[1][0][0]}' not in mine]
    print(f'nearmiss: {len(todo)} devices', flush=True)
    logf = open(os.path.join(WORK, 'nearmiss.log'), 'a', encoding='utf-8')
    for f, spans, rows, near in todo:
        raw = open(os.path.join(ROOT, f), encoding='latin-1', newline='').read().replace('\r\n', '\n')
        new = without(raw, [list(s) for s in spans])
        got = {}
        for addr in near:
            spec = {'hypothesis': f'budget-device audit: a free device; the near miss {addr} without it', 'file': f,
                    'symbol': names.get(addr, ''), 'address': int(addr, 16), 'forms': {'nodevice': [(raw, new)]},
                    'flags': None, 'unit': None}
            args = argparse.Namespace(only=None, no_lease=False, vms=a.vms, slots=False, strict_frame=False, file_check=False, record=None)
            buf = io.StringIO()
            try:
                with contextlib.redirect_stdout(buf):
                    res = trybatch.run_spec(args, spec, 'aud-nm-' + addr[2:], None)['results']
            except SystemExit as e:
                got[addr] = f'error: {str(e)[:80]}'
                continue
            finally:
                logf.write(f'== {f} {addr}{NL}{buf.getvalue()}{NL}')
            b, m = res.get('base', {}), res.get('nodevice', {})
            if 'res' not in b or 'res' not in m:
                got[addr] = 'error: ' + (m.get('error') or b.get('error') or '?')[:80]
            elif m.get('key') is not None and m.get('key') == b.get('key'):
                got[addr] = 'identical'
            else:
                got[addr] = f"residue {b['res']} -> {m['res']}"
        mine[f'{f}|{spans[0][0]}'] = {'file': f, 'rows': [row_key(r) for r in rows], 'near': got,
                                      'identical': all(v == 'identical' for v in got.values())}
        json.dump(mine, open(os.path.join(WORK, 'nearmiss.json'), 'w', encoding='utf-8'), indent=0)
        print(f'{f} ({", ".join(r["function"] for r in rows)[:60]}): ' + ', '.join(f'{k} {v}' for k, v in got.items()),
              flush=True)
    return 0


def apply_sweeps(files, scan, meas):
    """Cut each exact function's holding dead reads to the fewest its count sweep measured with nothing lost (the
    front kept when both sides tie)."""
    led = ledger()
    for f in files:
        rel = f.replace('\\', '/')
        p = os.path.join(ROOT, rel)
        raw = open(p, encoding='latin-1', newline='').read()
        crlf = '\r\n' in raw
        drop = []
        for r in scan['rows']:
            if r['file'] != rel or r['kind'] != 'dead-read' or not r['exact'] or len(r.get('spans') or []) < 2:
                continue
            sw = {k.rsplit('|', 1)[1]: v['verdict'] for k, v in meas.items() if k.startswith('_sweep|' + row_key(r) + '|')}
            best = None
            for form, v in sorted(sw.items(), key=lambda kv: (int(kv[0][1:]), kv[0][0] != 'f')):
                if v in ('free', 'gains'):
                    best = form
                    break
            if best is None or int(r['address'], 16) not in (led.get(rel) or ()):
                continue
            sp, m = sorted(r['spans']), int(best[1:])
            drop += sp[m:] if best[0] == 'f' else sp[:len(sp) - m]
            print(f'apply {rel}: {r["function"]} {r["address"]}: {len(sp)} dead reads -> {m} ({"first" if best[0] == "f" else "last"})')
        if drop:
            new = without(raw.replace('\r\n', '\n'), drop)
            open(p, 'w', encoding='latin-1', newline='').write(new.replace('\n', '\r\n') if crlf else new)
    return 0


def cmd_apply(a):
    """Write each file's measured free set (its `_freeset` verdict free or gains) into the tree, line ends and line
    count kept; prints the comment lines that name the removed devices (reword them by hand)."""
    scan = load('scan') or {'rows': []}
    refresh(scan, sorted({f.replace('\\', '/') for f in a.files}))
    meas = load_measures()
    if a.sweep:
        return apply_sweeps(a.files, scan, meas)
    if a.nearmiss:       # the free devices whose near misses compile to identical code without them
        nm = load('nearmiss', {})
        for f in a.files:
            rel = f.replace('\\', '/')
            keys = {k for v in nm.values() if v['file'] == rel and v['identical'] for k in v['rows']}
            spans = {tuple(s) for r in scan['rows'] if row_key(r) in keys for s in r['spans']}
            if spans:
                p = os.path.join(ROOT, rel)
                raw = open(p, encoding='latin-1', newline='').read()
                new = without(raw.replace('\r\n', '\n'), [list(s) for s in spans])
                open(p, 'w', encoding='latin-1', newline='').write(new.replace('\n', '\r\n') if '\r\n' in raw else new)
                print(f'apply {rel}: {len(keys)} rows ({len(spans)} spans) removed')
        return 0
    for f in a.files:
        rel = f.replace('\\', '/')
        fs = meas.get('_freeset|' + rel)
        if not fs or fs['verdict'] not in ('free', 'gains'):
            print(f'apply {rel}: no free set measured free ({fs["verdict"] if fs else "none"}); skipped')
            continue
        keys = set(fs['rows'])
        rows = [r for r in scan['rows'] if row_key(r) in keys]
        if len(rows) != len(keys):
            print(f'apply {rel}: the scan no longer has every row of the free set (rescan, re-measure); skipped')
            continue
        # only devices of exact functions whose same-file callers it holds are exact too: a free device in a near
        # miss may still be that function's lever (the file check sees exact pairs, not a residue)
        exact = ledger().get(rel) or set()
        keep = [r for r in rows if r['exact'] and not evidence_of(r)
                and all(int(h, 16) in exact for h in r.get('held', []))]
        for r in rows:
            if r not in keep:
                print(f'apply {rel}: kept {r["kind"]} at line {r["lines"][0]} ({r["function"]}: client-evidenced, '
                      f'not exact, or a caller it holds is not)')
        held_back = {tuple(s) for r in rows if r not in keep for s in r['spans']}   # one pragma pair, several rows
        rows = [r for r in keep if not held_back & {tuple(s) for s in r['spans']}]
        if not rows:
            continue
        p = os.path.join(ROOT, rel)
        raw = open(p, encoding='latin-1', newline='').read()
        crlf = '\r\n' in raw
        new = without(raw.replace('\r\n', '\n'), list({tuple(s) for r in rows for s in r['spans']}))
        open(p, 'w', encoding='latin-1', newline='').write(new.replace('\n', '\r\n') if crlf else new)
        print(f'apply {rel}: {len(rows)} devices removed ({", ".join(sorted({r["kind"] for r in rows}))})')
        for r in rows:
            if r.get('comment'):
                print(f'   comment to reword ({r["function"]}): {r["comment"][:110]}')
    return 0


def cmd_forms(a):
    rel = a.file.replace('\\', '/')
    scan = load('scan') or {'rows': []}
    refresh(scan, [rel])
    rows = [r for r in scan['rows'] if r['file'] == rel]
    text, forms = forms_of(rel, rows)
    for name, (keys, new) in forms.items():
        print(name, keys)
        import difflib
        for l in list(difflib.unified_diff(text.splitlines(), new.splitlines(), lineterm='', n=0))[2:12]:
            print('   ', l[:150])
    return 0


def pick_symbols(rows, rel):
    """(address, symbol) candidates for trybatch's per-batch function: the measured rows' (exact and biggest first),
    then the file's exact ledger addresses."""
    rs = sorted((r for r in rows if r['address']), key=lambda r: (-r['exact'], -r['size']))
    out = [(int(r['address'], 16), r['function']) for r in rs]
    out += [(x, '') for x in sorted(ledger().get(rel) or ())]
    seen, got = set(), []
    for x in out:
        if x[0] not in seen:
            seen.add(x[0])
            got.append(x)
    return got[:3]


def freeset_form(rel, rows, meas):
    """{'freeset': (keys, text)}: every device of rel measured `free` alone, removed together (what a source change
    would remove), or {} when fewer than one."""
    free = [r for r in rows if (meas.get(row_key(r)) or {}).get('verdict') == 'free' and r.get('spans')]
    if not free:
        return {}
    raw = open(os.path.join(ROOT, rel), encoding='latin-1', newline='').read().replace('\r\n', '\n')
    spans = list({tuple(s) for r in free for s in r['spans']})
    return {'freeset': ([row_key(r) for r in free], without(raw, spans))}


def sweep_forms(rel, rows, meas):
    """{form: ([row key], text)}: for each holding dead-read row of rel with several reads, the file with only the
    first m (`f<m>`) or the last m (`l<m>`) of its n reads kept, m = 1..n-1 (D272: the count matters, sweep it)."""
    raw = open(os.path.join(ROOT, rel), encoding='latin-1', newline='').read().replace('\r\n', '\n')
    out = {}
    for k, r in enumerate(rows):
        sp = sorted(r.get('spans') or [])
        if r['kind'] != 'dead-read' or len(sp) < 2 or (meas.get(row_key(r)) or {}).get('verdict') != 'holds':
            continue
        for m in range(1, len(sp)):
            out[f'sweep{k}_f{m}'] = ([row_key(r)], without(raw, sp[m:]))
            out[f'sweep{k}_l{m}'] = ([row_key(r)], without(raw, sp[:len(sp) - m]))
    return out


def measure_file(rel, rows, vms, logf, forms=None):
    import trybatch
    if forms is None:
        _, forms = forms_of(rel, rows)
    if not forms:
        return {}
    raw = open(os.path.join(ROOT, rel), encoding='latin-1', newline='').read()
    res, tries = None, 0
    cands = pick_symbols(rows, rel)
    while cands:
        addr, sym = cands[0]
        spec = {'hypothesis': f'budget-device audit: {rel} without each device', 'file': rel, 'symbol': sym,
                'address': addr, 'forms': {n: [(raw.replace('\r\n', '\n'), new)] for n, (_, new) in forms.items()},
                'flags': None, 'unit': None}
        args = argparse.Namespace(only=None, no_lease=False, vms=vms, slots=False, strict_frame=False, file_check=True, record=None)
        buf = io.StringIO()
        try:
            with contextlib.redirect_stdout(buf):
                res = trybatch.run_spec(args, spec, 'aud-' + re.sub(r'\W', '_', os.path.basename(rel)), None)
        except SystemExit as e:
            logf.write(f'{rel} (0x{addr:06X}): {e}{NL}{buf.getvalue()}{NL}')
            res = {'_error': str(e)[:200]}
            if 'no VM leased' in str(e):       # the pool is shared: wait (bounded) and try the same function again
                tries += 1
                if tries > 6:
                    return {'_novm': True}
                time.sleep(90)
                continue
            cands.pop(0)
            continue
        logf.write(f'== {rel}{NL}{buf.getvalue()}{NL}')
        cands.pop(0)
        if 'file_set' in res['results'].get('base', {}):
            break
    if res is None:
        return {'_error': 'no function to measure'}
    if '_error' in res:
        return res
    results = res['results']
    base = results.get('base', {})
    out = {}
    led = ledger().get(rel) or set()
    for name, (keys, _) in forms.items():
        m = results.get(name, {})
        if 'file_lost' not in m or 'file_set' not in base:     # no whole-file result (a compile error)
            v = {'verdict': 'error', 'detail': (m.get('error') or base.get('error') or '')[:160]}
        else:
            lost = [a for s, a in m.get('file_lost', [])]
            gained = [a for s, a in m.get('file_gained', [])]
            v = {'verdict': 'holds' if lost else ('gains' if gained else 'free'), 'mixed': bool(lost and gained),
                 'lost': [f'0x{x:06X}' for x in sorted(set(lost))],
                 'lost_ledger': [f'0x{x:06X}' for x in sorted(set(lost) & led)],
                 'gained': [f'0x{x:06X}' for x in sorted(set(gained))],
                 'base_exact': len(base.get('file_set', ()))}
        v['form'] = name
        if name == 'freeset':
            v['rows'] = keys
            out['_freeset|' + rel] = v
            continue
        if name.startswith('sweep'):
            out['_sweep|' + keys[0] + '|' + name.split('_', 1)[1]] = v
            continue
        for k in keys:
            out.setdefault(k, v) if name == 'all' else out.__setitem__(k, v)
        if name == 'all':
            out['_all|' + rel] = v
    return out


def cmd_measure(a):
    scan = load('scan')
    if not scan:
        raise SystemExit('measure: run `budgetdev.py scan` first')
    kinds = set(a.kinds.split(',')) if a.kinds else set(MEASURABLE)
    tag = ('freeset-' if a.freeset else 'sweep-' if a.sweep else '') + '-'.join(sorted(kinds))
    meas = load_measures()
    mine = load('measure-' + tag, {})          # one file per kind set: parallel runs never overwrite each other
    want = {f.replace('\\', '/') for f in a.files} if a.files else None
    refresh(scan, sorted({r['file'] for r in scan['rows'] if r['kind'] in kinds and r['file'].endswith('.cpp')
                          and (want is None or r['file'] in want)}))     # the spans of the text now, not stale ones
    files = {}
    for r in scan['rows']:
        if r['kind'] in kinds and r.get('spans') and r['file'].endswith('.cpp'):
            files.setdefault(r['file'], []).append(r)
    if a.files:
        want = {f.replace('\\', '/') for f in a.files}
        files = {f: v for f, v in files.items() if f in want}
    if a.freeset:
        files = {f: v for f, v in files.items() if freeset_form(f, v, meas)}
        if not a.redo:
            files = {f: v for f, v in files.items() if '_freeset|' + f not in meas}
    elif a.sweep:
        files = {f: v for f, v in files.items() if sweep_forms(f, v, meas)}
        if not a.redo:
            files = {f: v for f, v in files.items()
                     if not any(k.startswith('_sweep|') and k.split('|')[2] == f for k in meas)}
    elif not a.redo:
        files = {f: v for f, v in files.items() if not all(row_key(r) in meas for r in v)}
    order = sorted(files, key=lambda f: -max((r['size'] for r in files[f] if r['exact']), default=0))
    if a.top:
        order = order[:a.top]
    os.makedirs(WORK, exist_ok=True)
    logp = os.path.join(WORK, f'measure-{tag}.log')
    print(f'measure: {len(order)} files; log {os.path.relpath(logp, ROOT)}', flush=True)
    with open(logp, 'a', encoding='utf-8') as logf:
        for k, rel in enumerate(order, 1):
            got = measure_file(rel, files[rel], a.vms, logf,
                               freeset_form(rel, files[rel], meas) if a.freeset else
                               sweep_forms(rel, files[rel], meas) if a.sweep else None)
            logf.flush()
            mine.update({(f'_all|{tag}|{rel}' if kk.startswith('_all|') else kk): v for kk, v in got.items()
                         if kk not in ('_error', '_novm')})
            if '_error' in got:
                mine[f'_error|{tag}|{rel}'] = {'verdict': 'error', 'detail': got['_error']}
            json.dump(mine, open(os.path.join(WORK, f'measure-{tag}.json'), 'w', encoding='utf-8'), indent=0)
            vs = [v['verdict'] for kk, v in got.items() if not kk.startswith('_') or kk.startswith(('_freeset', '_sweep'))]
            print(f'[{k}/{len(order)}] {rel}: ' + (', '.join(f'{x} {vs.count(x)}' for x in sorted(set(vs))) or
                                                    got.get('_error', 'nothing')), flush=True)
    if order and not a.freeset and not a.sweep and not getattr(a, 'no_nearmiss', False):
        # C13: a device measured free in a not-exact function (or holding one) is not yet 'not needed': its near
        # misses' residue without it, so a removal that worsens one (residue <= NEAR, C5) shows in the table
        cmd_nearmiss(argparse.Namespace(files=list(order), vms=a.vms))
    return cmd_table(a)


# ---------------------------------------------------------------- client evidence and the table

EVIDENCE = {   # (file, function): (evidence kind, client evidence) named by a call (coordinator's, D246) that the
    # scan cannot see. Kinds: 'client bytes' (the dead code's own bytes), 'shape at N sites' (the helper's inlined code
    # repeats at each call site of the client), 'inline rule' (written out, the caller's budget cannot give the client's
    # calls: inlinetrace.py fit), 'compiled' (the written-out forms were compiled and differ), 'shape only' (both readings
    # give the client's object, so nothing but the repeated shape speaks for the helper),
    # 'out of line' (the client keeps the function's own body), 'accessor'
    # (the name in the client's own assert strings), 'library layer' (an STL / shared-header layer, not this file's),
    # 'local static' (a function-local static's guard inlined), 'assert lines' (the client's __LINE__s leave no room for
    # the code at the site)
    ('app/shared/unknown_46c730.cpp', 'Land_Normalize'): ('client bytes',
        "the client's own slot and copy-in bytes (v = s before the length test) at every call site (C9, run 2026-11-19b)"),
    ('app/audio/unknown_431e30.cpp', 'AmbientSoundClass::AmbientSoundClass'): ('client bytes',
        "the client's own inlined Is_Active() (the _Instance test and store at 0x431F61; the same inline in 0x432080 / "
        "0x432610 / 0x4327D0 / 0x4328B0), its result unused (C16, run 2026-12-03-night)"),
    ('app/client/fontsys.cpp', 'FontSys::Reset_Effects'): ('client bytes',
        "the client's own call to Get_Position 0x941E60 at 0x6D5D72, its result unused; removing it loses 0x6D5D40 "
        "(C26, D14, run 2026-12-03-night)"),
    # real calls whose result the client drops (DR, run 2026-12-06, each read with client.py): not dead reads
    ('app/client/starmap_data.cpp', 'StarmapDataClass::Update'): ('client bytes',
        "the client's own call to RadarIconDataClass::Get_Color at 0x7BEA41 and 0x7BEA72"),
    ('app/client/radar_system.cpp', 'RadarSystem::Unknown_7BCA70'): ('client bytes',
        "the client's own virtual call +0x30 (Get_Radius) at 0x7BCB4C"),
    ('app/client/ui_chat_panel.cpp', 'ChatPanelInterface::One_Time', 'dead-read',
     'Buttons[i]->FontStyle->Get_Sort_Level();'): ('client bytes',
        "0x562B93 calls FontStyle slot +0x168 (FontSys vtable 0xAFECB4, via 0x40E09D to "
        "DynamicMeshClass::Get_Sort_Level 0x67E950) and discards the result"),
    ('app/client/ui_attrb_skills.cpp', 'AttributeSkillsInterface::Unknown_54A900'): ('client bytes',
        "the client's own call to Get_Skill_Data at 0x54A92F"),
    ('app/client/meshsnd.cpp', 'MeshSoundClass::Update'): ('client bytes',
        "the client's own virtual call +0xC4 (Is_Playing) at 0x7ED700"),
    ('app/shared/unknown_login_ticket.cpp', 'CharacterTicketClass::Write'): ('client bytes',
        "the client's own calls to LinearBuffer::Get_Pos at 0x8C178F and 0x8C18D9"),
    ('app/shared/unknown_login_ticket.cpp', 'CharacterTicketClass::Read'): ('client bytes',
        "the client's own calls to LinearBuffer::Get_Pos at 0x8C196E and 0x8C1A6D"),
    ('app/client/unknown_6ca0c0.cpp', 'FontSys::Update_Effect'): ('client bytes',
        "the client's own head.Get_Length() / tail.Get_Length() after RANDLETTER's Erase: a whole inlined Get_Length "
        "(empty test, [buffer - 4], strlen, the length stored) at 0x6CA50B-0x6CA52D and 0x6CA7D7-0x6CA7FD, its result "
        "unused (C58, F4, run 2026-12-03-night)"),
    # D24's rows judged real code (C22, T3, run 2026-12-03-day), each checked with client.py
    ('app/client/galaxy_map_robj.cpp', 'Swap_UV'): ('emission order',
        "four swaps in 0x7B3770; written out the bytes are the same, but VC6 then emits GalaxyMapSystemRObj's "
        "??_E thunks before GalaxyMapLineRObj's (the client: 0x7B4670 Line, 0x7B4690 System)"),
    ('app/client/shiputils.cpp', 'Remove_Damage_Objects'): ('shape only',
        "twice in 0x810CF0 and twice in 0x8117D0; written out at the four sites the object is the same"),
    ('app/client/ui_starbase.cpp', 'Unknown_Is_Shown'): ('shape only',
        "once in 0x63A100 and five times in 0x639630, the bit made a bool each time; bool(...) written at the "
        "sites gives the same object"),
    # T3's rows left without evidence (D26, run 2026-12-03-day): Get_Tractor_Target_ID and Get_Ship_ID (one site each,
    # no out-of-line copy, no client name) are marked devices; Get_Slot_Data is the interface's accessor
    ('app/client/ui_slot_data.h', 'Get_Slot_Data'): ('inline rule',
        "the slot interface's +0x98 load at 0x63057C (0x630490), 0x6307E4 (0x6307B0), 0x630990 (0x630980) and "
        "0x6A92DB (0x6A90A0), two files' callers; read directly no budget gives the calls of 0x630490 (inlinetrace.py fit), and "
        "0x630490 and 0x6A90A0 are lost"),
    # DV1 (run 2026-12-09), each read with client.py: galaxy_map_render's container templates are template instances in
    # the object's COMDAT tail (D306) or share one FAIL_IF line across their inlined sites
    ('app/client/galaxy_map_render.cpp', 'Find_Item'): ('out of line', "the client's own copies 0x7B0D70 and 0x7B14A0; inlined elsewhere with one FAIL_IF '!result' "
        "at line 124 in 0x7A8770, 0x7A89A0, 0x7AB6D0, 0x7ACBB0 (twice) and 0x7B0E10"),
    ('app/client/galaxy_map_render.cpp', 'Remove_Item'): ('out of line', "the client's own copy 0x7B1090; its FAIL_IF text 'it == container.end()' (line "
        "152) names the template's parameter, in 0x7A8B70"),
    ('app/client/galaxy_map_render.cpp', 'Clear_Items'): ('out of line', "the client's own copies 0x7B0920, 0x7B0A90 and 0x7B0C00 (one per container)"),
    ('app/client/galaxy_map_render.cpp', 'Find_Nearest'): ('out of line', "the client's own copy 0x7B1270, called from 0x7A7560 and 0x7AAE10"),
    ('app/client/galaxy_map_render.cpp', 'Find_Nearest_Second'): ('out of line', "the client calls 0x7B1270 out of line from 0x7A7560 (0x7A7876); "
        "written out there, 28 pairs of the file are lost"),
    ('app/client/galaxy_map_render.cpp', 'Distance_To_Line'): ('shape at 2 sites',
        "0x7AD850 tests its stack address for NULL (lea ecx,[ebp+8]; test ecx,ecx at 0x7ADACF), the optional output's "
        "test left by inlining; the same length / fallback / cross-product shape in 0x7AD5B0 (exact) (PR #799)"),
    ('app/client/galaxy_map_render.cpp', 'Add_Items'): ('assert line',
        "FAIL_IF '!scene' at line 194 three times in 0x7A6AB0 (0x7A6B5A, 0x7A6BF7, 0x7A6C94); written out no "
        "caller budget gives its calls (inlinetrace.py fit)"),
    ('app/client/galaxy_map_render.cpp', 'Remove_Items'): ('inline rule',
        "written out no caller budget from 1000 to 35000 gives the calls of 0x7A6DD0 (three container loops) "
        "(inlinetrace.py fit)"),
    ('app/client/galaxy_map_render.cpp', 'Remove_Stale_Items'): ('inline rule',
        "written out no caller budget from 1000 to 35000 gives the calls of 0x7A8B70 (three container loops) "
        "(inlinetrace.py fit)"),
    ('app/client/sbase_info.cpp', 'Convert_Room_Type'): ('inline rule',
        "three five-case jump tables in 0x6987A0; written out its calls need a budget of 1508-1556, the caller's "
        "is 1702 or more (inlinetrace.py fit); compiled, 277 rows differ"),
    ('app/client/sbase_info.cpp', 'Convert_Facility_Type'): ('assert lines', "0x6987A0's asserts at 345 and 360 stand 15 "
        "lines apart as in EA's 2002 build (322, 337), whose table has a case less; both builds' calls behind it fit one "
        "source only with the translations as functions"),
    ('app/client/sbase_info.cpp', 'Convert_Booth_Type'): ('assert lines', "the 12 lines between 0x6987A0's asserts at 366 "
        "and 379 do not hold the nine-way table beside the rest; both builds' calls behind it fit one source only with "
        "the translations as functions"),
    ('app/client/sbase_info.cpp', 'Convert_Ambient_Type'): ('assert lines', "new since EA's 2002 build: it takes one line "
        "in the NPC loop (343 to 355 became 366 to 379), and the file grew by 15 between Add_Room and 0x6987A0"),
    ('app/client/sbase_info.cpp', 'Convert_Room_Flags'): ('assert lines', "the 14 lines between 0x6987A0's asserts at 345 "
        "and 360 do not hold nine tests beside the rest; nine results is inferred: of the forms tried the only one whose "
        "calls behind it are the client's in both builds (0x6987A0 exact; 0x6523B0 but for its entry's size)"),
    ('app/client/starmap_pip.cpp', 'StarmapPIPClass::Set_Scale_Mult'): ('assert line',
        "FAIL_IF 'CurMult < WWMATH_EPSILON' at line 1039 in 0x7C0260, 0x7C1120, 0x7C1510 and 0x7C1A90"),
    ('app/client/starmap_pip.cpp', 'StarmapPIPClass::Set_Base_Scale'): ('assert line',
        "FAIL_IF 'CurMult < WWMATH_EPSILON' at line 1069 in 0x7C1510 and 0x7C1B70"),
    ('app/client/ui_talkt.cpp', 'Quit_Talk_Tree'): ('accessor', "the client's FAIL_IF text '!Quit_Talk_Tree(action)' at "
        "0x64D2D5"),
    # skillnam.cpp's SkillNameClass members: a second assert level under SkillNamesDatabase's 'index >= _AllSkills.size()'
    # with the member's own parameter names and unqualified fields
    ('app/client/skillnam.cpp', 'SkillNameClass::Get_Description'): ('accessor', "'level > MAX_SKILL_LEVEL+1' under the database's index assert in 0x8182A0"),
    ('app/client/skillnam.cpp', 'SkillNameClass::Get_Max'): ('accessor', "'(unsigned) char_tmpl >= NUM_CHAR_TEMPLATES' under the index assert in 0x8185C0"),
    ('app/client/skillnam.cpp', 'SkillNameClass::Get_Trainer'): ('accessor', "'(unsigned) char_tmpl >= NUM_CHAR_TEMPLATES' under the index assert in 0x818640"),
    ('app/client/skillnam.cpp', 'SkillNameClass::Get_Range'): ('accessor', "'idx >= Ranges.size()' (the member's field unqualified) under the index assert in 0x818340"),
    ('app/client/skillnam.cpp', 'SkillNameClass::Set_Description'): ('accessor', "'level > MAX_SKILL_LEVEL+1' in the loader 0x817070 (0x8175F3)"),
    ('app/client/skillnam.cpp', 'SkillNameClass::Set_Max'): ('accessor', "'(unsigned) char_tmpl >= NUM_CHAR_TEMPLATES' beside 'max < 0' in 0x817070"),
    ('app/client/skillnam.cpp', 'SkillNameClass::Set_Trainer'): ('accessor', "'(unsigned) char_tmpl >= NUM_CHAR_TEMPLATES' at the trainer sites of 0x817070"),
    ('app/client/galaxy_map_render.cpp', 'New_Item'): ('out of line',
        "the overloads 0x7A9370 and 0x7A93F0 called from 0x7A8B70 (0x7A8E16 / 0x7A8F06); the gate's inlined in "
        "Create_Item 0x7B0E10"),
    # spln_db's save / load helpers are file statics (no incremental-link thunk): the client keeps three out of line,
    # VIDTEST.EXE's 2002 copy of spln_db keeps the rest out of line (FOB, run 2026-12-09; the file's end notes)
    ('app/shared/spln_db.cpp', 'Load_Hermite'): ('out of line',
        "the client's own copy 0x488DC0, called twice from Load_Entry 0x488870"),
    ('app/shared/spln_db.cpp', 'Read_String'): ('out of line',
        "the client's own copy 0x488F20, called from Load_Chunks 0x488500 and Load_Entry 0x488870"),
    ('app/shared/spln_db.cpp', 'Write_String'): ('out of line',
        "the client's own copy 0x488FB0, called from Save 0x484D00"),
    ('app/shared/spln_db.cpp', 'Save_Key_Names'): ('out of line', "VIDTEST.EXE's own copy 0x41F0D0"),
    ('app/shared/spln_db.cpp', 'Save_Linear'): ('out of line', "VIDTEST.EXE's own copy 0x41F320"),
    ('app/shared/spln_db.cpp', 'Save_Color'): ('out of line', "VIDTEST.EXE's own copy 0x41F590"),
    ('app/shared/spln_db.cpp', 'Save_Blend'): ('out of line', "VIDTEST.EXE's own copy 0x41F5B0"),
    ('app/shared/spln_db.cpp', 'Load_Key_Names'): ('out of line', "VIDTEST.EXE's own copy 0x41F830"),
    ('app/shared/spln_db.cpp', 'Load_Curve'): ('out of line', "VIDTEST.EXE's own copy 0x41FC20"),
    ('app/shared/spln_db.cpp', 'Load_Linear'): ('out of line', "VIDTEST.EXE's own copy 0x41FCB0"),
    ('app/shared/spln_db.cpp', 'Load_Color'): ('out of line', "VIDTEST.EXE's own copy 0x41FF00"),
    ('app/shared/spln_db.cpp', 'Load_Blend'): ('out of line', "VIDTEST.EXE's own copy 0x41FFE0"),
    ('app/client/avatar.cpp', 'AvatarClass::Clear_Animation_Queue'): ('out of line',
        "the client's own body at 0x781C50 (no direct callers: its callers inline it, as the comment says)"),
    ('app/client/sbaseview.cpp', 'StarbaseViewClass::Init'): ('accessor',
        "Get_Client() in the client's own assert strings ('!Get_Client()', 'Get_Client()->Get_Mode'); Client read directly in Init loses 0x69B5E0 (2027-01-01)"),
    ('app/client/sclient.cpp', 'SpaceClientClass::Show_Guild_Message'): ('accessor',
        "Is_Active() in the client's own assert strings ('!Is_Active()', '!Get_Interface()->Is_Active()'); the lines.clear() beside them is the client's own erase call at "
        "0x74E037, without it 0x74DFF0 is lost (2027-01-01)"),
    ('app/client/ui_starbase.cpp', 'StarbaseInterface::Change_Avatar_Room'): ('library layer',
        "the vector insert inlined with std::_Construct 0x644B50 called out of line (0x63CFB0); push_back(entry) loses 0x63CF30 and 0x644B50 (2027-01-01)"),
    ('app/common/effect_description.cpp', 'Replace_Tag'): ('library layer',
        "over std::string::replace 0x834650, called out of line from Replace_Value 0x8331E0 and Fill_Values 0x8335D0; written out at both sites (size_type or iterator replace) loses 0x8331E0 0x8335D0 "
        "0x8348B0 (2027-01-01)"),
    # DV2's rows (run 2026-12-09), each read with client.py
    ('app/common/udpconn.cpp', 'CordMgrTask::Get_Mgr'): ('client bytes',
        "the client's own call to Get_Instance (j_ 0x408A71) at 0x82DF40, its result unused, then Mgr read from "
        "0xBF16C0"),
    ('app/common/effect_description.cpp', 'Set_Values'): ('assert',
        "one assert 'strings.size() == values.size()' (0xBA9500, line 0x13E) at both inlined copies in 0x8342A0 "
        "(0x83445A, 0x8344D1): one helper with parameters strings / values"),
    ('app/packets/pkverbrequest.cpp', 'Read_Verbs'): ('compiled',
        "in 0x8AF150 and twice in 0x8AFD10; written out 9 and 181 rows differ"),
    ('app/packets/pkchatproxy.cpp', 'Read_Strings'): ('inline rule',
        "0x87AE80 calls string's constructor (cost 44) in the first list and expands it in the second: no budget "
        "gives both in one body (inlinetrace.py fit); the other packets' lists 0x87B930 on are written out, and "
        "the helper loses them"),
    ('app/shared/unknown_46c730.cpp', 'LandClass::Unknown_473780'): ('client bytes',
        "the client's own dist: kept on the x87 stack, fadd [0xAE7964] (2.0f) each step at 0x4739B0, popped at "
        "the loop's end; without it 0x473780 is lost (5 rows fewer)"),
    ('app/shared/unknown_46c730.cpp', 'LandClass::Compute_Horizon_Row_Down'): ('client bytes',
        "the client's own dist: fadd [0xAE7964] (2.0f) each step at 0x473DEA, popped at the loop's end; without it "
        "0x473BC0 is lost"),
    ('app/shared/attrib_dir.cpp', 'AttributeDirectory::Detach_Mod'): ('out of line',
        "the comment names the client's own AttribModIterator::operator= 0x4D7D50 (exact, out of line), not a device"),
    ('app/client/ui_pda_equip.cpp', 'PDAEquipInterface::Clear_Mounts'): ('out of line',
        "the client's own Clear_Mounts 0x5D2EB0 (exact): the comment says its plain clear() is the source, not a device"),
    ('app/common/manufacturing_defs.cpp', 'operator|='): ('inline rule',
        "written out no caller budget from 1000 to 35000 gives the calls of 0x845AA0 (the enum's |=; C++ needs an "
        "operator into an enum) (inlinetrace.py fit)"),
    ('app/client/ui_friends.cpp', 'FriendsInterface::Unknown_590E50', 'dead-store'): ('client bytes',
        "the client stores strlen's result to its own frame slot [esp+0x10] at 0x590EB5 and never reads it; without the local 0x590E50 is lost (2027-01-01)"),
    ('app/client/ui_playeropt.cpp', 'PlayerOptionsInterface::Unknown_5DA0D0', 'dead-store'): ('client bytes',
        "the client stores strlen's result to its own frame slot [esp+0x10] at 0x5DA135 and never reads it; without the local 0x5DA0D0 is lost (2027-01-01)"),
    ('app/wwudp/cordcon.cpp', 'CordCon::examinePacket', 'dead-store'): ('client bytes',
        "the client's own payload total: frame slot [esp+0x20] zeroed at 0x851736, the clipped len (esi) added at "
        "0x8518DF-0x8518E7, no other reference; removing it loses 0x8514D0 (PR #728, 2026-12-16)"),
    ('app/client/gd_buffgadg.cpp', 'BuffGadgetClass::Update_Info', 'dead-store'): ('client bytes',
        "the client walks the elements (0x66632D-0x66633C, stride 0x30) with the count's body optimised away; without the counter 0x6661F0 is lost (2027-01-01)"),
    ('app/shared/unknown_login_data.h', 'operator='): ('client bytes',
        "TicketDigestClass's self test and 5-dword copy inlined in CharacterTicketClass's assignment 0x8C16F0 "
        "(cmp edi, esi; je; rep movsd at 0x8C1744)"),
    # DU1 (run 2026-12-09, coordinator's call): Duration's member-wise copies, measured by full verifies
    ('app/shared/duration.h', 'operator='): ('compiled',
        "the implicit copy changes 12 functions in 7 of 13 units (0x737960, 0x4A6380, 0x4FF390 reread the source "
        "after the store), the implicit copy constructor 5 in 2 more; a full verify loses 24 (DU1)"),
    # DV5 (run 2026-12-09): the inline-helper rows' audit. 'assert line': the helper's own assert / FAIL_IF, inlined
    # in exact callers, pushes a __LINE__ outside every caller's body (the code sat in its own body there)
    ('app/shared/damtype.cpp', 'Get_Info'): ('assert line',
        "FAIL_IF 'dam_type < 0' (line 96), 'dam_type >= DAMTYPE_COUNT' (97) and G_ASSERT 'info' (102) inlined with the "
        "same lines in all nine getters 0x49D7D0-0x49DF70 (exact)"),
    ('app/common/effect_description.cpp', 'Set_Values'): ('assert line',
        "G_ASSERT 'strings.size() == values.size()' with line 318 at both inlined sites in 0x8342A0 (exact)"),
    ('app/shared/kv_util.cpp', 'Make_Section'): ('assert line',
        "G_ASSERT 'base' / 'append' / 'section' with lines 45-47 in 0x4BB0E0 (exact), whose header is line 180"),
    ('app/client/ui_verb.cpp', 'Verb_Type'): ('accessor',
        "the client's assert text 'Verb_Type(verb) == (VerbEnum) event'; inlined at 5 sites of 0x658430, 0x659010, "
        "0x6591F0, 0x659240 (exact)"),
    ('app/dbgmgr/dbgmgr.cpp', 'Get_Allocate_Count'): ('accessor',
        "the client's assert text 'Get_Allocate_Count() == Get_Free_Count()' in 0x509EB0 (exact; no class named)"),
    ('app/dbgmgr/dbgmgr.cpp', 'Get_Free_Count'): ('accessor',
        "the client's assert text 'Get_Allocate_Count() == Get_Free_Count()' in 0x509EB0 (exact; no class named)"),
    ('app/client/camctrl_pland.cpp', 'Unknown_Rotate'): ('compiled',
        "the same nine-product rotation twice in 0x794A90; written out 50 rows differ (two forms): the client "
        "builds the returned Vector3"),
    ('app/client/gutter_data.cpp', 'Pick_Justify'): ('shape only',
        "the 0.6 / 0.4 hysteresis test three times in 0x7B63C0; written out (three forms) the object is the same"),
    ('app/client/viewbttn.cpp', 'Is_Cockpit_Moving'): ('compiled',
        "the Cpit NULL test and +0x144's setne twice in 0x6B58A0: a bool result; written out 36 rows differ (two "
        "forms)"),
    ('app/common/recustomization_cost.cpp', 'Color_Moved'): ('shape only',
        "the three-component 0.0001 test four times in 0x8494C0; written out the object is the same"),
    ('app/common/recustomization_cost.cpp', 'Metal_Changed'): ('shape only',
        "the metal / colour test four times in 0x8494C0; written out the object is the same"),
    ('app/common/unknown_verb.cpp', 'Find_Code'): ('shape only',
        "the table search twice in 0x84C470; two for loops written out give the same object"),
    ('app/packets/pkchatproxy.cpp', 'Write_Strings'): ('shape only',
        "the count and string loop twice in Encode 0x87B3E0; written out in two blocks the object is the same"),
    ('app/packets/pkchatproxy.cpp', 'Get_Size_Strings'): ('shape only',
        "the size loop twice in Get_Data_Size 0x87B5A0; written out with a size of its own per list the object is "
        "the same"),
    ('app/packets/pkverbrequest.cpp', 'Write_Verbs'): ('inline rule',
        "in 0x8AF550 and twice in 0x8AFF40; written out 0x8AFF40's calls need a budget of 1296-2256, the caller's "
        "is 1000 (inlinetrace.py fit); compiled, 84 rows differ"),
    ('app/packets/pkverbrequest.cpp', 'Append_Verbs'): ('inline rule',
        "written out no caller budget from 1000 to 35000 gives the calls of 0x8AF6D0 and 0x8B0150 (the 256-byte "
        "name buffer loop) (inlinetrace.py fit)"),
    ('app/shared/kv_acc_time.cpp', 'Round_Tenths'): ('shape only',
        "the __int64 + 0.5 rounding twice in 0x4B13C0 and 0x4B14B0, once in 0x4B1660 and 0x4B16B0; written out "
        "the object is the same"),
    ('app/shared/symbol_substitution.cpp', 'Find_Unescaped_Dollar'): ('inline rule',
        "written out no caller budget from 1000 to 35000 gives the calls of 0x4FD3B0 (the search loop twice) "
        "(inlinetrace.py fit)"),
    ('app/client/sbaseview.cpp', 'StarbaseViewClass::Fast_Allocation_Count'): ('out of line',
        "the same bucket sum's own copy 0x53F250 (FastAllocatorGeneral::Get_Fast_Allocation_Count, frameint.cpp), "
        "inlined in 0x6A1180 (exact)"),
    ('app/shared/kv_encoder.cpp', 'Type_Name'): ('library layer',
        "the per-type name KVPairTemplateClass<Matrix3D> / <AccelClass>::Get_Type_Name return (0x4B2740 / 0x4B3460, "
        "exact, thunk-named), one of strconv_lib.h's Type_Name family; the literals sit beside 'Vector3' in .rdata"),
    ('app/common/pal_mgr.cpp', 'Sample_Palette'): ('shape only',
        "the clamp and texel read in 0x8488A0 and 0x848A10; written out the object is the same"),
    ('app/client/frameint.cpp', 'FrameTimerInt::Build_Memory_Statistics'): ('client bytes',
        "0x53EB00 (exact) calls the sums 0x53F200 / 0x53F250, StringClass 0x53F1C0 and += 0x510BE0 out of line in the "
        "statistics block while the FPS block after it inlines the same functions: the block is one inline level deeper"),
    # Both helpers are EA's (docs/progress.md, 2026-12-22 afternoon, #819). The individual controls are in #863.
    ('app/shared/enbassetmgr.cpp', 'Munge_Render_Obj_Name', 'inline-helper'): ('client bytes',
        "0x48B220 calls _strlwr at 0x48B35F and pushes '#%s!%gH%gS%gV%g' at 0x48B396 for sprintf, the scale + HSV "
        "form of Zero Hour's W3DAssetManager.cpp (#819). Expanding this site alone also matches"),
    ('app/shared/enbassetmgr.cpp', 'Munge_Texture_Name', 'inline-helper'): ('shape at 4 sites',
        "_strlwr then sprintf with '#%s!H%gS%gV%g' at 0x48B937, 0x48CC3C, 0x48D00F and 0x48ED47 (format pushes). "
        "Expanding the three source calls puts 0x48C590 before 0x48C500, reversing the client's order (#863)"),
    # DEV, run 2026-12-09-day (item 0b (a)): helpers whose inlined code is the same at every call site of exact
    # client functions, and rows that name no device
    ('app/shared/px.cpp', 'Overlap'): ('compiled',
        "the corner test at Set_Corners 0x44C900's four sites: written out its calls need a budget of 2166-2206, "
        "the caller's is 2882 (inlinetrace.py fit); the box test in 0x44BFC0 / 0x44C2E0 / 0x44C520 / 0x44C690 is "
        "shape only (written out the object is the same)"),
    ('app/shared/px.cpp', 'Move'): ('inline rule',
        "four times in 0x44C900; written out its calls need a budget of 2170-2210, the caller's is 2882 "
        "(inlinetrace.py fit); one site written out loses clear() and 24 rows"),
    ('app/shared/px.cpp', 'Notify_Once'): ('inline rule',
        "written out no caller budget from 1000 to 35000 gives the calls of 0x44C900 (the lower_bound + insert at "
        "five sites) (inlinetrace.py fit)"),
    ('app/shared/px.cpp', 'PxBoxAccess::Enter'): ('inline rule',
        "twice in 0x44C900; written out its calls need a budget of 2704-2744, the caller's is 2882 "
        "(inlinetrace.py fit); compiled, 21 rows differ and clear() is lost"),
    ('app/shared/px.cpp', 'PxBoxAccess::Exit'): ('inline rule',
        "twice in 0x44C900; written out its calls need a budget of 2704-2744, the caller's is 2882 "
        "(inlinetrace.py fit); compiled, 21 rows differ and clear() is lost"),
    ('app/shared/px_wrapper.cpp', 'Is_Close'): ('compiled',
        "the Vector3 test: written out in 0x456900 76 rows differ; the float one in 0x456B60 is shape only "
        "(written out the object is the same)"),
    ('app/common/unknown_835040.cpp', 'Or_Bits'): ('shape only',
        "0x8357C0 loads High before it stores Low: the two came by reference; reference locals in place give the "
        "same object, the members themselves do not"),
    ('app/common/unknown_835040.cpp', 'operator|='): ('inline rule',
        "written out no caller budget from 1000 to 35000 gives the calls of 0x835390 (the enum's |=; C++ needs an "
        "operator into an enum) (inlinetrace.py fit)"),
    ('app/common/game_action_validity.cpp', 'operator|='): ('inline rule',
        "written out no caller budget from 1000 to 35000 gives the calls of 0x83D290 and 0x83CA30 (the enum's |=; "
        "C++ needs an operator into an enum) (inlinetrace.py fit)"),
    ('app/client/cpacket.cpp', 'StarbaseAvatarUpdatePacketClass::Process_Packet', 'dead-store'): ('source (D303)',
        "room is read: `(room = starbase->Room) != Room`, a named result, not a dead store (the scan misses an assignment "
        "used as a value); without the local 0x73A9F0 is lost (2027-01-01)"),
    ('app/shared/signal_base.h', '', 'class-view'): ('not a view',
        "SignalBaseClass::CallbackClass, a nested class (the RTTI scope of MemberCallback, vtable 0xAEDB58), not "
        "callback_manager.h's global CallbackClass (vtable 0xAEAA08): the name test ignores the scope"),
    ('app/shared/callback_manager.h', '', 'class-view'): ('not a view',
        "the global CallbackClass (vtable 0xAEAA08), not unknown_signalbase.h's nested SignalBaseClass::CallbackClass"),
    ('app/shared/attrib_dir_collective.h', '', 'class-view'): ('not a view',
        "AttribDirCollective::MemberCallbackClass, a nested class (vtable 0xAEC344), not timer_manager.h's global "
        "MemberCallbackClass<T, F, A> template (table 0xAEA9F8)"),
    ('app/shared/timer_manager.h', '', 'class-view'): ('not a view',
        "the global MemberCallbackClass<T, F, A> template (table 0xAEA9F8), not AttribDirCollective's nested "
        "MemberCallbackClass (vtable 0xAEC344)"),
    ('app/shared/auxdata/name.cpp', 'Wildcard'): ('client data',
        "one local static, guard 0xBE3B28 and value 0xBE3B24 with one atexit 0x4AD870, shared by 0x4AD500, 0x4AD610, "
        "0x4AD6F0 and 0x4AD7D0: one inline function's static (Match 0x4AD7D0 alone compiles the same with it in place)"),
    ('app/client/ui_option_font.cpp', 'OptionFontInterface::One_Time', 'dead-read'): ('client bytes',
        "the client's unwind map of 0x5CC9D0 keeps a NULL-action state (4 -> 0) for the compiled-out block's "
        "RefCountPtr local (OptionSliderInterface::One_Time hides a track the same way): the source had the block"),
    # G1, run 2026-12-13 (section 4 G): rows of the register settled by the client's own code
    ('app/client/starmap_pip.cpp', 'Delete_Labels'): ('inline rule',
        "twice in 0x7C2850, ??_G 0x7C2D00 and erase called there; written out its calls need a budget of "
        "1000-1182, the caller's is 1410 or more (inlinetrace.py fit); through the client's own 0x7C2280 ??_G "
        "(cost 50) gets 52 and goes in, 44 rows differ"),
    ('app/client/cpacket.cpp', 'Lag_Add'): ('inline rule',
        "0x733DC0 and 0x734130 store the count and then load +0x10CC again: the compiler took them for aliases, "
        "so they came by reference (as members, 1 to 37 rows differ over 25 forms); with reference locals in "
        "place 0x734130's calls need a budget of 1898-1970, the caller's is 2086 or more (inlinetrace.py fit)"),
    ('app/client/unknown_6ca0c0.cpp', 'FontSys::Update_Effect', 'dead-read'): ('client bytes',
        "the client's own head / tail Get_Length() statements: a whole Get_Length (empty test, [buffer - 4], strlen, the "
        "length stored) at 0x6CA50B-0x6CA52D and 0x6CA7D7-0x6CA7FD; without both the full verify loses 0x6CA0C0 "
        "(trybatch's 'not needed' did not hold)"),
    ('app/client/avatar.cpp', 'AvatarClass::Clear_Walk_Paths'): ('client bytes',
        "both clear() calls emit code in 0x7885D0 (exact): the first calls the iterator's ++ 0x78A7F0 and erase "
        "0x78A730, the second inlines the erase; two real statements, no dead code"),
    ('app/client/ui_starbase.cpp', 'StarbaseInterface::Update_Symbol_Chat_Choice'): ('out of line',
        "the layer is the client's own StarbaseInterface::Find_Avatar (its body at 0x63D280, no caller), inlined here"),
    ('app/client/ui_starbase.cpp', 'StarbaseInterface::Update_Leaving_Avatars'): ('out of line',
        "the layer is the client's own StarbaseInterface::Find_Avatar (its body at 0x63D280, no caller), inlined here"),
    ('app/shared/unknown_46c730.cpp', 'Corner_Horizon_Scale'): ('client data',
        "two copies of the scale in 0x470F80 (exact), each read at eight sites (fmul [0xAE9AD0] / [0xAE9ACC]): VC6 "
        "folds equal float literals, so each is its own function-local static"),
    ('app/shared/unknown_46c730.cpp', 'Edge_Horizon_Scale'): ('client data',
        "two copies of the scale in 0x470F80 (exact), each read at eight sites (fmul [0xAE9AD0] / [0xAE9ACC]): VC6 "
        "folds equal float literals, so each is its own function-local static"),
    ('app/client/cpacket.cpp', 'Is_Chat_Event_Flag_Set'): ('inline rule',
        "five times in 0x73B150; written out its calls need a budget of 7104-7352, the caller's is 7688 "
        "(inlinetrace.py fit); compiled, 101 rows or more differ"),
    ('app/client/html/htmlview.cpp', 'Get_Colorref'): ('compiled',
        "the three strtoul reads of #RRGGBB at eight sites of 0x7710D0; written out 1,518 rows differ and a "
        "library copy is lost (three forms)"),
    ('app/shared/auxdata/permstr.cpp', 'Create_Table'): ('client strings',
        "the asserts' line numbers 63 / 76 put the table's creation in its own definition above PermStringInit's "
        "constructor (line 224), inlined there (0x4AE1E0, exact)"),
    ('app/shared/auxdata/permstr.cpp', 'Destroy_Table'): ('client strings',
        "the assert's line number 85 puts the table's release in its own definition above PermStringInit's "
        "destructor (line 229)"),
    ('app/shared/unknown_474530.cpp', 'Set_Decoration_Surface'): ('compiled',
        "Set_Shader + Set_Material for the trees and the shadows in 0x474B30; written out 48 rows differ"),
    ('app/client/ui_starbase.cpp', 'StarbaseInterface::Process_Input', 'dead-read'): ('client bytes',
        "the client calls 0x69CBE0 itself (0x638754): a statement that emits code, not a dead read"),
    ('app/client/ui_starbase.cpp', 'StarbaseInterface::Activate_Target', 'dead-read'): ('client bytes',
        "the client calls 0x69CBE0 itself (0x63B847 and 0x63B906): a statement that emits code, not a dead read"),
    ('app/client/ui_starbase.cpp', 'StarbaseInterface::Place_Own_Avatar', 'dead-read'): ('client bytes',
        "the client calls 0x69CBE0 itself (0x63BFBF): a statement that emits code, not a dead read"),
    ('app/client/ui_starbase.cpp', 'StarbaseInterface::Place_Own_Avatar_At_Bone', 'dead-read'): ('client bytes',
        "the client calls 0x69CBE0 itself (0x63C384 and 0x63C399): a statement that emits code, not a dead read"),
    ('app/client/ui_starbase.cpp', 'StarbaseInterface::Check_Door_Exit', 'dead-read'): ('client bytes',
        "the client calls 0x69CBE0 itself (0x63FDF8): a statement that emits code, not a dead read"),
    ('app/client/co.cpp', 'ClientObjectClass::Update_Damage_Decals', 'dead-read'): ('not a device',
        "the comment's 'dead' says there is none: the loops' Is_Changed calls are real statements"),
    ('app/client/ui_registration.cpp', 'RegistrationInterface::Unknown_5F89F0'): ('client bytes',
        "the test before pop_back() is a statement that emits code in 0x5F89F0 (exact); EA's 2002 client has the same "
        "body at 0x5D0CE0 but for member offsets (match2002.py diff)"),
    ('app/client/tasks/settings_store.h', ''): ('not a device',
        "the comment on Settings_Accessor only says that this scan reads Get_* calls as dead reads"),
    # e02, run 2027-01-01: read in retail and in EA's 2002 client side by side (match2002.py)
    ('app/client/ui_registration.cpp', 'Selected_Number'): ('inline rule',
        "written out no caller budget from 1000 to 35000 gives the calls of 0x5FBD30 (the bounds test, c_str() "
        "and atoi at four sites; once in 0x5F9460, 2002's 0x5D1710) (inlinetrace.py fit)"),
    ('app/client/cpacket.cpp', 'Group_Status'): ('inline rule',
        "0x73B150 calls string's range constructor 0x73F680 (cost 65) and then expands ~WWProfileSampleClass "
        "(53): no budget gives both in one body (inlinetrace.py fit); 2002's 0x6E4041 calls the constructor too"),
    ('app/client/html/htmlview.cpp', 'Compare_Token'): ('inline rule',
        "55 sites in 0x7710D0: written out their calls need a budget of 12184-12264, the caller's is 15322 (inlinetrace.py "
        "fit); Wstring::get called, strcmp inlined, at each tag and attribute test of 0x7710D0 (exact; 2002's 0x713DF0 is the same "
        "code); strcmp(token.get(), text) written at the sites gives 1,312 unequal instructions against either build "
        "(trybatch, 2027-01-01)"),
    ('app/client/html/htmlview.cpp', 'Blend_Pixel_32'): ('client data',
        "one pair of statics, 0xC41550 / 0xC41554, written at all four blends of 0x7778E0 (exact): one function's locals, "
        "inlined four times; 2002's 0x71A600 is the same body"),
    ('app/client/html/htmlview.cpp', 'Blend_Pixel_16'): ('client data',
        "one pair of statics, 0xC4153C / 0xC4154C, written at all four blends of 0x777EE0 (exact): one function's locals, "
        "inlined four times; 2002's 0x71AC00 is the same body"),
    ('app/shared/symbol_substitution.cpp', 'Is_Escaped'): ('inline rule',
        "const string::at 0x4FD950 called out of line in both searches of 0x4FD3B0; written out no caller budget "
        "from 1000 to 35000 gives that (inlinetrace.py fit); 2002's 0x4ED360 has neither the test nor the 38 "
        "lines the three helpers fill"),
    ('app/shared/symbol_substitution.cpp', 'Unescape_Symbols'): ('client bytes',
        "string::erase(iterator) 0x4E2A00 called out of line at 0x4FD69B in 0x4FD3B0 (exact), where VC6 inlines it without "
        "the layer; 2002's 0x4ED360 has neither the loop nor the 38 lines the three helpers fill"),
    ('app/client/option.h', 'Get_Instance'): ('accessor',
        "the getter of the client's own Set_Instance 0x7F1840 (the instance 0xBE8B38); the comment's 'dead read' "
        "says there is none"),
    ('app/shared/definition_auto_ptr.h', 'operator='): ('class semantics',
        "the pair of the user copy constructor (both re-acquire through Set): the implicit memberwise copy would "
        "share Pointer without an Acquire; no instance calls it in the client"),
    # the written copies that do have callers (run 2027-01-01-day, rul): where the body lies or what it does rules the
    # implicit operator= out
    ('app/shared/accel.cpp', 'AccelClass::operator='): ('client bytes',
        "0x498FD0 copies Current first, out of the declaration order, and lies among accel.cpp's functions, which never "
        "use it"),
    ('app/common/lego_identifier.cpp', 'LegoBoneNameClass::operator='): ('emission order',
        "0x843E80 lies among its own file's functions, not with the objects that use it first (0x6E7810 on)"),
    ('app/shared/unknown_login_ticket.cpp', 'CharacterTicketClass::operator='): ('client bytes',
        "0x8C16F0 tests for self-assignment; the implicit one does not"),
    ('app/shared/auxdata/name.cpp', 'AuxDataName::operator='): ('client bytes',
        "0x4AD460 loops up to Count instead of copying the whole array"),
    ('app/shared/attrib_dir.cpp', 'AttributeDirectory::ModIterator::operator='): ('client bytes',
        "0x4D7D50 copies through Clone"),
    ('app/packets/pktask.cpp', 'PacketSectorInfo::operator=', 'copy-operator'): ('emission order',
        "the implicit operator gives the bytes of 0x8A8970 too, but VC6 emits it early, out of the client's order "
        "(emitorder.py), and 0x8AA280 is lost (msr, 2027-01-01)"),
    ('app/client/fontmanager.cpp', 'FontGroup::Unknown_6D0A70', 'copy-operator'): ('not a device',
        "the comment describes the implicit operator= the function uses"),
    ('app/shared/attrib_dir.cpp', 'AttributeDirectory::Detach_Mod', 'copy-operator'): ('not a device',
        "the comment names ModIterator::operator=, which has its own row"),
}


HELD = {   # (file, function): a device with no client evidence that stays, because removing it loses exact pairs
}

# The client never calls these operator= bodies. VC6 emits an implicit operator= only in an object that uses it (52 of the
# client's 55 implicit ones have a caller), so a body without a caller was written by hand (run 2027-01-01-day, rul).
UNCALLED_COPIES = {'0x466A40', '0x47FC90', '0x4917C0', '0x4A49C0', '0x4A71A0', '0x4A7DC0', '0x4B9340', '0x6B75C0',
                   '0x6B8650', '0x6B9850', '0x6D9A50', '0x6E00C0', '0x6E2740', '0x83F7E0', '0x84E230', '0x8A8750'}


def evidence_of(r):
    """Client evidence that supports keeping a device's form, from the row alone (empty: source unproven)."""
    # A source-specific entry covers only the recorded statements, including their count.
    key = (r['file'], r['function'], r['kind'], r.get('source'))
    if key in EVIDENCE:
        return '%s: %s' % EVIDENCE[key]
    if (r['file'], r['function'], r['kind']) in EVIDENCE:      # one kind of device in the function (DV3)
        return '%s: %s' % EVIDENCE[(r['file'], r['function'], r['kind'])]
    if (r['file'], r['function']) in EVIDENCE:
        return '%s: %s' % EVIDENCE[(r['file'], r['function'])]
    if r['kind'] == 'inline-helper' and r.get('instances'):
        return "the client's named out-of-line instance%s of %s at %s" % (
            's' if len(r['instances']) > 1 else '', r['function'], ', '.join(r['instances'][:6]))
    # a one-line struct's operator has no class in its name, and its address is another function's of the same comment
    if r['kind'] == 'copy-operator' and r.get('exact') and r.get('address') and '::' in r['function']:
        text = f"the client's own out-of-line operator= at {r['address']} (exact)"
        return text + '; nothing calls it, so it is not the implicit one' if r['address'] in UNCALLED_COPIES else text
    return ''


NEAR = 10       # C5: a residue at or under this is a near miss a removal must not worsen


def near_hosts(r, exact):
    """The not-exact client functions a device sits in or holds (its residue may move though no pair does)."""
    out = set()
    if r.get('address') and int(r['address'], 16) not in exact:
        out.add(r['address'])
    out |= {h for h in r.get('held') or [] if int(h, 16) not in exact}
    return sorted(out)


def nearmiss_by_row():
    """{row key: {address: 'identical' | 'residue a -> b' | 'error: ..'}} from `nearmiss`'s results."""
    out = {}
    for v in (load('nearmiss', {}) or {}).values():
        for k in v.get('rows', []):
            out.setdefault(k, {}).update(v.get('near') or {})
    return out


def near_status(r, hosts, got):
    """(status, {address: result}) of a device measured free (no pair lost) whose host is not exact (C13): the
    residue each near miss has without it, `worsens near miss` when one at or under NEAR (C5) grows."""
    parts, worse, todo = [], [], []
    for h in hosts:
        v = got.get(h)
        if v is None:
            todo.append(h)
            continue
        parts.append(f'{h} {v}')
        m = re.match(r'residue (\d+) -> (\d+)', v)
        if m and int(m.group(1)) <= NEAR and int(m.group(2)) > int(m.group(1)):
            worse.append(h)
    s = 'no pair lost (device not needed for pairs); not exact: ' + (', '.join(parts) or '-')
    if todo:
        s += '; residue unmeasured for ' + ' '.join(todo) + ' (`budgetdev.py nearmiss`)'
    if worse:
        s += '; worsens near miss ' + ' '.join(worse) + ' (C5: keep, mark)'
    return s, {h: got.get(h, 'unmeasured') for h in hosts}


def marked_cell(r):
    m = r.get('marked')
    if not m:
        return '-'
    return (m['kind'] + (' holds ' + ' '.join(m['holds'][:4]) if m['holds'] else ''))[:60].replace('|', '/')


def held_index(rows):
    """{address: [holder]}: each client function a layer / helper / pragma row (or a D302 mark) holds, with the
    rows that hold it (`kind file:line function`)."""
    out = {}
    for r in rows:
        hs = set(r.get('held') or []) if r['kind'] in HOLDER_KINDS else set()
        hs |= set((r.get('marked') or {}).get('holds') or [])
        for h in hs:
            out.setdefault(h, []).append(f"{r['kind']} {r['file']}:{r['lines'][0]} {r['function'] or '-'}")
    return {a: sorted(set(v)) for a, v in sorted(out.items())}


def cmd_table(a):
    scan = load('scan') or {'rows': []}
    meas = load_measures()
    rows = []
    sweeps = {}
    for k, v in meas.items():
        if k.startswith('_sweep|'):
            rk, form = k[len('_sweep|'):].rsplit('|', 1)
            sweeps.setdefault(rk, {})[form] = v['verdict']
    reg = register_measures()           # the committed register's measurements, by the device's text
    allexact = context(classes=False)[3]
    nms = nearmiss_by_row()
    carried = 0
    for r in scan['rows']:
        n = len(r.get('spans') or [])
        r = {k: v for k, v in r.items() if k not in ('spans', 'items')}
        m = meas.get(row_key(r))
        rm, rsw = reg.get(text_key(r), (None, None))
        if not m and rm:
            m = rm
            carried += 1
        if m:
            r['measure'] = m
        sw = sweeps.get(row_key(r))
        if sw:       # the fewest reads (kept from the front / the back) with which the file loses nothing
            r['sweep'] = {'reads': n, **{side: min([int(f[1:]) for f, v in sw.items() if f[0] == side[0]
                                                     and v in ('free', 'gains')], default=None)
                                         for side in ('first', 'last')}}
        elif rsw and r.get('measure') is rm:
            r['sweep'] = rsw
        ev = evidence_of(r)
        if m and m['verdict'] == 'holds':
            r['status'] = 'budget-held, ' + ('client-evidenced: ' + ev if ev else 'source unproven')
        elif m and m['verdict'] == 'free' and near_hosts(r, allexact):
            r['status'], r['nearmiss'] = near_status(r, near_hosts(r, allexact), nms.get(row_key(r)) or {})
        elif m and m['verdict'] in ('free', 'gains'):
            # pairs never see the unwind map or the object's order (0x5CC9D0: no pair lost, 117,000 image bytes lost)
            r['status'] = ('no pair lost, kept, client-evidenced: ' + ev if ev else 'both exact (device not needed)') \
                if m['verdict'] == 'free' else 'device costs pairs'
        elif m:
            r['status'] = 'measure failed'
        elif ev:
            r['status'] = 'client-evidenced: ' + ev
        elif (r['file'], r['function']) in HELD:
            r['status'] = 'budget-held, source unproven: ' + HELD[(r['file'], r['function'])]
        elif r['kind'] in MEASURABLE:
            r['status'] = 'unmeasured'
        else:
            r['status'] = 'unmeasured (not mechanically removable)'
        rows.append(r)
    rows.sort(key=lambda r: (KINDS.index(r['kind']), -r['exact'], -r['size'], r['file'], r['lines'][0]))
    summ = {}
    for r in rows:
        s = summ.setdefault(r['kind'], {'rows': 0, 'exact': 0, 'measured': 0, 'holds': 0, 'free': 0, 'gains': 0,
                                        'error': 0, 'evidenced': 0, 'marked': 0})
        s['rows'] += 1
        s['marked'] += bool(r.get('marked'))
        s['exact'] += r['exact']
        if 'measure' in r:
            s['measured'] += 1
            s[r['measure']['verdict']] += 1
            s['evidenced'] += r['status'].startswith(('budget-held, client', 'no pair lost, kept, client'))
    held = sorted({(r['file'], x) for r in rows if r.get('measure', {}).get('verdict') == 'holds'
                   for x in r['measure'].get('lost_ledger', [])})
    freesets = {k.split('|', 1)[1]: v for k, v in meas.items() if k.startswith('_freeset|')}
    index = held_index(rows)
    summary = {'rows': len(rows), 'kinds': summ, 'held_pairs': len(held), 'functions_held': len(index),
               'freesets': {f: {'verdict': v['verdict'], 'rows': len(v.get('rows', [])), 'lost': v.get('lost', []),
                                'gained': v.get('gained', [])} for f, v in sorted(freesets.items())}}
    with open(OUT_JSON, 'w', encoding='utf-8', newline='\n') as f:
        head = json.dumps({'summary': summary, 'held_index': index}, indent=1, sort_keys=True)
        f.write(head[:-2] + ',\n "rows": [\n')
        f.write(',\n'.join('  ' + json.dumps(r, sort_keys=True) for r in rows))
        f.write('\n ]\n}\n')
    md = ['# Budget devices', '',
          'Generated by `tools/re/budgetdev.py` (never edit by hand): every function of app/ held by a VC6 inline-budget '
          'device (dead reads, `#pragma auto_inline`, user-written copy operators, invented inline layers, class views, '
          'interim forwarders, statement order), and for the mechanically removable kinds the file compiled without the '
          'device (trybatch.py --file-check). The kinds and verdicts are in the tool\'s docstring; rows in '
          'budget-devices.json.', '',
          f"Rows: {len(rows)}. Ledger pairs a measured device holds: {len(held)}.", '',
          '| Kind | Rows | In exact functions | Measured | Holds pairs | Not needed | Costs pairs | Failed | Client-evidenced | Marked (D302) |',
          '|---|---|---|---|---|---|---|---|---|---|']
    for k in KINDS:
        if k in summ:
            s = summ[k]
            md.append(f"| {k} | {s['rows']} | {s['exact']} | {s['measured']} | {s['holds']} | {s['free']} | {s['gains']} "
                      f"| {s['error']} | {s['evidenced']} | {s['marked']} |")
    md += ['', '## Measured', '', '| Kind | File | Function | Address | Size | Lines | Verdict | Pairs lost without it | Marked |',
           '|---|---|---|---|---|---|---|---|---|']
    for r in rows:
        if 'measure' in r:
            m = r['measure']
            md.append(f"| {r['kind']} | {r['file']} | {r['function'][:40]} | {r['address'] or '-'} | {r['size']} | "
                      f"{', '.join(map(str, r['lines'][:6]))} | {r['status']} | {' '.join(m.get('lost', [])[:8]) or '-'} | {marked_cell(r)} |")
    swept = [r for r in rows if r.get('sweep')]
    if swept:
        md += ['', '## Count sweeps (holding dead-read rows with several reads: the fewest kept with nothing lost)', '',
               '| File | Function | Address | Reads | Fewest kept, first | Fewest kept, last |', '|---|---|---|---|---|---|']
        md += [f"| {r['file']} | {r['function'][:40]} | {r['address'] or '-'} | {r['sweep']['reads']} | "
               f"{r['sweep']['first'] or 'all'} | {r['sweep']['last'] or 'all'} |" for r in swept]
    if freesets:
        md += ['', '## Free sets (per file, every device measured not needed alone, removed together)', '',
               '| File | Devices | Verdict | Lost | Gained |', '|---|---|---|---|---|']
        md += [f"| {f} | {len(v.get('rows', []))} | {v['verdict']} | {' '.join(v.get('lost', [])) or '-'} | "
               f"{' '.join(v.get('gained', [])) or '-'} |" for f, v in sorted(freesets.items())]
    md += ['', '## Unmeasured, by kind (exact functions first; every row is in the .json)', '',
           '| Kind | File | Function | Address | Size | Lines | Found, or its evidence | Marked |', '|---|---|---|---|---|---|---|---|']
    for r in rows:
        if 'measure' not in r:
            md.append(f"| {r['kind']} | {r['file']} | {r['function'][:40].replace('|', '/')} | {r['address'] or '-'}"
                      f"{'' if r['exact'] else ' (not exact)'} | {r['size']} | {', '.join(map(str, r['lines'][:6]))} | "
                      f"{(r['found'][:60] if r['status'].startswith('unmeasured') else r['status']).replace('|', '/')} | {marked_cell(r)} |")
    if index:
        md += ['', '## Functions held by a layer, helper or pragma (by address; every holder is a row above)', '',
               '| Function held | Held by |', '|---|---|']
        md += [f"| {a} | {'; '.join(h.replace('|', '/') for h in hs)} |" for a, hs in sorted(index.items())]
    with open(OUT_MD, 'w', encoding='utf-8', newline='\n') as f:
        f.write(NL.join(md) + NL)
    print(f'table: {len(rows)} rows, {sum(s["measured"] for s in summ.values())} measured ({carried} from the '
          f'committed register), {sum(s["marked"] for s in summ.values())} marked, {len(index)} functions held by '
          f'layers / helpers / pragmas; '
          f'{sum(s["holds"] for s in summ.values())} hold pairs ({len(held)} ledger pairs), '
          f'{sum(s["free"] for s in summ.values())} not needed; {os.path.relpath(OUT_MD, ROOT)}')
    near = [r for r in rows if r.get('nearmiss')]
    if near:
        print(f'table: of the not needed, {len(near)} sit in or hold a not-exact function (C13): '
              f'{sum("worsens near miss" in r["status"] for r in near)} worsen a near miss (residue <= {NEAR}, C5), '
              f'{sum("unmeasured" in r["status"] for r in near)} residue unmeasured (`budgetdev.py nearmiss`)')
    return 0


# ---------------------------------------------------------------- eaxscan (TL2, 2026-12-09)
# The accessor-into-eax pattern (builders DV7 / DV8): where the client calls a member function on an object read
# from a member, a one-member inline accessor shows as `mov R,[B+off]` then `mov ecx,R` (R not ecx: the value lands
# in another register first), while a direct `->M->f()` read loads ecx straight (`mov ecx,[B+off]`).

EAX_LOAD = re.compile(r'^(e[abds][xip]|e[ds]i|ebp)\s*,\s*(?:dword ptr )?\[(e\w\w)(?:\s*([+-])\s*(0x[0-9a-f]+|\d+))?\]$')
EAX_GAP = 4                 # instructions allowed between the load and `mov ecx,R` (none touching R or ecx)


def eax_hits(ins_list):
    """[(hit address, R, base register, offset, call target or None)] of `mov R,[B+off]` .. `mov ecx,R` in
    ins_list ([(address, mnemonic, op_str)]); R not ecx, B not esp / ebp (no frame slots)."""
    out = []
    for i, (va, mn, op) in enumerate(ins_list):
        if mn != 'mov':
            continue
        m = EAX_LOAD.match(op.strip())
        if not m or m.group(1) in ('ecx', 'esp', 'ebp') or m.group(2) in ('esp', 'ebp'):
            continue
        r, base = m.group(1), m.group(2)
        off = int(m.group(4), 0) if m.group(4) else 0
        if m.group(3) == '-':
            continue
        for j in range(i + 1, min(i + 2 + EAX_GAP, len(ins_list))):
            _, mn2, op2 = ins_list[j]
            if mn2 == 'mov' and re.fullmatch(r'ecx\s*,\s*' + r, op2.strip()):
                call = None
                for k in range(j + 1, min(j + 8, len(ins_list))):
                    if ins_list[k][1] == 'call':
                        call = ins_list[k][2].strip()
                        break
                    if re.search(r'\becx\b|\bcx\b|\bcl\b', ins_list[k][2]) and ins_list[k][1] != 'push':
                        break
                out.append((va, r, base, off, call))
                break
            dest = op2.split(',')[0].strip()
            if (mn2 not in ('cmp', 'test', 'push') and re.fullmatch(r'%s|ecx|cx|cl|ch|%s|%sl|%sh'
                                                                     % (r, r[1:], r[1], r[1]), dest)) \
                    or mn2 in ('call', 'ret', 'pop', 'xchg') or mn2.startswith('j'):     # R or ecx written
                break
    return out


def offset_names(off):
    """Member-name spellings that carry offset off (Unknown14, Unknown_14, field_14, unk14, m_14, Unknown0014)."""
    h = '%X' % off
    return re.compile(r'^(?:Unknown|Unk|unk|field|Field|m|Member)_?0*(%s|%s)$' % (h, h.lower()))


def member_at(ix, klass, name, off, cache):
    """True when klass's declaration of member name says offset off: its name (Unknown14) or a `+0x14` /
    `0x14` comment on its declaration line."""
    if offset_names(off).match(name):
        return 'name'
    path = os.path.join(ROOT, klass.path)
    if path not in cache:
        try:
            cache[path] = io.open(path, encoding='latin-1').read().split('\n')
        except OSError:
            cache[path] = []
    pat = re.compile(r'\b%s\s*(?:\[[^\]]*\]\s*)*[;,=].*//.*?(?:\+|@|\b)0x0*%X\b' % (re.escape(name), off), re.I)
    for ln in cache[path][max(0, klass.line - 1):]:
        if pat.search(ln):
            return 'comment'
    return None


def source_reads(A, ix, path, s, d, cls):
    """[(offset in s, expression, class or None, member, how)] of every direct member read in the function
    (accessorsites' read finder, without its accessor filter)."""
    sig_start, body_open, body_close = d[0], d[2], d[3]
    rv = A.Resolver(ix, s, path, cls, sig_start, body_close, s)
    body = s[body_open:body_close]
    out = []
    for m in re.finditer(r'(->|\.)\s*([A-Za-z_]\w*)', body):
        a = body_open + m.start()
        if A.LVALUE_AFTER.match(s[body_open + m.end():body_open + m.end() + 6]):
            continue
        if m.group(1) == '.' and a > 0 and s[a - 1].isdigit():
            continue
        st = A.expr_before(s, a)
        e = s[st:a].strip()
        if not e:
            continue
        base, how = rv.expr_type(e, st)
        out.append((a, e, base, m.group(2), how or 'lexical'))
    if cls:
        for m in re.finditer(r'(?<![\w.>:~])([A-Za-z_]\w*)\b', body):
            name = m.group(1)
            if name in A.KEYWORDS:
                continue
            k, mt = ix.member(cls, name)
            if not mt:
                continue
            a = body_open + m.start()
            if A.LVALUE_AFTER.match(s[body_open + m.end():body_open + m.end() + 6]):
                continue
            if A.local_type(s[sig_start:body_close], name, a - sig_start):
                continue
            out.append((a, 'this', cls, name, 'this'))
    return out


def eax_candidates(A, ix, reads, off, cache):
    """[(read, klass declaring the member, how the offset was known, accessor names)] of the reads at offset off."""
    out = []
    for r in reads:
        a, e, base, name, how = r
        if base:
            k, _ = ix.member(base, name)
            ks = [k] if k else []
        else:
            ks = [k for cn in ix.classes for k in ix.classes[cn] if name in k.members]
            if len(ks) > 3:
                ks = [k for k in ks if offset_names(off).match(name)][:3]
        for k in ks:
            why = member_at(ix, k, name, off, cache)
            if why:
                accs = [x[1] for x in ix.accessors(base or k.name, name, A_PATH_ANY, ('', '&', 'Peek'))] if base else []
                out.append((r, k, why, accs))
                break
    return out


A_PATH_ANY = 'app/x.h'      # accessors visible from a header path: every header's


def eax_targets(a):
    """[(address int, file or None)] to scan: the register's rows (and the functions they hold), --all: every
    NOT EXACT app function too; --address: those only."""
    if a.address:
        return [(int(x, 16), None) for x in a.address.split(',')]
    reg = json.load(io.open(OUT_JSON, encoding='utf-8'))
    out = {}
    for r in reg['rows']:
        if r.get('address'):
            out.setdefault(int(r['address'], 16), r.get('file'))
        for h in (r.get('marked') or {}).get('holds') or []:
            out.setdefault(int(h, 16), None)
        for h in r.get('held') or []:
            if isinstance(h, str) and h.startswith('0x'):
                out.setdefault(int(h, 16), None)
    if a.all:
        sys.path.insert(0, os.path.join(ROOT, 'tools'))
        import progress
        src = progress.Src(None)
        tab = progress.Tables(src)
        located, _ = progress.locate_notexact(tab, progress.Sets(src))
        for va in located:
            f = (tab.app_funcs.get(va) or {}).get('file')
            out.setdefault(va, f.replace('\\', '/') if f else None)
    return sorted(out.items())


def cmd_eaxscan(a):
    import accessorsites as A
    from clientimage import DEFAULT_CLIENT, ClientImage
    import client as C
    img = ClientImage(DEFAULT_CLIENT)
    names = C.Names(img)
    starts = names.starts()
    import bisect
    ix = A.build_index(ROOT)
    loc_cache, decl_cache = {}, {}
    rows = []
    nfun = nhit = 0
    for va, f in eax_targets(a):
        i = bisect.bisect_right(starts, va)
        end = starts[i] if i < len(starts) else va + 0x400
        ins = [(x.address, x.mnemonic, x.op_str) for x in img.disasm(va, min(end - va, 0x10000))]
        hits = eax_hits(ins)
        nfun += 1
        if not hits:
            continue
        found = A.locate(ROOT, '0x%X' % va, f, loc_cache) or (A.locate(ROOT, '0x%X' % va, None, loc_cache) if f else [])
        reads, fname, path, s = [], names.of(va) or '?', None, None
        if found:
            path, fname, d = found[0]
            text, s = loc_cache[path]
            cls = '::'.join(fname.split('::')[:-1]).split('::')[-1] if '::' in fname else None
            if cls and cls not in ix.classes:
                rc = ix.resolve_name(cls)
                cls = rc if rc in ix.classes else None
            reads = source_reads(A, ix, path, s, d, cls)
        for (hva, r, base, off, call) in hits:
            nhit += 1
            cands = eax_candidates(A, ix, reads, off, decl_cache) if reads else []
            callee = ''
            if call:
                m = re.fullmatch(r'0x([0-9a-f]+)', call)
                callee = (names.of(int(m.group(1), 16)) or call) if m else call
            row = {'address': '0x%X' % va, 'function': fname, 'file': path, 'hit': '0x%X' % hva, 'register': r,
                   'base': base, 'offset': '0x%X' % off, 'call': callee, 'candidates': []}
            seen = set()
            for (rd, k, why, accs) in cands:
                key = (k.name, rd[3], s.count('\n', 0, rd[0]))
                if key in seen:
                    continue
                seen.add(key)
                row['candidates'].append({'member': '%s::%s' % (k.name, rd[3]), 'expression': rd[1], 'how': rd[4],
                                          'offset_from': why, 'line': s.count('\n', 0, rd[0]) + 1,
                                          'accessors': accs})
            rows.append(row)
    out = io.StringIO()
    out.write('# budgetdev.py eaxscan: `mov R,[B+off]` .. `mov ecx,R` (R not ecx) in client.exe, with the source\'s '
              'direct reads at that offset\n')
    out.write('# function\tfile\thit\tload\toffset\tcall\tcandidate member\tsource line\texpression\taccessor\n')
    for row in rows:
        load = 'mov %s,[%s+%s]' % (row['register'], row['base'], row['offset'])
        lead = '%s %s\t%s\t%s\t%s\t%s\t%s' % (row['address'], row['function'], row['file'] or '-', row['hit'], load,
                                              row['offset'], row['call'] or '-')
        if not row['candidates']:
            out.write(lead + '\t-\t-\t-\t-\n')
        for c in row['candidates']:
            out.write(lead + '\t%s (%s, %s)\t%d\t%s\t%s\n' % (c['member'], c['how'], c['offset_from'], c['line'],
                                                             c['expression'], ', '.join(c['accessors']) or 'none'))
    withc = sum(1 for r in rows if r['candidates'])
    summary = ('eaxscan: %d functions, %d hits in %d functions, %d hits with a source read at the offset'
               % (nfun, nhit, len(set(r['address'] for r in rows)), withc))
    out.write('# ' + summary + '\n')
    if a.out:
        io.open(a.out, 'w', encoding='utf-8').write(out.getvalue())
    else:
        sys.stdout.write(out.getvalue())
    if a.json:
        json.dump(rows, open(a.json, 'w'), indent=1)
    print(summary)
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    sub.add_parser('scan')
    f = sub.add_parser('forms')
    f.add_argument('file')
    m = sub.add_parser('measure')
    m.add_argument('files', nargs='*')
    m.add_argument('--top', type=int, default=0, help='only the N files with the biggest held exact function')
    m.add_argument('--vms', type=int, default=2, help='VMs per file batch (trybatch --vms)')
    m.add_argument('--kinds', help='comma list of kinds to measure (default: ' + ','.join(MEASURABLE) + ')')
    m.add_argument('--redo', action='store_true', help='measure files already measured again')
    m.add_argument('--no-nearmiss', action='store_true', help='skip the near-miss residue of the devices measured '
                   'free in (or holding) a not-exact function (C13: run by default after a plain measure)')
    m.add_argument('--sweep', action='store_true',
                   help="each holding dead-read row's count swept: only its first / last m of n reads kept")
    m.add_argument('--freeset', action='store_true',
                   help='per file, every device measured free alone removed together (the source change to make)')
    sub.add_parser('table')
    c = sub.add_parser('check')
    c.add_argument('--since', required=True, help='the revision to compare with (e.g. the merge base)')
    c.add_argument('--to', help='the revision to check (default: the working tree)')
    c.add_argument('--repo', help='the git tree (default: this tool\'s)')
    p = sub.add_parser('apply')
    p.add_argument('files', nargs='+')
    p.add_argument('--sweep', action='store_true', help='cut holding dead reads to the fewest the count sweep kept')
    p.add_argument('--nearmiss', action='store_true', help='remove the free devices `nearmiss` found identical')
    n = sub.add_parser('nearmiss')
    n.add_argument('files', nargs='*')
    n.add_argument('--vms', type=int, default=2)
    e = sub.add_parser('eaxscan', help='the accessor-into-eax pattern in the client, mapped to source reads')
    e.add_argument('--all', action='store_true', help='also every NOT EXACT app function')
    e.add_argument('--address', help='comma list of function addresses (instead of the register)')
    e.add_argument('--out', help='write the table here (default: printed)')
    e.add_argument('--json', help='rows as json')
    a = ap.parse_args(argv)
    return {'scan': cmd_scan, 'forms': cmd_forms, 'measure': cmd_measure, 'table': cmd_table, 'apply': cmd_apply,
            'nearmiss': cmd_nearmiss, 'check': cmd_check, 'eaxscan': cmd_eaxscan}[a.cmd](a)


if __name__ == '__main__':
    raise SystemExit(main())
