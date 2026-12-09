// Earth & Beyond client (reconstruction): app\packets\pknotelist.cpp. Notes at the end of the file.
#include "pknotelist.h"
#include "nstrdup.h"
#include <stdio.h>
#include "..\shared\auth_product.h"
NoteListPacketClass::NoteListPacketClass()
{
}

NoteListPacketClass::NoteListPacketClass(PacketClass *raw)
{
	while (raw->Data.Get_Size() - raw->Data.Get_Position() >= sizeof(NoteListEntryStruct)) {
		NoteListEntryStruct note;
		raw->Get_Data(&note.Unknown00);
		raw->Get_Data(&note.Unknown04);
		raw->Get_Data(note.Unknown08, sizeof(note.Unknown08));
		Notes.push_back(note);
	}
}

NoteListPacketClass::~NoteListPacketClass()
{
}

PacketClass *NoteListPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(183, Get_Data_Size());
	for (std::list<NoteListEntryStruct>::iterator it = Notes.begin(); it != Notes.end(); it++) {
		raw->Add_Data(it->Unknown00);
		raw->Add_Data(it->Unknown04);
		raw->Add_Data(it->Unknown08, sizeof(it->Unknown08));
	}
	return(raw);
}

int NoteListPacketClass::Get_Data_Size()
{
	return(Notes.size() * sizeof(NoteListEntryStruct));
}

int NoteListPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "NoteList:"));
}

bool NoteListPacketClass::Add_Note(int unknown00, long unknown04, const char *unknown08)
{
	if (Notes.size() > 15) {
		return(false);
	}
	NoteListEntryStruct note;
	note.Unknown00 = unknown00;
	note.Unknown04 = unknown04;
	Safe_Strncpy(note.Unknown08, sizeof(note.Unknown08), unknown08);
	Notes.push_back(note);
	return(true);
}

NoteContentPacketClass::NoteContentPacketClass(long note_id, const char *unknown10, const char *unknown54) :
	Unknown0C(note_id),
	Unknown54(0)
{
	Safe_Strncpy(Unknown10, sizeof(Unknown10), unknown10);
	Unknown54 = nstrdup(unknown54);
}

NoteContentPacketClass::NoteContentPacketClass(PacketClass *raw) :
	Unknown0C(0),
	Unknown54(0)
{
	raw->Get_Data(&Unknown0C);
	raw->Get_Data(Unknown10, sizeof(Unknown10));
	Unknown54 = raw->Get_String();
}

NoteContentPacketClass::~NoteContentPacketClass()
{
	delete [] Unknown54;
}

PacketClass *NoteContentPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(184, Get_Data_Size());
	raw->Add_Data(Unknown0C);
	raw->Add_Data(Unknown10, sizeof(Unknown10));
	raw->Add_String(Unknown54);
	return(raw);
}

int NoteContentPacketClass::Get_Data_Size()
{
	return(PacketClass::Get_Size(Unknown54) + sizeof(Unknown0C) + sizeof(Unknown10));
}

int NoteContentPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "NoteContent:"));
}


/*
**	Reconstruction notes (pknotelist.cpp)
**
**	* Client 0x87EA50-0x87F2F0 (0x87EA30 is the previous object's guarded static, 0xC416FC; this one's
**	  is at 0x87F2F0): NoteList 183 (a std::list of 0x4C-byte notes:
**	  builder P6, 2026-10-27), then NoteContent 184 (builder P4, 2026-10-26), written by hand.
**	* The file name is provisional (no assert names it).
*/
