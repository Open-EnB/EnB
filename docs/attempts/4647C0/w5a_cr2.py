HYPOTHESIS = ('W5a cr2 (base 73): the client subtracts the float x0 / y0 from ceil / floor (fsub dword) and pushes the '
              'shared double copy\'s halves; ours subtracts the double copy: the error terms as float - float '
              '(WWMath::Ceil / Floor, ceilf / floorf, a float cast of the call) (night 2026-11-28 lever 3: the '
              'operand\'s definition decides what is loaded)')
FILE = 'app/shared/heightfield.cpp'
SYMBOL = '?Cast_Ray@HeightMapClass@@QAE_NAAVRayCollisionTestClass@@@Z'
ADDRESS = 0x4647C0

EX = ('\t\t\terr_x = (float)(ceil(x0) - x0);\n\t\t} else {\n\t\t\terr_x = (float)(x0 - floor(x0));\n')
EY = ('\t\t\terr_y = (float)(ceil(y0) - y0);\n\t\t} else {\n\t\t\terr_y = (float)(y0 - floor(y0));\n')


def form(c, f):
    return [(EX, '\t\t\terr_x = %s(x0) - x0;\n\t\t} else {\n\t\t\terr_x = x0 - %s(x0);\n' % (c, f)),
            (EY, '\t\t\terr_y = %s(y0) - y0;\n\t\t} else {\n\t\t\terr_y = y0 - %s(y0);\n' % (c, f))]


FORMS = {
    'wwmath': form('WWMath::Ceil', 'WWMath::Floor'),
    'ceilf': form('ceilf', 'floorf'),
    'castcall': form('(float)ceil', '(float)floor'),
    'nocast': [(EX, '\t\t\terr_x = ceil(x0) - x0;\n\t\t} else {\n\t\t\terr_x = x0 - floor(x0);\n'),
               (EY, '\t\t\terr_y = ceil(y0) - y0;\n\t\t} else {\n\t\t\terr_y = y0 - floor(y0);\n')],
    'wwmath_x_only': form('WWMath::Ceil', 'WWMath::Floor')[:1],
}
