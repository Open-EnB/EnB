# ---- b1
HYPOTHESIS = ('N16 batch 1 on 0x79BFC0 (r8: the client evaluates -dir.Y before the translation copy and holds it on the '
              'x87): lever (1) N2 definition order: the one extra definition B15 found (named unused value) stands for '
              'a live one; -dir.Y defined as a scalar before pos with the value local dropped; the X axis read through '
              "WW3D's Get_X_Vector (by value / out-param) with Z cleared (lever 4)")
FILE = 'app/client/cammod_chase.cpp'
SYMBOL = ''
ADDRESS = 0x79BFC0
VAL_OLD = '\tfloat value = Unknown24.Get_Value((float)WW3D::Get_Frame_Time());\n'
VAL_NO = (VAL_OLD, '\tUnknown24.Get_Value((float)WW3D::Get_Frame_Time());\n')
DIR = '\t\tVector3 dir(tm[0][0], tm[1][0], 0.0f);\n'
POS = '\t\tVector3 pos = tm.Get_Translation();\n'
SET = '\t\ttm.Set(dir.X, -dir.Y, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);\n'
SETNY = '\t\ttm.Set(dir.X, ny, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);\n'
FORMS = {
    'noval': [VAL_NO],
    'noval_ny_before': [VAL_NO, (POS + SET, '\t\tfloat ny = -dir.Y;\n' + POS + SETNY.replace('\t\t', '', 1).join(['', '']) if False else '\t\tfloat ny = -dir.Y; Vector3 pos = tm.Get_Translation();\n' + SETNY)],
    'noval_ny_after': [VAL_NO, (POS + SET, '\t\tVector3 pos = tm.Get_Translation(); float ny = -dir.Y;\n' + SETNY)],
    'noval_ny_decl_top': [VAL_NO, (DIR, '\t\tfloat ny; Vector3 dir(tm[0][0], tm[1][0], 0.0f);\n'),
                          (POS + SET, '\t\tny = -dir.Y; Vector3 pos = tm.Get_Translation();\n' + SETNY)],
    'xvec': [(DIR, '\t\tVector3 dir = tm.Get_X_Vector(); dir.Z = 0.0f;\n')],
    'xvec_ptr': [(DIR, '\t\tVector3 dir; tm.Get_X_Vector(&dir); dir.Z = 0.0f;\n')],
    'noval_xvec': [VAL_NO, (DIR, '\t\tVector3 dir = tm.Get_X_Vector(); dir.Z = 0.0f;\n')],
    'noval_xvec_ptr': [VAL_NO, (DIR, '\t\tVector3 dir; tm.Get_X_Vector(&dir); dir.Z = 0.0f;\n')],
    'xvec_ny': [VAL_NO, (DIR, '\t\tVector3 dir = tm.Get_X_Vector(); dir.Z = 0.0f;\n'),
                (POS + SET, '\t\tfloat ny = -dir.Y; Vector3 pos = tm.Get_Translation();\n' + SETNY)],
}
# ---- b2
HYPOTHESIS = ('N16 batch 2 on 0x79BFC0 (r8): the Vector3 overload Set(x, y, z, pos) as WW3D writes it (const Vector3 & '
              'params, lever 4) with only some axes named, looking for N29\'s untried frame-neutral y; lever (1): which '
              'Vector3 is defined after which (definition order of y / pos)')
FILE = 'app/client/cammod_chase.cpp'
SYMBOL = ''
ADDRESS = 0x79BFC0
OLD = ('\t\tVector3 pos = tm.Get_Translation();\n'
       '\t\ttm.Set(dir.X, -dir.Y, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);\n')
def S(a, b):
    return [(OLD, '\t\t' + a + '\n\t\t' + b + '\n')]
Y = 'Vector3 y(-dir.Y, dir.X, 0.0f);'
Z = 'Vector3 z(0.0f, 0.0f, 1.0f);'
P = 'Vector3 pos = tm.Get_Translation();'
YT = 'Vector3(-dir.Y, dir.X, 0.0f)'
ZT = 'Vector3(0.0f, 0.0f, 1.0f)'
GT = 'tm.Get_Translation()'
FORMS = {
    'v_named_ctl': S(Y + ' ' + Z, 'tm.Set(dir, y, z, ' + GT + ');'),
    'y_only': S(Y, 'tm.Set(dir, y, ' + ZT + ', ' + GT + ');'),
    'z_only': S(Z, 'tm.Set(dir, ' + YT + ', z, ' + GT + ');'),
    'y_pos': S(Y + ' ' + P, 'tm.Set(dir, y, ' + ZT + ', pos);'),
    'pos_y': S(P + ' ' + Y, 'tm.Set(dir, y, ' + ZT + ', pos);'),
    'y_pos12': S(Y + ' ' + P, 'tm.Set(dir.X, y.X, 0.0f, pos.X, dir.Y, y.Y, 0.0f, pos.Y, dir.Z, y.Z, 1.0f, pos.Z);'),
    'pos_y12': S(P + ' ' + Y, 'tm.Set(dir.X, y.X, 0.0f, pos.X, dir.Y, y.Y, 0.0f, pos.Y, dir.Z, y.Z, 1.0f, pos.Z);'),
    'y12_get': S(Y, 'tm.Set(dir.X, y.X, 0.0f, tm[0][3], dir.Y, y.Y, 0.0f, tm[1][3], dir.Z, y.Z, 1.0f, tm[2][3]);'),
    'z_pos': S(Z + ' ' + P, 'tm.Set(dir, ' + YT + ', z, pos);'),
}
# ---- b3
HYPOTHESIS = ('N16 batch 3 on 0x79BFC0: b2 found named y / z axes (defined before the translation) put -dir.Y first as '
              'the client (r8 masked 4 -> 2) but keep y.Y in a frame slot (frame +0xC) and break r7 (definition count, '
              'lever 1). Forms: the unused value local dropped (count), the axes in other definition orders, 12-float Set')
FILE = 'app/client/cammod_chase.cpp'
SYMBOL = ''
ADDRESS = 0x79BFC0
VAL_OLD = '\tfloat value = Unknown24.Get_Value((float)WW3D::Get_Frame_Time());\n'
VAL_NO = (VAL_OLD, '\tUnknown24.Get_Value((float)WW3D::Get_Frame_Time());\n')
OLD = ('\t\tVector3 pos = tm.Get_Translation();\n'
       '\t\ttm.Set(dir.X, -dir.Y, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);\n')
def S(a, b):
    return (OLD, '\t\t' + a + '\n\t\t' + b + '\n')
Y = 'Vector3 y(-dir.Y, dir.X, 0.0f);'
Z = 'Vector3 z(0.0f, 0.0f, 1.0f);'
P = 'Vector3 pos = tm.Get_Translation();'
GT = 'tm.Get_Translation()'
FORMS = {
    'ctl': [S(Y + ' ' + Z, 'tm.Set(dir, y, z, ' + GT + ');')],
    'noval_yz': [VAL_NO, S(Y + ' ' + Z, 'tm.Set(dir, y, z, ' + GT + ');')],
    'noval_zy': [VAL_NO, S(Z + ' ' + Y, 'tm.Set(dir, y, z, ' + GT + ');')],
    'zy': [S(Z + ' ' + Y, 'tm.Set(dir, y, z, ' + GT + ');')],
    'yz_pos': [S(Y + ' ' + Z + ' ' + P, 'tm.Set(dir, y, z, pos);')],
    'noval_yz_pos': [VAL_NO, S(Y + ' ' + Z + ' ' + P, 'tm.Set(dir, y, z, pos);')],
    'yz_pos12': [S(Y + ' ' + Z + ' ' + P, 'tm.Set(dir.X, y.X, z.X, pos.X, dir.Y, y.Y, z.Y, pos.Y, dir.Z, y.Z, z.Z, pos.Z);')],
    'noval_yz_ctor': [VAL_NO, S(Y + ' ' + Z, 'tm = Matrix3D(dir, y, z, ' + GT + ');')],
    'yz_ctor': [S(Y + ' ' + Z, 'tm = Matrix3D(dir, y, z, ' + GT + ');')],
}
# ---- b4
HYPOTHESIS = ('N16 batch 4 on 0x79BFC0: with named axes (b2/b3) -dir.Y comes first as the client but y.Y (= dir.X) keeps '
              'a frame home where the client reads dir.X directly; const locals (lever 3: const access flips inlined '
              'code) or a reference-bound temporary may let VC6 forward y.Y; noval variants for r7 (definition count)')
FILE = 'app/client/cammod_chase.cpp'
SYMBOL = ''
ADDRESS = 0x79BFC0
VAL_OLD = '\tfloat value = Unknown24.Get_Value((float)WW3D::Get_Frame_Time());\n'
VAL_NO = (VAL_OLD, '\tUnknown24.Get_Value((float)WW3D::Get_Frame_Time());\n')
OLD = ('\t\tVector3 pos = tm.Get_Translation();\n'
       '\t\ttm.Set(dir.X, -dir.Y, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);\n')
def S(a, b):
    return (OLD, '\t\t' + a + '\n\t\t' + b + '\n')
GT = 'tm.Get_Translation()'
FORMS = {
    'cy_cz': [S('const Vector3 y(-dir.Y, dir.X, 0.0f); const Vector3 z(0.0f, 0.0f, 1.0f);', 'tm.Set(dir, y, z, ' + GT + ');')],
    'cy_z': [S('const Vector3 y(-dir.Y, dir.X, 0.0f); Vector3 z(0.0f, 0.0f, 1.0f);', 'tm.Set(dir, y, z, ' + GT + ');')],
    'refy_refz': [S('const Vector3 &y = Vector3(-dir.Y, dir.X, 0.0f); const Vector3 &z = Vector3(0.0f, 0.0f, 1.0f);', 'tm.Set(dir, y, z, ' + GT + ');')],
    'cy_pos12': [S('const Vector3 y(-dir.Y, dir.X, 0.0f); const Vector3 pos = tm.Get_Translation();',
                   'tm.Set(dir.X, y.X, 0.0f, pos.X, dir.Y, y.Y, 0.0f, pos.Y, dir.Z, y.Z, 1.0f, pos.Z);')],
    'cy_pos12b': [S('const Vector3 y(-dir.Y, dir.X, 0.0f); Vector3 pos = tm.Get_Translation();',
                   'tm.Set(dir.X, y.X, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);')],
    'noval_cy_cz': [VAL_NO, S('const Vector3 y(-dir.Y, dir.X, 0.0f); const Vector3 z(0.0f, 0.0f, 1.0f);', 'tm.Set(dir, y, z, ' + GT + ');')],
    'yset_z': [S('Vector3 y; y.Set(-dir.Y, dir.X, 0.0f); Vector3 z(0.0f, 0.0f, 1.0f);', 'tm.Set(dir, y, z, ' + GT + ');')],
    'cross': [S('Vector3 z(0.0f, 0.0f, 1.0f); Vector3 y = Vector3::Cross_Product(z, dir);', 'tm.Set(dir, y, z, ' + GT + ');')],
}
# ---- b5
HYPOTHESIS = ('N16 batch 5 on 0x79BFC0: b4 exact with a const Vector3 y(-dir.Y, dir.X, 0) defined before the translation '
              'copy and only y.X read (lever 1 definition order + lever 3 const). Which part is the client\'s: a const '
              'scalar, every y field read, the unused value local (B15) still needed')
FILE = 'app/client/cammod_chase.cpp'
SYMBOL = ''
ADDRESS = 0x79BFC0
VAL_OLD = '\tfloat value = Unknown24.Get_Value((float)WW3D::Get_Frame_Time());\n'
VAL_NO = (VAL_OLD, '\tUnknown24.Get_Value((float)WW3D::Get_Frame_Time());\n')
OLD = ('\t\tVector3 pos = tm.Get_Translation();\n'
       '\t\ttm.Set(dir.X, -dir.Y, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);\n')
def S(a, b):
    return (OLD, '\t\t' + a + '\n\t\t' + b + '\n')
P = 'Vector3 pos = tm.Get_Translation();'
CY = 'const Vector3 y(-dir.Y, dir.X, 0.0f);'
SETX = 'tm.Set(dir.X, y.X, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);'
SETALL = 'tm.Set(dir.X, y.X, 0.0f, pos.X, dir.Y, y.Y, 0.0f, pos.Y, dir.Z, y.Z, 1.0f, pos.Z);'
FORMS = {
    'exact_ctl': [S(CY + ' ' + P, SETX)],
    'noval_cy': [VAL_NO, S(CY + ' ' + P, SETX)],
    'cy_all': [S(CY + ' ' + P, SETALL)],
    'noval_cy_all': [VAL_NO, S(CY + ' ' + P, SETALL)],
    'cny': [S('const float ny = -dir.Y; ' + P, SETX.replace('y.X', 'ny'))],
    'noval_cny': [VAL_NO, S('const float ny = -dir.Y; ' + P, SETX.replace('y.X', 'ny'))],
    'cy_vset': [S(CY + ' ' + P, 'tm.Set(dir, y, Vector3(0.0f, 0.0f, 1.0f), pos);')],
    'noval_cy_vset': [VAL_NO, S(CY + ' ' + P, 'tm.Set(dir, y, Vector3(0.0f, 0.0f, 1.0f), pos);')],
    'y_nc_all': [S('Vector3 y(-dir.Y, dir.X, 0.0f); ' + P, SETALL)],
}
# ---- b6
HYPOTHESIS = 'N16 batch 6 on 0x79BFC0: control for the b4/b5 exact form: is const the lever (non-const y, only y.X read)'
FILE = 'app/client/cammod_chase.cpp'
SYMBOL = ''
ADDRESS = 0x79BFC0
OLD = ('\t\tVector3 pos = tm.Get_Translation();\n'
       '\t\ttm.Set(dir.X, -dir.Y, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);\n')
def S(a, b):
    return (OLD, '\t\t' + a + '\n\t\t' + b + '\n')
P = 'Vector3 pos = tm.Get_Translation();'
SETX = 'tm.Set(dir.X, y.X, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);'
FORMS = {
    'y_nc_x': [S('Vector3 y(-dir.Y, dir.X, 0.0f); ' + P, SETX)],
    'cy_after_pos': [S(P + ' const Vector3 y(-dir.Y, dir.X, 0.0f);', SETX)],
}
