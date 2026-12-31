// Earth & Beyond client (reconstruction): app\packets\gameedit\pkgekv.cpp. Notes at the end of the file.
#include "pkgekv.h"
#include "..\..\shared\g_assert.h"
#include <stdio.h>
#include <string.h>

GameEditorKVRequestPacketClass::GameEditorKVRequestPacketClass(int game_id, bool subscribe, char *s) : GameID(game_id), Subscribe(subscribe != 0), Size(0), Data(NULL), Owned(false)  // NAME 5 thunk confirmed [game_id 2, subscribe 2, s 2]
{



	G_ASSERT(s);
	Data = s;
	Size = strlen(s) + 1;
}

GameEditorKVRequestPacketClass::GameEditorKVRequestPacketClass(PacketClass *raw) : GameID(0), Subscribe(0), Size(0), Data(NULL), Owned(false)  // NAME 5 thunk confirmed [raw 2]
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&Subscribe, sizeof(Subscribe));
	raw->Get_Data(&Size, sizeof(Size));
	if (Size > 0) {
		Data = new char[Size];




		G_ASSERT(Data);
		Owned = true;
		raw->Get_Data(Data, Size);
	}
}

GameEditorKVRequestPacketClass::~GameEditorKVRequestPacketClass()  // NAME 5 thunk confirmed
{
	if (Owned) {
		delete [] Data;
	}
}

PacketClass *GameEditorKVRequestPacketClass::Encode()  // NAME 5 thunk confirmed
{
	PacketClass *raw = new PacketClass(30005, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&Subscribe, sizeof(Subscribe));
	raw->Add_Data(&Size, sizeof(Size));
	if (Size > 0) {
		raw->Add_Data(Data, Size);
	}
	return(raw);
}

int GameEditorKVRequestPacketClass::Get_Data_Size()  // NAME 5 thunk confirmed
{
	return(Size + sizeof(GameID) + sizeof(Subscribe) + sizeof(Size));
}

int GameEditorKVRequestPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d Subscribe=%s Keys=%s}", "GameEditorRequestKeyValues", GameID, Subscribe ? "yes" : "no", Data));
}


GameEditorKVCancelPacketClass::GameEditorKVCancelPacketClass(int game_id) : GameID(game_id)  // NAME 5 thunk confirmed [game_id 2]
{
}

GameEditorKVCancelPacketClass::GameEditorKVCancelPacketClass(PacketClass *raw)  // NAME 5 thunk confirmed [raw 2]
{
	raw->Get_Data(&GameID, sizeof(GameID));
}

PacketClass *GameEditorKVCancelPacketClass::Encode()  // NAME 5 thunk confirmed
{
	PacketClass *raw = new PacketClass(30006, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	return(raw);
}

int GameEditorKVCancelPacketClass::Get_Data_Size()  // NAME 5 thunk confirmed
{
	return(sizeof(GameID));
}

int GameEditorKVCancelPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d}", "GameEditorCancelKeyValues", GameID));
}

GameEditorKVUpdatePacketClass::GameEditorKVUpdatePacketClass(int game_id, char *data, int size) :
	GameID(game_id),
	Data(data),
	Size(size),
	Owned(false)
{
}

GameEditorKVUpdatePacketClass::GameEditorKVUpdatePacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&Size, sizeof(Size));
	Data = new char[Size];

















	G_ASSERT(Data);
	Owned = true;
	raw->Get_Data(Data, Size);
}

GameEditorKVUpdatePacketClass::~GameEditorKVUpdatePacketClass()
{
	if (Owned) {
		delete [] Data;
	}
}

PacketClass *GameEditorKVUpdatePacketClass::Encode()
{
	PacketClass *packet = new PacketClass(30007, Get_Data_Size());

	G_ASSERT(packet);
	packet->Add_Data(&GameID, sizeof(GameID));
	packet->Add_Data(&Size, sizeof(Size));
	packet->Add_Data(Data, Size);
	return(packet);
}

int GameEditorKVUpdatePacketClass::Get_Data_Size()
{
	return(Size + sizeof(GameID) + sizeof(Size));
}

int GameEditorKVUpdatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d}", "GameEditorUpdateKeyValues", GameID));
}

bool GameEditorKVUpdatePacketClass::Process_Packet(void *)
{
	return(true);
}


GameEditorKVModifyPacketClass::GameEditorKVModifyPacketClass(int game_id, char *data, int size) :
	GameID(game_id),
	Data(data),
	Size(size),
	Owned(false)
{
}

GameEditorKVModifyPacketClass::GameEditorKVModifyPacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&Size, sizeof(Size));
	Data = new char[Size];









	G_ASSERT(Data);
	Owned = true;
	raw->Get_Data(Data, Size);
}

GameEditorKVModifyPacketClass::~GameEditorKVModifyPacketClass()
{
	if (Owned) {
		delete [] Data;
	}
}

PacketClass *GameEditorKVModifyPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(30008, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&Size, sizeof(Size));
	raw->Add_Data(Data, Size);
	return(raw);
}

int GameEditorKVModifyPacketClass::Get_Data_Size()
{
	return(Size + sizeof(GameID) + sizeof(Size));
}

int GameEditorKVModifyPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d}", "GameEditorModifyKeyValues", GameID));
}


/*
**	Reconstruction notes (gameedit\pkgekv.cpp)
**
**	* Client 0x85E640-0x85F220 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* Opcodes 30005, 30008 and the send-only 30007 (not in the packet switch; Process_Packet true) written
**	  by hand (builder P5, 2026-10-27): G_ASSERT(s) on line 12, G_ASSERT(Data) on lines 28, 120 and 181,
**	  30007 Build's G_ASSERT(packet) on line 136 (blank lines above them).
**	* The object is the client's app\packets\gameedit\pkgekv.cpp (those asserts' __FILE__); the file
**	  was pkunknown_85e640.cpp until the rename (D95(c), builder P6, 2026-10-27).
*/
