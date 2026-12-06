HYPOTHESIS = ('N19 0x6A4020 p9: PROBES (semantics changed on purpose): does an extra integer node in the time factor '
              '(add / shift / and / a second subtraction) or a second float node flip the order against the c - e '
              'factor (a weight model: p8 showed the conversion wins need ties)')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020

TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'
X = '(1.0f - distance / range)'

def t(s):
    return [(TURN, '\t\tAngle += ' + s + ';\n')]

FORMS = {
    'int_add': t(X + ' * ((WW3D::Get_Frame_Time() + 3) * 0.002f)'),
    'int_shl': t(X + ' * ((WW3D::Get_Frame_Time() << 1) * 0.002f)'),
    'int_and': t(X + ' * ((WW3D::Get_Frame_Time() & 0xFFFF) * 0.002f)'),
    'int_sub2': t(X + ' * ((WW3D::Get_Sync_Time() - WW3D::Get_Frame_Time() - Frame) * 0.002f)'),
    'flt_mul2': t(X + ' * (WW3D::Get_Frame_Time() * 0.002f * 3.0f)'),
    'flt_add': t(X + ' * (WW3D::Get_Frame_Time() * 0.002f + 3.0f)'),
    'ce_r': t(X + ' * ((0.5f - double_range) * 0.002f)'),
    'cvt_leaf': t(X + ' * (float)WW3D::Get_Frame_Time()'),
}
