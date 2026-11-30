HYPOTHESIS = '0x70E850 from v4/v5 (indexed rotate layer, residue 2: the X row loads y, x, z where the client z, x, y): night 2026-11-28 lever 3 on the diff terms (the operand defined later loads first): diff components defined by statements / float locals in each order'
FILE = 'app/client/co_subtypes.cpp'
SYMBOL = 'Unknown70E5A0Class::Unknown_20'
ADDRESS = 0x70E850
import itertools

LO = '\tVector3 local;\n\tMatrix3D::Inverse_Transform_Vector(base, target_pos, &local);\n'
HD = '// 0x70E850\nvoid Unknown70E5A0Class::Unknown_20()\n'
src = open(FILE, encoding='utf-8').read()
for x in (LO, HD):
    assert src.count(x) == 1, x

CALL = '\tVector3 local;\n\tW5d_ITV(base, target_pos, &local);\n'
ALIAS = 'Vector3 tmp; Vector3 * v; if (out == &in) { tmp = in; v = &tmp; } else { v = (Vector3 *)&in; } '
T = '(*v)'
IRV = ('static __forceinline void W5d_IRV(const Matrix3D & A, const Vector3 & in, Vector3 * out) { ' + ALIAS +
       'out->X = (A[0][0] * %s[0] + A[1][0] * %s[1] + A[2][0] * %s[2]); ' % (T, T, T) +
       'out->Y = (A[0][1] * %s[0] + A[1][1] * %s[1] + A[2][1] * %s[2]); ' % (T, T, T) +
       'out->Z = (A[0][2] * %s[0] + A[1][2] * %s[1] + A[2][2] * %s[2]); ' % (T, T, T) + '}\n')

def itv(diffsrc):
    return ('static __forceinline void W5d_ITV(const Matrix3D & A, const Vector3 & in, Vector3 * out) { ' + ALIAS +
            diffsrc + ' W5d_IRV(A, diff, out); }\n')

FORMS = {'ctl': [(HD, IRV + itv('Vector3 diff(v->X - A[0][3], v->Y - A[1][3], v->Z - A[2][3]);') + HD), (LO, CALL)]}
for perm in itertools.permutations(range(3)):
    name = ''.join('xyz'[i] for i in perm)
    stm = ' '.join('diff.%s = v->%s - A[%d][3];' % ('XYZ'[i], 'XYZ'[i], i) for i in perm)
    FORMS['set_' + name] = [(HD, IRV + itv('Vector3 diff; ' + stm) + HD), (LO, CALL)]
    fl = ' '.join('float d%s = v->%s - A[%d][3];' % ('xyz'[i], 'XYZ'[i], i) for i in perm)
    FORMS['fl_' + name] = [(HD, IRV + itv(fl + ' Vector3 diff(dx, dy, dz);') + HD), (LO, CALL)]
