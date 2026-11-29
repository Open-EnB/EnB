HYPOTHESIS = "0x7102B0: the client keeps fst Unknown3C before the flag's byte store; a store VC6 cannot disambiguate (through a reference / pointer, night 2026-11-28 alias rule) pins the byte store below it"
FILE = 'app/client/extrap.cpp'
SYMBOL = 'Unknown710110Class::Set_Motion'
ADDRESS = 0x7102B0

S3C = '\t\tmotion->Unknown3C = *speed * 100.0f;\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tmotion->Unknown40 = true;\n'
S3C_ACC = '\t\t\tmotion->Unknown44 = *acceleration * 10000.0f;\n'

FORMS = {
	'ref3c': [(S3C, '\t\tfloat &target = motion->Unknown3C; target = *speed * 100.0f;\n\t\tfloat diff = target - motion->Speed;\n\t\tmotion->Unknown40 = true;\n')],
	'ptr3c': [(S3C, '\t\tfloat *target = &motion->Unknown3C; *target = *speed * 100.0f;\n\t\tfloat diff = *target - motion->Speed;\n\t\tmotion->Unknown40 = true;\n')],
	'ref3c_flagmid': [(S3C, '\t\tfloat &target = motion->Unknown3C; target = *speed * 100.0f;\n\t\tmotion->Unknown40 = true;\n\t\tfloat diff = target - motion->Speed;\n')],
	'refflag': [(S3C, '\t\tmotion->Unknown3C = *speed * 100.0f;\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tbool &moving = motion->Unknown40; moving = true;\n')],
	'ptrflag': [(S3C, '\t\tmotion->Unknown3C = *speed * 100.0f;\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tbool *moving = &motion->Unknown40; *moving = true;\n')],
	'ref3c_diffinit': [(S3C, '\t\tfloat &target = motion->Unknown3C;\n\t\tfloat diff = (target = *speed * 100.0f) - motion->Speed;\n\t\tmotion->Unknown40 = true;\n')],
	'refspeed': [(S3C, '\t\tmotion->Unknown3C = *speed * 100.0f;\n\t\tfloat &cur = motion->Speed; float diff = motion->Unknown3C - cur;\n\t\tmotion->Unknown40 = true;\n')],
	'ref3c_val': [(S3C, '\t\tfloat &target = motion->Unknown3C; target = *speed * 100.0f;\n\t\tfloat diff = motion->Unknown3C - motion->Speed;\n\t\tmotion->Unknown40 = true;\n')],
}
