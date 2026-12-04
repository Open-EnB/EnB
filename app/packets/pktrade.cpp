// Earth & Beyond client (reconstruction): app\packets\pktrade.cpp. Notes at the end of the file.
#include "pktrade.h"
#include <stdio.h>


TradePacketClass::TradePacketClass(bool type, int partner_id) : PartnerID(partner_id), Type(type)
{
}

TradePacketClass::TradePacketClass(PacketClass *raw)
{
	raw->Get_Data(&PartnerID, sizeof(PartnerID));
	raw->Get_Data(&Type, sizeof(Type));
}

PacketClass *TradePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(31, Get_Data_Size());
	raw->Add_Data(&PartnerID, sizeof(PartnerID));
	raw->Add_Data(&Type, sizeof(Type));
	return(raw);
}

int TradePacketClass::Get_Data_Size()
{
	return(sizeof(PartnerID) + sizeof(Type));
}

int TradePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Trade_Action {PartnerID=%d Type=%d}", PartnerID, Type));
}


/*
**	Reconstruction notes (pktrade.cpp)
**
**	* Client 0x8AB290-0x8AB530 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
*/
