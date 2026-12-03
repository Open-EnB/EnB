HYPOTHESIS = ('X1 0x794A90 batch 1 (F2 lever: the P5 scheduler works on 80-instruction pieces from the block label, before '
              'x87 stack allocation; an integer move is hoisted only inside its piece): the X copy into tangent1 lands four '
              'x87 rows late, so ours lacks a few pre-schedule instructions before it. Probes: k integer stores in front of '
              'the second rotation (measurement only); real forms: a (float) cast on each row of the inlined rotation (one '
              'conversion each, no code), in the helper or at the second site only')
FILE = 'app/client/camctrl_pland.cpp'
SYMBOL = 'PLandCameraControllerClass::Unknown_794A90'
ADDRESS = 0x794A90

H_OLD = ('inline Vector3 Unknown_Rotate(const Matrix3D &tm, const Vector3 &v) { return Vector3(tm[0][0]*v.X + tm[0][1]*v.Y + '
         'tm[0][2]*v.Z, tm[1][0]*v.X + tm[1][1]*v.Y + tm[1][2]*v.Z, tm[2][0]*v.X + tm[2][1]*v.Y + tm[2][2]*v.Z); }')
H_CAST = ('inline Vector3 Unknown_Rotate(const Matrix3D &tm, const Vector3 &v) { return Vector3((float)(tm[0][0]*v.X + tm[0][1]*v.Y + '
          'tm[0][2]*v.Z), (float)(tm[1][0]*v.X + tm[1][1]*v.Y + tm[1][2]*v.Z), (float)(tm[2][0]*v.X + tm[2][1]*v.Y + tm[2][2]*v.Z)); }')
H_CAST1 = ('inline Vector3 Unknown_Rotate(const Matrix3D &tm, const Vector3 &v) { return Vector3((float)(tm[0][0]*v.X + tm[0][1]*v.Y + '
           'tm[0][2]*v.Z), tm[1][0]*v.X + tm[1][1]*v.Y + tm[1][2]*v.Z, tm[2][0]*v.X + tm[2][1]*v.Y + tm[2][2]*v.Z); }')
H_CAST3 = ('inline Vector3 Unknown_Rotate(const Matrix3D &tm, const Vector3 &v) { return Vector3(tm[0][0]*v.X + tm[0][1]*v.Y + '
           'tm[0][2]*v.Z, tm[1][0]*v.X + tm[1][1]*v.Y + tm[1][2]*v.Z, (float)(tm[2][0]*v.X + tm[2][1]*v.Y + tm[2][2]*v.Z)); }')
TX = '\ttangent1.X = speed_fwd;\n'
ST = ['Unknown_B9E3B0 = 1;', 'Unknown10 = 2;']

FORMS = {
    'h_cast3rows': [(H_OLD, H_CAST)],
    'h_cast_row0': [(H_OLD, H_CAST1)],
    'h_cast_row2': [(H_OLD, H_CAST3)],
}
for k in (1, 2):
    FORMS['k%d' % k] = [(TX, TX.rstrip('\n') + ' ' + ' '.join(ST[:k]) + '\n')]
FORMS['k3'] = [(TX, TX.rstrip('\n') + ' Unknown_B9E3B0 = Unknown10 = 1;\n')]
