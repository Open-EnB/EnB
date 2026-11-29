HYPOTHESIS = ('W5a hn3 (on ba1, 25: b declared before a in the first branch, night 2026-11-28 lever 3): the same '
              'in the second branch, combined with b / a assigned after a default ctor, h01 moved')
FILE = 'app/shared/heightfield.cpp'
SYMBOL = '?Get_Normal@HeightMapClass@@QAEXPAVVector3@@ABVVector2@@@Z'
ADDRESS = 0x464290

A1 = '\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n\t\tVector3 b(0.0f, YSpacing, h01 - h00);\n'
BA1 = '\t\tVector3 b(0.0f, YSpacing, h01 - h00);\n\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n'
A2 = '\t\tVector3 a(XSpacing, 0.0f, h10 - h00);\n\t\tVector3 b(XSpacing, YSpacing, h11 - h00);\n'
BA2 = '\t\tVector3 b(XSpacing, YSpacing, h11 - h00);\n\t\tVector3 a(XSpacing, 0.0f, h10 - h00);\n'
H01 = '\t\tfloat h01 = Get_Height(i, j + 1);\n'
IF = '\tVector3 n;\n\tif (fx - i < fy - j) {\n'
FORMS = {
    'ba1_ba2': [(A1, BA1), (A2, BA2)],
    'ba1_assign_a': [(A1, '\t\tVector3 b(0.0f, YSpacing, h01 - h00);\n\t\tVector3 a;\n\t\ta = Vector3(XSpacing, YSpacing, h11 - h00);\n')],
    'ba1_assign_b': [(A1, '\t\tVector3 b;\n\t\tb = Vector3(0.0f, YSpacing, h01 - h00);\n\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n')],
    'ba1_h01_in_b': [(H01 + A1, '\t\tVector3 b(0.0f, YSpacing, Get_Height(i, j + 1) - h00);\n\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n')],
    'ba1_n_in': [(A1, BA1), (IF, '\tif (fx - i < fy - j) {\n'), ('\t\tVector3::Cross_Product(a, b, &n);\n\t\tn.Normalize();\n\t} else {\n',
                  '\t\tVector3 n;\n\t\tVector3::Cross_Product(a, b, &n);\n\t\tn.Normalize();\n\t\t*normal = n;\n\t} else {\n\t\tVector3 n;\n'),
                 ('\t\tn.Normalize();\n\t}\n\t*normal = n;\n}\n', '\t\tn.Normalize();\n\t\t*normal = n;\n\t}\n}\n')],
    'ba1_ba2_assign': [(A1, '\t\tVector3 b(0.0f, YSpacing, h01 - h00);\n\t\tVector3 a;\n\t\ta = Vector3(XSpacing, YSpacing, h11 - h00);\n'), (A2, BA2)],
}
