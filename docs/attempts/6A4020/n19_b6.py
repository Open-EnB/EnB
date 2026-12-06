HYPOTHESIS = ('N19 0x6A4020 b6 (6 rows, order). Lever N6 (file-scope inline helpers with by-value parameters) in the '
              'shapes not tried: helpers whose body is more than one return expression (a local, an if) so VC6 expands '
              'them as statements ahead of the product (the time first), and one-parameter helpers taking the frame '
              'time by value (an int argument temp before the float tree); NX4 / FB23 tried only return-expression helpers')
FILE = 'app/client/shortcut_range_gauge.cpp'
SYMBOL = ''
ADDRESS = 0x6A4020

BLANK = '\n\n\n\n// 0x6A3D60\n'
TURN = '\t\tAngle += (1.0f - distance / range) * (WW3D::Get_Frame_Time() * 0.002f);\n'
X = '(1.0f - distance / range)'

def form(h, s):
    return [(BLANK, '\n\n\n' + h + '\n// 0x6A3D60\n'.lstrip('\n') if False else '\n\n\n' + h + '// 0x6A3D60\n'), (TURN, '\t\t' + s + '\n')]

H_LOCAL = 'static inline float Frame_Step() { float step = WW3D::Get_Frame_Time() * 0.002f; return(step); }\n'
H_ULOCAL = 'static inline float Frame_Step() { unsigned int time = WW3D::Get_Frame_Time(); return(time * 0.002f); }\n'
H_ARG = 'static inline float Frame_Step(unsigned int time) { return(time * 0.002f); }\n'
H_ARGF = 'static inline float Frame_Step(float time) { return(time * 0.002f); }\n'
H_TURN_ARG = 'static inline float Turn(float closeness, unsigned int time) { return(closeness * (time * 0.002f)); }\n'
H_TURN_ARG2 = 'static inline float Turn(unsigned int time, float closeness) { return((time * 0.002f) * closeness); }\n'
H_CLOS_LOCAL = 'static inline float Closeness(float distance, float range) { float ratio = distance / range; return(1.0f - ratio); }\n'

FORMS = {
    'step_local': form(H_LOCAL, 'Angle += ' + X + ' * Frame_Step();'),
    'step_local_first': form(H_LOCAL, 'Angle += Frame_Step() * ' + X + ';'),
    'step_ulocal': form(H_ULOCAL, 'Angle += ' + X + ' * Frame_Step();'),
    'step_arg': form(H_ARG, 'Angle += ' + X + ' * Frame_Step(WW3D::Get_Frame_Time());'),
    'step_arg_first': form(H_ARG, 'Angle += Frame_Step(WW3D::Get_Frame_Time()) * ' + X + ';'),
    'step_argf': form(H_ARGF, 'Angle += ' + X + ' * Frame_Step(WW3D::Get_Frame_Time());'),
    'turn_arg': form(H_TURN_ARG, 'Angle += Turn(' + X + ', WW3D::Get_Frame_Time());'),
    'turn_arg2': form(H_TURN_ARG2, 'Angle += Turn(WW3D::Get_Frame_Time(), ' + X + ');'),
    'clos_local': form(H_CLOS_LOCAL, 'Angle += Closeness(distance, range) * (WW3D::Get_Frame_Time() * 0.002f);'),
}
