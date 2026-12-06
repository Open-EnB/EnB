HYPOTHESIS = ('N19 0x6A4020 b7 (6 rows, order). Lever N8 (extrap 0x710A20: Westwood math accessors change load order) '
              'and workflow 3.1.2 "x87 order of inlined matrix code is a per-function tie-break moved by the count of '
              'class-type locals": the tail transform built through Matrix3D(true) + Set_Translation, a named Vector3, '
              'a const reference, Make_Identity, a named angle; checks whether function-wide state flips the product')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020

TM = '\t\tMatrix3D tm(RenderObject->Get_Position());\n'
ROT = '\t\ttm.Rotate_Z(-Angle);\n'

def f(*pairs):
    return list(pairs)

FORMS = {
    'm_identity_trans': f((TM, '\t\tMatrix3D tm(true); tm.Set_Translation(RenderObject->Get_Position());\n')),
    'm_pos_local': f((TM, '\t\tVector3 pos = RenderObject->Get_Position(); Matrix3D tm(pos);\n')),
    'm_pos_cref': f((TM, '\t\tconst Vector3 &pos = RenderObject->Get_Position(); Matrix3D tm(pos);\n')),
    'm_make_identity': f((TM, '\t\tMatrix3D tm; tm.Make_Identity(); tm.Set_Translation(RenderObject->Get_Position());\n')),
    'm_angle_local': f((ROT, '\t\tfloat angle = -Angle; tm.Rotate_Z(angle);\n')),
    'm_pos_local_angle': f((TM, '\t\tVector3 pos = RenderObject->Get_Position(); Matrix3D tm(pos);\n'),
                          (ROT, '\t\tfloat angle = -Angle; tm.Rotate_Z(angle);\n')),
}
