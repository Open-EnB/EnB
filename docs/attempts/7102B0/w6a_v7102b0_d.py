HYPOTHESIS = "0x7102B0 on top of the inlined void setter (residue 1): the negative branch's fchs; forms of the negation that keep fchs and the merged fmul"
FILE = 'app/client/extrap.cpp'
SYMBOL = 'Unknown710110Class::Set_Motion'
ADDRESS = 0x7102B0

S3C = '\t\tmotion->Unknown3C = *speed * 100.0f;\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tmotion->Unknown40 = true;\n'
SIG = 'void Unknown710110Class::Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate)\n'
NEG = '\t\t\tmotion->Unknown44 = (-1.0f * *acceleration) * 10000.0f;\n'
POS = '\t\t\tmotion->Unknown44 = *acceleration * 10000.0f;\n'

H_V = 'static inline void Set_Target(Unknown710530Class *m, float v) { m->Unknown3C = v; }'
H_VR = 'static inline void Set_Target(Unknown710530Class *m, const float &v) { m->Unknown3C = v; }'
CALL = '\t\tSet_Target(motion, *speed * 100.0f);\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tmotion->Unknown40 = true;\n'

def f(neg, h=H_V, pos=None):
	r = [(SIG, h + '  ' + SIG), (S3C, CALL), (NEG, neg)]
	if pos:
		r.append((POS, pos))
	return r

FORMS = {
	'v_base': f(NEG),
	'v_neg': f('\t\t\tmotion->Unknown44 = -*acceleration * 10000.0f;\n'),
	'v_negp': f('\t\t\tmotion->Unknown44 = -(*acceleration * 10000.0f);\n'),
	'v_m1after': f('\t\t\tmotion->Unknown44 = *acceleration * -1.0f * 10000.0f;\n'),
	'v_m1pre': f('\t\t\tmotion->Unknown44 = -1.0f * *acceleration * 10000.0f;\n'),
	'v_kfirst': f('\t\t\tmotion->Unknown44 = 10000.0f * -*acceleration;\n'),
	'v_kfirst_m1': f('\t\t\tmotion->Unknown44 = 10000.0f * (-1.0f * *acceleration);\n'),
	'v_negloc': f('\t\t\tfloat a = -*acceleration; motion->Unknown44 = a * 10000.0f;\n'),
	'vr_base': f(NEG, H_VR),
	'vr_neg': f('\t\t\tmotion->Unknown44 = -*acceleration * 10000.0f;\n', H_VR),
	'v_sub0': f('\t\t\tmotion->Unknown44 = (0.0f - *acceleration) * 10000.0f;\n'),
}
