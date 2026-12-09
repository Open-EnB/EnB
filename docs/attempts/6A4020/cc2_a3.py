HYPOTHESIS = ('CC2 0x6A4020 a3: a2 found the lever: an if that vanishes late, between the step and the product, gives the client (exact). '
              'Which live form leaves one: a guard the arm already implies (range > 0, distance <= range, Frame == 15, state != 1), '
              'the step before the Frame store, a guard inside a conditional, a clamp that folds')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020
FR = '\t\tif (Frame != 15) Frame = 15;\n'
TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'
WRAP = '\t\tif (Angle > WWMATH_PI / 2) {\n\t\t\tAngle = fmod(Angle, WWMATH_PI / 2);\n\t\t}\n'
SND = '\t\tif (arg) Unknown_6A43D0(2);\n'
T = 'WW3D::Get_Frame_Time() * 0.002f'
X = '(1.0f - distance / range)'
def t(s):
    return [(TURN, '\t\t' + s + '\n')]
def arm(s):
    return [(FR + TURN + WRAP + SND, s)]
S = 'float step = %s; ' % T
FORMS = {
    'g_range': t(S + 'if (range > 0.0f) Angle += step * %s;' % X),
    'g_range_l': t(S + 'float closeness = 0.0f; if (range > 0.0f) closeness = %s; Angle += step * closeness;' % X),
    'g_range_t': t(S + 'float closeness = (range > 0.0f) ? %s : 0.0f; Angle += step * closeness;' % X),
    'g_rangene': t(S + 'if (range != 0.0f) Angle += step * %s;' % X),
    'g_dist': t(S + 'if (distance <= range) Angle += step * %s;' % X),
    'g_dist2': t(S + 'if (distance >= 0.0f) Angle += step * %s;' % X),
    'g_clamp': t(S + 'float ratio = distance / range; if (distance > range) ratio = 1.0f; Angle += step * (1.0f - ratio);'),
    'g_state': t(S + 'if (state != 1) Angle += step * %s;' % X),
    'g_statet': t('Angle += (%s) * (state ? %s : 0.0f);' % (T, X)),
    'g_frame': t(S + 'if (Frame == 15) Angle += step * %s;' % X),
    'usign': t('unsigned int time = WW3D::Get_Frame_Time(); if (time < 0) time = 0; Angle += (time * 0.002f) * %s;' % X),
    'before': arm('\t\t' + S + 'if (Frame != 15) Frame = 15;\n\t\tAngle += step * %s;\n' % X + WRAP + SND),
    'xbefore': arm('\t\tfloat closeness = %s; if (Frame != 15) Frame = 15;\n\t\tAngle += closeness * (%s);\n' % (X, T) + WRAP + SND),
    'ratiobefore': arm('\t\tfloat ratio = distance / range; if (Frame != 15) Frame = 15;\n\t\tAngle += (1.0f - ratio) * (%s);\n' % T + WRAP + SND),
    'else15': arm('\t\tif (Frame == 15) {} else Frame = 15;\n' + TURN + WRAP + SND),
    'mode': arm('\t\tint mode = 2;\n' + FR + '\t\t' + S + 'if (state == 1) mode = 1; Angle += step * %s;\n' % X + WRAP + '\t\tif (arg) Unknown_6A43D0(mode);\n'),
    'mode2': arm('\t\tint mode = 0;\n' + FR + '\t\t' + S + 'if (arg) mode = 2; Angle += step * %s;\n' % X + WRAP + '\t\tif (mode) Unknown_6A43D0(mode);\n'),
    'mode3': arm(FR + '\t\t' + S + 'bool play = false; if (arg) play = true; Angle += step * %s;\n' % X + WRAP + '\t\tif (play) Unknown_6A43D0(2);\n'),
}
