// Earth & Beyond client (reconstruction): app\packets\pkchangebaseasset.cpp. Notes at the end of the file.
#include "pkchangebaseasset.h"
#include <stdio.h>


ChangeBaseAssetPacketClass::ChangeBaseAssetPacketClass(int game_id, int base_asset, float scale, const Vector3 &hsv_shift) :
	GameID(game_id), BaseAsset(base_asset), Scale(scale), HSVShift(hsv_shift)
{
	Unknown24 = Get_Object_Channel(GameID, -1);
}

ChangeBaseAssetPacketClass::ChangeBaseAssetPacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&BaseAsset, sizeof(BaseAsset));
	raw->Get_Data(&Scale, sizeof(Scale));
	raw->Get_Data(&HSVShift, sizeof(HSVShift));
}

PacketClass *ChangeBaseAssetPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(38, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&BaseAsset, sizeof(BaseAsset));
	raw->Add_Data(&Scale, sizeof(Scale));
	raw->Add_Data(&HSVShift, sizeof(HSVShift));
	return(raw);
}

int ChangeBaseAssetPacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(BaseAsset) + sizeof(Scale) + sizeof(HSVShift));
}

int ChangeBaseAssetPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d BaseAsset=%d Scale=%g HSVShift=(%g,%g,%g)}", "Change_Base_Asset", GameID, BaseAsset, Scale, HSVShift[0], HSVShift[1], HSVShift[2]));
}


/*
**	Reconstruction notes (pkchangebaseasset.cpp)
**
**	* Client 0x87E420-0x87E7A0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
