HYPOTHESIS = 'night 2026-11-28 lever 5 (__forceinline re-inlines a nested site dead reads cannot reach): the Skip_White / Is_End spenders cut the second Parse_And (client) and the first Parse_And_Rest (tie); __forceinline on Parse_And_Rest re-inlines the latter'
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
AR = 'BoolNodeClass *BoolParserClass::Parse_And_Rest(const char **p, BoolNodeClass *left)\n'
AR_F = '__forceinline BoolNodeClass *BoolParserClass::Parse_And_Rest(const char **p, BoolNodeClass *left)\n'
AND = 'BoolNodeClass *BoolParserClass::Parse_And(const char **p)\n{'
FAC_F = '__forceinline BoolNodeClass *BoolParserClass::Parse_Factor(const char **p)\n'
FAC = 'BoolNodeClass *BoolParserClass::Parse_Factor(const char **p)\n'
SPEND = {
    'none': [],
    'skip': [(BLANK, blank_with([SW])), (SKIP, '\tSkip_White(&cursor);\n')],
    'end': [(BLANK, blank_with([IE])), (ENDT, '\tif (!Is_End(cursor)) {\n')],
    'both': [(BLANK, blank_with([SW, IE])), (SKIP, '\tSkip_White(&cursor);\n'), (ENDT, '\tif (!Is_End(cursor)) {\n')],
}
FORMS = {}
for k, v in SPEND.items():
    FORMS['sp_' + k] = list(v)
    FORMS['fi_' + k] = [(AR, AR_F)] + v
