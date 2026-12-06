"""The client's aux-data trees (M1.3, D43): extract, compare and print them; check the aux classes' layouts.

    python tools/re/auxroots.py schema [--schema JSON]      writes the extracted trees as docs/data/client-auxdata.json
    python tools/re/auxroots.py check [--schema JSON]       the extracted trees vs that committed schema
    python tools/re/auxroots.py tree ROOT                   prints one extracted tree
    python tools/re/auxroots.py layout [--out DIR]          the aux classes' members vs their client offsets

The trees come from tools/re/auxextract.py (symbolic execution of the 12 roots' constructors: the
CREATE factory 0x6F6000's ten, the Player root 0x752510 and the Hull root SpaceClientClass 0x7518A0 builds
inline); `schema` writes them without the positions (vt, ctors, at, defaults), `check` compares them with the
committed schema (exit 1 when they differ).

`layout` reads the members of the classes the two top headers see (TOPS: app/shared/auxdata/aux_roots.h, co.cpp's list of the
CREATE factory's roots with their families, and aux_roots_send.h, the Hull and Player roots with theirs; each and the
aux_*.h headers it includes: member lines `\tTYPE NAME;\t// +0xOFF`, OFF the client's offset), compiles a probe of
offsetof(class, member) for each (as tools/vc6/layout.py; a build VM: vc6.py's host) and lists the classes with a
member off its client offset.

Since AX4 (2026-12-03) the headers are plain per-family source: aux_roots_<family>.h hold a family's class declarations
(aux_roots_types.h the shared types), aux_<family>.h a family's constructors after its classes (what a unit includes:
an object numbers the families its own .cpp includes), aux_roots.h / aux_roots_ship.h / aux_roots_hull.h /
aux_player.h the roots; no AUX_CTORS_* / AUX_ROOTS_ALL gate is left.
Until 2026-12-03 (R1, the coordinator's call C2 on AX's study) this file also generated those classes (then
app/shared/auxdata/aux_roots*.h, aux_group_ctors.h, aux_formation.h), co.cpp's CREATE factory and the roots' constructors,
three family constructors in aux_item.h / aux_manu.h / aux_buff.h, and stubs/aux_roots_stubs.cpp. Every function it
wrote was byte-exact and nothing was left to extract (`check`), so the files are hand-maintained source since. The
placement tables their notes cite by name (SPLITS, GROUP_VTS, MEMBER_OOC, SEND_OOC, INCLASS_ROOT_DTOR, ...) and the
client evidence each recorded are in this file's history (`git log -S SPLITS -- tools/re/auxroots.py`). The two
symbol pads it held (co.cpp's CoSymbolPadType, aux_roots_send.h's AuxRootsSendSymbolPadType) are written straight
into the source by tools/vc6/auxpad.py set, sendpad.py and keyshift.py set.
"""
import argparse
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
CLIENT = os.path.join(os.environ.get('ENB_RETAIL_INSTALL') or r'C:\Program Files (x86)\EA GAMES\Earth & Beyond', 'release', 'client.exe')
SCHEMA = os.path.join(REPO, 'docs', 'data', 'client-auxdata.json')
OUT_DIR = os.path.join(REPO, 'app', 'shared', 'auxdata')
TOPS = ('aux_roots.h', 'aux_roots_send.h')    # co's roots with their families; Hull's and Player's with theirs

CLASS = re.compile(r'^(?:class|struct) (\w+)\b[^;]*$')
MEMBER = re.compile(r'^\t[^\t/]+ (\w+);\t// \+0x([0-9A-F]+)\b')
INCLUDE = re.compile(r'^#include "(aux_[^"\\/]+\.h)"', re.M)


def extract(client):
    import auxextract as X
    tmp = os.path.join(REPO, '.work', 'auxroots.json')
    os.makedirs(os.path.dirname(tmp), exist_ok=True)
    X.main(client, tmp)
    with open(tmp) as f:
        return json.load(f)


def strip(x):
    if isinstance(x, dict):
        return {k: strip(v) for k, v in x.items() if k not in ('vt', 'ctors', 'at', 'default', 'value', 'rmask')}
    if isinstance(x, list):
        return [strip(v) for v in x]
    return x


def headers(client_dir=OUT_DIR, tops=TOPS):
    """TOPS and the aux_*.h headers they include (transitively, within client_dir), each once, in first-include order."""
    out = []

    def visit(name):
        p = os.path.join(client_dir, name)
        if name in out or not os.path.isfile(p):
            return
        out.append(name)
        with open(p, encoding='latin-1') as f:
            for inc in INCLUDE.findall(f.read()):
                visit(inc)
    for top in tops:
        visit(top)
    return out


def members(client_dir=OUT_DIR, tops=TOPS):
    """[(class, member, client offset)] from the member lines of headers()' classes, in file and line order."""
    rows = []
    for name in headers(client_dir, tops):
        cls = None
        with open(os.path.join(client_dir, name), encoding='latin-1') as f:
            for line in f.read().splitlines():
                m = CLASS.match(line)
                if m:
                    cls = m.group(1)
                elif line.startswith('};'):
                    cls = None
                elif cls:
                    m = MEMBER.match(line)
                    if m:
                        rows.append((cls, m.group(1), int(m.group(2), 16)))
    return rows


def layout(out_dir):
    """Compile a probe of out_dir's TOPS (offsetof of every member members() finds, as tools/vc6/layout.py)
    and list the members whose offset isn't the client's, with the gap before them."""
    sys.path.insert(0, os.path.join(REPO, 'tools', 'vc6'))
    import vc6
    from layout import read_array
    work = os.path.join(REPO, '.work', 'auxlayout')
    os.makedirs(work, exist_ok=True)
    rows = members(out_dir)
    if not rows:
        raise SystemExit(f'auxroots: no member lines in {" / ".join(TOPS)} and their aux headers')
    src = os.path.join(work, 'probe.cpp')
    lines = ['#include <stddef.h>'] + ['#include "' + os.path.join(out_dir, top) + '"' for top in TOPS] + [
             'extern "C" const unsigned int ENB_LAYOUT[] = {']
    lines += [f'\toffsetof({c}, {m}),' for c, m, _ in rows] + ['};', '']
    with open(src, 'w', newline='\n') as f:
        f.write('\n'.join(lines))
    incs = [os.path.join(REPO, d) for d in ('app\\client', 'app\\shared\\auxdata', 'app\\shared', 'wwlib', 'wwdebug', 'wwmath',
                                             'libs\\sgistl')]     # kv_list_core.h's hash_map.h (D87)
    out = os.path.join(work, 'obj')
    rc, text = vc6.compile_sources([src], incs, flags='/nologo /c /MT /W0 /O2 /Ob2 /GX', out=out,
                                   extra_sync=[d for d, _, fs in os.walk(os.path.join(REPO, 'app'))
                                               if any(f.lower().endswith('.h') for f in fs)])   # ..\common\ etc.
    obj = os.path.join(out, 'probe.obj')
    if not os.path.exists(obj):
        print(text)
        raise SystemExit('the probe did not compile')
    got = read_array(obj, '_ENB_LAYOUT', len(rows))
    bad = 0
    last = None
    for (c, m, want), have in zip(rows, got):
        if have != want and c != last:
            print(f'{c}.{m}: +0x{have:X} here, +0x{want:X} in the client (gap 0x{want - have:X} before it)')
            bad += 1
            last = c
    print(f'{len(rows)} members, {bad} classes with a member off its client offset')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd', choices=['schema', 'check', 'tree', 'layout'])
    ap.add_argument('root', nargs='?')
    ap.add_argument('--client', default=CLIENT)
    ap.add_argument('--schema', default=SCHEMA)
    ap.add_argument('--out', default=OUT_DIR, help='layout: the directory holding the aux headers (default app/shared/auxdata)')
    a = ap.parse_args()
    if a.cmd == 'layout':
        layout(a.out)
        return
    doc = extract(a.client)
    if a.cmd == 'schema':
        out = {'source': doc['source'], 'generator': 'tools/re/auxextract.py', 'createTypes': doc['createTypes'],
               'playerRoot': doc['playerRoot'], 'roots': strip(doc['roots'])}
        with open(a.schema, 'w', encoding='utf-8', newline='\n') as f:
            json.dump(out, f, indent=1)
            f.write('\n')
        print('wrote', a.schema)
        return
    if a.cmd == 'check':
        with open(a.schema) as f:
            ref = json.load(f)
        same = strip(doc['roots']) == ref['roots'] and doc['createTypes'] == ref['createTypes']
        print('extracted trees equal', a.schema if same else 'DIFFER from ' + a.schema)
        raise SystemExit(0 if same else 1)

    def show(x, ind=0):
        print(' ' * ind + f"{x['name']} {x['type']} vt={x.get('vt')} at={x.get('at')} ctors={x.get('ctors')}"
              f" count={x.get('count', '')} mask={x.get('mask', '')}")
        for f in x.get('fields', []):
            show(f, ind + 2)
        if 'element' in x:
            show(x['element'], ind + 2)
    if a.root not in doc['roots']:
        raise SystemExit(f"auxroots: no root {a.root!r} (roots: {', '.join(sorted(doc['roots']))})")
    show(doc['roots'][a.root])


if __name__ == '__main__':
    main()
