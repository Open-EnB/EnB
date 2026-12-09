"""Slot map of forms with masked residue 0: vtslots.py OBJ SYMBOL (VADDR LEN | client ADDR LEN); ours -> theirs"""
import collections
import os
import re
import sys
sys.path.insert(0, os.path.join(os.getcwd(), 'tools', 're'))
import explain as X
from clientimage import ClientImage
o, sym = sys.argv[1:3]
cl = sys.argv[3] == 'client'
a = sys.argv[4:] if cl else sys.argv[3:]
img = ClientImage() if cl else ClientImage(r'C:\EnBDevelopment\EnB\build\art\VIDTEST.EXE', check=False)
R = X.client_side(img, int(a[0], 16), int(a[1], 16))
obj = X.CoffObject(o)
name, sec, s, e = X.pick(obj.functions(), sym)[0]
L = X.obj_side(obj, sec, s, e)
eL, eR = X.ebp_frame(L), X.ebp_frame(R)
_, sm = X.residue([X.mask_stack(t, eL) for _, t in L], [X.mask_stack(t, eR) for _, t in R])
m = collections.defaultdict(list)
P = re.compile(r'\[ebp ([-+] \w+)\]')
for tag, i1, i2, j1, j2 in sm.get_opcodes():
    if tag != 'equal':
        continue
    for k in range(i2 - i1):
        x, y = P.search(L[i1 + k][1]), P.search(R[j1 + k][1])
        if x and y:
            m[(int(x[1].replace(' ', ''), 16), int(y[1].replace(' ', ''), 16))].append(j1 + k)
for (x, y), rows in sorted(m.items(), key=lambda q: -q[0][1]):
    print('theirs %5s ours %5s  x%-3d rows %s' % (hex(y), hex(x), len(rows), ' '.join(map(str, rows[:9]))))
