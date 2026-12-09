"""Compare compiled forms with VIDTEST.EXE's copy of the function: vtcmp.py DIR SYMBOL VADDR LEN [--show FORM]"""
import os
import sys
sys.path.insert(0, os.path.join(os.getcwd(), 'tools', 're'))
import explain as X
from clientimage import ClientImage
d, sym, va, ln = sys.argv[1], sys.argv[2], int(sys.argv[3], 16), int(sys.argv[4], 16)
show = sys.argv[6] if len(sys.argv) > 6 else None
img = ClientImage(r'C:\EnBDevelopment\EnB\build\art\VIDTEST.EXE', check=False)
R = X.client_side(img, va, ln)
while R and R[-1][0].mn in ('int3', 'nop'):
    R.pop()
eR = X.ebp_frame(R)
SR = [X.mask_stack(t, eR) for _, t in R]
res = []
for f in sorted(os.listdir(d)):
    o = os.path.join(d, f, 'obj')
    if not os.path.isdir(o):
        continue
    for n in os.listdir(o):
        if n.endswith('.obj'):
            obj = X.CoffObject(os.path.join(o, n))
            name, sec, s, e = X.pick(obj.functions(), sym)[0]
            L = X.obj_side(obj, sec, s, e)
            while L and L[-1][0].mn in ('int3', 'nop'):
                L.pop()
            eL = X.ebp_frame(L)
            SL = [X.mask_stack(t, eL) for _, t in L]
            a, sm = X.residue(SL, SR)
            b, _ = X.residue([X.mask_regs(x) for x in SL], [X.mask_regs(x) for x in SR])
            c, _ = X.residue([t for _, t in L], [t for _, t in R])
            res.append((a, b, c, len(L), len(R), X.frame_of(L), X.frame_of(R), f))
            if f == show:
                for tag, i1, i2, j1, j2 in sm.get_opcodes():
                    if tag == 'equal':
                        print('   ... %d' % (i2 - i1))
                        continue
                    for k in range(max(i2 - i1, j2 - j1)):
                        print('* %-44s | %s' % (SL[i1 + k] if i1 + k < i2 else '', SR[j1 + k] if j1 + k < j2 else ''))
for r in sorted(res):
    print('res %3d regs %3d raw %3d rows %d/%d frame %s/%s %s' % r)
