HYPOTHESIS = ('N29 batch 1 on 0x79BFC0 (order: the client negates dir.Y before the translation copy): the 12 floats are '
              'columns x = dir, y = (-dir.Y, dir.X, 0), z = (0, 0, 1), pos, so the source is the Vector3 overload '
              'Matrix3D::Set(x, y, z, pos) with temporaries built right to left (y\'s -dir.Y before pos\'s copy)')
FILE = 'app/client/cammod_chase.cpp'
SYMBOL = ''
ADDRESS = 0x79BFC0

OLD = ('\t\tVector3 pos = tm.Get_Translation();\n'
       '\t\ttm.Set(dir.X, -dir.Y, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);\n')

FORMS = {
    'v_get': [(OLD, '\t\ttm.Set(dir, Vector3(-dir.Y, dir.X, 0.0f), Vector3(0.0f, 0.0f, 1.0f), tm.Get_Translation());\n\n')],
    'v_pos': [(OLD, '\t\tVector3 pos = tm.Get_Translation();\n'
                    '\t\ttm.Set(dir, Vector3(-dir.Y, dir.X, 0.0f), Vector3(0.0f, 0.0f, 1.0f), pos);\n')],
    'v_named': [(OLD, '\t\tVector3 y(-dir.Y, dir.X, 0.0f); Vector3 z(0.0f, 0.0f, 1.0f);\n'
                      '\t\ttm.Set(dir, y, z, tm.Get_Translation());\n')],
    'v_named_pos': [(OLD, '\t\tVector3 y(-dir.Y, dir.X, 0.0f); Vector3 z(0.0f, 0.0f, 1.0f); Vector3 pos = tm.Get_Translation();\n'
                          '\t\ttm.Set(dir, y, z, pos);\n')],
    'v_posfirst': [(OLD, '\t\tVector3 pos = tm.Get_Translation(); Vector3 y(-dir.Y, dir.X, 0.0f); Vector3 z(0.0f, 0.0f, 1.0f);\n'
                         '\t\ttm.Set(dir, y, z, pos);\n')],
    'ctor_get': [(OLD, '\t\ttm = Matrix3D(dir, Vector3(-dir.Y, dir.X, 0.0f), Vector3(0.0f, 0.0f, 1.0f), tm.Get_Translation());\n\n')],
    'ny_first': [(OLD, '\t\tfloat ny = -dir.Y; Vector3 pos = tm.Get_Translation();\n'
                       '\t\ttm.Set(dir.X, ny, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);\n')],
}
HYPOTHESIS = ('N29 batch 2 on 0x79BFC0 (order: -dir.Y evaluated before the translation copy): lever g, the declaration '
              'point of the named pos local (function top / if top / before dir), the Get_Translation(&pos) overload, '
              'and the Vector3 Set overload with only pos named (c1: named y / z cost a frame slot)')
FILE = 'app/client/cammod_chase.cpp'
SYMBOL = ''
ADDRESS = 0x79BFC0

DIR = '\t\tVector3 dir(tm[0][0], tm[1][0], 0.0f);\n'
POS = '\t\tVector3 pos = tm.Get_Translation();\n'
SET = '\t\ttm.Set(dir.X, -dir.Y, 0.0f, pos.X, dir.Y, dir.X, 0.0f, pos.Y, dir.Z, 0.0f, 1.0f, pos.Z);\n'
TOP = '\tMatrix3D tm = obj->Unknown_28(false);\n'

FORMS = {
    'pos_ptr': [(POS, '\t\tVector3 pos; tm.Get_Translation(&pos);\n')],
    'pos_ptr_late': [(POS + SET, '\n\t\tVector3 pos; tm.Get_Translation(&pos); ' + SET.lstrip('\t'))],
    'pos_before_dir': [(DIR, '\t\tVector3 pos = tm.Get_Translation(); Vector3 dir(tm[0][0], tm[1][0], 0.0f);\n'), (POS, '\n')],
    'pos_iftop_decl': [(DIR, '\t\tVector3 pos; Vector3 dir(tm[0][0], tm[1][0], 0.0f);\n'), (POS, '\t\tpos = tm.Get_Translation();\n')],
    'pos_fntop_decl': [(TOP, '\tMatrix3D tm = obj->Unknown_28(false); Vector3 pos;\n'), (POS, '\t\tpos = tm.Get_Translation();\n')],
    'pos_fntop_ptr': [(TOP, '\tMatrix3D tm = obj->Unknown_28(false); Vector3 pos;\n'), (POS, '\t\ttm.Get_Translation(&pos);\n')],
    'pos_late': [(POS + SET, '\n\t\tVector3 pos = tm.Get_Translation(); ' + SET.lstrip('\t'))],
    'dir_ptr_pos_before': [(DIR, '\t\tVector3 pos; tm.Get_Translation(&pos); Vector3 dir(tm[0][0], tm[1][0], 0.0f);\n'), (POS, '\n')],
}
