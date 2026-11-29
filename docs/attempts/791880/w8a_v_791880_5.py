HYPOTHESIS = "0x791880: the shared-label CFG with the vowel test as an inline bool helper (its true / false constants count as uses of 1, so VC6 keeps the 1 in edi as the client)"
FILE = 'app/client/unknown_phoneme.cpp'
SYMBOL = 'Unknown_791310Class::Unknown_791880'
ADDRESS = 0x791880

G = ("if (prev == 'g') {\n\t\t\t\t\tshapes[1] = 1;", "if (prev == 'g') {\n\t\t\t\t\tgoto second_vowel;")
O = ("case 'o':\n\t\t\t\tshapes[1] = 1;\n\t\t\t\tbreak;\n\t\t\tcase 'i':", "case 'o':\n\t\t\t\tgoto second_vowel;\n\t\t\tcase 'i':")
L = ("\t\tc = text[2];\n\t\tif (c != '\\0' && IS_VOWEL(c)) {\n\t\t\tshapes[1] = 1;\n\t\t} else {\n\t\t\tshapes[0] = 0;\n\t\t}\n\t}\n\treturn(n);\n}\n\n// 0x791970",
	"\t\tc = text[2];\n\t\tif (c != '\\0' && IS_VOWEL(c)) {\nsecond_vowel:\n\t\t\tshapes[1] = 1;\n\t\t} else {\n\t\t\tshapes[0] = 0;\n\t\t}\n\t}\n\treturn(n);\n}\n\n// 0x791970")
SIGO = '// 0x791880\n'
H1 = 'static inline bool Is_Vowel(char c) { return(IS_VOWEL(c)); }\n'
H2 = "static inline bool Is_Vowel(char c) { if (IS_VOWEL(c)) return(true); return(false); }\n"
H3 = "static inline int Is_Vowel(char c) { return(IS_VOWEL(c) ? 1 : 0); }\n"
F1 = ("\tchar c = text[1];\n\tif (c != '\\0' && IS_VOWEL(c)) {\n\t\tn = 2;\n\t\tswitch (c) {\n\t\t\tcase 'u':\n\t\t\t\tif (prev == 'g')",
	"\tchar c = text[1];\n\tif (c != '\\0' && Is_Vowel(c)) {\n\t\tn = 2;\n\t\tswitch (c) {\n\t\t\tcase 'u':\n\t\t\t\tif (prev == 'g')")


def V(h, both=True, gotos=True):
	hunks = [(SIGO, h + SIGO), F1]
	if gotos:
		hunks += [G, O]
	l = L if gotos else (L[0], L[0])
	new = l[1].replace('IS_VOWEL(c)', 'Is_Vowel(c)') if both else l[1]
	hunks.append((l[0], new))
	return hunks


FORMS = {
	'h1': V(H1),
	'h2': V(H2),
	'h3': V(H3),
	'h1_first_only': V(H1, both=False),
	'h1_nogoto': V(H1, gotos=False),
	'h2_nogoto': V(H2, gotos=False),
}
