// Earth & Beyond client (reconstruction): app\packets\gameedit\pkgeclon.cpp. Notes at the end of the file.
#include "pkgeclon.h"
#include "..\..\shared\g_assert.h"
#include "nstrdup.h"
#include <stdio.h>
#include <string.h>

GameEditorClonePacketClass::GameEditorClonePacketClass(int game_id, const char *new_name, const Matrix3D &transform) :
	GameID(game_id),
	Transform(transform)
{


	G_ASSERT(new_name);
	NewNameSize = strlen(new_name);
	NewName = nstrdup(new_name);
}

GameEditorClonePacketClass::GameEditorClonePacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&Transform, sizeof(Transform));
	raw->Get_Data(&NewNameSize, sizeof(NewNameSize));
	NewName = new char[NewNameSize];
	raw->Get_Data(NewName, NewNameSize);
}

PacketClass *GameEditorClonePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(30021, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&Transform, sizeof(Transform));
	raw->Add_Data(&NewNameSize, sizeof(NewNameSize));
	raw->Add_Data(NewName, NewNameSize);
	return(raw);
}

int GameEditorClonePacketClass::Get_Data_Size()
{
	return(NewNameSize + sizeof(GameID) + sizeof(Transform) + sizeof(NewNameSize));
}

int GameEditorClonePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d, NewName=%s}", "GameEditorClone", GameID, NewName));
}

GameEditorCloneResponsePacketClass::GameEditorCloneResponsePacketClass(int original_game_id, int clone_game_id, const char *error_msg) :
	CloneSuccess(true),
	OriginalGameID(original_game_id),
	CloneGameID(clone_game_id),
	Size(0),
	ErrorMsg(NULL)
{
	if (error_msg != NULL) {
		CloneSuccess = false;
		ErrorMsg = nstrdup(error_msg);
		Size = strlen(error_msg) + 1;
	}
}

GameEditorCloneResponsePacketClass::GameEditorCloneResponsePacketClass(PacketClass *raw) :
	CloneSuccess(true),
	OriginalGameID(-1),
	CloneGameID(-1),
	Size(0),
	ErrorMsg(NULL)
{
	raw->Get_Data(&CloneSuccess, sizeof(CloneSuccess));
	raw->Get_Data(&OriginalGameID, sizeof(OriginalGameID));
	raw->Get_Data(&CloneGameID, sizeof(CloneGameID));
	raw->Get_Data(&Size, sizeof(Size));
	if (Size > 0) {
		ErrorMsg = new char[Size];















		G_ASSERT(ErrorMsg);
		raw->Get_Data(ErrorMsg, Size);
	}
}

GameEditorCloneResponsePacketClass::~GameEditorCloneResponsePacketClass()
{
	if (ErrorMsg != NULL) {
		delete [] ErrorMsg;
	}
}

PacketClass *GameEditorCloneResponsePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(30022, Get_Data_Size());
	raw->Add_Data(&CloneSuccess, sizeof(CloneSuccess));
	raw->Add_Data(&OriginalGameID, sizeof(OriginalGameID));
	raw->Add_Data(&CloneGameID, sizeof(CloneGameID));
	raw->Add_Data(&Size, sizeof(Size));
	if (Size > 0) {
		raw->Add_Data(ErrorMsg, Size);
	} else {
		char zero = 0;
		raw->Add_Data(&zero, 1);
	}
	return(raw);
}

int GameEditorCloneResponsePacketClass::Get_Data_Size()
{
	int size = Size;
	if (size <= 0) {
		size = 1;
	}
	return(size + 13);
}

int GameEditorCloneResponsePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {CloneSuccess=%s, OriginalGameID=%d, CloneGameID=%d, Size=%d, ErrorMsg=%s}", "GameEditorCloneResponse",
		CloneSuccess ? "true" : "false", OriginalGameID, CloneGameID, Size, ErrorMsg ? ErrorMsg : "NULL"));
}

bool GameEditorCloneResponsePacketClass::Process_Packet(void *)
{
	return(true);
}


/*
**	Reconstruction notes (pkgeclon.cpp)
**
**	* The client's app\Packets\gameedit\pkgeclon.cpp (its asserts' __FILE__), 0x85DE30-0x85E610 (0x85DE00 is
**	  the previous object's guarded static, 0xC416FC; this one's is 0x85E610), written by hand (builder P5,
**	  2026-10-27): 30021 'GameEditorClone' (G_ASSERT(new_name) on line 14; NewName is never deleted) and
**	  the send-only 30022 'GameEditorCloneResponse' (not in the packet switch: its Process_Packet returns
**	  true here; G_ASSERT(ErrorMsg) on line 90; an empty message is sent as one 0 byte).
*/
