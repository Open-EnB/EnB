HYPOTHESIS = ('W5a hn5 (tree = ba1_assign_b, 20): the client keeps h01 in memory and subtracts h00 only after the '
              'edges\' spacing stores: h01 declared at function scope (no initialiser, night 2026-11-28 lever 3), '
              'copy-initialised edges, a from a temporary too')
FILE = 'app/shared/heightfield.cpp'
SYMBOL = '?Get_Normal@HeightMapClass@@QAEXPAVVector3@@ABVVector2@@@Z'
ADDRESS = 0x464290

H01 = '\t\tfloat h01 = Get_Height(i, j + 1);\n'
B1 = '\t\tVector3 b;\n\t\tb = Vector3(0.0f, YSpacing, h01 - h00);\n\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n'
N = '\tVector3 n;\n\tif (fx - i < fy - j) {\n'
A2 = '\t\tVector3 a(XSpacing, 0.0f, h10 - h00);\n\t\tVector3 b(XSpacing, YSpacing, h11 - h00);\n'
FORMS = {
    'h01_fn': [(N, '\tfloat h01;\n' + N), (H01 + B1, '\t\th01 = Get_Height(i, j + 1);\n' + B1)],
    'h01_fn_n': [(N, '\tVector3 n;\n\tfloat h01;\n\tif (fx - i < fy - j) {\n'), (H01 + B1, '\t\th01 = Get_Height(i, j + 1);\n' + B1)],
    'copyinit_a1': [(B1, '\t\tVector3 b;\n\t\tb = Vector3(0.0f, YSpacing, h01 - h00);\n\t\tVector3 a = Vector3(XSpacing, YSpacing, h11 - h00);\n')],
    'copyinit_2': [(A2, '\t\tVector3 a = Vector3(XSpacing, 0.0f, h10 - h00);\n\t\tVector3 b = Vector3(XSpacing, YSpacing, h11 - h00);\n')],
    'b_copyinit': [(B1, '\t\tVector3 b = Vector3(0.0f, YSpacing, h01 - h00);\n\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n')],
    'h01_after_b_decl': [(H01 + B1, '\t\tVector3 b;\n\t\tfloat h01 = Get_Height(i, j + 1);\n\t\tb = Vector3(0.0f, YSpacing, h01 - h00);\n'
                                    '\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n')],
}
