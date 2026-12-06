"""Per-commit residue audit (N18, run 2026-12-05; promoted by T1): does a commit make any not-exact function worse?

    python tools/re/sigaudit_commit.py COMMIT [COMMIT | A..B ...] [--all-units] [--pool K] [--host IP] [--only f.cpp,..]
    python tools/re/sigaudit_commit.py --help

For each commit C: the units (.cpp) it reaches (its changed .cpp files plus every .cpp naming an identifier on the
changed lines of a changed header, at most 25 files per name; --all-units: every .cpp that includes a changed header,
transitively), compiled twice on a leased VM with verify's flags and includes: the tree of app/ at C and at C^.
Every not-exact function (the ledger's addresses) whose masked code differs between the two objects is measured with
explain.py's masked residue (and the raw count). Table: regressions first, then unchanged, then improvements;
`parent -> commit`. Logs and trees: .work/sigaudit_commit/<C>/ (report.txt, head.log, rev.log), summary on stdout and
in .work/log/sigaudit_commit-<stamp>.log.

N18's lessons (kept here so nobody relearns them):
  * Compare `git archive` trees of app/ at C and at C^, never a reverse patch of the working tree: a patch -R
    misses hunks that moved or conflicted, and the "parent" form then is no real earlier tree.
  * Extract the archive with Python's tarfile: Git Bash's tar reads `C:` as a remote host.
  * Names come from the union of every symbols.json version since 2026-11-28 (symunion): a rename or an address
    move between C^ and C would otherwise leave the function unpaired and invisible.
  * A function named only by an Unknown_XXXXXX@ symbol pairs by that address; one with no symbols.json name at all
    is printed as NAMELESS-DIFF (unmeasured, needs a look by hand).
  * A function whose bytes are equal in both objects is skipped; one exact only in the parent is a LOSS row.
"""
import collections
import io
import json
import os
import re
import shutil
import subprocess
import sys
import tarfile
import time

WT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(WT, 'tools', 'vc6'))
sys.path.insert(0, os.path.join(WT, 'tools', 're'))
OUT = os.path.join(WT, '.work', 'sigaudit_commit')
LOGDIR = os.path.join(WT, '.work', 'log')


INCL = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)


def git(*args):
    return subprocess.run(['git'] + list(args), cwd=WT, capture_output=True, text=True, encoding='latin1').stdout


def read(rel):
    return open(os.path.join(WT, rel), encoding='latin1', newline='').read()


_graph = None


def app_files():
    out = []
    for d, _, fs in os.walk(os.path.join(WT, 'app')):
        for f in fs:
            if f.lower().endswith(('.cpp', '.h', '.inl')):
                out.append(os.path.relpath(os.path.join(d, f), WT).replace(os.sep, '/'))
    return out


def includers():
    """{basename lower: set(files that include it)}"""
    global _graph
    if _graph is None:
        _graph = collections.defaultdict(set)
        for rel in app_files():
            for inc in INCL.findall(read(rel)):
                _graph[os.path.basename(inc).lower()].add(rel)
    return _graph


def changed(c):
    return [f for f in git('diff', '--name-only', f'{c}^', c).split() if f.startswith('app/')
            and f.lower().endswith(('.cpp', '.h', '.inl'))]


KW = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'operator', 'virtual', 'void', 'int', 'const', 'unsigned'}
CALL = re.compile(r'(~?[A-Za-z_]\w*)\s*\(')


def names_of(c, files):
    out = set()
    for f in files:
        if not f.lower().endswith(('.h', '.inl')):
            continue
        for l in git('diff', '-U0', f'{c}^', c, '--', f).splitlines():
            if l[:1] in '+-' and not l.startswith(('+++', '---')):
                out |= {n for n in re.findall(r'[A-Za-z_]\w*', l[1:].split('//')[0]) if n not in KW}
    return out


ALLUNITS = False


def units(c):
    g = includers()
    files = changed(c)
    names = names_of(c, files)
    start = [f for f in files if f.lower().endswith('.cpp')]
    texts = {r: read(r) for r in app_files()}
    for n in sorted(names):
        w = re.compile(r'\b' + n + r'\b')
        hit = [r for r, t in texts.items() if r.endswith('.cpp') and w.search(t)]
        if len(hit) <= 25:
            start += hit
        else:
            print(f'  {c}: name {n} in {len(hit)} files: changed units only', file=sys.stderr)
    if not ALLUNITS:
        return sorted(set(u for u in start if os.path.exists(os.path.join(WT, u)))), files
    start = files + start
    seen, todo, out = set(), list(dict.fromkeys(start)), set()
    while todo:
        f = todo.pop()
        if f in seen:
            continue
        seen.add(f)
        if f.lower().endswith('.cpp'):
            out.add(f)
            continue
        todo.extend(g.get(os.path.basename(f).lower(), ()))
    return sorted(u for u in out if os.path.exists(os.path.join(WT, u))), files


def prep_hist(c, us):
    """head = the tree's app/ at C, rev = at C's parent (whole app/ trees: no patching)."""
    base = os.path.join(OUT, c)
    if os.path.isdir(base):
        shutil.rmtree(base)
    for side, rev in (('head', c), ('rev', c + '^')):
        root = os.path.join(base, side)
        os.makedirs(root)
        a = subprocess.run(['git', 'archive', rev, 'app'], cwd=WT, capture_output=True).stdout
        tarfile.open(fileobj=io.BytesIO(a)).extractall(root)
    ok = [u for u in us if os.path.exists(os.path.join(base, 'head', u)) and os.path.exists(os.path.join(base, 'rev', u))]
    return ok


def compile_side(c, side, us, host):
    import vc6
    import libdefs
    vc6.use_host(host)
    root = os.path.join(OUT, c, side)
    out = os.path.join(root, 'obj')
    hdirs = sorted({d for d, _, fs in os.walk(root) if any(f.lower().endswith(libdefs.HEADER_EXT) for f in fs)})
    tdirs = []
    incs = []
    for d in list(libdefs.tree_includes()):
        if not any(os.path.normcase(d) == os.path.normcase(o) for o in incs):
            incs.append(d)
    lib = libdefs.lib_of(os.path.join(WT, us[0]))
    app = libdefs.APP_LIBS[lib]
    sync = [d for d, _, _ in os.walk(root) if os.path.basename(d) != 'obj'] + libdefs.late_sync()
    sync += [d for d, _, _ in os.walk(libdefs.dest(lib))]
    flags = libdefs.flags_of(os.path.join(WT, us[0]))
    groups = collections.defaultdict(list)
    for u in us:
        groups[libdefs.flags_of(os.path.join(WT, u))].append(u)
    texts = []
    for fl, gu in groups.items():
        srcs = [os.path.join(root, u.replace('/', os.sep)) for u in gu]
        rc, text = vc6.compile_sources(srcs, incs, defines=app['defines'], out=out, flags=fl, extra_sync=sync,
                                       source_alias=(root, app['file_root']))
        texts.append(f'rc {rc} flags {fl}\n{text}')
    open(os.path.join(OUT, c, side + '.log'), 'w', encoding='utf-8').write('\n'.join(texts))


def fbytes(obj, f):
    name, sec, s, e = f
    info = obj.sections[sec]
    body = bytearray(obj.data[info['raw'] + s:info['raw'] + e])
    rel = []
    for va, si, typ in info['relocs']:
        if s <= va < e:
            for k in range(va - s, va - s + 4):
                if 0 <= k < len(body):
                    body[k] = 0
            rel.append((va - s, idx(obj).get(si, si)))
    return bytes(body), tuple(rel)


def idx(obj):
    if not hasattr(obj, '_idx'):
        obj._idx = {s['index']: s['name'] for s in obj.symbols}
    return obj._idx


def resid(path, sym, addr):
    import explain as X
    r, (L, R, *_rest) = X.explain(path, sym, f'0x{addr:X}')
    raw, _ = X.residue([x for _, x in L], [x for _, x in R])
    return r['residue'], raw


def symunion():
    """{symbol: set(addresses)} over every symbols.json version since 2026-11-28 and HEAD (thunks left out)."""
    revs = subprocess.run(['git', 'log', '--since=2026-11-28', '--format=%h', '--', 'docs/data/symbols.json'],
                          cwd=WT, capture_output=True, text=True).stdout.split() + ['HEAD']
    out = collections.defaultdict(set)
    for r in revs:
        t = subprocess.run(['git', 'show', f'{r}:docs/data/symbols.json'], cwd=WT, capture_output=True).stdout
        try:
            for e in json.loads(t):
                if e.get('kind') != 'thunk' and not e['symbol'].startswith('j_'):
                    out[e['symbol']].add(int(e['address'], 16))
        except ValueError:
            pass
    return out


def measure(c, union):
    """Rows (flag, unit, addr, name, parent_residue, parent_raw, commit_residue, commit_raw, note) for commit c."""
    import explain as X
    import trybatch as T
    from objmatch import CoffObject
    from clientimage import ClientImage
    img = ClientImage()
    known = {k: set(v) for k, v in union.items()}
    base = os.path.join(OUT, c)
    rows, extra = [], []
    for o in sorted(os.listdir(os.path.join(base, 'head', 'obj'))):
        hp, rp = os.path.join(base, 'head', 'obj', o), os.path.join(base, 'rev', 'obj', o)
        if not os.path.exists(rp):
            extra.append(f'{o}: no parent object')
            continue
        H, R = CoffObject(hp), CoffObject(rp)
        hb = sorted(fbytes(H, f) + (f[0],) for f in H.functions())
        rb = sorted(fbytes(R, f) + (f[0],) for f in R.functions())
        if hb == rb:
            continue
        hexact = {a for _, a in T.exact_set(hp, img)}
        rexact = {a for _, a in T.exact_set(rp, img)}
        rf = {f[0]: f for f in R.functions()}
        rlist = R.functions()
        for f in list(H.functions()) + list(R.functions()):
            m = re.search(r'Unknown_([0-9A-F]{6})@', f[0])
            if f[0] not in known and m:
                known[f[0]] = {int(m.group(1), 16)}
        hnames = {f[0] for f in H.functions()}
        orphans = collections.defaultdict(list)
        for x in rlist:
            if x[0] not in hnames and x[0] in known:
                orphans[x[0].split('@@')[0]].append(x)
        nameless = 0
        for f in H.functions():
            name = f[0]
            if name not in known and name not in rf and len(orphans.get(name.split('@@')[0], ())) == 1:
                x = orphans[name.split('@@')[0]][0]       # renamed between C^ and C: pair by the old name
                known[name] = set(known[x[0]])
                rf[name] = x
            if name not in known and H.own(f[1]):
                nameless += 1
                g0 = rf.get(name)
                if g0 is None or fbytes(H, f) != fbytes(R, g0):
                    extra.append(f'NAMELESS-DIFF {o} {name[:100]} {"unpaired" if g0 is None else "differs"}')
            for addr in sorted(known.get(name, ())):
                if addr in hexact:
                    continue
                g = rf.get(name)
                if g is not None and fbytes(H, f) == fbytes(R, g):
                    continue
                try:
                    hm, hraw = resid(hp, name, addr)
                except BaseException as e:
                    hm, hraw = f'err {e}', ''
                rname = g[0] if g is not None else None
                if rname is None:
                    cand = [x for x in rlist if addr in known.get(x[0], ())]
                    if len(cand) == 1:
                        rname = cand[0][0]
                        if fbytes(H, f) == fbytes(R, cand[0]):
                            continue
                try:
                    rm, rraw = resid(rp, rname, addr) if rname else ('unpaired', '')
                except BaseException as e:
                    rm, rraw = f'err {e}', ''
                rex = addr in rexact
                if isinstance(hm, int) and (rex or (isinstance(rm, int) and (rm, rraw) < (hm, hraw))):
                    flag = 'REGRESSION'
                elif isinstance(hm, int) and isinstance(rm, int) and rm > hm:
                    flag = 'better'
                else:
                    flag = 'same'
                nm = X.demangle(name) if hasattr(X, 'demangle') else name
                rows.append((flag, o, addr, nm, rm, rraw, hm, hraw, 'EXACT at parent' if rex else ''))
        if nameless:
            extra.append(f'NAMELESS {o}: {nameless} own functions with no symbols.json name')
        lost = rexact - hexact
        if lost:
            extra.append(f'LOSS {o}: exact only at the parent: ' + ', '.join(f'0x{a:06X}' for a in sorted(lost)))
    return rows, extra


def table(c, rows, extra):
    order = {'REGRESSION': 0, 'same': 1, 'better': 2}
    lines = [f'{"commit":10} {"flag":10} {"address":9} {"residue parent -> commit":26} {"raw parent -> commit":22} function']
    for r in sorted(rows, key=lambda r: (order[r[0]], r[2])):
        flag, o, addr, nm, rm, rraw, hm, hraw, note = r
        lines.append(f'{c[:9]:10} {flag:10} 0x{addr:06X}  {str(rm) + " -> " + str(hm):26} '
                     f'{str(rraw) + " -> " + str(hraw):22} {nm}{"  [" + note + "]" if note else ""}  ({o})')
    lines += [f'{c[:9]:10} {l}' for l in extra]
    return lines


def expand(args):
    out = []
    for a in args:
        if '..' in a:
            out += subprocess.run(['git', 'rev-list', '--reverse', a], cwd=WT, capture_output=True,
                                  text=True).stdout.split()
        else:
            out.append(subprocess.run(['git', 'rev-parse', a], cwd=WT, capture_output=True, text=True).stdout.strip())
    return [c for c in out if c]


def main():
    global ALLUNITS
    import argparse
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('commits', nargs='+', help='commits or A..B ranges')
    ap.add_argument('--all-units', action='store_true', help='every .cpp that (transitively) includes a changed header')
    ap.add_argument('--pool', type=int, default=1, metavar='K', help='VMs to lease (default 1; one is used)')
    ap.add_argument('--host', help='use this already leased VM (IP); none is leased or released')
    ap.add_argument('--only', help='comma list of unit file names to restrict to')
    ap.add_argument('--agent', default='sigaudit', help='lease agent name')
    a = ap.parse_args()
    ALLUNITS = a.all_units
    commits = expand(a.commits)
    only = set(a.only.split(',')) if a.only else None
    os.makedirs(LOGDIR, exist_ok=True)
    logp = os.path.join(LOGDIR, f'sigaudit_commit-{time.strftime("%Y%m%d-%H%M%S")}.log')
    logf = open(logp, 'w', encoding='utf-8')

    def out(s=''):
        print(s, flush=True)
        logf.write(s + '\n')
        logf.flush()

    plan = []
    for c in commits:
        us, files = units(c)
        if only:
            us = [u for u in us if os.path.basename(u) in only]
        us = prep_hist(c, us)
        out(f'{c[:9]}: {len(us)} units')
        if us:
            plan.append((c, us))
    if not plan:
        out('nothing to compile')
        return
    vms, host = [], a.host
    if host is None:
        import trybatch as T
        vms = T.lease(a.pool, a.agent, lambda s: None)
        if not vms:
            raise SystemExit('no VM leased')
        host = vms[0][1]
        out(f'leased {vms[0][0]} {host}')
    try:
        for c, us in plan:
            compile_side(c, 'head', us, host)
            compile_side(c, 'rev', us, host)
            out(f'{c[:9]}: compiled {len(us)} units')
    finally:
        if vms:
            import trybatch as T
            T.release([v[0] for v in vms], lambda s: None)
            out('released ' + ' '.join(v[0] for v in vms))
    union = symunion()
    allrows = []
    for c, us in plan:
        if not os.path.isdir(os.path.join(OUT, c, 'head', 'obj')):
            out(f'{c[:9]}: no objects (see {os.path.join(OUT, c, "head.log")})')
            continue
        rows, extra = measure(c, union)
        t = table(c, rows, extra)
        open(os.path.join(OUT, c, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(t) + '\n')
        allrows += [(r, c) for r in rows]
    # one table, regressions first across all commits
    order = {'REGRESSION': 0, 'same': 1, 'better': 2}
    out()
    out(f'{"commit":10} {"flag":10} {"address":9} {"residue parent -> commit":26} {"raw parent -> commit":22} function')
    for r, c in sorted(allrows, key=lambda x: (order[x[0][0]], commits.index(x[1]), x[0][2])):
        flag, o, addr, nm, rm, rraw, hm, hraw, note = r
        out(f'{c[:9]:10} {flag:10} 0x{addr:06X}  {str(rm) + " -> " + str(hm):26} {str(rraw) + " -> " + str(hraw):22} '
            f'{nm}{"  [" + note + "]" if note else ""}  ({o})')
    for c, _ in plan:
        p = os.path.join(OUT, c, 'report.txt')
        if os.path.exists(p):
            for l in open(p, encoding='utf-8'):
                if ' NAMELESS' in l or ' LOSS' in l or 'no parent' in l:
                    out(l.rstrip())
    n = collections.Counter(r[0][0] for r in allrows)
    out(f'summary {dict(n)} log {logp}')


if __name__ == '__main__':
    main()
