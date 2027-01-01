"""Key-shift measurements on one app translation unit, lock-free: the symbol pads' sweep without touching the tree.

c1xx numbers every symbol of a translation unit (a key); c2 breaks some optimizer ties by key % 64, so a function can
be exact only while the keys before it sit in a window (docs/workflow.md 3.4; .work/run-2026-11-29/d1/report.md). The
pads (co.cpp's CoSymbolPadType, aux_roots_send.h's AuxRootsSendSymbolPadType) put two files inside their windows.

Every command preprocesses the unit verify's way (cl /P: its flags, defines, include list and __FILE__ alias), then
rewrites the text so that compiling it gives every symbol the real compile's key (faithful(): the /P text takes a
file's key late, at its first symbol; the real compile at its first #include). Variants of that text are compiled in
batches of 8 (one cl) on a leased VM and matched like verify matches one file (verify.credit: objmatch, callers on).
The tree, the importer lock and the ledger are never touched: it runs from the main tree or a worktree alike.

  keyshift.py sweep [co|send|both] [--from 0 --to 63] [--pool K | --host IP] [--set] [--sets-dir DIR] [--no-check]
      the handoff's pad sweep (D279), auxpad.py sweep's / sendpad.py's lock-free replacement: each pad value is
      written into the unit's pad enum in the faithful text (no tree edit); prints per value the watched addresses
      (auxpad.py's / sendpad.py's watch sets: HEAD's ledger plus docs/data/pad-held.json), the windows where all are
      exact and the value to set (the longest window's lower middle, sendpad.py's rule). `both` sweeps co and send
      at once on two VMs (--pool 2, the default for both). Before the sweep the real file is compiled once verify's
      way and its exact set compared with the faithful text's at the current pad: a difference is printed as
      FAITHFUL MISMATCH (the sweep's windows are then not to be trusted). --set writes the pick (keyshift.py set).
      Every value's exact set goes to DIR/auxpad-sets.json / sendpad-sets.json (default .work/log, the files
      auxpad.py / sendpad.py write, which tools/re/matchaudit.py reads). ~8 min for 64 values of one unit.
  keyshift.py set co|send N
      write the pad into the source: co = auxpad.py set N (co.cpp's block); send = aux_roots_send.h's enum
      (sendpad.py's writer). The source is the only copy of either value (auxroots.py's went with its generator, R1).
  keyshift.py profile FILE
      the key counter at every include boundary of FILE (repo-relative .cpp): a marker function is put before each
      boundary of the faithful text and its first label ($L<key>) read from a /FAs listing. Writes
      .work/keyshift/<stem>/profile.tsv (index, cumulative keys, keys of the segment that follows, file, line) and
      profile.files.tsv (per file: where first entered, its own keys).
  keyshift.py shift FILE VARIANT... [--keep-pads] [--watch ADDR,...]
      positional experiments: a VARIANT is a comma list of POS:N, N extra keys (`extern int` declarations) inserted
      before include boundary POS (profile.tsv's index; 0 the unit's start, E its end). The unit's pad enums are
      blanked first unless --keep-pads (`0:0` is the unit with no pad). Prints per variant the exact count and the
      watched addresses; results accumulate in .work/keyshift/<stem>/shift.json
      while the preprocessed text stays the same (shift.json.key).

VMs: --host IP uses that VM; otherwise K are leased from pool.py (default 1, both: 2) and released at the end.
Origin: builder PAD's ppx.py / keyprofile.py / shiftx.py (run 2026-11-30), on D1's measurements.
"""
import argparse
import contextlib
import hashlib
import json
import os
import re
import shutil
import sys
import tarfile
import threading
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
sys.path.insert(1, os.path.join(REPO, 'tools', 're'))

BS = chr(92)
OUT = os.path.join(REPO, '.work', 'keyshift')
BATCH = 8

UNITS = {
    'co': {'src': 'app/client/co.cpp', 'enum': 'CoSymbolPadType', 'prefix': 'CO_PAD_', 'holder': 'app/client/co.cpp',
           'sets': 'auxpad-sets.json'},
    'send': {'src': 'app/client/sclient.cpp', 'enum': 'AuxRootsSendSymbolPadType', 'prefix': 'AUX_ROOTS_SEND_PAD_',
             'holder': 'app/shared/auxdata/aux_roots_send.h', 'sets': 'sendpad-sets.json'},
}
PAD_ENUMS = tuple(u['enum'] for u in UNITS.values())


# ---------------------------------------------------------------- the faithful text (pure; tested)

LINE = re.compile(r'^\s*#line (\d+) "(.*)"\s*$')
TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[{}();=]|\b(?:class|struct|union|enum|namespace|extern)\b')


def pad_line_re(enums=PAD_ENUMS):
    return re.compile(r'^enum (%s) \{[^}]*\};[^\n]*$' % '|'.join(re.escape(e) for e in enums), re.M)


def faithful(text, keep_pads=True, srcmap=None):
    """(lines, bounds, stats): cl /P text rewritten so that compiling it gives every symbol the real file's c1xx key.

    Measured (PAD, inckeys*.py; cmpkeys.py checked every function's first label of co.cpp and sclient.cpp): the real
    compile takes one key for every distinct file when it is first included; a compile of /P text takes a file's key
    only when the first symbol with a source position in that file is made. __FILE__ / __LINE__ are already expanded
    in /P text, so the #line directives carry nothing the code needs: they are all dropped (one file, one file key)
    and one declaration (`extern int PADFILE_n;`, one key; `typedef int` inside a class) put where each file is first
    entered. bounds[k - 1] = (index in lines, file, line) of include boundary k (a change of file at brace depth 0;
    a shift inserted there precedes the file's key, as a declaration before the #include would). stats counts the
    first entries by brace kind ('skipped': entered mid-statement, no dummy). SRCMAP (a list) gets one row per line of
    the result: (file, source line, at top level: brace depth 0 and no statement open); dummies and dropped #line
    directives get (file, None, False). keymap.py places keys at definition boundaries with it."""
    if not keep_pads:
        text = pad_line_re().sub('', text)
    out, bounds, stack, stmt = [], [], [], []
    seen = set()
    cur = main = None
    main_keyed = False      # the unit's own file has its key (a symbol was made in it, or an include returned to it)
    first_include = True
    n = 0
    stats = {}
    for line in text.split('\n'):
        m = LINE.match(line)
        if m:
            f = m.group(2)
            if f != cur and not stack:
                bounds.append((len(out), f.replace('\\\\', '\\'), int(m.group(1))))
            if main is None:
                main = f
                seen.add(f)
            new = f not in seen
            if f == main and cur is not None and cur != main and not main_keyed:
                main_keyed = True       # the first return to the unit's own file: the real compile keys it here
                new = True
            if new:
                seen.add(f)
                if first_include and f != main and not main_keyed:
                    first_include = False       # the text's own (lazily made) file key stands for this one
                else:
                    first_include = False
                    kind = stack[-1] if stack else 'file'
                    if stack:
                        stats[kind] = stats.get(kind, 0) + 1
                    if kind in ('file', 'ns', 'code') and not stmt:
                        out.append('extern int PADFILE_%05d;' % n)
                    elif kind == 'class' and not stmt:
                        out.append('typedef int PADFILE_%05d;' % n)
                    else:
                        stats['skipped'] = stats.get('skipped', 0) + 1
                    n += 1
            cur = f
            out.append('')
            if srcmap is not None:
                srcmap.extend([(f, None, False)] * (len(out) - len(srcmap)))
            srcline = int(m.group(1))
            continue
        top = not stack and not stmt
        if not line.lstrip().startswith('#'):
            if cur == main and not main_keyed and line.strip():
                main_keyed = True
            for t in TOKEN.findall(line):
                if t == '{':
                    if 'enum' in stmt:
                        kind = 'enum'
                    elif '=' in stmt or '(' in stmt:
                        kind = 'code'
                    elif 'namespace' in stmt or 'extern' in stmt:
                        kind = 'ns'
                    elif 'class' in stmt or 'struct' in stmt or 'union' in stmt:
                        kind = 'class'
                    else:
                        kind = 'code' if stack and stack[-1] == 'code' else 'ns'
                    stack.append(kind)
                    stmt = []
                elif t == '}':
                    if stack:
                        stack.pop()
                    stmt = []
                elif t == ';':
                    stmt = []
                elif t[0] in '"\'':
                    stmt.append('lit')
                else:
                    stmt.append(t)
        out.append(line)
        if srcmap is not None:
            srcmap.append((cur, srcline, top))
        srcline += 1
    stats['files'] = len(seen)
    return out, bounds, stats


def pad_value(line, prefix):
    return len(re.findall(re.escape(prefix) + r'\d+', line))


def find_pad(lines, enum):
    """Index of the line holding ENUM's pad (exactly one, else SystemExit)."""
    rx = re.compile(r'^enum %s \{[^}]*\};' % re.escape(enum))
    hits = [i for i, l in enumerate(lines) if rx.match(l)]
    if len(hits) != 1:
        raise SystemExit(f'keyshift: {len(hits)} lines hold enum {enum} in the preprocessed unit (want 1)')
    return hits[0]


def with_pad_line(line, enum, prefix, n):
    """LINE (the pad enum) holding n enumerators, as auxpad.py / sendpad.py write them."""
    body = ', '.join(f'{prefix}{i:02d}' for i in range(n))
    return re.sub(r'^enum %s \{[^}]*\};' % re.escape(enum),
                  lambda m: f'enum {enum} {{ {body} }};' if n else f'enum {enum} {{ }};', line, count=1)


def parse_variant(variant):
    res = []
    for part in variant.split(','):
        pos, n = part.split(':')
        if pos != 'E':
            int(pos)
        res.append((pos, int(n)))
    return res


def render(lines, bounds, variant, vid):
    """The text with VARIANT's keys inserted (bounds: indexes of include boundaries 1..)."""
    ins = {}
    for pos, n in parse_variant(variant):
        if not n:
            continue
        text = ' '.join(f'extern int PADX_{vid}_{pos}_{i:03d};' for i in range(n))
        at = len(lines) if pos == 'E' else (0 if int(pos) == 0 else bounds[int(pos) - 1])
        ins.setdefault(at, []).append(text)
    out = []
    for i, line in enumerate(lines):
        out.extend(ins.get(i, ()))
        out.append(line)
    out.extend(ins.get(len(lines), ()))
    return '\n'.join(out)


def windows(ok):
    runs, start, prev = [], None, None
    for n in sorted(ok) + [None]:
        if start is not None and (n is None or n != prev + 1):
            runs.append((start, prev))
            start = None
        if n is not None and start is None:
            start = n
        prev = n
    return runs


def pick(runs):
    """sendpad.py's rule: the longest window (the lowest on a tie), its lower middle."""
    if not runs:
        return None
    best = max(runs, key=lambda r: (r[1] - r[0], -r[0]))
    return (best[0] + best[1]) // 2


def fmt_runs(runs):
    return ', '.join(f'{x}..{y}' if x != y else str(x) for x, y in runs) or 'none'


# ---------------------------------------------------------------- the VM side

def _libs():
    import vc6
    import libdefs
    return vc6, libdefs, libdefs.APP_LIBS['app']


def _run_and_fetch(lines, objdir, pattern, stamp, out):
    """run_bat(LINES), then the files PATTERN of the VM's objdir tarred into OUT; returns the compiler text."""
    vc6, _, _ = _libs()
    p = vc6.run_bat(list(lines) + [f'cd /d "{objdir}" && tar -cf ..{BS}ks_{stamp}.tar {pattern}'])
    os.makedirs(out, exist_ok=True)
    tar = os.path.join(out, f'ks_{stamp}.tar')
    try:
        vc6.scp(vc6.remote(f'{vc6.WORK}{BS}ks_{stamp}.tar'), tar)
        with tarfile.open(tar) as t:
            t.extractall(out)
        os.remove(tar)
    except SystemExit:
        pass
    vc6.ssh(f'cmd /c rmdir /s /q "{objdir}" & del "{vc6.WORK}{BS}ks_{stamp}.tar"', check=False)
    return p.stdout + p.stderr


def _stamp():
    return time.strftime('%Y%m%d%H%M%S') + f'_{os.getpid()}_{threading.get_ident()}'


def _rsp(cmd, stamp):
    vc6, _, _ = _libs()
    rsp = f'ks_{stamp}.rsp'
    local = os.path.join(os.environ.get('TEMP', '.'), 'enb_' + rsp)
    with open(local, 'w', newline='') as f:
        f.write(vc6.tree_named('\r\n'.join(cmd)) + '\r\n')
    vc6.ensure_work()
    vc6.scp(local, vc6.remote(vc6.WORK + BS + rsp))
    os.remove(local)
    return f'{vc6.WORK}{BS}{rsp}'


def preprocess(rel, work):
    """cl /P of one app file, verify's way (flags, defines, include list, __FILE__ alias): the .i text."""
    vc6, libdefs, app = _libs()
    path = os.path.join(REPO, rel.replace('/', os.sep))
    root = libdefs.dest('app')
    srcs = [vc6.under_root(path)]
    incs = [vc6.under_root(i) for i in libdefs.tree_includes()]
    with vc6.vm_lock():
        vc6.sync([os.path.dirname(path)] + [f for f, _ in incs]
                 + [vc6.under_root(d)[0] for d in [d for d, _, _ in os.walk(root)] + libdefs.late_sync()])
        setup, srcs = vc6._alias_setup(srcs, REPO, app['file_root'])
        stamp = _stamp()
        objdir = f'{vc6.WORK}{BS}ks_{stamp}'
        cmd = [libdefs.flags_for([path]), '/P'] + [f'/I "{f}"' for f in vc6.alias_front_includes(REPO)] \
            + [f'/I "{f}"' for f, _ in incs] \
            + [f'/I "{f}"' for f in vc6.alias_includes(REPO)] \
            + [f'/D "{d}"' for d in app['defines']] + [f'"{f}"' for f, _ in srcs]
        rsp = _rsp(cmd, stamp)
        out = os.path.join(work, 'pp')
        shutil.rmtree(out, ignore_errors=True)
        # cl runs in the project folder (_alias_setup's cd: the relative /I folders, D283); /P writes the .i there
        stem = os.path.splitext(os.path.basename(path))[0]
        text = _run_and_fetch(list(setup) + [f'mkdir "{objdir}"', f'cl @"{rsp}"', f'move /y "{stem}.i" "{objdir}" >nul'],
                              objdir, '*.i', stamp, out)
        vc6.ssh(f'cmd /c del "{rsp}"', check=False)
    got = [f for f in os.listdir(out) if f.lower().endswith('.i')] if os.path.isdir(out) else []
    if len(got) != 1:
        raise SystemExit(f'keyshift: cl /P of {rel} gave no .i text:\n' + text[-2000:])
    with open(os.path.join(out, got[0]), encoding='latin1') as f:
        return f.read()


def compile_texts(rel, texts, work):
    """Compile {name: text} (one cl, the unit's flags); {name: object path}, compiler text."""
    vc6, libdefs, _ = _libs()
    src = os.path.join(work, 'src')
    shutil.rmtree(src, ignore_errors=True)
    os.makedirs(src, exist_ok=True)     # a file still held open (antivirus) can leave the folder: every source below is rewritten
    paths = []
    for name, text in texts.items():
        p = os.path.join(src, name + '.cpp')
        with open(p, 'w', encoding='latin1', newline='\n') as f:
            f.write(text)
        paths.append(p)
    out = os.path.join(work, 'obj')
    shutil.rmtree(out, ignore_errors=True)
    rc, text = vc6.compile_sources(paths, [], defines=[], out=out,
                                   flags=libdefs.flags_for([os.path.join(REPO, rel.replace('/', os.sep))]))
    objs = {n: os.path.join(out, n + '.obj') for n in texts if os.path.exists(os.path.join(out, n + '.obj'))}
    return objs, text


def exact_set(obj, rel):
    """verify's match of one object (credit: objmatch, callers on): the exact addresses as '0x...' strings."""
    import verify
    found = verify.credit([obj], [os.path.join(REPO, rel.replace('/', os.sep))])
    return {'0x%X' % (a if isinstance(a, int) else int(a, 16)) for s in found.values() for a in s}


def real_set(rel, work):
    """The real file compiled verify's way (verify.compile_objects) and matched: its exact set."""
    import verify
    out = os.path.join(work, 'real')
    objs, text = verify.compile_objects([os.path.join(REPO, rel.replace('/', os.sep))], out)
    objs = [o for o in objs if o.lower().endswith('.obj')]
    if not objs:
        raise SystemExit(f'keyshift: the real compile of {rel} gave no object:\n' + text[-2000:])
    return exact_set(objs[0], rel)


def errors_of(text):
    return [l.strip() for l in text.splitlines() if ' error ' in l][:3]


@contextlib.contextmanager
def vms(a, k):
    """--host IP, else K VMs leased from pool.py; yields the host list."""
    import vc6
    if getattr(a, 'host', None):
        import vc6config
        os.environ['ENB_VC6_HOSTS'] = a.host if '@' in a.host else vc6config.CFG['user'] + '@' + a.host
        yield vc6.hosts()
        return
    from vc6lock import pool_lease
    with pool_lease(k, getattr(a, 'holder_pid', None)):
        yield vc6.hosts()


# ---------------------------------------------------------------- sweep

def watch_of(name):
    """auxpad.py's / sendpad.py's watch set (their WATCH lists as HEAD's ledger holds them) and every pad-held.json
    pair of the unit's file (co: 0x6FD310 too; sclient: 0x701D70, which sendpad.py's WATCH lacks)."""
    if name == 'co':
        import auxpad as m
        watch, held = m.watch_list(), m.pad_held(('co',))
    else:
        import sendpad as m
        watch, held = m.watch_list(m.watch_source()), m.pad_held(('sclient',))
    return watch + sorted(held - set(watch), key=lambda a: int(a, 16))


def current_of(name):
    u = UNITS[name]
    with open(os.path.join(REPO, u['holder'].replace('/', os.sep)), encoding='latin1') as f:
        m = re.search(r'^enum %s \{[^}]*\};' % re.escape(u['enum']), f.read(), re.M)
    return pad_value(m.group(0), u['prefix']) if m else None


def sweep_unit(name, lo, hi, check, sets_dir, host=None, say=print):
    """{value: exact set} of one unit's pad sweep; returns a result dict."""
    import vc6
    if host:
        vc6.use_host(host)
    u = UNITS[name]
    work = os.path.join(OUT, name)
    os.makedirs(work, exist_ok=True)
    watch = watch_of(name)
    cur = current_of(name)
    t0 = time.time()
    lines, _, stats = faithful(preprocess(u['src'], work), keep_pads=True)
    at = find_pad(lines, u['enum'])
    if pad_value(lines[at], u['prefix']) != cur:
        raise SystemExit(f'keyshift {name}: the preprocessed pad ({pad_value(lines[at], u["prefix"])}) is not the '
                         f'tree\'s ({cur})')
    say(f'{name}: {u["src"]} preprocessed ({len(lines)} lines, {stats["files"]} files); watch {" ".join(watch)}; '
        f'current pad {cur} [{vc6.current_host()}]')
    mismatch = None
    values = list(range(lo, hi + 1))
    if check and cur is not None and cur not in values:
        values.append(cur)
    sets, errs = {}, {}
    for k in range(0, len(values), BATCH):
        batch = values[k:k + BATCH]
        texts = {}
        for n in batch:
            v = list(lines)
            v[at] = with_pad_line(v[at], u['enum'], u['prefix'], n)
            texts[f'{name}_pad{n:02d}'] = '\n'.join(v)
        objs, text = compile_texts(u['src'], texts, work)
        for n in batch:
            o = objs.get(f'{name}_pad{n:02d}')
            sets[n] = exact_set(o, u['src']) if o else set()
            errs[n] = errors_of(text) if not o else []
            if lo <= n <= hi:
                hit = [w for w in watch if w in sets[n]]
                say(f'{name} {n:3d}  {len(hit)}/{len(watch)}  ' + ' '.join(w + ('+' if w in sets[n] else '-')
                                                                             for w in watch)
                    + f'  total {len(sets[n])}' + (f'  ERRORS {errs[n]}' if errs[n] else '') + ('  (current)' if n == cur else ''))
    if check and cur is not None:
        real = real_set(u['src'], work)
        if real != sets.get(cur):
            mismatch = (sorted(real - sets.get(cur, set())), sorted(sets.get(cur, set()) - real))
    if sets_dir:
        import sendpad
        sendpad.save_sets(os.path.join(sets_dir, u['sets']), u['src'], {n: s for n, s in sets.items() if lo <= n <= hi},
                          {n: e for n, e in errs.items() if lo <= n <= hi}, REPO)
    ok = [n for n in range(lo, hi + 1) if all(w in sets[n] for w in watch)]
    runs = windows(ok)
    return {'name': name, 'watch': watch, 'current': cur, 'runs': runs, 'pick': pick(runs), 'mismatch': mismatch,
            'seconds': time.time() - t0, 'in_window': any(x <= (cur if cur is not None else -1) <= y for x, y in runs)}


def summary(r):
    line = (f'keyshift {r["name"]}: all {len(r["watch"])} watched exact at {fmt_runs(r["runs"])}; current {r["current"]} '
            + ('(in a window)' if r['in_window'] else '(OUTSIDE every window)'))
    if r['pick'] is not None:
        line += f'; set {r["pick"]}: python tools/vc6/keyshift.py set {r["name"]} {r["pick"]}'
    else:
        line += '; no value keeps them all'
    line += f'  ({r["seconds"]:.0f} s)'
    if r['mismatch'] is not None:
        line += (f'\n  FAITHFUL MISMATCH at the current pad: real-only {" ".join(r["mismatch"][0][:10])}; '
                 f'text-only {" ".join(r["mismatch"][1][:10])} (the windows above are not to be trusted)')
    return line


def cmd_sweep(a):
    import verify
    names = ['co', 'send'] if a.unit == 'both' else [a.unit]
    k = a.pool or len(names)
    verify.image()                  # the client, loaded once before any thread
    lock = threading.Lock()
    log_path = os.path.join(REPO, '.work', 'log', 'keyshift-sweep.log')
    os.makedirs(os.path.dirname(log_path), exist_ok=True)
    with open(log_path, 'w', encoding='utf-8') as log, vms(a, k) as hosts:
        def say(s):
            with lock:
                print(s, file=log, flush=True)
                if a.verbose:
                    print(s, flush=True)
        results, failures = {}, {}

        def one(name, host):
            try:
                results[name] = sweep_unit(name, a.lo, a.hi, not a.no_check, a.sets_dir, host, say)
            except BaseException as e:      # SystemExit included
                import traceback
                say(traceback.format_exc())
                failures[name] = e
        if len(names) > 1 and len(hosts) > 1:
            th = [threading.Thread(target=one, args=(n, hosts[i])) for i, n in enumerate(names)]
            for t in th:
                t.start()
            for t in th:
                t.join()
        else:
            for n in names:
                one(n, hosts[0])
        rc = 0
        for n in names:
            if n in failures:
                print(f'keyshift {n}: failed: {failures[n]}')
                rc = 2
                continue
            r = results[n]
            s = summary(r)
            print(s, file=log)
            print(s)
            if r['pick'] is None or r['mismatch'] is not None:
                rc = max(rc, 1)
            elif a.set and not r['in_window']:
                set_pad(n, r['pick'])
    print(f'  (log {os.path.relpath(log_path, REPO)})')
    return rc


def set_pad(name, n):
    if name == 'co':
        import auxpad
        return auxpad.set_pad(argparse.Namespace(n=n))
    import sendpad
    with open(sendpad.H, 'rb') as f:
        text = f.read().decode('latin-1')
    with open(sendpad.H, 'wb') as f:
        f.write(sendpad.with_pad(text, n).encode('latin-1'))
    print(f'keyshift: AuxRootsSendSymbolPadType holds {n} (app/shared/auxdata/aux_roots_send.h)')
    return 0


# ---------------------------------------------------------------- profile

MARK = 'int PADMARK_%05d(int a) { while (a & 1) a >>= 1; return a; }'


def mark(lines, bounds):
    """(marked text, [(marker index, file, line)]): a marker before every include boundary; marker 0 is the
    calibration one at the top (adjacent to marker 1), the last one is the unit's end."""
    at = {}
    marks = [(0, '(calibration)', 0)]
    for k, (idx, f, ln) in enumerate(bounds):
        at.setdefault(idx, []).append(k + 1)
        marks.append((k + 1, f, ln))
    n = len(bounds) + 1
    marks.append((n, '(end)', 0))
    out = [MARK % 0]
    for i, line in enumerate(lines):
        out.extend(MARK % k for k in at.get(i, ()))
        out.append(line)
    out.extend(MARK % k for k in at.get(len(lines), ()))
    out.append(MARK % n)
    return '\n'.join(out), marks


def marker_keys(asm_lines):
    """{marker index: its first $L label number} of a /FAs listing."""
    keys, cur = {}, None
    for l in asm_lines:
        m = re.match(r'^\?PADMARK_(\d+)@@YAHH@Z PROC', l)
        if m:
            cur = int(m.group(1))
            continue
        if cur is not None:
            m = re.match(r'^\$L(\d+):', l)
            if m:
                keys[cur] = int(m.group(1))
                cur = None
            elif ' ENDP' in l:
                cur = None
    return keys


def profile_rows(keys, marks):
    """[(index, cumulative keys, segment keys, file, line)] with the markers' own cost taken off."""
    if 0 not in keys or 1 not in keys:
        raise SystemExit(f'keyshift profile: calibration markers not read ({len(keys)} markers)')
    cost, base = keys[1] - keys[0], keys[0]
    rows = [(idx, keys[idx] - base - cost * idx, f, ln) for idx, f, ln in marks if idx in keys]
    return [(idx, cum, (nxt[1] - cum) if nxt else 0, f, ln)
            for (idx, cum, f, ln), nxt in zip(rows, rows[1:] + [None])]


def cmd_profile(a):
    vc6, libdefs, _ = _libs()
    rel = a.file.replace('\\', '/')
    stem = os.path.splitext(os.path.basename(rel))[0].lower()
    work = os.path.join(OUT, stem)
    os.makedirs(work, exist_ok=True)
    with vms(a, 1):
        lines, bounds, _ = faithful(preprocess(rel, work))
        text, marks = mark(lines, bounds)
        mdir = os.path.join(work, 'marked')
        shutil.rmtree(mdir, ignore_errors=True)
        os.makedirs(mdir)
        mpath = os.path.join(mdir, stem + '_marked.cpp')
        with open(mpath, 'w', encoding='latin1', newline='\n') as f:
            f.write(text)
        with vc6.vm_lock():
            vc6.sync([mdir])
            stamp = _stamp()
            objdir = f'{vc6.WORK}{BS}ks_{stamp}'
            cmd = [libdefs.flags_for([os.path.join(REPO, rel.replace('/', os.sep))]), '/FAs',
                   f'/Fa"{objdir}{BS}{stem}.asm"', f'/Fo"{objdir}{BS}{stem}.obj"', f'/Tp "{vc6.under_root(mpath)[0]}"']
            rsp = _rsp(cmd, stamp)
            asm_dir = os.path.join(work, 'asm')
            shutil.rmtree(asm_dir, ignore_errors=True)
            ctext = _run_and_fetch([f'mkdir "{objdir}"', f'cl @"{rsp}"'], objdir, f'{stem}.asm', stamp, asm_dir)
            vc6.ssh(f'cmd /c del "{rsp}"', check=False)
    errs = errors_of(ctext)
    if errs:
        print('compile errors:', *errs, sep='\n  ')
    asm = os.path.join(work, 'asm', stem + '.asm')
    if not os.path.exists(asm):
        raise SystemExit('keyshift profile: no listing\n' + ctext[-2000:])
    with open(asm, encoding='latin1') as f:
        rows = profile_rows(marker_keys(f), marks)
    shutil.rmtree(os.path.join(work, 'asm'), ignore_errors=True)
    with open(os.path.join(work, 'profile.tsv'), 'w', newline='\n') as f:
        f.write('index\tcumulative\tsegment\tfile\tline\n')
        for r in rows:
            f.write('\t'.join(str(x) for x in r) + '\n')
    own, first = {}, {}
    for idx, cum, seg, fn, ln in rows[:-1]:
        own[fn] = own.get(fn, 0) + seg
        first.setdefault(fn, cum)
    with open(os.path.join(work, 'profile.files.tsv'), 'w', newline='\n') as f:
        f.write('first_at\town_keys\tfile\n')
        for fn in first:
            f.write(f'{first[fn]}\t{own[fn]}\t{fn}\n')
    print(f'keyshift profile {rel}: {len(marks)} markers, total keys {rows[-1][1]}, {len(first)} files -> '
          f'{os.path.relpath(work, REPO)}{os.sep}profile.tsv, profile.files.tsv')
    return 0


# ---------------------------------------------------------------- shift

def text_key(lines, flags='', repo=REPO):
    """The identity of a measured unit: a hash of its faithful text and compile flags, the same in every worktree (the
    checkout's own path, in #line directives, is left out)."""
    text = '\n'.join(lines) + '\0' + flags
    for root in (repo.replace(BS, BS * 2), repo, repo.replace(BS, '/')):
        text = re.sub(re.escape(root), '<repo>', text, flags=re.I)
    return hashlib.sha256(text.encode('latin1', 'replace')).hexdigest()


def unit_key(rel, lines):
    _, libdefs, _ = _libs()
    return text_key(lines, libdefs.flags_for([os.path.join(REPO, rel.replace('/', os.sep))]))


def saved_key(path):
    """The text_key the results in PATH were measured on (PATH.key), None without one."""
    if not os.path.exists(path + '.key'):
        return None
    with open(path + '.key') as f:
        return f.read().strip()


def keyed_results(path, key, fresh=False):
    """PATH's saved results when they were measured on the text KEY names; otherwise (another head, an edit, results
    from before the keys, FRESH) they are deleted, and {} starts under KEY."""
    if not fresh and saved_key(path) == key and os.path.exists(path):
        with open(path) as f:
            return json.load(f)
    if os.path.exists(path):
        if not fresh:
            print(f'{os.path.relpath(path, REPO)}: measured on another text, dropped', flush=True)
        os.remove(path)
    with open(path + '.key', 'w') as f:
        f.write(key)
    return {}


def cmd_shift(a):
    import verify
    rel = a.file.replace('\\', '/')
    stem = os.path.splitext(os.path.basename(rel))[0].lower()
    work = os.path.join(OUT, stem)
    os.makedirs(work, exist_ok=True)
    for v in a.variants:
        parse_variant(v)
    watch = [w.upper().replace('0X', '0x') for w in (a.watch.split(',') if a.watch else [])]
    res_path = os.path.join(work, 'shift' + ('.keep' if a.keep_pads else '') + '.json')
    with vms(a, 1):     # preprocessed every time: the text decides whether the saved results still hold
        lines, bounds, _ = faithful(preprocess(rel, work), keep_pads=a.keep_pads)
        res = keyed_results(res_path, unit_key(rel, lines), a.fresh)
        todo = [v for v in dict.fromkeys(a.variants) if v not in res]
        if todo:
            verify.image()
            idx = [b[0] for b in bounds]
            for v in todo:
                for pos, _ in parse_variant(v):
                    if pos != 'E' and int(pos) > len(idx):
                        raise SystemExit(f'keyshift shift: boundary {pos} past the unit\'s {len(idx)}')
            for k in range(0, len(todo), BATCH):
                batch = todo[k:k + BATCH]
                texts = {f'{stem}_v{j:02d}': render(lines, idx, v, f'{k + j:03d}') for j, v in enumerate(batch)}
                objs, text = compile_texts(rel, texts, work)
                for j, v in enumerate(batch):
                    o = objs.get(f'{stem}_v{j:02d}')
                    if not o:
                        print(f'{v}: no object {errors_of(text)}', flush=True)
                        continue
                    res[v] = sorted(exact_set(o, rel))
                    with open(res_path, 'w') as f:
                        json.dump(res, f)
    for v in a.variants:
        if v in res:
            ex = set(res[v])
            print(f'{v:24s} {len(ex):4d} ' + ' '.join(w if w in ex else '-' * len(w) for w in watch), flush=True)
    return 0


# ---------------------------------------------------------------- set

def cmd_set(a):
    return set_pad(a.unit, a.n)


def parser():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)

    def vm_args(p):
        g = p.add_mutually_exclusive_group()
        g.add_argument('--host', metavar='IP', help='use this build VM instead of leasing')
        g.add_argument('--pool', type=int, metavar='K', help='VMs to lease from pool.py')
        p.add_argument('--holder-pid', type=int, help="the lease's holder pid (pool.py's default otherwise)")
    s = sub.add_parser('sweep', help="the pads' sweep (co, send or both)")
    s.add_argument('unit', nargs='?', default='both', choices=['co', 'send', 'both'])
    s.add_argument('--from', dest='lo', type=int, default=0)
    s.add_argument('--to', dest='hi', type=int, default=63)
    s.add_argument('--set', action='store_true', help="write the pick when the current pad is outside every window")
    s.add_argument('--no-check', action='store_true', help='skip the real compile at the current pad')
    s.add_argument('--sets-dir', default=os.path.join(REPO, '.work', 'log'), metavar='DIR',
                   help="where every value's exact set goes (auxpad-sets.json / sendpad-sets.json; default %(default)s)")
    s.add_argument('-v', '--verbose', action='store_true', help='print every value (always in the log)')
    vm_args(s)
    t = sub.add_parser('set', help='write a pad value')
    t.add_argument('unit', choices=['co', 'send'])
    t.add_argument('n', type=int)
    p = sub.add_parser('profile', help='keys at every include boundary')
    p.add_argument('file')
    vm_args(p)
    x = sub.add_parser('shift', help='keys inserted at include boundaries')
    x.add_argument('file')
    x.add_argument('variants', nargs='+', metavar='POS:N[,POS:N...]')
    x.add_argument('--keep-pads', action='store_true')
    x.add_argument('--watch', metavar='ADDR,...')
    x.add_argument('--fresh', action='store_true', help='measure again variants already in shift.json')
    vm_args(x)
    return ap


def main(argv=None):
    a = parser().parse_args(argv)
    if a.cmd == 'sweep' and not 0 <= a.lo <= a.hi:
        raise SystemExit('keyshift sweep: --from <= --to, both >= 0')
    return {'sweep': cmd_sweep, 'set': cmd_set, 'profile': cmd_profile, 'shift': cmd_shift}[a.cmd](a)


if __name__ == '__main__':
    raise SystemExit(main())
