HYPOTHESIS = "0x713D70: the client's saved-EH-link load stays inside the epilogue (after pop edi) where ours is hoisted into the body's last stores: an inlined helper's end splits the scheduling block, as an inlined void setter did for 0x7102B0 / 0x710530 tonight"
FILE = 'app/client/extrap.cpp'
SYMBOL = 'Unknown713D70Class::Unknown713D70Class'
ADDRESS = 0x713D70

SIG = 'Unknown713D70Class::Unknown713D70Class(ComponentPositionalUpdatePacketClass *packet, ClientClass *client)\n'
TAIL = '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tClient = client;\n}\n'
H_C = 'static inline void Set_Client(Unknown713D70Class *m, ClientClass *c) { m->Client = c; }'
H_T = 'static inline void Set_Tractor(Unknown713D70Class *m, int id) { m->TractorID = id; }'
H_TC = 'static inline void Set_Tractor(Unknown713D70Class *m, int id, ClientClass *c) { m->TractorID = id; m->Client = c; }'
H_D = 'static inline void Set_Decay(Unknown713D70Class *m, float d) { m->ImpartedDecay = d; }'
H_V = 'static inline void Set_Velocity(Unknown713D70Class *m, const Vector3 &v) { m->Velocity = v; }'
VEL = '\tVelocity = packet->Velocity * 0.1f;\n'

def f(h, old, new):
	return [(SIG, h + '  ' + SIG), (old, new)]

FORMS = {
	'client': f(H_C, TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tSet_Client(this, client);\n}\n'),
	'tractor': f(H_T, TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tSet_Tractor(this, packet->TractorID);\n\tClient = client;\n}\n'),
	'both': f(H_TC, TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tSet_Tractor(this, packet->TractorID, client);\n\n}\n'),
	'decay': f(H_D, TAIL, '\tSet_Decay(this, packet->ImpartedDecay * 0.1f);\n\tTractorID = packet->TractorID;\n\tClient = client;\n}\n'),
	'vel': f(H_V, VEL, '\tSet_Velocity(this, packet->Velocity * 0.1f);\n'),
	'client_tractor': [(SIG, H_C + ' ' + H_T + '  ' + SIG), (TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tSet_Tractor(this, packet->TractorID);\n\tSet_Client(this, client);\n}\n')],
}

FORMS = {
	'ret': [(TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tClient = client; return;\n}\n')],
	'if0': [(TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tClient = client; if (client == 0) { return; }\n}\n')],
	'goto': [(TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tClient = client; goto done; done:;\n}\n')],
	'scope': [(TAIL, '\t{ ImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tClient = client; }\n}\n')],
	'ret_h': f(H_C, TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tSet_Client(this, client); return;\n}\n'),
}
