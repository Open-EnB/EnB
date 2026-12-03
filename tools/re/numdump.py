"""Per object: (1) the Delta numbering stores of its static initialisers, in order (the per-class globals' symbols a
`$E` function stores to); (2) with --order, the object's function symbols in section order.

  python tools/re/numdump.py OBJDIR OUT.txt [--order co,sclient]
Compare two runs' outputs with diff: a unit whose numbering must not change shows no difference. The `_$E<n>`
numbers are written as `_$E#` (they shift with the headers a unit parses, so a raw diff shows false differences).
"""
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from objmatch import CoffObject, _reloc_targets  # noqa: E402

_E_NUMBER = re.compile(r'_\$E\d+')

DIR32 = 6


def main():
    objdir, out = sys.argv[1], sys.argv[2]
    order = sys.argv[4].split(',') if len(sys.argv) > 4 and sys.argv[3] == '--order' else []
    lines = []
    for p in sorted(glob.glob(os.path.join(objdir, '*.obj'))):
        base = os.path.basename(p)[:-4]
        o = CoffObject(p)
        for f in o.functions():
            name = f[0]
            if not name.startswith('_$E'):
                continue
            syms = []
            for off, n, typ, sym, addend in _reloc_targets(o, f[1], f[2], f[3] - f[2]):
                if typ != DIR32 or not sym:
                    continue
                s = sym['name']
                if s.startswith(('??_C@', '__real@')):
                    continue
                syms.append(s)
            # numbering initialisers: the ones that touch a template static (a '?$' in the symbol)
            if any('?$' in s for s in syms):
                lines.append(_E_NUMBER.sub('_$E#', f'{base} {name}: ' + ' '.join(syms)))
        if base in order:
            seen = []
            for s in sorted((s for s in o.symbols if s['section'] > 0 and (s['type'] >> 4) == 2 and s['class'] in (2, 3)),
                            key=lambda s: (s['section'], s['value'])):
                if s['name'] not in seen:
                    seen.append(s['name'])
            lines.extend(f'{base} #{i} {n}' for i, n in enumerate(seen))
    with open(out, 'w') as fh:
        fh.write('\n'.join(lines) + '\n')
    print(len(lines), 'lines ->', out)


if __name__ == '__main__':
    main()
