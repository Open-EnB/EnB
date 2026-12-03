HYPOTHESIS = ('X1 0x713670 batch 1 (F2 lever: the three-float Matrix3D::Translate carries a (float) cast per row, one more '
              'pre-schedule instruction each, moving the scheduler piece boundary and the sum order): the overloads at both '
              'Translate sites')
FILE = 'app/client/extrap.cpp'
SYMBOL = 'PlanetOrbitNodeClass::Unknown_1C'
ADDRESS = 0x713670

I = '\t\t\t'
T1 = I + 'transform.Translate(center);\n'
RZ = I + 'transform.Rotate_Z(angle);\n'
T2 = I + 'transform.Translate(Vector3(OrbitDistance, 0.0f, 0.0f));\n'
OLD = T1 + RZ + T2


def form(t1, t2):
    return [(OLD, I + t1 + '\n' + RZ + I + t2 + '\n')]


FORMS = {
    'a_idx_t1': form('transform.Translate(center[0], center[1], center[2]);', 'transform.Translate(Vector3(OrbitDistance, 0.0f, 0.0f));'),
    'b_xyz_t1': form('transform.Translate(center.X, center.Y, center.Z);', 'transform.Translate(Vector3(OrbitDistance, 0.0f, 0.0f));'),
    'c_f3_t2': form('transform.Translate(center);', 'transform.Translate(OrbitDistance, 0.0f, 0.0f);'),
    'd_idx_f3': form('transform.Translate(center[0], center[1], center[2]);', 'transform.Translate(OrbitDistance, 0.0f, 0.0f);'),
    'e_xyz_f3': form('transform.Translate(center.X, center.Y, center.Z);', 'transform.Translate(OrbitDistance, 0.0f, 0.0f);'),
    'f_tx_t2': form('transform.Translate(center);', 'transform.Translate_X(OrbitDistance);'),
    'g_idx_tx': form('transform.Translate(center[0], center[1], center[2]);', 'transform.Translate_X(OrbitDistance);'),
}
HYPOTHESIS = ('X1 0x713670 batch 4: batch 1 found Translate(center[0], center[1], center[2]) (the three-float overload\'s '
              'casts) gives the client\'s x87 order in Rotate_Z(angle) rows 1-2, but it spends less inline budget so '
              'Rotate_Z(-angle) comes back inline; combine it with real forms that spend a little more before the second '
              'Rotate_Z (the offset as a named Vector3, Get_Translation(&point), angle split, the offset through '
              'Translate(Vector3) with indexed center, -angle as a local)')
FILE = 'app/client/extrap.cpp'
SYMBOL = 'PlanetOrbitNodeClass::Unknown_1C'
ADDRESS = 0x713670

NL = '\n'
I = '\t\t\t'
CEN = I + 'center = object->PositionalState->Unknown_1C(time);'
ANG = I + 'float angle = dt * OrbitRate + OrbitAngle;'
T1 = I + 'transform.Translate(center);'
RZ = I + 'transform.Rotate_Z(angle);'
T2 = I + 'transform.Translate(Vector3(OrbitDistance, 0.0f, 0.0f));'
RZ2 = I + 'transform.Rotate_Z(-angle);'
GT = I + 'point = transform.Get_Translation();'
OLD = CEN + NL + ANG + NL + T1 + NL + RZ + NL + T2 + NL + RZ2 + NL + GT + NL
IDX = I + 'transform.Translate(center[0], center[1], center[2]);'


def f(cen=CEN, ang=ANG, t1=IDX, rz=RZ, t2=T2, rz2=RZ2, gt=GT):
    return [(OLD, cen + NL + ang + NL + t1 + NL + rz + NL + t2 + NL + rz2 + NL + gt + NL)]


FORMS = {
    'a_idx': f(),
    'b_gtout': f(gt=I + 'transform.Get_Translation(&point);'),
    'c_offset_local': f(ang=ANG + ' Vector3 offset(OrbitDistance, 0.0f, 0.0f);', t2=I + 'transform.Translate(offset);'),
    'd_angsplit': f(ang=I + 'float angle = dt * OrbitRate; angle += OrbitAngle;'),
    'e_negloc': f(ang=ANG + ' float back = -angle;', rz2=I + 'transform.Rotate_Z(back);'),
    'f_t2idx': f(t2=I + 'transform.Translate(Vector3(OrbitDistance, 0.0f, 0.0f)[0], 0.0f, 0.0f);'),
    'g_idx_both_gtout': f(t2=I + 'transform.Translate(OrbitDistance, 0.0f, 0.0f);', gt=I + 'transform.Get_Translation(&point);'),
    'h_settrans': f(t1=I + 'transform.Set_Translation(center);'),
    'i_cen_direct': f(cen=CEN, t1=I + 'transform.Translate(center[0], center[1], center.Z);'),
    'j_xyz_gtout': f(t1=I + 'transform.Translate(center.X, center.Y, center.Z);', gt=I + 'transform.Get_Translation(&point);'),
    'k_t2v_named_gt': f(ang=ANG + ' Vector3 offset(OrbitDistance, 0.0f, 0.0f);', t2=I + 'transform.Translate(offset);',
                        gt=I + 'transform.Get_Translation(&point);'),
}
HYPOTHESIS = ('X1 0x713670 batch 5: the three-float Translate(center[0..2]) gives Rotate_Z(angle)\'s rows 1-2 but spends less '
              'top-level budget than Translate(const Vector3 &), so Rotate_Z(-angle) re-inlines; top-level sites spend in '
              'source order, so spend more in real forms before it: transform assigned from Identity (default ctor + '
              'operator=), center / point through Set, the cached point through Set, the offset vector through a named '
              'local before the rotation')
FILE = 'app/client/extrap.cpp'
SYMBOL = 'PlanetOrbitNodeClass::Unknown_1C'
ADDRESS = 0x713670

NL = '\n'
I = '\t\t\t'
T1 = I + 'transform.Translate(center);'
IDX = I + 'transform.Translate(center[0], center[1], center[2]);'
XYZ = I + 'transform.Translate(center.X, center.Y, center.Z);'
HEAD_OLD = ('\tVector3 center(0.0f, 0.0f, 0.0f);\n\tVector3 point(0.0f, 0.0f, 0.0f);\n'
            '\tMatrix3D transform = Matrix3D::Identity;\n')
PT = '\t\t\tpoint = Unknown0C;\n'


def t1(new):
    return (T1 + NL, new + NL)


def head(c='\tVector3 center(0.0f, 0.0f, 0.0f);', p='\tVector3 point(0.0f, 0.0f, 0.0f);',
         m='\tMatrix3D transform = Matrix3D::Identity;'):
    return (HEAD_OLD, c + NL + p + NL + m + NL)


FORMS = {
    'a_assign_id': [t1(IDX), head(m='\tMatrix3D transform; transform = Matrix3D::Identity;')],
    'b_set_cp': [t1(IDX), head(c='\tVector3 center; center.Set(0.0f, 0.0f, 0.0f);', p='\tVector3 point; point.Set(0.0f, 0.0f, 0.0f);')],
    'c_set_all': [t1(IDX), head(c='\tVector3 center; center.Set(0.0f, 0.0f, 0.0f);', p='\tVector3 point; point.Set(0.0f, 0.0f, 0.0f);',
                                m='\tMatrix3D transform; transform = Matrix3D::Identity;')],
    'd_tmp_ctor': [t1(IDX), head(c='\tVector3 center = Vector3(0.0f, 0.0f, 0.0f);', p='\tVector3 point = Vector3(0.0f, 0.0f, 0.0f);')],
    'e_ptset': [t1(IDX), (PT, '\t\t\tpoint.Set(Unknown0C.X, Unknown0C.Y, Unknown0C.Z);\n')],
    'f_ptcopy': [t1(IDX), (PT, '\t\t\tpoint = Vector3(Unknown0C);\n')],
    'g_assign_id_xyz': [t1(XYZ), head(m='\tMatrix3D transform; transform = Matrix3D::Identity;')],
    'h_set_all_xyz': [t1(XYZ), head(c='\tVector3 center; center.Set(0.0f, 0.0f, 0.0f);', p='\tVector3 point; point.Set(0.0f, 0.0f, 0.0f);',
                                    m='\tMatrix3D transform; transform = Matrix3D::Identity;')],
    'i_tmp_all': [t1(IDX), head(c='\tVector3 center = Vector3(0.0f, 0.0f, 0.0f);', p='\tVector3 point = Vector3(0.0f, 0.0f, 0.0f);',
                                m='\tMatrix3D transform = Matrix3D(Matrix3D::Identity);')],
}
