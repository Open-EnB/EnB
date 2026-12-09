HYPOTHESIS = "0x46AA40 (VIDTEST 0x406F70 is the same code): J stored before I is a right-to-left argument evaluation: the neighbours come from Vector2i(i, j) / a copy of the cell / operator[], not from member stores"
FILE = 'app/shared/land.cpp'
SYMBOL = 'LandClass::Limit_Levels'
ADDRESS = 0x46AA40
N1 = "			next.J = cell.J;\n			next.I = cell.I + 1;\n"
N2 = "			next.I = cell.I - 1;\n"
N3 = "			next.I = cell.I;\n			next.J = cell.J + 1;\n"
N4 = "			next.J = cell.J - 1;\n"
T = lambda e: "			next = Vector2i(%s);\n" % e
FORMS = {
 'ctor1': [(N1, T('cell.I + 1, cell.J'))],
 'ctor3': [(N3, T('cell.I, cell.J + 1'))],
 'ctor13': [(N1, T('cell.I + 1, cell.J')), (N3, T('cell.I, cell.J + 1'))],
 'ctor12': [(N1, T('cell.I + 1, cell.J')), (N2, T('cell.I - 1, cell.J'))],
 'ctorall': [(N1, T('cell.I + 1, cell.J')), (N2, T('cell.I - 1, cell.J')), (N3, T('cell.I, cell.J + 1')), (N4, T('cell.I, cell.J - 1'))],
 'copy1': [(N1, "			next = cell;\n			next.I++;\n")],
 'copy3': [(N3, "			next = cell;\n			next.J++;\n")],
 'copy13': [(N1, "			next = cell;\n			next.I++;\n"), (N3, "			next = cell;\n			next.J++;\n")],
 'copy13p': [(N1, "			next = cell;\n			next.I = cell.I + 1;\n"), (N3, "			next = cell;\n			next.J = cell.J + 1;\n")],
 'full24': [(N2, "			next.J = cell.J;\n" + N2), (N4, "			next.I = cell.I;\n" + N4)],
 'comm': [(N1, N1.replace('cell.I + 1', '1 + cell.I')), (N3, N3.replace('cell.J + 1', '1 + cell.J'))],
}
