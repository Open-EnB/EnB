HYPOTHESIS = 'night 2026-11-28 lever 5 (an expansion the tie rule cuts first): Parse_And spells out Parse_And_Rest one level (as the client 0x49A900 compiles) so the first Parse_And site has no depth-3 nested expansion; the Skip_White / Is_End spenders then cut only the second Parse_And'
FILE = 'app/shared/boolpars.cpp'
SYMBOL = 'BoolParserClass::Parse'
ADDRESS = 0x49A430
BLANK = '\n\n\n\nvoid BoolParserClass::Set_Callbacks'


def blank_with(lines):
    return '\n' + ''.join(l + '\n' for l in lines) + '\n' * (3 - len(lines)) + 'void BoolParserClass::Set_Callbacks'


SKIP = '\tSKIP_WHITE(&cursor);\n'
ENDT = "\tif (*cursor != '\\n' && *cursor != '\\0') {\n"
SW = 'static inline void Skip_White(const char **p) { SKIP_WHITE(p); }'
IE = "static inline bool Is_End(const char *p) { return *p == '\\n' || *p == '\\0'; }"
AND_OLD = ('BoolNodeClass *BoolParserClass::Parse_And(const char **p)\n{\n\tBoolNodeClass *left = Parse_Factor(p);\n'
           '\tif (left == NULL) {\n\t\treturn NULL;\n\t}\n\treturn Parse_And_Rest(p, left);\n}\n')
AND_NEW = ('BoolNodeClass *BoolParserClass::Parse_And(const char **p)\n{\n\tBoolNodeClass *left = Parse_Factor(p);\n'
           '\tif (left == NULL) {\n\t\treturn NULL;\n\t}\n'
           '\tSKIP_WHITE(p); if (strncmp(*p, "&&", 2) != 0) { return left; } *p += 2; BoolNodeClass *right = Parse_Factor(p); if (right == NULL) { return NULL; } return Parse_And_Rest(p, Create_Logic(BoolOperatorClass::OP_AND, left, right));\n}\n')
OR_OLD = ('BoolNodeClass *BoolParserClass::Parse_Or(const char **p)\n{\n\tBoolNodeClass *left = Parse_And(p);\n'
          '\tif (left == NULL) {\n\t\treturn NULL;\n\t}\n\treturn Parse_Or_Rest(p, left);\n}\n')
OR_NEW = ('BoolNodeClass *BoolParserClass::Parse_Or(const char **p)\n{\n\tBoolNodeClass *left = Parse_And(p);\n'
          '\tif (left == NULL) {\n\t\treturn NULL;\n\t}\n'
          '\tSKIP_WHITE(p); if (strncmp(*p, "||", 2) != 0) { return left; } *p += 2; BoolNodeClass *right = Parse_And(p); if (right == NULL) { return NULL; } return Parse_Or_Rest(p, Create_Logic(BoolOperatorClass::OP_OR, left, right));\n}\n')
SPEND = {
    'none': [],
    'skip': [(BLANK, blank_with([SW])), (SKIP, '\tSkip_White(&cursor);\n')],
    'end': [(BLANK, blank_with([IE])), (ENDT, '\tif (!Is_End(cursor)) {\n')],
    'both': [(BLANK, blank_with([SW, IE])), (SKIP, '\tSkip_White(&cursor);\n'), (ENDT, '\tif (!Is_End(cursor)) {\n')],
}
FORMS = {}
for k, v in SPEND.items():
    FORMS['and_' + k] = [(AND_OLD, AND_NEW)] + v
    FORMS['andor_' + k] = [(AND_OLD, AND_NEW), (OR_OLD, OR_NEW)] + v
    FORMS['or_' + k] = [(OR_OLD, OR_NEW)] + v
