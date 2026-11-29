HYPOTHESIS = 'v49_2 andor_both (exact Parse, but Parse_And/Or/Or_Rest/Factor lose) moved into two inline members used by Parse only, so the real members keep their bodies; second Parse_And of the unrolled Or level as the real member (the client call 0x49A900) or the unrolled one'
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
SITE = '\tBoolNodeClass *root = Parse_Or(&cursor);\n'
SITE_NEW = '\tBoolNodeClass *root = Parse_Or_Unrolled(&cursor);\n'
GAP = '\treturn p;\n}\n\n\n// NOT EXACT: inline budget, the client calls the second Parse_And'
AND_U = ('inline BoolNodeClass *BoolParserClass::Parse_And_Unrolled(const char **p) { BoolNodeClass *left = Parse_Factor(p); if (left == NULL) { return NULL; } '
         'SKIP_WHITE(p); if (strncmp(*p, "&&", 2) != 0) { return left; } *p += 2; BoolNodeClass *right = Parse_Factor(p); if (right == NULL) { return NULL; } '
         'return Parse_And_Rest(p, Create_Logic(BoolOperatorClass::OP_AND, left, right)); }')


def or_u(second):
    return ('inline BoolNodeClass *BoolParserClass::Parse_Or_Unrolled(const char **p) { BoolNodeClass *left = Parse_And_Unrolled(p); if (left == NULL) { return NULL; } '
            'SKIP_WHITE(p); if (strncmp(*p, "||", 2) != 0) { return left; } *p += 2; BoolNodeClass *right = ' + second + '(p); if (right == NULL) { return NULL; } '
            'return Parse_Or_Rest(p, Create_Logic(BoolOperatorClass::OP_OR, left, right)); }')


H = 'app/shared/boolpars.h'
H_OLD = '\tBoolEvaluatorClass *Get_Callback(char *name);'
H_LINE_OLD = '\n\n\tBoolEvaluatorMap *EvaluatorCallbacks;'
H_LINE_NEW = ('\n\tBoolNodeClass *Parse_Or_Unrolled(const char **p); BoolNodeClass *Parse_And_Unrolled(const char **p);'
              '	// Parse\'s inline copies of Parse_Or / Parse_And, one level of the rest unrolled  // NAME 2: describes what it does\n\tBoolEvaluatorMap *EvaluatorCallbacks;')

SPEND = {
    'none': [],
    'skip': [(BLANK, blank_with([SW])), (SKIP, '\tSkip_White(&cursor);\n')],
    'end': [(BLANK, blank_with([IE])), (ENDT, '\tif (!Is_End(cursor)) {\n')],
    'both': [(BLANK, blank_with([SW, IE])), (SKIP, '\tSkip_White(&cursor);\n'), (ENDT, '\tif (!Is_End(cursor)) {\n')],
}


def hunks(second, spend):
    h = [(FILE, SITE, SITE_NEW), (FILE, GAP, '\treturn p;\n}\n' + AND_U + '\n' + or_u(second) + '\n// NOT EXACT: inline budget, the client calls the second Parse_And'),
         (H, H_LINE_OLD, H_LINE_NEW)]
    for old, new in SPEND[spend]:
        h.append((FILE, old, new))
    return h


FORMS = {}
for s in SPEND:
    FORMS['real_' + s] = hunks('Parse_And', s)
    FORMS['unr_' + s] = hunks('Parse_And_Unrolled', s)
