HYPOTHESIS = ('W5a hd3 (on c2y, 12 rows): the client\'s last height load (through Heights) waits for the store of '
              'h00 (fstp [esp+0x18]) as if h00 could alias it: h00 address-taken (night 2026-11-28 lever 4: the '
              'client took its address), by reference or pointer at its uses')
FILE = 'app/shared/heightfield.cpp'
SYMBOL = '?Get_Downhill@HeightMapClass@@QAEXPAVVector3@@ABVVector2@@@Z'
ADDRESS = 0x463F00

C2 = '\t\tcase 2:\n\t\t\td.X = 1.0f - tx;\n\t\t\td.Y = 1.0f - ty;\n\t\t\tbreak;\n'
C2Y = '\t\tcase 2:\n\t\t\td.Y = 1.0f - ty;\n\t\t\td.X = 1.0f - tx;\n\t\t\tbreak;\n'
BASE = [(C2, C2Y)]
T0 = '\tif (lowest > h00) {\n\t\tcorner = 0;\n\t\tlowest = h00;\n\t}\n'
H11 = '\tfloat h11 = Get_Height(i + 1, j + 1);\n'
FORMS = {
    'ref_t0': BASE + [(T0, '\tconst float &r00 = h00;\n\tif (lowest > r00) {\n\t\tcorner = 0;\n\t\tlowest = r00;\n\t}\n')],
    'ptr_t0': BASE + [(T0, '\tconst float *p00 = &h00;\n\tif (lowest > *p00) {\n\t\tcorner = 0;\n\t\tlowest = *p00;\n\t}\n')],
    'ref_decl': BASE + [(H11, H11 + '\tfloat &r00 = h00;\n'),
                        (T0, '\tif (lowest > r00) {\n\t\tcorner = 0;\n\t\tlowest = r00;\n\t}\n')],
    'dead_addr': BASE + [('\t*direction = d;\n}\n\n// NOT EXACT: frame (0x464290',
                          '\t*direction = d;\n\treturn;\n\tif (0) Get_Vertex(0, 0, (Vector3 *)&h00);\n}\n\n// NOT EXACT: frame (0x464290')],
    'ref_h11_after': BASE + [(H11, '\tconst float &r00 = h00;\n' + H11),
                             (T0, '\tif (lowest > r00) {\n\t\tcorner = 0;\n\t\tlowest = r00;\n\t}\n')],
}
