// Earth & Beyond client (reconstruction): app\packets\gameedit\pkgesave.cpp. Notes at the end of the file.
#include "pkgesave.h"
#include "..\..\shared\g_assert.h"
#include "nstrdup.h"
#include <stdio.h>
#include <string.h>

GameEditorSaveSectorPacketClass::GameEditorSaveSectorPacketClass()
{
}

GameEditorSaveSectorPacketClass::GameEditorSaveSectorPacketClass(PacketClass *)
{
}

GameEditorSaveSectorPacketClass::~GameEditorSaveSectorPacketClass() {}

PacketClass *GameEditorSaveSectorPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(30027, Get_Data_Size());
	return(raw);
}

int GameEditorSaveSectorPacketClass::Get_Data_Size()
{
	return(0);
}

int GameEditorSaveSectorPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	strcpy(buffer, "GameEditorSaveSector {NO DATA}");
	return(strlen(buffer));
}

GameEditorSectorSavedPacketClass::GameEditorSectorSavedPacketClass(bool success, const char *message) :
	Success(success),
	Length(0),
	Message(NULL)
{
	if (message != NULL) {
		Message = nstrdup(message);
		Length = strlen(message) + 1;
	}
}

GameEditorSectorSavedPacketClass::GameEditorSectorSavedPacketClass(PacketClass *raw) :
	Success(false),
	Length(0),
	Message(NULL)
{
	raw->Get_Data(&Success, sizeof(Success));
	raw->Get_Data(&Length, sizeof(Length));
	if (Length > 0) {
		Message = new char[Length];





















		G_ASSERT(Message);
		raw->Get_Data(Message, Length);
	}
}

GameEditorSectorSavedPacketClass::~GameEditorSectorSavedPacketClass()
{
	delete [] Message;
}

PacketClass *GameEditorSectorSavedPacketClass::Encode()
{
	PacketClass *packet = new PacketClass(30028, Get_Data_Size());

	G_ASSERT(packet);
	packet->Add_Data(&Success, sizeof(Success));
	packet->Add_Data(Length);
	packet->Add_Data(Message, Length);
	return(packet);
}

int GameEditorSectorSavedPacketClass::Get_Data_Size()
{
	return(Length + sizeof(Success) + sizeof(Length));
}

int GameEditorSectorSavedPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {Success=%s,Message=%s}", "GameEditorSectorSaved", Success ? "true" : "false", Message));
}

bool GameEditorSectorSavedPacketClass::Process_Packet(void *)
{
	return(true);
}


/*
**	Reconstruction notes (pkgesave.cpp)
**
**	* The client's app\Packets\gameedit\pkgesave.cpp (its asserts' __FILE__), 0x861DB0-0x862320 (0x861D80 is
**	  the previous object's guarded static, 0xC416FC; this one's is 0x862320). Opcode 30027 written by hand
**	  (builder P5, 2026-10-27, as pkunknown_861db0.cpp, renamed under D95(c)), as 30023's (gameedit\pkgeplan.cpp);
**	  the send-only 30028 (not in the packet switch: its Process_Packet returns true here) by builder A-opus
**	  (2026-10-27): the raw constructor's G_ASSERT(Message) on line 76, Build's G_ASSERT(packet) on line 90.
*/
