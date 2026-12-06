HYPOTHESIS = ('N19 0x6A4020 b1 (6 rows, order: the client builds time * 0.002 before 1 - d / r). Lever N6 (gutter_data '
              '0x7B63C0): the closeness 1 - x / range, repeated in the frame arm and the turn arm, written once as a '
              'file-scope inline helper with by-value parameters and used in BOTH arms (NX4 used it in the turn arm only); '
              'lever N2 (fontsys 0x6D8270): the product operands defined in the client order together with the helper')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020

BLANK = '\n\n\n\n// 0x6A3D60\n'
FRAME = '\t\tFrame = (int)((1.0f - (distance - range) / range) * 15.0f);\n'
TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'

CLOS = 'static inline float Closeness(float distance, float range) { return(1.0f - distance / range); }\n'
CLOS_NS = 'inline float Closeness(float distance, float range) { return(1.0f - distance / range); }\n'
CLOS_R = 'static inline float Closeness(float ratio) { return(1.0f - ratio); }\n'
FRAC = 'static inline float Fraction(float distance, float range) { return(distance / range); }\n'

def head(h):
    return (BLANK, '\n\n\n' + h + '// 0x6A3D60\n')

FRAME_C = '\t\tFrame = (int)(Closeness(distance - range, range) * 15.0f);\n'

FORMS = {
    'clos2': [head(CLOS), (FRAME, FRAME_C),
              (TURN, '\t\tAngle += Closeness(distance, range) * (WW3D::Get_Frame_Time() * 0.002f);\n')],
    'clos2_tfirst': [head(CLOS), (FRAME, FRAME_C),
              (TURN, '\t\tAngle += WW3D::Get_Frame_Time() * 0.002f * Closeness(distance, range);\n')],
    'clos2_nonstatic': [head(CLOS_NS), (FRAME, FRAME_C),
              (TURN, '\t\tAngle += Closeness(distance, range) * (WW3D::Get_Frame_Time() * 0.002f);\n')],
    'clos2_ratio': [head(CLOS_R), (FRAME, '\t\tFrame = (int)(Closeness((distance - range) / range) * 15.0f);\n'),
              (TURN, '\t\tAngle += Closeness(distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n')],
    'frac2': [head(FRAC), (FRAME, '\t\tFrame = (int)((1.0f - Fraction(distance - range, range)) * 15.0f);\n'),
              (TURN, '\t\tAngle += (1.0f - Fraction(distance, range)) * (WW3D::Get_Frame_Time() * 0.002f);\n')],
    'clos2_locals_tc': [head(CLOS), (FRAME, FRAME_C),
              (TURN, '\t\tfloat step = WW3D::Get_Frame_Time() * 0.002f; float closeness = Closeness(distance, range); Angle += closeness * step;\n')],
    'clos2_locals_ct': [head(CLOS), (FRAME, FRAME_C),
              (TURN, '\t\tfloat closeness = Closeness(distance, range); float step = WW3D::Get_Frame_Time() * 0.002f; Angle += closeness * step;\n')],
    'clos2_local_c': [head(CLOS), (FRAME, FRAME_C),
              (TURN, '\t\tfloat closeness = Closeness(distance, range); Angle += closeness * (WW3D::Get_Frame_Time() * 0.002f);\n')],
}
