HYPOTHESIS='Save 0x484D00: natural spellings that leave List.First_Valid inline'
FILE='app/shared/spln_db.cpp'
SYMBOL='SplineDatabaseClass::Save'
ADDRESS=0x484D00
H={}
A="	if (!Save_Chunks(csave)) {\n		return false;\n	}\n	file->Close();\n	return true;\n"
H['Sb']=(A,"	bool result = Save_Chunks(csave);\n	if (!result) {\n		return false;\n	}\n	file->Close();\n	return true;\n")
H['Sp']=(A,"	if (Save_Chunks(csave)) {\n		file->Close();\n		return true;\n	}\n	return false;\n")
F="	} else if (database_filename != NULL && stricmp(Filename, database_filename) != 0) {"
H['Sn']=(F,"	} else if (database_filename && stricmp(Filename, database_filename)) {")
FH="	header.Reserved[0] = header.Reserved[1] = 0;\n	if (!csave.Begin_Chunk(0x800)) {"
H['Hm']=(FH,"	header.Reserved[1] = 0;\n	header.Reserved[0] = 0;\n	if (!csave.Begin_Chunk(0x800)) {")
HE="	if (csave.Write(&header, sizeof(header)) < sizeof(header)) {\n		return false;\n	}\n	if (csave.End_Chunk()) {\n		return true;\n	}\n	return false;"
H['Hf']=(HE,HE.replace("	if (csave.End_Chunk()) {\n		return true;\n	}\n	return false;","	if (!csave.End_Chunk()) {\n		return false;\n	}\n	return true;"))
H['Hr']=(HE,HE.replace("	if (csave.End_Chunk()) {\n		return true;\n	}\n	return false;","	return csave.End_Chunk();"))
HC="	header.Version = 0x100;\n	header.Count = Entries.Num_Records();\n"
TOP="	if (!Save_File_Header(csave)) {\n		return false;\n	}\n	if (!Save_Key_Names(csave, KeyNames)) {\n		return false;\n	}\n"
H['To']=(TOP,"	if (!Save_File_Header(csave) || !Save_Key_Names(csave, KeyNames)) {\n		return false;\n	}\n")
L="	HashNodeClass<SplineEntryClass *> *node = Entries.First_Valid();\n	while (node != NULL) {\n"
H['Ld']=(L,"	HashNodeClass<SplineEntryClass *> *node;\n	node = Entries.First_Valid();\n	while (node != NULL) {\n")
H['Lt']=(L,L.replace('node != NULL','node'))
H['Lf']=(L,L.replace('Entries.First_Valid()','Entries.First()'))
KL="	for (unsigned int i = 1; i < count + 1; i++) {\n		if (!Write_String(csave, names[i])) {\n			return false;\n		}\n	}\n"
H['Kw']=(KL,"	unsigned int i = 1;\n	while (i < count + 1) {\n		if (!Write_String(csave, names[i])) {\n			return false;\n		}\n		i++;\n	}\n")
H['Ka']=(KL,"	for (unsigned int i = 0; i < count; i++) {\n		if (!Write_String(csave, names[i + 1])) {\n			return false;\n		}\n	}\n")
KB="	if (!csave.Begin_Chunk(0x808)) {\n		return false;\n	}\n	unsigned int count = names.Count() - 1;\n	if (csave.Write(&count, 4) < 4) {\n		return false;\n	}\n"
H['Kb']=(KB,"	if (!csave.Begin_Chunk(0x808)) {\n		return false;\n	}\n	int count = names.Count() - 1;\n	if (csave.Write(&count, 4) < 4) {\n		return false;\n	}\n")
KT="	unsigned int count = names.Count() - 1;\n	if (csave.Write(&count, 4) < 4) {"
H['Kx']=(KT,"	unsigned int count = names.Count() - 1;\n	if (csave.Write(&count, sizeof(count)) != sizeof(count)) {")
KE="			return false;\n		}\n	}\n	if (csave.End_Chunk()) {\n		return true;\n	}\n	return false;\n}\n\n// @0x487F00"
END="	if (csave.End_Chunk()) {\n		return true;\n	}\n	return false;"
H['Kf']=(KE,KE.replace(END,"	if (!csave.End_Chunk()) {\n		return false;\n	}\n	return true;"))
H['Ke']=(KE,KE.replace(END,"	if (!csave.End_Chunk()) {\n		return false;\n	} else {\n		return true;\n	}"))
H['Kq']=(KE,KE.replace(END,"	bool result = csave.End_Chunk();\n	return result;"))
EN="		if (entry == NULL || !Save_Entry(csave, entry)) {\n			return false;\n		}\n		node = node->Next_Valid();"
H['E2']=(EN,"		if (entry == NULL) {\n			return false;\n		}\n		if (!Save_Entry(csave, entry)) {\n			return false;\n		}\n		node = node->Next_Valid();")
H['En']=(EN,EN.replace('entry == NULL','!entry'))
FORMS={k:[v] for k,v in H.items()}
for c in ('To+Ld','To+E2','Hf+Kf','To+Kf','Sp+To','Hm+To','Lt+En'): FORMS[c.replace('+','_')]=[H[x] for x in c.split('+')]
