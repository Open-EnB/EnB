HYPOTHESIS = 'dz1: dist2 first defined before r2 (land case first / zero init / outer decl) so the r2*dist2 fmul loads r2 first'
FILE = 'app/client/enbdazzle.cpp'
SYMBOL = 'MainViewDazzleHandlerClass::Compute_Dazzle_Visibility'
ADDRESS = 0x75DEE0

OLD_IF = '\t\tif (obj->Class_ID() != RenderObjClass::CLASSID_LAND) {\n\t\t\tif (!obj->Is_Visible()) {'
OLD_ELSE = '\t\t} else {\n\t\t\tdist2 = 0.0f;\n\t\t}\n\t\tDazzleOccluderStruct occ;'
NEW_ELSE_NONE = '\t\t}\n\t\tDazzleOccluderStruct occ;'

LAND_FIRST_IF = ('\t\tif (obj->Class_ID() == RenderObjClass::CLASSID_LAND) {\n\t\t\tdist2 = 0.0f;\n\t\t} else {\n'
                 '\t\t\tif (!obj->Is_Visible()) {')

FORMS = {
    'land_first': [(OLD_IF, LAND_FIRST_IF), (OLD_ELSE, NEW_ELSE_NONE)],
    'zero_init': [('\t\tfloat dist2;\n', '\t\tfloat dist2 = 0.0f;\n'), (OLD_ELSE, NEW_ELSE_NONE)],
    'outer_decl': [('\t\tfloat dist2;\n', '\n'),
                   ('\tstatic std::vector<DazzleOccluderStruct> occluders;\n',
                    '\tstatic std::vector<DazzleOccluderStruct> occluders;\n\tfloat dist2;\n')],
    'land_first_outer': [(OLD_IF, LAND_FIRST_IF), (OLD_ELSE, NEW_ELSE_NONE), ('\t\tfloat dist2;\n', '\n'),
                   ('\tstatic std::vector<DazzleOccluderStruct> occluders;\n',
                    '\tstatic std::vector<DazzleOccluderStruct> occluders;\n\tfloat dist2;\n')],
    'land_first_not': [(OLD_IF, LAND_FIRST_IF.replace('== RenderObjClass::CLASSID_LAND', '!= RenderObjClass::CLASSID_LAND').replace('if (obj', 'if (!(obj').replace('LAND) {\n\t\t\tdist2', 'LAND)) {\n\t\t\tdist2')),
                       (OLD_ELSE, NEW_ELSE_NONE)],
}
