HYPOTHESIS = '0x713670 residue 6 (x87 operand order a*c + b*s in the inlined Rotate_Z(angle)): night 2026-11-28 lever 3 (VC6 loads first the operand whose first definition is later: move angle / dt / transform definitions; by-value vs out-parameter) and lever 8 (an identity local Matrix3D(true))'
FILE = 'app/client/extrap.cpp'
SYMBOL = 'Unknown713520Class::Unknown_1C'
ADDRESS = 0x713670

DT = '\tfloat dt = (float)(time - Time);\n'
CE = '\tVector3 center(0.0f, 0.0f, 0.0f);\n'
PT = '\tVector3 point(0.0f, 0.0f, 0.0f);\n'
ID = '\tMatrix3D transform = Matrix3D::Identity;\n'
AN = '\t\t\tfloat angle = dt * OrbitRate + OrbitAngle;\n'
OB = '\t\tClientObjectClass *object;\n'
CC = '\t\t\tcenter = object->PositionalState->Unknown_1C(time);\n'
TR = '\t\t\ttransform.Translate(center);\n'
GT = '\t\t\tpoint = transform.Get_Translation();\n'
src = open(FILE, encoding='utf-8').read()
a = src.index('void Unknown713520Class::Unknown_1C(')
b = src.index('\n}\n', a)
FN = src[a:b]
for x in (DT, CE, PT, ID, AN, OB, CC, TR, GT):
    assert FN.count(x) == 1, x

FORMS = {
    # lever 8: identity local
    'idtrue': [(ID, '\tMatrix3D transform(true);\n')],
    # lever 3: angle defined earlier (initialised at its declaration)
    'an_top': [(AN, ''), (DT, DT + '\tfloat angle = dt * OrbitRate + OrbitAngle;\n')],
    'an_obj': [(AN, ''), (OB, OB + '\t\tfloat angle = dt * OrbitRate + OrbitAngle;\n')],
    'an_cc': [(AN + TR, TR), (CC, '\t\t\tfloat angle = dt * OrbitRate + OrbitAngle;\n' + CC)],
    # lever 3: transform defined after the angle / first
    'id_first': [(ID, ''), (DT, ID + DT)],
    'id_after_dt': [(ID, ''), (DT, DT + ID)],
    'idtrue_first': [(ID, ''), (DT, '\tMatrix3D transform(true);\n' + DT)],
    # by-value result vs out-parameter
    'gt_out': [(GT, '\t\t\ttransform.Get_Translation(&point);\n')],
    'gt_idtrue': [(ID, '\tMatrix3D transform(true);\n'), (GT, '\t\t\ttransform.Get_Translation(&point);\n')],
    # dt defined later
    'dt_after': [(DT, ''), (ID, ID + DT)],
}
