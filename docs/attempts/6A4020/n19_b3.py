HYPOTHESIS = ('N19 0x6A4020 b3 (6 rows, order). workflow 3.1.2 "File-scope const float operand order" (gd_gauge.cpp): '
              'a file-scope const in place of the literal decides the operand order; the turn rate 0.002 and the 1.0 as '
              'file-scope consts in both positions (no prior batch used a named constant here)')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020

BLANK = '\n\n\n\n// 0x6A3D60\n'
TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'

def head(h):
    return (BLANK, '\n\n\n' + h + '// 0x6A3D60\n')

RATE = 'static const float TURN_RATE = 0.002f;\n'
RATE_NS = 'const float TURN_RATE = 0.002f;\n'
ONE = 'static const float FULL = 1.0f;\n'
BOTH = 'static const float TURN_RATE = 0.002f; static const float FULL = 1.0f;\n'

def t(s, h):
    return [head(h), (TURN, '\t\t' + s + '\n')]

FORMS = {
    'rate_r': t('Angle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * TURN_RATE);', RATE),
    'rate_l': t('Angle += (1.0f - distance / range) * (TURN_RATE * WW3D::Get_Frame_Time());', RATE),
    'rate_r_tfirst': t('Angle += (WW3D::Get_Frame_Time() * TURN_RATE) * (1.0f - distance / range);', RATE),
    'rate_l_tfirst': t('Angle += (TURN_RATE * WW3D::Get_Frame_Time()) * (1.0f - distance / range);', RATE),
    'rate_ns_r': t('Angle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * TURN_RATE);', RATE_NS),
    'one': t('Angle += (FULL - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);', ONE),
    'one_tfirst': t('Angle += (WW3D::Get_Frame_Time() * 0.002f) * (FULL - distance / range);', ONE),
    'both': t('Angle += (FULL - distance / range) * (WW3D::Get_Frame_Time() * TURN_RATE);', BOTH),
    'both_tfirst': t('Angle += (WW3D::Get_Frame_Time() * TURN_RATE) * (FULL - distance / range);', BOTH),
    'local_const_rate': [(TURN, '\t\tconst float rate = 0.002f; Angle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * rate);\n')],
}
