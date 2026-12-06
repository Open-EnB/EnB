HYPOTHESIS = ('N19 0x6A4020 b5 (6 rows, order). Double promotion nodes as the need changer: a float constant promoted '
              'to double still assembles as fmul / fsubr dword, so a double-typed time factor ((double) conversion of the '
              'frame time, a double cast on either factor or on the sum) can give the client bytes with another tree; '
              'B28 tried only (float) casts and the double literal 1.0')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020

TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'
X = '(1.0f - distance / range)'

def t(s):
    return [(TURN, '\t\t' + s + '\n')]

FORMS = {
    'dT': t('Angle += ' + X + ' * ((double)WW3D::Get_Frame_Time() * 0.002f);'),
    'dT_first': t('Angle += ((double)WW3D::Get_Frame_Time() * 0.002f) * ' + X + ';'),
    'dcastT': t('Angle += ' + X + ' * (double)(WW3D::Get_Frame_Time() * 0.002f);'),
    'dcastX': t('Angle += (double)' + X + ' * (WW3D::Get_Frame_Time() * 0.002f);'),
    'dcastX_r': t('Angle += (WW3D::Get_Frame_Time() * 0.002f) * (double)' + X + ';'),
    'dsum': t('Angle = (float)(Angle + (double)' + X + ' * (WW3D::Get_Frame_Time() * 0.002f));'),
    'dsum2': t('Angle = (float)((double)Angle + ' + X + ' * (WW3D::Get_Frame_Time() * 0.002f));'),
    'dlocal_T': t('double step = WW3D::Get_Frame_Time() * 0.002f; Angle += ' + X + ' * step;'),
    'dlocal_T_first': t('double step = WW3D::Get_Frame_Time() * 0.002f; Angle += step * ' + X + ';'),
    'dlocal_X': t('double closeness = ' + X + '; Angle += closeness * (WW3D::Get_Frame_Time() * 0.002f);'),
    'dT_dX': t('Angle += (double)' + X + ' * ((double)WW3D::Get_Frame_Time() * 0.002f);'),
}
