"""Function order of app units under VC6's automatic precompiled headers (/YX), measured on one leased VM.

    python tools/vc6/pchorder.py project FIRST LAST [--mode cur|all|none|alpha|sep] [--extra FLAGS] [--report U ...]
    python tools/vc6/pchorder.py variants UNIT VARIANTS.py [--extra FLAGS]

`project` compiles the app units FIRST..LAST (retail's link order, build.exact_order) in ONE cl batch in that order, as
MSDEV builds a project: one shared /Fp, so a unit whose leading lines start with the .pch's uses it and any other unit
writes a new one. Modes: cur = libdefs' flags (the /YX stretches); all = every unit /YX; none = no /YX; alpha = all /YX
in alphabetical order (verify's order); sep = all /YX, one cl a unit (every unit creates its own .pch).
`variants` compiles source forms of one unit (VARIANTS.py defines VARIANTS = {name: fn(text) -> text}; `src`, the
unit's path, is set before it runs) as temporary copies UNIT__name.cpp in one cl batch with the unit's own flags; the
copies are deleted after. A copy's __FILE__ differs, so read its order, not its bytes.
Both print fnorder's out-of-order functions per unit (the window from the main tree's build/app/obj, `--base`).
Objects stay in .work/pchorder/<tag>. Host: $ENB_VC6_HOSTS's first (lease one: pool.py lease).

VC6 /YX facts measured with it (run 2026-12-09, builder YX2):
* reuse: a unit uses the existing .pch when its leading lines (#define lines included) start with the lines the .pch
  was made from, and never rewrites it then; any other unit writes a new .pch from its own leading lines. In
  retail's link order only 12 app units would use a predecessor's .pch; for the /YX stretches compile order (link or
  alphabetical) changes no object.
* three emission orders: no PCH (inlines after their first user), a unit that USES a .pch (in place, a few late), a
  unit that CREATES it: the .pch's inline bodies come out with a lag that grows by about one function compiled per
  inline function defined in the .pch ahead of the header (declarations, macros and plain structs do not count;
  inlines after it do not count). A large lag puts them behind the unit's functions among the template instances.
* the lag's measure (builder YX4, rs_list, pads at the top): it weighs the inline bodies' code, not their count or
  names. 320 one-line `inline int f(int a){return a*K;}` fit rs_list; 320 with 40-character names fit too; 260
  in-class members; ~290 with three more parameters; ~210 with 12 more body tokens; ~85 with a 56-token body; any
  number of function templates changes nothing. Only bodies ahead of the lagging CLASS's definition count (rs_list:
  pads inside refcount.h after its listnode.h include still delay GenericList; after `class RefCountClass` nothing).
  The fit window is narrow (rs_list: 320 +-5) and the out-of-order set does not grow monotonically: a far
  overshoot (>= ~640) shows the same set as an undershoot (~220-280), so read a header's weight with a pad sweep on
  top of it (`variants`, header then N pads), not from one result. Weights in rs_list (pad equivalents ahead of
  rs_track.h): wwmath.h 170, wwstring.h 230, vector4.h 275, wwprofile.h ~288, ffactory.h 250, multilist.h 85,
  mempool.h / mutex.h / chunkio.h ~60, vector.h / thread.h ~48, ini.h 30, crc.h / wwfile.h 10, <windows.h> ~18;
  vector3.h and anything reaching it (sphere, aabox, matrix3d, quat, tri, plane...) > 320. Not additive (shared
  includes count once).
"""
import argparse
import bisect
import json
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path[:0] = [HERE, os.path.join(REPO, 'tools', 're')]
import build      # noqa: E402
import fnorder    # noqa: E402
import libdefs    # noqa: E402
import vc6        # noqa: E402
import verify     # noqa: E402

WORK = os.path.join(REPO, '.work', 'pchorder')


def main_tree():
    out = subprocess.run(['git', 'worktree', 'list', '--porcelain'], capture_output=True, text=True, cwd=REPO).stdout
    return out.split('\n', 1)[0].split(' ', 1)[1].strip() if out.startswith('worktree ') else REPO


class Windows:
    """Each unit's window in retail (fnorder's rule) from a baseline app object folder."""

    def __init__(self, base, addresses):
        cache = os.path.join(WORK, 'windows.json')
        stamp = max((os.path.getmtime(os.path.join(base, f)) for f in os.listdir(base)), default=0)
        got = json.load(open(cache)) if os.path.exists(cache) else {}
        if got.get('base') != base or got.get('stamp') != stamp:
            got = {'base': base, 'stamp': stamp,
                   'start': {r[0]: r[1] for r in fnorder.survey_dir(base, addresses)}}
            os.makedirs(WORK, exist_ok=True)
            json.dump(got, open(cache, 'w'))
        self.start = got['start']
        self.starts = sorted(self.start.values())

    def of(self, unit):
        lo = self.start.get(unit)
        if lo is None:
            return None
        i = bisect.bisect_right(self.starts, lo)
        return lo, self.starts[i] if i < len(self.starts) else 1 << 32


def out_of_order(obj, window, addresses):
    """(placed, [(address, symbol)] out of order) of one object inside WINDOW."""
    lo, hi = window
    placed = [(a[0], n) for n, _ in fnorder.read_object(obj) if not n.startswith('_$E')
              for a in [[x for x in addresses.get(n, ()) if lo <= x < hi]] if len(a) == 1]
    keep = fnorder.in_order([a for a, _ in placed])
    return len(placed), [r for k, r in enumerate(placed) if k not in keep]


def sources():
    out = subprocess.run(['git', 'ls-files', 'app/*.cpp'], capture_output=True, text=True, cwd=REPO).stdout.split()
    return {os.path.basename(p)[:-4].lower(): os.path.join(REPO, p) for p in out}


def compile_paths(paths, out, extra):
    rc, text = verify.compile_objects(paths, out, extra)
    open(out + '.cl.log', 'w').write(text)
    return [ln for ln in text.splitlines() if ' error ' in ln][:3]


def cmd_project(a, addresses, win):
    src = sources()
    order = [s.lower() for _, s in build.exact_order() if s.lower() in src]
    units = order[order.index(a.first.lower()):order.index(a.last.lower()) + 1]
    if a.mode == 'alpha':
        units = sorted(units)
    out = os.path.join(WORK, a.tag or f'project-{a.mode}')
    saved = dict(libdefs.FILE_FLAGS)
    try:
        if a.mode != 'cur':
            for k in [k for k, v in libdefs.FILE_FLAGS.items() if '/YX' in v]:
                del libdefs.FILE_FLAGS[k]
        extra = (' /YX' if a.mode in ('all', 'alpha', 'sep') else '') + a.extra
        paths = [src[u] for u in units]
        if a.mode == 'sep':
            shutil.rmtree(out, ignore_errors=True)
            os.makedirs(out)
            errs = []
            for p in paths:
                errs += compile_paths([p], out + '.one', extra)
                for f in os.listdir(out + '.one'):
                    shutil.move(os.path.join(out + '.one', f), os.path.join(out, f))
        else:
            errs = compile_paths(paths, out, extra)
    finally:
        libdefs.FILE_FLAGS.clear()
        libdefs.FILE_FLAGS.update(saved)
    total, lines = 0, []
    for u in units:
        obj, w = os.path.join(out, u + '.obj'), win.of(u)
        if not os.path.exists(obj) or not w:
            lines.append(f'   {u} {"no object" if w else "no window"}')
            continue
        n, bad = out_of_order(obj, w, addresses)
        total += len(bad)
        if bad and (not a.report or u in [r.lower() for r in a.report]):
            lines.append(f'   {u:<24} {len(bad)}/{n} ' + ' '.join(f'0x{x:X}' for x, _ in bad))
    print(f'{a.mode}: {len(units)} units, {total} functions out of order, errors {errs} ({out})')
    print('\n'.join(lines))


def cmd_variants(a, addresses, win):
    unit = a.unit.lower()
    src = sources()[unit]
    w = win.of(unit)
    if not w:
        sys.exit(f'pchorder: no window for {unit}')
    text = open(src, encoding='latin1', newline='').read()
    ns = {'src': src}
    exec(open(a.variants).read(), ns)
    flags = libdefs.flags_of(src)
    paths = []
    out = os.path.join(WORK, a.tag or f'variants-{unit}')
    try:
        for name, fn in ns['VARIANTS'].items():
            p = os.path.join(os.path.dirname(src), f'{unit}__{name}.cpp')
            open(p, 'w', encoding='latin1', newline='').write(fn(text))
            libdefs.FILE_FLAGS[('app', os.path.basename(p).lower())] = flags + a.extra
            paths.append(p)
        errs = compile_paths(paths, out, '')
    finally:
        for p in paths:
            if os.path.exists(p):
                os.remove(p)
    print(f'{unit}: {len(paths)} variants, errors {errs} ({out})')
    for p in paths:
        n = os.path.basename(p)[:-4].lower()
        obj = os.path.join(out, n + '.obj')
        if not os.path.exists(obj):
            print(f'   {n:<40} no object')
            continue
        placed, bad = out_of_order(obj, w, addresses)
        print(f'   {n:<40} {len(bad)}/{placed} ' + ' '.join(f'0x{x:X}' for x, _ in bad))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--base', default=os.path.join(main_tree(), 'build', 'app', 'obj'),
                    help='baseline app objects for the units\' windows (default: the main tree\'s build/app/obj)')
    ap.add_argument('--tag', help='object folder name under .work/pchorder')
    ap.add_argument('--extra', default='', help='cl options appended (e.g. " /Zm200")')
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('project')
    p.add_argument('first')
    p.add_argument('last')
    p.add_argument('--mode', default='cur', choices=('cur', 'all', 'none', 'alpha', 'sep'))
    p.add_argument('--report', nargs='*', help='list only these units (default: every unit out of order)')
    v = sub.add_parser('variants')
    v.add_argument('unit')
    v.add_argument('variants')
    a = ap.parse_args()
    hosts = [h for h in os.environ.get('ENB_VC6_HOSTS', '').split(',') if h]
    if not hosts:
        sys.exit('pchorder: set ENB_VC6_HOSTS (python tools/vc6/pool.py lease --agent NAME)')
    vc6.use_host(hosts[0])
    addresses = fnorder.symbol_addresses()
    win = Windows(a.base, addresses)
    (cmd_project if a.cmd == 'project' else cmd_variants)(a, addresses, win)


if __name__ == '__main__':
    main()
