#!/usr/bin/env python3
"""The progress card: how much of client.exe is rebuilt, and how readable the names are.

    python tools/progress.py                      # measure the working tree, write the four SVGs
    python tools/progress.py --history --today    # also backfill / extend docs/data/progress-history.csv
    python tools/progress.py --print              # numbers only, no files written
    python tools/progress.py --history --rebuild  # recompute every day of the history
    python tools/progress.py --image summary.json --kind two-stage   # record an image measurement

Reads committed data only (never client.exe, the VMs or the toolchain): the ledger docs/data/imports,
app-functions.json, symbols.json, bytematch-*.json, gaps-*.json, not-exact.md, docs/binary.md,
stubs/*.cpp, and the C++ sources for the name census (tools/re/declcensus.py).

BYTES REBUILT. The denominator is the whole `.text` of client.exe (docs/binary.md section 2). Every
byte falls in exactly one of six states, in this order of precedence (a byte claimed by two goes
to the first):

  linker      the incremental-link thunk table, the int3 padding, and the compiler's exception
              handling stubs (docs/library-matching.md section 3.7, docs/coverage.md): output of
              the toolchain, not source. The EH stubs come back when the code is rebuilt and linked.
  exact       a function proven byte for byte: a (file, address) pair in the ledger (D80 ties
              included), or one of D54's `multiple` exact functions (the identical copies)
  pad-held    a function of docs/data/pad-held.json (D294) that is not exact today: tools/vc6/residue.py
              measured it byte for byte from this source at some of the 64 c1xx key shifts, not at the one
              the tree sits on (c2.dll breaks optimizer ties by symbol key % 64, workflow.md 3.4). Which
              shift the tree sits on moves with any header change, so such a function drops in and out
              of the ledger without its source changing; the card keeps it apart from `exact` (its own
              colour and CSV column) and counts it in "bytes rebuilt" and the byte-exact shares, so the
              chart moves only with what the source proves. The list is as fresh as its last
              measurement (each handoff).
  NOT EXACT   functions written functionally (docs/data/not-exact.md, D64); an entry's address comes
              from the entry itself (an app function's address right after its `NOT EXACT`, or the
              `Unknown_XXXXXX` name of the function), else from the `// @0xADDR` / `// 0xADDR` comment above the
              function in the source at the entry's line (so a rename does not unplace it), else from
              symbols.json by name, else from its
              neighbours in the same source file
              (functions of one object are contiguous and in source order); a whole-file entry takes
              the functions app-functions.json attributes to that file; the few entries that
              cannot be placed are charged the median size of those that could (reported)
  stubbed     functions replaced by a stub in stubs/ (a STUB_CALLED name or comment gives the
              client address) and not otherwise exact
  third-party the C and C++ runtime, COM support and D3DX (library-matching.md section 3.7): the
              proven functions of docs/data/bytematch-{libcmt,libcpmt,libcimt,comsupp,d3dx8}.json and the
              unproven bytes between a library's first and last proven function (never ours)
  unattributed everything else

Function sizes come from the verified function starts (D27): a function runs to the next known start
(app-functions.json for the app region, the named and matched functions for the libraries), or to
its measured length rounded up to the 16-byte alignment when that is shorter. A function without a
length runs to the next known start in the app region (its trailing fill included; the starts are
D27's), elsewhere at most 2 KB. The sizes always come from today's tables,
so the history differs from day to day only by what each day's commit had proven.

FILL. The inter-function alignment fill after a function is charged to that function's state (exact, NOT EXACT, ...; fill after an
unattributed function stays unattributed; never 'linker'). A fill run starts at a function's recorded end
(the size above), is all 0xCC / 0x90 / 0x00, and ends at the next start, which must be a D27 verified start
on a 16-byte boundary (no table start in between). A run holding a 0x00 byte counts only when it is shorter
than 16 bytes or no relocation target falls inside it. The runs come from docs/data/fill-runs.tsv, written
from client.exe by `progress.py --fill-table` (the card itself still reads committed data only).

"Bytes rebuilt" (the card's first bar and the README line) is exact plus pad-held plus third-party plus linker: what is
proven from our source plus what comes back unchanged by linking the same libraries with the same toolchain.
The bars show the states in DISPLAY order (those three in greens first).

OWN CODE. "Written in C++" (exact plus pad-held plus NOT EXACT) and the byte-exact share (exact plus pad-held) quoted beside it (card title,
second bar, over-time chart, README line) are measured over E&B's own code: `.text` minus third-party minus
linker, so both reach 100 % when the tree is complete (over all of `.text` they would cap near 84 %). The EH
stubs stay in linker although our source produces them: they sit apart at 0xAA1C00-0xAE2830 (cheap to
separate), but crediting one needs the function that owns it (its FuncInfo / unwind map in client.exe, not in
the committed data) and the verify compares functions, never the stubs, so none could ever count as exact or
written; in "our code" they would only cap both shares near 96 %. They come back with the relink like thunks.

READABLE NAMES. tools/re/declcensus.py counts every declaration (types, functions, members, globals,
parameters, locals) in app/ and scores it on the name-certainty scale (conventions.md) by its `// NAME` tag
(5 the client names it, 3 two models agree, 2 one namer's description, 1 does not describe). An untagged
declaration scores 1; one that is not an `Unknown...` placeholder is shown as its own category so the tagging
still to do is visible. stubs/, programs/, tests/ and the imported EA library code are outside the scale; the
EA code is counted apart.

HISTORY. docs/data/progress-history.csv has one row per day, measured on that day's last commit
(`git show REF:path`). The counting rule changed on 2026-10-25 (D80: identical functions that differ
only in a relocation target are now told apart), so earlier days under-count. Every day is measured under
today's rules otherwise (fill charged, sizes from today's tables): the history was rebuilt with
`--history --rebuild` on 2026-11-18, which removed the step the fill accounting had left at 2026-11-17.

EXACT IMAGE (docs/progress_image.svg). How much of EA's client.exe the built image equals byte for byte,
masked (tools/re/imagediff.py; NET7_EDITS and the link time stamps excluded; D286), as three figures:
the two-stage exact image (D313, D314: the main one, with its equal bytes per section), the one-link
exact build and the one client build. The card reads docs/data/image-history.csv only (one row per
measurement, in measurement order; the last row of a kind is its current figure). This tool alone writes
that file: `--image SUMMARY_JSON --kind two-stage|one-link|client` appends imagediff's summary.json
(then writes the image card and the README's image line, nothing else). Rows before 2026-12-13 were
backfilled from the log entries of docs/progress.md: the entry's date and time, only the figures it states
(an empty `masked` with a `percent` means the entry gave no byte count).

The look of the SVGs follows Open-BFME's progress card (a card, a daily history, a code map), written
from scratch for this project's ledger. Standard library only.
"""
import argparse
import bisect
import csv
import datetime
import html
import json
import os
import re
import subprocess
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 're'))
import declcensus  # noqa: E402

DATA = 'docs/data'
HISTORY_CSV = os.path.join(ROOT, DATA, 'progress-history.csv')
IMAGE_CSV = os.path.join(ROOT, DATA, 'image-history.csv')
IMAGE_TOTAL = 8641881                    # EA's client.exe less imagediff's mask
IMAGE_SECTIONS = (('.text', 7231709), ('.rdata', 543553), ('.data', 454656), ('.idata', 14553),
                  ('.reloc', 379694))    # the client's bytes per section, as imagediff counts them
IMAGE_KINDS = (('two-stage', 'Two-stage exact image'), ('one-link', 'One-link exact build'),
               ('client', 'The one client build'))
IMAGE_FIELDS = ['date', 'commit', 'kind', 'masked', 'total', 'percent'] + [n[1:] for n, _ in IMAGE_SECTIONS]
IMAGE_README = '![Exact image progress](docs/progress_image.svg)'
SVG_DIR = os.path.join(ROOT, 'docs')
APP_START = 0x401000                   # E&B's own objects start here
LIB_START = 0x8C1B50                  # E&B's own objects end here (docs/binary.md section 2)
TEXT_VA, TEXT_SIZE = 0x401000, 0x6E58DD      # fallback; read from docs/binary.md
THUNK_END = 0x419650
PAD2 = (0xA420AC, 0xAA1C00)           # incremental-link padding (library-matching.md section 3.7)
EH = (0xAA1C00, 0xAE2830)             # compiler-generated exception-handling stubs
VACATED = (0x444390, 0x444F60)        # WinMain's vacated full-link slot in main.obj: int3 (binary.md section 5, main.cpp's IM8 note)
EH_END_FILL = 0xAE2830               # .text's last 16,557 bytes after the EH stubs: all int3 (0xCC) to the section's end
FIRST_COMMIT_DAY = '2026-10-22'
RULE_CHANGE = '2026-10-25'            # D80
FILL_TABLE = DATA + '/fill-runs.tsv'   # written by --fill-table from client.exe
FILL_BYTES = b'\xcc\x90\x00'
THIRD_PARTY = ('libcmt', 'libcpmt', 'libcimt', 'comsupp', 'd3dx8')
LIBS = ('app', 'binkmovie', 'wlib', 'wnet', 'ww3d2', 'wwaudio', 'wwdebug', 'wwlib', 'wwmath', 'wwsaveload',
        'wwshade')
# the executable in address order (docs/binary.md section 2; the runs of proven functions in
# docs/data/bytematch-*.json and the ledger draw the boundaries between libraries)
REGIONS = [
    ('app (E&B)', 0x401000, LIB_START),
    ('wwmath', LIB_START, 0x8E3690),
    ('d3dx8', 0x8E3690, 0x908D00),
    ('ww3d2', 0x908D00, 0x9C7E80),
    ('wwlib', 0x9C7E80, 0x9E9F00),
    ('wwdebug', 0x9E9F00, 0x9EE980),
    ('wwaudio', 0x9EE980, 0xA03C00),
    ('wwsaveload', 0xA03C00, 0xA07D40),
    ('wwshade', 0xA07D40, 0xA159C0),
    ('wwmath', 0xA159C0, 0xA16200),
    ('binkmovie', 0xA16200, 0xA18300),
    ('libcpmt', 0xA18300, 0xA25980),
    ('libcmt', 0xA25980, PAD2[0]),
    ('padding', PAD2[0], PAD2[1]),
    ('EH stubs', EH[0], EH[1]),
    ('other', EH[1], None),
]
STATES = ('exact', 'padheld', 'notexact', 'stub', 'third', 'linker', 'unattr')     # the history CSV's column order
DISPLAY = ('exact', 'padheld', 'third', 'linker', 'notexact', 'stub', 'unattr')    # the bars' and legends' order
REBUILT = ('exact', 'padheld', 'third', 'linker')                                  # 'Bytes rebuilt'
PROVEN = ('exact', 'padheld')                                                      # the byte-exact shares
SHORT = {'exact': 'byte-exact', 'padheld': 'pad-held', 'notexact': 'NOT EXACT', 'stub': 'stubbed',
         'third': 'CRT / third-party', 'linker': 'linker output', 'unattr': 'unattributed'}
STATE_NAMES = {'exact': 'byte-exact', 'padheld': 'byte-exact at another key shift (pad-held)',
               'notexact': 'written, NOT EXACT', 'stub': 'stubbed',
               'third': 'CRT and third-party', 'linker': 'linker padding, thunks, EH stubs',
               'unattr': 'unattributed'}
PRIO = {'unattr': 0, 'third': 1, 'stub': 2, 'notexact': 3, 'padheld': 4, 'exact': 5, 'linker': 6}
CODE = {s: i for i, s in enumerate(sorted(PRIO, key=PRIO.get))}      # byte value in the painted map
STATE_OF_CODE = {v: k for k, v in CODE.items()}


# ------------------------------------------------------------------------------------ sources

def git(*args, check=True):
    r = subprocess.run(['git', *args], cwd=ROOT, capture_output=True)
    if check and r.returncode:
        raise RuntimeError('git %s: %s' % (' '.join(args), r.stderr.decode('utf-8', 'replace')[:200]))
    return r.stdout


class Src:
    """The files of the working tree (ref None) or of one commit."""

    def __init__(self, ref=None):
        self.ref = ref
        self._ls = None

    def read(self, path):
        if self.ref is None:
            try:
                with open(os.path.join(ROOT, path), 'rb') as f:
                    return f.read()
            except OSError:
                return None
        r = subprocess.run(['git', 'show', '%s:%s' % (self.ref, path)], cwd=ROOT, capture_output=True)
        return r.stdout if r.returncode == 0 else None

    def json(self, path, default=None):
        b = self.read(path)
        if b is None:
            return default
        try:
            return json.loads(b.decode('utf-8'))
        except ValueError:
            return default

    def ledger(self):
        """The ledger as imports.json's dict (tools/vc6/ledger.py: the shards, or imports.json before the split)."""
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'vc6'))
        import ledger
        try:
            return ledger.load(self.ref, repo=ROOT)
        except SystemExit:
            return {}

    def ls(self, prefix):
        if self._ls is None:
            if self.ref is None:
                out = git('ls-files').decode('utf-8', 'replace')
            else:
                out = git('ls-tree', '-r', '--name-only', self.ref).decode('utf-8', 'replace')
            self._ls = out.splitlines()
        return [p for p in self._ls if p.startswith(prefix)]


def hexint(s):
    return int(s, 16) if isinstance(s, str) else int(s)


# ------------------------------------------------------------------------------------ tables

class Tables:
    """Today's view of client.exe: where every known function starts and how long it is."""
    d27, start_set, linker_extra = frozenset(), frozenset(), ()      # set by __init__ (defaults for tests' bare tables)

    def __init__(self, src):
        b = src.read('docs/binary.md')
        self.text_va, self.text_size = TEXT_VA, TEXT_SIZE
        if b:
            m = re.search(r'`\.text`\s*\|\s*(0x[0-9A-Fa-f]+)\s*\|\s*(0x[0-9A-Fa-f]+)', b.decode('utf-8', 'replace'))
            if m:
                self.text_va, self.text_size = int(m.group(1), 16), int(m.group(2), 16)
        self.text_end = self.text_va + self.text_size
        starts, self.lengths, self.names = set(), {}, {}
        self.app_funcs = {}
        app = src.json(DATA + '/app-functions.json', {}) or {}
        for f in app.get('functions', []):
            a = hexint(f['address'])
            starts.add(a)
            self.app_funcs[a] = f
        for s in src.json(DATA + '/symbols.json', []) or []:
            if s.get('kind') != 'function':
                continue
            a = hexint(s['address'])
            starts.add(a)
            if s.get('length'):
                self.lengths[a] = s['length']
            base = s['name'].split('(')[0]
            self.names.setdefault(base, []).append((a, s.get('source')))
        for n in THIRD_PARTY:
            for a, v in (src.json('%s/bytematch-%s.json' % (DATA, n), {}) or {}).items():
                e = next(iter(v.values()))
                starts.add(hexint(a))
                self.lengths.setdefault(hexint(a), e.get('length') or 0)
        for p in src.ls(DATA + '/gaps-'):
            if p.endswith('.json'):
                for e in src.json(p, []) or []:
                    if isinstance(e, dict) and e.get('address') and e.get('status') != 'none':
                        starts.add(hexint(e['address']))
        for e in src.json(DATA + '/funcmatch.json', []) or []:
            if isinstance(e, dict) and e.get('client'):
                starts.add(hexint(e['client']))
        imp = src.ledger()
        for lib in imp.values():
            for v in lib.get('files', {}).values():
                for a in v.get('in_tree', []) + v.get('ambiguous', []):
                    starts.add(hexint(a))
        self.fill, self.d27, self.linker_extra = read_fill_table(src)
        starts |= self.d27                     # D27's verified starts: every function's true extent
        self.starts = sorted(a for a in starts if self.text_va <= a < self.text_end)
        self.start_set = set(self.starts)
        first_app = min((a for a in self.app_funcs), default=0x429630)
        self.padding1 = (THUNK_END, first_app)
        self.thunks = (self.text_va, THUNK_END)
        self.estimated_sizes = 0
        self.fill_keys = sorted(self.fill)

    def size(self, addr, length=None):
        i = bisect.bisect_right(self.starts, addr)
        nxt = self.starts[i] if i < len(self.starts) else self.text_end
        gap = nxt - addr
        if nxt in self.d27 and gap <= 0x10000:     # the next function per client.exe's verified starts
            return max(1, gap)
        n = length or self.lengths.get(addr)
        if n:
            return max(1, min(gap, ((addr + n + 15) & ~15) - addr))
        self.estimated_sizes += 1
        if APP_START <= addr < LIB_START:
            return max(1, gap)
        return max(1, min(gap, 0x800))


# ------------------------------------------------------------------------------------ sets

NOT_EXACT_ROW = re.compile(r'^\| `([^`]+?):(\d+)` \| `([^`]*)` \|')
STUB_CALL = re.compile(r'STUB_CALLED\(\s*"([^"]*)"')
ADDR = re.compile(r'0x([0-9A-Fa-f]{6})\b')
NE_OWN_ADDR = re.compile(r'NOT EXACT\b\s*(?:\(D64\))?\s*[:(]?\s*0x([0-9A-Fa-f]{6})\b')   # the entry's own address
NE_NAME_ADDR = re.compile(r'(?:^|::)~?Unknown_?([0-9A-Fa-f]{6})$')


class Sets:
    """What one commit (or the working tree) says is proven, written or stubbed."""

    def __init__(self, src):
        self.src = src
        imp = src.ledger()
        self.exact, self.amb, self.pairs = set(), set(), 0
        self.fn_by_lib = {}
        self.file_exact = {}                  # source path -> sorted exact addresses
        for lib, e in imp.items():
            if not isinstance(e, dict):
                continue
            libset = set()
            for fname, v in (e.get('files') or {}).items():
                if not isinstance(v, dict):
                    continue
                addrs = [hexint(a) for a in v.get('in_tree', [])]
                self.pairs += len(addrs)
                libset |= set(addrs)
                self.exact |= set(addrs)
                self.amb |= {hexint(a) for a in v.get('ambiguous', [])}
                if lib == 'app':
                    self.file_exact['app/' + (v.get('name') or fname + '.cpp')] = sorted(addrs)
            self.fn_by_lib[lib] = len(libset)
        self.third = {}
        for n in THIRD_PARTY:
            d = src.json('%s/bytematch-%s.json' % (DATA, n), {}) or {}
            self.third[n] = {hexint(a): (next(iter(v.values())).get('length') or 0) for a, v in d.items()}
        self.notexact = []
        t = src.read(DATA + '/not-exact.md')
        if t:
            for line in t.decode('utf-8', 'replace').splitlines():
                m = NOT_EXACT_ROW.match(line)
                if m:
                    self.notexact.append((m.group(1), int(m.group(2)), m.group(3), line))
        self.stub_addrs = self._stubs()
        # attempts.csv: an address whose newest row says `exact` is exact whatever the ledger shows (a D99 short the
        # matcher cannot prove); the anchor fallback never places a NOT EXACT entry on it
        self.attempt_exact = set()
        newest = {}
        t = src.read(DATA + '/attempts.csv')
        if t:
            for r in csv.DictReader(t.decode('utf-8', 'replace').splitlines()):
                if (r.get('address') or '').startswith('0x'):
                    newest[hexint(r['address'])] = r.get('status')
            self.attempt_exact = {a for a, st in newest.items() if st == 'exact'}
        # docs/data/pad-held.json (D294): listed and not exact at this commit. A measured entry counts when it
        # has an exact shift; an entry of the older hand-kept list (D279, no exact_shifts) counts as listed.
        self.padheld = set()
        for e in (src.json(DATA + '/pad-held.json', {}) or {}).get('pairs', []):
            if isinstance(e, dict) and e.get('address') and e.get('exact_shifts', True):
                self.padheld.add(hexint(e['address']))
        self.padheld -= self.exact | self.amb
        self.proven = self.exact | self.padheld          # what a NOT EXACT entry is never placed on

    def _stubs(self):
        out = set()
        for p in self.src.ls('stubs/'):
            if not p.endswith('.cpp'):
                continue
            text = (self.src.read(p) or b'').decode('utf-8', 'replace')
            lines = text.split('\n')
            for i, line in enumerate(lines):
                m = STUB_CALL.search(line)
                if not m:
                    continue
                a = ADDR.findall(m.group(1))
                if not a:           # the comment block above the function
                    j = i
                    while j > 0 and not lines[j].startswith(('void ', 'bool ', 'int ', 'char ', 'const ', 'unsigned ')) \
                            and i - j < 12:
                        j -= 1
                    k = j - 1
                    while k >= 0 and lines[k].lstrip().startswith('//'):
                        a += ADDR.findall(lines[k])
                        k -= 1
                out |= {int(x, 16) for x in a[:1]}
        return out


# ------------------------------------------------------------------------------------ accounting

def own_address(func, row):
    """The address a NOT EXACT entry names for itself: the address right after the row's `NOT EXACT` (an address
    further on is a callee or a neighbour), else its function's `Unknown_XXXXXX` name; None when neither. The row's
    own address comes first: notexact.py's function column is the next signature, a guess for a note inside a
    file's notes block (it can be an exact `Unknown_` neighbour)."""
    cells = row.split('|')
    m = NE_OWN_ADDR.search(cells[4] if len(cells) > 4 else '') or NE_NAME_ADDR.search(func)
    return int(m.group(1), 16) if m else None


# `// @0xADDR` / `// 0xADDR`, six hex digits or eight with the image's leading 00 (`// @0x006974F0`)
SRC_ADDR = (re.compile(r'^\s*//\s*@0x(?:00)?([0-9A-Fa-f]{6})\b'), re.compile(r'^\s*//\s*0x(?:00)?([0-9A-Fa-f]{6})\b'))


def source_address(lines, line):
    """The address comment (`// @0xADDR`, or a line starting `// 0xADDR`) of the function a NOT EXACT marker at
    `line` (1-based) belongs to: a line of the comment block the marker sits in. None when the block has none (a header's inline function, a marker
    inside a body, an older file)."""
    i = line - 1
    if not 0 <= i < len(lines) or not lines[i].lstrip().startswith('//'):
        return None
    lo = i
    while lo > 0 and lines[lo - 1].lstrip().startswith('//'):
        lo -= 1
    hi = i
    while hi + 1 < len(lines) and lines[hi + 1].lstrip().startswith('//'):
        hi += 1
    for pat in SRC_ADDR:                 # the `@` form first: a line starting with a bare address may name a callee
        for k in range(lo, hi + 1):
            m = pat.match(lines[k])
            if m:
                return int(m.group(1), 16)
    return None


def locate_notexact(tab, sets):
    """Addresses of the NOT EXACT functions: ({address}, unresolved entry count)."""
    found, unresolved = set(), 0
    by_file = {}
    texts = {}
    for path, line, func, row in sets.notexact:
        # the row's own address, then the marker block's address comment, then the function's Unknown_ name:
        # the first that is an app function not proven exact (an exact one is a callee or a guessed neighbour)
        cells = row.split('|')
        m = NE_OWN_ADDR.search(cells[4] if len(cells) > 4 else '')
        cand = [int(m.group(1), 16)] if m else []
        if func != '(whole file)':
            if path not in texts:
                texts[path] = (sets.src.read(path) or b'').decode('utf-8', 'replace').split('\n')
            cand.append(source_address(texts[path], line))
        m = NE_NAME_ADDR.search(func)
        if m:
            cand.append(int(m.group(1), 16))
        own = next((a for a in cand if a is not None and (a in tab.app_funcs or a in tab.start_set) and a not in sets.proven), None)
        if own is not None:
            found.add(own)
            continue
        by_file.setdefault(path, []).append((line, func))
    appfile = {}
    for a, f in tab.app_funcs.items():
        if f.get('file'):
            appfile.setdefault(f['file'].replace('\\', '/'), []).append(a)
    for path, entries in by_file.items():
        entries.sort()
        anchors = None
        for line, func in entries:
            if func == '(whole file)':
                got = [a for a in appfile.get(path, []) if a not in sets.proven]
                if got:
                    found |= set(got)
                else:
                    unresolved += 1
                continue
            cand = [a for a, src in tab.names.get(func, []) if src != 'exact' and a not in sets.proven]
            if cand:
                found |= set(cand)
                continue
            if anchors is None:
                anchors = file_anchors(tab, sets, path)
            a = place_by_anchor(tab, sets, anchors, line, found)
            if a:
                found.add(a)
            else:
                unresolved += 1
    return found, unresolved


def file_anchors(tab, sets, path):
    """[(source line, address)] of the file's exact functions whose definition is found in the source."""
    text = (sets.src.read(path) or b'').decode('utf-8', 'replace').split('\n')
    pos = {}
    for i, line in enumerate(text, 1):
        for m in re.finditer(r'([A-Za-z_~][\w]*::~?[A-Za-z_]\w*)\s*\(', line):
            pos.setdefault(m.group(1), i)
    by_addr = {}
    for base, lst in tab.names.items():
        for a, src in lst:
            by_addr.setdefault(a, base)
    out = []
    for a in sets.file_exact.get(path, []):
        nm = by_addr.get(a)
        if nm and nm in pos:
            out.append((pos[nm], a))
    return sorted(out)


def place_by_anchor(tab, sets, anchors, line, taken):
    if not anchors:
        return None
    before = [a for ln, a in anchors if ln < line]
    after = [a for ln, a in anchors if ln > line]
    lo = before[-1] if before else None
    hi = after[0] if after else None
    if lo is None and hi is None:
        return None
    app = sorted(tab.app_funcs)
    i = bisect.bisect_right(app, lo) if lo is not None else None
    if i is not None:
        for a in app[i:]:
            if hi is not None and a >= hi:
                return None
            if a not in sets.proven and a not in taken and a not in getattr(sets, 'attempt_exact', ()):
                return a
        return None
    j = bisect.bisect_left(app, hi)
    for a in reversed(app[:j]):
        if a not in sets.proven and a not in taken and a not in getattr(sets, 'attempt_exact', ()):
            return a
    return None


def read_fill_table(src):
    """{start: (run, zero_back, reloc_back)} from FILL_TABLE: for each D27 verified start on a 16-byte
    boundary, the length of the 0xCC / 0x90 / 0x00 run just before it, and how far back from the start the
    nearest 0x00 byte and the nearest relocation target in that run lie (0: none)."""
    out, starts, linker = {}, set(), []
    b = src.read(FILL_TABLE)
    for line in (b or b'').decode('ascii', 'replace').splitlines():
        if not line or line.startswith('#'):
            continue
        f = line.split('\t')
        if f[0] == 'L':                       # an import-thunk span (jmp [IAT] stubs): linker output
            linker.append((int(f[1], 16), int(f[2], 16)))
            continue
        a = int(f[0], 16)
        starts.add(a)
        if int(f[1]):
            out[a] = (int(f[1]), int(f[2]), int(f[3]))
    return out, starts, linker


def build_fill_table(path):
    """Write FILL_TABLE from client.exe (tools/re/clientimage.py, D27's verified starts, the .reloc table)."""
    import struct
    from clientimage import ClientImage
    img = ClientImage()
    va, end, raw = img.section('.text')
    body = img.data[raw:raw + (end - va)]
    starts, _ = img.function_starts()
    targets = set()
    rva, rend, rraw = img.section('.reloc')
    d = img.data[rraw:rraw + (rend - rva)]
    o = 0
    while o + 8 <= len(d):
        page, size = struct.unpack_from('<II', d, o)
        if size < 8:
            break
        for k in range(o + 8, o + size, 2):
            e = struct.unpack_from('<H', d, k)[0]
            if e >> 12 == 3:
                off = img.offset(img.base + page + (e & 0xFFF))
                if off is not None:
                    t = struct.unpack_from('<I', img.data, off)[0]
                    if va <= t < end:
                        targets.add(t)
        o += size
    lines = ['# progress.py --fill-table: every D27 verified start (hex), fill run before it (bytes, 0 when none or unaligned), '
             'distance back to the nearest 0x00 and to the nearest relocation target inside the run (0: none); '
             'L lines: import-thunk spans (start, end)']
    for s in starts:
        if not va < s < end:
            continue
        n = zb = rb = 0
        while not s % 16 and s - n - 1 >= va and body[s - n - 1 - va] in FILL_BYTES:
            n += 1
            if not zb and body[s - n - va] == 0:
                zb = n
            if not rb and s - n in targets:
                rb = n
        lines.append('%X\t%d\t%d\t%d' % (s, n, zb, rb))
    # import thunks: runs of `jmp dword ptr [IAT]` (FF 25 + an absolute address in the import table), 6 bytes each
    iat = img.data_directory(12) if hasattr(img, 'data_directory') else None
    k = 0
    while k + 6 <= len(body):
        if body[k] == 0xFF and body[k + 1] == 0x25:
            j = k
            while j + 6 <= len(body) and body[j] == 0xFF and body[j + 1] == 0x25 and \
                    (iat is None or iat[0] <= struct.unpack_from('<I', body, j + 2)[0] < iat[1]):
                j += 6
            if j - k >= 12:                   # two or more in a row: a thunk block, not a lone jmp in code
                lines.append('L\t%X\t%X' % (va + k, va + j))
            k = max(j, k + 1)
        else:
            k += 1
    write_text(path, '\n'.join(lines) + '\n')
    return len(lines) - 1


def charge_fill(buf, tab):
    """Paint each alignment fill run (FILL above) in the state of the function before it.
    Returns {'by_state': {state: bytes}, 'zero_rejected': [runs, bytes], 'runs': n}."""
    st = {'by_state': {s: 0 for s in STATES}, 'zero_rejected': [0, 0], 'runs': 0}
    keys, fill = tab.fill_keys, tab.fill
    if not keys:
        return st
    saved = tab.estimated_sizes
    starts = tab.starts
    linker = (tab.thunks, tab.padding1, PAD2, EH, (EH_END_FILL, tab.text_end), VACATED) + tuple(tab.linker_extra)
    for i, a in enumerate(starts):
        e = a + tab.size(a)
        nxt = starts[i + 1] if i + 1 < len(starts) else tab.text_end
        if e >= nxt or e <= tab.text_va:
            continue
        k = bisect.bisect_right(keys, e)
        if k >= len(keys):
            continue
        v = keys[k]
        if v > nxt:
            continue
        run, zb, rb = fill[v]
        n = v - e
        if n > run:
            continue
        if zb and zb <= n and n >= 16 and rb and rb <= n:
            st['zero_rejected'][0] += 1
            st['zero_rejected'][1] += n
            continue
        if any(e < b and v > a for a, b in linker):     # the linker's own padding stays 'linker'
            continue
        lo, hi = e - tab.text_va, v - tab.text_va
        code = buf[lo - 1]
        if buf.count(CODE['unattr'], lo, hi) != n:      # already charged to something else
            continue
        st['by_state'][STATE_OF_CODE[code]] += n
        st['runs'] += 1
        if code != CODE['unattr']:
            buf[lo:hi] = bytes([code]) * n
    tab.estimated_sizes = saved
    return st


def paint(buf, tab, start, end, code):
    s = max(start, tab.text_va) - tab.text_va
    e = min(end, tab.text_end) - tab.text_va
    if e > s:
        buf[s:e] = bytes([code]) * (e - s)


class Result:
    pass


def dense_span(addrs, gap=0x2000):
    """(first, last) address of the biggest cluster of a library's proven functions (no hole over `gap`):
    a few small functions can match by chance far from the library's run, and must not stretch it."""
    best, cur = [], []
    for a in addrs:
        if cur and a - cur[-1] > gap:
            best = max(best, cur, key=len)
            cur = []
        cur.append(a)
    best = max(best, cur, key=len)
    return (best[0], best[-1]) if len(best) >= 8 else None


def measure(src, tab, label='', fill=True):
    """Paint the .text of client.exe by state and total it (fill: charge alignment fill, FILL above)."""
    sets = Sets(src)
    tab.estimated_sizes = 0
    buf = bytearray(tab.text_size)           # 0 = unattributed
    # third-party, lowest priority first: the spans of the four runtime libraries, then functions
    for n, funcs in sets.third.items():
        if not funcs:
            continue
        span = dense_span(sorted(a for a in funcs if a >= LIB_START)) if n != 'comsupp' else None
        if span:
            lo, hi = span
            paint(buf, tab, lo, hi + tab.size(hi, funcs[hi]), CODE['third'])
        for a, ln in funcs.items():
            paint(buf, tab, a, a + tab.size(a, ln), CODE['third'])
    for a in sets.stub_addrs:
        paint(buf, tab, a, a + tab.size(a), CODE['stub'])
    located, unresolved = locate_notexact(tab, sets)
    ne_sizes = []
    for a in located:
        paint(buf, tab, a, a + tab.size(a), CODE['notexact'])
        ne_sizes.append(tab.size(a))
    ne_sizes.sort()
    avg = ne_sizes[len(ne_sizes) // 2] if ne_sizes else 0       # the median: a few 10 KB functions skew the mean
    for a in sets.padheld:
        paint(buf, tab, a, a + tab.size(a), CODE['padheld'])
    for a in sets.exact | sets.amb:
        paint(buf, tab, a, a + tab.size(a), CODE['exact'])
    fill_stats = charge_fill(buf, tab) if fill else None
    for lo, hi in (tab.thunks, tab.padding1, PAD2, EH, (EH_END_FILL, tab.text_end), VACATED) + tuple(tab.linker_extra):
        paint(buf, tab, lo, hi, CODE['linker'])
    counts = {s: buf.count(CODE[s]) for s in STATES}
    # entries that could not be placed are charged a median function, out of the unattributed bytes
    extra = min(unresolved * avg, counts['unattr'])
    counts['notexact'] += extra
    counts['unattr'] -= extra
    r = Result()
    r.buf, r.counts, r.sets, r.tab = buf, counts, sets, tab
    r.unresolved, r.avg_ne = unresolved, avg
    r.fill = fill_stats
    r.located = len(located)
    r.exact_functions = len(sets.exact | sets.amb)
    r.padheld_functions = len(sets.padheld)
    r.total = tab.text_size
    return r


def own_code(total, counts):
    """E&B's own code (OWN CODE above): .text minus third-party minus linker."""
    return total - counts['third'] - counts['linker']


def proven(counts):
    """Bytes proven from our source, exact plus pad-held, of a counts dict or a history row (a row written
    before the pad-held state has no such column: 0)."""
    return sum(int(counts.get(s) or counts.get('bytes_' + s) or 0) for s in PROVEN)


def region_table(r):
    """Per library region: bytes by state."""
    tab = r.tab
    rows = []
    for name, lo, hi in REGIONS:
        hi = tab.text_end if hi is None else hi
        s, e = lo - tab.text_va, min(hi, tab.text_end) - tab.text_va
        seg = r.buf[s:e]
        rows.append({'name': name, 'lo': lo, 'hi': hi, 'size': e - s,
                     **{st: seg.count(CODE[st]) for st in STATES}})
    return rows


# ------------------------------------------------------------------------------------ history

HIST_FIELDS = (['date', 'commit', 'text_bytes'] + ['bytes_' + s for s in STATES] +
               ['exact_functions', 'pairs'] + ['fn_' + lib for lib in LIBS] + ['notexact_functions'])


def row_of(date, commit, r):
    row = {'date': date, 'commit': commit, 'text_bytes': r.total, 'exact_functions': r.exact_functions,
           'pairs': r.sets.pairs, 'notexact_functions': r.located + r.unresolved}
    for s in STATES:
        row['bytes_' + s] = r.counts[s]
    for lib in LIBS:
        row['fn_' + lib] = r.sets.fn_by_lib.get(lib, 0)
    return row


def read_history():
    try:
        with open(HISTORY_CSV, newline='', encoding='utf-8') as f:
            return [dict(r) for r in csv.DictReader(f)]
    except OSError:
        return []


def write_history(rows):
    rows = sorted(rows, key=lambda r: r['date'])
    with open(HISTORY_CSV, 'w', newline='', encoding='utf-8') as f:
        w = csv.DictWriter(f, HIST_FIELDS, lineterminator='\n')
        w.writeheader()
        for r in rows:
            w.writerow({k: r.get(k, 0) for k in HIST_FIELDS})


def commits_by_day():
    """{date: newest commit of that day} over the history of HEAD, by author date."""
    out = git('log', '--format=%H %ad', '--date=short').decode().splitlines()
    days = {}
    for line in out:
        h, d = line.split()
        days.setdefault(d, h)
    return days


def backfill(tab, rebuild, today):
    have = {r['date']: r for r in read_history()}
    if rebuild:
        have = {}
    for d, h in sorted(commits_by_day().items()):
        if d in have or d == today:
            continue
        try:
            r = measure(Src(h), tab)
        except Exception as e:              # an old commit with data in a format we do not read
            print('history %s (%s): skipped: %s' % (d, h[:8], e), file=sys.stderr)
            continue
        have[d] = row_of(d, h[:8], r)
        print('history %s %s: exact %.2f%%' % (d, h[:8], 100.0 * r.counts['exact'] / r.total))
    return have


# ------------------------------------------------------------------------------------ names

def names_summary():
    return declcensus.summarize(declcensus.read_worktree)


# ------------------------------------------------------------------------------------ SVG

FONT = "-apple-system,BlinkMacSystemFont,'Segoe UI','Noto Sans',Helvetica,Arial,sans-serif"
COLORS = {'exact': '#3fb950', 'padheld': '#7ee787', 'notexact': '#d29922', 'stub': '#a371f7', 'third': '#238636',
          'linker': '#1b4d2b', 'unattr': '#30363d'}
COLORS_LIGHT = {'exact': '#1a7f37', 'padheld': '#2da44e', 'third': '#4ac26b', 'linker': '#aceebb', 'unattr': '#d0d7de'}
NAME_COLORS = {5: '#2ea043', 4: '#56d364', 3: '#d29922', 2: '#f0883e', 1: '#f85149', 0: '#6e7681'}
NAME_LABELS = {5: '5 client-named', 4: '4 unused', 3: '3 two models agree',
               2: '2 descriptive', 1: '1 placeholder', 0: 'untagged (1)'}
STYLE = '''  <style>
    .card { fill: #0d1117; stroke: #30363d; } .strong { fill: #f0f6fc; } .muted { fill: #8b949e; }
    .grid { stroke: #30363d; } .up { fill: #3fb950; } .down { fill: #f85149; }
    .s-exact { fill: #3fb950; } .s-padheld { fill: #7ee787; } .s-notexact { fill: #d29922; } .s-stub { fill: #a371f7; }
    .s-third { fill: #238636; } .s-linker { fill: #1b4d2b; } .s-unattr { fill: #30363d; }
    .l-exact { stroke: #3fb950; } .l-written { stroke: #58a6ff; }
    @media (prefers-color-scheme: light) {
      .card { fill: #ffffff; stroke: #d0d7de; } .strong { fill: #1f2328; } .muted { fill: #59636e; }
      .grid { stroke: #d0d7de; } .up { fill: #1a7f37; } .down { fill: #cf222e; }
      .s-exact { fill: #1a7f37; } .s-padheld { fill: #2da44e; } .s-third { fill: #4ac26b; } .s-linker { fill: #aceebb; } .s-unattr { fill: #d0d7de; }
      .l-exact { stroke: #1a7f37; } .l-written { stroke: #0969da; }
    }
  </style>
'''


def esc(s):
    return html.escape(str(s), quote=True)


def pct(n, d):
    return 100.0 * n / d if d else 0.0


def fmt(n):
    return '{:,}'.format(int(n))


def svg_open(w, h, title, desc):
    return ('<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d" role="img" '
            'aria-labelledby="title desc">\n  <title id="title">%s</title>\n  <desc id="desc">%s</desc>\n'
            % (w, h, w, h, esc(title), esc(desc))) + STYLE + \
        '  <rect class="card" x="0.5" y="0.5" width="%d" height="%d" rx="12"/>\n' % (w - 1, h - 1) + \
        '  <g font-family="%s">\n' % FONT


def stacked(x, y, w, h, parts, cls_prefix='s-', colors=None):
    """Stacked horizontal bar. parts: [(key, value)]; returns svg text (value sum is the whole)."""
    total = sum(v for _, v in parts) or 1
    out, cx = [], x
    out.append('<clipPath id="clip%d"><rect x="%s" y="%s" width="%s" height="%s" rx="%s"/></clipPath>'
               % (int(y), x, y, w, h, h / 2))
    out.append('<g clip-path="url(#clip%d)">' % int(y))
    for key, v in parts:
        ww = w * v / total
        if ww <= 0:
            continue
        fill = ' class="%s%s"' % (cls_prefix, key) if colors is None else ' fill="%s"' % colors[key]
        out.append('<rect x="%.2f" y="%s" width="%.2f" height="%s"%s/>' % (cx, y, ww, h, fill))
        cx += ww
    out.append('</g>')
    return ''.join(out)


def render_card(r, names, hist, today_label):
    c, tot = r.counts, r.total
    rebuilt = sum(c[s] for s in REBUILT)
    rebuilt_p = pct(rebuilt, tot)
    exact = proven(c)
    written = exact + c['notexact']
    own = own_code(tot, c)
    delta = ''
    prev = [h for h in hist if h['date'] < today_label]
    if prev:
        p = prev[-1]
        d = rebuilt_p - pct(sum(int(p.get('bytes_' + s) or 0) for s in REBUILT), int(p['text_bytes']) or tot)
        if abs(d) >= 0.005:
            delta = '<tspan class="%s" dx="10" font-size="13" font-weight="600">%s %.2f</tspan>' % (
                'up' if d >= 0 else 'down', '▲' if d >= 0 else '▼', abs(d))
    eb = names['eb']
    ntot = sum(eb.values()) or 1
    W, H = 880, 536
    o = [svg_open(W, H, 'Earth & Beyond client rebuild: %.2f%% of .text rebuilt; of our own code %.2f%% byte-exact, '
                  '%.2f%% written in C++' % (rebuilt_p, pct(exact, own), pct(written, own)),
                  '%s of %s bytes of client.exe .text are rebuilt: %s byte for byte from source, the rest runtime libraries '
                  'and linker output; of the %s bytes of E&B\'s own code (.text less runtime and linker output) %s are '
                  'written in C++.' % (fmt(rebuilt), fmt(tot), fmt(exact), fmt(own), fmt(written)))]
    o.append('    <text x="28" y="30" class="muted" font-size="13" font-weight="600" letter-spacing="1.3">'
             'EARTH &amp; BEYOND CLIENT · REBUILD PROGRESS</text>\n')
    # bar 1
    o.append('    <text x="28" y="64" class="strong" font-size="15" font-weight="600">Bytes rebuilt%s</text>\n' % delta)
    o.append('    <text x="852" y="64" class="strong" font-size="20" font-weight="700" text-anchor="end">%.2f%%</text>\n' % rebuilt_p)
    o.append('    ' + stacked(28, 74, 824, 16, [(s, c[s]) for s in DISPLAY]) + '\n')
    lx = 28
    for s in DISPLAY:
        if not c[s]:                    # no legend entry for an empty state (the row holds six)
            continue
        label = '%s %.1f%%' % (SHORT[s], pct(c[s], tot))
        o.append('    <rect x="%d" y="100" width="9" height="9" rx="2" class="s-%s"/>' % (lx, s))
        o.append('<text x="%d" y="108.5" class="muted" font-size="11.5">%s</text>\n' % (lx + 14, esc(label)))
        lx += 14 + int(len(label) * 6.1) + 18
    o.append('    <text x="28" y="128" class="muted" font-size="12.5">%s of %s bytes of client.exe\'s .text:</text>\n'
             % (fmt(rebuilt), fmt(tot)))
    o.append('    <text x="28" y="143" class="muted" font-size="12.5">%s KB byte-exact '
             'from source, %s KB runtime and D3DX, %s KB the linker\'s thunks, padding and EH stubs.</text>\n'
             % (fmt(exact // 1024), fmt(c['third'] // 1024), fmt(c['linker'] // 1024)))
    # bar 2
    o.append('    <text x="28" y="164" class="strong" font-size="15" font-weight="600">Written in C++'
             '<tspan class="muted" font-size="12.5" font-weight="400" dx="8">of E&amp;B\'s own code</tspan></text>\n')
    o.append('    <text x="852" y="164" class="strong" font-size="20" font-weight="700" text-anchor="end">%.2f%%</text>\n' % pct(written, own))
    o.append('    ' + stacked(28, 174, 824, 16, [('exact', c['exact']), ('padheld', c['padheld']),
                                                  ('notexact', c['notexact']), ('unattr', own - written)]) + '\n')
    o.append('    <text x="28" y="208" class="muted" font-size="12.5">Own code (.text less runtime and linker, %s bytes): '
             '%.2f%% byte-exact (%.2f%% pad-held, D294) + %.2f%% NOT EXACT (D64); no stubs.</text>\n'
             % (fmt(own), pct(exact, own), pct(c['padheld'], own), pct(c['notexact'], own)))
    # bar 3: names
    unt = eb[0]
    o.append('    <text x="28" y="248" class="strong" font-size="15" font-weight="600">Readable names (certainty scale)</text>\n')
    o.append('    <text x="852" y="248" class="strong" font-size="20" font-weight="700" text-anchor="end">%.1f%% at 5</text>\n'
             % pct(eb[5] + eb[4], ntot))
    o.append('    ' + stacked(28, 258, 824, 16, [(k, eb[k]) for k in (5, 4, 3, 2, 1, 0)], cls_prefix='', colors=NAME_COLORS) + '\n')
    lx = 28
    for k in (5, 4, 3, 2, 1, 0):
        label = '%s %.1f%%' % (NAME_LABELS[k], pct(eb[k], ntot))
        o.append('    <rect x="%d" y="284" width="9" height="9" rx="2" fill="%s"/>' % (lx, NAME_COLORS[k]))
        o.append('<text x="%d" y="292.5" class="muted" font-size="11.5">%s</text>\n' % (lx + 14, esc(label)))
        lx += 14 + int(len(label) * 6.1) + 12
    o.append('    <text x="28" y="312" class="muted" font-size="12.5">%s declarations in E&amp;B code (types, functions, members, '
             'globals, parameters, locals; app/ only). No NAME tag yet, so score 1: %s, mostly parameters and locals.</text>\n'
             % (fmt(ntot), fmt(unt)))
    o.append('    <text x="28" y="332" class="muted" font-size="12.5">Beside the scale: %s declarations in the imported EA '
             'library code (EA source, EA\'s names, not scored).</text>\n' % fmt(names['ea']))
    # per-library functions
    o.append('    <text x="28" y="372" class="strong" font-size="15" font-weight="600">Functions proven, by library</text>\n')
    fn = r.sets.fn_by_lib
    x = 28
    y = 394
    for lib in LIBS:
        n = fn.get(lib, 0)
        o.append('    <text x="%d" y="%d" class="strong" font-size="16" font-weight="700">%s</text>' % (x, y, fmt(n)))
        o.append('<text x="%d" y="%d" class="muted" font-size="11.5">%s</text>\n' % (x, y + 15, esc(lib)))
        x += 77
    o.append('    <text x="28" y="432" class="muted" font-size="12.5">%s functions byte-exact in all (%s file-and-address pairs; '
             'a function can be proven by two files, and D54 adds %s identical copies).</text>\n'
             % (fmt(r.exact_functions), fmt(r.sets.pairs), fmt(len(r.sets.amb - r.sets.exact))))
    # footnote
    foot = ['Counting rule changed on %s (D80): identical functions that differ only in a relocation target are told apart, so earlier '
            'days under-count.' % RULE_CHANGE,
            'Measured from committed data only (tools/progress.py); NOT EXACT placement: %d entries located, %d charged a median '
            'function (%s bytes).' % (r.located, r.unresolved, fmt(r.avg_ne)),
            'Alignment fill (0xCC / 0x90 / unreferenced 0x00 runs before an aligned verified start) is charged to the '
            'function before it, on every day of the history.',
            'Updated %s.' % today_label]
    for i, t in enumerate(foot):
        o.append('    <text x="28" y="%d" class="muted" font-size="11">%s</text>\n' % (464 + i * 16, esc(t)))
    o.append('  </g>\n</svg>\n')
    return ''.join(o)


def render_chart(hist):
    W, H = 880, 300
    o = [svg_open(W, H, 'Earth & Beyond client rebuild over time',
                  'Share of E&B\'s own code (client.exe .text less runtime libraries and linker output) that is '
                  'byte-exact and that is written in C++, per day.')]
    o.append('    <text x="28" y="30" class="muted" font-size="13" font-weight="600" letter-spacing="1.3">'
             'EARTH &amp; BEYOND CLIENT · OVER TIME</text>\n')
    o.append('    <line x1="400" x2="424" y1="25" y2="25" class="l-exact" stroke-width="3"/>'
             '<text x="430" y="29" class="muted" font-size="12">byte-exact</text>'
             '<line x1="520" x2="544" y1="25" y2="25" class="l-written" stroke-width="3"/>'
             '<text x="550" y="29" class="muted" font-size="12">written in C++ (exact + NOT EXACT)</text>\n')
    o.append('    <text x="70" y="44" class="muted" font-size="11">%% of E&amp;B\'s own code (.text less runtime and '
             'linker output)</text>\n'.replace('%%', '%'))
    px, py, pw, ph = 70, 52, 770, 190
    rows = [h for h in hist if int(h['text_bytes'] or 0)]
    if not rows:
        o.append('  </g>\n</svg>\n')
        return ''.join(o)
    own = [own_code(int(h['text_bytes']), {s: int(h['bytes_' + s]) for s in ('third', 'linker')}) for h in rows]
    ex = [pct(proven(h), n) for h, n in zip(rows, own)]
    wr = [pct(proven(h) + int(h['bytes_notexact']), n) for h, n in zip(rows, own)]
    top = max(wr + ex + [1.0])
    step = next(s for s in (1, 2, 5, 10, 20, 25, 50) if top / s <= 5)
    ymax = min(100, -(-top // step) * step)          # a share never passes 100 %
    d0 = datetime.date.fromisoformat(rows[0]['date'])
    d1 = datetime.date.fromisoformat(rows[-1]['date'])
    span = max(1, (d1 - d0).days)

    def X(d):
        return px + pw * ((datetime.date.fromisoformat(d) - d0).days / span if len(rows) > 1 else 0.5)

    def Y(v):
        return py + ph * (1 - v / ymax)
    for k in range(0, int(ymax // step) + 1):
        v = k * step
        o.append('    <line x1="%d" x2="%d" y1="%.1f" y2="%.1f" class="grid"/><text x="%d" y="%.1f" class="muted" '
                 'font-size="11.5" text-anchor="end">%g%%</text>\n' % (px, px + pw, Y(v), Y(v), px - 8, Y(v) + 4, v))
    # dated ticks: every day while they fit (~60 px each), else every 2nd, 7th, 14th ... day from the first
    every = next(k for k in (1, 2, 7, 14, 28, 56, 91) if span / k <= pw / 60 or k == 91)
    for k in range(0, span + 1, every):
        d = d0 + datetime.timedelta(days=k)
        x = X(d.isoformat())
        o.append('    <line x1="%.1f" x2="%.1f" y1="%d" y2="%d" class="grid"/><text x="%.1f" y="%d" class="muted" '
                 'font-size="11.5" text-anchor="middle">%s %d</text>\n'
                 % (x, x, py + ph, py + ph + 5, x, py + ph + 20, d.strftime('%b'), d.day))
    if d0 <= datetime.date.fromisoformat(RULE_CHANGE) <= d1:
        x = X(RULE_CHANGE)
        o.append('    <line x1="%.1f" x2="%.1f" y1="%d" y2="%d" class="grid" stroke-dasharray="4 3"/>'
                 '<text x="%.1f" y="%d" class="muted" font-size="11" text-anchor="start">counting rule D80</text>\n'
                 % (x, x, py, py + ph, x + 4, py + ph // 3))
    for cls, vals in (('l-written', wr), ('l-exact', ex)):
        pts = ' '.join('%.1f,%.1f' % (X(h['date']), Y(v)) for h, v in zip(rows, vals))
        o.append('    <polyline points="%s" fill="none" class="%s" stroke-width="2.5" stroke-linejoin="round"/>\n' % (pts, cls))
        for h, v in zip(rows, vals):
            o.append('    <circle cx="%.1f" cy="%.1f" r="3.2" class="%s" fill="none" stroke-width="2"><title>%s: %.2f%%</title></circle>\n'
                     % (X(h['date']), Y(v), cls, h['date'], v))
    o.append('    <text x="28" y="%d" class="muted" font-size="11">One point per day, from that day\'s last commit; '
             'the D80 rule change (%s) makes earlier days under-count; every day is measured under '
             'today\'s other rules.</text>\n' % (H - 14, RULE_CHANGE))
    o.append('  </g>\n</svg>\n')
    return ''.join(o)


def bins_of(buf, lo, hi, tab, n):
    """Per bin: counts of each state for the bytes lo..hi of the executable."""
    s0, e0 = lo - tab.text_va, hi - tab.text_va
    size = e0 - s0
    out = []
    for b in range(n):
        a = s0 + size * b // n
        z = s0 + size * (b + 1) // n
        seg = buf[a:z]
        out.append([seg.count(CODE[s]) for s in STATES])
    return out


def render_map(r):
    tab = r.tab
    rows = region_table(r)
    W = 880
    body = []
    body.append('    <text x="28" y="30" class="muted" font-size="13" font-weight="600" letter-spacing="1.3">'
                'EARTH &amp; BEYOND CLIENT · MAP OF .TEXT</text>\n')
    lx = 28
    for s in DISPLAY:
        body.append('    <rect x="%d" y="44" width="9" height="9" rx="2" class="s-%s"/><text x="%d" y="52.5" class="muted" '
                    'font-size="11.5">%s</text>\n' % (lx, s, lx + 13, esc(SHORT[s])))
        lx += 13 + int(len(SHORT[s]) * 6.2) + 16
    strips = [('E&B\'s own code: 0x%X-0x%X (%s KB), reached through the thunk table'
               % (tab.text_va, LIB_START, fmt((LIB_START - tab.text_va) // 1024)), tab.text_va, LIB_START),
              ('Libraries and runtime: 0x%X-0x%X (%s KB)'
               % (LIB_START, tab.text_end, fmt((tab.text_end - LIB_START) // 1024)), LIB_START, tab.text_end)]
    y = 82
    NB = 412
    for title, lo, hi in strips:
        body.append('    <text x="28" y="%d" class="strong" font-size="12.5" font-weight="600">%s</text>\n' % (y, esc(title)))
        body.append('    <g>')
        bw = 824.0 / NB
        for bi, cnt in enumerate(bins_of(r.buf, lo, hi, tab, NB)):
            tot = sum(cnt) or 1
            yy = y + 8
            hh = 44
            for s, v in sorted(zip(STATES, cnt), key=lambda sv: DISPLAY.index(sv[0])):
                if v <= 0:
                    continue
                h = hh * v / tot
                body.append('<rect x="%.2f" y="%.2f" width="%.2f" height="%.2f" class="s-%s"/>' % (28 + bi * bw, yy, bw + 0.3, h, s))
                yy += h
        body.append('</g>\n')
        if lo == LIB_START:
            for name, a, b in REGIONS:
                if a >= LIB_START and b is not None and b - a > 40000:
                    x = 28 + 824.0 * (a - lo) / (hi - lo)
                    body.append('    <line x1="%.1f" x2="%.1f" y1="%d" y2="%d" class="grid"/>\n' % (x, x, y + 8, y + 58))
                    body.append('    <text x="%.1f" y="%d" class="muted" font-size="10" transform="rotate(35 %.1f %d)">%s</text>\n'
                                % (x + 2, y + 70, x + 2, y + 70, esc(name)))
            y += 104
        else:
            y += 84
    body.append('    <text x="28" y="%d" class="strong" font-size="12.5" font-weight="600">By region</text>\n' % y)
    y += 20
    # columns: (x, anchor, header)
    cols = [(28, 'start', 'Region'), (150, 'start', 'Address range'), (330, 'end', 'KB'), (400, 'end', 'exact'),
            (470, 'end', 'pad-held'), (540, 'end', 'CRT/3rd'), (605, 'end', 'linker'), (680, 'end', 'NOT EX.'),
            (735, 'end', 'stub'), (810, 'end', 'unattr.')]
    for x, an, hd in cols:
        body.append('    <text x="%d" y="%d" text-anchor="%s" class="muted" font-size="11" font-weight="600">%s</text>\n'
                    % (x, y, an, hd))
    y += 4
    body.append('    <line x1="28" x2="852" y1="%d" y2="%d" class="grid"/>\n' % (y, y))
    for row in rows:
        y += 17
        size = row['size'] or 1
        vals = [row['name'], '0x%X-0x%X' % (row['lo'], row['hi']), fmt(round(row['size'] / 1024))] + \
            ['%.1f%%' % pct(row[k], size) for k in DISPLAY]
        for (x, an, _), v in zip(cols, vals):
            body.append('    <text x="%d" y="%d" text-anchor="%s" class="strong" font-size="11">%s</text>\n' % (x, y, an, esc(v)))
    y += 22
    body.append('    <text x="28" y="%d" class="muted" font-size="10.5">Region boundaries follow the runs of proven functions in '
                'docs/data (docs/binary.md section 2). Each column is the share of the region\'s bytes.</text>\n' % y)
    H = y + 22
    head = svg_open(W, H, 'Map of client.exe by address',
                    'The executable .text in address order, coloured by what is rebuilt, with a table per library region.')
    return head + ''.join(body) + '  </g>\n</svg>\n'


# ------------------------------------------------------------------------------------ exact image

def read_image_history(path=None):
    try:
        with open(path or IMAGE_CSV, encoding='utf-8', newline='') as f:
            return list(csv.DictReader(f))
    except OSError:
        return []


def image_row(date, commit, kind, masked=None, percent=None, sections=None, total=IMAGE_TOTAL):
    """One measurement. masked None: only the percentage is known. sections: {'.text': equal bytes, ...}."""
    if percent is None:
        percent = pct(masked, total)
    row = {'date': date, 'commit': commit, 'kind': kind, 'masked': '' if masked is None else str(masked),
           'total': str(total), 'percent': '%.2f' % percent}
    for name, _ in IMAGE_SECTIONS:
        v = (sections or {}).get(name)
        row[name[1:]] = '' if v is None else str(v)
    return row


def append_image(row, path=None):
    """Append a row; a row of the same date, commit (when known) and kind, or an identical one, is replaced."""
    rows = [x for x in read_image_history(path)
            if x != row and not (row['commit'] and all(x[k] == row[k] for k in ('date', 'commit', 'kind')))]
    rows.append(row)
    with open(path or IMAGE_CSV, 'w', encoding='utf-8', newline='') as f:
        w = csv.DictWriter(f, IMAGE_FIELDS, lineterminator='\n')
        w.writeheader()
        w.writerows(rows)


def row_of_summary(path, date, commit, kind):
    """imagediff.py's summary.json as a history row."""
    with open(path, encoding='utf-8') as f:
        d = json.load(f)
    link = d.get('link')
    if kind == 'two-stage' and link and link.get('stage2') != 'incremental':
        # a full or unknown stage-2 link measures another image than the two-stage build (T1, 2026-12-13)
        sys.exit('progress.py: %s: stage 2 was a %s link, not incremental: not a two-stage figure; '
                 'rebuild and measure again' % (path, link.get('stage2')))
    secs ={s['name']: s['equal'] for s in d['sections']}
    return image_row(date, commit, kind, d['masked']['equal_bytes'], sections=secs,
                     total=d['masked']['client_bytes'])


def render_image(rows):
    W, H = 880, 512
    latest = {x['kind']: x for x in rows}
    main = latest.get('two-stage')
    main_p = float(main['percent']) if main else 0.0
    o = [svg_open(W, H, 'Earth & Beyond client rebuild, exact image: %.2f%% of client.exe equal byte for byte' % main_p,
                  'Bytes of the built image equal to EA\'s client.exe at the same place (masked of %s bytes): the '
                  'two-stage exact image per section, the one-link exact build and the one client build, and the '
                  'two-stage figure over time.' % fmt(IMAGE_TOTAL))]
    o.append('    <text x="28" y="30" class="muted" font-size="13" font-weight="600" letter-spacing="1.3">'
             'EARTH &amp; BEYOND CLIENT · EXACT IMAGE</text>\n')

    def bar(x, y, w, h, p):
        return '    ' + stacked(x, y, w, h, [('exact', p), ('unattr', 100 - p)]) + '\n'

    def figure(kind, label, y):
        x = latest.get(kind)
        p = float(x['percent']) if x else 0.0
        o.append('    <text x="28" y="%d" class="strong" font-size="15" font-weight="600">%s</text>\n' % (y, esc(label)))
        o.append('    <text x="852" y="%d" class="strong" font-size="20" font-weight="700" text-anchor="end">%s</text>\n'
                 % (y, '%.2f%%' % p if x else 'not measured'))
        o.append(bar(28, y + 9, 824, 12, p))
        if not x:
            return
        n = ('%s of %s bytes' % (fmt(int(x['masked'])), fmt(int(x['total']))) if x['masked']
             else 'byte count not recorded')
        o.append('    <text x="28" y="%d" class="muted" font-size="11.5">%s, measured %s%s</text>\n'
                 % (y + 37, n, x['date'][:10], ' at ' + x['commit'] if x['commit'] else ''))

    figure(*IMAGE_KINDS[0], 64)
    secs = main or {}
    for i, (name, size) in enumerate(IMAGE_SECTIONS):
        y = 124 + i * 19
        v = secs.get(name[1:]) or ''
        p = pct(int(v), size) if v else 0.0
        o.append('    <text x="44" y="%d" class="strong" font-size="12">%s</text>\n' % (y, name))
        o.append(bar(110, y - 8, 420, 8, p))
        o.append('    <text x="852" y="%d" class="muted" font-size="11.5" text-anchor="end">%s</text>\n'
                 % (y, '%s of %s bytes · %.2f%%' % (fmt(int(v)), fmt(size), p) if v else 'not recorded'))
    figure(*IMAGE_KINDS[1], 232)
    figure(*IMAGE_KINDS[2], 290)

    # history: the two-stage figure
    pts = [x for x in rows if x['kind'] == 'two-stage']
    o.append('    <text x="28" y="354" class="strong" font-size="15" font-weight="600">Two-stage image over time</text>\n')
    px, py, pw, ph = 70, 364, 770, 90
    if pts:
        def when(x):
            return datetime.datetime.fromisoformat(x['date']).timestamp()
        t0, t1 = when(pts[0]), max(when(x) for x in pts)

        def X(x):
            return px + pw * ((when(x) - t0) / (t1 - t0) if t1 > t0 else 0.5)

        def Y(v):
            return py + ph * (1 - v / 100.0)
        for v in (0, 50, 100):
            o.append('    <line x1="%d" x2="%d" y1="%.1f" y2="%.1f" class="grid"/><text x="%d" y="%.1f" class="muted" '
                     'font-size="11" text-anchor="end">%d%%</text>\n' % (px, px + pw, Y(v), Y(v), px - 8, Y(v) + 4, v))
        day = datetime.date.fromisoformat(pts[0]['date'][:10])
        while True:
            t = datetime.datetime(day.year, day.month, day.day).timestamp()
            if t > t1:
                break
            if t >= t0:
                o.append('    <text x="%.1f" y="%d" class="muted" font-size="11" text-anchor="middle">%s %d</text>\n'
                         % (px + pw * (t - t0) / max(t1 - t0, 1), py + ph + 17, day.strftime('%b'), day.day))
            day += datetime.timedelta(days=1)
        o.append('    <polyline points="%s" fill="none" class="l-exact" stroke-width="2.5" stroke-linejoin="round"/>\n'
                 % ' '.join('%.1f,%.1f' % (X(x), Y(float(x['percent']))) for x in pts))
        for x in pts:
            o.append('    <circle cx="%.1f" cy="%.1f" r="3.2" class="l-exact" fill="none" stroke-width="2">'
                     '<title>%s: %s%%</title></circle>\n' % (X(x), Y(float(x['percent'])), x['date'], x['percent']))
    o.append('    <text x="28" y="%d" class="muted" font-size="11">tools/re/imagediff.py against EA\'s client.exe, '
             'masked (D286); two-stage is D313 / D314. From docs/data/image-history.csv.</text>\n' % (H - 14))
    o.append('  </g>\n</svg>\n')
    return ''.join(o)


# ------------------------------------------------------------------------------------ driver

def write_text(path, text):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(text)


def readme_images(body):
    """The card lines of README.md's progress block, the image card among them."""
    imgs = [l for l in body.split('\n') if l.startswith(('[![', '!['))]
    if IMAGE_README not in imgs:
        imgs.append(IMAGE_README)
    return '\n\n'.join(imgs)


def add_image_card():
    """Put the image card into README.md's progress block, leaving the status line alone."""
    path = os.path.join(ROOT, 'README.md')
    try:
        t = open(path, encoding='utf-8', newline='').read()
    except OSError:
        return
    end = '<!-- progress:end -->'
    j = t.find(end)
    if j >= 0 and IMAGE_README not in t:
        write_text(path, t[:j].rstrip('\n') + '\n\n' + IMAGE_README + '\n' + t[j:])


def update_readme(r, names):
    """The one-line status above the card, between the progress markers."""
    path = os.path.join(ROOT, 'README.md')
    try:
        t = open(path, encoding='utf-8', newline='').read()
    except OSError:
        return
    c, tot = r.counts, r.total
    eb = names['eb']
    ntot = sum(eb.values()) or 1
    own = own_code(tot, c)
    line = ("As of %s, **%.2f%%** of client.exe's `.text` is rebuilt: %.2f%% byte for byte from source, "
            "%.2f%% runtime libraries and linker output. Of E&B's own code (`.text` less runtime and linker output), "
            "**%.2f%%** is byte-exact (%s functions) and **%.2f%%** written in C++. "
            "Of %s declarations in E&B's code, **%.1f%%** score 5 on the name-certainty scale "
            "(%.1f%% carry no tag yet)."
            % (datetime.date.today().isoformat(), pct(sum(c[s] for s in REBUILT), tot), pct(proven(c), tot),
               pct(c['third'] + c['linker'], tot), pct(proven(c), own), fmt(r.exact_functions),
               pct(proven(c) + c['notexact'], own), fmt(ntot), pct(eb[5] + eb[4], ntot), pct(eb[0], ntot)))
    a, b = '<!-- progress:start -->', '<!-- progress:end -->'
    i, j = t.find(a), t.find(b)
    if i < 0 or j < 0:
        return
    body = t[i + len(a):j]
    imgs = readme_images(body)
    new = t[:i + len(a)] + '\n' + line + '\n\n' + imgs + '\n' + t[j:]
    if new != t:
        write_text(path, new)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--history', action='store_true', help='backfill the days missing from the history CSV')
    ap.add_argument('--rebuild', action='store_true', help='with --history: recompute every day')
    ap.add_argument('--today', action='store_true', help='add or replace today\'s row from the working tree')
    ap.add_argument('--print', action='store_true', dest='show', help='print the numbers, write no files')
    ap.add_argument('--no-names', action='store_true', help='skip the declaration census (slow)')
    ap.add_argument('--readme', action='store_true', help='rewrite the status line in README.md')
    ap.add_argument('--fill-table', action='store_true', help='rewrite %s from client.exe and stop' % FILL_TABLE)
    ap.add_argument('--image', metavar='SUMMARY_JSON', help="append imagediff's summary.json to %s, write the "
                    'image card and stop' % (DATA + '/image-history.csv'))
    ap.add_argument('--kind', choices=[k for k, _ in IMAGE_KINDS], help='with --image: what was measured')
    ap.add_argument('--date', help='with --image: the measurement date (default today)')
    ap.add_argument('--commit', help='with --image: the measured commit (default HEAD)')
    a = ap.parse_args()
    if a.image:
        if not a.kind:
            ap.error('--image needs --kind')
        commit = a.commit or git('rev-parse', '--short=9', 'HEAD').decode().strip()
        row = row_of_summary(a.image, a.date or datetime.date.today().isoformat(), commit, a.kind)
        print('%s %s %s: %s%% (%s of %s)' % (row['date'], row['kind'], commit, row['percent'], row['masked'], row['total']))
        if a.show:
            return
        append_image(row)
        write_text(os.path.join(SVG_DIR, 'progress_image.svg'), render_image(read_image_history()))
        add_image_card()
        print('wrote docs/data/image-history.csv, docs/progress_image.svg')
        return
    if a.fill_table:
        print('%s: %d fill runs' % (FILL_TABLE, build_fill_table(os.path.join(ROOT, FILL_TABLE))))
        return

    src = Src(None)
    tab = Tables(src)
    r = measure(src, tab)
    today = datetime.date.today().isoformat()
    head = git('rev-parse', '--short=8', 'HEAD').decode().strip()
    hist = None
    if a.history or a.today:
        rows = backfill(tab, a.rebuild, today) if a.history else {x['date']: x for x in read_history()}
        if a.today or a.history:
            rows[today] = row_of(today, head, r)
        hist = list(rows.values())
        if not a.show:
            write_history(hist)
    if hist is None:
        hist = read_history()
    names = names_summary() if not a.no_names else {'eb': {5: 1, 4: 0, 3: 0, 2: 0, 1: 0, 0: 0}, 'ea': 0}
    c = r.counts
    print('.text %s bytes' % fmt(r.total))
    for s in DISPLAY:
        print('  %-30s %10s  %6.2f%%' % (STATE_NAMES[s], fmt(c[s]), pct(c[s], r.total)))
    print('  rebuilt (exact + pad-held + third-party + linker): %.2f%%' % pct(sum(c[s] for s in REBUILT), r.total))
    own = own_code(r.total, c)
    print('  own code (.text less third-party and linker): %s bytes; byte-exact (with pad-held) %.2f%%, written in C++ '
          '(exact + pad-held + NOT EXACT) %.2f%%' % (fmt(own), pct(proven(c), own), pct(proven(c) + c['notexact'], own)))
    print('  pad-held functions %d (docs/data/pad-held.json, not exact at this commit)' % r.padheld_functions)
    print('  exact functions %s, pairs %s; NOT EXACT located %d, unplaced %d (median %d bytes); sizes estimated for %d functions'
          % (fmt(r.exact_functions), fmt(r.sets.pairs), r.located, r.unresolved, r.avg_ne, r.tab.estimated_sizes))
    if r.fill:
        f = r.fill
        print('  alignment fill: %d runs, %s bytes charged to the function before (%s); zero runs with a relocation '
              'target rejected: %d runs, %s bytes' % (f['runs'], fmt(sum(f['by_state'].values())),
              ', '.join('%s %s' % (SHORT[s], fmt(f['by_state'][s])) for s in DISPLAY if f['by_state'][s]),
              f['zero_rejected'][0], fmt(f['zero_rejected'][1])))
    eb = names['eb']
    nt = sum(eb.values())
    print('  names: ' + ', '.join('%d: %d (%.1f%%)' % (k, eb[k], pct(eb[k], nt)) for k in (5, 4, 3, 2, 1)) +
          '; untagged (0): %d; EA source %d' % (eb[0], names['ea']))
    if a.show:
        return
    write_text(os.path.join(SVG_DIR, 'progress.svg'), render_card(r, names, hist, today))
    write_text(os.path.join(SVG_DIR, 'progress_chart.svg'), render_chart(hist))
    write_text(os.path.join(SVG_DIR, 'progress_map.svg'), render_map(r))
    write_text(os.path.join(SVG_DIR, 'progress_image.svg'), render_image(read_image_history()))
    if a.readme:
        update_readme(r, names)
    print('wrote docs/progress.svg, docs/progress_chart.svg, docs/progress_map.svg, docs/progress_image.svg')


if __name__ == '__main__':
    main()
