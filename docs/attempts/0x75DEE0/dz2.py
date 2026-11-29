HYPOTHESIS = 'dz2: an early (dead) def of dist2 before r2 keeps the else layout and gives the r2-first fmul (dz1 land_first fixed 0x75E19E but moved the land store inline)'
FILE = 'app/client/enbdazzle.cpp'
SYMBOL = 'MainViewDazzleHandlerClass::Compute_Dazzle_Visibility'
ADDRESS = 0x75DEE0

DECL = '\t\tfloat dist2;\n'
VIS = '\t\t\tif (!obj->Is_Visible()) {\n\t\t\t\tcontinue;\n\t\t\t}\n'
SPH = '\t\t\tconst SphereClass &sphere = obj->Get_Bounding_Sphere();\n'

FORMS = {
    'init_keep_else': [(DECL, '\t\tfloat dist2 = 0.0f;\n')],
    'outer_init_keep_else': [(DECL, '\n'),
                   ('\tstatic std::vector<DazzleOccluderStruct> occluders;\n',
                    '\tstatic std::vector<DazzleOccluderStruct> occluders;\n\tfloat dist2 = 0.0f;\n')],
    'dead_top_of_branch': [(VIS, '\t\t\tdist2 = 0.0f;\n' + VIS)],
    'dead_after_vis': [(SPH, '\t\t\tdist2 = 0.0f;\n' + SPH)],
    'init_one': [(DECL, '\t\tfloat dist2 = 1.0f;\n')],
}
