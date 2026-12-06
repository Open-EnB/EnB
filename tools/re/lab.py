#!/usr/bin/env python
"""lab.py SPEC [--section NAME] [--pool K | --host USER@IP] [--file F] [--show FORM,..|all] [--dump FORM,..] [--top N]
          [--chunk K]

The form lab (promoted from F3's docs/attempts/710A20/f3_lab.py.txt, run 2026-12-05): compile N source forms of ONE
function as members of a derived class in ONE scratch unit on a leased VM and diff each against the client's
function, raw: about 5 s for 20 forms, 27 s for 500. The lab is a ranking tool for a stuck function's forms (fewest
raw rows first); the verdict still comes from trybatch.py / verify.py.

How it compiles: the file that defines CLASS::FUNC (--file, SPEC's FILE, else the one app/ source whose text defines
it) gives the leading #include / #pragma / #define lines and the function's own head, parameters and body. The unit
is those lines, PRE, `struct TS : public CLASS { RET V0(PARAMS); RET V1(PARAMS); ... MEMBERS };`, DEFS, then each
form's body as `RET TS::Vi(PARAMS) { ... }` (so a form sees the class's members; a private member needs a form
that avoids it or `#define private public` in PRE). Flags: the app's defines, `/nologo /c /MT /W3 /O2 /Ob2 /GX` plus
FLAGS, the include list, __FILE__ aliased as verify does; every app directory (not recursive otherwise: vc6.py's
`--sync app` is not, F3's trap) plus importer.late_sync() are synced. The VM is leased from pool.py (--pool K, default
1) and released afterwards, also on failure; --host USER@IP uses that VM instead (no lease).
Each form's code is diffed against the client's bytes with relocations, call / jump targets and absolute addresses
masked but stack slots NOT masked (raw rows); a row is one differing instruction pair.

SPEC is a Python file (run with runpy) defining
  CLASS, FUNC, ADDRESS (client address, int), LENGTH (bytes of the client function to read)
  FORMS = {name: [(old, new), ...]}   each `old` must occur exactly once in the original body; [] = unchanged;
                                      ('@PRE', text) puts text before that form's function definition
  optional: FILE, PRE, MEMBERS, DEFS (text after the struct), FLAGS (extra cl flags), BODY (replace the body),
            SUBST [(a, b)] (applied to the body before the forms), REGIONS = {name: (lo, hi)} (client address
            ranges; each form's rows are counted per region)
A stash file with several specs, each under a `# ---- NAME` line (F3's docs/attempts/710A20/f3_710a20.py.txt), takes
--section NAME (the text up to the next `# ---- ` line; the first line's CLASS... line is part of the section).
The first column of the table is `base` (the function as it stands in the tree), then each form.

Output: a ranked table, `form  rows  insns  regions`, forms whose code is identical marked `= first`; --top N shows only
the N best distinct forms; --show prints a form's differing rows. Log: .work/log/lab-<stem>-<time>.log (compiler
output, full table); the raw table also in .work/lab/<stem>.res.tsv.
"""
import argparse
import difflib
import os
import re
import runpy
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(REPO, 'tools', 'vc6'))


def load_spec(path, section):
    if not section:
        return runpy.run_path(path)
    text = open(path, encoding='utf-8').read()
    parts = re.split(r'^# ---- ', text, flags=re.M)
    for p in parts[1:]:
        head, _, rest = p.partition('\n')
        if head.split()[0].split('.')[0] == section.split('.')[0]:
            # the header block of the stash (before the first section) holds no definitions; a section is complete
            tmp = os.path.join(REPO, '.work', 'lab')
            os.makedirs(tmp, exist_ok=True)
            f = os.path.join(tmp, 'section-%s.py' % section.split('.')[0])
            open(f, 'w', encoding='utf-8').write(rest)
            return runpy.run_path(f)
    raise SystemExit('lab: no "# ---- %s" section in %s' % (section, path))


def find_file(spec, a):
    f = a.file or spec.get('FILE')
    if f:
        return f
    pat = re.compile(r'\b' + spec['CLASS'] + r'::' + spec['FUNC'] + r'\(')
    hits = []
    for d, _, fs in os.walk(os.path.join(REPO, 'app')):
        for n in fs:
            if n.lower().endswith('.cpp'):
                p = os.path.join(d, n)
                if pat.search(open(p, encoding='latin-1').read()):
                    hits.append(os.path.relpath(p, REPO).replace(os.sep, '/'))
    if len(hits) != 1:
        raise SystemExit('lab: %s::%s is defined in %s: give --file' % (spec['CLASS'], spec['FUNC'], hits or 'no app/ file'))
    return hits[0]


def nrm(t):
    t = re.sub(r'^(j\w+|call) .*', r'\1 <b>', t)
    t = re.sub(r'\[(0x)?[0-9a-f]+\]', '[REL]', t)
    return re.sub(r'\b0x[0-9a-f]{6,}\b', 'REL', t)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0], formatter_class=argparse.RawDescriptionHelpFormatter,
                                 epilog='See the module docstring (python -c "import lab; print(lab.__doc__)") for SPEC.')
    ap.add_argument('spec')
    ap.add_argument('--section')
    ap.add_argument('--pool', type=int, default=1, metavar='K', help='lease K VMs from pool.py (default 1; only one is used)')
    ap.add_argument('--host', help='use this VM (USER@IP) instead of a lease')
    ap.add_argument('--file')
    ap.add_argument('--show', default='')
    ap.add_argument('--dump', default='')
    ap.add_argument('--top', type=int, default=0)
    ap.add_argument('--chunk', type=int, default=40, help='forms per compile (default 40)')
    a = ap.parse_args()
    if a.host:
        os.environ['ENB_VC6_HOSTS'] = a.host
        return run(a)
    from vc6lock import pool_lease
    with pool_lease(a.pool):
        return run(a)


def run(a):
    import vc6
    import libdefs
    import objdiff
    from objmatch import CoffObject, demangle
    from clientimage import ClientImage
    spec = load_spec(a.spec, a.section)
    CLASS, FUNC, ADDRESS, FORMS, L = spec['CLASS'], spec['FUNC'], spec['ADDRESS'], spec['FORMS'], spec['LENGTH']
    REGIONS = spec.get('REGIONS', {})
    file = find_file(spec, a)
    src = open(os.path.join(REPO, file), encoding='latin-1').read()
    m = re.search(r'\n(\w[^\n]*\b' + CLASS + '::' + FUNC + r'\(([^\n]*)\)[^\n]*)\n\{\n(.*?)\n\}\n', src, re.S)
    if not m:
        raise SystemExit('lab: no definition of %s::%s with its brace on its own line in %s' % (CLASS, FUNC, file))
    head, params, body = m.group(1), m.group(2), m.group(3)
    if 'BODY' in spec:
        body = spec['BODY']
    for sa, sb in spec.get('SUBST', []):
        body = body.replace(sa, sb)
    ret = head.split(CLASS + '::')[0]
    lead = [l for l in src[:m.start()].splitlines() if re.match(r'\s*#\s*(include|pragma|define|undef)\b', l)]
    allnames = ['base'] + list(FORMS)
    tag = os.path.splitext(os.path.basename(a.spec))[0] + (('-' + a.section.split('.')[0]) if a.section else '')
    work = os.path.join(REPO, '.work', 'lab')
    objdir = os.path.join(work, 'obj')
    os.makedirs(objdir, exist_ok=True)
    os.makedirs(os.path.join(REPO, '.work', 'log'), exist_ok=True)
    logp = os.path.join(REPO, '.work', 'log', 'lab-%s-%s.log' % (tag, time.strftime('%H%M%S')))
    log = open(logp, 'w', encoding='utf-8')
    app = libdefs.APP_LIBS['app']
    img = ClientImage()
    right = [x for x in objdiff.client_lines(img, ADDRESS, L) if x[0] - ADDRESS < L]
    b = [nrm(t) for _, _, t in right]
    res = {}

    def compile_part(names, part):
        out = list(lead) + [spec.get('PRE', ''), 'struct TS : public %s {' % CLASS]
        out += ['\t%sV%d(%s);' % (ret, i, params) for i in range(len(names))]
        out += [spec.get('MEMBERS', ''), '};', spec.get('DEFS', '')]
        for i, n in enumerate(names):
            bd, pre = body, ''
            for old, new in ([] if n == 'base' else FORMS[n]):
                if old == '@PRE':
                    pre += new + '\n'
                    continue
                if bd.count(old) != 1:
                    raise SystemExit('lab: form %s: anchor %r occurs %d times in the body' % (n, old[:60], bd.count(old)))
                bd = bd.replace(old, new)
            out.append(pre + '%sTS::V%d(%s)\n{\n%s\n}\n' % (ret, i, params, bd))
        stem = 'zz_lab_%s_%d' % (re.sub(r'\W', '_', tag), part)
        cpp = os.path.join(work, stem + '.cpp')
        open(cpp, 'w', encoding='latin-1', newline='\n').write('\n'.join(out))
        objp = os.path.join(objdir, stem + '.obj')
        if os.path.exists(objp):
            os.remove(objp)
        try:
            rc, text = vc6.compile_sources(
                [cpp], [os.path.join(REPO, os.path.dirname(file))] + libdefs.tree_includes(), defines=app['defines'], out=objdir,
                flags='/nologo /c /MT /W3 /O2 /Ob2 /GX ' + spec.get('FLAGS', ''),
                extra_sync=[d for d, _, _ in os.walk(os.path.join(REPO, 'app')) if os.path.basename(d) != 'obj'] + libdefs.late_sync(),
                source_alias=(REPO, app['file_root']))
        finally:
            os.remove(cpp)
        log.write('--- part %d (%d forms)\n%s\n' % (part, len(names), text))
        errs = [l for l in text.splitlines() if ' error ' in l]
        if errs:
            print('\n'.join(errs[:8]))
        if not os.path.exists(objp):
            print('lab: no object for part %d (%s ...): see %s' % (part, names[:3], logp))
            return
        obj = CoffObject(objp)
        funcs = {demangle(f[0]): f for f in obj.functions()}
        for i, n in enumerate(names):
            key = [k for k in funcs if re.search(r'TS::V%d\b' % i, k)]
            if not key:
                print('%-28s MISSING' % n)
                continue
            _, sec, s, e = funcs[key[0]]
            left = objdiff.obj_lines(obj, sec, s, e)
            while left and left[-1][2].strip() in ('nop', 'int3'):
                left.pop()
            av = [nrm(t) for _, _, t in left]
            rows, reg = [], dict((r, 0) for r in REGIONS)
            for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, av, b, autojunk=False).get_opcodes():
                if op == 'equal':
                    continue
                anchor = right[min(j1, len(right) - 1)][0]
                for k in range(max(i2 - i1, j2 - j1)):
                    l = left[i1 + k] if i1 + k < i2 else None
                    rr = right[j1 + k] if j1 + k < j2 else None
                    rows.append('    %-40s | %s' % (('%4x %s' % (l[0], l[2])) if l else '', ('%06x %s' % (rr[0], rr[2])) if rr else ''))
                    for r, (lo, hi) in REGIONS.items():
                        if lo <= anchor < hi:
                            reg[r] += 1
            res[n] = (len(rows), len(left), tuple(av), rows, reg)
            if n in a.dump.split(','):
                open(os.path.join(work, '%s.%s.dis' % (tag, n)), 'w').write('\n'.join('%4x %s' % (l[0], l[2]) for l in left))

    rest, part, first = allnames[1:], 0, True
    t0 = time.time()
    while first or rest:
        names = (['base'] if first else []) + rest[:a.chunk]
        rest, first = rest[a.chunk:], False
        compile_part(names, part)
        part += 1
    order = sorted((n for n in allnames if n in res), key=lambda n: (res[n][0], allnames.index(n)))
    seen, shown, lines = {}, 0, []
    tsv = open(os.path.join(work, '%s.res.tsv' % tag), 'w')
    for n in order:
        k, nl, code, rows, reg = res[n]
        same = seen.get(code)
        seen.setdefault(code, n)
        rs = ' '.join('%s %d' % (r, v) for r, v in reg.items())
        line = '%-34s rows %4d insns %4d %s%s' % (n, k, nl, rs, ('  = ' + same) if same else '')
        tsv.write(line + '\n')
        log.write(line + '\n')
        if a.top and (same or shown >= a.top) and n != 'base':
            continue
        shown += 1
        print(line)
        if n in a.show.split(',') or 'all' in a.show.split(','):
            print('\n'.join(rows))
    print('%d forms, %d distinct codes, %.0f s; log %s' % (len(order), len(seen), time.time() - t0, os.path.relpath(logp, REPO)))


if __name__ == '__main__':
    main()
