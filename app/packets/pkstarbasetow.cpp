// Earth & Beyond client (reconstruction): app\packets\pkstarbasetow.cpp. Notes at the end of the file.
#include "pkstarbasetow.h"
#include <stdio.h>
#include "..\common\sector_types.h"	// Sector_Type_To_String
StarbaseReqPacketClass::StarbaseReqPacketClass(int player_id, unsigned char action, int starbase_id) :
	PlayerID(player_id),
	StarbaseID(starbase_id),
	Action(action)
{
}

StarbaseReqPacketClass::StarbaseReqPacketClass(PacketClass *raw)
{
	raw->Get_Data(&PlayerID, sizeof(PlayerID));
	raw->Get_Data(&StarbaseID, sizeof(StarbaseID));
	raw->Get_Data(&Action, sizeof(Action));
}

PacketClass *StarbaseReqPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(78, Get_Data_Size());
	raw->Add_Data(&PlayerID, sizeof(PlayerID));
	raw->Add_Data(&StarbaseID, sizeof(StarbaseID));
	raw->Add_Data(&Action, sizeof(Action));
	return(raw);
}

int StarbaseReqPacketClass::Get_Data_Size()
{
	return(sizeof(PlayerID) + sizeof(StarbaseID) + sizeof(Action));
}

int StarbaseReqPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {PlayerID=%d StarbaseID=%d Action=%d}", "Starbase_Request", PlayerID, StarbaseID, Action));
}

StarbaseSetPacketClass::StarbaseSetPacketClass(unsigned char action, unsigned char exit_mode, int starbase_id) :
	StarbaseID(starbase_id),
	Action(action),
	ExitMode(exit_mode)
{
}

StarbaseSetPacketClass::StarbaseSetPacketClass(PacketClass *raw)
{
	raw->Get_Data(&StarbaseID, sizeof(StarbaseID));
	raw->Get_Data(&Action, sizeof(Action));
	raw->Get_Data(&ExitMode, sizeof(ExitMode));
}

PacketClass *StarbaseSetPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(79, Get_Data_Size());
	raw->Add_Data(&StarbaseID, sizeof(StarbaseID));
	raw->Add_Data(&Action, sizeof(Action));
	raw->Add_Data(&ExitMode, sizeof(ExitMode));
	return(raw);
}

int StarbaseSetPacketClass::Get_Data_Size()
{
	return(sizeof(StarbaseID) + sizeof(Action) + sizeof(ExitMode));
}

int StarbaseSetPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {StarbaseID=%d Action=%d ExitMode=%s}", "Starbase_Set", StarbaseID, Action, Sector_Type_To_String(ExitMode)));
}

StarbaseTowPacketClass::StarbaseTowPacketClass(int starbase_id1, int tow_cost1, int starbase_id2, int tow_cost2, int starbase_id3, int tow_cost3) : StarbaseID1(starbase_id1), StarbaseID2(starbase_id2), StarbaseID3(starbase_id3), TowCost1(tow_cost1), TowCost2(tow_cost2), TowCost3(tow_cost3)
{
}

StarbaseTowPacketClass::StarbaseTowPacketClass(PacketClass *raw)
{
	raw->Get_Data(&StarbaseID1, sizeof(StarbaseID1));
	raw->Get_Data(&StarbaseID2, sizeof(StarbaseID2));
	raw->Get_Data(&StarbaseID3, sizeof(StarbaseID3));
	raw->Get_Data(&TowCost1, sizeof(TowCost1));
	raw->Get_Data(&TowCost2, sizeof(TowCost2));
	raw->Get_Data(&TowCost3, sizeof(TowCost3));
}

PacketClass *StarbaseTowPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(80, Get_Data_Size());
	raw->Add_Data(&StarbaseID1, sizeof(StarbaseID1));
	raw->Add_Data(&StarbaseID2, sizeof(StarbaseID2));
	raw->Add_Data(&StarbaseID3, sizeof(StarbaseID3));
	raw->Add_Data(&TowCost1, sizeof(TowCost1));
	raw->Add_Data(&TowCost2, sizeof(TowCost2));
	raw->Add_Data(&TowCost3, sizeof(TowCost3));
	return(raw);
}

int StarbaseTowPacketClass::Get_Data_Size()
{
	return(sizeof(StarbaseID1) + sizeof(StarbaseID2) + sizeof(StarbaseID3) + sizeof(TowCost1) + sizeof(TowCost2) + sizeof(TowCost3));
}

int StarbaseTowPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {StarbaseID1=%d) {StarbaseID2=%d) {StarbaseID3=%d) (TowCost1=%d) (TowCost2=%d) (TowCost3=%d)", "Starbase Tow", StarbaseID1, StarbaseID2, StarbaseID3, TowCost1, TowCost2, TowCost3));
}


/*
**	Reconstruction notes (pkstarbasetow.cpp)
**
**	* Client 0x8A2D70-0x8A35D0 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
**	* Not rebuilt yet: opcode 79 (declared in pk_classes.h).
*/
