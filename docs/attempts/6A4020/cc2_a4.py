HYPOTHESIS = ('CC2 0x6A4020 a4: is there a form whose vanishing test is live where it is written: one helper for the closeness with the '
              'division guard of eff_line / eff_o (x > 0 ? 1 / x : 0), used in both arms; an inline member that turns; or the test of the '
              'state spread over the arms (switch, a mode variable shared by the arms)')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020
BLANK = '\n\n\n\n// 0x6A3D60\n'
FRAME = '\t\tFrame = (int)((1.0f - (distance - range) / range) * 15.0f);\n'
FRAME_C = '\t\tFrame = (int)(Closeness(distance - range, range) * 15.0f);\n'
TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'
T = 'WW3D::Get_Frame_Time() * 0.002f'
X = '(1.0f - distance / range)'
S = 'float step = %s; ' % T
def head(h): return (BLANK, '\n\n\n' + h + '\n// 0x6A3D60\n')
def t(s): return [(TURN, '\t\t' + s + '\n')]
G = 'static inline float Closeness(float distance, float range) { return((range > 0.0f) ? 1.0f - distance / range : 0.0f); }'
G2 = 'static inline float Closeness(float distance, float range) { if (range <= 0.0f) return(0.0f); return(1.0f - distance / range); }'
R = 'static inline float Closeness(float distance, float range) { return(1.0f - ((range > 0.0f) ? distance / range : 0.0f)); }'
M1 = '\t} else if (state == 1) {\n\t\tFrame = 14;\n\t\tif (arg) Unknown_6A43D0(state);\n\t} else {\n'
ARM = FRAME
FORMS = {
    'help_both': [head(G), (FRAME, FRAME_C)] + t('Angle += (%s) * Closeness(distance, range);' % T),
    'help_both_s': [head(G), (FRAME, FRAME_C)] + t(S + 'Angle += step * Closeness(distance, range);'),
    'help_both_sc': [head(G), (FRAME, FRAME_C)] + t(S + 'float closeness = Closeness(distance, range); Angle += step * closeness;'),
    'help_one': [head(G)] + t('Angle += Closeness(distance, range) * (%s);' % T),
    'help2_both': [head(G2), (FRAME, FRAME_C)] + t('Angle += (%s) * Closeness(distance, range);' % T),
    'help2_both_s': [head(G2), (FRAME, FRAME_C)] + t(S + 'Angle += step * Closeness(distance, range);'),
    'helpr_both': [head(R), (FRAME, FRAME_C)] + t('Angle += (%s) * Closeness(distance, range);' % T),
    'helpr_both_s': [head(R), (FRAME, FRAME_C)] + t(S + 'Angle += step * Closeness(distance, range);'),
    'expr_s': t(S + 'Angle += step * ((range > 0.0f) ? %s : 0.0f);' % X),
    'closefirst': t('float closeness = (range > 0.0f) ? %s : 0.0f; Angle += closeness * (%s);' % (X, T)),
    'ratio_g': t(S + 'float ratio = (range > 0.0f) ? distance / range : 0.0f; Angle += step * (1.0f - ratio);'),
    'ratio_g1': t(S + 'float ratio = (range > 0.0f) ? distance / range : 1.0f; Angle += step * (1.0f - ratio);'),
    'switch': [(M1, '\t} else switch (state) {\n\tcase 1:\n\t\tFrame = 14;\n\t\tif (arg) Unknown_6A43D0(state);\n\t\tbreak;\n\tdefault:\n')],
    'switch23': [(M1, '\t} else switch (state) {\n\tcase 1:\n\t\tFrame = 14;\n\t\tif (arg) Unknown_6A43D0(state);\n\t\tbreak;\n\tcase 2:\n\tdefault:\n')],
}
