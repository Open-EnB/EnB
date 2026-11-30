HYPOTHESIS = ('W5a hd2 (on c2y, 12 rows: case 2 stores Y first, the cases no longer merge): the last height\'s '
              'int load is scheduled before the third\'s fmul / fstp in ours, after in the client: move the first '
              'definitions around the heights (night 2026-11-28 lever 3)')
FILE = 'app/shared/heightfield.cpp'
SYMBOL = '?Get_Downhill@HeightMapClass@@QAEXPAVVector3@@ABVVector2@@@Z'
ADDRESS = 0x463F00

C2 = '\t\tcase 2:\n\t\t\td.X = 1.0f - tx;\n\t\t\td.Y = 1.0f - ty;\n\t\t\tbreak;\n'
C2Y = '\t\tcase 2:\n\t\t\td.Y = 1.0f - ty;\n\t\t\td.X = 1.0f - tx;\n\t\t\tbreak;\n'
BASE = [(C2, C2Y)]
TXY = '\tfloat tx = fx - i;\n\tfloat ty = fy - j;\n\tfloat h01 = Get_Height(i, j + 1);\n'
HTS = ('\tfloat h01 = Get_Height(i, j + 1);\n\tfloat h10 = Get_Height(i + 1, j);\n'
       '\tfloat h00 = Get_Height(i, j);\n\tfloat h11 = Get_Height(i + 1, j + 1);\n')
HDECL = '\tfloat h;\n\tif (tx < ty) {\n'
CORNER = '\tint corner = -1;\n\tfloat lowest = h;\n'
FORMS = {
    'tyx': BASE + [(TXY, '\tfloat ty = fy - j;\n\tfloat tx = fx - i;\n\tfloat h01 = Get_Height(i, j + 1);\n')],
    'h_first': BASE + [(HDECL, '\tif (tx < ty) {\n'), (TXY, '\tfloat tx = fx - i;\n\tfloat ty = fy - j;\n\tfloat h;\n'
                                                       '\tfloat h01 = Get_Height(i, j + 1);\n')],
    'corner_first': BASE + [(CORNER, '\tfloat lowest = h;\n'),
                            (TXY, '\tfloat tx = fx - i;\n\tfloat ty = fy - j;\n\tint corner = -1;\n'
                                  '\tfloat h01 = Get_Height(i, j + 1);\n')],
    'decl_then_assign': BASE + [(HTS, '\tfloat h01, h10, h00, h11;\n\th01 = Get_Height(i, j + 1);\n'
                                      '\th10 = Get_Height(i + 1, j);\n\th00 = Get_Height(i, j);\n'
                                      '\th11 = Get_Height(i + 1, j + 1);\n')],
    'txy_after': BASE + [(TXY, '\tfloat h01 = Get_Height(i, j + 1);\n'),
                         (HTS[HTS.index('\tfloat h11'):] + '\tfloat h;\n',
                          HTS[HTS.index('\tfloat h11'):] + '\tfloat tx = fx - i;\n\tfloat ty = fy - j;\n\tfloat h;\n')],
    'd_first': BASE + [('\tVector3 d(0.0f, 0.0f, 0.0f);\n\tswitch', '\tswitch'),
                       (TXY, '\tfloat tx = fx - i;\n\tfloat ty = fy - j;\n\tVector3 d(0.0f, 0.0f, 0.0f);\n'
                             '\tfloat h01 = Get_Height(i, j + 1);\n')],
}
