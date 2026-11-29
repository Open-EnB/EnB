HYPOTHESIS = ('W5a cr1 (base 73): the client keeps tmax_y and tmax on the x87 across the joins: move tmin / tmax\'s '
              'first definitions (night 2026-11-28 lever 3: declared at the block\'s top / initialised at the '
              'declaration), the y swap in the other store order, the Min as if-forms from tmax_y')
FILE = 'app/shared/heightfield.cpp'
SYMBOL = '?Cast_Ray@HeightMapClass@@QAE_NAAVRayCollisionTestClass@@@Z'
ADDRESS = 0x4647C0

TOP = '\t\t\tfloat limit = (float)(Size - 1);\n'
MM = '\t\t\tfloat tmin = WWMath::Max(tmin_x, tmin_y);\n\t\t\tfloat tmax = WWMath::Min(tmax_x, tmax_y);\n'
YS = ('\t\t\t\tif (tmin_y > tmax_y) {\n\t\t\t\t\tfloat swap = tmin_y;\n\t\t\t\t\ttmin_y = tmax_y;\n'
      '\t\t\t\t\ttmax_y = swap;\n\t\t\t\t}\n')
YS_REV = ('\t\t\t\tif (tmin_y > tmax_y) {\n\t\t\t\t\tfloat swap = tmax_y;\n\t\t\t\t\ttmax_y = tmin_y;\n'
          '\t\t\t\t\ttmin_y = swap;\n\t\t\t\t}\n')
FORMS = {
    'tmax_top': [(TOP, '\t\t\tfloat tmax;\n' + TOP),
                 (MM, '\t\t\tfloat tmin = WWMath::Max(tmin_x, tmin_y);\n\t\t\ttmax = WWMath::Min(tmax_x, tmax_y);\n')],
    'both_top': [(TOP, '\t\t\tfloat tmin;\n\t\t\tfloat tmax;\n' + TOP),
                 (MM, '\t\t\ttmin = WWMath::Max(tmin_x, tmin_y);\n\t\t\ttmax = WWMath::Min(tmax_x, tmax_y);\n')],
    'ys_rev': [(YS, YS_REV)],
    'ys_rev_tmax_top': [(YS, YS_REV), (TOP, '\t\t\tfloat tmax;\n' + TOP),
                        (MM, '\t\t\tfloat tmin = WWMath::Max(tmin_x, tmin_y);\n\t\t\ttmax = WWMath::Min(tmax_x, tmax_y);\n')],
    'min_if': [(MM, '\t\t\tfloat tmin = WWMath::Max(tmin_x, tmin_y);\n\t\t\tfloat tmax = tmax_y;\n'
                    '\t\t\tif (tmax_x < tmax) tmax = tmax_x;\n')],
    'min_if2': [(MM, '\t\t\tfloat tmin = WWMath::Max(tmin_x, tmin_y);\n\t\t\tfloat tmax = tmax_y;\n'
                     '\t\t\tif (tmax_x < tmax_y) tmax = tmax_x;\n')],
    'tmax_first': [(MM, '\t\t\tfloat tmax = WWMath::Min(tmax_x, tmax_y);\n\t\t\tfloat tmin = WWMath::Max(tmin_x, tmin_y);\n')],
}
