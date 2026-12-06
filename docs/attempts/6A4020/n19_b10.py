HYPOTHESIS = ('N19 0x6A4020 b10 (6 rows, order). p8 probes: VC6 orders x87 factors by need (c - e = 2) and breaks a '
              'need tie for the factor holding the int conversion; the client needs the time factor at need 2, i.e. a '
              'constant LEFT of the conversion that the front end (which moves literals right, b2) cannot see: the rate '
              'from an inline accessor (lever N6: a file-scope inline helper), on either side, both product orders')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020

BLANK = '\n\n\n\n// 0x6A3D60\n'
TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'
X = '(1.0f - distance / range)'
RATE = 'static inline float Turn_Rate() { return(0.002f); }\n'
ONE = 'static inline float One() { return(1.0f); }\n'
TIME = 'static inline float Frame_Time() { return((float)WW3D::Get_Frame_Time()); }\n'

def form(h, s):
    return [(BLANK, '\n\n\n' + h + '// 0x6A3D60\n'), (TURN, '\t\tAngle += ' + s + ';\n')]

FORMS = {
    'rate_left_r': form(RATE, X + ' * (Turn_Rate() * WW3D::Get_Frame_Time())'),
    'rate_left_l': form(RATE, '(Turn_Rate() * WW3D::Get_Frame_Time()) * ' + X),
    'rate_right_r': form(RATE, X + ' * (WW3D::Get_Frame_Time() * Turn_Rate())'),
    'rate_right_l': form(RATE, '(WW3D::Get_Frame_Time() * Turn_Rate()) * ' + X),
    'time_fn_r': form(TIME, X + ' * (0.002f * Frame_Time())'),
    'time_fn_l': form(TIME, '(Frame_Time() * 0.002f) * ' + X),
    'one_r': form(ONE, '(One() - distance / range) * (WW3D::Get_Frame_Time() * 0.002f)'),
    'one_l': form(ONE, '(WW3D::Get_Frame_Time() * 0.002f) * (One() - distance / range)'),
}
