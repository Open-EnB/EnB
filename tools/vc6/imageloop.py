"""One step of the image-layout loop on the workstation (D311): build app incrementally, link client-exact, imagediff.

    python tools/vc6/imageloop.py [--lib app]... [--out DIR] [--anchors FILE] [--tag T] [--no-build] [--full]
                                  [--stage1 TREE | --one-link] [--allow-stale]

1. `build.py --lib app --incremental --no-unresolved --allow-dirty --out DIR` (incbuild.py: only the changed sources;
   any header or setting change gives the full build; `--full`: drop the stamp first); more `--lib` add libraries;
2. `build.py link --program client-exact --out DIR`: the two-stage link of binary.md 5.15, stage 1 from the automatic
   stage-1 tree (build/2004-02-05's stand-ins over our tree, .work/s1dir); `--stage1 TREE` a built tree instead,
   `--one-link` the one-stage link (D326's link check), `--allow-stale` past the stale stand-in stop;
3. `tools/re/imagediff.py --exact --ours DIR/programs/client-exact/client-exact.exe --out .work/imageloop/<T>`.

Then one summary: seconds per step, our .text vsize and section starts against the client's, raw, masked and
no-thunk (without lane A, D318) equal bytes, whether stage 2 was an incremental link, equal bytes
per section (with the change against the previous run of the same --tag), and with --anchors a met / missed line
per anchor. ENB_VC6_LOCAL=1 is set for the children (workstation only). Logs:
.work/log/imageloop-<T>-{build,link,imagediff}.log. Exit 0 when every step ran (anchors missed or not), 1 when one failed.

Anchors file: one per line, `ADDRESS NAME` (a linker name of our client-exact.map, exact; else the one map name
containing NAME) or `ADDRESS "TEXT"` (a string: Python escapes, NUL-terminated in the image; met when an occurrence of
it starts at ADDRESS); `#` starts a comment.
"""
import argparse
import ast
import json
import os
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, 'tools', 're'))
import imagediff  # noqa: E402


def run(step, cmd, log, env):
    t = time.time()
    with open(log, 'w') as f:
        rc = subprocess.run(cmd, stdout=f, stderr=subprocess.STDOUT, env=env, cwd=REPO).returncode
    return rc, time.time() - t


def read_anchors(path):
    """[(address, 'sym' | 'str', map name | NUL-terminated bytes, as written)] of an anchors file."""
    out = []
    for line in open(path, encoding='utf-8'):
        s = line.strip()
        if not s or s.startswith('#'):
            continue
        addr, _, what = s.partition(' ')
        what = what.strip()
        if what.startswith('"'):
            lit = what[:what.rindex('"') + 1]
            out.append((int(addr, 16), 'str', ast.literal_eval(lit).encode('latin1') + b'\0', lit))
        else:
            name = what.split('#')[0].strip()
            out.append((int(addr, 16), 'sym', name, name))
    return out


def string_hits(img, needle):
    """VAs where NEEDLE starts in IMG's sections' raw data."""
    hits = []
    for s in img.sections:
        raw = img.data[s.raw:s.raw + s.rsize]
        i = raw.find(needle)
        while i >= 0:
            hits.append(img.base + s.rva + i)
            i = raw.find(needle, i + 1)
    return hits


def check_anchors(anchors, exe, mapfile):
    names = {}
    for va, name, _ in imagediff.read_map(mapfile):
        names.setdefault(name, []).append(va)
    img = imagediff.Image(exe)
    lines, met = [], 0
    for want, kind, key, shown in anchors:
        if kind == 'sym':
            vas = names.get(key)
            if vas is None:
                cands = [n for n in names if key in n]
                vas = names[cands[0]] if len(cands) == 1 else None
                if len(cands) > 1:
                    lines.append(f'  ?      {want:08X} {shown[:70]}: {len(cands)} map names contain it')
                    continue
        else:
            vas = string_hits(img, key)
        ok = bool(vas) and want in vas
        met += ok
        got = ', '.join(f'{v:08X}' for v in (vas or [])[:3]) or 'absent'
        delta = '' if ok or not vas else f' ({vas[0] - want:+#x})'
        lines.append(f"  {'met   ' if ok else 'MISSED'} {want:08X} {shown[:70]}: ours {got}{delta}")
    return met, lines


def figure_lines(s, prev):
    """The raw, masked and no-thunk lines of an imagediff summary, each with its change against PREV's (a summary,
    or None; one from before the no-thunk figure has none for it), and the two-stage link's outcome."""
    link = s.get('link')
    full = ' [stage 2 a FULL link]' if link and link['stage2'] == 'full' else ''

    def line(name, now, old):
        delta = '' if old is None else f" ({now['equal_bytes'] - old['equal_bytes']:+,})"
        return (f"{name:8s} {now['equal_bytes']:,} of {now['client_bytes']:,} equal ({now['percent']:.4f} %)"
                f"{delta}{full}")

    out = [line('raw', s, prev), line('masked', s['masked'], (prev or {}).get('masked')),
           line('no-thunk', s['nothunk'], (prev or {}).get('nothunk'))]
    if link:
        out.append(imagediff.link_line(link))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--lib', action='append', help='libraries to build (default app)')
    ap.add_argument('--out', default=os.path.join(REPO, 'build'))
    ap.add_argument('--anchors', help='a file of `ADDRESS NAME` / `ADDRESS "string"` lines')
    ap.add_argument('--tag', default='last', help='imagediff output .work/imageloop/<TAG> (the previous run compared)')
    ap.add_argument('--no-build', action='store_true', help='link and compare only')
    ap.add_argument('--stage1', metavar='TREE', help='stage 1 from TREE, not the automatic stage-1 tree (build.py link --stage1)')
    ap.add_argument('--one-link', action='store_true', help='the one-stage exact link (build.py link --one-link; D326)')
    ap.add_argument('--allow-stale', action='store_true', help='link past a stale stand-in (build.py link --allow-stale)')
    ap.add_argument('--full', action='store_true', help='drop the libraries\' incremental stamps first (a full build)')
    a = ap.parse_args()
    env = dict(os.environ, ENB_VC6_LOCAL='1')
    libs = a.lib or ['app']
    logs = os.path.join(REPO, '.work', 'log')
    os.makedirs(logs, exist_ok=True)
    out_id = os.path.join(REPO, '.work', 'imageloop', a.tag)
    prev = None
    try:
        prev = json.load(open(os.path.join(out_id, 'summary.json')))
    except (OSError, ValueError):
        pass
    times = {}
    if not a.no_build:
        if a.full:
            for l in libs:
                try:
                    os.remove(os.path.join(a.out, l, 'incremental.json'))
                except OSError:
                    pass
        cmd = [sys.executable, os.path.join(HERE, 'build.py'), '--incremental', '--no-unresolved', '--allow-dirty',
               '--out', a.out] + [x for l in libs for x in ('--lib', l)]
        log = os.path.join(logs, f'imageloop-{a.tag}-build.log')
        rc, times['build'] = run('build', cmd, log, env)
        head = [l.rstrip() for l in open(log, encoding='latin1') if l.strip()][:2 * len(libs)]
        print('build    ' + ' | '.join(head))
        if rc:
            print(f'build failed ({rc}): {log}')
            return 1
    log = os.path.join(logs, f'imageloop-{a.tag}-link.log')
    rc, times['link'] = run('link', [sys.executable, os.path.join(HERE, 'build.py'), 'link', '--program',
                                     'client-exact', '--out', a.out] + (['--stage1', a.stage1] if a.stage1 else [])
                                     + (['--one-link'] if a.one_link else []) + (['--allow-stale'] if a.allow_stale else []),
             log, env)
    if rc:
        print(f'link failed ({rc}): {log}')
        return 1
    exe = os.path.join(a.out, 'programs', 'client-exact', 'client-exact.exe')
    log = os.path.join(logs, f'imageloop-{a.tag}-imagediff.log')
    rc, times['imagediff'] = run('imagediff', [sys.executable, os.path.join(REPO, 'tools', 're', 'imagediff.py'),
                                               '--exact', '--ours', exe, '--out', out_id], log, env)
    try:
        s = json.load(open(os.path.join(out_id, 'summary.json')))
    except (OSError, ValueError):
        print(f'imagediff failed ({rc}): {log}')
        return 1
    print('seconds  ' + ', '.join(f'{k} {v:.1f}' for k, v in times.items()) + f'; total {sum(times.values()):.1f}')

    print('\n'.join(figure_lines(s, prev)))
    psec = {x['name']: x for x in (prev or {}).get('sections', [])}
    print('section  client VA  ours VA    client vsize  ours vsize   equal bytes')
    for x in s['sections']:
        o = x['ours'] or {}
        dd = '' if x['name'] not in psec else f" ({x['equal'] - psec[x['name']]['equal']:+,})"
        print(f"{x['name']:8s} {x['va']:08X}   {o.get('va', 0):08X}   {x['vsize']:>10X}    {o.get('vsize', 0):>10X}   "
              f"{x['equal']:>10,} of {x['bytes']:,}{dd}")
    if a.anchors:
        anchors = read_anchors(a.anchors)
        met, lines = check_anchors(anchors, exe, os.path.splitext(exe)[0] + '.map')
        print(f'anchors  {met} of {len(anchors)} met')
        print('\n'.join(lines))
    return 0


if __name__ == '__main__':
    sys.exit(main())
