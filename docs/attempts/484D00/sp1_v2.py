import itertools
HYPOTHESIS='save side: which natural statement spellings make Save_Chunks call Save_Curve and Save inline First_Valid'
FILE='app/shared/spln_db.cpp'
SYMBOL='SplineDatabaseClass::Save_Chunks'
ADDRESS=0x487B20
LOOP="""	for (HashNodeClass<SplineEntryClass *> *node = Entries.First_Valid(); node != NULL; node = node->Next_Valid()) {
		SplineEntryClass *entry = node->Get();
		if (entry == NULL || !Save_Entry(csave, entry)) {
			return false;
		}
	}
"""
H={}
H['Lw']=(LOOP,"""	HashNodeClass<SplineEntryClass *> *node = Entries.First_Valid();
	while (node != NULL) {
		SplineEntryClass *entry = node->Get();
		if (entry == NULL || !Save_Entry(csave, entry)) {
			return false;
		}
		node = node->Next_Valid();
	}
""")
two="		if (entry == NULL) {\n			return false;\n		}\n		if (!Save_Entry(csave, entry)) {\n			return false;\n		}\n"
one="		if (entry == NULL || !Save_Entry(csave, entry)) {\n			return false;\n		}\n"
H['L2']=(LOOP,LOOP.replace(one,two))
H['Lw2']=(LOOP,H['Lw'][1].replace(one,two))
H['Ln']=(LOOP,H['Lw'][1].replace('node != NULL','node').replace('entry == NULL','!entry'))
H['Lg']=(LOOP,"""	HashNodeClass<SplineEntryClass *> *node = Entries.First_Valid();
	while (node != NULL) {
		if (node->Get() == NULL || !Save_Entry(csave, node->Get())) {
			return false;
		}
		node = node->Next_Valid();
	}
""")
KL="	for (unsigned int i = 1; i < count + 1; i++) {\n		if (!Write_String(csave, names[i])) {"
CNT="	unsigned int count = names.Count() - 1;\n	if (csave.Write(&count, 4) < 4) {"
H['Ki']=(CNT,CNT.replace('unsigned int','int'))
H['Kic']=[(CNT,CNT.replace('unsigned int','int')),(KL,KL.replace('i < count + 1','i < (unsigned int)(count + 1)'))]
H['Ks']=(CNT,CNT.replace('&count, 4) < 4','&count, sizeof(count)) < sizeof(count)'))
H['Kd']=(CNT,CNT.replace('names.Count() - 1;','names.Count();\n	count--;'))
SC="""		case 0:
			return false;
	}
	return false;
}

static bool Save_Linear"""
H['Cd']=(SC,SC.replace("		case 0:\n			return false;\n	}\n	return false;","		case 0:\n		default:\n			return false;\n	}"))
H['Cb']=(SC,SC.replace("		case 0:\n			return false;\n	}\n	return false;","		case 0:\n			return false;\n		default:\n			return false;\n	}"))
H['Cbb']=(SC,SC.replace("		case 0:\n			return false;\n	}\n	return false;","		case 0:\n			return false;\n		default:\n			return false;\n	}\n	return false;"))
H['Cx']=(SC,SC.replace("		case 0:\n			return false;\n	}\n	return false;","		case 0:\n			break;\n	}\n	return false;"))
LW="	float point;\n	float t;\n	unsigned int extra;\n	for (int i = 0; i < count; i++) {\n		curve->Get_Key(i, &point, &t, &extra);"
H['Ns']=(LW,"	for (int i = 0; i < count; i++) {\n		float point;\n		float t;\n		unsigned int extra;\n		curve->Get_Key(i, &point, &t, &extra);")
RS="	header.Params = entry->Params;\n	header.Reserved[0] = header.Reserved[1] = 0;\n"
H['Er']=(RS,"	header.Params = entry->Params;\n	header.Reserved[1] = 0;\n	header.Reserved[0] = 0;\n")
H['Ec']=("	if (!Save_Curve(csave, entry)) {\n		return false;\n	}\n	if (csave.End_Chunk()) {\n		return true;\n	}\n	return false;\n","	if (!Save_Curve(csave, entry)) {\n		return false;\n	}\n	if (!csave.End_Chunk()) {\n		return false;\n	} else {\n		return true;\n	}\n")
KE="			return false;\n		}\n	}\n	if (csave.End_Chunk()) {\n		return true;\n	}\n	return false;\n}\n\n// @0x487F00"
H['Kr']=(KE,KE.replace("	if (csave.End_Chunk()) {\n		return true;\n	}\n	return false;","	return csave.End_Chunk();"))
H['Kn']=(KE,KE.replace("	if (csave.End_Chunk()) {\n		return true;\n	}\n	return false;","	return csave.End_Chunk() != false;"))
ls=lambda x:x if isinstance(x,list) else [x]
FORMS={k:ls(v) for k,v in H.items()}
for c in ('Kr+Cbb','Kr+Cb','Kr+Ns','Lw+Ns','Lw+Cbb','Kr+L2','Kd+Cbb','Kr+Lw'):
    FORMS[c.replace('+','_')]=sum((ls(H[x]) for x in c.split('+')),[])
