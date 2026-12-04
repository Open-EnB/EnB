// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkstarbasetow.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8A2D70-0x8A35D0 rebuilt so far (opcode 78, 79, 80); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKSTARBASETOW_H  // NAME 1 [pkstarbasetow]: provisional, pk + its first named class's name
#define PKSTARBASETOW_H

#include "pk.h"

char *Sector_Type_To_String(int sector_type);	// 0x84A3B0 (app/common/sector_types.h; declared here too: pk_classes.h is pad-sensitive)  // NAME 3 agree qwen+sonnet; was Sector_Type_Name: what it returns

// opcode 78 (0x004E, STARBASE_REQUEST): vtable 0xB0B868, constructor 0x8A2DF0, 0x18 bytes
class StarbaseReqPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	StarbaseReqPacketClass(int player_id, unsigned char action, int starbase_id);	// 0x8A2D70 (ui_avatar_cust.cpp's 0x551C80: the client's PlayerID, 10, 0)  // NAME 1 [player_id, action, starbase_id]: after the members they set
	StarbaseReqPacketClass(PacketClass *raw);	// 0x8A2DF0
	virtual PacketClass *Encode();	// +0x04 0x8A2EB0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x867F80 (clientstub.cpp l.92)
	virtual int Get_Data_Size();	// +0x0C 0x8A2F90
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A2FB0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int PlayerID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'PlayerID='
	int StarbaseID;	// +0x10  // NAME 2 gen: the client's Print text 'StarbaseID='
	unsigned char Action;	// +0x14  // NAME 2 gen: the client's Print text 'Action=' (callers pass 0..11)
	char Unknown15[0x3];	// +0x15
};

// opcode 79 (0x004F, STARBASE_SET): vtable 0xB0B898, constructor 0x8A3090, 0x14 bytes
class StarbaseSetPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	StarbaseSetPacketClass(unsigned char action, unsigned char exit_mode, int starbase_id);	// 0x8A2FF0
	StarbaseSetPacketClass(PacketClass *raw);	// 0x8A3090
	virtual PacketClass *Encode();	// +0x04 0x8A3150  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x7381C0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A3230
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A3250  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int StarbaseID;	// +0x0C  // NAME 2 gen: the client's Print text 'StarbaseID='
	unsigned char Action;	// +0x10  // NAME 2 gen: the client's Print text 'Action='
	unsigned char ExitMode;	// +0x11 (a sector type: Sector_Type_To_String)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'ExitMode='
};

// opcode 80 (0x0050, ?): vtable 0xB0B8C8, constructor 0x8A3370, 0x24 bytes
class StarbaseTowPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	StarbaseTowPacketClass(int starbase_id1, int tow_cost1, int starbase_id2, int tow_cost2, int starbase_id3, int tow_cost3);	// 0x8A32A0
	StarbaseTowPacketClass(PacketClass *raw);	// 0x8A3370
	virtual PacketClass *Encode();	// +0x04 0x8A3450  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x738330 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A3560
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A3580  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int StarbaseID1;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'StarbaseID1='
	int StarbaseID2;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'StarbaseID2='
	int StarbaseID3;	// +0x14  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'StarbaseID3='
	int TowCost1;	// +0x18  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'TowCost1='
	int TowCost2;	// +0x1C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'TowCost2='
	int TowCost3;	// +0x20  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'TowCost3='
};

#endif
