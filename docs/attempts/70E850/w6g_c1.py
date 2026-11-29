HYPOTHESIS = '0x70E850 X row (night lever 3 asked; W5d indexed layer residue 2): in enbscene 0x75FB00 the x87 sum orders follow a class-symbol count (unused Vector3 locals at the end move them, frame kept); diagnostic sweep of that count 0-9 with EA Inverse_Transform_Vector and with the W5d indexed layer'
FILE = 'app/client/co_subtypes.cpp'
SYMBOL = 'Unknown70E5A0Class::Unknown_20'
ADDRESS = 0x70E850

LO = '\tVector3 local;\n\tMatrix3D::Inverse_Transform_Vector(base, target_pos, &local);\n'
HD = '// 0x70E850\nvoid Unknown70E5A0Class::Unknown_20()\n'
END = '\t\t}\n\t}\n}\n\n/*\n** Notes\n'
src = open(FILE, encoding='utf-8').read()
for x in (LO, HD, END):
    assert src.count(x) == 1, x

ALIAS = 'Vector3 tmp; Vector3 * v; if (out == &in) { tmp = in; v = &tmp; } else { v = (Vector3 *)&in; } '
T = '(*v)'
IRV = ('static __forceinline void W5d_IRV(const Matrix3D & A, const Vector3 & in, Vector3 * out) { ' + ALIAS +
       'out->X = (A[0][0] * %s[0] + A[1][0] * %s[1] + A[2][0] * %s[2]); ' % (T, T, T) +
       'out->Y = (A[0][1] * %s[0] + A[1][1] * %s[1] + A[2][1] * %s[2]); ' % (T, T, T) +
       'out->Z = (A[0][2] * %s[0] + A[1][2] * %s[1] + A[2][2] * %s[2]); ' % (T, T, T) + '}\n')
ITV = ('static __forceinline void W5d_ITV(const Matrix3D & A, const Vector3 & in, Vector3 * out) { ' + ALIAS +
       'Vector3 diff(v->X - A[0][3], v->Y - A[1][3], v->Z - A[2][3]); W5d_IRV(A, diff, out); }\n')
IX = [(HD, IRV + ITV + HD), (LO, '\tVector3 local;\n\tW5d_ITV(base, target_pos, &local);\n')]


def endf(n):
    if n == 0:
        return []
    return [(END, '\t\t}\n\t}\n\t' + ' '.join('Vector3 w%d;' % i for i in range(n)) + '\n}\n\n/*\n** Notes\n')]


FORMS = {}
for n in range(0, 10):
    if n:
        FORMS['ea_n%d' % n] = endf(n)
    FORMS['ix_n%d' % n] = endf(n) + IX
