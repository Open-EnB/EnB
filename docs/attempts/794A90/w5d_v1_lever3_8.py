HYPOTHESIS = '0x794A90 masked 9 (the rotated.Z copy into tangent1 two rows late; the tail registers): night 2026-11-28 lever 3 (first-definition order: initialise at the declaration; by-value result vs out-parameter) and lever 8 (Set_X/Y/Z_Translation stores sink)'
FILE = 'app/client/camctrl_pland.cpp'
SYMBOL = 'PLandCameraControllerClass::Unknown_794A90'
ADDRESS = 0x794A90

GT = '\tend_pos = ship_tm.Get_Translation();\n'
ST = '\tship_tm.Set_Translation(Vector3(0.0f, 0.0f, 0.0f));\n'
RO = '\tVector3 rotated = Unknown_Rotate(ship_tm, tangent1); tangent1 = rotated;'
NO = '\tVector3 normalized = rotated; normalized.Normalize();'
UP = '\tup_dir = ship_tm * up_dir;\n'
TX = '\ttangent1.X = speed_fwd;\n'
src = open(FILE, encoding='utf-8').read()
a = src.index('void PLandCameraControllerClass::Unknown_794A90(')
b = src.index('\n}\n', a)
FN = src[a:b]
for x in (GT, ST, RO, NO, UP, TX):
    assert FN.count(x) == 1, x

FORMS = {
    'gt_out': [(GT, '\tship_tm.Get_Translation(&end_pos);\n')],
    'st_xyz': [(ST, '\tship_tm.Set_X_Translation(0.0f); ship_tm.Set_Y_Translation(0.0f); ship_tm.Set_Z_Translation(0.0f);\n')],
    'st_zyx': [(ST, '\tship_tm.Set_Z_Translation(0.0f); ship_tm.Set_Y_Translation(0.0f); ship_tm.Set_X_Translation(0.0f);\n')],
    'ro_ctor': [(RO, '\tVector3 rotated(Unknown_Rotate(ship_tm, tangent1)); tangent1 = rotated;')],
    'ro_assign': [(RO, '\tVector3 rotated; rotated = Unknown_Rotate(ship_tm, tangent1); tangent1 = rotated;')],
    'no_init': [(NO, '\tVector3 normalized(rotated); normalized.Normalize();')],
    'no_free': [(NO, '\tVector3 normalized = Normalize(rotated);')],
    'up_out': [(UP, '\tMatrix3D::Transform_Vector(ship_tm, up_dir, &up_dir);\n')],
    'up_tmp': [(UP, '\t{ Vector3 tmp = ship_tm * up_dir; up_dir = tmp; }\n')],
    'gt_out_st': [(GT, '\tship_tm.Get_Translation(&end_pos);\n'), (ST, '\tship_tm.Set_X_Translation(0.0f); ship_tm.Set_Y_Translation(0.0f); ship_tm.Set_Z_Translation(0.0f);\n')],
}
