HYPOTHESIS = ('W5a hn4 (on ba1_assign_b, 20: b declared first and assigned from a temporary, night 2026-11-28 '
              'levers 3 and 6): both edges assigned, the second branch\'s edges assigned (a, b or both)')
FILE = 'app/shared/heightfield.cpp'
SYMBOL = '?Get_Normal@HeightMapClass@@QAEXPAVVector3@@ABVVector2@@@Z'
ADDRESS = 0x464290

A1 = '\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n\t\tVector3 b(0.0f, YSpacing, h01 - h00);\n'
B1 = '\t\tVector3 b;\n\t\tb = Vector3(0.0f, YSpacing, h01 - h00);\n\t\tVector3 a(XSpacing, YSpacing, h11 - h00);\n'
B1AB = '\t\tVector3 b;\n\t\tb = Vector3(0.0f, YSpacing, h01 - h00);\n\t\tVector3 a;\n\t\ta = Vector3(XSpacing, YSpacing, h11 - h00);\n'
B1BA_DECL = '\t\tVector3 b;\n\t\tVector3 a;\n\t\tb = Vector3(0.0f, YSpacing, h01 - h00);\n\t\ta = Vector3(XSpacing, YSpacing, h11 - h00);\n'
A2 = '\t\tVector3 a(XSpacing, 0.0f, h10 - h00);\n\t\tVector3 b(XSpacing, YSpacing, h11 - h00);\n'
A2A = '\t\tVector3 a;\n\t\ta = Vector3(XSpacing, 0.0f, h10 - h00);\n\t\tVector3 b(XSpacing, YSpacing, h11 - h00);\n'
A2B = '\t\tVector3 a(XSpacing, 0.0f, h10 - h00);\n\t\tVector3 b;\n\t\tb = Vector3(XSpacing, YSpacing, h11 - h00);\n'
A2AB = '\t\tVector3 a;\n\t\ta = Vector3(XSpacing, 0.0f, h10 - h00);\n\t\tVector3 b;\n\t\tb = Vector3(XSpacing, YSpacing, h11 - h00);\n'
B2A = '\t\tVector3 b;\n\t\tb = Vector3(XSpacing, YSpacing, h11 - h00);\n\t\tVector3 a(XSpacing, 0.0f, h10 - h00);\n'
FORMS = {
    'b1ab': [(A1, B1AB)],
    'b1ba_decl': [(A1, B1BA_DECL)],
    'b1_a2a': [(A1, B1), (A2, A2A)],
    'b1_a2b': [(A1, B1), (A2, A2B)],
    'b1_a2ab': [(A1, B1), (A2, A2AB)],
    'b1_b2a': [(A1, B1), (A2, B2A)],
}
