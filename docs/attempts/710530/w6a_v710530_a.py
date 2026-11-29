HYPOTHESIS = "0x710530: the speed block as Set_Motion's exact form (an inlined void setter for Unknown3C, the negated acceleration in a local), with Set_Motion's form in the file too"
FILE = 'app/client/extrap.cpp'
SYMBOL = 'Unknown710530Class::Unknown710530Class'
ADDRESS = 0x710530

S3C = '\t\tmotion->Unknown3C = *speed * 100.0f;\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tmotion->Unknown40 = true;\n'
NEG = '\t\t\tmotion->Unknown44 = (-1.0f * *acceleration) * 10000.0f;\n'
H_V = 'static inline void Set_Target(Unknown710530Class *m, float v) { m->Unknown3C = v; }'
CALL = '\t\tSet_Target(motion, *speed * 100.0f);\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tmotion->Unknown40 = true;\n'
NEGL = '\t\t\tfloat a = -*acceleration; motion->Unknown44 = a * 10000.0f;\n'
ANCHOR = '\n\n// NOT EXACT: 0x7102B0 shape'
SM = [(ANCHOR, '\n' + H_V + '\n// NOT EXACT: 0x7102B0 shape'), (S3C, CALL), (NEG, NEGL)]

C3C = '\tUnknown3C = packet->SetSpeed * 100.0f;\n\tfloat diff = Unknown3C - Speed;\n\tUnknown40 = true;\n'
CNEG = '\t\tUnknown44 = (-1.0f * packet->Acceleration) * 10000.0f;\n'

def c(c3c, cneg=None):
	r = SM + [(C3C, c3c)]
	if cneg:
		r.append((CNEG, cneg))
	return r

CC = '\tSet_Target(this, packet->SetSpeed * 100.0f);\n\tfloat diff = Unknown3C - Speed;\n\tUnknown40 = true;\n'
FORMS = {
	'sm_only': SM,
	'c_set': c(CC),
	'c_set_negl': c(CC, '\t\tfloat a = -packet->Acceleration; Unknown44 = a * 10000.0f;\n'),
	'c_set_neg': c(CC, '\t\tUnknown44 = -packet->Acceleration * 10000.0f;\n'),
	'c_set_sub0': c(CC, '\t\tUnknown44 = (0.0f - packet->Acceleration) * 10000.0f;\n'),
	'c_negl': c(C3C, '\t\tfloat a = -packet->Acceleration; Unknown44 = a * 10000.0f;\n'),
}

ZOLD = '\tif (fabs(Unknown54) > 3.0f * WWMATH_PI && Unknown50 < 0.0f) {\n\t\tUnknown54 = -fabs(Unknown54);\n\t}\n'
BEST = c(CC, '\t\tfloat a = -packet->Acceleration; Unknown44 = a * 10000.0f;\n')
FORMS = {
	'z_tern': BEST + [(ZOLD, '\tif (fabs(Unknown54) > 3.0f * WWMATH_PI) {\n\t\tUnknown54 = (Unknown50 < 0.0f) ? -fabs(Unknown54) : fabs(Unknown54);\n\t}\n')],
	'z_ifelse': BEST + [(ZOLD, '\tif (fabs(Unknown54) > 3.0f * WWMATH_PI) {\n\t\tif (Unknown50 < 0.0f) { Unknown54 = -fabs(Unknown54); } else { Unknown54 = fabs(Unknown54); }\n\t}\n')],
	'z_loc': BEST + [(ZOLD, '\tif (fabs(Unknown54) > 3.0f * WWMATH_PI) {\n\t\tfloat a = fabs(Unknown54); if (Unknown50 < 0.0f) { a = -a; } Unknown54 = a;\n\t}\n')],
	'z_tern2': BEST + [(ZOLD, '\tif (fabs(Unknown54) > 3.0f * WWMATH_PI) {\n\t\tUnknown54 = (Unknown50 >= 0.0f) ? fabs(Unknown54) : -fabs(Unknown54);\n\t}\n')],
}
