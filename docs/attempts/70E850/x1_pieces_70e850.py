HYPOTHESIS = ('X1 0x70E850 batch 1 (F2 lever, probes only): the long block after the target test (Find_Object, the bone, '
              'the inverse, Multiply, Inverse_Transform_Vector, Normalize) is scheduled in 80-instruction pieces; the '
              'inverse rotation\'s and Length2\'s three-term sums come out (b + c) + a where the client has the written '
              'order: k probe stores at the block top (TargetPosition / Unknown1D0, measurement) for a boundary effect')
FILE = 'app/client/co_subtypes.cpp'
SYMBOL = 'Unknown70E5A0Class::Unknown_20'
ADDRESS = 0x70E850

TP = '\tVector3 target_pos = target->Unknown_24();\n'
ST = ['TargetPosition.X = 1.0f;', 'TargetPosition.Y = 2.0f;', 'TargetPosition.Z = 3.0f;']
LOC = '\tVector3 local;\n'

FORMS = {}
for k in range(1, 4):
    FORMS['k%d' % k] = [(TP, TP.rstrip('\n') + ' ' + ' '.join(ST[:k]) + '\n')]
for k in range(1, 4):
    FORMS['m%d' % k] = [(LOC, LOC.rstrip('\n') + ' ' + ' '.join(ST[:k]) + '\n')]
for k in (2, 4, 8, 12, 16):
    FORMS['v%02d' % k] = [(TP, TP.rstrip('\n') + ' volatile int probe; ' + ' '.join('probe = %d;' % j for j in range(k)) + '\n')]
HYPOTHESIS = ('X1 0x70E850 batch 2: batch 1\'s probes (3 stores after bone = base) give the client\'s x87 sum orders '
              '(raw 32 -> 12 with their own rows): real forms adding pre-schedule instructions without code there or at '
              'the block top: temporaries whose stores are elided (bone = Matrix3D(base), target_pos assigned from the '
              'call, dir copy-constructed), the inverse transform read from bone')
FILE = 'app/client/co_subtypes.cpp'
SYMBOL = 'Unknown70E5A0Class::Unknown_20'
ADDRESS = 0x70E850

TP = '\tVector3 target_pos = target->Unknown_24();\n'
BB = '\tbone = base;\n'
ITV = '\tMatrix3D::Inverse_Transform_Vector(base, target_pos, &local);\n'
DIR = '\tVector3 dir = Normalize(local);\n'
BT = '\tMatrix3D bone(true);\n'

FORMS = {
    'bb_tmp': [(BB, '\tbone = Matrix3D(base);\n')],
    'tp_assign': [(TP, '\tVector3 target_pos; target_pos = target->Unknown_24();\n')],
    'tp_ctor': [(TP, '\tVector3 target_pos(target->Unknown_24());\n')],
    'tp_tmp': [(TP, '\tVector3 target_pos = Vector3(target->Unknown_24());\n')],
    'itv_bone': [(ITV, '\tMatrix3D::Inverse_Transform_Vector(bone, target_pos, &local);\n')],
    'dir_ctor': [(DIR, '\tVector3 dir(Normalize(local));\n')],
    'dir_assign': [(DIR, '\tVector3 dir; dir = Normalize(local);\n')],
    'bb_tmp_itv': [(BB, '\tbone = Matrix3D(base);\n'), (ITV, '\tMatrix3D::Inverse_Transform_Vector(bone, target_pos, &local);\n')],
    'bone_assign': [(BT, '\tMatrix3D bone(true);\n'), ('\tbone = model->Get_Bone_Transform(Bone);\n', '\tbone = Matrix3D(model->Get_Bone_Transform(Bone));\n')],
}
HYPOTHESIS = ('X1 0x70E850 batch 3: on bone = Matrix3D(base) + the inverse transform read from bone (res 4, raw 6): the '
              'inverse rotation row 0\'s X / Y term (the piece boundary one or two instructions off: dir assigned, the '
              'local assigned) and the cross product\'s z.Y operand load (y_axis declared before dir: VC6 loads first the '
              'operand defined later)')
FILE = 'app/client/co_subtypes.cpp'
SYMBOL = 'Unknown70E5A0Class::Unknown_20'
ADDRESS = 0x70E850

BB = ('\tbone = base;\n', '\tbone = Matrix3D(base);\n')
ITV = ('\tMatrix3D::Inverse_Transform_Vector(base, target_pos, &local);\n',
       '\tMatrix3D::Inverse_Transform_Vector(bone, target_pos, &local);\n')
B = [BB, ITV]
DIR = '\tVector3 dir = Normalize(local);\n'
YA = '\tVector3 y_axis(-dir.Y, dir.X, 0.0f);\n'
DY = DIR + YA
LOC = '\tVector3 local;\n'

FORMS = {
    'dir_assign': B + [(DIR, '\tVector3 dir; dir = Normalize(local);\n')],
    'y_first': B + [(DY, '\tVector3 y_axis; Vector3 dir = Normalize(local);\n\ty_axis.Set(-dir.Y, dir.X, 0.0f);\n')],
    'y_first_assign': B + [(DY, '\tVector3 y_axis; Vector3 dir; dir = Normalize(local);\n\ty_axis.Set(-dir.Y, dir.X, 0.0f);\n')],
    'y_first_ctor': B + [(DY, '\tVector3 y_axis; Vector3 dir = Normalize(local);\n\ty_axis = Vector3(-dir.Y, dir.X, 0.0f);\n')],
    'y_top': B + [(LOC, '\tVector3 local; Vector3 y_axis;\n'), (YA, '\ty_axis.Set(-dir.Y, dir.X, 0.0f);\n')],
    'loc_dir': B + [(LOC, '\tVector3 local; Vector3 dir;\n'), (DIR, '\tdir = Normalize(local);\n')],
    'bb_only_dir': [BB, (DIR, '\tVector3 dir; dir = Normalize(local);\n')],
    'bb_only_yfirst': [BB, (DY, '\tVector3 y_axis; Vector3 dir = Normalize(local);\n\ty_axis.Set(-dir.Y, dir.X, 0.0f);\n')],
}
HYPOTHESIS = ('X1 0x70E850 batch 4: bone = Matrix3D(base), the inverse transform from bone and dir assigned after its '
              'declaration leave raw 2: the cross product\'s z.Y = dir.Z * y.X loads y.X first (the client dir.Z): the '
              'cross product\'s form (out-pointer overload, z declared earlier, copy-constructed), y_axis by Set or indexed')
FILE = 'app/client/co_subtypes.cpp'
SYMBOL = 'Unknown70E5A0Class::Unknown_20'
ADDRESS = 0x70E850

BB = ('\tbone = base;\n', '\tbone = Matrix3D(base);\n')
ITV = ('\tMatrix3D::Inverse_Transform_Vector(base, target_pos, &local);\n',
       '\tMatrix3D::Inverse_Transform_Vector(bone, target_pos, &local);\n')
DIR = ('\tVector3 dir = Normalize(local);\n', '\tVector3 dir; dir = Normalize(local);\n')
B = [BB, ITV, DIR]
YA = '\tVector3 y_axis(-dir.Y, dir.X, 0.0f);\n'
ZA = '\tVector3 z_axis = Vector3::Cross_Product(dir, y_axis);\n'
YZ = YA + ZA
LOC = '\tVector3 local;\n'

FORMS = {
    'z_ptr': B + [(ZA, '\tVector3 z_axis; Vector3::Cross_Product(dir, y_axis, &z_axis);\n')],
    'z_ctor': B + [(ZA, '\tVector3 z_axis(Vector3::Cross_Product(dir, y_axis));\n')],
    'z_assign': B + [(ZA, '\tVector3 z_axis; z_axis = Vector3::Cross_Product(dir, y_axis);\n')],
    'z_top': B + [(LOC, '\tVector3 local; Vector3 z_axis;\n'), (ZA, '\tz_axis = Vector3::Cross_Product(dir, y_axis);\n')],
    'y_set': B + [(YA, '\tVector3 y_axis; y_axis.Set(-dir.Y, dir.X, 0.0f);\n')],
    'y_idx': B + [(YA, '\tVector3 y_axis(-dir[1], dir[0], 0.0f);\n')],
    'y_assign': B + [(YA, '\tVector3 y_axis; y_axis = Vector3(-dir.Y, dir.X, 0.0f);\n')],
    'y_z_ptr': B + [(YZ, '\tVector3 y_axis; y_axis.Set(-dir.Y, dir.X, 0.0f);\n\tVector3 z_axis; Vector3::Cross_Product(dir, y_axis, &z_axis);\n')],
}
