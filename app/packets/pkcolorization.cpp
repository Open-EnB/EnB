// Earth & Beyond client (reconstruction): app\packets\pkcolorization.cpp. Notes at the end of the file.
#include "pkcolorization.h"
#include <stdio.h>

ColorizationPacketClass::ColorizationPacketClass(int game_id, const std::vector<RegionMaterialDefStruct> &regions) :	// NAME 1 neutral: neutral (D10); NAME 2 builder [game_id, regions]
	GameID(game_id),
	Regions(regions)
{
	Channel = Get_Object_Channel(GameID, -1);
}

ColorizationPacketClass::ColorizationPacketClass(PacketClass *raw)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	short count = 0;
	raw->Get_Data(&count, sizeof(count));
	Regions.reserve(count);
	for (int i = 0; i < count; i++) {
		RegionMaterialDefStruct region;	// NAME 2 builder [region]
		raw->Get_Data(&region.Primary.Unknown00, sizeof(region.Primary.Unknown00));
		raw->Get_Data(&region.Primary.Unknown04, sizeof(region.Primary.Unknown04));
		raw->Get_Data(&region.Secondary.Unknown00, sizeof(region.Secondary.Unknown00));
		raw->Get_Data(&region.Secondary.Unknown04, sizeof(region.Secondary.Unknown04));
		Regions.push_back(region);
	}
}

PacketClass *ColorizationPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(17, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	int count = Regions.size();
	raw->Add_Data(&count, sizeof(short));
	for (std::vector<RegionMaterialDefStruct>::iterator it = Regions.begin(); it != Regions.end(); ++it) {	// NAME 2 builder [it]
		raw->Add_Data(&it->Primary.Unknown00, sizeof(it->Primary.Unknown00));
		raw->Add_Data(&it->Primary.Unknown04, sizeof(it->Primary.Unknown04));
		raw->Add_Data(&it->Secondary.Unknown00, sizeof(it->Secondary.Unknown00));
		raw->Add_Data(&it->Secondary.Unknown04, sizeof(it->Secondary.Unknown04));
	}
	return(raw);
}

int ColorizationPacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(short) + Regions.size() * sizeof(RegionMaterialDefStruct));
}

int ColorizationPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {GameID=%d NumRegions=%d}", "Colorization", GameID, Regions.size()));
}


/*
**	Reconstruction notes (pkcolorization.cpp)
**
**	* Client 0x87F2F0-0x87F8F0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). MessageCount by hand (builder P3, 2026-10-26), 4 of 5 exact in appfile.py
**	  match: a std::vector of 32-byte regions (Vector3 members: the client copies them member by
**	  member); the raw constructor reserves the count first. The value constructor 0x87F320 exact
**	  (builder PK3, 2026-10-29) once a region is two {int, Vector3} halves: the nested copy
**	  constructors put the inline copy's pointer on the region's last dword, as the client's.
**	* The file name is provisional (no assert names it).
*/
