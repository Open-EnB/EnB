HYPOTHESIS = ('W5a hn2: the client copies a.X to a slot before n.X\'s store (a by-value result vs the out-parameter: '
              'night 2026-11-28 lever 3, second half): by-value Cross_Product per branch, the edges\' a built '
              'from a b-first order, the three Cross_Product_X/Y/Z')
FILE = 'app/shared/heightfield.cpp'
SYMBOL = '?Get_Normal@HeightMapClass@@QAEXPAVVector3@@ABVVector2@@@Z'
ADDRESS = 0x464290

A1 = '\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n\t\tVector3 b(0.0f, YSpacing, h01 - h00);\n'
A2 = '\t\tVector3 a(XSpacing, 0.0f, h10 - h00);\n\t\tVector3 b(XSpacing, YSpacing, h11 - h00);\n'
CP = '\t\tVector3::Cross_Product(a, b, &n);\n'
CPV = '\t\tn = Vector3::Cross_Product(a, b);\n'
CPXYZ = ('\t\tn.X = Vector3::Cross_Product_X(a, b);\n\t\tn.Y = Vector3::Cross_Product_Y(a, b);\n'
         '\t\tn.Z = Vector3::Cross_Product_Z(a, b);\n')
FORMS = {
    'byval1': [(A1 + CP, A1 + CPV)],
    'byval2': [(A2 + CP, A2 + CPV)],
    'byval12': [(A1 + CP, A1 + CPV), (A2 + CP, A2 + CPV)],
    'xyz1': [(A1 + CP, A1 + CPXYZ)],
    'xyz12': [(A1 + CP, A1 + CPXYZ), (A2 + CP, A2 + CPXYZ)],
    'ba1': [(A1, '\t\tVector3 b(0.0f, YSpacing, h01 - h00);\n\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n')],
    'assign_b1_byval1': [(A1 + CP, '\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n\t\tVector3 b;\n'
                                   '\t\tb = Vector3(0.0f, YSpacing, h01 - h00);\n' + CPV)],
}
