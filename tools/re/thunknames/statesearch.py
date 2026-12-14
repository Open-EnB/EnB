"""Names by hash state (2026-12-13): the state a family's unknown name must reach, then a word search for it.

LINK's hash step h' = h + (h ^ (h >> 1)) + c * (2^18 + 1) inverts with 0..2 preimages a character, so every final
hash that lands in a slot's near part can be walked back through the slot's tail (the decorated text after the
unknown) to the state the unknown leaves. Slots that share the text before the unknown (a prefix group: one
template's destructors, one virtual's overrides, one function's overloads) share that state when their tails are
right: `states` finds it (KVTemplatePairClass's destructors 19 of 20; Value_To_String's overloads 36 of 40). No state
shared by more than chance means a tail is wrong, whatever the name (DeltaTemplate<T>::Read's 21 slots).
Then `meet` finds the names reaching the state (meet in the middle over a word list: 1..DF words forward, 0..1
backward; seconds for 10^11 names). One exact 32-bit state admits about one false name per 4e9 tried: accept a
name that passes a second group's state (two independent constraints), or a meaningful name from a short list
written before the test or from a blind round. A long shared tail merges start states into a class (hundreds to
thousands of states with the top count): the evidence is then log2(2^32 / class) bits, and a search over millions
of names finds aliases (workflow.md §3.6 (g)): accept only listed or blind-proposed names.

    python tools/re/thunknames/statesearch.py types [--min 3]                      unconfirmed type names, slot counts
    python tools/re/thunknames/statesearch.py type-run WORDS [--depth 2] [--only X,Y] [--max-slots 30]
                                     a type as the unknown over every slot spelling it, scored by prefix groups (a
                                     group counts once: hits inside one prefix are correlated, workflow.md 3.6 (j))
    python tools/re/thunknames/statesearch.py check X=Y [...]                      slots hit per prefix group
    python tools/re/thunknames/statesearch.py states X [--groups 'P1,P2'] [--max 20] [--min-group 4]
                                     each prefix group's top state class -> .work/names/statesearch/<X>_<group>.txt
    python tools/re/thunknames/statesearch.py method-job METHOD OLD NEW OUT.tsv [--max 20] [--free]
                                     a job: METHOD's off slots with class OLD renamed NEW ('-' keeps them)
    python tools/re/thunknames/statesearch.py job-states JOB.tsv OUT.txt [--kmin 4]  the top state class of a job
    python tools/re/thunknames/statesearch.py families [--min 6] [--max 20] [--out F.json]
                                     every (method, signature) family's state over the overrides (prefix ?)
    python tools/re/thunknames/statesearch.py meet PREFIX TARGETS.txt WORDS [--df 2] [--db 1] [--also P2 T2.txt]
    python tools/re/thunknames/statesearch.py test TARGETS.txt PREFIX NAME ...    which names reach the class

Our names are the build's (sigaudit.ours_by_address over build/<lib>/obj) where decorated, else the state's. The C
programs (statesearch_enum.c, statesearch_meet.c, statesearch_combo.c) build into .work/names/statesearch/ with cc
and pthreads (the Mac; combosearch.py's note on Windows). Memory: states holds ~8 bytes x 1.8M x forms per slot.
"""
import argparse
import collections
import json
import math
import os
import re
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..'))
import dname  # noqa: E402
import linklayout  # noqa: E402
import mangle  # noqa: E402
import paths  # noqa: E402
from gapguess import State, bk, prob  # noqa: E402

M32 = 0xFFFFFFFF
WORK = os.path.join(paths.WORK, 'statesearch')


def step(h, c):
    return (h + ((c << 18) & M32) + c + ((h >> 1) ^ h)) & M32


def st(h, s):
    """LINK's hash state after the text s from state h (linklayout.lhash before the modulus)."""
    for c in s.encode('latin1'):
        h = step(h, c - 0x100 if c >= 0x80 else c)
    return h


def finv(y):
    """Every h with h + (h ^ (h >> 1)) == y (mod 2^32): bit i of the sum is h[i+1] ^ carry[i]."""
    out = []
    for h0 in (0, 1):
        h, carry, hi = h0, 0, h0
        for i in range(31):
            hn = ((y >> i) & 1) ^ carry
            gi = hi ^ hn
            carry = (hi & gi) | (hi & carry) | (gi & carry)
            h |= hn << (i + 1)
            hi = hn
        if ((y >> 31) & 1) == carry and (h + (h ^ (h >> 1))) & M32 == y:
            out.append(h)
    return out


def program(name):
    os.makedirs(WORK, exist_ok=True)
    exe = os.path.join(WORK, name)
    src = os.path.join(HERE, name + '.c')
    if not os.path.exists(exe) or os.path.getmtime(exe) < os.path.getmtime(src):
        subprocess.run(['cc', '-O3', '-o', exe, src, '-lpthread', '-lm'], check=True)
    return exe


def current_names(st_):
    """{slot index: our decorated name} for the off slots with a window: the build's objects, else the state."""
    import sigaudit
    ours = sigaudit.ours_by_address(os.path.join(paths.REPO, 'build'), False)
    cur = {}
    for i in range(st_.n - 7):
        if i in st_.onset or not st_.window(i):
            continue
        o = ours.get(st_.table[i][1])
        n = o[0] if o and o[0].startswith('?') else st_.names[i]
        if n:
            cur[i] = n
    return cur


def idents(name):
    """The identifiers a decorated name spells (scopes, template names, class / enum types), not the method name."""
    d = dname.parse(name)
    out = set()

    def walk(t):
        if isinstance(t, str):
            out.add(t)
        elif isinstance(t, tuple):
            if t and t[0] == 'tpl':
                out.add(t[1])
                for x in t[2]:
                    walk(x)
            elif t and t[0] in ('num', 'raw', 'prim'):
                return
            else:
                for x in t:
                    if isinstance(x, (tuple, str)) and x not in ('cls', 'enum', 'ptr', 'val', 'fptr', 'mptr', 'fn'):
                        walk(x)
        elif isinstance(t, dict):
            for k in ('scope', 'ret', 'args'):
                if t.get(k) is not None:
                    walk(t[k])
    if d:
        walk(d)
    return {x for x in out if re.fullmatch(r'[A-Za-z_]\w*', x) and len(x) > 2}


def spell(x):
    """Every spelled-out occurrence of type x (mangle's rule), enums (W4x@) included."""
    return re.compile(mangle.NAME_START + re.escape(x) + '@|(?<=W4)' + re.escape(x) + '@')


def types(st_, cur, mn):
    conf = set()
    for i in st_.ai:
        conf |= idents(st_.names[i])
    by = collections.defaultdict(list)
    for i, n in cur.items():
        for x in idents(n) - conf:
            if x != 'std':
                by[x].append(i)
    return {x: v for x, v in by.items() if len(v) >= mn}


def forms(name, x):
    """The name with x as {}; also with x's class / struct code swapped."""
    t = spell(x).sub('\x01@', name)
    out = [t]
    sw = re.sub(r'(?<=[A-Z0-9@?$])V\x01@', 'U\x02@', t)
    sw = re.sub(r'(?<=[A-Z0-9@?$])U\x01@', 'V\x01@', sw).replace('\x02', '\x01')
    if sw != t:
        out.append(sw)
    return [f.replace('\x01', '{}') for f in out]


def variants(n, k=8):
    """n with the function's access / virtual code and const varied (members only)."""
    d = dname.parse(n)
    out = [n]
    if not d or d.get('code') not in tuple('ABCDEIJKLMQRSTUV'):
        return out
    for code in 'UMEQIA':
        for cv in (['A', 'B'] if d.get('cv') else [d.get('cv')]):
            try:
                s = dname.enc(dict(d, code=code, cv=cv))
            except Exception:
                continue
            if dname.parse(s) and s not in out:
                out.append(s)
    return out[:k]


def suffixes(x):
    if x.endswith(('Enum', 'Type')):
        return ['Enum', 'Type', '', 'State', 'Flags', 'Flag', 'Status', 'BF', 'Mode', 'Kind']
    if x.endswith('Struct'):
        return ['Struct', '', 'Class', 'Data', 'Info', 'Type']
    if 'Packet' in x:
        return ['PacketClass', 'Packet']
    if 'Interface' in x:
        return ['Interface', 'InterfaceClass', 'Class']
    return ['Class', '', 'Struct', 'Type', 'Enum']


def enum_states(slots, kmin, threads=8):
    """slots: [(lo, hi, [tail, ...])] -> [(state hex, k, [slot index, ...])], most first."""
    job = [str(len(slots))]
    for lo, hi, tails in slots:
        job.append(f'{lo} {hi} {len(tails)}')
        job += tails
    out = subprocess.run([program('statesearch_enum'), str(linklayout.LHASH_PRIME), str(kmin), str(threads)],
                         input='\n'.join(job) + '\n', capture_output=True, encoding='latin-1').stdout.splitlines()
    rows = [(s, int(k), [int(q) for q in sl.split(',')]) for s, k, sl in (l.split('\t') for l in out)]
    return sorted(rows, key=lambda r: -r[1])


def kmin_for(n, pm, limit=0.01):
    return next((k for k in range(3, n + 1) if 2 ** 32 * math.comb(n, k) * pm ** k < limit), n + 1)


def write_class(rows, path):
    top = rows[0][1]
    sel = [s for s, k, _ in rows if k == top]
    os.makedirs(os.path.dirname(path) or '.', exist_ok=True)
    open(path, 'w').write(' '.join(sel) + '\n')
    return top, len(sel)


def cmd_types(a):
    st_ = State()
    for x, v in sorted(types(st_, current_names(st_), a.min).items(), key=lambda kv: -len(kv[1])):
        print(len(v), x)


def cmd_check(a):
    st_ = State()
    cur = current_names(st_)
    ty = types(st_, cur, 1)
    for arg in a.pairs:
        x, y = arg.split('=')
        c, tot = collections.Counter(), collections.Counter()
        for i in ty.get(x, []):
            fs = forms(cur[i], x)
            g = fs[0].split('{}')[0]
            tot[g] += 1
            w = st_.window(i)
            if any(w[2] <= bk(f.replace('{}', y)) <= w[3] for f in fs):
                c[g] += 1
        print(x, '->', y, sum(c.values()), '/', sum(tot.values()), {g: f'{c[g]}/{tot[g]}' for g in tot})


def cmd_type_run(a):
    st_ = State()
    cur = current_names(st_)
    ty = types(st_, cur, a.min)
    words = list(dict.fromkeys(w.strip() for w in open(a.words) if w.strip() and len(w.strip()) < 96))
    only = set(filter(None, a.only.split(',')))
    os.makedirs(WORK, exist_ok=True)
    wfile = os.path.join(WORK, f'words-{os.getpid()}.txt')
    for x, v in sorted(ty.items(), key=lambda kv: -len(kv[1])):
        if only and x not in only:
            continue
        own = [w for w in re.findall(r'[A-Z]+(?![a-z])|[A-Z][a-z]+|[a-z]+', x) if w not in ('Unknown', 'Class')]
        wl = list(dict.fromkeys(own + words))
        open(wfile, 'w').write('\n'.join(wl) + '\n')
        groups = collections.defaultdict(list)
        for i in v[:a.max_slots]:
            fs = forms(cur[i], x)
            groups[fs[0].split('{}', 1)[0]].append((st_.window(i), fs))
        gl = list(groups.values())
        lines, lgs, nf = [], [], 0
        for g, ss in enumerate(gl):
            q = 1.0
            for w, fs in ss:
                parts = [f.replace('{}', '\x01').split('\x01', 1) for f in fs]
                q *= max(0.0, 1 - prob(w[2], w[3]) * len(parts))
                lines.append(f'{w[2]} {w[3]} {len(parts)} {g}')
                for p in parts:
                    lines += p
                    nf += 1
            lgs.append(f'{math.log(max(1e-300, 1 - q))}')
        if nf > 1024:
            print(x, 'too many forms', nf)
            continue
        sx = suffixes(x)
        tries = len(sx) * sum(len(wl) ** k for k in range(1, a.depth + 1))
        limit = math.log(1e-1 / tries)
        G = len(gl)
        kmin = max(2, next((k for k in range(1, G + 1) if -7.4 * k + math.log(math.comb(G, k)) < limit + 1.5), G))
        t = time.time()
        out = subprocess.run([program('statesearch_combo'), str(linklayout.LHASH_PRIME), str(a.depth), str(kmin),
                              str(limit), wfile, str(a.threads)],
                             input='\n'.join([f'{sum(len(s) for s in gl)} {len(sx)} {G}'] + sx + lgs + lines) + '\n',
                             capture_output=True, encoding='latin-1').stdout
        hits = sorted((float(r.split('\t')[0]), *r.split('\t')[1:]) for r in set(out.split('\n')) if r)
        print(x, f'groups {G} tries {tries:.1e} kmin {kmin} {time.time() - t:.0f}s',
              [(f'{math.exp(e) * tries:.1g}', k, nm) for e, k, nm in hits[:4]], flush=True)
    if os.path.exists(wfile):
        os.unlink(wfile)


def cmd_states(a):
    st_ = State()
    cur = current_names(st_)
    ty = types(st_, cur, 1)
    groups = collections.defaultdict(list)
    for i in ty.get(a.x, []):
        fs = []
        for v in variants(cur[i]):
            fs += [f for f in forms(v, a.x) if f.count('{}') == 1]
        fs = list(dict.fromkeys(fs))[:12]
        if fs:
            groups[fs[0].split('{}')[0]].append((i, fs))
    want = set(filter(None, a.groups.split(',')))
    for pre, ss in groups.items():
        if (want and pre not in want) or len(ss) < a.min_group:
            continue
        ss = ss[:a.max]
        pm = sum(prob(*st_.window(i)[2:]) * len(fs) for i, fs in ss) / len(ss)
        k0 = kmin_for(len(ss), pm)
        if k0 > len(ss):
            continue
        rows = enum_states([(st_.window(i)[2], st_.window(i)[3], [f.split('{}', 1)[1] for f in fs]) for i, fs in ss],
                           k0, a.threads)
        if not rows:
            print(pre, len(ss), 'slots: no state')
            continue
        path = os.path.join(WORK, a.x + '_' + re.sub(r'\W', '_', pre) + '.txt')
        top, ncls = write_class(rows, path)
        print(f'{pre} slots {len(ss)} kmin {k0}: top {top}, class {ncls} states -> {path}', flush=True)


def cmd_method_job(a):
    st_ = State()
    cur = current_names(st_)
    rows = []
    for i, n in cur.items():
        if not n.startswith('?' + a.method + '@') or (a.old != '-' and not spell(a.old).search(n)):
            continue
        n2 = spell(a.old).sub(a.new + '@', n) if a.old != '-' else n
        vs = [n2] if a.free else variants(n2, 6)
        rows.append(f'0x{st_.table[i][0]:X}\t' + '\t'.join('?{}' + v[1 + len(a.method):] for v in vs))
    open(a.out, 'w').write('\n'.join(rows[:a.max]) + '\n')
    print(len(rows), 'slots')


def job_slots(st_, path):
    out = []
    for line in open(path):
        f = line.rstrip('\n').split('\t')
        if not f[0] or f[0].startswith('#'):
            continue
        w = st_.window(st_.index[int(f[0], 16)])
        if w:
            out.append((w[2], w[3], [t.split('{}', 1)[1] for t in f[1:] if t.count('{}') == 1]))
    return out


def cmd_job_states(a):
    st_ = State()
    rows = enum_states(job_slots(st_, a.job), a.kmin, a.threads)
    if not rows:
        print('no state')
        return
    top, ncls = write_class(rows, a.out)
    print(f'slots {len(job_slots(st_, a.job))} top {top} class {ncls} -> {a.out}')


def cmd_families(a):
    st_ = State()
    cur = current_names(st_)
    fam = collections.defaultdict(list)
    for i, n in cur.items():
        m = re.match(r'\?([A-Za-z_]\w*)@(?!@)', n)
        if m and not n.startswith('??') and '?$' not in n:
            fam[m.group(1) + ' ' + re.sub(r'^\?\w+@.*?@@', '', n)].append(i)
    res = {}
    for key, sl in sorted(fam.items(), key=lambda kv: -len(kv[1])):
        if len(sl) < a.min:
            continue
        mname = key.split(' ')[0]
        sl = sl[:a.max]
        slots = [(st_.window(i)[2], st_.window(i)[3], [v.split(mname, 1)[1] for v in variants(cur[i], 4)])
                 for i in sl]
        pm = sum(prob(lo, hi) * len(t) for lo, hi, t in slots) / len(sl)
        k0 = kmin_for(len(sl), pm, 0.05)
        if k0 > len(sl):
            continue
        rows = enum_states(slots, k0, a.threads)
        res[key] = [(s, k, [f'0x{st_.table[sl[q]][0]:X}' for q in qs]) for s, k, qs in rows[:40]]
        print(key, len(sl), 'slots:', [(s, k) for s, k, _ in rows[:4]], flush=True)
        json.dump(res, open(a.out, 'w'), indent=0)


def cmd_meet(a):
    env = dict(os.environ, THREADS=str(a.threads))
    out = subprocess.run([program('statesearch_meet'), a.prefix, str(a.df), str(a.db), a.words, a.targets],
                         capture_output=True, text=True, env=env).stdout.split()
    names = list(dict.fromkeys(out))
    if a.also:
        p2, t2 = a.also
        h2, T2 = st(0, p2), set(int(x, 16) for x in open(t2).read().split())
        names = [x for x in names if st(h2, x) in T2]
    for x in sorted(names, key=len):
        print(x)


def cmd_test(a):
    T = set(int(x, 16) for x in open(a.targets).read().split())
    h = st(0, a.prefix)
    for n in a.names:
        print(n, 'IN' if st(h, n) in T else '-')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('types'); p.add_argument('--min', type=int, default=3); p.set_defaults(f=cmd_types)
    p = sub.add_parser('check'); p.add_argument('pairs', nargs='+'); p.set_defaults(f=cmd_check)
    p = sub.add_parser('type-run'); p.add_argument('words'); p.add_argument('--depth', type=int, default=2)
    p.add_argument('--min', type=int, default=4); p.add_argument('--only', default='')
    p.add_argument('--max-slots', type=int, default=30); p.add_argument('--threads', type=int, default=12)
    p.set_defaults(f=cmd_type_run)
    p = sub.add_parser('states'); p.add_argument('x'); p.add_argument('--groups', default='')
    p.add_argument('--max', type=int, default=20); p.add_argument('--min-group', type=int, default=4)
    p.add_argument('--threads', type=int, default=8); p.set_defaults(f=cmd_states)
    p = sub.add_parser('method-job'); p.add_argument('method'); p.add_argument('old'); p.add_argument('new')
    p.add_argument('out'); p.add_argument('--max', type=int, default=20); p.add_argument('--free', action='store_true')
    p.set_defaults(f=cmd_method_job)
    p = sub.add_parser('job-states'); p.add_argument('job'); p.add_argument('out')
    p.add_argument('--kmin', type=int, default=4); p.add_argument('--threads', type=int, default=8)
    p.set_defaults(f=cmd_job_states)
    p = sub.add_parser('families'); p.add_argument('--min', type=int, default=6); p.add_argument('--max', type=int, default=20)
    p.add_argument('--out', default=os.path.join(WORK, 'families.json')); p.add_argument('--threads', type=int, default=8)
    p.set_defaults(f=cmd_families)
    p = sub.add_parser('meet'); p.add_argument('prefix'); p.add_argument('targets'); p.add_argument('words')
    p.add_argument('--df', type=int, default=2); p.add_argument('--db', type=int, default=1)
    p.add_argument('--also', nargs=2, metavar=('PREFIX2', 'TARGETS2')); p.add_argument('--threads', type=int, default=12)
    p.set_defaults(f=cmd_meet)
    p = sub.add_parser('test'); p.add_argument('targets'); p.add_argument('prefix'); p.add_argument('names', nargs='+')
    p.set_defaults(f=cmd_test)
    a = ap.parse_args()
    os.makedirs(WORK, exist_ok=True)
    a.f(a)


if __name__ == '__main__':
    main()
