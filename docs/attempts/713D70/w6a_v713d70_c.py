HYPOTHESIS = "0x713D70 round 2: the client schedules the EH-link load inside the epilogue (mov eax, esi; pop edi; mov ecx): a block boundary at the body's end; forms that leave a label or a loop end there without new code"
FILE = 'app/client/extrap.cpp'
SYMBOL = 'Unknown713D70Class::Unknown713D70Class'
ADDRESS = 0x713D70

SIG = 'Unknown713D70Class::Unknown713D70Class(ComponentPositionalUpdatePacketClass *packet, ClientClass *client)\n'
TAIL = '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tClient = client;\n}\n'
HEAD = '{\n\tTime = packet->TimeStamp;\n\tTransform = Build_Matrix3D(packet->Orientation);\n\tTransform.Set_Translation(packet->Position);\n\tTractorSpeed'

FORMS = {
	'dowhile': [(TAIL, '\tdo { ImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tClient = client; } while (0);\n}\n')],
	'while0': [(TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tClient = client; while (0) {}\n}\n')],
	'ifclient': [(TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tif (client) { Client = client; } else { Client = NULL; }\n}\n')],
	'tern': [(TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tClient = client ? client : NULL;\n}\n')],
	'allwhile': [(HEAD, '{ do {\n\tTime = packet->TimeStamp;\n\tTransform = Build_Matrix3D(packet->Orientation);\n\tTransform.Set_Translation(packet->Position);\n\tTractorSpeed'),
	             (TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tClient = client; } while (0);\n}\n')],
	'ehscope': [(TAIL, '\tImpartedDecay = packet->ImpartedDecay * 0.1f;\n\tTractorID = packet->TractorID;\n\tClient = client; { Matrix3D unused; }\n}\n')],
}
