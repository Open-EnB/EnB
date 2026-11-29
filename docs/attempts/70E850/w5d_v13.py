HYPOTHESIS = '0x70E850: the two partial flips combined: the indexed rotate layer (v6 ctl, residue 2, X row y, x, z) reached through the by-value wrapper (v11 w_vala, residue 5, X row x, z, y), and the indexed header form through the wrapper'
FILE = 'app/client/co_subtypes.cpp'
SYMBOL = 'Unknown70E5A0Class::Unknown_20'
ADDRESS = 0x70E850

LO = '\tVector3 local;\n\tMatrix3D::Inverse_Transform_Vector(base, target_pos, &local);\n'
HD = '// 0x70E850\nvoid Unknown70E5A0Class::Unknown_20()\n'
src = open(FILE, encoding='utf-8').read()
for x in (LO, HD):
    assert src.count(x) == 1, x

ALIAS = 'Vector3 tmp; Vector3 * v; if (out == &in) { tmp = in; v = &tmp; } else { v = (Vector3 *)&in; } '
T = '(*v)'
IRV = ('static __forceinline void W5d_IRV(const Matrix3D & A, const Vector3 & in, Vector3 * out) { ' + ALIAS +
       'out->X = (A[0][0] * %s[0] + A[1][0] * %s[1] + A[2][0] * %s[2]); ' % (T, T, T) +
       'out->Y = (A[0][1] * %s[0] + A[1][1] * %s[1] + A[2][1] * %s[2]); ' % (T, T, T) +
       'out->Z = (A[0][2] * %s[0] + A[1][2] * %s[1] + A[2][2] * %s[2]); ' % (T, T, T) + '}\n')
ITV = ('static __forceinline void W5d_ITV(const Matrix3D & A, const Vector3 & in, Vector3 * out) { ' + ALIAS +
       'Vector3 diff(v->X - A[0][3], v->Y - A[1][3], v->Z - A[2][3]); W5d_IRV(A, diff, out); }\n')
VAL = 'static inline Vector3 W5d_Inv(const Matrix3D & tm, const Vector3 & in) { Vector3 out; %s(tm, in, &out); return out; }\n'
C_VALA = '\tVector3 local;\n\tlocal = W5d_Inv(base, target_pos);\n'
C_VALI = '\tVector3 local = W5d_Inv(base, target_pos);\n'

exec(open('.work/W5d/hdr2.py', encoding='utf-8').read())
FORMS = {
    'idx_vala': [(HD, IRV + ITV + VAL % 'W5d_ITV' + HD), (LO, C_VALA)],
    'idx_vali': [(HD, IRV + ITV + VAL % 'W5d_ITV' + HD), (LO, C_VALI)],
    'hdr_vala': HFORMS['hdr_all'] + [(HD, VAL % 'Matrix3D::Inverse_Transform_Vector' + HD), (LO, C_VALA)],
    'idx_vala_f': [(HD, IRV + ITV + (VAL % 'W5d_ITV').replace('static inline', 'static __forceinline') + HD), (LO, C_VALA)],
}
