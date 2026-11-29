HYPOTHESIS = "0x791880: the second-letter vowel test as an else-if arm of the first-letter one (one join with the switch's break) lets cross-jumping merge its shapes[1] = 1 with g / o while the constant keeps edi"
FILE = 'app/client/unknown_phoneme.cpp'
SYMBOL = 'Unknown_791310Class::Unknown_791880'
ADDRESS = 0x791880

ELSE = ("\t} else {\n\t\tc = text[2];\n\t\tif (c != '\\0' && IS_VOWEL(c)) {\n\t\t\tshapes[1] = 1;\n\t\t} else {\n\t\t\tshapes[0] = 0;\n\t\t}\n\t}\n\treturn(n);\n}\n\n// 0x791970")
ELSEIF = ("\t} else if ((c = text[2]) != '\\0' && IS_VOWEL(c)) {\n\t\tshapes[1] = 1;\n\t} else {\n\t\tshapes[0] = 0;\n\t}\n\treturn(n);\n}\n\n// 0x791970")
ELSEIF2 = ("\t} else if (text[2] != '\\0' && IS_VOWEL(text[2])) {\n\t\tshapes[1] = 1;\n\t} else {\n\t\tshapes[0] = 0;\n\t}\n\treturn(n);\n}\n\n// 0x791970")
GL = ("if (prev == 'g') {\n\t\t\t\t\tshapes[1] = 1;", "if (prev == 'g') {\ng_vowel:\n\t\t\t\t\tshapes[1] = 1;")
VG = ("\t\tif (c != '\\0' && IS_VOWEL(c)) {\n\t\t\tshapes[1] = 1;\n\t\t} else {\n\t\t\tshapes[0] = 0;\n\t\t}\n\t}\n\treturn(n);\n}\n\n// 0x791970",
	"\t\tif (c != '\\0' && IS_VOWEL(c)) {\n\t\t\tgoto g_vowel;\n\t\t} else {\n\t\t\tshapes[0] = 0;\n\t\t}\n\t}\n\treturn(n);\n}\n\n// 0x791970")

FORMS = {
	'elseif': [(ELSE[0] if False else ELSE, ELSEIF)],
	'elseif_text2': [(ELSE, ELSEIF2)],
	'vowel_goto_g': [GL, VG],
}
