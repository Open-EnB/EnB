HYPOTHESIS = ('N19 0x6A4020 b2 (6 rows, order). Sethi-Ullman reading of FB23 rule: c - e has need 2 (constant leaf on the '
              'left), t * c need 1, so c - e goes first; the client needs the time factor at need 2: the constant on the '
              'LEFT of the time factor (0.002f * t) kept apart from reassociation (parenthesised right operand, a local, '
              'the conversion written out); B28 tried only the unparenthesised left-assoc 0.002f * t * X (reassociated, fimul)')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020

TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'

def t(s):
    return [(TURN, '\t\t' + s + '\n')]

FORMS = {
    'c_left_r': t('Angle += (1.0f - distance / range) * (0.002f * WW3D::Get_Frame_Time());'),
    'c_left_r_cast': t('Angle += (1.0f - distance / range) * (0.002f * (float)WW3D::Get_Frame_Time());'),
    'step_c_left_l': t('float step = 0.002f * WW3D::Get_Frame_Time(); Angle += step * (1.0f - distance / range);'),
    'step_c_left_r': t('float step = 0.002f * WW3D::Get_Frame_Time(); Angle += (1.0f - distance / range) * step;'),
    'time_f_c_left': t('float time = (float)WW3D::Get_Frame_Time(); Angle += (1.0f - distance / range) * (0.002f * time);'),
    'time_f_c_left_l': t('float time = (float)WW3D::Get_Frame_Time(); Angle += (0.002f * time) * (1.0f - distance / range);'),
    'both_c_left': t('Angle += (0.002f * WW3D::Get_Frame_Time()) * (1.0f - (distance / range));'),
    'div_rate': t('Angle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() / 500.0f);'),
}
