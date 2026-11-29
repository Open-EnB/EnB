HYPOTHESIS = "0x791880: g / o jump to the second-letter vowel's shapes[1] = 1 (shared label: the client's CFG) with the constant 1 kept in edi by a chained constant assignment (0x6FEAC0 lever) or n read as the stored value"
FILE = 'app/client/unknown_phoneme.cpp'
SYMBOL = 'Unknown_791310Class::Unknown_791880'
ADDRESS = 0x791880

G = ("if (prev == 'g') {\n\t\t\t\t\tshapes[1] = 1;", "if (prev == 'g') {\n\t\t\t\t\tgoto second_vowel;")
O = ("case 'o':\n\t\t\t\tshapes[1] = 1;\n\t\t\t\tbreak;", "case 'o':\n\t\t\t\tgoto second_vowel;")
L = ("if (c != '\\0' && IS_VOWEL(c)) {\n\t\t\tshapes[1] = 1;", "if (c != '\\0' && IS_VOWEL(c)) {\nsecond_vowel:\n\t\t\tshapes[1] = 1;")
LN = ("if (c != '\\0' && IS_VOWEL(c)) {\n\t\t\tshapes[1] = 1;", "if (c != '\\0' && IS_VOWEL(c)) {\nsecond_vowel:\n\t\t\tshapes[1] = n;")
LO = ("if (c != '\\0' && IS_VOWEL(c)) {\n\t\t\tshapes[1] = 1;", "if (c != '\\0' && IS_VOWEL(c)) {\nsecond_vowel:\n\t\t\tshapes[1] = one;")
ONE = ("\tint n = 1;\n", "\tint one = 1;\n\tint n = one;\n")
CH = ("\tint n = 1;\n", "\tint n;\n")
CH2 = ("\tshapes[1] = -1;\n", "\tshapes[1] = -1;\n\tn = 1;\n")
I1 = ("\t\t\t\tshapes[1] = 1;\n\t\t\t\tif (text[2] == 's')", "\t\t\t\tshapes[1] = one;\n\t\t\t\tif (text[2] == 's')")

FORMS = {
	'goto3': [G, O, L],
	'goto3_one': [G, O, LO, ONE, I1],
	'goto_g': [G, L],
	'goto3_late_n': [G, O, L, CH, CH2],
	'goto_g_late_n': [G, L, CH, CH2],
}
