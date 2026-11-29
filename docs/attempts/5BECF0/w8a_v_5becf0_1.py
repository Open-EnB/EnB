HYPOTHESIS = '0x5BECF0: the case block loads Font through the line (edi+0x40) after the stores: a named line reference / pointer / self alias (night lever 2) or an early return on no Object (0x732880) changes the scheduling'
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


def body(pre, a, b, sw='Object->Type', early=False):
	s = 'void Unknown5BE980Class::Unknown_90()\n{\n' + pre
	if early:
		s += '\tif (Object == NULL) {\n\t\t%s0);\n\t\t%s0);\n\t\treturn;\n\t}\n' % (a, b)
		s += '\tswitch (%s) {\n' % sw + CASES.replace('\t\t\t', '\t\t')
		s += '\t\t\t%s1);\n\t\t\t%s3);\n\t\t\tbreak;\n\t\tdefault:\n\t\t\t%s0);\n\t\t\t%s0);\n\t\t\tbreak;\n\t}\n}\n' % (a, b, a, b)
		return s
	s += '\tif (Object != NULL) {\n\t\tswitch (%s) {\n' % sw + CASES
	s += '\t\t\t\t%s1);\n\t\t\t\t%s3);\n\t\t\t\tbreak;\n\t\t\tdefault:\n\t\t\t\t%s0);\n\t\t\t\t%s0);\n\t\t\t\tbreak;\n\t\t}\n' % (a, b, a, b)
	s += '\t} else {\n\t\t%s0);\n\t\t%s0);\n\t}\n}\n' % (a, b)
	return s


A0 = 'Set_Type(Lines[0], '
B0 = 'Set_Type(Lines[1], '
FORMS = {
	'ref_locals': body('\tInfoLineStruct &line0 = Lines[0];\n\tInfoLineStruct &line1 = Lines[1];\n', 'Set_Type(line0, ', 'Set_Type(line1, '),
	'ptr_lines': body('\tInfoLineStruct *lines = Lines;\n', 'Set_Type(lines[0], ', 'Set_Type(lines[1], '),
	'self': body('\tUnknown5BE980Class *self = this;\n', 'self->Set_Type(self->Lines[0], ', 'self->Set_Type(self->Lines[1], '),
	'early': body('', A0, B0, early=True),
	'type_local': body('', A0, B0).replace('\tif (Object != NULL) {\n\t\tswitch (Object->Type) {', '\tif (Object != NULL) {\n\t\tint type = Object->Type;\n\t\tswitch (type) {'),
	'early_ref': body('\tInfoLineStruct &line0 = Lines[0];\n\tInfoLineStruct &line1 = Lines[1];\n', 'Set_Type(line0, ', 'Set_Type(line1, ', early=True),
	'ptr_plus': body('', 'Set_Type(*(Lines + 0), ', 'Set_Type(*(Lines + 1), '),
}
