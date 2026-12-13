r"""The call-count build: how often the client's not-exact functions run (a debug build, never for matching).

    python tools/vc6/callcount.py targets                 the not-exact functions (progress.py's NOT EXACT entries
                                                          and pad-held functions not exact today) and the files to
                                                          count: .work/callcount/targets.tsv, files.txt
    python tools/vc6/callcount.py build --pool K [--out DIR] [--listings]
                                                          a fresh build into DIR (default build/callcount; removed
                                                          first, so nothing stale is linked): mss32.lib,
                                                          authlogin.lib, every library (files.txt's files with /Gh),
                                                          the client with tools/vc6/callcount/penter.cpp
    python tools/vc6/callcount.py report DIR... [--exe-dir D] [--all]
                                                          sum every callcount-<pid>.tsv under DIR... and name them
                                                          with D's client.map: the targets' counts, then (--all)
                                                          every counted function

How it counts: VC6's /Gh makes each function of a listed file call _penter before its prologue; penter.cpp counts
the return address (start + 5) in a lock-free table and writes callcount-<pid>.tsv beside the exe every second.
Only out-of-line copies are counted: a call VC6 inlines into its caller is not a call. A header's function is
counted through the files that include the header (its out-of-line copy comes from one of them; the link keeps
one COMDAT copy, so every includer is listed).
Run the build with e2e.py run --exe DIR/programs/client/client.exe --keep (the counts are in the instance folder).
"""
import argparse
import collections
import csv
import glob
import json
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
WORK = os.path.join(REPO, '.work', 'callcount')
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(REPO, 'tools'))
sys.path.insert(0, os.path.join(REPO, 'tools', 're'))
sys.path.insert(0, os.path.join(REPO, 'tools', 'harness'))

SIG = re.compile(r'^[A-Za-z_~][^;{}=]*\(')
NOT_SIG = re.compile(r'^(typedef|extern|return|if|for|while|switch|else|#|using|class|struct|enum|template)\b')
INCLUDE = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]')


# ------------------------------------------------------------------------------------------------ targets

def not_exact():
    """[(address, source path, state)]: progress.py's located NOT EXACT functions (per file) and the pad-held
    functions not exact today, as the progress card counts them."""
    import progress
    src = progress.Src()
    tab = progress.Tables(src)
    sets = progress.Sets(src)
    by_path = collections.OrderedDict()
    for e in sets.notexact:
        by_path.setdefault(e[0], []).append(e)
    rows = {}
    for path, entries in by_path.items():
        sets.notexact = entries
        found, _ = progress.locate_notexact(tab, sets)
        for a in found:
            rows.setdefault(a, (path, 'NOT EXACT'))
    for e in (src.json(progress.DATA + '/pad-held.json', {}) or {}).get('pairs', []):
        a = progress.hexint(e['address'])
        if a in sets.padheld and a not in rows:
            cand = [p for p in src.ls('app/') if p.lower().endswith('/%s.cpp' % e['file'].lower())]
            rows[a] = (cand[0] if len(cand) == 1 else e['file'], 'pad-held')
    return [(a, p, k) for a, (p, k) in sorted(rows.items())]


def is_sig(x):
    return bool(SIG.match(x)) and not NOT_SIG.match(x) and not x.rstrip().endswith(';')


def locate(addr, path):
    """(line, signature) of the function a column-0 comment names by address (`// @0xADDR`, `// 0xADDR`, a
    `NOT EXACT ... 0xADDR` marker), or a signature line carrying the address; (None, '')."""
    t = open(os.path.join(REPO, path), encoding='utf-8', errors='replace').read().split('\n')
    a = '%06X' % addr
    pats = [re.compile(r'^//\s*@0x(00)?%s\b' % a, re.I), re.compile(r'^//\s*0x(00)?%s\b' % a, re.I),
            re.compile(r'^//.*NOT EXACT\b[^0-9]{0,12}0x%s\b' % a, re.I)]
    for pat in pats:
        for i, x in enumerate(t):
            if pat.match(x):
                j = i + 1
                while j < len(t) and (t[j].startswith('//') or not t[j].strip() or t[j].startswith('template')):
                    j += 1
                if j < len(t) and is_sig(t[j]):
                    return j + 1, t[j].strip()
    for i, x in enumerate(t):
        if is_sig(x) and re.search(r'//.*0x(00)?%s\b' % a, x, re.I):
            return i + 1, x.strip()
    return None, ''


def sig_name(sig):
    """`Class::Name` (or `Name`) of a signature line."""
    m = re.search(r'([A-Za-z_~][\w:<>, ~]*?)\s*\(', sig)
    if not m:
        return ''
    return m.group(1).split()[-1] if ' ' in m.group(1) and '::' not in m.group(1).split()[-1] else \
        re.sub(r'^.*\s(?=\S*::)', '', m.group(1)).strip()


def includers(header, sources):
    """The .cpp files of `sources` that include `header` (by file name), directly or through other headers."""
    want = {os.path.basename(header).lower()}
    heads = [p for p in sources if p.lower().endswith('.h')]
    cpps = [p for p in sources if p.lower().endswith(('.cpp', '.c'))]
    incs = {}
    for p in heads + cpps:
        try:
            incs[p] = {os.path.basename(m.group(1)).lower() for m in
                       (INCLUDE.match(l) for l in open(os.path.join(REPO, p), encoding='utf-8', errors='replace'))
                       if m}
        except OSError:
            incs[p] = set()
    grew = True
    while grew:
        grew = False
        for h in heads:
            b = os.path.basename(h).lower()
            if b not in want and incs[h] & want:
                want.add(b)
                grew = True
    return sorted(p for p in cpps if incs[p] & want)


def cmd_targets(a):
    os.makedirs(WORK, exist_ok=True)
    latest = {}
    for r in csv.DictReader(open(os.path.join(REPO, 'docs/data/attempts.csv'), encoding='utf-8')):
        if r['address'].startswith('0x'):
            latest[int(r['address'], 16)] = r['symbol']
    names = {}
    for s in json.load(open(os.path.join(REPO, 'docs/data/symbols.json'))):
        if s.get('kind') == 'function':
            names.setdefault(int(s['address'], 16), s['name'])
    tracked = subprocess.run(['git', 'ls-files', '--', 'app', 'libs', 'ww3d2', 'wwlib', 'wwshade', 'wwmath',
                              'wwaudio', 'wwsaveload', 'wwdebug', 'binkmovie'], cwd=REPO, stdout=subprocess.PIPE,
                             text=True).stdout.split()
    files = set()
    rows = []
    for addr, path, state in not_exact():
        line, sig = locate(addr, path)
        if path.lower().endswith('.h'):
            files |= set(includers(path, tracked))
        else:
            files.add(path)
        rows.append((addr, path, state, line or '', sig_name(sig) if sig else '', latest.get(addr, ''),
                     names.get(addr, '')))
    with open(os.path.join(WORK, 'targets.tsv'), 'w', newline='') as f:
        f.write('address\tfile\tstate\tline\tsource_name\tattempts_name\tsymbols_name\n')
        for r in rows:
            f.write('0x%06X\t%s\t%s\t%s\t%s\t%s\t%s\n' % r)
    with open(os.path.join(WORK, 'files.txt'), 'w', newline='') as f:
        f.write('# compiled with /Gh in the call-count build (callcount.py targets)\n')
        f.write(''.join(p + '\n' for p in sorted(files)))
    print('%d targets in %d files; %d files counted (headers through their includers): %s' % (
        len(rows), len({r[1] for r in rows}), len(files), WORK))


# ------------------------------------------------------------------------------------------------ build

def run(cmd, log, env):
    print('$ ' + ' '.join(cmd[1:]), flush=True)
    with open(log, 'a') as f:
        p = subprocess.run(cmd, cwd=REPO, env=env, stdout=f, stderr=subprocess.STDOUT)
    if p.returncode:
        raise SystemExit('failed (exit %d): %s; see %s' % (p.returncode, ' '.join(cmd[1:]), log))


def cmd_build(a):
    files = os.path.join(WORK, 'files.txt')
    if not os.path.exists(files):
        raise SystemExit('run `callcount.py targets` first')
    out = os.path.abspath(a.out)
    if os.path.isdir(out):
        if not os.path.abspath(out).lower().startswith(os.path.join(REPO, 'build').lower() + os.sep):
            raise SystemExit('--out must lie under build/ (it is removed first)')
        shutil.rmtree(out)
    os.makedirs(out)
    log = os.path.join(out, 'callcount-build.log')
    env = dict(os.environ, ENB_CALLCOUNT=files)
    py = sys.executable
    import vc6lock
    with vc6lock.pool_lease(a.pool):
        env['ENB_VC6_HOSTS'] = os.environ['ENB_VC6_HOSTS']
        run([py, os.path.join(HERE, 'mkmss32.py'), 'lib', '--out', out], log, env)
        run([py, os.path.join(HERE, 'mkauthlogin.py'), '--out', out], log, env)
        run([py, os.path.join(HERE, 'mkbinkw32.py'), 'lib', '--out', out], log, env)
        run([py, os.path.join(HERE, 'build.py'), '--out', out, '--report', os.path.join(out, 'unresolved.txt')]
            + (['--listings'] if a.listings else []), log, env)
        run([py, os.path.join(HERE, 'build.py'), 'link', '--program', 'client', '--out', out], log, env)
    exe =os.path.join(out, 'programs', 'client', 'client.exe')
    print('built %s (%d bytes); log %s' % (exe, os.path.getsize(exe), log))


# ------------------------------------------------------------------------------------------------ report

def norm(n):
    n = re.sub(r'\b(class|struct|enum|union) ', '', n)
    return n.replace(' ', '')


def cmd_report(a):
    import symbolize
    exe_dir = a.exe_dir or os.path.join(REPO, 'build', 'callcount', 'programs', 'client')
    syms = symbolize.load(os.path.join(exe_dir, 'client.map'))
    at = {}
    for va, name, obj, f in syms:
        at.setdefault(va, (name, obj))
    counts = collections.Counter()
    dumps = []
    for d in a.dirs:
        dumps += glob.glob(os.path.join(d, '**', 'callcount-*.tsv'), recursive=True)
    full = 0
    for p in sorted(set(dumps)):
        for line in open(p):
            if line.startswith('#'):
                m = re.search(r'full (\d+)', line)
                full += int(m.group(1)) if m else 0
                continue
            k, n = line.split()
            counts[int(k, 16) - 5] += int(n)
    by_func = {}
    unknown = 0
    for start, n in counts.items():
        if start in at:
            by_func[start] = n
        else:
            unknown += n
    # our functions by name (undecorated, name only), object stem
    ours = collections.defaultdict(list)
    for va, (name, obj) in at.items():
        ours[norm(symbolize.undecorate(name))].append((va, name, obj))
    targets = list(csv.DictReader(open(os.path.join(WORK, 'targets.tsv')), delimiter='\t'))
    counted_files = {l.strip().lower() for l in open(os.path.join(WORK, 'files.txt')) if l.strip() and l[0] != '#'}
    stems = {os.path.splitext(os.path.basename(p))[0] for p in counted_files}
    overrides = {}
    ov = os.path.join(WORK, 'overrides.tsv')       # address <TAB> decorated name, for names the sources do not settle
    if os.path.exists(ov):
        for l in open(ov):
            if l.strip() and not l.startswith('#'):
                k, v = l.rstrip('\n').split('\t')[:2]
                overrides[int(k, 16)] = v
    # functions the objects define (build.py's dumpbin symbols.txt per library), and the objects the link pulled in:
    # a target defined but absent from the map was left out of the link (unreferenced), so it cannot be called
    defined = collections.defaultdict(set)
    out_dir = os.path.dirname(os.path.dirname(exe_dir))
    for p in glob.glob(os.path.join(out_dir, '*', 'symbols.txt')):
        lib, obj = os.path.basename(os.path.dirname(p)), None
        for l in open(p, encoding='latin1'):
            if l.startswith('Dump of file'):
                obj = os.path.basename(l.split()[-1])
                continue
            m = re.match(r'^\w+ \w+ SECT\w+\s+notype \(\)\s+External\s+\|\s+(\S+)', l)
            if m:
                defined[norm(symbolize.undecorate(m.group(1)))].add('%s:%s' % (lib, obj))
    linked_stems = {obj.split(':')[-1].rsplit('.', 1)[0].lower() for _, (_, obj) in at.items()}
    rows = []
    for t in targets:
        addr = int(t['address'], 16)
        stem = os.path.splitext(os.path.basename(t['file']))[0].lower()
        hits = []
        if addr in overrides:
            hits = [(va, name, obj) for va, (name, obj) in at.items() if name == overrides[addr]]
        for key in (t['source_name'], t['attempts_name'], t['symbols_name']):
            if hits or not key:
                continue
            cand = ours.get(norm(key), [])
            local = [h for h in cand if h[2].split(':')[-1].rsplit('.', 1)[0].lower() == stem]
            inc = [h for h in cand if h[2].split(':')[-1].rsplit('.', 1)[0].lower() in stems]
            hits = local or inc or ([] if t['file'].endswith('.h') else [])
            if t['file'].endswith('.h') and not hits:
                hits = cand
        if len(hits) == 1:
            va, name, obj = hits[0]
            n = by_func.get(va, 0)
            rows.append((addr, t, symbolize.undecorate(name), obj, n, ''))
        elif hits:
            rows.append((addr, t, symbolize.undecorate(hits[0][1]), ' '.join(h[2] for h in hits),
                         sum(by_func.get(h[0], 0) for h in hits), 'ambiguous: %d copies summed' % len(hits)))
        else:
            keys = [k for k in (t['source_name'], t['attempts_name'], t['symbols_name']) if k]
            objs = sorted(set().union(*[defined.get(norm(k), set()) for k in keys])) if keys else []
            unlinked = objs or stem not in linked_stems
            rows.append((addr, t, keys[0] if keys else '?', ' '.join(objs), 0 if unlinked else None,
                         'not linked: nothing in our client references it (0 calls possible)' if unlinked
                         else 'not found in the map'))
    out = a.out or os.path.join(WORK, 'report.md')
    with open(out, 'w', newline='') as f:
        f.write('# Call counts of the not-exact functions\n\n%d dump files, %d calls counted in %d functions; '
                '%d calls at addresses the map does not start a function at; table full: %d calls.\n\n' % (
                    len(set(dumps)), sum(counts.values()), len(counts), unknown, full))
        f.write('| Client address | File | Size | State | Function (our build) | Calls | Note |\n|---|---|---:|---|---|---:|---|\n')
        sizes = {}
        lst = os.path.join(REPO, '.work', 'log', 'not-exact-list.md')
        if os.path.exists(lst):
            for l in open(lst):
                if l.startswith('| 0x'):
                    c = [x.strip() for x in l.split('|')]
                    sizes[int(c[1], 16)] = c[3]
        for addr, t, name, obj, n, note in sorted(rows, key=lambda r: (-(r[4] or -1), r[0])):
            f.write('| 0x%06X | %s | %s | %s | %s | %s | %s |\n' % (
                addr, t['file'], sizes.get(addr, ''), t['state'], name.replace('|', '\\|'),
                '' if n is None else '{:,}'.format(n), note))
        if a.all:
            f.write('\n## Every counted function\n\n| Our address | Function | Object | Calls |\n|---|---|---|---:|\n')
            for va, n in sorted(by_func.items(), key=lambda x: -x[1]):
                name, obj = at[va]
                f.write('| 0x%08X | %s | %s | {:,} |\n'.format(n) % (va, symbolize.undecorate(name).replace('|', '\\|'), obj))
    print('%d targets: %d linked, %d not linked, %d not found; %d called at least once; %s' % (
        len(rows), sum(1 for r in rows if not r[5].startswith('not ')), sum(1 for r in rows if r[5].startswith('not linked')),
        sum(1 for r in rows if r[5] == 'not found in the map'), sum(1 for r in rows if r[4]), out))


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='command', required=True)
    sub.add_parser('targets')
    b = sub.add_parser('build')
    b.add_argument('--pool', type=int, default=2)
    b.add_argument('--out', default=os.path.join(REPO, 'build', 'callcount'))
    b.add_argument('--listings', action='store_true')
    r = sub.add_parser('report')
    r.add_argument('dirs', nargs='+')
    r.add_argument('--exe-dir')
    r.add_argument('--out')
    r.add_argument('--all', action='store_true')
    a = ap.parse_args()
    {'targets': cmd_targets, 'build': cmd_build, 'report': cmd_report}[a.command](a)


if __name__ == '__main__':
    main()
