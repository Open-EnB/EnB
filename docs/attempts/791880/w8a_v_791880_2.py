HYPOTHESIS = "0x791880: the g / o / second-vowel stores of 1 merge (cross-jump) when their branches reach one join: returns in each arm, the consonant path as an early-exit block before the vowel switch (0x732880 lever), or the switch at function level"
FILE = 'app/client/unknown_phoneme.cpp'
SYMBOL = 'Unknown_791310Class::Unknown_791880'
ADDRESS = 0x791880

SIG = 'int Unknown_791310Class::Unknown_791880(const char *text, char prev, int *shapes)\n{\n'
HEAD = '\tint n = 1;\n\tshapes[0] = 11;\n\tshapes[1] = -1;\n\tchar c = text[1];\n'


def ucase(t, end):
	return (t + "case 'u':\n"
		+ t + "\tif (prev == 'g') {\n" + t + "\t\tshapes[1] = 1;\n" + t + "\t} else if (prev == 'l') {\n" + t + "\t\tshapes[0] = 0;\n"
		+ t + "\t} else if (prev == 's') {\n" + t + "\t\tshapes[0] = 0;\n" + t + "\t\tshapes[1] = 4;\n" + t + "\t} else {\n" + t + "\t\tshapes[0] = 0;\n" + t + "\t}\n"
		+ t + "\t" + end + "\n"
		+ t + "case 'o':\n" + t + "\tshapes[1] = 1;\n" + t + "\t" + end + "\n"
		+ t + "case 'i':\n" + t + "\tshapes[1] = 1;\n" + t + "\tif (text[2] == 's') {\n" + t + "\t\tshapes[0] = 0;\n" + t + "\t}\n" + t + "\t" + end + "\n")


ELSE_RET = "\t\tc = text[2];\n\t\tif (c != '\\0' && IS_VOWEL(c)) {\n\t\t\tshapes[1] = 1;\n\t\t} else {\n\t\t\tshapes[0] = 0;\n\t\t}\n"

ret_all = (SIG + HEAD + "\tif (c != '\\0' && IS_VOWEL(c)) {\n\t\tn = 2;\n\t\tswitch (c) {\n" + ucase('\t\t\t', 'return(n);')
	+ "\t\t}\n\t\treturn(n);\n\t}\n" + "\tc = text[2];\n\tif (c != '\\0' && IS_VOWEL(c)) {\n\t\tshapes[1] = 1;\n\t\treturn(n);\n\t}\n\tshapes[0] = 0;\n\treturn(n);\n}\n")

early = (SIG + HEAD + "\tif (c == '\\0' || !IS_VOWEL(c)) {\n" + ELSE_RET + "\t\treturn(n);\n\t}\n\tn = 2;\n\tswitch (c) {\n" + ucase('\t\t', 'break;')
	+ "\t}\n\treturn(n);\n}\n")

early_ret = (SIG + HEAD + "\tif (c == '\\0' || !IS_VOWEL(c)) {\n" + ELSE_RET + "\t\treturn(n);\n\t}\n\tn = 2;\n\tswitch (c) {\n" + ucase('\t\t', 'return(n);')
	+ "\t}\n\treturn(n);\n}\n")

else_first = (SIG + HEAD + "\tif (c == '\\0' || !IS_VOWEL(c)) {\n" + ELSE_RET + "\t} else {\n\t\tn = 2;\n\t\tswitch (c) {\n" + ucase('\t\t\t', 'break;')
	+ "\t\t}\n\t}\n\treturn(n);\n}\n")

ret2 = ret_all.replace('return(n);', 'return(2);', 4)

FORMS = {
	'ret_all': ret_all,
	'early': early,
	'early_ret': early_ret,
	'else_first': else_first,
	'ret2': ret2,
}
