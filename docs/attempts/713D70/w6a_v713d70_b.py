HYPOTHESIS = "0x713D70: the EH-link load's hoist depends on what the scheduler sees last in the body: the source order of the last statements (ImpartedDecay, TractorID, Client) and of Velocity"
import itertools
FILE = 'app/client/extrap.cpp'
SYMBOL = 'Unknown713D70Class::Unknown713D70Class'
ADDRESS = 0x713D70

BODY = ('\tTractorSpeed = packet->TractorSpeed * 0.1f;\n\tVelocity = packet->Velocity * 0.1f;\n'
        '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tClient = client;\n}\n')
ST = {
	'S': '\tTractorSpeed = packet->TractorSpeed * 0.1f;\n',
	'V': '\tVelocity = packet->Velocity * 0.1f;\n',
	'D': '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n',
	'T': '\tTractorID = packet->TractorID;\n',
	'C': '\tClient = client;\n',
}
FORMS = {}
for perm in ('SVDCT', 'SVTDC', 'SVCDT', 'SVTCD', 'SVCTD', 'SDVTC', 'SDTCV', 'STCVD', 'CSVDT', 'SVDTC_vtmp'):
	if perm.endswith('_vtmp'):
		continue
	FORMS[perm] = [(BODY, ''.join(ST[c] for c in perm) + '}\n')]
FORMS['vtmp'] = [(BODY, BODY.replace(ST['V'], '\tVector3 vel = packet->Velocity * 0.1f; Velocity = vel;\n'))]
FORMS['vset'] = [(BODY, BODY.replace(ST['V'], '\tVelocity = packet->Velocity; Velocity *= 0.1f;\n'))]
