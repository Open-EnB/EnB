# matrix3d.h's static Inverse_Rotate_Vector: indexed (*v)[i] terms per row (0x70E850 tonight)
H = 'wwmath/matrix3d.h'
_src = open(H, encoding='utf-8').read()
_L = ['\tout->X = (A[0][0] * v->X + A[1][0] * v->Y + A[2][0] * v->Z);',
      '\tout->Y = (A[0][1] * v->X + A[1][1] * v->Y + A[2][1] * v->Z);',
      '\tout->Z = (A[0][2] * v->X + A[1][2] * v->Y + A[2][2] * v->Z);']
OLD = '\n'.join(_L) + '\n'
assert _src.count(OLD) == 1

def _mk(rows):
    out = []
    for i, line in enumerate(_L):
        for k in rows.get(i, ()):
            line = line.replace('v->' + 'XYZ'[k], '(*v)[%d]' % k)
        out.append(line)
    return '\n'.join(out) + '\n'

HFORMS = {
    'hdr_all': [(H, OLD, _mk({0: (0, 1, 2), 1: (0, 1, 2), 2: (0, 1, 2)}))],
    'hdr_yz0': [(H, OLD, _mk({1: (0,), 2: (0,)}))],
    'hdr_yz': [(H, OLD, _mk({1: (0, 1, 2), 2: (0, 1, 2)}))],
    'hdr_x': [(H, OLD, _mk({0: (0, 1, 2)}))],
    'hdr_z': [(H, OLD, _mk({2: (0, 1, 2)}))],
    'hdr_x01': [(H, OLD, _mk({0: (0, 1)}))],
    'hdr_y': [(H, OLD, _mk({1: (0, 1, 2)}))],
}
