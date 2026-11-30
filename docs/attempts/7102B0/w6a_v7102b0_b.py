HYPOTHESIS = "0x7102B0: the client's fst Unknown3C; mov flag; fsub Speed is the flag stored between the target's store and diff with diff taken from a value held in the FPU (a local or an inline's by-value parameter), so no reload after the byte store"
FILE = 'app/client/extrap.cpp'
SYMBOL = 'Unknown710110Class::Set_Motion'
ADDRESS = 0x7102B0

S3C = '\t\tmotion->Unknown3C = *speed * 100.0f;\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tmotion->Unknown40 = true;\n'
BLOCK = S3C + '''\t\tif (fabs(diff) < 0.0001f) {
\t\t\tmotion->Unknown44 = 0.0f;
\t\t\tmotion->Unknown40 = false;
\t\t} else if (diff > 0.0f) {
\t\t\tmotion->Unknown44 = *acceleration * 10000.0f;
\t\t} else if (diff < 0.0f) {
\t\t\tmotion->Unknown44 = (-1.0f * *acceleration) * 10000.0f;
\t\t}
'''
SIG = 'void Unknown710110Class::Set_Motion(unsigned int time, float *speed, float *acceleration, float *turn_rate, float *tilt_rate)\n'

def helper(params, body_target, body_acc):
	h = ('static inline void Set_Target_Speed(Unknown710530Class *motion, %s) { motion->Unknown3C = %s; motion->Unknown40 = true; float diff = %s - motion->Speed; '
	     'if (fabs(diff) < 0.0001f) { motion->Unknown44 = 0.0f; motion->Unknown40 = false; } else if (diff > 0.0f) { motion->Unknown44 = %s * 10000.0f; } '
	     'else if (diff < 0.0f) { motion->Unknown44 = (-1.0f * %s) * 10000.0f; } }  ' % (params, body_target, body_target, body_acc, body_acc))
	return h

def hform(params, tgt, acc, call):
	body = '\t\tSet_Target_Speed(motion, %s);\n\n\n\n\n\n\n\n\n\n' % call
	return [(SIG, helper(params, tgt, acc) + SIG), (BLOCK, body)]

FORMS = {
	'local_mid': [(S3C, '\t\tfloat target = *speed * 100.0f; motion->Unknown3C = target;\n\t\tmotion->Unknown40 = true;\n\t\tfloat diff = target - motion->Speed;\n')],
	'local_after': [(S3C, '\t\tfloat target = *speed * 100.0f; motion->Unknown3C = target;\n\t\tfloat diff = target - motion->Speed;\n\t\tmotion->Unknown40 = true;\n')],
	'local_before': [(S3C, '\t\tfloat target = *speed * 100.0f; motion->Unknown40 = true;\n\t\tmotion->Unknown3C = target;\n\t\tfloat diff = target - motion->Speed;\n')],
	'h_val_ptr': hform('float target, float *accel', 'target', '*accel', '*speed * 100.0f, acceleration'),
	'h_val_val': hform('float target, float accel', 'target', 'accel', '*speed * 100.0f, *acceleration'),
	'h_val_ref': hform('float target, const float &accel', 'target', 'accel', '*speed * 100.0f, *acceleration'),
	'h_ref_ref': hform('const float &target, const float &accel', 'target', 'accel', '*speed * 100.0f, *acceleration'),
}
