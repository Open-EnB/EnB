HYPOTHESIS = '0x70E850 residue 10, diagnostic round 3: the term order of each inverse rotation row follows the access spelling of its diff terms (v->X vs (*v)[0]); two forceinline layers as EA (transform -> rotate), the spelling swept per row (X row, Y/Z rows): 8 x 8 forms'
FILE = 'app/client/co_subtypes.cpp'
SYMBOL = 'Unknown70E5A0Class::Unknown_20'
ADDRESS = 0x70E850

LO = '\tVector3 local;\n\tMatrix3D::Inverse_Transform_Vector(base, target_pos, &local);\n'
HD = '// 0x70E850\nvoid Unknown70E5A0Class::Unknown_20()\n'
src = open(FILE, encoding='utf-8').read()
for x in (LO, HD):
    assert src.count(x) == 1, x

CALL = '\tVector3 local;\n\tW5d_ITV(base, target_pos, &local);\n'

ALIAS = 'Vector3 tmp; Vector3 * v; if (out == &in) { tmp = in; v = &tmp; } else { v = (Vector3 *)&in; } '
ITV = ('static __forceinline void W5d_ITV(const Matrix3D & A, const Vector3 & in, Vector3 * out) { ' + ALIAS +
       'Vector3 diff(v->X - A[0][3], v->Y - A[1][3], v->Z - A[2][3]); W5d_IRV(A, diff, out); }\n')

def term(mask, i):
    return '(*v)[%d]' % i if mask & (1 << i) else 'v->' + 'XYZ'[i]

def row(r, mask):
    return 'out->%s = (A[0][%d] * %s + A[1][%d] * %s + A[2][%d] * %s); ' % ('XYZ'[r], r, term(mask, 0), r, term(mask, 1), r, term(mask, 2))

def irv(mx, myz):
    return ('static __forceinline void W5d_IRV(const Matrix3D & A, const Vector3 & in, Vector3 * out) { ' + ALIAS +
            row(0, mx) + row(1, myz) + row(2, myz) + '}\n')

FORMS = {}
for mx in range(8):
    for myz in range(8):
        FORMS['x%d_yz%d' % (mx, myz)] = [(HD, irv(mx, myz) + ITV + HD), (LO, CALL)]
