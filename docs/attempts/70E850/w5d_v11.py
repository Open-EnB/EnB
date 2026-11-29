HYPOTHESIS = '0x70E850: the flip seen with an extra operator[] inside Inverse_Rotate_Vector is a nesting-depth effect, so the client reached EA Inverse_Transform_Vector through one more inline layer (an app-side helper, as camctrl_pland.cpp Unknown_Rotate): one-line wrappers, by value (night 2026-11-28 lever 3: by-value result vs out-parameter) or out-parameter'
FILE = 'app/client/co_subtypes.cpp'
SYMBOL = 'Unknown70E5A0Class::Unknown_20'
ADDRESS = 0x70E850

LO = '\tVector3 local;\n\tMatrix3D::Inverse_Transform_Vector(base, target_pos, &local);\n'
HD = '// 0x70E850\nvoid Unknown70E5A0Class::Unknown_20()\n'
DI = '\tVector3 dir = Normalize(local);\n'
src = open(FILE, encoding='utf-8').read()
for x in (LO, HD, DI):
    assert src.count(x) == 1, x

W_OUT = 'static inline void W5d_Inv(const Matrix3D & tm, const Vector3 & in, Vector3 * out) { Matrix3D::Inverse_Transform_Vector(tm, in, out); }\n'
W_OUTF = W_OUT.replace('static inline', 'static __forceinline')
W_VAL = 'static inline Vector3 W5d_Inv(const Matrix3D & tm, const Vector3 & in) { Vector3 out; Matrix3D::Inverse_Transform_Vector(tm, in, &out); return out; }\n'
W_VALF = W_VAL.replace('static inline', 'static __forceinline')
W_VAL2 = 'static inline Vector3 W5d_Inv(const Matrix3D & tm, const Vector3 & in) { Vector3 out; W5d_Inv0(tm, in, &out); return out; }\n'
W_OUT0 = 'static inline void W5d_Inv0(const Matrix3D & tm, const Vector3 & in, Vector3 * out) { Matrix3D::Inverse_Transform_Vector(tm, in, out); }\n'
W_REF = 'static inline void W5d_Inv(const Matrix3D & tm, const Vector3 & in, Vector3 & out) { Matrix3D::Inverse_Transform_Vector(tm, in, &out); }\n'

C_OUT = '\tVector3 local;\n\tW5d_Inv(base, target_pos, &local);\n'
C_VAL = '\tVector3 local = W5d_Inv(base, target_pos);\n'
C_VALA = '\tVector3 local;\n\tlocal = W5d_Inv(base, target_pos);\n'
C_REF = '\tVector3 local;\n\tW5d_Inv(base, target_pos, local);\n'

FORMS = {
    'w_out': [(HD, W_OUT + HD), (LO, C_OUT)],
    'w_outf': [(HD, W_OUTF + HD), (LO, C_OUT)],
    'w_val': [(HD, W_VAL + HD), (LO, C_VAL)],
    'w_valf': [(HD, W_VALF + HD), (LO, C_VAL)],
    'w_vala': [(HD, W_VAL + HD), (LO, C_VALA)],
    'w_val2': [(HD, W_OUT0 + W_VAL2 + HD), (LO, C_VAL)],
    'w_ref': [(HD, W_REF + HD), (LO, C_REF)],
    'w_out2': [(HD, W_OUT0 + W_OUT.replace('Matrix3D::Inverse_Transform_Vector', 'W5d_Inv0') + HD), (LO, C_OUT)],
    'w_val_dir': [(HD, W_VAL + HD), (LO + DI, '\tVector3 dir = Normalize(W5d_Inv(base, target_pos));\n')],
}
