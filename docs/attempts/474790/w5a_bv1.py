HYPOTHESIS = ('W5a bv1: the client sets xi = x after the inner loop guard (a preheader store): forms that put xi\'s '
              'first definition after the guard (a manual guard + do-while, xi block-scoped at its first assignment '
              '(night 2026-11-28 lever 9), a while loop)')
FILE = 'app/shared/unknown_474530.cpp'
SYMBOL = '?Build_Vertices@LandPatchClass@@QAEXHHMM@Z'
ADDRESS = 0x474790

HEAD_OLD = '\t\t\tint xi = x;\n\t\t\tfor (int i = 0; i < Size; i++, xi++) {\n'
BODY_END_OLD = '\t\t\t\tvertex->U2 = u * detail_u;\n\t\t\t\tvertex++;\n\t\t\t}\n\t\t}\n'

FORMS = {
    # manual rotation: guard, then xi, then do-while
    'dowhile': [(HEAD_OLD, '\t\t\tint i = 0;\n\t\t\tif (i < Size) {\n\t\t\tint xi = x;\n\t\t\tdo {\n'),
                (BODY_END_OLD, '\t\t\t\tvertex->U2 = u * detail_u;\n\t\t\t\tvertex++;\n\t\t\t\ti++, xi++;\n'
                 '\t\t\t} while (i < Size);\n\t\t\t}\n\t\t}\n')],
    'dowhile_sz': [(HEAD_OLD, '\t\t\tif (Size > 0) {\n\t\t\tint i = 0;\n\t\t\tint xi = x;\n\t\t\tdo {\n'),
                   (BODY_END_OLD, '\t\t\t\tvertex->U2 = u * detail_u;\n\t\t\t\tvertex++;\n\t\t\t\ti++;\n\t\t\t\txi++;\n'
                    '\t\t\t} while (i < Size);\n\t\t\t}\n\t\t}\n')],
    'while': [(HEAD_OLD, '\t\t\tint i = 0;\n\t\t\tint xi = x;\n\t\t\twhile (i < Size) {\n'),
              (BODY_END_OLD, '\t\t\t\tvertex->U2 = u * detail_u;\n\t\t\t\tvertex++;\n\t\t\t\ti++, xi++;\n'
               '\t\t\t}\n\t\t}\n')],
    # xi declared uninitialised in the row, set in the for-init after i
    'forinit_assign': [(HEAD_OLD, '\t\t\tint xi;\n\t\t\tfor (int i = (xi = x, 0); i < Size; i++, xi++) {\n')],
    # j + y hoisted as a row local, x read through a row copy
    'rowcopy': [(HEAD_OLD, '\t\t\tint x0 = x;\n\t\t\tint xi = x0;\n\t\t\tfor (int i = 0; i < Size; i++, xi++) {\n')],
    # xi a for-scope counter that the loop condition does not test, declared second
    'forpair2': [(HEAD_OLD, '\t\t\tfor (int i = 0, xi = x; i < Size; xi++, i++) {\n')],
}
