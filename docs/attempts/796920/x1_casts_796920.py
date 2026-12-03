HYPOTHESIS = ('X1 0x796920 batch 1 (F2 lever: 80-instruction scheduler pieces from the block label; an integer instruction '
              'is hoisted only inside its piece): the bounding-box push (0x796B58), the Unknown_28 push (0x796CBF) and two '
              'more moves sit a few rows late, so the retry body lacks pre-schedule instructions. Probes: k member stores '
              'after ++i (measurement only); real forms: (float) casts on the pitch / yaw products and sums, the direction '
              'through Matrix3D::Transform_Vector, the sweep sum')
FILE = 'app/client/camctrl_takeoff.cpp'
SYMBOL = 'TakeoffCameraControllerClass::Unknown_796920'
ADDRESS = 0x796920

PI = '\t\t++i; float pitch = The_Camera_Random.Get_Float() * 30.0f; pitch += 30.0f; pitch *= (WWMATH_PI / 180.0f);\n'
YAW = '\t\tfloat yaw = (The_Camera_Random.Get_Float() * 315.0f + 45.0f) * (WWMATH_PI / 180.0f);\n'
DIR = '\t\tVector3 dir = rotation * Vector3(c_p, 0.0f, s_p);\n'
OFF = '\t\tVector3 offset = dir * Unknown_B050B0;\t// NAME 2 builder: the sweep from the climb to the cast end\n'
U18 = '\t\tUnknown18 = Unknown30 + offset;\n'

FORMS = {
    'c_pitch': [(PI, '\t\t++i; float pitch = (float)(The_Camera_Random.Get_Float() * 30.0f); pitch += 30.0f; pitch *= (WWMATH_PI / 180.0f);\n')],
    'c_yaw': [(YAW, '\t\tfloat yaw = (float)((The_Camera_Random.Get_Float() * 315.0f + 45.0f) * (WWMATH_PI / 180.0f));\n')],
    'c_yaw_in': [(YAW, '\t\tfloat yaw = (float)(The_Camera_Random.Get_Float() * 315.0f + 45.0f) * (WWMATH_PI / 180.0f);\n')],
    'c_both': [(PI, '\t\t++i; float pitch = (float)(The_Camera_Random.Get_Float() * 30.0f); pitch += 30.0f; pitch *= (WWMATH_PI / 180.0f);\n'),
               (YAW, '\t\tfloat yaw = (float)((The_Camera_Random.Get_Float() * 315.0f + 45.0f) * (WWMATH_PI / 180.0f));\n')],
    'tv_dir': [(DIR, '\t\tVector3 dir; Matrix3D::Transform_Vector(rotation, Vector3(c_p, 0.0f, s_p), &dir);\n')],
    'rv_dir': [(DIR, '\t\tVector3 dir; Matrix3D::Rotate_Vector(rotation, Vector3(c_p, 0.0f, s_p), &dir);\n')],
    'u18_sum': [(U18, '\t\tUnknown18 = offset + Unknown30;\n')],
    'k1': [(PI, PI.replace('++i;', '++i; Unknown10 = 1;'))],
    'k2': [(PI, PI.replace('++i;', '++i; Unknown10 = 1; Unknown14 = 2;'))],
    'k3': [(PI, PI.replace('++i;', '++i; Unknown10 = 1; Unknown14 = 2; Unknown5C = true;'))],
    'k2c': [(PI, PI.replace('++i;', '++i; Unknown10 = Unknown14 = 1;'))],
    'm2': [(U18, U18.rstrip('\n') + ' Unknown10 = 1; Unknown14 = 2;\n')],
}
HYPOTHESIS = ('X1 0x796920 batch 4: on top of the pitch cast (masked 0, raw 4), the tail\'s lookat * Vector3(0, c, s) row 0 '
              'term order: no probe count 1-10 before it flips it (not a piece boundary); the transform\'s source form '
              'instead: Matrix3D::Transform_Vector (EA\'s, indexed rows), a named Vector3 local, the product into a declared '
              'vector, distance scaled once')
FILE = 'app/client/camctrl_takeoff.cpp'
SYMBOL = 'TakeoffCameraControllerClass::Unknown_796920'
ADDRESS = 0x796920

PI = '\t\t++i; float pitch = The_Camera_Random.Get_Float() * 30.0f; pitch += 30.0f; pitch *= (WWMATH_PI / 180.0f);\n'
PIC = '\t\t++i; float pitch = (float)(The_Camera_Random.Get_Float() * 30.0f); pitch += 30.0f; pitch *= (WWMATH_PI / 180.0f);\n'
B = (PI, PIC)
CP = '\tVector3 camera_position = lookat * Vector3(0.0f, c, s);'
SC = '\tfloat c = WWMath::Cos(angle); s = s * distance * 1.5f; c = c * distance * 1.5f;\n'

FORMS = {
    'tv': [B, (CP, '\tVector3 camera_position; Matrix3D::Transform_Vector(lookat, Vector3(0.0f, c, s), &camera_position);')],
    'named': [B, (CP, '\tVector3 local(0.0f, c, s); Vector3 camera_position = lookat * local;')],
    'named_tv': [B, (CP, '\tVector3 local(0.0f, c, s); Vector3 camera_position; Matrix3D::Transform_Vector(lookat, local, &camera_position);')],
    'assign': [B, (CP, '\tVector3 camera_position; camera_position = lookat * Vector3(0.0f, c, s);')],
    'scale': [B, (SC, '\tfloat c = WWMath::Cos(angle); distance *= 1.5f; s = s * distance; c = c * distance;\n')],
    'cast_vec': [B, (CP, '\tVector3 camera_position = lookat * Vector3(0.0f, (float)c, (float)s);')],
}
HYPOTHESIS = ('X1 0x796920 batch 5: pitch cast + the camera offset as a named Vector3 local gives the tail\'s row 0 order '
              '(raw 2 left: (Unknown24 + Unknown30) loads Unknown30 first, the client Unknown24): the local\'s declaration '
              'place (definition order steers VC6\'s memory+memory operand order), the sum written the other way')
FILE = 'app/client/camctrl_takeoff.cpp'
SYMBOL = 'TakeoffCameraControllerClass::Unknown_796920'
ADDRESS = 0x796920

PI = '\t\t++i; float pitch = The_Camera_Random.Get_Float() * 30.0f; pitch += 30.0f; pitch *= (WWMATH_PI / 180.0f);\n'
PIC = '\t\t++i; float pitch = (float)(The_Camera_Random.Get_Float() * 30.0f); pitch += 30.0f; pitch *= (WWMATH_PI / 180.0f);\n'
B = (PI, PIC)
CP = '\tVector3 camera_position = lookat * Vector3(0.0f, c, s);'
NM = (CP, '\tVector3 local(0.0f, c, s); Vector3 camera_position = lookat * local;')
NM2 = (CP, '\tlocal.Set(0.0f, c, s); Vector3 camera_position = lookat * local;')
LA = '\tlookat.Obj_Look_At((Unknown24 + Unknown30) * 0.5f, Unknown30, 0.0f);\n'
ML = '\tMatrix3D lookat;\n'
DS = '\tfloat distance = CameraManagerClass::Unknown_79B6B0();\n\tfloat angle'
SN = '\tfloat s = WWMath::Sin(angle);\n\tfloat c = WWMath::Cos(angle);'

FORMS = {
    'n_sum': [B, NM, (LA, '\tlookat.Obj_Look_At((Unknown30 + Unknown24) * 0.5f, Unknown30, 0.0f);\n')],
    'n_decl_lookat': [B, NM2, (ML, '\tMatrix3D lookat; Vector3 local;\n')],
    'n_decl_before_lookat': [B, NM2, (ML, '\tVector3 local; Matrix3D lookat;\n')],
    'n_decl_dist': [B, NM2, (DS, '\tfloat distance = CameraManagerClass::Unknown_79B6B0(); Vector3 local;\n\tfloat angle')],
    'n_decl_la': [B, NM2, (LA, LA.rstrip('\n') + ' Vector3 local;\n')],
    'n_ctor_after_sc': [B, (CP, '\tVector3 local(0.0f, c, s);\n\tVector3 camera_position = lookat * local;')],
    'n_mid': [B, NM2, (LA, '\tVector3 local;\n' + LA)],
}
HYPOTHESIS = ('X1 0x796920 batch 6: the named offset local fixes the tail row 0 wherever it is declared, but flips the '
              '(Unknown24 + Unknown30) operand load (a tie VC6 breaks by symbol, not definition place); real named forms '
              'around it: the look target named, the scaled sine / cosine as new locals, combinations')
FILE = 'app/client/camctrl_takeoff.cpp'
SYMBOL = 'TakeoffCameraControllerClass::Unknown_796920'
ADDRESS = 0x796920

PI = '\t\t++i; float pitch = The_Camera_Random.Get_Float() * 30.0f; pitch += 30.0f; pitch *= (WWMATH_PI / 180.0f);\n'
PIC = '\t\t++i; float pitch = (float)(The_Camera_Random.Get_Float() * 30.0f); pitch += 30.0f; pitch *= (WWMATH_PI / 180.0f);\n'
B = (PI, PIC)
CP = '\tVector3 camera_position = lookat * Vector3(0.0f, c, s);'
NM = (CP, '\tVector3 local(0.0f, c, s); Vector3 camera_position = lookat * local;')
LA = '\tlookat.Obj_Look_At((Unknown24 + Unknown30) * 0.5f, Unknown30, 0.0f);\n'
MID = (LA, '\tVector3 target = (Unknown24 + Unknown30) * 0.5f; lookat.Obj_Look_At(target, Unknown30, 0.0f);\n')
MID2 = (LA, '\tVector3 target = Unknown24 + Unknown30; lookat.Obj_Look_At(target * 0.5f, Unknown30, 0.0f);\n')
SC = '\tfloat c = WWMath::Cos(angle); s = s * distance * 1.5f; c = c * distance * 1.5f;\n'
SC2 = (SC, '\tfloat c = WWMath::Cos(angle); float z = s * distance * 1.5f; float y = c * distance * 1.5f;\n')

FORMS = {
    'mid': [B, MID],
    'mid_nm': [B, MID, NM],
    'mid2': [B, MID2],
    'mid2_nm': [B, MID2, NM],
    'yz': [B, SC2, (CP, '\tVector3 camera_position = lookat * Vector3(0.0f, y, z);')],
    'yz_nm': [B, SC2, (CP, '\tVector3 local(0.0f, y, z); Vector3 camera_position = lookat * local;')],
    'yz_mid': [B, SC2, MID, (CP, '\tVector3 camera_position = lookat * Vector3(0.0f, y, z);')],
    'yz_mid_nm': [B, SC2, MID, (CP, '\tVector3 local(0.0f, y, z); Vector3 camera_position = lookat * local;')],
}
