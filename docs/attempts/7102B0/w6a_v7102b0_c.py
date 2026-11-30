HYPOTHESIS = "0x7102B0: the client hoists the flag's byte store above fsub but not above fst: a scheduling-block boundary between them, as an inlined setter's end gives (night 2026-11-28 'setters reading back what they stored')"
FILE = 'app/client/extrap.cpp'
SYMBOL = 'Unknown710110Class::Set_Motion'
ADDRESS = 0x7102B0

S3C = '\t\tmotion->Unknown3C = *speed * 100.0f;\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tmotion->Unknown40 = true;\n'
SIG = 'void Unknown710110Class::Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate)\n'

def f(helper, s3c):
	return [(SIG, helper + '  ' + SIG), (S3C, s3c)]

H_RV = 'static inline float Set_Target(Unknown710530Class *m, float v) { m->Unknown3C = v; return v; }'
H_RM = 'static inline float Set_Target(Unknown710530Class *m, float v) { m->Unknown3C = v; return m->Unknown3C; }'
H_RR = 'static inline float Set_Target(Unknown710530Class *m, const float &v) { m->Unknown3C = v; return m->Unknown3C; }'
H_V = 'static inline void Set_Target(Unknown710530Class *m, float v) { m->Unknown3C = v; }'
H_VR = 'static inline void Set_Target(Unknown710530Class *m, const float &v) { m->Unknown3C = v; }'
H_F = 'static inline void Set_Moving(Unknown710530Class *m, bool f) { m->Unknown40 = f; }'
H_D = 'static inline float Target_Diff(Unknown710530Class *m) { return m->Unknown3C - m->Speed; }'
H_FR = 'static inline float &Target(Unknown710530Class *m) { return m->Unknown3C; }'

FORMS = {
	'rv': f(H_RV, '\t\tfloat diff = Set_Target(motion, *speed * 100.0f) - motion->Speed;\n\n\t\tmotion->Unknown40 = true;\n'),
	'rm': f(H_RM, '\t\tfloat diff = Set_Target(motion, *speed * 100.0f) - motion->Speed;\n\n\t\tmotion->Unknown40 = true;\n'),
	'rr': f(H_RR, '\t\tfloat diff = Set_Target(motion, *speed * 100.0f) - motion->Speed;\n\n\t\tmotion->Unknown40 = true;\n'),
	'rv_mid': f(H_RV, '\t\tfloat target = Set_Target(motion, *speed * 100.0f);\n\t\tmotion->Unknown40 = true;\n\t\tfloat diff = target - motion->Speed;\n'),
	'v': f(H_V, '\t\tSet_Target(motion, *speed * 100.0f);\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tmotion->Unknown40 = true;\n'),
	'vr': f(H_VR, '\t\tSet_Target(motion, *speed * 100.0f);\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tmotion->Unknown40 = true;\n'),
	'flag': f(H_F, '\t\tmotion->Unknown3C = *speed * 100.0f;\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tSet_Moving(motion, true);\n'),
	'diff': f(H_D, '\t\tmotion->Unknown3C = *speed * 100.0f;\n\t\tfloat diff = Target_Diff(motion);\n\t\tmotion->Unknown40 = true;\n'),
	'fref': f(H_FR, '\t\tTarget(motion) = *speed * 100.0f;\n\t\tfloat diff = Target(motion) - motion->Speed;\n\t\tmotion->Unknown40 = true;\n'),
}
