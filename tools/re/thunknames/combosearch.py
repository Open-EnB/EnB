"""Class names by brute force (2026-12-08): word combinations against every slot of a class whose other fields are sure.

A class's destructor, its constructors and the methods whose name is already on the order in other classes (a packet's
Encode, Get_Data_Size, an interface's Activate ...) have one unknown left: the class name. With k such slots a wrong
name survives with about (7 / 16,384)^k, so 4 to 10 slots settle a search of 1e7 to 1e9 names. The words come from the
confirmed class names, then (a big vocabulary) client.exe's identifiers and the tree's. First run: 11 classes under
1e-6 (AnalyzeDismantleInterface 10 of 10, EquiptInterface 9 of 10 ...) and the control below 4 of 4.

    python tools/re/thunknames/combosearch.py control                      confirmed classes with their names hidden
    python tools/re/thunknames/combosearch.py run --depth 2 --vocab 6000   two-word names, every class with 3+ slots
    python tools/re/thunknames/combosearch.py run --depth 3 --vocab 571 --min-slots 5 [--only A,B] [--threads 8]
    python tools/re/thunknames/combosearch.py guesses LOG ... > G.tsv       the accepted ones for round_local.apply_guesses

`run` prints one line per class: slots, names tried, and its best names with the expected number of false ones (chance
x names tried). A destructor is tested public and protected, a constructor's LayerClass also as `LayerClass &`
(UIMeshBttnClass: 4 of 9 slots without these forms, 9 of 9 with them). Accept at <= 1e-4 (`guesses`' rule). A weaker hit that repeats the class's own word, or a pattern a
sibling shows (OptionIntClass -> OptionFloatClass), came from far fewer names: judge it with
`tryname.py --class Ours Candidate`. Our names are the build's (build/<lib>/obj, as sigaudit.py). Needs clang (or
gcc) and pthreads: the Mac; the program is built into .work/names/combo/.
"""
import argparse
import ast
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
sys.path.insert(0, os.path.join(HERE, '..', '..', 'vc6'))
import linklayout  # noqa: E402
import mangle  # noqa: E402
import paths  # noqa: E402
import sigaudit  # noqa: E402
from gapguess import CLIENT_EXE, State, bk, class_of, near_part, prob  # noqa: E402

WORD = re.compile(r'[A-Z]+(?![a-z])|[A-Z][a-z]+|[a-z]+|\d+')
METHOD = re.compile(r'\?(\w+)@(\w+)@@[A-Z](.*)')
BAN = {'Class', 'Unknown'}
ACCEPT = 1e-4


def open_classes(st):
    """[(class, [(slot, near lo, near hi, [forms])])] of the classes with at most one anchor, most slots first."""
    ours = sigaudit.ours_by_address(os.path.join(sigaudit.REPO, 'build'), False)
    known = collections.Counter(class_of(st.names[i]) for i in st.ai)
    on = collections.defaultdict(set)
    for i in st.ai:
        m = METHOD.match(st.names[i])
        if m:
            on[m.group(1), m.group(3)].add(m.group(2))
    out = collections.defaultdict(list)
    for i in range(st.n):
        if i in st.onset or not st.window(i):
            continue
        o = ours.get(st.table[i][1])
        n = o[0] if o and o[0].startswith('?') else st.names[i]
        c = class_of(n) if n else None
        if not c or not re.fullmatch(r'\w+', c) or c == 'std' or known[c] >= 2 or not mangle.contains(n, c):
            continue
        m = METHOD.match(n)
        if n.startswith(('??_G', '??_E')):
            forms = ['??_G' + n[4:], '??_E' + n[4:]]
        elif n.startswith(('??0', '??1')) or m and len(on[m.group(1), m.group(3)]) >= 2:
            forms = [n]
        else:
            continue
        forms += [x.replace('@@UAE', '@@MAE') for x in forms if x.startswith(('??1', '??_'))]
        if n.startswith('??0'):
            forms += [n.replace(k, 'AAVLayerClass@@') for k in ('ABVLayerClass@@', 'PAVLayerClass@@') if k in n]
        out[c].append((f'0x{st.table[i][0]:X}',) + st.window(i)[2:] + (forms,))
    return sorted(out.items(), key=lambda x: -len(x[1]))


def vocabularies(st, a_min=2):
    """(words of the confirmed class names, the same of the packets, the big list), most frequent first."""
    names = {c for c in (class_of(st.names[i]) for i in st.ai) if c and re.fullmatch(r'\w+', c)}
    cls = collections.Counter(w for c in names for w in set(WORD.findall(c)))
    pkt = collections.Counter(w for c in names if 'Packet' in c for w in set(WORD.findall(c)))
    big = collections.Counter()
    with open(CLIENT_EXE, 'rb') as f:
        ids = {m.group().decode() for m in re.finditer(rb'[A-Za-z_][A-Za-z0-9_]{3,40}', f.read())}
    src = subprocess.run(['git', 'grep', '-h', '-o', '-E', r'\b[A-Z][a-z]+[A-Za-z_]{2,40}\b', '--', 'app', 'libs'],
                         capture_output=True, encoding='latin-1', cwd=sigaudit.REPO).stdout.split()
    for t in {x for x in ids if re.search('[a-z]{2}', x)} | set(src):
        big.update({w[0].upper() + w[1:] for w in WORD.findall(t) if 2 <= len(w) <= 14})
    return ([[w for w, _ in c.most_common() if w not in BAN] for c in (cls, pkt)] +
            [[w for w, k in big.most_common() if k >= a_min and re.fullmatch('[A-Z][A-Za-z]+', w) and w not in BAN]])


def program():
    exe = os.path.join(paths.workdir('combo'), 'combosearch')
    src = os.path.join(HERE, 'combosearch.c')
    if not os.path.exists(exe) or os.path.getmtime(exe) < os.path.getmtime(src):
        subprocess.run(['cc', '-O3', '-o', exe, src, '-lpthread', '-lm'], check=True)
    return exe


def search(c, slots, a, voc):
    cls, pkt, big = voc
    packet, ui = 'Packet' in c, 'Interface' in c or c.startswith('UI')
    suffixes = (['PacketClass', 'Packet'] if packet else
                ['Interface', 'InterfaceClass', 'Class', 'GadgetClass', 'Gadget'] if ui else ['Class', '', 'Struct'])
    own = [w for w in WORD.findall(c) if w not in BAN and not w.isdigit()]
    words = list(dict.fromkeys(own + (pkt if packet else []) + cls + (big if a.vocab > len(cls) else [])))[:a.vocab]
    wfile = os.path.join(paths.workdir('combo'), f'words-{os.getpid()}.txt')
    with open(wfile, 'w') as f:
        f.write('\n'.join(words) + '\n')
    slots = slots[:10]
    n = len(slots)
    tries = len(suffixes) * sum(len(words) ** k for k in range(1, a.depth + 1))
    job = [f'{n} {len(suffixes)}'] + suffixes
    for _, lo, hi, forms in slots:
        parts = [mangle.rename(x, c, '\x01').split('\x01', 1) for x in forms]
        job.append(f'{lo} {hi} {math.log(prob(lo, hi) * len(parts))} {len(parts)}')
        for p in parts:
            job += p
    limit = math.log(1e-2 / tries)
    kmin = max(2, next((k for k in range(1, n + 1) if -7.4 * k + math.log(math.comb(n, k)) < limit + 1.5), n))
    t = time.time()
    out = subprocess.run([program(), str(linklayout.LHASH_PRIME), str(a.depth), str(kmin), str(limit), wfile,
                          str(a.threads)], input='\n'.join(job) + '\n', capture_output=True, encoding='latin-1').stdout
    hits = sorted((float(x.split('\t')[0]), *x.split('\t')[1:]) for x in set(out.split('\n')) if x)
    print(c, f'n {n} tries {tries:.1e} {time.time() - t:.0f}s',
          [(f'{math.exp(x) * tries:.1g}', k, name) for x, k, name in hits[:4]], flush=True)


def control(st, a, voc):
    """Six confirmed classes spread over the list, each slot's near part taken from its neighbours."""
    by = collections.defaultdict(list)
    for j in range(1, len(st.anchors) - 1):
        i, _ = st.anchors[j]
        c = class_of(st.names[i])
        if c and re.fullmatch(r'\w+', c) and c != 'std' and len(by[c]) < 8:
            by[c].append((f'0x{st.table[i][0]:X}',) + near_part(i, *st.anchors[j - 1], *st.anchors[j + 1]) +
                         ([st.names[i]],))
    full = sorted(c for c in by if len(by[c]) >= 6 and 2 <= len(WORD.findall(c)) <= a.depth + 1)
    for c in full[::max(1, len(full) // 6)][:6]:
        search(c, by[c], a, voc)


def guesses(st, logs):
    classes = dict(open_classes(st))
    print('slot\tname\ttier\tnote')
    for log in logs:
        for line in open(log):
            m = re.match(r'(\w+) n \d+ .*?s (\[.+\])$', line)
            hits = ast.literal_eval(m.group(2)) if m else []
            if not hits or float(hits[0][0]) > ACCEPT or m.group(1) not in classes:
                continue
            c, (false, k, new) = m.group(1), hits[0]
            for slot, lo, hi, forms in classes[c]:
                v = next((v for v in (mangle.rename(x, c, new) for x in forms) if lo <= bk(v) <= hi), None)
                if v:
                    print(f'{slot}\t{v}\tt2-class\t{c} -> {new}; combo {k}, expected false {false}')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=['run', 'control', 'guesses'])
    ap.add_argument('logs', nargs='*')
    ap.add_argument('--depth', type=int, default=2)
    ap.add_argument('--vocab', type=int, default=571)
    ap.add_argument('--min-slots', type=int, default=3)
    ap.add_argument('--only', default='')
    ap.add_argument('--threads', type=int, default=8)
    a = ap.parse_args()
    st = State()
    if a.cmd == 'guesses':
        return guesses(st, a.logs)
    voc = vocabularies(st, 1 if a.vocab > 6000 else 2)
    if a.cmd == 'control':
        return control(st, a, voc)
    only = set(filter(None, a.only.split(',')))
    for c, slots in open_classes(st):
        if len(slots) >= a.min_slots and (not only or c in only):
            search(c, slots, a, voc)


if __name__ == '__main__':
    main()
