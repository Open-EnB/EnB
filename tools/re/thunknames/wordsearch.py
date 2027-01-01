"""Class names by words: every 1..D word name of a vocabulary, with the usual endings, against the bounty board's tests.

    python tools/re/thunknames/wordsearch.py NAME... [--vocab N] [--depth D] [--k K] [--words A,B] [--owners] [--jobs 12]
    python tools/re/thunknames/wordsearch.py --control ClientLegoInterface     a confirmed name, hidden: it must be found
    python tools/re/thunknames/wordsearch.py NAME --shift 5000                 the null: shifted windows must find nothing

wordsearch.c (clang) keeps the names that hit at least K of the first 16 groups; bounty.score judges them (chance x tried).
About 1e10 names in 3 to 5 minutes on 12 processes. Made in run 2027-01-01, where 22 classes were proven; the best words
come from a confirmed sibling's name (--words). Needs clang, on the PATH or in LLVM's own folder. Work in .work/wordsearch/."""
import argparse
import collections
import os
import re
import shutil
import subprocess
import sys
import time
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
os.chdir(ROOT)
sys.path[:0] = ['tools/re', 'tools/re/thunknames']
import bounty, linklayout

ap = argparse.ArgumentParser()
ap.add_argument('names', nargs='*')
ap.add_argument('--vocab', type=int, default=1500)
ap.add_argument('--depth', type=int, default=2)
ap.add_argument('--k', type=int, default=3)
ap.add_argument('--words', default='')
ap.add_argument('--control')
ap.add_argument('--shift', type=int, default=0)
ap.add_argument('--owners', action='store_true')
ap.add_argument('--jobs', type=int, default=12)
ap.add_argument('--only-words', action='store_true')
a = ap.parse_args()
d = bounty.load()
W = '.work/wordsearch'
EXE = os.path.join(ROOT, '.work', 'wordsearch', 'wordsearch.exe')
SRC = os.path.join(HERE, 'wordsearch.c')
os.makedirs(W, exist_ok=True)
if not os.path.exists(EXE) or os.path.getmtime(EXE) < os.path.getmtime(SRC):
    cc = shutil.which('clang') or r'C:\Program Files\LLVM\bin\clang.exe'
    subprocess.run([cc, '-O3', '-o', EXE, SRC], check=True)
WORD = re.compile(r'[A-Z]+(?![a-z])|[A-Z][a-z]+|[a-z]+|\d+')
ENDS = ['', 'Class', 'Struct', 'Interface', 'InterfaceClass', 'Info', 'InfoClass', 'Data', 'DataClass', 'DataStruct',
        'InfoStruct', 'Type', 'Enum', 'Manager', 'ManagerClass', 'Node', 'Entry', 'Record', 'Item', 'ItemClass',
        'Gadget', 'GadgetClass', 'DynamicWindow', 'Object', 'List', 'ListClass', 'Element', 'Obj', 'System', 'Mgr', 'Base', 'BaseClass']


def vocab():
    path = W + '/vocab.txt'
    if not os.path.exists(path):
        c = collections.Counter()
        for x in d['owners']:
            for w in WORD.findall(x):
                c[w.capitalize() if w.islower() else w] += 20
        raw = open(os.path.join(W, 'strings.txt'), encoding='latin1').read() if os.path.exists(W + '/strings.txt') else ''
        r = subprocess.run(['git', 'grep', '-hoE', r'\b[A-Za-z_]{4,}\b', '--', 'app'], capture_output=True, text=True,
                           encoding='latin1')
        for x in r.stdout.split():
            for w in WORD.findall(x):
                if 2 < len(w) < 16:
                    c[w.capitalize() if w.islower() else w] += 0.02
        for w in WORD.findall(raw):
            if 2 < len(w) < 16:
                c[w.capitalize() if w.islower() else w] += 0.1
        open(path, 'w').write('\n'.join(w for w, _ in c.most_common() if w not in ('Class', 'Struct', 'Unknown')))
    return open(path).read().split()


def control_tests(name):
    """Tests for a confirmed class, its name hidden."""
    import gapguess, statesearch as ss
    st = gapguess.State()
    tests, gid = [], {}
    mine = [i for i in st.ai if '{}' in ss.forms(st.names[i], name)[0]]
    gone = set(mine)
    keep = [k for k, i in enumerate(st.ai) if i not in gone]
    st.anchors = [st.anchors[k] for k in keep]
    st.ai = [st.ai[k] for k in keep]
    st.onset = set(st.ai)
    for i in mine:
        n = st.names[i]
        fs = ss.forms(n, name)
        if '{}' not in fs[0]:
            continue
        w = st.window(i)
        if not w:
            continue
        g = gid.setdefault(fs[0].split('{}')[0], len(gid))
        tests.append({'t': fs, 'w': [w[2], w[3]], 'p': gapguess.prob(w[2], w[3]), 'g': g, 's': 1, 'a': str(i)})
    return {'name': 'control_' + name, 'slots': len(tests), 'groups': len(gid), 'tests': tests}


rows = [control_tests(a.control)] if a.control else [next(r for r in d['names'] if r['name'] == n) for n in a.names]
extra = [w for w in a.words.split(',') if w]
for r in rows:
    if a.shift:
        for t in r['tests']:
            t['w'] = [t['w'][0] + a.shift, t['w'][1] + a.shift]
    use = {}
    for t in sorted(r['tests'], key=lambda t: (not t['s'], len(t['t'][0].split('{}')), len(t['t'][0]))):
        use.setdefault(t['g'], t)
    use = list(use.values())[:16]
    words = [w for w in WORD.findall(r['name']) if w not in ('Class', 'Struct', 'Unknown')] if not a.control else []
    words = list(dict.fromkeys(extra + words + ([] if a.only_words else vocab()[:a.vocab])))
    ends = ENDS
    if a.owners:
        ends = [e + '@' + o for e in ('', 'Class', 'Struct', 'Info', 'Data') for o in d['owners']]
    tag = re.sub(r'\W', '', r['name'])
    with open(f'{W}/{tag}.job', 'w') as f:
        f.write(f'{linklayout.LHASH_PRIME} {d["maxp"]} {d["split"]} {len(use)}\n')
        for t in use:
            parts = t['t'][0].split('{}')
            f.write(f'{t["w"][0]} {t["w"][1]} {len(parts)} ' + '\t'.join(parts) + '\n')
    open(f'{W}/{tag}.words', 'w').write('\n'.join(words) + '\n')
    open(f'{W}/{tag}.ends', 'w').write('\n'.join(e or '-' for e in ends) + '\n')
    tried = sum(len(words) ** k for k in range(1, a.depth + 1)) * len(ends)
    t0 = time.time()
    procs = []
    for p in range(a.jobs):
        out = open(f'{W}/{tag}.{p}.out', 'w')
        procs.append((subprocess.Popen([EXE, f'{W}/{tag}.job', f'{W}/{tag}.words',
                                        f'{W}/{tag}.ends', str(a.depth), str(min(a.k, len(use))), str(p), str(a.jobs)],
                                       stdout=out), out))
    for p, out in procs:
        p.wait()
        out.close()
        assert p.returncode == 0, p.returncode
    surv = set()
    for p in range(a.jobs):
        surv |= set(open(f'{W}/{tag}.{p}.out').read().split())
    b = bounty.bucket_fn(d)
    res = []
    for g in surv:
        h, s, gr, c = bounty.score(r['tests'], g, b)
        if c * tried < 1:
            res.append((c * tried, g, h, gr, c))
    res.sort()
    print(f'{r["name"]}: {len(words)} words depth {a.depth}, {tried:.1e} tried, {len(surv)} survivors, '
          f'{time.time() - t0:.0f}s', flush=True)
    for v, g, h, gr, c in res[:6]:
        print(f'   {g}: {h}/{r["slots"]} slots {gr}/{r["groups"]} groups chance {c:.1e} x tried = {v:.1e}')
