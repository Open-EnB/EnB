HYPOTHESIS = "0x791880: the shared-label CFG (g / o goto the second vowel's shapes[1] = 1) with the 1 held by a variable (n's initialiser and the stores read it): the client's mov edi, 1 / mov eax, edi"
FILE = 'app/client/unknown_phoneme.cpp'
SYMBOL = 'Unknown_791310Class::Unknown_791880'
ADDRESS = 0x791880

H = 'int *shapes)\n{\n\tint n = 1;\n\tshapes[0] = 11;\n\tshapes[1] = -1;\n\tchar c = text[1];\n\tif (c != \'\\0\' && IS_VOWEL(c)) {\n\t\tn = 2;\n\t\tswitch (c) {\n\t\t\tcase \'u\':\n\t\t\t\tif (prev == \'g\') {'
G = ("if (prev == 'g') {\n\t\t\t\t\tshapes[1] = 1;", "if (prev == 'g') {\n\t\t\t\t\tgoto second_vowel;")
O = ("case 'o':\n\t\t\t\tshapes[1] = 1;\n\t\t\t\tbreak;\n\t\t\tcase 'i':\n\t\t\t\tshapes[1] = 1;\n\t\t\t\tif (text[2] == 's') {\n\t\t\t\t\tshapes[0] = 0;\n\t\t\t\t}\n\t\t\t\tbreak;\n\t\t}\n\t} else {\n\t\tc = text[2];\n\t\tif (c != '\\0' && IS_VOWEL(c)) {\n\t\t\tshapes[1] = 1;\n\t\t} else {\n\t\t\tshapes[0] = 0;\n\t\t}\n\t}\n\treturn(n);\n}\n\n// 0x791970")


def rest(o_goto, istore, lstore):
	o = "case 'o':\n\t\t\t\tgoto second_vowel;\n" if o_goto else "case 'o':\n\t\t\t\tshapes[1] = %s;\n\t\t\t\tbreak;\n" % lstore
	return (O, o + "\t\t\tcase 'i':\n\t\t\t\tshapes[1] = %s;\n\t\t\t\tif (text[2] == 's') {\n\t\t\t\t\tshapes[0] = 0;\n\t\t\t\t}\n\t\t\t\tbreak;\n\t\t}\n\t} else {\n\t\tc = text[2];\n\t\tif (c != '\\0' && IS_VOWEL(c)) {\nsecond_vowel:\n\t\t\tshapes[1] = %s;\n\t\t} else {\n\t\t\tshapes[0] = 0;\n\t\t}\n\t}\n\treturn(n);\n}\n\n// 0x791970" % (istore, lstore))


def head(decl):
	return (H, H.replace('\tint n = 1;\n', decl))


FORMS = {
	'one_all': [head('\tint one = 1;\n\tint n = one;\n'), G, rest(True, 'one', 'one')],
	'one_label': [head('\tint one = 1;\n\tint n = one;\n'), G, rest(True, '1', 'one')],
	'one_noinit': [head('\tint one = 1;\n\tint n = 1;\n'), G, rest(True, 'one', 'one')],
	'one_after': [head('\tint n = 1;\n\tint one = n;\n'), G, rest(True, 'one', 'one')],
	'one_gonly': [head('\tint one = 1;\n\tint n = one;\n'), G, rest(False, 'one', 'one')],
}
