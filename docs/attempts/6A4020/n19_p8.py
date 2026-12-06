HYPOTHESIS = ('N19 0x6A4020 p8: PROBES (not candidate forms, semantics changed on purpose): which factor of X * T VC6 '
              'evaluates first when T is a float leaf product, a sum product, or itself a c - e product, in both source '
              'positions, to learn whether the order is register need with a tie rule')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020

TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'
X = '(1.0f - distance / range)'

def t(s):
    return [(TURN, '\t\tAngle += ' + s + ';\n')]

FORMS = {
    'leaf_r': t(X + ' * (double_range * 0.002f)'),
    'leaf_l': t('(double_range * 0.002f) * ' + X),
    'ce_r': t(X + ' * ((0.5f - double_range) * 0.002f)'),
    'ce_l': t('((0.5f - double_range) * 0.002f) * ' + X),
    'ce2_r': t(X + ' * (0.5f - (float)WW3D::Get_Frame_Time() * 0.002f)'),
    'ce2_l': t('(0.5f - (float)WW3D::Get_Frame_Time() * 0.002f) * ' + X),
    'ec_r': t('(distance / range - 1.0f) * (WW3D::Get_Frame_Time() * 0.002f)'),
    'ec_l': t('(WW3D::Get_Frame_Time() * 0.002f) * (distance / range - 1.0f)'),
    'int_r': t(X + ' * ((int)WW3D::Get_Frame_Time() * 0.002f)'),
    'int_l': t('((int)WW3D::Get_Frame_Time() * 0.002f) * ' + X),
}
