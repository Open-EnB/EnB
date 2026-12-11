#!/usr/bin/env python3
"""Every uncalled app function of client.exe, each with a verdict (UC1, 2026-12-11).

    python tools/re/uncalled.py [--out DIR] [--objs DIR...] [--no-cache] [--seed N] [--results GLOB] [--publish]

The app region (objmatch's 0x401000-0x8C1B50) holds 19,887 verified function starts (clientimage.py's, D27).
Retail links /OPT:NOREF with incremental linking, so a function every caller inlined keeps its out-of-line copy
(workflow.md: VC6 auto-inlines a same-file non-inline function by its own IL size). A function is uncalled when
  - no decoded call / jmp / jcc rel32 or rel8 anywhere in .text (library code included) reaches it or its thunk,
  - no .reloc HIGHLOW site anywhere in the image holds its address or its thunk's (client.exe has .reloc, so
    this is the complete list of absolute references: vtables, jump tables, EH / unwind tables, function-pointer
    tables, push imm),
  - and the function before it does not fall through into it.
FX1's test (unref.py's raw byte scan: any E8 / E9 byte, any unaligned dword) is computed too and diffed.

Verdicts, tested in this order:
  referenced       FX1's test called it uncalled, the precise test finds a reference (the site is the evidence)
  inlined          its masked body (zerocaller.py's tokens: registers / stack masked, frame and ret dropped) is
                   found in order in another function: hosts of the same our-file / class / +-40 starts, and
                   (3+ weighty tokens) any app function holding its rarest weighty tokens. The body's bucket by
                   weighty tokens must have a displaced-window null under NULL_MAX, else the row stays `dead` with
                   the hit as a note. A host whose source spells the body out (does not name the function) makes
                   the lead `inlined-spelled`; a host holding a D302 device (budget-devices.json) `device`.
  twin             no inline copy, but another function has the same masked body (call targets masked too), or a
                   neighbour of about its length matches it both ways at 0.95 (a sibling, not a host)
  dead             nothing: kept by /OPT:NOREF only. `ours-calls` when our objects (build/*/obj relocations from
                   another COMDAT) or, for an undecorated name, our source calls it: our caller differs.
Lead outcomes: --results GLOB (default the main tree's .work/run-2026-12-11b/result_*.tsv) merges the builders' per-lead
results (called / device-removed / kept-spelled / not-a-match) into the rows; --publish writes the tracked, generated
docs/data/uncalled.tsv (address, size, name, file, status, verdict, lead, outcome, hosts, evidence); the counts by
verdict x outcome print first. A spelled lead is not reported when the host calls the function directly or through one
same-file callee; a device is cited only when budget-devices.json's row still matches its source line.
Our status: exact (ledger in_tree / ambiguous), not-exact (a `// 0xADDR` line in our tree), missing.

Writes DIR/uncalled.tsv (one row per uncalled function and per FX1-only row), DIR/leads.tsv (inlined-spelled,
device and ours-calls rows by our .cpp file, ranked by the hosts' / callers' not-exact bytes), a cache
(decode.pickle); prints the controls, the null rates and the counts by verdict and by status.
DIR defaults to the main tree's .work/uncalled. Our objects default to the main tree's build/{app,wlib,wnet}/obj
(they may be older than HEAD). Tests: test_uncalled.py (no VM).
"""
import argparse
import bisect
import collections
import csv
import glob
import json
import os
import pickle
import random
import re
import struct
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))

APP_LO, APP_HI = 0x401000, 0x8C1B50
LOCAL = 40              # starts each side that count as the function's neighbourhood
STRONG = 0.9            # matched part of the body's weight for an inline hit
NULL_MAX = 0.10         # a bucket whose displaced-window null exceeds this asserts no `inlined`
MAX_BODY = 400          # tokens: bigger bodies are not tried as inline copies
MAX_HOSTS = 60          # global candidate hosts per body
VERSION = 5
CONTROL = 0x63C4B0      # ui_starbase's former helper device Unknown_Show_Ship (FX1): inlined in its 3 callers
CONTROL_HOSTS = {0x6366A0, 0x640360, 0x6415B0}
FX1_COUNT = 2214


def main_tree():
    try:
        common = subprocess.check_output(['git', 'rev-parse', '--git-common-dir'], cwd=ROOT,
                                         stderr=subprocess.DEVNULL).decode().strip()
        common = common if os.path.isabs(common) else os.path.join(ROOT, common)
        return os.path.normpath(os.path.join(common, '..'))
    except Exception:
        return ROOT


# ---------------------------------------------------------------------------------------------- image
def reloc_sites(img):
    """Every HIGHLOW (type 3) site of .reloc as a VA."""
    if '.reloc' not in img.sections:
        return []
    s, e, r = img.section('.reloc')
    return parse_reloc(img.data[r:r + (e - s)], 0x400000)


def parse_reloc(d, base):
    out, o = [], 0
    while o + 8 <= len(d):
        page, size = struct.unpack_from('<II', d, o)
        if size < 8:
            break
        for i in range((size - 8) // 2):
            w = struct.unpack_from('<H', d, o + 8 + 2 * i)[0]
            if w >> 12 == 3:
                out.append(base + page + (w & 0xFFF))
        o += size
    return out


BRANCH = re.compile(r'^(call|jmp|j[a-z]+|loop\w*)$')


def decode(img, starts, thunks):
    """{start: dict(tokens, branches [(site, target)], last (mnemonic, end))} for every start, by a linear sweep
    from the start to the next start (tokens up to int3 padding; branches past it too)."""
    import zerocaller as Z
    out = {}
    tt = set(thunks)
    for i, s in enumerate(starts):
        if s in tt:
            continue
        end = starts[i + 1] if i + 1 < len(starts) else s + 0x400
        toks, br, last, va, body = [], [], None, s, True
        while va < end:
            n = None
            for ins in img.disasm(va, end - va):
                n = ins.address + ins.size
                m = ins.mnemonic
                if m == 'int3':
                    body = False        # padding: the body's tokens end; branches after it still count
                    continue
                if BRANCH.match(m) and re.fullmatch(r'0x[0-9a-f]+', ins.op_str):
                    br.append((ins.address, int(ins.op_str, 16), m))
                if body and m != 'nop':
                    t = Z.token(m, ins.op_str, lambda a: thunks.get(a, a))
                    if t:
                        toks.append(t)
                    last = (m, n)
            va = (n if n is not None and n > va else va) + (0 if n is not None and n >= end else 1)
            if n is not None and n >= end:
                break
        out[s] = dict(tokens=toks, branches=br, last=last)
    return out


# ---------------------------------------------------------------------------------------------- our tree
ADDR_LINE = re.compile(r'^\s*//\s*0x([0-9A-Fa-f]{6})\b')
ADDR_ANY = re.compile(r'//.*?\b0x([0-9A-Fa-f]{6})\b')
DEF = re.compile(r'(\w+)::(~?\w+)\s*\(')


def device_row_ok(r):
    """(ok, why): does budget-devices.json's row still match the source line it cites? The committed register goes
    stale (files move, lines shift): the cited line must hold the row's first source snippet, or a D302 / pragma
    mark for the comment / pragma kinds, and when the line says `holds 0x...` the register's address list must be
    among them."""
    rel, lines = r.get('file') or '', r.get('lines') or []
    path = os.path.join(ROOT, rel)
    if not lines or not os.path.exists(path):
        return False, 'stale register: %s:%s not found' % (rel, lines[0] if lines else '?')
    text = file_lines(ROOT, rel)
    if lines[0] > len(text):
        return False, 'stale register: %s:%d beyond the file' % (rel, lines[0])
    line = text[lines[0] - 1]
    snippet = re.sub(r'\s+', ' ', (r.get('source') or '').split(';;')[0]).strip()[:30]
    flat = re.sub(r'\s+', ' ', line)
    if not ((snippet and snippet in flat) or 'D302' in line or ('#pragma' in line and snippet.startswith('#pragma'))):
        return False, 'stale register: %s:%d does not hold %r' % (rel, lines[0], snippet)
    m = re.search(r'holds ((?:0x[0-9A-Fa-f]+[ ,/]*)+)', line)
    held = {x.upper().replace('0X', '0x') for x in ((r.get('marked') or {}).get('holds') or [])}
    if m and held:
        said = {'0x' + x.upper() for x in re.findall(r'0x([0-9A-Fa-f]+)', m.group(1))}
        if not held & said:
            return False, 'stale register: %s:%d holds %s, not %s' % (rel, lines[0], ' '.join(sorted(said)), ' '.join(sorted(held)))
    return True, ''


_CALLEES = {}


def callee_texts(root, rel, txt):
    """The texts of the same-file definitions a host's text calls (one level): [(name, text)]."""
    if rel not in _CALLEES:
        idx = collections.defaultdict(list)
        for n, line in enumerate(file_lines(root, rel), 1):
            if line[:1] in ('', ' ', '\t', '/', '#', '{', '}'):
                continue
            mm = re.match(r'^[\w\s\*&<>:,~]*?(?:\w+::)?(~?\w+)\s*\(', line)
            if mm and not line.rstrip().endswith(';'):
                idx[mm.group(1)].append(n)
        _CALLEES[rel] = idx
    out = []
    for name in sorted(set(re.findall(r'(?<![\w])(~?\w+)\s*\(', txt))):
        if name in ('if', 'while', 'for', 'switch', 'return', 'sizeof'):
            continue
        for n in _CALLEES[rel].get(name, [])[:3]:
            out.append((name, function_text(root, rel, n)))
    return out


def source_index(root):
    """({address: (path, line)} of `// 0xADDR` comment lines in app/ .cpp files (the definition follows),
    {address: path} of header declarations naming an address, {(class, member): [(path, line)]} definitions)."""
    defs, decls, by_name = {}, {}, collections.defaultdict(list)
    for path in glob.glob(os.path.join(root, 'app', '**', '*.*'), recursive=True):
        ext = os.path.splitext(path)[1].lower()
        if ext not in ('.cpp', '.h', '.inl'):
            continue
        rel = os.path.relpath(path, root).replace('\\', '/')
        with open(path, encoding='latin-1') as f:
            lines = f.read().split('\n')
        for n, text in enumerate(lines, 1):
            m = ADDR_LINE.match(text)
            if m and ext == '.cpp':
                va = int(m.group(1), 16)
                defs.setdefault(va, (rel, n))
            elif ext != '.cpp':
                for a in ADDR_ANY.findall(text):
                    decls.setdefault(int(a, 16), rel)
            if ext == '.cpp' and text[:1] not in ('', ' ', '\t', '/', '#', '{', '}'):
                for c, mem in DEF.findall(text.split('//')[0]):
                    by_name[(c, mem)].append((rel, n))
    return defs, decls, by_name


_TEXT = {}


def file_lines(root, rel):
    if rel not in _TEXT:
        with open(os.path.join(root, rel), encoding='latin-1') as f:
            _TEXT[rel] = f.read().split('\n')
    return _TEXT[rel]


def function_text(root, rel, line):
    """The definition from LINE to the first `}` at column 0, comments dropped."""
    text = file_lines(root, rel)
    b = line - 1
    while b < len(text) - 1 and not text[b].startswith('}'):
        b += 1
    return '\n'.join(re.sub(r'//.*', '', s) for s in text[line - 1:b + 1])


def defined_name(root, rel, line):
    """(class, member) of the definition after a `// 0xADDR` line."""
    text = file_lines(root, rel)
    for s in text[line:line + 6]:
        m = DEF.search(s.split('//')[0])
        if m:
            return m.group(1), m.group(2)
        m = re.match(r'^[\w\s\*&<>:,]*?\b(\w+)\s*\(', s)
        if m and not s.startswith((' ', '\t', '/')):
            return '', m.group(1)
    return '', ''


def coff_refs(path):
    """(defined function names {name: section}, references [(name, from-section's first symbol)]) of one object."""
    with open(path, 'rb') as f:
        d = f.read()
    if len(d) < 20:
        return {}, []
    _, nsec, _, symoff, nsym, opt = struct.unpack_from('<HHIIIH', d, 0)
    strtab = symoff + nsym * 18
    syms, i = {}, 0
    first = {}
    funcs = {}
    while i < nsym:
        raw, value, sec, typ, cls, naux = struct.unpack_from('<8sIhHBB', d, symoff + i * 18)
        if raw[:4] == b'\0\0\0\0':
            o = strtab + struct.unpack_from('<I', raw, 4)[0]
            name = d[o:d.index(b'\0', o)].decode('latin-1')
        else:
            name = raw.rstrip(b'\0').decode('latin-1')
        syms[i] = name
        if sec > 0 and (typ & 0xF0) == 0x20:
            funcs.setdefault(name, sec)
            first.setdefault(sec, name)
        i += 1 + naux
    refs = []
    for k in range(nsec):
        h = 20 + opt + 40 * k
        nrel_off = struct.unpack_from('<I', d, h + 24)[0]
        nrel = struct.unpack_from('<H', d, h + 32)[0]
        if not struct.unpack_from('<I', d, h + 36)[0] & 0x20:
            continue        # code sections only (.debug$F, .xdata and vtables are not calls)
        for j in range(nrel):
            _, si, _ = struct.unpack_from('<IIH', d, nrel_off + 10 * j)
            n = syms.get(si)
            if n:
                refs.append((n, first.get(k + 1, d[h:h + 8].rstrip(b'\0').decode('latin-1')), k + 1))
    return funcs, refs


def object_calls(objdirs):
    """{decorated name: [(object, referencing COMDAT's first function or section name)]}, references from a
    section other than the name's own; and {decorated name: object} of definitions."""
    calls, where = collections.defaultdict(list), {}
    for od in objdirs:
        for p in glob.glob(os.path.join(od, '*.obj')):
            try:
                funcs, refs = coff_refs(p)
            except (struct.error, ValueError):
                continue
            obj = os.path.basename(p)
            for n in funcs:
                where.setdefault(n, obj)
            for n, frm, sec in refs:
                if n in funcs and funcs[n] == sec:
                    continue
                if n != frm:
                    calls[n].append((obj, frm))
    return calls, where


# ---------------------------------------------------------------------------------------------- matching
def weight(body):
    return sum(w for _, w in body)


def heavy(body):
    import zerocaller as Z
    return [t for t, w in body if w == Z.HEAVY]


def bucket(h):
    return 'h0' if h == 0 else 'h1-2' if h < 3 else 'h3-5' if h < 6 else 'h6+'


def match(body, host, extra=3):
    """Matched part (0..1) of BODY's weight found in order in HOST's best window; 0 when HOST lacks the weighty
    tokens or is not EXTRA tokens longer (a host of the body's own length is a twin, not a host)."""
    import zerocaller as Z
    if not body or len(host) < len(body) + extra:
        return 0.0
    total = weight(body)
    hv = collections.Counter(heavy(body))
    have = collections.Counter(t for t, w in host if w == Z.HEAVY)
    miss = sum(max(0, n - have[t]) for t, n in hv.items()) * Z.HEAVY
    if miss > (1 - STRONG) * total:
        return 0.0
    if not hv:
        # no weighty token: the body must occur contiguously (getters match nearly anywhere otherwise)
        seq = [t for t, _ in body]
        hs = [t for t, _ in host]
        n = len(seq)
        return 1.0 if any(hs[i:i + n] == seq for i in range(len(hs) - n + 1)) else 0.0
    got, _ = Z.best_window(body, host)
    return got / total


def masked(body):
    return tuple('call' if t.startswith('call 0x') else t for t, _ in body)


# ---------------------------------------------------------------------------------------------- main
def load(args, out):
    from clientimage import ClientImage
    img = ClientImage()
    starts, thunks = img.function_starts()
    with open(os.path.join(ROOT, 'docs', 'data', 'symbols.json'), encoding='utf-8') as f:
        named = {int(x['address'], 16) for x in json.load(f) if x.get('kind') == 'function'}
    extra = sorted(a for a in named if APP_LO <= a < APP_HI and a not in set(starts) and a not in thunks)
    starts = sorted(set(starts) | set(extra))
    args.extra = extra
    cache = os.path.join(out, 'decode.pickle')
    key = (VERSION, len(img.data), img.data[:4096].hex()[:64], len(starts))
    dec = None
    if not args.no_cache and os.path.exists(cache):
        with open(cache, 'rb') as f:
            k, dec = pickle.load(f)
        if k != key:
            dec = None
    if dec is None:
        dec = decode(img, starts, thunks)
        with open(cache, 'wb') as f:
            pickle.dump((key, dec), f, protocol=4)
    return img, starts, thunks, dec


OUTCOMES = ('called', 'device-removed', 'kept-spelled', 'not-a-match')


def merge_results(rows, pattern):
    """Merge the lead outcomes of the builders' result files (address, file, hosts, outcome, detail) into ROWS;
    returns the addresses no row holds. A later file wins over an earlier one for the same address."""
    by = {r['address'].upper().replace('0X', '0x'): r for r in rows}
    unmatched = []
    for path in sorted(glob.glob(pattern)):
        with open(path, encoding='utf-8') as f:
            rd = csv.reader(f, delimiter='\t')
            head = [h.strip().lower() for h in next(rd, [])]
            col = {n: i for i, n in enumerate(head)}
            for rec in rd:
                if not rec or not rec[0].strip().startswith('0x'):
                    continue
                get = lambda n, d='': rec[col[n]].strip() if n in col and col[n] < len(rec) else d
                a = get('address').upper().replace('0X', '0x')
                r = by.get(a)
                if r is None:
                    unmatched.append(a)
                    continue
                out = get('outcome')
                r['outcome'] = out
                r['outcome_detail'] = get('detail') or get('evidence')
    return unmatched


def summary(rows):
    """Counts by verdict x outcome (outcome '-' = no lead resolved), as printable lines."""
    outs = list(OUTCOMES) + sorted({r['outcome'] for r in rows if r['outcome'] and r['outcome'] not in OUTCOMES}) + ['-']
    cnt = collections.Counter((r['verdict'], r['outcome'] or '-') for r in rows)
    verdicts = [v for v in ('referenced', 'inlined', 'twin', 'dead') if any(r['verdict'] == v for r in rows)]
    lines = ['%-11s' % 'verdict' + ''.join('%15s' % o for o in outs) + '%8s' % 'total']
    for v in verdicts:
        lines.append('%-11s' % v + ''.join('%15d' % cnt[(v, o)] for o in outs) + '%8d' % sum(cnt[(v, o)] for o in outs))
    lines.append('%-11s' % 'total' + ''.join('%15d' % sum(cnt[(v, o)] for v in verdicts) for o in outs) + '%8d' % len(rows))
    return lines


def publish(rows, path):
    """docs/data/uncalled.tsv (generated: tools/re/uncalled.py --publish), one row per uncalled function, by address."""
    cols = ['address', 'size', 'name', 'file', 'status', 'verdict', 'lead', 'outcome', 'hosts', 'evidence']
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\t'.join(cols) + '\n')
        for r in sorted(rows, key=lambda r: int(r['address'], 16)):
            v = dict(r)
            if r['outcome_detail']:
                v['evidence'] = (r['evidence'].rstrip('; ') + ' | result: ' + r['outcome_detail']).strip(' |')
            f.write('\t'.join(str(v[c]).replace('\t', ' ').replace('\n', ' ') for c in cols) + '\n')


def run(args):
    t0 = time.time()
    args.results_n = len(glob.glob(args.results))
    out = args.out
    os.makedirs(out, exist_ok=True)
    img, starts, thunks, dec = load(args, out)
    tt = set(thunks)
    inv = collections.defaultdict(list)
    for t, g in thunks.items():
        inv[g].append(t)
    app = [s for s in starts if APP_LO <= s < APP_HI and s not in tt]
    appset = set(app)
    pos = {s: i for i, s in enumerate(app)}
    allstarts = [s for s in starts if s not in tt]
    log = []
    log.append('starts: verified %d + symbols.json-only %d in the app region (%s)' % (
        len(app) - len(args.extra), len(args.extra), ' '.join('0x%X' % a for a in args.extra)))

    # --- FX1's test (unref.py's raw scan)
    from unref import references
    targets = set(app) | {t for s in app for t in inv.get(s, [])}
    called, data, textdw = references(img, targets)
    raw = called | data | textdw
    fx1 = {s for s in app if not any(x in raw for x in [s] + inv.get(s, []))}

    # --- precise test: decoded branches, .reloc, fall-through
    def owner(va):
        i = bisect.bisect_right(allstarts, va) - 1
        return allstarts[i] if i >= 0 else 0
    refs = collections.defaultdict(list)          # start -> [(kind, site, from-function)]
    for s, d in dec.items():
        for site, tgt, m in d['branches']:
            g = thunks.get(tgt, tgt)
            if g in appset and g != s:
                refs[g].append(('call' if m == 'call' else 'jmp' if m == 'jmp' else 'jcc', site, s))
            elif g == s and tgt in tt:
                refs[g].append(('self-call', site, s))
    sites = reloc_sites(img)
    reloc_set = set(sites)
    text_s, text_e, _ = img.section('.text')
    for site in sites:
        try:
            v = img.u32(site)
        except Exception:
            continue
        g = thunks.get(v, v)
        if g in appset:
            frm = owner(site) if text_s <= site < text_e else 0
            sec = next((n for n in img.sections if img.section(n)[0] <= site < img.section(n)[1]), '?')
            refs[g].append(('reloc ' + sec, site, frm))
    for i, s in enumerate(allstarts[1:], 1):
        if s not in appset:
            continue
        p = allstarts[i - 1]
        last = dec.get(p, {}).get('last')
        if last and last[1] == s and last[0] not in ('ret', 'jmp', 'int3', 'retn'):
            refs[s].append(('fall-through', last[1], p))
    uncalled = [s for s in app if not refs.get(s)]
    U = set(uncalled)
    log.append('app functions %d (thunked %d); FX1 test: %d uncalled; precise test: %d uncalled; '
               'FX1-only %d (referenced), precise-only %d (raw-byte phantoms FX1 counted as callers)' % (
                   len(app), sum(1 for s in app if inv.get(s)), len(fx1), len(U), len(fx1 - U), len(U - fx1)))
    log.append('.reloc HIGHLOW sites %d (a complete list: no reloc = no absolute reference)' % len(sites))

    # --- names, status, our sources
    with open(os.path.join(ROOT, 'docs', 'data', 'symbols.json'), encoding='utf-8') as f:
        sy = json.load(f)
    names = {int(s['address'], 16): s for s in sy if s.get('kind') == 'function'}
    by_symbol = {}
    for va, s in names.items():
        by_symbol.setdefault(s.get('symbol'), va)
    from claims import Index
    idx = Index()
    done = idx.done
    ledger_file = {}
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'vc6'))
    import ledger
    for lib, rec in ledger.load(os.path.join(ROOT, 'docs', 'data', 'imports'), repo=ROOT).items():
        for key, r in rec.get('files', {}).items():
            for k in ('in_tree', 'ambiguous'):
                for a in r.get(k, []):
                    ledger_file.setdefault(int(a, 16), r.get('name') or key)
    defs, decls, by_name = source_index(ROOT)
    devices = collections.defaultdict(list)     # address -> [(text, ok, why)]
    with open(os.path.join(ROOT, 'docs', 'data', 'budget-devices.json'), encoding='utf-8') as f:
        for r in json.load(f)['rows']:
            ok, why = device_row_ok(r)
            held = list((r.get('marked') or {}).get('holds') or [])
            txt = '%s %s:%s' % (r['kind'], r['file'], (r.get('lines') or [''])[0])
            for a in [r.get('address')] + held:
                if a:
                    devices[int(a, 16)].append((txt, ok, why, [x.upper().replace('0X', '0x') for x in held]))
    residue = {}
    with open(os.path.join(ROOT, 'docs', 'data', 'attempts.csv'), encoding='utf-8') as f:
        for r in csv.DictReader(f):
            try:
                residue[int(r['address'], 16)] = int(float(r['score']))
            except (ValueError, TypeError, KeyError):
                pass
    nxt = {s: allstarts[i + 1] for i, s in enumerate(allstarts[:-1])}

    def size(va):
        return nxt.get(va, va) - va

    def status(va):
        if va in done or names.get(va, {}).get('source') == 'exact':
            return 'exact'
        if va in defs or va in decls:
            return 'not-exact'
        return 'missing'

    def ourfile(va):
        if va in defs:
            return defs[va][0]
        if va in ledger_file:
            return 'app/' + ledger_file[va] if not ledger_file[va].startswith('app') else ledger_file[va]
        if va in decls:
            return decls[va]
        for k, v in idx.by_file.items():
            if va in v:
                return k.replace('\\', '/')
        return ''

    def label(va):
        n = names.get(va)
        return n['name'] if n else ''

    def member(va):
        if va in defs:
            c, m = defined_name(ROOT, *defs[va])
            if m:
                return c, m
        n = label(va)
        m = re.match(r'(?:.*\s)?(\w+)::(~?\w+)$', n.split('(')[0])
        if m:
            return m.group(1), m.group(2)
        return '', re.sub(r'.*\W', '', n.split('(')[0]) if n else ''

    def host_loc(va):
        if va in defs:
            return defs[va]
        c, m = member(va)
        hit = by_name.get((c, m)) if c else None
        if hit and len(hit) == 1:
            return hit[0]
        return None

    def host_source(va):
        loc = host_loc(va)
        return function_text(ROOT, *loc) if loc else None

    def not_exact_bytes(va):
        if status(va) == 'exact':
            return 0
        return residue.get(va) or size(va)

    # --- inline matching
    import zerocaller as Z
    toks = {s: dec[s]['tokens'] for s in app if s in dec}
    hindex = collections.defaultdict(set)
    for s, b in toks.items():
        for t in set(heavy(b)):
            hindex[t].add(s)
    file_of = {s: ourfile(s) for s in app}
    by_our_file = collections.defaultdict(list)
    for s, f in file_of.items():
        if f:
            by_our_file[f].append(s)

    def local_hosts(s, centre=None):
        c = pos[s] if centre is None else centre
        hosts = set(app[max(0, c - LOCAL):c + LOCAL + 1])
        if centre is None and file_of.get(s):
            hosts |= set(by_our_file[file_of[s]])
        hosts.discard(s)
        return hosts

    def global_hosts(s, body):
        hv = sorted(set(heavy(body)), key=lambda t: len(hindex[t]))
        if len(hv) < 3:
            return set()
        cand = set(hindex[hv[0]]) & hindex[hv[1]]
        cand.discard(s)
        if len(cand) > MAX_HOSTS:
            cand = set(sorted(cand, key=lambda h: abs(h - s))[:MAX_HOSTS])
        return cand

    def best_hosts(s, hosts):
        body = toks.get(s) or []
        hits = []
        for h in hosts:
            sc = match(body, toks.get(h) or [])
            if sc >= STRONG:
                hits.append((sc, h))
        hits.sort(key=lambda x: (-x[0], abs(x[1] - s)))
        return hits

    # null: each uncalled body against a displaced neighbourhood (same size, >= 400 starts away)
    rng = random.Random(args.seed)
    null = collections.defaultdict(lambda: [0, 0])
    for s in uncalled:
        body = toks.get(s) or []
        if not body or len(body) > MAX_BODY:
            continue
        b = bucket(len(heavy(body)))
        n = len(local_hosts(s))
        while True:
            c = rng.randrange(len(app))
            if abs(c - pos[s]) > 400:
                break
        hosts = set(app[max(0, c - n // 2):c + n // 2 + 1]) - {s}
        null[b][1] += 1
        null[b][0] += bool(best_hosts(s, hosts))
    # null 2: called functions against their neighbourhood, their own callers removed (an upper bound)
    called_fns = [s for s in app if s not in U and toks.get(s) and len(toks[s]) <= MAX_BODY]
    null2 = collections.defaultdict(lambda: [0, 0])
    for s in rng.sample(called_fns, min(3000, len(called_fns))):
        callers = {r[2] for r in refs.get(s, [])}
        b = bucket(len(heavy(toks[s])))
        null2[b][1] += 1
        null2[b][0] += bool(best_hosts(s, local_hosts(s) - callers))
    rate = {b: (h / n if n else 1.0) for b, (h, n) in null.items()}
    # null 3: the global search for called functions (3+ weighty tokens), their own callers removed
    null3 = [0, 0]
    for s in rng.sample([x for x in called_fns if len(heavy(toks[x])) >= 3], 1500):
        callers = {r[2] for r in refs.get(s, [])}
        null3[1] += 1
        null3[0] += bool(best_hosts(s, global_hosts(s, toks[s]) - callers - local_hosts(s)))
    log.append('null (displaced neighbourhood, uncalled bodies): ' + ', '.join(
        '%s %d/%d %.1f%%' % (b, null[b][0], null[b][1], 100 * rate[b]) for b in sorted(null)))
    log.append('null 3 (global search, called functions with 3+ weighty tokens, callers and neighbourhood '
               'removed; upper bound): %d/%d %.1f%%' % (null3[0], null3[1], 100.0 * null3[0] / max(null3[1], 1)))
    log.append('null 2 (called functions vs their neighbourhood minus callers; upper bound, some are inlined too): '
               + ', '.join('%s %d/%d %.1f%%' % (b, h, n, 100 * h / max(n, 1)) for b, (h, n) in sorted(null2.items())))

    # twins: same masked body (call targets masked) as another function anywhere (app or library)
    groups = collections.defaultdict(list)
    for s, d in dec.items():
        if len(d['tokens']) >= 4:
            groups[masked(d['tokens'])].append(s)

    # our objects: who calls what
    objdirs = args.objs or [os.path.join(main_tree(), 'build', lib, 'obj') for lib in ('app', 'wlib', 'wnet')]
    ocalls, owhere = object_calls([d for d in objdirs if os.path.isdir(d)])

    rows, integrity = [], []
    tb = img.data[img.section('.text')[2]:img.section('.text')[2] + text_e - text_s]

    def phantom_site(s):
        want = {s} | set(inv.get(s, []))
        for m in re.finditer(rb'[\xE8\xE9]', tb):
            o = m.start()
            if o + 5 <= len(tb) and (text_s + o + 5 + struct.unpack_from('<i', tb, o + 1)[0]) & 0xFFFFFFFF in want \
                    and text_s + o not in tt:
                return 'E8/E9 byte at 0x%X inside 0x%X %s' % (text_s + o, owner(text_s + o), label(owner(text_s + o)))
        hits = img.dword_refs(want)
        hits.update(img.data_refs(want))
        for v, where in hits.items():
            return 'dword at 0x%X%s' % (where[0], ' (no reloc)' if where[0] not in reloc_set else '')
        return 'unaligned .rdata / .data dword'

    ea_root = args.ea
    ea_files = collections.defaultdict(list)
    if ea_root and os.path.isdir(ea_root):
        for dp, _, fs in os.walk(ea_root):
            for f in fs:
                if f.lower().endswith(('.cpp', '.h', '.inl')):
                    ea_files[f.lower()].append(os.path.join(dp, f))
    ea_stats = collections.Counter()

    def ea_check(rel, m):
        """For a file of ours with an end-of-file `// EnB:` block (EA-derived): EA's calls of M in its same-named
        files, outside definitions."""
        if not rel or not m or not os.path.exists(os.path.join(ROOT, rel)):
            return ''
        if not any(l.startswith('// EnB:') for l in file_lines(ROOT, rel)[-400:]):
            return ''
        ea_stats['ea-derived'] += 1
        base = os.path.splitext(os.path.basename(rel))[0].lower()
        paths = ea_files.get(base + '.cpp', []) + ea_files.get(base + '.h', [])
        if not paths:
            ea_stats['no EA file'] += 1
            return 'EA-derived; no %s.cpp in EA; ' % base
        pat = re.compile(r'(?<![\w:])%s\s*\(' % re.escape(m))
        n = 0
        for pth in paths:
            with open(pth, encoding='latin-1') as f:
                for line in f:
                    if pat.search(line.split('//')[0]) and not re.match(r'^[\w\s\*&<>:,]*\b%s\s*\(' % re.escape(m), line):
                        n += 1
        ea_stats['EA calls' if n else 'EA uncalled too'] += 1
        return 'EA-derived; EA %s: %s; ' % (base, '%d call lines (heuristic)' % n if n else 'no call either')

    for s in sorted(U | fx1):
        c, m = member(s)
        sym = names.get(s, {}).get('symbol') or ''
        row = dict(address='0x%X' % s, size=size(s), name=label(s), symbol=sym, file=file_of.get(s, ''),
                   status=status(s), verdict='', lead='', outcome='', outcome_detail='', hosts='', evidence='', lead_bytes=0, host_bytes=0, weighty=0, thunk=bool(inv.get(s)))
        body = toks.get(s) or []
        hc = len(heavy(body))
        b = bucket(hc)
        row['weighty'] = hc
        if s not in U:
            r = refs[s][0]
            frm = r[2]
            row['verdict'] = 'referenced'
            row['evidence'] = '%s at 0x%X from 0x%X %s%s (%d refs)' % (
                r[0], r[1], frm, label(frm), ' [itself uncalled]' if frm in U else '', len(refs[s]))
            rows.append(row)
            continue
        if s not in fx1:
            row['evidence'] = 'FX1 counted a raw-byte false reference (%s); ' % phantom_site(s)
        hits = []
        if body and len(body) <= MAX_BODY:
            hits = best_hosts(s, local_hosts(s))
            where = 'local'
            if not hits and hc >= 3:
                hits = best_hosts(s, global_hosts(s, body))
                where = 'global'
        if hits and rate.get(b, 1) <= NULL_MAX or (hits and hits[0][0] >= 0.999 and hc >= 3):
            hs = [h for _, h in hits]
            row['verdict'] = 'inlined'
            row['hosts'] = ' '.join('0x%X' % h for h in hs[:6]) + (' +%d' % (len(hs) - 6) if len(hs) > 6 else '')
            leads = []
            for sc, h in hits[:6]:
                txt = host_source(h)
                hstat = status(h)
                good = [d for d in devices.get(h, []) if d[1]]
                stale = [d for d in devices.get(h, []) if not d[1]]
                note = '; %s' % stale[0][2] if stale else ''
                if good:
                    leads.append(('device', h, 'device %s%s' % (good[0][0], ' (holds %s)' % ' '.join(good[0][3])
                                                                 if good[0][3] else '')))
                elif txt is None:
                    leads.append(('', h, 'host %s%s' % ('missing' if hstat == 'missing' else 'source not found', note)))
                elif m and re.search(r'\b%s\s*\(' % re.escape(m), txt):
                    leads.append(('', h, 'host calls %s%s' % (m, note)))
                else:
                    via = [n for n, t in callee_texts(ROOT, host_loc(h)[0], txt)
                           if m and re.search(r'(?<![\w:])%s\s*\(' % re.escape(m), t)] if m else []
                    if via:
                        leads.append(('', h, 'host calls %s through %s%s' % (m, via[0], note)))
                    else:
                        leads.append(('inlined-spelled', h, 'host spells it out%s' % note))
            kinds = [k for k, _, _ in leads if k]
            row['lead'] = 'device' if 'device' in kinds else 'inlined-spelled' if kinds else ''
            row['lead_bytes'] = sum(not_exact_bytes(h) for k, h, _ in leads if k)
            row['host_bytes'] = sum(size(h) for k, h, _ in leads if k)
            row['evidence'] += '%s %s, score %.2f, %d weighty, null %.1f%%; ' % (
                where, b, hits[0][0], hc, 100 * rate.get(b, 1)) + '; '.join(
                '0x%X %s %s: %s' % (h, label(h) or '?', status(h), e) for k, h, e in leads[:4])
            rows.append(row)
            continue
        if hits:
            row['evidence'] += 'weak inline hit 0x%X (%.2f, bucket %s null %.1f%%); ' % (
                hits[0][1], hits[0][0], b, 100 * rate.get(b, 1))
        tw = [x for x in groups.get(masked(body), []) if x != s] if len(body) >= 4 else []
        near = False
        if not tw and len(body) >= 4 and len(body) <= MAX_BODY:
            for h in sorted(local_hosts(s), key=lambda h: abs(h - s)):
                hb = toks.get(h) or []
                if abs(len(hb) - len(body)) <= max(2, len(body) // 4) and \
                        match(body, hb, -len(body)) >= 0.95 and match(hb, body, -len(hb)) >= 0.95:
                    tw.append(h)
            near = bool(tw)
        if tw:
            row['verdict'] = 'twin'
            row['hosts'] = ' '.join('0x%X' % x for x in tw[:6])
            row['evidence'] += ('near-identical body (both ways >= 0.95, %d tokens) as ' if near else
                                'same masked body (%d tokens) as ') % len(body) + ', '.join(
                '0x%X %s%s' % (x, label(x) or '?', ' [uncalled]' if x in U else '') for x in tw[:4])
            rows.append(row)
            continue
        row['verdict'] = 'dead'
        oc = ocalls.get(sym, []) if sym else []
        if oc and any(status(by_symbol.get(f)) == 'exact' for _, f in oc if by_symbol.get(f)):
            integrity.append(s)     # an exact caller of ours calls it, the client's does not: a missed reference
            row['evidence'] += 'INTEGRITY: our exact caller %s calls it; ' % oc[0][1]
        elif oc:
            frm = oc[0][1]
            va = by_symbol.get(frm)
            row['lead'] = 'ours-calls'
            row['hosts'] = '0x%X' % va if va else ''
            row['lead_bytes'] = not_exact_bytes(va) if va else 0
            row['host_bytes'] = size(va) if va else 0
            row['evidence'] += 'our %s calls it from %s%s (%d sites)' % (
                oc[0][0], frm, ' = 0x%X %s' % (va, status(va)) if va else '', len(oc))
        elif m and not sym and s in defs:
            # an undecorated (Unknown_) name: our source's calls, outside the definition
            pat = re.compile(r'(?<![\w:])%s\s*\(' % re.escape(m))
            rel = defs[s][0]
            text = file_lines(ROOT, rel)
            hit = [n for n, line in enumerate(text, 1) if pat.search(line.split('//')[0]) and
                   abs(n - defs[s][1]) > 2]
            for n in hit:
                caller = next((int(mm.group(1), 16) for mm in (ADDR_LINE.match(text[k]) for k in range(n - 1, -1, -1))
                               if mm), None)
                if caller is None or status(caller) == 'exact':
                    continue        # an exact caller has the client's bytes: our call is one VC6 inlines too
                row['lead'] = 'ours-calls'
                row['hosts'] = '0x%X' % caller
                row['lead_bytes'] = not_exact_bytes(caller)
                row['host_bytes'] = size(caller)
                row['evidence'] += 'our %s:%d calls %s from not-exact 0x%X; ' % (rel, n, m, caller)
                break
            else:
                if hit:
                    row['evidence'] += 'our %s:%d names %s in an exact caller (inlined there as in the client); ' % (
                        rel, hit[0], m)
        if row['verdict'] == 'dead':
            ea = ea_check(row['file'], m)
            if ea:
                row['evidence'] += ea
        if not row['evidence']:
            row['evidence'] = 'no reference, no inline copy, no twin (%d tokens, %d weighty)' % (len(body), hc)
        rows.append(row)

    unmatched = merge_results(rows, args.results)
    cols = ['address', 'size', 'name', 'symbol', 'file', 'status', 'verdict', 'lead', 'outcome', 'hosts', 'lead_bytes', 'host_bytes', 'weighty',
            'thunk', 'evidence']
    with open(os.path.join(out, 'uncalled.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\t'.join(cols) + '\n')
        for r in rows:
            f.write('\t'.join(str(r[c]).replace('\t', ' ') for c in cols) + '\n')
    leads = [r for r in rows if r['lead']]
    per = collections.defaultdict(list)
    for r in leads:
        per[r['file'] or '?'].append(r)
    def hostsum(rs, key):
        seen = {}
        for r in rs:
            seen.setdefault(r['hosts'].split(' ')[0] if r['hosts'] else r['address'], r[key])
        return sum(seen.values())

    def rank(rs):
        # not-exact bytes of the hosts (each host once) first, the rewrite lever; then D302 devices; then bodies
        # with 3+ weighty tokens (a getter compiles alike called or spelled); then host bytes
        return (-hostsum(rs, 'lead_bytes'), -sum(r['lead'] == 'device' for r in rs),
                -sum(r['weighty'] >= 3 for r in rs), -hostsum(rs, 'host_bytes'))
    order = sorted(per, key=lambda k: rank(per[k]) + (k,))
    with open(os.path.join(out, 'leads.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('file\tfile_bytes\t' + '\t'.join(cols) + '\n')
        for k in order:
            fb = hostsum(per[k], 'lead_bytes')
            for r in sorted(per[k], key=lambda r: rank([r])):
                f.write('%s\t%d\t' % (k, fb) + '\t'.join(str(r[c]).replace('\t', ' ') for c in cols) + '\n')

    # controls and summary
    ctl = next((r for r in rows if r['address'] == '0x%X' % CONTROL), None)
    got = {int(h, 16) for h in (ctl or {}).get('hosts', '').split() if h.startswith('0x')}
    log.append('control 0x%X: %s, hosts %s (expected %s): %s' % (
        CONTROL, ctl and ctl['verdict'], ' '.join('0x%X' % h for h in sorted(got)),
        ' '.join('0x%X' % h for h in sorted(CONTROL_HOSTS)),
        'PASS' if ctl and ctl['verdict'] == 'inlined' and CONTROL_HOSTS <= got else 'FAIL'))
    log.append('control FX1 count: %d (FX1 %d): %s' % (len(fx1), FX1_COUNT, 'PASS' if len(fx1) == FX1_COUNT
                                                       else 'differs by %+d' % (len(fx1) - FX1_COUNT)))
    vc = collections.Counter(r['verdict'] for r in rows)
    log.append('by verdict: ' + ', '.join('%s %d' % kv for kv in vc.most_common()))
    lc = collections.Counter(r['lead'] for r in rows if r['lead'])
    log.append('integrity: %d uncalled functions an exact caller of ours calls in our objects (should be 0)%s' % (
        len(integrity), (': ' + ' '.join('0x%X' % x for x in integrity[:10])) if integrity else ''))
    log.append('inlined by the global search (outside the neighbourhood): %d' % sum(
        1 for r in rows if r['verdict'] == 'inlined' and 'global ' in r['evidence']))
    log.append('EA check of dead rows: ' + (', '.join('%s %d' % kv for kv in ea_stats.most_common()) or
                                             'no dead row in an EA-derived file (end-of-file // EnB: block)'))
    log.append('leads: ' + ', '.join('%s %d' % kv for kv in lc.most_common()) + ' in %d files' % len(per))
    sc = collections.Counter((r['verdict'], r['status']) for r in rows)
    log.append('by status: ' + ', '.join('%s %d' % kv for kv in collections.Counter(
        r['status'] for r in rows).most_common()))
    log.append('verdict x status: ' + ', '.join('%s/%s %d' % (v, s, n) for (v, s), n in sorted(sc.items())))
    if args.results_n:
        log.append('results: %d outcomes from %d files%s' % (
            sum(1 for r in rows if r['outcome']), args.results_n,
            ('; NOT in uncalled.tsv: ' + ' '.join(unmatched)) if unmatched else ''))
    if args.publish:
        publish(rows, os.path.join(ROOT, 'docs', 'data', 'uncalled.tsv'))
        log.append('published docs/data/uncalled.tsv (%d rows)' % len(rows))
    log.append('wrote %s and leads.tsv (%.0f s)' % (os.path.join(out, 'uncalled.tsv'), time.time() - t0))
    return rows, log


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0], epilog=__doc__.split('\n', 1)[1],
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', default=os.path.join(main_tree(), '.work', 'uncalled'))
    ap.add_argument('--objs', nargs='*', help='object folders (default: the main tree\'s build/{app,wlib,wnet}/obj)')
    ap.add_argument('--no-cache', action='store_true')
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--ea', default=r'C:\EnBDevelopment\EA', help='EA reference tree (dead rows of EA-derived files)')
    ap.add_argument('--results', default=os.path.join(main_tree(), '.work', 'run-2026-12-11b', 'result_*.tsv'),
                    help='lead outcome files (address, file, hosts, outcome, detail) merged into the rows')
    ap.add_argument('--publish', action='store_true', help='write docs/data/uncalled.tsv (generated, tracked)')
    a = ap.parse_args(argv)
    rows, log = run(a)
    print('verdict x outcome:')
    for line in summary(rows):
        print(line)
    for line in log:
        print(line)


if __name__ == '__main__':
    main()
