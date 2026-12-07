// Earth & Beyond client (reconstruction): app\packets\pknote.cpp. Notes at the end of the file.
#include "pknote.h"
#include <stdio.h>

NotePacketClass::NotePacketClass(__int64 unknown10, __int64 unknown18) :  // NAME 5 thunk A [unknown10 1, unknown18 1]: binary.md 5.11
	Unknown10(unknown10),
	Unknown18(unknown18),
	Unknown20(0),
	Unknown24(0)
{
}

NotePacketClass::NotePacketClass(PacketClass *raw) :  // NAME 5 thunk A [raw 2]: binary.md 5.11
	Unknown10(0),
	Unknown18(0),
	Unknown20(0),
	Unknown24(0)
{
	raw->Get_Data(&Unknown10);
	raw->Get_Data(&Unknown18);
}

NotePacketClass::~NotePacketClass()
{
}

PacketClass *NotePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(108, Get_Data_Size());
	raw->Add_Data(Unknown10);
	raw->Add_Data(Unknown18);
	return(raw);
}

int NotePacketClass::Get_Data_Size()  // NAME 2 builder
{
	return(sizeof(Unknown10) + sizeof(Unknown18));
}

int NotePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Note:"));
}


/*
**	Reconstruction notes (pknote.cpp)
**
**	* Client 0x89EF20-0x89F1C0 (0x89EEF0 is the previous object's guarded static, 0xC416FC; this one's is 0x89F1C0):
**	  opcode 108, written by hand (builder P4, 2026-10-27). The value constructor comes first.
**	* The file name is provisional (no assert names it).
*/
