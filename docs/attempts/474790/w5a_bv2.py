HYPOTHESIS = ('W5a bv2: xi\'s first definition moved (night 2026-11-28 lever 3 applied to an int: initialise at the '
              'declaration / move the definition): function-scope xi, xi reset after the inner loop, xi set at the '
              'top of the outer body before j-dependent work')
FILE = 'app/shared/unknown_474530.cpp'
SYMBOL = '?Build_Vertices@LandPatchClass@@QAEXHHMM@Z'
ADDRESS = 0x474790

HEAD_OLD = '\t\t\tint xi = x;\n\t\t\tfor (int i = 0; i < Size; i++, xi++) {\n'
LOOP_OLD = '\t\tfor (int j = 0; j < Size; j++) {\n'
FORMS = {
    'fnscope': [(LOOP_OLD, '\t\tint xi;\n\t\tfor (int j = 0; j < Size; j++) {\n'),
                (HEAD_OLD, '\t\t\txi = x;\n\t\t\tfor (int i = 0; i < Size; i++, xi++) {\n')],
    'fnscope_i': [(LOOP_OLD, '\t\tint i, xi;\n\t\tfor (int j = 0; j < Size; j++) {\n'),
                  (HEAD_OLD, '\t\t\txi = x;\n\t\t\tfor (i = 0; i < Size; i++, xi++) {\n')],
    'reset_end': [(LOOP_OLD, '\t\tint xi = x;\n\t\tfor (int j = 0; j < Size; j++, xi = x) {\n'),
                  (HEAD_OLD, '\t\t\tfor (int i = 0; i < Size; i++, xi++) {\n')],
    'xi_first': [(LOOP_OLD, '\t\tfor (int j = 0; j < Size; j++) {\n'),
                 (HEAD_OLD, '\t\t\tint xi = x;\n\t\t\tint i = 0;\n\t\t\tfor (; i < Size; i++, xi++) {\n')],
    'ptr_ref': [(HEAD_OLD, '\t\t\tint xi = x;\n\t\t\tint &rx = xi;\n\t\t\tfor (int i = 0; i < Size; i++, rx++) {\n')],
}
