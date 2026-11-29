HYPOTHESIS = '0x70E850 X row (night levers 3, 11; enbscene 0x75FB00 tonight: the x87 sum orders are a tie-break moved by class-symbol / inline-expansion counts): legit expansion-count draws that keep the code (z by the out-parameter Cross_Product, the zero translation as a named local, the aim built in place), each with EA Inverse_Transform_Vector and with the W5d indexed layer'
FILE = 'app/client/co_subtypes.cpp'
SYMBOL = 'Unknown70E5A0Class::Unknown_20'
ADDRESS = 0x70E850

exec(open('.work/W6g/c1.py', encoding='utf-8').read().split('FORMS = {}')[0])

ZC = '\tVector3 z_axis = Vector3::Cross_Product(dir, y_axis);\n'
AIM = '\tMatrix3D aim;\n\taim = Matrix3D(dir, y_axis, z_axis, Vector3(0.0f, 0.0f, 0.0f));\n'
for x in (ZC, AIM):
    assert src.count(x) == 1, x
KN = {
    'zc': [(ZC, '\tVector3 z_axis;\n\tVector3::Cross_Product(dir, y_axis, &z_axis);\n')],
    'zero': [(AIM, '\tVector3 zero(0.0f, 0.0f, 0.0f);\n\tMatrix3D aim;\n\taim = Matrix3D(dir, y_axis, z_axis, zero);\n')],
    'zc_zero': [(ZC, '\tVector3 z_axis;\n\tVector3::Cross_Product(dir, y_axis, &z_axis);\n'),
                (AIM, '\tVector3 zero(0.0f, 0.0f, 0.0f);\n\tMatrix3D aim;\n\taim = Matrix3D(dir, y_axis, z_axis, zero);\n')],
}
FORMS = {}
for kn, kh in KN.items():
    FORMS['ea_' + kn] = list(kh)
    FORMS['ix_' + kn] = kh + IX
    for n in (1, 2):
        FORMS['ix_%s_%d' % (kn, n)] = kh + IX + endf(n)
FORMS['ix'] = list(IX)
