// Earth & Beyond client (reconstruction): app\packets\pkdecal.cpp. Notes at the end of the file.
#include "pkdecal.h"
#include "..\shared\unknown_4a1590.h"
#include <stdio.h>

DecalPacketClass::DecalPacketClass(int game_id, const std::vector<DecalPacketClass::DecalStruct> &decals) :  // NAME 5 thunk confirmed [game_id 2, decals 2]
	GameID(game_id),
	Decals(decals)
{
	Channel = Get_Object_Channel(GameID, -1);
}

DecalPacketClass::DecalPacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	short count = 0;
	raw->Get_Data(&count, sizeof(count));
	Decals.reserve(count);
	for (int i = 0; i < count; i++) {
		DecalPacketClass::DecalStruct decal;  // NAME 2 builder
		raw->Get_Data(&decal.Unknown00, sizeof(decal.Unknown00));
		raw->Get_Data(&decal.Unknown04, sizeof(decal.Unknown04));
		raw->Get_Data(&decal.Unknown08, sizeof(decal.Unknown08));
		Decals.push_back(decal);
	}
}

PacketClass *DecalPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(16, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	int count = Decals.size();
	raw->Add_Data(&count, sizeof(short));
	for (std::vector<DecalPacketClass::DecalStruct>::iterator it = Decals.begin(); it != Decals.end(); ++it) {  // NAME 2 builder
		raw->Add_Data(&it->Unknown00, sizeof(it->Unknown00));
		raw->Add_Data(&it->Unknown04, sizeof(it->Unknown04));
		raw->Add_Data(&it->Unknown08, sizeof(it->Unknown08));
	}
	return(raw);
}

int DecalPacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(short) + Decals.size() * sizeof(DecalPacketClass::DecalStruct));
}

int DecalPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d NumDecals=%d}", "Decal", GameID, Decals.size()));
}

NameDecalPacketClass::NameDecalPacketClass(int game_id, const char *name, const Vector3 &rgb) :
	GameID(game_id), ColorRGB(rgb)
{
	Safe_Strncpy(Name, sizeof(Name), name);
	Unknown3C = Get_Object_Channel(GameID, -1);
}

NameDecalPacketClass::NameDecalPacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(Name, sizeof(Name));
	raw->Get_Data(&ColorRGB, sizeof(ColorRGB));
}

PacketClass *NameDecalPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(178, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(Name, sizeof(Name));
	raw->Add_Data(&ColorRGB, sizeof(ColorRGB));
	return(raw);
}

int NameDecalPacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(Name) + sizeof(ColorRGB));
}

int NameDecalPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d Name=%s RGB=%f %f %f}", "NameDecal", GameID, Name, ColorRGB[0], ColorRGB[1], ColorRGB[2]));
}


/*
**	Reconstruction notes (pkdecal.cpp)
**
**	* Client 0x8805C0-0x8812D0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
**	* DECAL 16's constructors 0x8805C0 / 0x8807B0 exact once DecalPacketClass::DecalStruct's 16-byte field is a Vector4
**	  (builder PK3, 2026-10-29): with float[4] the struct is trivially copied (rep movsd) and push_back's
**	  insert stays out of line; with Vector4's copy constructor the client's member-by-member copy
**	  (one pointer at +0x10) and the inlined insert both follow.
*/
