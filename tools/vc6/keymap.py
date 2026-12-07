#!/usr/bin/env python3
"""keymap.py: the key-deficit map of the residue-held pairs and a cross-file solver for it.

c2 breaks some optimizer ties by c1xx key % 64 (docs/workflow.md 3.4, "The pads and the key residue"); a declaration our
headers lack at position p shifts the key of every symbol made after p in that unit. keyshift.py measures the uniform
window (n keys at the unit's start); this tool measures where a pair's window depends on the position of the shift,
and solves for deficits (header or position, keys mod 64) that make the most residue-held pairs exact while every pair
exact now stays exact.

  keymap.py measure FILE VARIANT... [--host IP | --pool K] [--fresh]
      like keyshift.py shift, with positions inside the unit too. A VARIANT is a comma list of POS:N (N keys, `extern
      int` declarations, inserted before POS). POS: an include boundary (profile.tsv's index; 0 the unit's start; E its
      end), iIDX (a line index of the faithful text, at top level), @LINE (the first top-level point at or after LINE
      of the unit's own .cpp) or @NAME#LINE (the same in the file whose base name is NAME). Results (exact address ->
      symbol per variant, each POS's resolved index) accumulate in .work/keymap/<stem>/measure.json.
  keymap.py locate FILE N [--host IP | --pool K]
      compiles the unit with N keys at its start (an N in the window of the pairs to be found), /FAs: records per exact
      address its symbol and the faithful-text index of its definition (its first `; LINE :` listing line), and the
      unit's include boundaries, in .work/keymap/<stem>/unit.json.
  keymap.py windows [STEM...]
      per target pair (targets.txt) its window at every measured position, the definition index, and whether the
      window is position-free (the same at the unit's start and just before the definition).
  keymap.py solve [--targets FILE] [--candidates FILE] [--top K] [--md OUT]
      the solver: single deficits (header end, keys mod 64) ranked by pairs fixed with none of the pairs exact now
      broken, then pairs of them; per file the deficits right after its includes that fix all its pairs; a candidate
      list (HEADER KEYS per line, or E1's markdown table: a .h name and a signed key count on one line) is checked
      against the measured windows. --md writes the keymap.md report.

Windows: keyshift.py's shift.json (0:N variants, the uniform window) and measure.json's single-POS variants. A pair's
window at a deficit position q is the measured window of the nearest measured position at or before q when the next
measured position after q has the same window (inferred: no used symbol declared between), else unknown. Deficits
after a definition do not touch it. Several deficits before one pair: their sum, when all sit in one window region;
else the pair is listed to be confirmed with a measure variant.

  keymap.py slots SPEC / defkeys FILE / predict SPEC / confirm SPEC [STEM...]
      slots: per deficit of SPEC its alike headers and, per pair it fixes, the window (after one used-symbol break,
      before the next) a declaration must sit in; defkeys: every top-level block's key count of the unit's .cpp.

What predict / solve stand for, and what they do not (calibrated against H1's verify, 2026-12-06):
  * They model n OPAQUE keys (`extern int`s nothing uses) at a header's end, on the head the windows were measured
    on. Re-measure after every landing: windows measured on an older head are a different map.
  * A real change is opaque only if the pair's own code uses none of what it declares. A declaration the pair uses
    (an overload its template calls, an inline it expands, a type it names) moves that symbol's own key and the
    order of the symbols around it. No count of opaque keys stands for that, and predict is then wrong in both
    directions (H1: strconv_lib.h's overload set, predicted 2 fixed / 2 broken, measured 4 fixed / 3 broken, other pairs).
  * Keys inside a class or a header's middle equal keys at its end only when no used symbol is declared between.
  So predict ranks positions and counts, which tells an evidence hunt where to look and how many keys to look for.
  Only `confirm` (the measured virtual keys) or the real change through verify counts as a result.
"""
import argparse
import json
import os
import re
import shutil
import sys
import time
from collections import defaultdict
from itertools import combinations

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
import keyshift as ks  # noqa: E402

REPO = ks.REPO
OUT = os.path.join(REPO, '.work', 'keymap')
TARGETS = os.path.join(REPO, '.work', 'run-2026-12-06', 'targets.txt')
ALL = frozenset(range(64))


# ---------------------------------------------------------------- the text side (pure; tested)

def base(path):
    return re.split(r'[\\/]', path)[-1].lower()


def is_top(i, lines, srcmap):
    """Index I is a clean place for a declaration: top level (srcmap) and the text before it ends a declaration
    (faithful's statement tracking does not see `inline`, `template <...>` or a return type on its own line)."""
    if i >= len(lines):
        return True
    if i < 0 or not srcmap[i][2]:
        return False
    j = i - 1
    while j >= 0 and not lines[j].strip():
        j -= 1
    if j < 0:
        return True
    prev = lines[j].rstrip()
    return prev.lstrip().startswith('#') or prev.endswith((';', '}', '{'))


def top_before(i, lines, srcmap):
    """The nearest clean index at or before I."""
    i = min(i, len(lines))
    while i > 0 and not is_top(i, lines, srcmap):
        i -= 1
    return i


def resolve(pos, lines, bounds, srcmap):
    """POS (see measure) -> an index of LINES (insert before it)."""
    if pos == 'E':
        return len(lines)
    if pos[0] == 'i':
        idx = int(pos[1:])
        if not (0 <= idx <= len(lines)) or not is_top(idx, lines, srcmap):
            raise SystemExit(f'keymap: index {idx} is not at top level')
        return idx
    if pos[0] == '@':
        spec = pos[1:]
        if '#' in spec:
            name, line = spec.rsplit('#', 1)
            want = lambda f: f is not None and base(f) == name.lower()  # noqa: E731
        else:
            main = srcmap_main(srcmap)
            name, line = main, spec
            want = lambda f: f == main  # noqa: E731
        line = int(line)
        for i, (f, ln, top) in enumerate(srcmap):
            if top and ln is not None and ln >= line and want(f) and is_top(i, lines, srcmap):
                return i
        raise SystemExit(f'keymap: no top-level point at or after {name} line {line}')
    k = int(pos)
    return 0 if k == 0 else bounds[k - 1][0]


def srcmap_main(srcmap):
    return next(f for f, _, _ in srcmap if f is not None)


def parse_variant(variant):
    out = []
    for part in variant.split(','):
        pos, n = part.rsplit(':', 1)
        out.append((pos, int(n)))
    return out


def render(lines, inserts, vid):
    """LINES with n `extern int` declarations before each index of INSERTS [(index, n)]."""
    at = defaultdict(list)
    for j, (idx, n) in enumerate(inserts):
        if n:
            at[idx].append(' '.join(f'extern int KMAP_{vid}_{j}_{i:03d};' for i in range(n)))
    out = []
    for i, line in enumerate(lines):
        out.extend(at.get(i, ()))
        out.append(line)
    out.extend(at.get(len(lines), ()))
    return '\n'.join(out)


def listing_defs(asm_lines, shift_lines=0):
    """{symbol: faithful index of its first listed source line} of a /FAs listing (SHIFT_LINES lines inserted above)."""
    defs, cur = {}, None
    for l in asm_lines:
        m = re.match(r'^(\S+)\s+PROC NEAR', l)
        if m:
            cur = m.group(1)
            continue
        if cur is not None:
            m = re.match(r'^; (\d+)\s*:', l)
            if m:
                defs.setdefault(cur, int(m.group(1)) - 1 - shift_lines)
                cur = None
            elif ' ENDP' in l:
                cur = None
    return defs


def proc_names(asm_lines):
    """{symbol: demangled name} of a /FAs listing's PROC lines."""
    out = {}
    for l in asm_lines:
        m = re.match(r'^(\S+)\s+PROC NEAR\s*;\s*(.*?)(?:, COMDAT)?\s*$', l)
        if m:
            out[m.group(1)] = m.group(2)
    return out


def find_by_name(name, lines, srcmap):
    """The top-level index before the first line defining NAME (A::B, qualified in the text, or B inside class A's
    body); None when not found. A heuristic for functions the listing gives no source line (EH prologues)."""
    name = re.sub(r'<.*>', '', name)
    parts = name.split('::')
    if len(parts) < 2:
        return None
    cls, fn = parts[-2], parts[-1]
    fn_rx = re.escape(fn).replace(r'\ ', r'\s*')
    rx = re.compile(r'\b%s\s*::\s*%s\s*\(' % (re.escape(cls), fn_rx))
    hit = next((i for i, l in enumerate(lines) if rx.search(l)), None)
    if hit is None:
        crx = re.compile(r'\b(class|struct)\s+%s\b[^;]*$' % re.escape(cls))
        start = next((i for i, l in enumerate(lines) if crx.search(l) and srcmap[i][2]), None)
        if start is None:
            return None
        frx = re.compile(r'(^|[^\w~:])%s\s*\(' % fn_rx)
        hit = next((i for i in range(start, len(lines)) if frx.search(lines[i])), None)
        if hit is None:
            return None
        return start
    while hit > 0 and not srcmap[hit][2]:
        hit -= 1
    return hit


def norm(path):
    """A header's identity across units: backslashes single, `..` resolved, lower case."""
    import ntpath
    return ntpath.normpath(path.replace('\\\\', '\\').replace('/', '\\')).lower()


def header_spans(bounds, n_lines):
    """{file (lowercased path): (first entry index, exit index)}: exit is the boundary after the file's last segment."""
    spans = {}
    for k, (idx, f, _) in enumerate(bounds):
        nxt = bounds[k + 1][0] if k + 1 < len(bounds) else n_lines
        f = norm(f)
        if f in spans:
            spans[f] = (spans[f][0], nxt)
        else:
            spans[f] = (idx, nxt)
    return spans


def parse_targets(text):
    """[(stem, address, 'target'|'fragile')] of targets.txt."""
    out, kind = [], None
    for line in text.splitlines():
        if line.startswith('NOT EXACT'):
            kind = 'target'
        elif line.startswith('exact now'):
            kind = 'fragile'
        else:
            m = re.match(r'^\s+(\w+) (0x[0-9A-F]+)\b', line)
            if m and kind:
                out.append((m.group(1), m.group(2), kind))
    return out


class Pair:
    """One residue-sensitive pair: its windows by deficit position."""

    def __init__(self, stem, addr, kind, defidx, windows, late=False, starts=None):
        self.stem, self.addr, self.kind = stem, addr, kind
        self.defidx = defidx                      # faithful index of its definition (None: unknown -> unit's end)
        self.windows = sorted(windows.items())    # [(index, frozenset)], index 0 = the uniform window
        self.late = late
        self.starts = sorted(set(starts)) if starts is not None else None   # bisected: where each region starts
        self.base = []      # deficits taken as already made (solve --base): [(index, keys)]

    def region(self, q):
        """(window, sure) for a deficit at index q; (None, False) when it falls between two different windows.
        Bisected pairs: the window measured inside q's region (sure), None when the region has no full window."""
        if self.starts is not None:
            lo = max(x for x in self.starts if x <= q)
            hi = min([x for x in self.starts if x > q] + [1 << 40])
            got = [w for idx, w in self.windows if lo <= idx < hi]
            return (got[0], True) if got else (None, False)
        prev = nxt = None
        for idx, w in self.windows:
            if idx <= q:
                prev = (idx, w)
            elif nxt is None:
                nxt = (idx, w)
        if prev is None:
            return None, False
        if nxt is None or nxt[1] == prev[1] or prev[0] == q:
            return prev[1], prev[0] == q
        return None, False

    def exact_now(self):
        if self.base:
            return self.verdict([]) == 'exact'
        return 0 in self.windows[0][1]

    def touches(self, q):
        return self.late or self.defidx is None or q < self.defidx

    def verdict(self, deficits):
        """'exact' | 'not' | 'unknown' for DEFICITS [(index, keys)] of its unit (after the base deficits)."""
        deficits = list(self.base) + list(deficits)
        mine = [(q, m) for q, m in deficits if self.touches(q) and m % 64]
        if not mine:
            return 'exact' if 0 in self.windows[0][1] else 'not'
        ws = set()
        for q, _ in mine:
            w, _ = self.region(q)
            if w is None:
                return 'unknown'
            ws.add(w)
        if len(ws) > 1:
            return 'unknown'
        return 'exact' if sum(m for _, m in mine) % 64 in ws.pop() else 'not'


def evaluate(pairs, units, deficits, extra=None, skip=None):
    """DEFICITS {header (norm path): keys}: {(stem, addr): verdict} over PAIRS. EXTRA {stem: [(index, keys)]}: deficits
    at positions of one unit; SKIP {stem: set of headers}: headers whose deficit that unit does not see (a guard the
    unit already defines)."""
    res = {}
    for p in pairs:
        spans = units[p.stem]
        d = [(spans[h][1], m) for h, m in deficits.items() if h in spans and h not in (skip or {}).get(p.stem, ())]
        d += (extra or {}).get(p.stem, [])
        res[(p.stem, p.addr)] = p.verdict(d)
    return res


def parse_candidate_rows(text):
    """E1's TSV (header, declaration, keys, evidence, confidence, ..., keys_elsewhere) or `HEADER KEYS` lines:
    [{'header', 'keys', 'guard', 'elsewhere': [(stem, keys)], 'confidence', 'what'}]."""
    rows = []
    lines = text.splitlines()
    if lines and lines[0].startswith('header\t'):
        cols = lines[0].split('\t')
        for line in lines[1:]:
            r = dict(zip(cols, line.split('\t')))
            if not r.get('header') or not re.match(r'^-?\d+$', r.get('keys', '').strip()):
                continue
            g = re.search(r'#ifn?def (\w+)', r.get('declaration', ''))
            rows.append({'header': base(r['header']), 'keys': int(r['keys']), 'guard': g.group(1) if g else None,
                         'elsewhere': [(m.group(1).lower(), int(m.group(2))) for m in
                                       re.finditer(r'(\w+)\.cpp\S*\s+([+-]\d+)', r.get('keys_elsewhere', '') or '')],
                         'confidence': r.get('confidence', ''), 'what': r.get('declaration', '')[:70]})
        return rows
    return [{'header': h, 'keys': k, 'guard': None, 'elsewhere': [], 'confidence': '', 'what': ''}
            for h, k in parse_candidates(text)]


def main_start(unit):
    """The faithful index where the unit's own file resumes after its last include (its definitions start)."""
    main = norm(unit['bounds'][0][1]) if unit.get('bounds') else None
    idx = 0
    for b in unit.get('bounds', []):
        if norm(b[1]) == main:
            idx = b[0]
    return idx


def score(pairs, verdicts):
    """(fixed: not exact now and exact after, broken: exact now and not after, unknown)."""
    fixed = [p for p in pairs if not p.exact_now() and verdicts[(p.stem, p.addr)] == 'exact']
    broken = [p for p in pairs if p.exact_now() and verdicts[(p.stem, p.addr)] == 'not']
    unknown = [p for p in pairs if verdicts[(p.stem, p.addr)] == 'unknown']
    return fixed, broken, unknown


def ours(h, libs=False):
    """A header of the tree (app/, or with LIBS the EA-derived libraries too), not an SDK / compiler header."""
    h = h.lower().replace('\\\\', '\\').replace('/', '\\')
    if '\\app\\' in h:
        return True
    return libs and not any(x in h for x in ('\\vc98\\', '\\sdk', 'dxsdk', '\\stlport'))


def solve_singles(pairs, units, headers=None):
    """[(fixed, broken, unknown, header, m)] for every header of the units and m in 1..63."""
    if headers is None:
        headers = sorted({h for s in units.values() for h in s})
    out = []
    for h in headers:
        if h.endswith(('.cpp', '.c')):
            continue        # a unit's own file: its deficits are positions, not a header's
        users = [p for p in pairs if h in units[p.stem]]
        if not users:
            continue
        for m in range(1, 64):
            v = evaluate(users, units, {h: m})
            f, b, u = score(users, v)
            if f:
                out.append((f, b, u, h, m))
    out.sort(key=lambda r: (len(r[1]) > 0, -len(r[0]), len(r[2]), len(r[1]), r[3], r[4]))
    return out


def solve_pairs(pairs, units, groups, top=60):
    """Two-header deficits from the best clean groups (group_singles' rows; every header of a group tried, the first
    clean combination kept): [(fixed, broken, unknown, ((headers1, m1), (headers2, m2)))]."""
    clean = [g for g in groups if not g[1]][:top]
    out, seen = [], set()
    for a, b in combinations(clean, 2):
        best = None
        for h1 in a[4][:6]:
            for h2 in b[4][:6]:
                if h1 == h2:
                    continue
                v = evaluate(pairs, units, {h1: a[3], h2: b[3]} if h1 != h2 else {h1: a[3] + b[3]})
                f, br, u = score(pairs, v)
                if not br and len(f) > max(len(a[0]), len(b[0])) and (best is None or len(f) > len(best[0])):
                    best = (f, br, u)
        if best:
            key = frozenset((p.stem, p.addr) for p in best[0])
            if key not in seen:
                seen.add(key)
                out.append(best + (((a[4], a[3]), (b[4], b[3])),))
    out.sort(key=lambda r: (-len(r[0]), len(r[2])))
    return out


def solve_greedy(pairs, units, groups, rounds=12):
    """Header deficits added one group at a time, each the one fixing the most more pairs with none broken (every
    header of a group tried): [(header, m, fixed so far, unknown so far)]."""
    chosen, steps = {}, []
    base_f = set()
    for _ in range(rounds):
        best = None
        for f0, b0, u0, m, hs in groups:
            if b0:
                continue
            for h in hs[:6]:
                trial = dict(chosen)
                trial[h] = (trial.get(h, 0) + m) % 64
                f, b, u = score(pairs, evaluate(pairs, units, trial))
                if b:
                    continue
                key = (len(f), -len(u))
                if len(f) > len(base_f) and (best is None or key > best[0]):
                    best = (key, h, m, trial, f, u)
        if best is None:
            break
        _, h, m, chosen, f, u = best
        base_f = set(f)
        steps.append((h, m, f, u))
    return steps


def solve_beam(pairs, units, groups, width=30, depth=8):
    """Header deficit sets by beam search over the clean groups (each group by its first header; a header chosen
    twice adds its keys): [(fixed, unknown, [(header, m)])], most fixed first, then fewest unknown and headers."""
    opts = [(hs[0], m) for f, b, u, m, hs in groups if not b]
    beam, best = [()], {}
    for _ in range(depth):
        nxt = {}
        for sel in beam:
            for o in opts:
                if o in sel:
                    continue
                t = tuple(sorted(sel + (o,)))
                if t in nxt:
                    continue
                d = defaultdict(int)
                for h, m in t:
                    d[h] = (d[h] + m) % 64
                f, b, u = score(pairs, evaluate(pairs, units, d))
                if b:
                    continue
                nxt[t] = (len(f), -len(u), -len(t), f, u)
        ranked = sorted(nxt.items(), key=lambda kv: kv[1][:3], reverse=True)[:width]
        if not ranked:
            break
        beam = [t for t, _ in ranked]
        for t, r in ranked:
            key = frozenset((p.stem, p.addr) for p in r[3])
            if key not in best or len(t) < len(best[key][2]):
                best[key] = (r[3], r[4], list(t))
    return sorted(best.values(), key=lambda r: (-len(r[0]), len(r[1]), len(r[2])))


def per_target(pairs, groups):
    """{(stem, addr): [(m, headers, other pairs fixed)]} of the clean groups fixing each not-exact pair."""
    out = defaultdict(list)
    for f, b, u, m, hs in groups:
        if b:
            continue
        for p in f:
            out[(p.stem, p.addr)].append((m, hs, [q for q in f if q is not p]))
    return out


def group_singles(singles):
    """solve_singles' rows grouped by effect: [(fixed, broken, unknown, m, [headers])], the solve_singles order."""
    out, at = [], {}
    for f, b, u, h, m in singles:
        key = (m, frozenset((p.stem, p.addr) for p in f), frozenset((p.stem, p.addr) for p in b),
               frozenset((p.stem, p.addr) for p in u))
        if key in at:
            out[at[key]][4].append(h)
        else:
            at[key] = len(out)
            out.append((f, b, u, m, [h]))
    return out


def fmt_headers(hs, k=4):
    names = [short(h) for h in hs]
    return ', '.join(names[:k]) + (f' (+{len(names) - k} more)' if len(names) > k else '')


def file_windows(pairs, stem):
    """keys right after the unit's includes (uniform for every pair defined in the .cpp) that keep all its pairs."""
    ok = set(ALL)
    for p in pairs:
        if p.stem == stem:
            ok &= p.windows[0][1]
    return ok


def parse_candidates(text):
    """[(header base name, keys)] from `HEADER KEYS` lines or a markdown table row holding a .h name and a count."""
    out = []
    for line in text.splitlines():
        m = re.search(r'([\w./\\-]+\.h)\b[^0-9+-]*?([+-]?\d+)\s*(?:keys?)?', line)
        if m:
            out.append((base(m.group(1)), int(m.group(2))))
    return out


# ---------------------------------------------------------------- the VM side

def work_of(rel):
    stem = os.path.splitext(os.path.basename(rel))[0].lower()
    w = os.path.join(OUT, stem)
    os.makedirs(w, exist_ok=True)
    return stem, w


def load_unit(rel, work):
    srcmap = []
    lines, bounds, _ = ks.faithful(ks.preprocess(rel, work), keep_pads=False, srcmap=srcmap)
    return lines, bounds, srcmap


def match_obj(obj, rel):
    """verify.credit's match of one object, with symbols: {address '0x..': symbol} of the exact ones."""
    import verify
    path = os.path.join(REPO, rel.replace('/', os.sep))
    app = verify.APP_LIBS.get(verify.lib_of(path))
    res = verify.match_objects(verify.image(), [obj], app and app['region'], callers=True, extern_called=None,
                               called_out={}, jobs=int(os.environ.get('ENB_MATCH_JOBS') or 1))
    return {'0x%X' % int(r['addresses'][0], 16) if isinstance(r['addresses'][0], str) else '0x%X' % r['addresses'][0]:
            r['symbol'] for r in res if r['status'] == 'exact'}


def _jload(path, default):
    if os.path.exists(path):
        with open(path) as f:
            return json.load(f)
    return default


def _jsave(path, obj):
    tmp = path + '.tmp'
    with open(tmp, 'w') as f:
        json.dump(obj, f, indent=0)
    for k in range(40):     # Windows refuses the replace while another process reads PATH (a report, a second run)
        try:
            return os.replace(tmp, path)
        except PermissionError:
            if k == 39:
                raise
            time.sleep(0.5)


class Measurer:
    """One unit's faithful text, measured variant by variant on the leased VM; results cached in measure.json."""

    def __init__(self, rel, fresh=False):
        self.rel = rel.replace('\\', '/')
        self.stem, self.work = work_of(self.rel)
        self.path = os.path.join(self.work, 'measure.json')
        self.fresh = fresh
        self.res, self.uni, self.unit, self.key = {}, {}, None, None

    def open(self):
        """Preprocess the unit (on the leased VM); keep only the saved results measured on this same text."""
        if self.key is None:
            self.unit = load_unit(self.rel, self.work)
            self.key = ks.unit_key(self.rel, self.unit[0])
            self.res = ks.keyed_results(self.path, self.key, self.fresh)
            uni = os.path.join(ks.OUT, self.stem, 'shift.json')
            self.uni = _jload(uni, {}) if ks.saved_key(uni) == self.key and not self.fresh else {}
        return self.unit

    def exact(self, v):
        """The exact addresses of variant V (measure.json, or keyshift's shift.json for 0:N), None if unmeasured."""
        if v in self.res:
            return self.res[v]['exact']
        if re.match(r'^0:\d+$', v) and v in self.uni:
            return self.uni[v]
        return None

    def run(self, variants):
        import verify
        lines, bounds, srcmap = self.open()
        todo = [v for v in dict.fromkeys(variants) if self.exact(v) is None]
        if not todo:
            return
        verify.image()
        for k in range(0, len(todo), ks.BATCH):
            batch = todo[k:k + ks.BATCH]
            texts, where = {}, {}
            for j, v in enumerate(batch):
                ins = [(resolve(p, lines, bounds, srcmap), n) for p, n in parse_variant(v)]
                where[v] = ins
                texts[f'{self.stem}_k{j:02d}'] = render(lines, ins, f'{k + j:03d}')
            # a folder of this process's own: two runs on one unit (a bisect and a confirm) would delete each other's
            # objects in a shared src/obj
            objs, text = ks.compile_texts(self.rel, texts, os.path.join(self.work, f'run{os.getpid()}'))
            for j, v in enumerate(batch):
                o = objs.get(f'{self.stem}_k{j:02d}')
                if not o:
                    print(f'{v}: no object {ks.errors_of(text)}', flush=True)
                    raise SystemExit(f'keymap: variant {v} did not compile: {ks.errors_of(text)}')
                self.res[v] = {'at': where[v], 'exact': sorted(ks.exact_set(o, self.rel))}
            disk = _jload(self.path, {})      # another run's results on this unit are kept (last writer merges)
            disk.update(self.res)
            self.res = disk
            _jsave(self.path, self.res)


def cmd_measure(a):
    m = Measurer(a.file, a.fresh)
    for v in a.variants:
        parse_variant(v)
    with ks.vms(a, 1):
        m.run(a.variants)
    watch = [w.upper().replace('0X', '0x') for w in (a.watch.split(',') if a.watch else [])]
    for v in a.variants:
        ex = m.exact(v)
        if ex is not None:
            print(f'{v:28s} {len(ex):4d} ' + ' '.join(w if w in ex else '-' * len(w) for w in watch), flush=True)
    return 0


def spread(ns, k):
    """At most K of the sorted NS, evenly spread (both ends kept)."""
    ns = sorted(ns)
    if len(ns) <= k:
        return ns
    return sorted({ns[round(i * (len(ns) - 1) / (k - 1))] for i in range(k)})


def bisect_plan(positions, sig, ns_of, intervals):
    """One round of the breadth-first bisection: (probes {pos name: set of n}, intervals still open, breaks found).
    POSITIONS: [(index, name)] sorted; SIG(addr, i) -> the tuple of exactness at positions[i] over the addr's samples
    (None: not measured); INTERVALS: [(addr, lo, hi)] with SIG different at lo and hi."""
    probes, open_, breaks = defaultdict(set), [], []
    for addr, lo, hi in intervals:
        if hi - lo <= 1:
            breaks.append((addr, lo, hi))
            continue
        mid = (lo + hi) // 2
        if sig(addr, mid) is None:
            probes[positions[mid][1]].update(ns_of[addr])
        open_.append((addr, lo, hi))
    return probes, open_, breaks


def bisect_step(positions, sig, intervals):
    """After the probes of bisect_plan were measured: the intervals split at their middles."""
    out = []
    for addr, lo, hi in intervals:
        mid = (lo + hi) // 2
        s = sig(addr, mid)
        if s != sig(addr, lo):
            out.append((addr, lo, mid))
        if s != sig(addr, hi):
            out.append((addr, mid, hi))
    return out


def cmd_bisect(a):
    with ks.vms(a, 1):      # the whole run on the leased VM (preprocessing too)
        return _bisect(a)


def _bisect(a):
    """Per target pair of FILE: the full window at the unit's start and just before its definition; where they differ,
    the include boundaries where the window changes (bisection on the n where the two differ)."""
    m = Measurer(a.file)
    unit = _jload(os.path.join(m.work, 'unit.json'), {})
    if 'defs' not in unit:
        raise SystemExit('keymap bisect: run keymap.py locate first')
    if a.addrs:
        addrs = [x.upper().replace('0X', '0x') for x in a.addrs.split(',')]
    else:
        with open(a.targets) as f:
            addrs = [ad for st, ad, _ in parse_targets(f.read()) if st == m.stem]
    lines_, _, srcmap_ = m.open()
    if unit.get('key') != m.key:
        raise SystemExit(f'keymap bisect: {m.stem} was located on another text: run keymap.py locate again')
    for ad in addrs:
        if ad in unit['defs']:
            unit['defs'][ad]['index'] = top_before(unit['defs'][ad]['index'], lines_, srcmap_)
    _jsave(os.path.join(m.work, 'unit.json'), unit)
    def_of = {ad: unit['defs'][ad]['index'] if ad in unit['defs'] else unit['n_lines'] for ad in addrs}
    full = list(range(64))
    out_path = os.path.join(m.work, 'bisect.json')
    out = ks.keyed_results(out_path, m.key)
    if True:     # inside cmd_bisect's lease
        m.run([f'0:{n}' for n in full] + [f'i{def_of[ad]}:{n}' for ad in addrs for n in full])
        bounds = unit['bounds']
        ns_of, intervals = {}, []
        last = max(def_of.values()) if addrs else 0
        positions = [(0, '0')] + [(b[0], str(k + 1)) for k, b in enumerate(bounds) if 0 < b[0] < last]
        positions += [(def_of[ad], f'i{def_of[ad]}') for ad in addrs]
        if getattr(a, 'cpp_points', False):     # the unit's own top-level points too: a used symbol of the .cpp
            main = srcmap_main(srcmap_)
            positions += [(i, f'i{i}') for i, (f, ln, top) in enumerate(srcmap_)
                          if 0 < i < last and f == main and ln is not None and lines_[i].strip()
                          and is_top(i, lines_, srcmap_)]
        positions = sorted(dict((i, n) for i, n in sorted(positions, key=lambda x: (x[0], x[1] != '0'))).items())
        pos_index = {name: i for i, (_, name) in enumerate(positions)}
        for ad in addrs:
            d = def_of[ad]
            w0 = {n for n in full if ad in m.exact(f'0:{n}')}
            wd = {n for n in full if ad in m.exact(f'i{d}:{n}')}
            diff = sorted(set(full) - (w0 & wd) - (set(full) - w0 - wd))
            ns_of[ad] = spread(diff, a.samples)
            out[ad] = {'w0': sorted(w0), 'wdef': sorted(wd), 'def': d, 'samples': ns_of[ad], 'breaks': []}
            if diff:
                intervals.append((ad, 0, pos_index[f'i{d}']))

        def sig(ad, i):
            r = [m.exact(f'{positions[i][1]}:{n}') for n in ns_of[ad]]
            return None if any(x is None for x in r) else tuple(ad in x for x in r)

        rounds = 0
        while intervals:
            probes, intervals, found = bisect_plan(positions, sig, ns_of, intervals)
            for ad, lo, hi in found:
                out[ad]['breaks'].append([positions[lo][0], positions[hi][0], positions[hi][1],
                                          list(sig(ad, lo)), list(sig(ad, hi))])
            m.run([f'{p}:{n}' for p, ns in probes.items() for n in sorted(ns)])
            intervals = bisect_step(positions, sig, intervals)
            rounds += 1
            print(f'round {rounds}: {len(probes)} probes, {len(intervals)} open, '
                  f'{sum(len(o["breaks"]) for o in out.values())} breaks', flush=True)
        if a.full:
            want = []
            for ad in addrs:
                for br in out[ad]['breaks'][:-1]:
                    want += [f'{br[2]}:{n}' for n in full]
            m.run(want)
        _jsave(out_path, out)
    for ad in addrs:
        o = out[ad]
        print(f'{m.stem} {ad}: w0 {fmt_w(frozenset(o["w0"]))}; before def ({o["def"]}) {fmt_w(frozenset(o["wdef"]))}; '
              f'breaks at {[ (b[2], short(srcmap_file(unit, b[1]))) for b in o["breaks"]]}')
    return 0


def srcmap_file(unit, idx):
    """The file of the include boundary at faithful index IDX (unit.json's bounds), or the unit's own file."""
    for b in unit['bounds']:
        if b[0] == idx:
            return b[1]
    return unit.get('rel', '')


def cmd_locate(a):
    import verify
    vc6, libdefs, _ = ks._libs()
    rel = a.file.replace('\\', '/')
    stem, work = work_of(rel)
    verify.image()
    with ks.vms(a, 1):
        lines, bounds, srcmap = load_unit(rel, work)
        text = render(lines, [(0, a.n)], 'L')
        mdir = os.path.join(work, 'loc')
        shutil.rmtree(mdir, ignore_errors=True)
        os.makedirs(mdir)
        mpath = os.path.join(mdir, stem + '_loc.cpp')
        with open(mpath, 'w', encoding='latin1', newline='\n') as f:
            f.write(text)
        with vc6.vm_lock():
            vc6.sync([mdir])
            stamp = ks._stamp()
            objdir = f'{vc6.WORK}{ks.BS}ks_{stamp}'
            cmd = [libdefs.flags_for([os.path.join(REPO, rel.replace('/', os.sep))]), '/FAs',
                   f'/Fa"{objdir}{ks.BS}{stem}.asm"', f'/Fo"{objdir}{ks.BS}{stem}.obj"',
                   f'/Tp "{vc6.under_root(mpath)[0]}"']
            rsp = ks._rsp(cmd, stamp)
            got = os.path.join(work, 'locout')
            shutil.rmtree(got, ignore_errors=True)
            ctext = ks._run_and_fetch([f'mkdir "{objdir}"', f'cl @"{rsp}"'], objdir, f'{stem}.asm {stem}.obj', stamp,
                                      got)
            vc6.ssh(f'cmd /c del "{rsp}"', check=False)
    asm, obj = os.path.join(got, stem + '.asm'), os.path.join(got, stem + '.obj')
    if not (os.path.exists(asm) and os.path.exists(obj)):
        raise SystemExit('keymap locate: no listing / object\n' + ctext[-2000:])
    with open(asm, encoding='latin1') as f:
        defs = listing_defs(f, shift_lines=1 if a.n else 0)
    with open(asm, encoding='latin1') as f:
        names = proc_names(f)
    exact = match_obj(obj, rel)
    upath = os.path.join(work, 'unit.json')
    key = ks.unit_key(rel, lines)
    unit = _jload(upath, {'defs': {}})
    if unit.get('key') != key:
        unit = {'defs': {}, 'key': key}
    unit['rel'] = rel
    unit['n_lines'] = len(lines)
    unit['bounds'] = bounds
    for ad, sym in exact.items():
        how = 'listing'
        i = defs.get(sym)
        if i is None and sym in names:
            i, how = find_by_name(names[sym], lines, srcmap), 'name'
        if i is None:
            continue
        i = top_before(i, lines, srcmap)
        f_, ln, _ = srcmap[i] if 0 <= i < len(srcmap) else (None, None, None)
        unit['defs'][ad] = {'symbol': sym, 'name': names.get(sym), 'index': i, 'file': f_, 'line': ln, 'how': how}
    _jsave(upath, unit)
    print(f'keymap locate {rel} at {a.n}: {len(exact)} exact, {len(unit["defs"])} definitions located -> {upath}')
    for w in (a.watch.split(',') if a.watch else []):
        w = w.upper().replace('0X', '0x')
        print(' ', w, unit['defs'].get(w, 'not located'))
    return 0


# ---------------------------------------------------------------- the solver side

def load_pairs(targets_path):
    """(pairs, units {stem: header spans}, notes) from targets.txt, keyshift's shift.json and keymap's files."""
    with open(targets_path) as f:
        tg = parse_targets(f.read())
    pairs, units, notes = [], {}, {}
    for stem, addr, kind in tg:
        uni = _jload(os.path.join(ks.OUT, stem, 'shift.json'), {})
        meas = _jload(os.path.join(OUT, stem, 'measure.json'), {})
        unit = _jload(os.path.join(OUT, stem, 'unit.json'), {})
        saved = [ks.saved_key(os.path.join(ks.OUT, stem, 'shift.json')) if uni else unit.get('key'),
                 ks.saved_key(os.path.join(OUT, stem, 'measure.json')) if meas else unit.get('key')]
        if unit and any(k != unit.get('key') for k in saved):
            raise SystemExit(f'keymap: {stem}: shift.json, measure.json and unit.json are of different texts: '
                             'measure it again')
        w0 = {int(v.split(':')[1]) for v, ex in uni.items() if re.match(r'^0:\d+$', v) and addr in ex}
        n0 = {int(v.split(':')[1]) for v in uni if re.match(r'^0:\d+$', v)}
        for v, r in meas.items():
            if re.match(r'^0:\d+$', v):
                n0.add(int(v.split(':')[1]))
                if addr in r['exact']:
                    w0.add(int(v.split(':')[1]))
        if len(n0) < 64:
            notes[(stem, addr)] = f'uniform window from {len(n0)} of 64 shifts'
        windows = {0: frozenset(w0)}
        bypos = defaultdict(dict)
        for v, r in meas.items():
            terms = parse_variant(v)
            if len(terms) != 1 or terms[0][0] == '0':
                continue
            idx = r['at'][0][0]
            bypos[idx][terms[0][1]] = addr in r['exact']
        late = False
        for idx, got in bypos.items():
            if len(got) == 64:
                w = frozenset(n for n, ok in got.items() if ok)
                if idx >= unit.get('n_lines', 1 << 30):
                    late = w != ALL     # keys at the unit's very end move it: compiled there (a template instance)
                windows[idx] = w
        d = unit.get('defs', {}).get(addr)
        bis = _jload(os.path.join(OUT, stem, 'bisect.json'), {}).get(addr)
        starts = None
        if bis is not None:
            starts = [0] + [b[1] for b in bis['breaks']]
            windows.setdefault(bis['def'], frozenset(bis['wdef']))
        pairs.append(Pair(stem, addr, kind, d['index'] if d else None, windows, late, starts))
        if 'bounds' in unit and stem not in units:
            units[stem] = header_spans([tuple(b) for b in unit['bounds']], unit['n_lines'])
    return pairs, units, notes


def fmt_w(w):
    if w == ALL:
        return 'all'
    for k in (2, 4, 8, 16):
        for r in range(k):
            if w and set(w) == {n for n in range(64) if n % k == r}:
                return f'n = {r} mod {k}'
    return ks.fmt_runs(ks.windows(w))


def short(h):
    h = h.replace('\\\\', '\\')
    m = re.search(r'\\(app|wwlib|ww3d2|wwmath|wwaudio|wwdebug|wwsaveload|wwshade|wnet|wlib|include|sdk)\\(.*)$', h, re.I)
    return (m.group(1) + '/' + m.group(2).replace('\\', '/')) if m else base(h)


def cmd_windows(a):
    pairs, units, notes = load_pairs(a.targets)
    for p in pairs:
        if a.stems and p.stem not in a.stems:
            continue
        ws = '; '.join(f'{("i%d" % i) if i else "0"}: {fmt_w(w)}' for i, w in p.windows)
        free = len({w for _, w in p.windows}) == 1
        print(f'{p.stem:22s} {p.addr} {p.kind:8s} def {p.defidx} {"late " if p.late else ""}'
              f'{"position-free" if free and len(p.windows) > 1 else ""} | {ws} {notes.get((p.stem, p.addr), "")}')
    return 0


_CACHE = {}


def _cached(key, make):
    if key not in _CACHE:
        _CACHE[key] = make()
    return _CACHE[key]


def _read(rel):
    try:
        with open(os.path.join(REPO, (rel or '').replace('/', os.sep)), encoding='latin1') as fh:
            return fh.read()
    except OSError:
        return ''


def check_candidates(pairs, units, cands):
    """(fixed, broken, unknown) with every candidate of CANDS applied (parse_candidate_rows' rows)."""
    raw = {st: _cached(('unit', st), lambda: _jload(os.path.join(OUT, st, 'unit.json'), {})) for st in units}
    deficits, extra, skip = defaultdict(int), defaultdict(list), defaultdict(set)
    allh = _cached(('headers', id(units)), lambda: {h for u in units.values() for h in u})
    for c in cands:
        hs = [h for h in allh if base(h) == c['header']]
        for h in hs[:1]:
            deficits[h] += c['keys']
            if c['guard']:
                for st, u in raw.items():
                    if _cached(('guard', st, c['guard']), lambda: bool(re.search(
                            r'^\s*#\s*define\s+%s\b' % c['guard'], _read(u.get('rel')), re.M))):
                        skip[st].add(h)
        for st, k in c['elsewhere']:
            if st in raw:
                extra[st].append((main_start(raw[st]), k))
    v = evaluate(pairs, units, {h: m % 64 for h, m in deficits.items()}, extra, skip)
    return score(pairs, v)


def windows_md(pairs):
    """The per-pair table: uniform window, definition, the positions that matter (bisected breaks), region windows."""
    out = ['| pair | kind | window (n keys at the unit start) | defined at | window changes between | region windows '
           '(from the start) |', '|---|---|---|---|---|---|']
    for p in pairs:
        unit = _jload(os.path.join(OUT, p.stem, 'unit.json'), {})
        bis = _jload(os.path.join(OUT, p.stem, 'bisect.json'), {}).get(p.addr)
        d = unit.get('defs', {}).get(p.addr)
        where = f'{short(d["file"] or "")}:{d["line"]}' if d else 'template instance (unit end)'
        if bis is None:
            brk, regs = 'not bisected', ''
        elif not bis['breaks']:
            brk, regs = 'none: position-free (same window at the start and before the definition)', ''
        else:
            names = []
            for b in bis['breaks']:
                lo = srcmap_file(unit, b[0]) if b[0] else 'unit start'
                hi = srcmap_file(unit, b[1]) if not b[2].startswith('i') else 'the definition'
                names.append(f'{short(lo)} .. {short(hi)}')
            brk = '; '.join(names)
            regs = ' / '.join(fmt_w(w) if (w := p.region(st)[0]) is not None else '?' for st in p.starts)
        out.append(f'| {p.stem} {p.addr} | {p.kind} | {fmt_w(p.windows[0][1]) or "none"} | {where} | {brk} | {regs} |')
    return out


def candidate_search(pairs, units, cands, width=60, depth=8):
    """Subsets of CANDS by beam search: [(fixed, broken, unknown, indexes)] with nothing broken, most fixed first
    (fewest unknown, then fewest candidates)."""
    seen, beam, best = set(), [()], {}
    for _ in range(depth):
        nxt = []
        for sel in beam:
            for i in range(len(cands)):
                if i in sel:
                    continue
                t = tuple(sorted(sel + (i,)))
                if t in seen:
                    continue
                seen.add(t)
                f, b, u = check_candidates(pairs, units, [cands[j] for j in t])
                if b:
                    continue
                nxt.append((len(f), -len(u), -len(t), t, f, u))
        nxt.sort(key=lambda r: r[:3], reverse=True)
        beam = [r[3] for r in nxt[:width]]
        for r in nxt[:width]:
            key = frozenset((p.stem, p.addr) for p in r[4])
            if key not in best or len(r[3]) < len(best[key][3]):
                best[key] = (r[4], [], r[5], r[3])
        if not beam:
            break
    return sorted(best.values(), key=lambda r: (-len(r[0]), len(r[2]), len(r[3])))


def cmd_solve(a):
    pairs, units, notes = load_pairs(a.targets)
    missing = sorted({p.stem for p in pairs} - set(units))
    if missing:
        print('no unit.json (keymap locate) for:', ', '.join(missing))
    pairs = [p for p in pairs if p.stem in units]
    lines = []
    say = lines.append
    if a.base:
        apply_base(pairs, units, a.base)
        say(f'base: {a.base} taken as made (exact now / fixed / broken are relative to it)')
    tg = [p for p in pairs if p.kind == 'target']
    now = [p for p in tg if 0 in p.windows[0][1]]
    say(f'pairs: {len(tg)} targets ({len(now)} exact at 0 already), {len(pairs) - len(tg)} fragile')
    say('')
    say('## Per pair: windows and the positions that matter')
    lines.extend(windows_md(pairs))
    say('')
    say('## Per file: uniform keys (at the unit start) that keep every pair exact, and the best single deficit at '
        'any header end of the unit (any header, the libraries\' and the SDK\'s too: where the window allows it)')
    for stem in sorted({p.stem for p in pairs}):
        ok = file_windows(pairs, stem)
        ps = [p for p in pairs if p.stem == stem]
        say(f'- {stem}: uniform {fmt_w(ok) if ok else "none"} ({len(ps)} pairs: '
            + ', '.join(f'{p.addr}{"*" if p.kind == "target" else ""}' for p in ps) + ')')
        if not any(not p.exact_now() for p in ps):
            continue
        ms = main_start(_cached(('unit', stem), lambda: _jload(os.path.join(OUT, stem, 'unit.json'), {})))
        local = {}
        for mm in range(1, 64):
            vs = [q.verdict([(ms, mm)]) for q in ps]
            if 'unknown' not in vs and all(v == 'exact' for v, q in zip(vs, ps) if q.exact_now()):
                n_fixed = sum(1 for v, q in zip(vs, ps) if v == 'exact' and not q.exact_now())
                if n_fixed:
                    local.setdefault(n_fixed, []).append(mm)
        if local:
            top_n = max(local)
            say(f'  - in the .cpp after its includes (its own missing declarations): +{fmt_w(frozenset(local[top_n]))} '
                f'fixes {top_n} of {sum(1 for q in ps if not q.exact_now())}')
        best = [g for g in group_singles(solve_singles(ps, {stem: units[stem]})) if not g[1]]
        if best:
            top = len(best[0][0])
            for f, b, u, m, hs in [g for g in best if len(g[0]) == top][:3]:
                last = max(hs, key=lambda h: units[stem][h][1])
                say(f'  - +{m} at any of {len(hs)} header ends, the latest {short(last)}: fixes {len(f)} of '
                    f'{sum(1 for p in ps if not p.exact_now())}; unknown {len(u)}')
        else:
            say('  - no single header deficit fixes a pair without breaking another')
    singles = solve_singles(pairs, units, sorted({h for u in units.values() for h in u if ours(h, a.libs)}))
    groups = group_singles(singles)
    say('')
    say(f'## Single header deficits (keys mod 64 at a header\'s end), top {a.top}, none broken')
    say('Headers with the same effect on every measured pair are one row (their count, the first few by name).')
    shown = 0
    for f, b, u, m, hs in groups:
        if b:
            continue
        say(f'- +{m} at {fmt_headers(hs)}: fixes {len(f)} ({", ".join(f"{p.stem} {p.addr}" for p in f)}); '
            f'unknown {len(u)}{(" (" + ", ".join(f"{p.stem} {p.addr}" for p in u) + ")") if u else ""}')
        shown += 1
        if shown >= a.top:
            break
    say('')
    say('## Shared headers: clean deficits fixing pairs in more than one file')
    shared = [g for g in groups if not g[1] and len({p.stem for p in g[0]}) > 1]
    shared.sort(key=lambda g: (-len({p.stem for p in g[0]}), -len(g[0]), len(g[2])))
    for f, b, u, m, hs in shared[:a.top]:
        say(f'- +{m} at {fmt_headers(hs)}: files {", ".join(sorted({p.stem for p in f}))} ({len(f)} pairs; '
            f'unknown {len(u)})')
    say('')
    say('## Per target: the clean single header deficits that fix it (by keys; headers in include order, latest last)')
    pt = per_target(pairs, groups)
    for p in pairs:
        if p.exact_now():
            continue
        rows = pt.get((p.stem, p.addr), [])
        say(f'- {p.stem} {p.addr}: ' + ('none' if not rows else ''))
        by_m = defaultdict(list)
        for m, hs, others in rows:
            by_m[m].append((hs, others))
        for m in sorted(by_m)[:6]:
            hs = sorted({h for x, _ in by_m[m] for h in x}, key=lambda h: units[p.stem].get(h, (0, 0))[1])
            others = sorted({f'{q.stem} {q.addr}' for _, o in by_m[m] for q in o})
            say(f'  - +{m}: {len(hs)} headers, the latest {short(hs[-1])}'
                + (f'; also fixes {", ".join(others)}' if others else ''))
    steps = solve_greedy(pairs, units, groups)
    say('')
    say('## Greedy: header deficits added one at a time (most more pairs fixed, none broken)')
    for h, m, f, u in steps:
        say(f'- +{m} at {short(h)}: {len(f)} fixed so far; unknown {len(u)}')
    if steps:
        say(f'  fixed: {", ".join(f"{p.stem} {p.addr}" for p in steps[-1][2])}')
    say('')
    say('## Beam search over header deficits (the largest sets of fixed pairs, none broken)')
    for f, u, sel in solve_beam(pairs, units, groups)[:5]:
        say(f'- fixes {len(f)}, unknown {len(u)}: ' + ', '.join(f'{base(h)}={m}' for h, m in sel)
            + f' -> {", ".join(f"{p.stem} {p.addr}" for p in f)}')
    combos = solve_pairs(pairs, units, groups)
    say('')
    say('## Two-header deficits (from the clean groups; distinct sets of fixed pairs)')
    for f, b, u, ((h1, m1), (h2, m2)) in combos[:a.top]:
        say(f'- +{m1} at {fmt_headers(h1, 2)} and +{m2} at {fmt_headers(h2, 2)}: fixes {len(f)} '
            f'({", ".join(f"{p.stem} {p.addr}" for p in f)}); unknown {len(u)}')
    if a.candidates and os.path.exists(a.candidates):
        with open(a.candidates, encoding='utf-8') as fh:
            cands = parse_candidate_rows(fh.read())
        say('')
        say(f'## Candidates ({os.path.basename(a.candidates)}): {len(cands)}, each alone, then by confidence together')
        say('(header +keys at its end in every unit including it; `x.cpp -k` at x.cpp\'s first definition; a retired '
            'guard only in units not defining it)')
        for c in cands:
            f, b, u = check_candidates(pairs, units, [c])
            say(f'- {c["header"]} {c["keys"]:+d} [{c["confidence"]}] {c["what"]}: fixes {len(f)} '
                f'({", ".join(f"{p.stem} {p.addr}" for p in f)}); breaks {len(b)} '
                f'({", ".join(f"{p.stem} {p.addr}" for p in b)}); unknown {len(u)}')
        for level in (('proven',), ('proven', 'probable'), ('proven', 'probable', 'weak')):
            cs = [c for c in cands if c['confidence'] in level]
            if cs:
                f, b, u = check_candidates(pairs, units, cs)
                say(f'- together, {"+".join(level)} ({len(cs)}): fixes {len(f)} '
                    f'({", ".join(f"{p.stem} {p.addr}" for p in f)}); breaks {len(b)} '
                    f'({", ".join(f"{p.stem} {p.addr}" for p in b)}); unknown {len(u)}')
        say('')
        say('## Candidate subsets (beam search): the most pairs fixed with none broken')
        for f, b, u, idx in candidate_search(pairs, units, cands)[:a.top]:
            say(f'- fixes {len(f)}, unknown {len(u)}: '
                + '; '.join(f'{cands[i]["header"]} {cands[i]["keys"]:+d} [{cands[i]["confidence"]}]' for i in idx)
                + f' -> {", ".join(f"{p.stem} {p.addr}" for p in f)}')
    text = '\n'.join(lines)
    print(text)
    if a.md:
        with open(a.md, 'w', encoding='utf-8', newline='\n') as fh:
            fh.write(text + '\n')
    return 0


def confirm_variants(spec, raw):
    """SPEC `name.h=K,x.cpp=K,...` -> {stem: variant} for the units of RAW {stem: unit.json} it touches: a header's
    keys at its end (a clean index at or before its exit), a .cpp's keys at its first definition (main_start), keys
    mod 64 (a negative count: removed declarations)."""
    want = []
    for part in spec.split(','):
        name, k = part.rsplit('=', 1)
        want.append((name.strip().lower(), int(k)))
    out = {}
    for st, u in raw.items():
        if 'bounds' not in u:
            continue
        spans = header_spans([tuple(b) for b in u['bounds']], u['n_lines'])
        terms = []
        for name, k in want:
            if name.endswith('.cpp'):
                if name[:-4] == st:
                    terms.append((main_start(u), k % 64))
                continue
            hs = [h for h in spans if base(h) == name]
            if hs:
                terms.append((spans[hs[0]][1], k % 64))
        if terms:
            out[st] = ','.join(f'i{i}:{k}' for i, k in sorted(terms))
    return out


def spec_rows(spec):
    """confirm's SPEC as candidate rows (check_candidates' form)."""
    cands = []
    for part in spec.split(','):
        name, k = part.rsplit('=', 1)
        name = name.strip().lower()
        if name.endswith('.cpp'):
            cands.append({'header': '', 'keys': 0, 'guard': None, 'elsewhere': [(name[:-4], int(k))]})
        else:
            cands.append({'header': name, 'keys': int(k), 'guard': None, 'elsewhere': []})
    return cands


def apply_base(pairs, units, spec):
    """Take SPEC's deficits as made: each pair's base deficits (the verdicts and 'exact now' then start from them)."""
    for p in pairs:
        u = _cached(('unit', p.stem), lambda: _jload(os.path.join(OUT, p.stem, 'unit.json'), {}))
        spans = units[p.stem]
        for c in spec_rows(spec):
            for h in [h for h in spans if c['header'] and base(h) == c['header']][:1]:
                p.base.append((spans[h][1], c['keys'] % 64))
            for st, k in c['elsewhere']:
                if st == p.stem:
                    p.base.append((main_start(u), k % 64))


def describe(unit, idx):
    """A faithful index as `file:line` when it is an include boundary (unit.json's bounds), else `index N`."""
    if idx == 0:
        return 'the unit start'
    if idx >= unit.get('n_lines', 1 << 40):
        return 'the unit end'
    for b in unit.get('bounds', []):
        if b[0] == idx:
            return f'{short(b[1])}:{b[2]}'
    for ad, d in unit.get('defs', {}).items():
        if d['index'] == idx:
            return f'the definition of {ad} ({short(d["file"] or "")}:{d["line"]})'
    stem = os.path.splitext(os.path.basename(unit.get('rel', '')))[0].lower()
    for r in load_defkeys(stem) or []:
        if r[0] == idx:
            return f'{short(unit.get("rel", ""))}:{r[1]} `{r[4][:60]}`'
    return f'index {idx}'


def segment_of(unit, idx):
    """`file from line L` of the include segment that starts at boundary IDX (where a used symbol is declared)."""
    for b in unit.get('bounds', []):
        if b[0] == idx:
            return f'{short(b[1])} from line {b[2]}'
    return 'the code from ' + describe(unit, idx)


def slot_rows(pairs, units, spec):
    """Per SPEC entry: (entry, alike headers, [(pair, region lo, region hi, window, late)]) for the pairs it fixes."""
    heads = sorted({h for u in units.values() for h in u if ours(h)})
    groups = group_singles(solve_singles(pairs, units, heads))
    out = []
    for c in spec_rows(spec):
        if not c['header']:
            continue
        g = [g for g in groups if g[3] == c['keys'] % 64 and any(base(h) == c['header'] for h in g[4])]
        rows = []
        if g:
            for p in g[0][0]:
                h = next(h for h in units[p.stem] if base(h) == c['header'])
                q = units[p.stem][h][1]
                starts = p.starts or [0]
                lo = max(x for x in starts if x <= q)
                nxt = [x for x in starts if x > q]
                hi = min(nxt) if nxt else (p.defidx if p.defidx is not None and not p.late else None)
                w, _ = p.region(q)
                rows.append((p, lo, hi, w, p.late or p.defidx is None))
        out.append((c, g[0][4] if g else [], rows))
    return out


def defkeys_rows(text_rows, keys):
    """[(index, line, cumulative, segment, text)] from the marked points TEXT_ROWS [(marker, index, line, text)] and
    the markers' first labels KEYS {marker: key} (marker 0 and 1 adjacent at the top: their difference is one
    marker's own cost)."""
    if 0 not in keys or 1 not in keys:
        raise SystemExit('keymap defkeys: calibration markers not read')
    cost, base_ = keys[1] - keys[0], keys[0]
    rows = [(i, ln, keys[k] - base_ - cost * k, t) for k, i, ln, t in text_rows if k in keys]
    return [(i, ln, cum, (nxt[2] - cum) if nxt else 0, t) for (i, ln, cum, t), nxt in zip(rows, rows[1:] + [None])]


def cmd_defkeys(a):
    """The key count of every top-level declaration / definition of the unit's own .cpp (a marker before each):
    .work/keymap/<stem>/defkeys.tsv. A block's count is what moving it above a pair's window would add there."""
    vc6, libdefs, _ = ks._libs()
    rel = a.file.replace('\\', '/')
    stem, work = work_of(rel)
    with ks.vms(a, 1):
        lines, bounds, srcmap = load_unit(rel, work)
        main = srcmap_main(srcmap)
        pts = [i for i, (f, ln, top) in enumerate(srcmap)
               if f == main and ln is not None and lines[i].strip() and is_top(i, lines, srcmap)]
        at = {i: k + 2 for k, i in enumerate(pts)}
        out = [ks.MARK % 0, ks.MARK % 1]
        for i, line in enumerate(lines):
            if i in at:
                out.append(ks.MARK % at[i])
            out.append(line)
        end = len(pts) + 2
        out.append(ks.MARK % end)
        mdir = os.path.join(work, 'defk')
        shutil.rmtree(mdir, ignore_errors=True)
        os.makedirs(mdir)
        mpath = os.path.join(mdir, stem + '_defk.cpp')
        with open(mpath, 'w', encoding='latin1', newline='\n') as f:
            f.write('\n'.join(out))
        with vc6.vm_lock():
            vc6.sync([mdir])
            stamp = ks._stamp()
            objdir = f'{vc6.WORK}{ks.BS}ks_{stamp}'
            cmd = [libdefs.flags_for([os.path.join(REPO, rel.replace('/', os.sep))]), '/FAs',
                   f'/Fa"{objdir}{ks.BS}{stem}.asm"', f'/Fo"{objdir}{ks.BS}{stem}.obj"',
                   f'/Tp "{vc6.under_root(mpath)[0]}"']
            rsp = ks._rsp(cmd, stamp)
            got = os.path.join(work, 'defkout')
            shutil.rmtree(got, ignore_errors=True)
            ctext = ks._run_and_fetch([f'mkdir "{objdir}"', f'cl @"{rsp}"'], objdir, f'{stem}.asm', stamp, got)
            vc6.ssh(f'cmd /c del "{rsp}"', check=False)
    asm = os.path.join(got, stem + '.asm')
    if not os.path.exists(asm):
        raise SystemExit('keymap defkeys: no listing\n' + ctext[-2000:])
    with open(asm, encoding='latin1') as f:
        keys = ks.marker_keys(f)
    marks = [(at[i], i, srcmap[i][1], lines[i].strip()[:90]) for i in pts] + [(end, len(lines), None, '(end)')]
    rows = defkeys_rows([(0, 0, 0, '(calibration)'), (1, 0, 0, '(start)')] + marks, keys)
    path = os.path.join(work, 'defkeys.tsv')
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('index\tline\tcumulative\tsegment\ttext\n')
        for r in rows[2:]:
            f.write('\t'.join(str(x) for x in r) + '\n')
    print(f'keymap defkeys {rel}: {len(pts)} points -> {path}')
    return 0


def load_defkeys(stem):
    path = os.path.join(OUT, stem, 'defkeys.tsv')
    if not os.path.exists(path):
        return None
    out = []
    with open(path, encoding='utf-8') as f:
        for line in f.read().splitlines()[1:]:
            i, ln, cum, seg, t = line.split('\t', 4)
            out.append((int(i), None if ln == 'None' else int(ln), int(cum), int(seg), t))
    return out


def cmd_slots(a):
    """Per slot of SPEC: the alternative headers, and per pair it fixes the window an added declaration must sit in
    (after the last used symbol below it, before the next one), and whether moving existing code could do it."""
    pairs, units, _ = load_pairs(a.targets)
    pairs = [p for p in pairs if p.stem in units]
    for c, hs, rows in slot_rows(pairs, units, a.spec):
        print(f'### {c["header"]} +{c["keys"] % 64}')
        print(f'- alike headers ({len(hs)}): ' + ', '.join(short(h) for h in hs))
        for p, lo, hi, w, late in rows:
            u = _cached(('unit', p.stem), lambda: _jload(os.path.join(OUT, p.stem, 'unit.json'), {}))
            bis = _jload(os.path.join(OUT, p.stem, 'bisect.json'), {}).get(p.addr, {})
            brk = {b[1]: b[0] for b in bis.get('breaks', [])}     # region start -> the probe before it

            def used(x):
                return f'the used symbols in {segment_of(u, brk[x])} (before {describe(u, x)})'
            after = 'the unit start' if lo == 0 else used(lo)
            before = ('its own code (it compiles at the unit end)' if hi is None
                      else used(hi) if hi in brk else describe(u, hi))
            how = ('compiled at the unit end (measured: keys after its last line move it): a move inside the unit '
                   'counts only where it crosses a break (+k above, -k below); otherwise it takes keys added (or '
                   'removed: -k)' if late else
                   'a declaration or definition of k = m mod 64 keys moved from below its definition to this window '
                   'works as well as an added one')
            print(f'- {p.stem} {p.addr} (window there {fmt_w(w) if w is not None else "?"}): after {after}; '
                  f'before {before}. {how}.')
            dk = load_defkeys(p.stem)
            if dk and not late and w is not None and p.defidx is not None:
                below = [r for r in dk if r[0] > p.defidx and r[3] and r[3] % 64 in w]
                if below:
                    print(f'  blocks below its definition whose key count is in the window ({len(below)}; nearest '
                          'first): ' + '; '.join(f'line {r[1]} ({r[3]} keys) {r[4][:50]}' for r in below[:6]))
    return 0


def cmd_predict(a):
    """The solver's verdict per pair for SPEC (confirm's form), from the measured windows; no VM. SPEC is opaque
    keys: see the module doc for what that does not cover (declarations the pairs use)."""
    pairs, units, _ = load_pairs(a.targets)
    pairs = [p for p in pairs if p.stem in units]
    cands = []
    for part in a.spec.split(','):
        name, k = part.rsplit('=', 1)
        name = name.strip().lower()
        if name.endswith('.cpp'):
            cands.append({'header': '', 'keys': 0, 'guard': None, 'elsewhere': [(name[:-4], int(k))]})
        else:
            cands.append({'header': name, 'keys': int(k), 'guard': None, 'elsewhere': []})
    allh = {h for u in units.values() for h in u}
    for c in cands:
        if c['header'] and not any(base(h) == c['header'] for h in allh):
            print(f'{c["header"]}: in no measured unit')
    f, b, u = check_candidates(pairs, units, cands)
    for p in pairs:
        tag = 'FIXED' if p in f else 'BROKEN' if p in b else 'unknown' if p in u else \
            ('exact' if p.exact_now() else '-----')
        print(f'{p.stem:22s} {p.addr} {p.kind:8s} {tag}')
    print(f'predict {a.spec}: fixed {len(f)}, broken {len(b)}, unknown {len(u)}')
    return 0


def cmd_confirm(a):
    """Measure a deficit set in every target unit it touches: per pair exact now / exact with the deficits."""
    with open(a.targets) as f:
        tg = parse_targets(f.read())
    stems = sorted({st for st, _, _ in tg} if not a.stems else set(a.stems))
    raw = {st: _jload(os.path.join(OUT, st, 'unit.json'), {}) for st in stems}
    variants = confirm_variants(a.spec, raw)
    fixed = broken = 0
    with ks.vms(a, 1):
        for st, v in variants.items():
            m = Measurer(raw[st]['rel'])
            lines, _, srcmap = m.open()
            if raw[st].get('key') != m.key:
                raise SystemExit(f'keymap confirm: {st} was located on another text: run keymap.py locate again')
            v = ','.join(f'i{top_before(int(t.split(":")[0][1:]), lines, srcmap)}:{t.split(":")[1]}'
                         for t in v.split(','))
            m.run(['0:0', v])
            for st2, ad, kind in tg:
                if st2 != st:
                    continue
                was, now = ad in m.exact('0:0'), ad in m.exact(v)
                fixed += (not was and now)
                broken += (was and not now)
                print(f'{st:22s} {ad} {kind:8s} {"exact" if was else "-----"} -> {"exact" if now else "-----"}  ({v})',
                      flush=True)
    print(f'confirm {a.spec}: fixed {fixed}, broken {broken}, units {len(variants)}')
    return 0


def parser():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)

    def vm_args(p):
        g = p.add_mutually_exclusive_group()
        g.add_argument('--host', metavar='IP')
        g.add_argument('--pool', type=int, metavar='K')
        p.add_argument('--holder-pid', type=int)
    m = sub.add_parser('measure')
    m.add_argument('file')
    m.add_argument('variants', nargs='+')
    m.add_argument('--watch')
    m.add_argument('--fresh', action='store_true')
    vm_args(m)
    lo = sub.add_parser('locate')
    lo.add_argument('file')
    lo.add_argument('n', type=int)
    lo.add_argument('--watch')
    vm_args(lo)
    b = sub.add_parser('bisect')
    b.add_argument('file')
    b.add_argument('--addrs')
    b.add_argument('--samples', type=int, default=8)
    b.add_argument('--full', action='store_true', help='also the full window inside every middle region')
    b.add_argument('--cpp-points', action='store_true', help="also bisect over the .cpp's own top-level lines")
    b.add_argument('--targets', default=TARGETS)
    vm_args(b)
    dk = sub.add_parser('defkeys')
    dk.add_argument('file')
    vm_args(dk)
    sl = sub.add_parser('slots')
    sl.add_argument('spec')
    sl.add_argument('--targets', default=TARGETS)
    pr = sub.add_parser('predict', help='verdicts for n opaque keys per header, no VM (not for used declarations)')
    pr.add_argument('spec', help='name.h=K,x.cpp=K,...')
    pr.add_argument('--targets', default=TARGETS)
    c = sub.add_parser('confirm')
    c.add_argument('spec', help='name.h=K,x.cpp=K,...')
    c.add_argument('stems', nargs='*')
    c.add_argument('--targets', default=TARGETS)
    vm_args(c)
    w = sub.add_parser('windows')
    w.add_argument('stems', nargs='*')
    w.add_argument('--targets', default=TARGETS)
    s = sub.add_parser('solve')
    s.add_argument('--targets', default=TARGETS)
    s.add_argument('--candidates')
    s.add_argument('--base', help="deficits taken as made first (confirm's form name.h=K,...)")
    s.add_argument('--top', type=int, default=15)
    s.add_argument('--md')
    s.add_argument('--libs', action='store_true', help="the libraries' headers too (default: app/ only)")
    return ap


def main(argv=None):
    a = parser().parse_args(argv)
    return {'measure': cmd_measure, 'locate': cmd_locate, 'bisect': cmd_bisect, 'confirm': cmd_confirm, 'predict': cmd_predict, 'slots': cmd_slots, 'defkeys': cmd_defkeys, 'windows': cmd_windows, 'solve': cmd_solve}[a.cmd](a)


if __name__ == '__main__':
    raise SystemExit(main())
