HYPOTHESIS = ('CC2 0x6A4020 a2: the only fmulp in client.exe whose second factor is c - e: the step is computed in its own statement '
              'and a block boundary that later vanishes (do while (0), a label, an empty if, an inline with an early return) keeps VC6 '
              'from substituting it into the product')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020
TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'
TAIL = TURN + '\t\tif (Angle > WWMATH_PI / 2) {\n\t\t\tAngle = fmod(Angle, WWMATH_PI / 2);\n\t\t}\n'
BLANK = '\n\n\n\n// 0x6A3D60\n'
T = 'WW3D::Get_Frame_Time() * 0.002f'
X = '(1.0f - distance / range)'
def t(s):
    return [(TURN, '\t\t' + s + '\n')]
def h(head, s):
    return [(BLANK, '\n\n\n' + head + '\n// 0x6A3D60\n'), (TURN, '\t\t' + s + '\n')]
FORMS = {
    'dowhile': t('float step = %s; do { Angle += step * %s; } while (0);' % (T, X)),
    'dowhile2': t('float step; do { step = %s; } while (0); Angle += step * %s;' % (T, X)),
    'label': t('float step; step = %s; turn: Angle += step * %s; if (0) goto turn;' % (T, X)),
    'emptyif': t('float step = %s; if (arg) { } Angle += step * %s;' % (T, X)),
    'emptyif_s': t('float step = %s; if (step > 0) { } Angle += step * %s;' % (T, X)),
    'if1': t('float step = %s; if (1) Angle += step * %s;' % (T, X)),
    'ifstate': t('float step = %s; if (state) Angle += step * %s;' % (T, X)),
    'sw': t('float step = %s; switch (0) { default: Angle += step * %s; }' % (T, X)),
    'gotonext': t('float step; step = %s; goto turn; turn: Angle += step * %s;' % (T, X)),
    'close_goto': t('float closeness; closeness = %s; goto turn; turn: Angle += closeness * (%s);' % (X, T)),
    'forone': t('for (float step = %s; ; ) { Angle += step * %s; break; }' % (T, X)),
    'early': h('static inline float Closeness(float distance, float range) { if (range == 0.0f && range != 0.0f) return 0.0f; return 1.0f - distance / range; }', 'Angle += (%s) * Closeness(distance, range);' % T),
    'early2': h('static inline float Closeness(float distance, float range) { do { return 1.0f - distance / range; } while (0); return 0.0f; }', 'Angle += (%s) * Closeness(distance, range);' % T),
    'early3': h('static inline float Step(bool run) { if (!run) return 0.0f; return WW3D::Get_Frame_Time() * 0.002f; }', 'Angle += Step(true) * %s;' % X),
    'tern1': t('Angle += (true ? %s : 0.0f) * %s;' % (T, X)),
    'ternx': t('Angle += (%s) * (range ? %s : 0.0f);' % (T, X)),
    'multiuse': t('float step = %s; float unused = step; Angle += step * %s; unused = step;' % (T, X)),
    'mustep': t('float step = %s; float turn = step * %s; if (turn == step) { } Angle += turn;' % (T, X)),
}
