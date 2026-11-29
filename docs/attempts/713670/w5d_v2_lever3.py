HYPOTHESIS = '0x713670 residue 6 round 2 of the night: night 2026-11-28 lever 3 (first-definition order) on the angle and dt definitions, lever 2 (a block-scoped alias reading the member) on the rotated matrix'
FILE = 'app/client/extrap.cpp'
SYMBOL = 'Unknown713520Class::Unknown_1C'
ADDRESS = 0x713670

DT = '\tfloat dt = (float)(time - Time);\n'
AN = '\t\t\tfloat angle = dt * OrbitRate + OrbitAngle;\n'
OB = '\t\tClientObjectClass *object;\n'
RZ = '\t\t\ttransform.Rotate_Z(angle);\n'
TR = '\t\t\ttransform.Translate(center);\n'
src = open(FILE, encoding='utf-8').read()
a = src.index('void Unknown713520Class::Unknown_1C(')
b = src.index('\n}\n', a)
FN = src[a:b]
for x in (DT, AN, OB, RZ, TR):
    assert FN.count(x) == 1, x

FORMS = {
    'an_split': [(AN, '\t\t\tfloat angle; angle = dt * OrbitRate + OrbitAngle;\n')],
    'an_decl_obj': [(AN, '\t\t\tangle = dt * OrbitRate + OrbitAngle;\n'), (OB, OB + '\t\tfloat angle;\n')],
    'an_prod': [(AN, '\t\t\tfloat angle = OrbitRate * dt + OrbitAngle;\n')],
    'dt_const': [(DT, '\tconst float dt = (float)(time - Time);\n')],
    'dt_split': [(DT, '\tfloat dt; dt = (float)(time - Time);\n')],
    'rz_ref': [(RZ, '\t\t\t{ Matrix3D &m = transform; m.Rotate_Z(angle); }\n')],
    'rz_ptr': [(RZ, '\t\t\t{ Matrix3D *m = &transform; m->Rotate_Z(angle); }\n')],
    'tr_ref': [(TR + RZ, '\t\t\t{ Matrix3D &m = transform; m.Translate(center); m.Rotate_Z(angle); }\n')],
}
