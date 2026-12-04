// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkequipuse.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8AE810-0x8AEAB0 rebuilt so far (opcode 93); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKEQUIPUSE_H  // NAME 1 [pkequipuse]: provisional, pk + its first named class's name
#define PKEQUIPUSE_H

#include "pk.h"

// opcode 93 (0x005D, EQUIP_USE): vtable 0xB0C204, constructor 0x8AE8B0, 0x14 bytes
class UseInventoryPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	UseInventoryPacketClass(PacketClass *raw);	// 0x8AE8B0
	UseInventoryPacketClass(int game_id, int inventory, int slot);	// 0x8AE810 (ui_inv.cpp's 0x59FE30 / 0x5A0740: the client's ShipID, the window's InvType and the slot)  // NAME 2 builder [game_id, inventory, slot]: the Print text's fields
	virtual PacketClass *Encode();	// +0x04 0x8AE970  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x867C80 (clientstub.cpp l.44)
	virtual int Get_Data_Size();	// +0x0C 0x8AEA50
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8AEA70  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(127); }	// +0x1C 0x8AE860

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
	char Inventory;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Inventory='
	char Slot;	// +0x11  // NAME 2 gen: the client's Print text 'Slot='
	char Wireframe[0x2];	// +0x12	// NAME 3 agree qwen+sonnet; was UnaryNextLinkToTarget
};

#endif
