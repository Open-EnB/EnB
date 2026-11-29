HYPOTHESIS = 'on v6b_1 l1_23_k0 (exact): the flags as one Set_Dirty() (the form before the split, as line 237) or the split; the layer over case 1 too'
FILE = 'app/client/bar2d.cpp'
SYMBOL = ''
ADDRESS = 0x6B6900

HEAD = '#include "..\\shared\\g_assert.h"\n'
GAP = '\tWidth = width <= 1 ? width : 1;\n\n\n\n\n'
GAP_NEW1 = '\tWidth = width <= 1 ? width : 1;\n\n\n\n'
L1 = 'static inline void Rotate_Bar(Matrix3D &tm, float angle) { tm.Rotate_Z(angle); }\n'
C1 = '\t\t\ttm.Rotate_Z(WWMATH_PI);\n'
C2 = '\t\t\ttm.Rotate_Z(WWMATH_PI / 2);\n'
C3 = '\t\t\ttm.Rotate_Z(WWMATH_PI * 1.5f);\n'
SPLIT = '\tSet_Dirty_Bounds(); Set_Dirty_Planes(); Set_Dirty_Vertex_Normals();\n'


def lay(c):
    return (c, c.replace('tm.Rotate_Z(', 'Rotate_Bar(tm, '))


BASE = [(HEAD, HEAD + L1), (GAP, GAP_NEW1), lay(C2), lay(C3)]
FORMS = {
    'l1': list(BASE),
    'l1_dirty': BASE + [(SPLIT, '\tSet_Dirty();\n')],
    'l1_all3': BASE + [lay(C1)],
    'l1_all3_dirty': BASE + [lay(C1), (SPLIT, '\tSet_Dirty();\n')],
}
