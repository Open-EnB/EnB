HYPOTHESIS = 'night 2026-11-28 lever 5: the client calls case 2 / 3 Rotate_Z 0x577940 out of line at the top level: a one-line (or two-line) file-static layer over Rotate_Z at those sites, then k dead Percent.Get_Current() reads after the switch cut the nested Rotate_Z'
FILE = 'app/client/bar2d.cpp'
SYMBOL = ''
ADDRESS = 0x6B6900

HEAD = '#include "..\\shared\\g_assert.h"\n'
GAP = '\tWidth = width <= 1 ? width : 1;\n\n\n\n\n'
GAP_NEW1 = '\tWidth = width <= 1 ? width : 1;\n\n\n\n'
GAP_NEW2 = '\tWidth = width <= 1 ? width : 1;\n\n\n'
L1 = 'static inline void Rotate_Bar(Matrix3D &tm, float angle) { tm.Rotate_Z(angle); }\n'
L2 = 'static inline void Rotate_Bar_Z(Matrix3D &tm, float angle) { tm.Rotate_Z(angle); }\nstatic inline void Rotate_Bar(Matrix3D &tm, float angle) { Rotate_Bar_Z(tm, angle); }\n'
C2 = '\t\t\ttm.Rotate_Z(WWMATH_PI / 2);\n'
C3 = '\t\t\ttm.Rotate_Z(WWMATH_PI * 1.5f);\n'
SET_T = '\ttm.Set_Translation(Vector3(x, y, 0));\n'
END = '\tSet_Dirty_Bounds(); Set_Dirty_Planes(); Set_Dirty_Vertex_Normals();\n}'


def form(layer, sites, k, where):
    h = [(HEAD, HEAD + layer), (GAP, GAP_NEW1 if layer == L1 else GAP_NEW2)]
    if 2 in sites:
        h.append((C2, C2.replace('tm.Rotate_Z(', 'Rotate_Bar(tm, ')))
    if 3 in sites:
        h.append((C3, C3.replace('tm.Rotate_Z(', 'Rotate_Bar(tm, ')))
    if k:
        reads = 'Percent.Get_Current(); ' * k
        if where == 'sw':
            h.append((SET_T, '\t' + reads + SET_T[1:]))
        else:
            h.append((END, END[:-2] + ' ' + reads + '\n}'))
    return h


FORMS = {}
for lname, layer in (('l1', L1), ('l2', L2)):
    for sname, sites in (('23', (2, 3)), ('2', (2,))):
        for k in (0, 1, 2, 3, 4):
            for where in (('sw', 'end') if k else ('sw',)):
                FORMS['%s_%s_k%d%s' % (lname, sname, k, where if k else '')] = form(layer, sites, k, where)
