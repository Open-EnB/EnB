"""The install-root length sweep (EV1, 2026-12-09): which length of VC6's root, as cl's environment spells it, gives
retail's function order inside each object.

c1xx orders some COMDAT functions of an object (the deleting destructors a template's vtables name, ...) by heap
addresses that move with the length of the root in INCLUDE (D311). Each length class gives one set of objects; this
tool builds the libraries under each length (vc6.py's experiment override ENB_VC6_EXP_ROOT_LEN, workstation mode),
lists the objects whose bytes differ between classes, and scores each class's function order in those objects
against the order of the same functions' retail addresses (docs/data/symbols.json).

    python tools/vc6/lensweep.py build    --lens 4,20,33 [--lib wwlib]... [--root DIR] [--vars INCLUDE,PATH]
    python tools/vc6/lensweep.py variants --lens 4-70     [--lib wwlib]... [--root DIR] [--vars ...]
    python tools/vc6/lensweep.py score    --lens 4,20,33  [--lib wwlib]... [--root DIR] [--vars ...] [--show N]
    python tools/vc6/lensweep.py link     --lens 0,4,33 --lib app [--root DIR] [--mix DIR]

Each class builds into ROOT/<VARS>_L<n>/<lib>/ (ROOT default C:\\EnBDevelopment\\_vc6\\lensweep, outside git);
`build` skips a class whose library already built clean and reruns a build that failed (cl's C1001 trap).
`variants` prints, per differing object, one character per class (the same character = the same bytes, COFF time
stamp aside) and the number of distinct variants. `score`: for every pair of functions whose relative order
differs between the classes (an object's layout order: its sections in table order, a non-COMDAT section's
functions by offset), the pair counts when both retail addresses lie inside the object's own span in retail (the
retail addresses of the functions only this object defines: its non-COMDAT externals, and COMDATs no other object
of the built libraries defines), so a shared COMDAT the linker took from another object does not count. Per object
and class: agree (every counted pair in retail's order), disagree (any not), undecided (no counted pair); then the
totals per class and the objects no class explains. `link --mix DIR`: each class's library swapped into a full
build DIR (every library, mss32, authlogin; length 0 = DIR's own), client-exact linked and imagediff --exact run
(imageloop.py --no-build), then the thunk table's same-bucket pairs (LINK's hash, linklayout.py) in retail's order or
reversed. Most of the variation is only the order of an object's undefined-symbol records (a vtable's references to
??_G / ??_E, ahead of their definitions), which reaches the image only through LINK's first-sight order; the rest
(adjustor thunks ??_E...@@W..., some ??_G) is the order of COMDAT sections, which `score` reads. Workstation mode only (ENB_VC6_LOCAL=1 is set for the builds).
"""
import argparse
import glob
import hashlib
import json
import os
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
DEFAULT_ROOT = r'C:\EnBDevelopment\_vc6\lensweep'
SCN_LNK_COMDAT = 0x1000
SCN_CNT_CODE = 0x20


def parse_lens(text):
    out = []
    for part in text.split(','):
        part = part.strip()
        if '-' in part:
            a, b = part.split('-', 1)
            out += list(range(int(a), int(b) + 1))
        elif part:
            out.append(int(part))
    return out


def class_dir(root, vars_, n):
    return os.path.join(root, f'{(vars_ or "ALL").replace(",", "+")}_L{n}')


def obj_hash(data):
    b = bytearray(data)
    b[4:8] = b'\0\0\0\0'
    return hashlib.sha1(b).hexdigest()


def coff(data):
    """(sections [(name, characteristics)], symbols [(name, value, section number 1-based, type, class)])."""
    nsec = struct.unpack_from('<H', data, 2)[0]
    symtab, nsym = struct.unpack_from('<II', data, 8)
    opt = struct.unpack_from('<H', data, 16)[0]
    strtab = symtab + nsym * 18

    def name_at(raw):
        if raw[:4] == b'\0\0\0\0':
            p = strtab + struct.unpack_from('<I', raw, 4)[0]
            return data[p:data.index(b'\0', p)].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')
    secs = []
    for i in range(nsec):
        off = 20 + opt + i * 40
        nm = data[off:off + 8].rstrip(b'\0').decode('latin1')
        if nm.startswith('/'):
            p = strtab + int(nm[1:])
            nm = data[p:data.index(b'\0', p)].decode('latin1')
        secs.append((nm, struct.unpack_from('<I', data, off + 36)[0]))
    syms = []
    i = 0
    while i < nsym:
        off = symtab + i * 18
        value, secno, typ, cls, naux = struct.unpack_from('<IhHBB', data, off + 8)
        syms.append((name_at(data[off:off + 8]), value, secno, typ, cls))
        i += 1 + naux
    return secs, syms


def layout(data):
    """The object's functions in the order the linker lays them out, [(name, comdat?)]: sections in table order,
    a COMDAT code section by its COMDAT symbol, a plain code section's external functions by offset."""
    secs, syms = coff(data)
    by_sec = {}
    for name, value, secno, typ, cls in syms:
        if secno > 0 and cls in (2, 3) and name != secs[secno - 1][0] and not name.startswith('$'):
            by_sec.setdefault(secno, []).append((value, name, cls, typ))
    out = []
    for idx, (sname, ch) in enumerate(secs, 1):
        if not ch & SCN_CNT_CODE:
            continue
        ent = sorted(by_sec.get(idx, []))
        if ch & SCN_LNK_COMDAT:
            ext = [e for e in ent if e[2] == 2] or ent
            if ext:
                out.append((ext[0][1], True))
        else:
            out += [(e[1], False) for e in ent if e[2] == 2 and e[3] & 0x20]
    return out


def objects(cdir, lib):
    return {os.path.basename(p).lower(): p for p in glob.glob(os.path.join(cdir, lib, 'obj', '*.obj'))}


def cmd_build(a, lens):
    env0 = {k: v for k, v in os.environ.items()}
    env0['ENB_VC6_LOCAL'] = '1'
    os.makedirs(os.path.join(REPO, '.work', 'log'), exist_ok=True)
    for n in lens:
        out = class_dir(a.root, a.vars, n)
        for lib in a.lib:
            done = os.path.join(out, lib, 'lensweep.ok')
            if os.path.exists(done):
                continue
            env = dict(env0, ENB_VC6_EXP_ROOT_LEN=str(n), ENB_VC6_EXP_ROOT_VARS=a.vars or '')
            log = os.path.join(REPO, '.work', 'log', f'lensweep-{lib}-{os.path.basename(out)}.log')
            for attempt in range(3):
                with open(log, 'w') as f:
                    rc = subprocess.run([sys.executable, os.path.join(HERE, 'build.py'), 'build', '--lib', lib,
                                         '--out', out, '--allow-dirty', '--no-unresolved'], env=env, cwd=REPO,
                                        stdout=f, stderr=subprocess.STDOUT).returncode
                text = open(log, encoding='latin1').read()
                ok = rc == 0 and ' 0 failed, 0 errors' in text
                if ok:
                    open(done, 'w').write('ok\n')
                    break
                print(f'L{n} {lib}: build failed (attempt {attempt + 1}), rerun: {log}', flush=True)
            print(f'L{n} {lib}: {"ok" if ok else "FAILED"}', flush=True)


def variants(a, lens):
    """{(lib, obj): [hash per class]} for the objects that differ between classes."""
    out = {}
    for lib in a.lib:
        per = [objects(class_dir(a.root, a.vars, n), lib) for n in lens]
        for name in sorted(set().union(*per)):
            hs = [obj_hash(open(p[name], 'rb').read()) if name in p else None for p in per]
            if len(set(hs)) > 1:
                out[(lib, name)] = hs
    return out


def code_string(hs):
    ids = {}
    return ''.join('-' if h is None else '0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ'[
        min(61, ids.setdefault(h, len(ids)))] for h in hs)


def cmd_variants(a, lens):
    v = variants(a, lens)
    print('lens: ' + ' '.join(str(n) for n in lens))
    for (lib, name), hs in v.items():
        print(f'{lib:8} {name:36} {len(set(hs))} {code_string(hs)}')
    per = {}
    for lib, _ in v:
        per[lib] = per.get(lib, 0) + 1
    print('sensitive objects: ' + ', '.join(f'{k} {c}' for k, c in sorted(per.items())) + f'; total {len(v)}')
    cls = {}
    for hs in v.values():
        cls.setdefault(code_string(hs), 0)
    # the length classes: lengths that give the same objects everywhere
    sig = {}
    for i, n in enumerate(lens):
        key = tuple(hs[i] for hs in v.values())
        sig.setdefault(key, []).append(n)
    print(f'length classes ({len(sig)}): ' + ' | '.join(','.join(map(str, ns)) for ns in sig.values()))


def retail_addresses(path):
    out = {}
    for e in json.load(open(path)):
        if e.get('kind') == 'function':
            out.setdefault(e['symbol'], set()).add(int(e['address'], 16))
    return out


SPAN_GAP = 0x8000      # a larger gap between an object's own functions in retail splits it (an update's guest)
SPAN_MARGIN = 0x1000   # COMDATs laid out before or after the object's own functions


def own_span(addrs):
    """The object's place in retail: the largest run of its own functions' addresses without a gap over SPAN_GAP
    (an incremental update put some functions far away, as guests in holes: their order is no evidence), widened
    by SPAN_MARGIN on each side. None without addresses."""
    if not addrs:
        return None
    runs, cur = [], [addrs[0]]
    for x in addrs[1:]:
        if x - cur[-1] > SPAN_GAP:
            runs.append(cur)
            cur = []
        cur.append(x)
    runs.append(cur)
    best = max(runs, key=len)
    return best[0] - SPAN_MARGIN, best[-1] + SPAN_MARGIN


def cmd_score(a, lens):
    v = variants(a, lens)
    retail = retail_addresses(a.retail)
    # COMDAT definers across the built libraries of the first class (the definitions do not depend on the class)
    c0 = class_dir(a.root, a.vars, lens[0])
    definers = {}
    lays0 = {}
    for lib in a.lib:
        for name, p in objects(c0, lib).items():
            lay = layout(open(p, 'rb').read())
            lays0[(lib, name)] = lay
            for fn, comdat in lay:
                definers.setdefault(fn, set()).add((lib, name))
    totals = [[0, 0, 0] for _ in lens]
    unexplained = []
    rows = []
    for (lib, name), hs in v.items():
        lays = [layout(open(objects(class_dir(a.root, a.vars, n), lib)[name], 'rb').read()) for n in lens]
        own = [fn for fn, comdat in lays0[(lib, name)] if (not comdat or definers.get(fn) == {(lib, name)})]
        own_addr = sorted(x for fn in own for x in retail.get(fn, ()) if len(retail.get(fn, ())) == 1)
        span = own_span(own_addr)
        pos = [{fn: i for i, (fn, _) in enumerate(lay)} for lay in lays]
        names = sorted(set(pos[0]).intersection(*pos[1:]))
        varying = set()
        for i, x in enumerate(names):
            for y in names[i + 1:]:
                s = {(p[x] < p[y]) for p in pos}
                if len(s) > 1:
                    varying.add((x, y))

        def addr(fn):
            if span is None:
                return None
            got = [x for x in retail.get(fn, ()) if span[0] <= x <= span[1]]
            return got[0] if len(got) == 1 else None
        counted = [(x, y, addr(x), addr(y)) for x, y in sorted(varying)]
        counted = [c for c in counted if c[2] is not None and c[3] is not None]
        verdicts = []
        for k, p in enumerate(pos):
            agree = sum(1 for x, y, ax, ay in counted if (p[x] < p[y]) == (ax < ay))
            if not counted:
                verdicts.append('?')
                totals[k][2] += 1
            elif agree == len(counted):
                verdicts.append('A')
                totals[k][0] += 1
            else:
                verdicts.append('D')
                totals[k][1] += 1
        rows.append((lib, name, code_string(hs), ''.join(verdicts), len(varying), len(counted)))
        if counted and 'A' not in verdicts:
            unexplained.append((lib, name, len(counted)))
    print('lens: ' + ' '.join(str(n) for n in lens))
    print(f'{"lib":8} {"object":36} variants verdicts (A agree, D disagree, ? undecided)  varying/counted pairs')
    for lib, name, code, ver, nv, nc in rows[:a.show] if a.show else rows:
        print(f'{lib:8} {name:36} {code:{len(lens)}} {ver:{len(lens)}} {nv}/{nc}')
    print('per class: ' + '  '.join(f'L{n} {t[0]}A/{t[1]}D/{t[2]}?' for n, t in zip(lens, totals)))
    best = max(range(len(lens)), key=lambda k: (totals[k][0] - totals[k][1]))
    print(f'best: L{lens[best]} ({totals[best][0]} agree, {totals[best][1]} disagree, {totals[best][2]} undecided '
          f'of {len(rows)} sensitive objects)')
    print(f'explained by no class ({len(unexplained)}): ' + ', '.join(f'{l}/{n}' for l, n, _ in unexplained))


def retail_thunks(path):
    """[name] of retail's thunk table in slot order (symbols.json's j_ entries)."""
    rows = sorted((int(e['address'], 16), e['symbol'][2:]) for e in json.load(open(path))
                  if e.get('kind') == 'thunk' and e['symbol'].startswith('j_'))
    return [n for _, n in rows]


def our_thunks(exe, mapfile):
    """[name] of a trial link's thunk table in slot order (linklayout's name check: a target with two names,
    a deleting destructor and its alias, takes the name whose bucket fits between its neighbours)."""
    sys.path.insert(0, os.path.join(REPO, 'tools', 're'))
    import linklayout
    body, base = linklayout.pe_text(exe)
    table = linklayout.thunk_table(body, base)
    names_of = linklayout.map_names(mapfile)
    # a target with k slots and k names: give each slot one of them by the bucket fit
    p, rows = linklayout.name_check(table, names_of, 8192)
    return [r[2] for r in rows], p


def thunk_pairs(order, maxp, p):
    """{(x, y)}: x before y in ORDER, both in the same bucket (maxp, p)."""
    sys.path.insert(0, os.path.join(REPO, 'tools', 're'))
    import linklayout
    by = {}
    for n in order:
        by.setdefault(linklayout.bucket(linklayout.lhash(n), maxp, p), []).append(n)
    out = set()
    for ns in by.values():
        for i, x in enumerate(ns):
            for y in ns[i + 1:]:
                out.add((x, y))
    return out


def cmd_link(a, lens):
    """Each class's LIB swapped into the build MIX (every other library as built there), client-exact linked,
    imagediff --exact; then the thunk table's same-bucket pairs against retail's."""
    import shutil
    sys.path.insert(0, os.path.join(REPO, 'tools', 're'))
    import linklayout
    retail = retail_thunks(a.retail)
    rset = set(retail)
    rp = linklayout.fit_split([linklayout.lhash(n) for n in retail], 8192)
    rpairs = thunk_pairs(retail, 8192, rp)
    keep = os.path.join(a.mix, a.lib[0] + '.lensweep-keep')
    if not os.path.exists(keep):
        shutil.copytree(os.path.join(a.mix, a.lib[0]), keep)
    print(f'retail: {len(retail)} named thunks, split p {rp}, {len(rpairs)} same-bucket pairs', flush=True)
    for n in lens:
        src = keep if n == 0 else os.path.join(class_dir(a.root, a.vars, n), a.lib[0])
        dst = os.path.join(a.mix, a.lib[0])
        shutil.rmtree(dst)
        shutil.copytree(src, dst)
        log = os.path.join(REPO, '.work', 'log', 'lensweep-link.log')
        with open(log, 'w') as f:
            subprocess.run([sys.executable, os.path.join(HERE, 'imageloop.py'), '--no-build', '--out', a.mix,
                            '--tag', 'lensweep'], stdout=f, stderr=subprocess.STDOUT, cwd=REPO)
        text = open(log, encoding='latin1').read().splitlines()
        raw = next((l.split()[1] for l in text if l.startswith('raw')), '?')
        txt = next((l.split()[5] for l in text if l.startswith('.text')), '?')
        exe = os.path.join(a.mix, 'programs', 'client-exact', 'client-exact.exe')
        ours, p = our_thunks(exe, exe[:-4] + '.map')
        ours = [x for x in ours if x in rset]
        opairs = thunk_pairs(ours, 8192, p)
        agree = len(opairs & rpairs)
        disagree = sum(1 for x, y in opairs if (y, x) in rpairs)
        print(f'{"default" if n == 0 else "L" + str(n):8} raw {raw} .text {txt}  same-bucket thunk pairs: '
              f'{agree} in retail\'s order, {disagree} reversed', flush=True)
    shutil.rmtree(os.path.join(a.mix, a.lib[0]))
    shutil.copytree(keep, os.path.join(a.mix, a.lib[0]))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=('build', 'variants', 'score', 'link'))
    ap.add_argument('--lens', required=True, help='lengths, e.g. 4-70 or 13,20,33')
    ap.add_argument('--lib', action='append', help='libraries (default wwlib)')
    ap.add_argument('--root', default=DEFAULT_ROOT)
    ap.add_argument('--vars', default='', help='ENB_VC6_EXP_ROOT_VARS for the class (default every variable)')
    ap.add_argument('--retail', default=os.path.join(REPO, 'docs', 'data', 'symbols.json'))
    ap.add_argument('--mix', default=os.path.join(DEFAULT_ROOT, 'mix'), help='link: a full build (every library, mss32, authlogin) the class\'s library is swapped into; length 0 = the build\'s own')
    ap.add_argument('--show', type=int, default=0, help='score: print at most N object rows (0: all)')
    a = ap.parse_args()
    a.lib = a.lib or ['wwlib']
    lens = parse_lens(a.lens)
    {'build': cmd_build, 'variants': cmd_variants, 'score': cmd_score, 'link': cmd_link}[a.cmd](a, lens)


if __name__ == '__main__':
    main()
