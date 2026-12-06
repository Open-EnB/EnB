HYPOTHESIS = ('N19 0x6A4020 b11 (6 rows, order). Following p8 (the time factor must reach need 2 yet assemble as '
              'fild; fmul 0.002): unit forms whose tree has two float nodes VC6 may fold to the one 0.002 multiply late '
              '(ms / 1000 * 2, 2 * (ms / 1000), a plain non-const rate local, seconds from an inline layer)')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020

TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'
X = '(1.0f - distance / range)'
T = 'WW3D::Get_Frame_Time()'

def t(s):
    return [(TURN, '\t\t' + s + '\n')]

FORMS = {
    'sec_x2_r': t('Angle += ' + X + ' * (' + T + ' / 1000.0f * 2.0f);'),
    'sec_x2_l': t('Angle += (' + T + ' / 1000.0f * 2.0f) * ' + X + ';'),
    'x2_sec_r': t('Angle += ' + X + ' * (2.0f * (' + T + ' / 1000.0f));'),
    'sec_mul_r': t('Angle += ' + X + ' * (' + T + ' * 0.001f * 2.0f);'),
    'rate_var_r': t('float rate = 0.002f; Angle += ' + X + ' * (' + T + ' * rate);'),
    'rate_var_l': t('float rate = 0.002f; Angle += (rate * ' + T + ') * ' + X + ';'),
    'neg_rate': t('Angle += ' + X + ' * -(' + T + ' * -0.002f);'),
}
