HYPOTHESIS = ('W5a hd1: the client keeps case 2 and case 3 apart (no tail merge): cases in another source order, '
              'case 2 / case 3 with Y stored first, combined with tx / ty declared in the other order (night '
              '2026-11-28 lever 3: the x87 / slot order follows the first definitions)')
FILE = 'app/shared/heightfield.cpp'
SYMBOL = '?Get_Downhill@HeightMapClass@@QAEXPAVVector3@@ABVVector2@@@Z'
ADDRESS = 0x463F00

C2 = '\t\tcase 2:\n\t\t\td.X = 1.0f - tx;\n\t\t\td.Y = 1.0f - ty;\n\t\t\tbreak;\n'
C3 = '\t\tcase 3:\n\t\t\td.X = -tx;\n\t\t\td.Y = 1.0f - ty;\n\t\t\tbreak;\n'
C2Y = '\t\tcase 2:\n\t\t\td.Y = 1.0f - ty;\n\t\t\td.X = 1.0f - tx;\n\t\t\tbreak;\n'
C3Y = '\t\tcase 3:\n\t\t\td.Y = 1.0f - ty;\n\t\t\td.X = -tx;\n\t\t\tbreak;\n'
TXY = '\tfloat tx = fx - i;\n\tfloat ty = fy - j;\n'
TYX = '\tfloat ty = fy - j;\n\tfloat tx = fx - i;\n'
TXY_DECL = '\tfloat tx = fx - i, ty = fy - j;\n'
FORMS = {
    'order_0132': [(C2 + C3, C3 + C2)],
    'c2y': [(C2, C2Y)],
    'c2y_tyx': [(C2, C2Y), (TXY, TYX)],
    'c3y_tyx': [(C3, C3Y), (TXY, TYX)],
    'c2y_c3y': [(C2 + C3, C2Y + C3Y)],
    'c3y_txydecl': [(C3, C3Y), (TXY, TXY_DECL)],
    'order_0132_c3y': [(C2 + C3, C3Y + C2)],
}
