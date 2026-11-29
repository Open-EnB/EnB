import sys
sys.path.insert(0, r'C:/EnBDevelopment/EnB/.work/wt/W8a/.work/W8a')
HYPOTHESIS = '0x5BECF0: one named line pointer reassigned per use (0x510D40 lever) / block-scoped per case keeps each line as a real pointer (edi) so its Font is read after the stores'
FILE = 'app/client/ui_mfd.cpp'
SYMBOL = 'Unknown5BE980Class::Unknown_90'
ADDRESS = 0x5BECF0

CASES = '''			case 0:
			case 1:
			case 2:
			case 3:
			case 4:
			case 9:
			case 10:
			case 11:
			case 12:
			case 0x19:
			case 0x25:
			case 0x26:
'''


def form(pre, blk):
	s = 'void Unknown5BE980Class::Unknown_90()\n{\n' + pre
	s += '\tif (Object != NULL) {\n\t\tswitch (Object->Type) {\n' + CASES
	s += blk(1, 3, '\t\t\t\t') + '\t\t\t\tbreak;\n\t\t\tdefault:\n' + blk(0, 0, '\t\t\t\t') + '\t\t\t\tbreak;\n\t\t}\n'
	s += '\t} else {\n' + blk(0, 0, '\t\t') + '\t}\n}\n'
	return s


def reassigned(a, b, t):
	return t + 'line = &Lines[0];\n' + t + 'Set_Type(*line, %d);\n' % a + t + 'line = &Lines[1];\n' + t + 'Set_Type(*line, %d);\n' % b


def blockptr(a, b, t):
	return (t + '{\n' + t + '\tInfoLineStruct *line = &Lines[0];\n' + t + '\tSet_Type(*line, %d);\n' % a + t + '}\n'
		+ t + '{\n' + t + '\tInfoLineStruct *line = &Lines[1];\n' + t + '\tSet_Type(*line, %d);\n' % b + t + '}\n')


def blockref(a, b, t):
	return (t + '{\n' + t + '\tInfoLineStruct &line = Lines[0];\n' + t + '\tSet_Type(line, %d);\n' % a + t + '}\n'
		+ t + '{\n' + t + '\tInfoLineStruct &line = Lines[1];\n' + t + '\tSet_Type(line, %d);\n' % b + t + '}\n')


def caseonly(inner, plain):
	def f(a, b, t):
		return inner(a, b, t) if a else plain(a, b, t)
	return f


def plain(a, b, t):
	return t + 'Set_Type(Lines[0], %d);\n' % a + t + 'Set_Type(Lines[1], %d);\n' % b


FORMS = {
	'reassigned': form('\tInfoLineStruct *line;\n', reassigned),
	'blockptr': form('', blockptr),
	'blockref': form('', blockref),
	'case_reassigned': form('\tInfoLineStruct *line;\n', caseonly(reassigned, plain)),
	'case_blockptr': form('', caseonly(blockptr, plain)),
	'case_blockref': form('', caseonly(blockref, plain)),
}
