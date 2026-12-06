HYPOTHESIS = ('N19 0x6A4020 b4 (6 rows, order). Unparenthesised three-factor products VC6 reassociates (B28 / FB23 saw '
              '(c * t) * X and (t * c) * X become (X * t) * c with fimul): the orders not yet tried (X * c * t, c * X * t, '
              't * X * c, X * t * c), each with the time as written and as an explicit (float) conversion')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020

TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'
X = '(1.0f - distance / range)'
T = 'WW3D::Get_Frame_Time()'
TF = '(float)WW3D::Get_Frame_Time()'

def t(s):
    return [(TURN, '\t\tAngle += ' + s + ';\n')]

FORMS = {
    'x_c_t': t(X + ' * 0.002f * ' + T),
    'c_x_t': t('0.002f * ' + X + ' * ' + T),
    't_x_c': t(T + ' * ' + X + ' * 0.002f'),
    'x_t_c': t(X + ' * ' + T + ' * 0.002f'),
    'x_c_tf': t(X + ' * 0.002f * ' + TF),
    'c_x_tf': t('0.002f * ' + X + ' * ' + TF),
    'tf_x_c': t(TF + ' * ' + X + ' * 0.002f'),
    'x_tf_c': t(X + ' * ' + TF + ' * 0.002f'),
    'xc_paren_t': t('(' + X + ' * 0.002f) * ' + T),
    't_xc_paren': t(T + ' * (' + X + ' * 0.002f)'),
    'c_tx_paren': t('0.002f * (' + T + ' * ' + X + ')'),
    'c_xt_paren': t('0.002f * (' + X + ' * ' + T + ')'),
}
