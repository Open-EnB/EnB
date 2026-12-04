// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkmanufactureitemcatagorypacket.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x89B340-0x89C610 rebuilt so far (opcode 121, 122, 123, 124, 125, 126, 127, 128): all of them.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKMANUFACTUREITEMCATAGORYPACKET_H  // NAME 1 [pkmanufactureitemcatagorypacket]: provisional, pk + its first named class's name
#define PKMANUFACTUREITEMCATAGORYPACKET_H

#include "pk.h"
#include "..\shared\strconv_lib.h"

#include "..\common\manufacturing_defs.h"	// Value_To_String(UnknownB013ECEnum) 0x845910, the mode's name

// opcode 121 (0x0079, MANUFACTURE_ITEM_CATAGORY): vtable 0xB0B104, constructor 0x89B3C0, 0x14 bytes
class ManufactureItemCatagoryPacketClass : public VirtualPacketClass  // NAME 2: Net-7's opcode name MANUFACTURE_ITEM_CATAGORY (the Net-7 opcode table; no structure check)
{
public:
	ManufactureItemCatagoryPacketClass(int player, int mode);	// 0x89B340
	ManufactureItemCatagoryPacketClass(PacketClass *raw);	// 0x89B3C0
	virtual PacketClass *Encode();	// +0x04 0x89B460  // NAME 2 d24: override of the NAME 5 virtual Encode
	virtual bool Process_Packet(void *client);	// +0x08 0x868670 (clientstub.cpp l.203)
	virtual int Get_Data_Size();	// +0x0C 0x89B530
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89B550  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int player;	// +0x0C (network order)  // NAME 2 gen: the client's Print text 'player='
	int Mode;	// +0x10 (network order; UnknownB013ECEnum, manufacturing_defs.h)  // NAME 2 gen: the client's Print text 'Mode = '
};

// opcode 122 (0x007A, MANUFACTURE_ITEM_CATAGORY): vtable 0xB0B134, constructor 0x89B620, 0x14 bytes
class ManufactureSetItemCategoryPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	ManufactureSetItemCategoryPacketClass(int player, int category);	// 0x89B5A0
	ManufactureSetItemCategoryPacketClass(PacketClass *raw);	// 0x89B620
	virtual PacketClass *Encode();	// +0x04 0x89B6C0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8686A0 (clientstub.cpp l.206)
	virtual int Get_Data_Size();	// +0x0C 0x89B790
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89B7B0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int player;	// +0x0C  // NAME 2 gen: the client's Print text 'player='
	int Category;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Category='
};

// opcode 123 (0x007B, MANUFACTURE_ITEM_ID): vtable 0xB0B164, constructor 0x89B860, 0x14 bytes
class ManufactureSetItemIDPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	ManufactureSetItemIDPacketClass(int player, int item_id);	// 0x89B7E0
	ManufactureSetItemIDPacketClass(PacketClass *raw);	// 0x89B860
	virtual PacketClass *Encode();	// +0x04 0x89B900  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8686D0 (clientstub.cpp l.209)
	virtual int Get_Data_Size();	// +0x0C 0x89B9D0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89B9F0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int player;	// +0x0C  // NAME 2 gen: the client's Print text 'player='
	int ItemID;	// +0x10  // NAME 2 gen: the client's Print text 'ItemID='
};

// opcode 124 (0x007C, REFINERY_ITEM_ID): vtable 0xB0B194, constructor 0x89BAA0, 0x14 bytes
class RefinerySetItemIDPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	RefinerySetItemIDPacketClass(int player, int item_id);	// 0x89BA20
	RefinerySetItemIDPacketClass(PacketClass *raw);	// 0x89BAA0
	virtual PacketClass *Encode();	// +0x04 0x89BB40  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868700 (clientstub.cpp l.212)
	virtual int Get_Data_Size();	// +0x0C 0x89BC10
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89BC30  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int player;	// +0x0C  // NAME 2 gen: the client's Print text 'player='
	int ItemID;	// +0x10  // NAME 2 gen: the client's Print text 'ItemID='
};

// opcode 125 (0x007D, ?): vtable 0xB0B1C4, constructor 0x89BD00, 0x18 bytes
class Packet_007DClass : public VirtualPacketClass  // NAME 1: neutral (D10): opcode 0x007D
{
public:
	Packet_007DClass(int player, int cargo_slot_id, int vault_slot_id);	// 0x89BC60
	Packet_007DClass(PacketClass *raw);	// 0x89BD00
	virtual PacketClass *Encode();	// +0x04 0x89BDC0  // NAME 2 d24: override of the NAME 5 virtual Encode
	virtual bool Process_Packet(void *client);	// +0x08 0x868730 (clientstub.cpp l.215)
	virtual int Get_Data_Size();	// +0x0C 0x89BE90
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89BEB0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int player;	// +0x0C  // NAME 2 gen: the client's Print text 'player='
	int CargoSlotID;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'CargoSlotID='
	int VaultSlotID;	// +0x14  // NAME 2 gen: the client's Print text 'VaultSlotID='
};

// opcode 126 (0x007E, MANUFACTURE_ACTION): vtable 0xB0B1F4, constructor 0x89BF70, 0x14 bytes
class ManufactureActionPacketClass : public VirtualPacketClass  // NAME 2: Net-7's opcode name MANUFACTURE_ACTION (the Net-7 opcode table; no structure check)
{
public:
	ManufactureActionPacketClass(int player, int action_id);	// 0x89BEF0
	ManufactureActionPacketClass(PacketClass *raw);	// 0x89BF70
	virtual PacketClass *Encode();	// +0x04 0x89C010  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868760 (clientstub.cpp l.218)
	virtual int Get_Data_Size();	// +0x0C 0x89C0E0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89C100  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int player;	// +0x0C  // NAME 2 gen: the client's Print text 'player='
	int ActionID;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'ActionID='
};

// opcode 127 (0x007F, MANUFACTURE_SET_MANUFACTURE_ID): vtable 0xB0B224, constructor 0x89C1C0, 0x10 bytes
class ManufactureSetPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	ManufactureSetPacketClass(int manufacture_id);	// 0x89C130
	ManufactureSetPacketClass(PacketClass *raw);	// 0x89C1C0
	virtual PacketClass *Encode();	// +0x04 0x89C250  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x739330 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x89C310
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89C330  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int ManufactureID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'ManufactureID='
};

// opcode 128 (0x0080, MANUFACTURE_TECH_LEVEL_FILTER): vtable 0xB0B254, constructor 0x89C3E0, 0x18 bytes
class ManufactureSetTechLevelFilterPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	ManufactureSetTechLevelFilterPacketClass(int player, bool mode, unsigned int bit_field);	// 0x89C360
	ManufactureSetTechLevelFilterPacketClass(PacketClass *raw);	// 0x89C3E0
	virtual PacketClass *Encode();	// +0x04 0x89C4A0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868790 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x89C580
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89C5A0 (its format has three conversions for two values, as the client's)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Player;	// +0x0C (network order)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'player='
	bool Mode;	// +0x10 (true by default)  // NAME 2 gen: the client's Print text 'Mode = '
	unsigned int BitField;	// +0x14 (network order)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'BitField = '
};

#endif
