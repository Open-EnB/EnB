HYPOTHESIS = ('CC2 0x6A4020 a1: the time factor carries register need 2 from a layer that folds away late (a WWMath::Lerp from 0, '
              'x - 0, x + 0, x / 1), or 1 - d / r is reached by compound assignment (f = 1; f -= ratio / step *= ...), or two '
              'rates whose constants merge')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020
TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'
T = 'WW3D::Get_Frame_Time() * 0.002f'
X = '(1.0f - distance / range)'
def t(s):
    return [(TURN, '\t\t' + s + '\n')]
FORMS = {
    'lerp0': t('Angle += WWMath::Lerp(0.0f, %s, %s);' % (T, X)),
    'lerp0b': t('Angle += WWMath::Lerp(0.0f, %s, %s);' % (X, T)),
    'lerp10': t('Angle += WWMath::Lerp(1.0f, 0.0f, distance / range) * (%s);' % T),
    'lerps0': t('Angle += WWMath::Lerp(%s, 0.0f, distance / range);' % T),
    'minus0': t('Angle += %s * (%s - 0.0f);' % (X, T)),
    'plus0': t('Angle += %s * (%s + 0.0f);' % (X, T)),
    'zplus': t('Angle += %s * (0.0f + %s);' % (X, T)),
    'div1': t('Angle += %s * (%s / 1.0f);' % (X, T)),
    'mul1': t('Angle += %s * (%s * 1.0f);' % (X, T)),
    'negneg': t('Angle -= -(%s) * %s;' % (T, X)),
    'negneg2': t('Angle -= (%s) * -%s;' % (T, X)),
    'negneg3': t('Angle -= (%s) * -0.002f * WW3D::Get_Frame_Time();' % X),
    'comp1': t('float f = 1.0f; f -= distance / range; Angle += f * (%s);' % T),
    'comp2': t('float f = %s; f *= %s; Angle += f;' % (T, X)),
    'comp3': t('float f = (float)WW3D::Get_Frame_Time(); f *= 0.002f; f *= %s; Angle += f;' % X),
    'comp4': t('float f = 0.002f; f *= WW3D::Get_Frame_Time(); f *= %s; Angle += f;' % X),
    'comp5': t('float f = 1.0f; f *= %s; f *= %s; Angle += f;' % (T, X)),
    'comp6': t('float f = 0.0f; f += %s; f *= %s; Angle += f;' % (T, X)),
    'rates': t('Angle += %s * 2.0f * (WW3D::Get_Frame_Time() * 0.001f);' % X),
    'rates2': t('Angle += (2.0f - 2.0f * distance / range) * (WW3D::Get_Frame_Time() * 0.001f);'),
    'ratediv': t('Angle += %s * (WW3D::Get_Frame_Time() / 500.0f);' % X),
    'ratediv2': t('Angle += (WW3D::Get_Frame_Time() / 500.0f) * %s;' % X),
    'divinv': t('Angle += (WW3D::Get_Frame_Time() * 0.002f) / (1.0f / %s);' % X),
    'cond': t('Angle += %s * (float)(state ? %s : %s);' % (X, T, T)),
    'rr': t('Angle += (range / range - distance / range) * (%s);' % T),
    'pi': t('Angle += %s * (float)(WW3D::Get_Frame_Time() * (2.0 / 1000.0));' % X),
}
