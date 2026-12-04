// Earth & Beyond client (reconstruction): app\packets\pkstarbase_avatar_change.cpp. Notes at the end of the file.
#include "pkstarbase_avatar_change.h"
#include "vector3.h"
#include <stdio.h>


Starbase_Avatar_ChangePacketClass::Starbase_Avatar_ChangePacketClass(int avatar_id, int room_type, float orient, Vector3 *position, int action_flag) :
	AvatarID(avatar_id), RoomType(room_type), Orient(orient), Unknown18(position->X), Unknown1C(position->Y), Unknown20(position->Z), ActionFlag(action_flag)
{
}

Starbase_Avatar_ChangePacketClass::Starbase_Avatar_ChangePacketClass(PacketClass *raw)
{
	raw->Get_Data(&AvatarID, sizeof(AvatarID));
	raw->Get_Data(&RoomType, sizeof(RoomType));
	raw->Get_Data(&Orient, sizeof(Orient));
	raw->Get_Data(&Unknown18, sizeof(Unknown18));
	raw->Get_Data(&Unknown1C, sizeof(Unknown1C));
	raw->Get_Data(&Unknown20, sizeof(Unknown20));
	raw->Get_Data(&ActionFlag, sizeof(ActionFlag));
}

PacketClass *Starbase_Avatar_ChangePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(157, Get_Data_Size());
	raw->Add_Data(&AvatarID, sizeof(AvatarID));
	raw->Add_Data(&RoomType, sizeof(RoomType));
	raw->Add_Data(&Orient, sizeof(Orient));
	raw->Add_Data(&Unknown18, sizeof(Unknown18));
	raw->Add_Data(&Unknown1C, sizeof(Unknown1C));
	raw->Add_Data(&Unknown20, sizeof(Unknown20));
	raw->Add_Data(&ActionFlag, sizeof(ActionFlag));
	return(raw);
}

int Starbase_Avatar_ChangePacketClass::Get_Data_Size()
{
	return(sizeof(AvatarID) + sizeof(RoomType) + sizeof(Orient) + sizeof(Unknown18) + sizeof(Unknown1C) + sizeof(Unknown20) + sizeof(ActionFlag));
}

int Starbase_Avatar_ChangePacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "Starbase_Avatar_Change {AvatarID=%d RoomType=%d Orient=%f Position=(%f,%f,%f) ActionFlag=%d}", AvatarID, RoomType, Orient, Unknown18, Unknown1C, Unknown20, ActionFlag));
}

StarbaseAvatarUpdatePacketClass::StarbaseAvatarUpdatePacketClass(int avatar_id, float orient, Vector3 *position, int action_flag, int room) :
	AvatarID(avatar_id), Orient(orient), Unknown14(position->X), Unknown18(position->Y), Unknown1C(position->Z), ActionFlag(action_flag), Room(room)
{
}

StarbaseAvatarUpdatePacketClass::StarbaseAvatarUpdatePacketClass(PacketClass *raw)
{
	raw->Get_Data(&AvatarID, sizeof(AvatarID));
	raw->Get_Data(&Orient, sizeof(Orient));
	raw->Get_Data(&Unknown14, sizeof(Unknown14));
	raw->Get_Data(&Unknown18, sizeof(Unknown18));
	raw->Get_Data(&Unknown1C, sizeof(Unknown1C));
	raw->Get_Data(&ActionFlag, sizeof(ActionFlag));
	raw->Get_Data(&Room, sizeof(Room));
}

PacketClass *StarbaseAvatarUpdatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(158, Get_Data_Size());
	raw->Add_Data(&AvatarID, sizeof(AvatarID));
	raw->Add_Data(&Orient, sizeof(Orient));
	raw->Add_Data(&Unknown14, sizeof(Unknown14));
	raw->Add_Data(&Unknown18, sizeof(Unknown18));
	raw->Add_Data(&Unknown1C, sizeof(Unknown1C));
	raw->Add_Data(&ActionFlag, sizeof(ActionFlag));
	raw->Add_Data(&Room, sizeof(Room));
	return(raw);
}

int StarbaseAvatarUpdatePacketClass::Get_Data_Size()
{
	return(sizeof(AvatarID) + sizeof(Orient) + sizeof(Unknown14) + sizeof(Unknown18) + sizeof(Unknown1C) + sizeof(ActionFlag) + sizeof(Room));
}

int StarbaseAvatarUpdatePacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "Starbase_Avatar_Change {AvatarID=%d Orient=%f Position=(%f,%f,%f) ActionFlag=%d Room=%d}", AvatarID, Orient, Unknown14, Unknown18, Unknown1C, ActionFlag, Room));
}

StarbaseAvatarRoomChangePacketClass::StarbaseAvatarRoomChangePacketClass(int avatar_id, int new_room, int old_room) : AvatarID(avatar_id), NewRoom(new_room), OldRoom(old_room)
{
}

StarbaseAvatarRoomChangePacketClass::StarbaseAvatarRoomChangePacketClass(PacketClass *raw)
{
	raw->Get_Data(&AvatarID, sizeof(AvatarID));
	raw->Get_Data(&NewRoom, sizeof(NewRoom));
	raw->Get_Data(&OldRoom, sizeof(OldRoom));
}

PacketClass *StarbaseAvatarRoomChangePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(159, Get_Data_Size());
	raw->Add_Data(&AvatarID, sizeof(AvatarID));
	raw->Add_Data(&NewRoom, sizeof(NewRoom));
	raw->Add_Data(&OldRoom, sizeof(OldRoom));
	return(raw);
}

int StarbaseAvatarRoomChangePacketClass::Get_Data_Size()
{
	return(sizeof(AvatarID) + sizeof(NewRoom) + sizeof(OldRoom));
}

int StarbaseAvatarRoomChangePacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "Starbase_Room_Change {AvatarID=%d NewRoom=%d OldRoom=%d}", AvatarID, NewRoom, OldRoom));
}

StarbaseAvatarRoomUpdatePacketClass::StarbaseAvatarRoomUpdatePacketClass(int avatar_id, int new_room, int old_room) : AvatarID(avatar_id), NewRoom(new_room), OldRoom(old_room)
{
}

StarbaseAvatarRoomUpdatePacketClass::StarbaseAvatarRoomUpdatePacketClass(PacketClass *raw)
{
	raw->Get_Data(&AvatarID, sizeof(AvatarID));
	raw->Get_Data(&NewRoom, sizeof(NewRoom));
	raw->Get_Data(&OldRoom, sizeof(OldRoom));
}

PacketClass *StarbaseAvatarRoomUpdatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(160, Get_Data_Size());
	raw->Add_Data(&AvatarID, sizeof(AvatarID));
	raw->Add_Data(&NewRoom, sizeof(NewRoom));
	raw->Add_Data(&OldRoom, sizeof(OldRoom));
	return(raw);
}

int StarbaseAvatarRoomUpdatePacketClass::Get_Data_Size()
{
	return(sizeof(AvatarID) + sizeof(NewRoom) + sizeof(OldRoom));
}

int StarbaseAvatarRoomUpdatePacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "Starbase_Room_Update {AvatarID=%d NewRoom=%d OldRoom=%d}", AvatarID, NewRoom, OldRoom));
}


/*
**	Reconstruction notes (pkstarbase_avatar_change.cpp)
**
**	* Client 0x8A3600-0x8A4220 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
**	* 0x8A3600, the sending constructor, written 2026-11-14 (E1): /play 9's starbase crashed on its generated
**	  stand-in (no vtable: ui_starbase.cpp 0x63E2B0 sent a packet with a garbage vptr).
*/
