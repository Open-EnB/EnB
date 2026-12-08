// Earth & Beyond client (reconstruction): app\packets\pkunknown_861760.cpp. Notes at the end of the file.
#include "pkunknown_861760.h"
#include "quat.h"
#include <stdio.h>

GameEditorPositionalUpdatePacketClass::GameEditorPositionalUpdatePacketClass(int game_id, const Matrix3D &transform) :
	GameID(game_id),
	Transform(transform)
{
}

GameEditorPositionalUpdatePacketClass::GameEditorPositionalUpdatePacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	Quaternion rotation;
	raw->Get_Data(&rotation, sizeof(rotation));
	Vector3 position;
	raw->Get_Data(&position, sizeof(position));
	Transform = Matrix3D(rotation, position);
}

GameEditorPositionalUpdatePacketClass::~GameEditorPositionalUpdatePacketClass()
{
}

PacketClass *GameEditorPositionalUpdatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(30002, Get_Data_Size());
	Quaternion rotation = Build_Quaternion(Transform);
	Vector3 position = Transform.Get_Translation();
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&rotation, sizeof(rotation));
	raw->Add_Data(&position, sizeof(position));
	return(raw);
}

int GameEditorPositionalUpdatePacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(Quaternion) + sizeof(Vector3));
}

int GameEditorPositionalUpdatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d}", "GameEditorPositionalUpdate", GameID));
}

bool GameEditorPositionalUpdatePacketClass::Process_Packet(void *)
{
	return(true);
}


/*
**	Reconstruction notes (pkunknown_861760.cpp)
**
**	* Client 0x861760-0x861B00 (0x861730 is the previous object's guarded static, 0xC416FC; this one's is
**	  0x861B00): the send-only game-editor packet 30002 (not in the packet switch: its Process_Packet
**	  returns true here), written by hand (builder P5, 2026-10-27): a transform sent as a quaternion and
**	  a position (Build_Quaternion, Matrix3D::Set).
**	* The file name is provisional (no assert names it).
*/
