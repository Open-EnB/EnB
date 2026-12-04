// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkrecustomize.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x89FB50-0x8A14D0 (opcodes 129-133).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKRECUSTOMIZE_H  // NAME 1 [pkrecustomize]: provisional, pk + what its classes share
#define PKRECUSTOMIZE_H

#include "pk.h"
#include "..\shared\avatar_desc.h"
#include "..\shared\shipcust_desc.h"
#include "..\common\recustomization_cost.h"	// the costs RECUSTOMIZE_AVATAR_START / _SHIP_START carry

// opcode 129 (0x0081, RECUSTOMIZE_SHIP_START): vtable 0xB0B5C4, constructor 0x89FB50, 0x1B4 bytes
class RecustomizeShipStartPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name RECUSTOMIZE_SHIP_START (the Net-7 opcode table), the client's Print text 'Recustomize Ship Start'
{
public:
	RecustomizeShipStartPacketClass(PacketClass *raw);	// 0x89FB50	// NAME 3 agree qwen+sonnet
	RecustomizeShipStartPacketClass(int unknown1A0, const ShipCustomizationDesc &desc, const ShipRecustomizationCostClass &cost, int unknown1A4, int unknown1A8, int unknown1AC, int unknown1B0);	// 0x89FD80	// NAME 1 neutral [unknown1A0 1, desc 2, cost 2, unknown1A4 1, unknown1A8 1, unknown1AC 1, unknown1B0 1]
	// the destructor is the implicit one: +0x00 0x89FD30 / 0x89FD60
	virtual PacketClass *Encode();	// +0x04 0x8A0040  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73F4B0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A0160
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A01A0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	ShipCustomizationDesc Desc;	// +0x0C  // NAME 2: what it holds
	ShipRecustomizationCostClass Cost;	// +0x16C  // NAME 2: what it holds (its class's file)
	int Unknown1A0;	// +0x1A0  // NAME 1: neutral (D10)
	int Unknown1A4;	// +0x1A4  // NAME 1: neutral (D10)
	int Unknown1A8;	// +0x1A8  // NAME 1: neutral (D10)
	int Unknown1AC;	// +0x1AC  // NAME 1: neutral (D10)
	int Unknown1B0;	// +0x1B0  // NAME 1: neutral (D10)
};

// opcode 130 (0x0082, RECUSTOMIZE_SHIP_DONE): vtable 0xB0B5F4, constructor 0x8A01D0, 0x170 bytes
class RecustomizeShipDonePacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name RECUSTOMIZE_SHIP_DONE (the Net-7 opcode table), the client's Print text 'Recustomize Ship Done'
{
public:
	RecustomizeShipDonePacketClass(PacketClass *raw);	// 0x8A01D0	// NAME 3 agree qwen+sonnet
	RecustomizeShipDonePacketClass(int unknown16C, const ShipCustomizationDesc &desc);	// 0x8A0380	// NAME 1 neutral [unknown16C 1, desc 2]
	// the destructor is the implicit one: +0x00 0x8A0350 / 0x61F720 (the linker folded its body with another; a declared one stores the class's own vtable first, the client's doesn't)
	virtual PacketClass *Encode();	// +0x04 0x8A05F0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869630 (clientstub.cpp l.455)
	virtual int Get_Data_Size();	// +0x0C 0x8A06C0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A06E0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	ShipCustomizationDesc Desc;	// +0x0C  // NAME 2: what it holds
	int Unknown16C;	// +0x16C  // NAME 1: neutral (D10)
};

// opcode 131 (0x0083, RECUSTOMIZE_AVATAR_START): vtable 0xB0B624, constructor 0x8A0710, 0x4C bytes
class RecustomizeAvatarStartPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name RECUSTOMIZE_AVATAR_START (the Net-7 opcode table), the client's Print text 'Recustomize Avatar Start'
{
public:
	RecustomizeAvatarStartPacketClass(PacketClass *raw);	// 0x8A0710	// NAME 3 agree qwen+sonnet
	RecustomizeAvatarStartPacketClass(int unknown48, const RecustomizationCostClass &cost);	// 0x8A0820
	virtual ~RecustomizeAvatarStartPacketClass();	// +0x00 0x8A07D0 / 0x8A0800
	virtual PacketClass *Encode();	// +0x04 0x8A08C0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73F570 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A0990
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A09B0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	RecustomizationCostClass Cost;	// +0x0C  // NAME 2: what it holds (its class's file)
	int Unknown48;	// +0x48  // NAME 1: neutral (D10)
};

// opcode 132 (0x0084, RECUSTOMIZE_AVATAR_DONE): vtable 0xB0B654, constructor 0x8A09E0, 0x11C bytes
class RecustomizeAvatarDonePacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name RECUSTOMIZE_AVATAR_DONE (the Net-7 opcode table), the client's Print text 'Recustomize Avatar Done'
{
public:
	RecustomizeAvatarDonePacketClass(PacketClass *raw);	// 0x8A09E0	// NAME 3 agree qwen+sonnet
	RecustomizeAvatarDonePacketClass(int unknown118, const AvatarDescriptionClass &desc);	// 0x8A0AE0
	// the destructor is the implicit one: +0x00 0x8A0AB0 / 0x54EDD0 (the linker folded its body with another) (a declared one stores the class's own vtable first; the client's doesn't)
	virtual PacketClass *Encode();	// +0x04 0x8A0E00  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869660 (clientstub.cpp l.458)
	virtual int Get_Data_Size();	// +0x0C 0x8A0ED0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A0EF0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	AvatarDescriptionClass Desc;	// +0x0C  // NAME 2: what it holds
	int Unknown118;	// +0x118  // NAME 1: neutral (D10)
};

// opcode 133 (0x0085, RECUSTOMIZE_AVATAR_UPDATE): vtable 0xB0B684, constructor 0x8A0F20, 0x11C bytes
class RecustomizeAvatarUpdatePacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name RECUSTOMIZE_AVATAR_UPDATE (the Net-7 opcode table), the client's Print text 'Recustomize Avatar Update'
{
public:
	RecustomizeAvatarUpdatePacketClass(PacketClass *raw);	// 0x8A0F20	// NAME 3 agree qwen+sonnet
	RecustomizeAvatarUpdatePacketClass(int unknown118, const AvatarDescriptionClass &desc);	// 0x8A1090
	// the destructor is the implicit one: +0x00 0x8A0FF0 / 0x8A1020 (a declared one stores the class's own vtable first; the client's doesn't)
	virtual PacketClass *Encode();	// +0x04 0x8A13B0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73F5F0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A1480
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A14A0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	AvatarDescriptionClass Desc;	// +0x0C  // NAME 2: what it holds
	int Unknown118;	// +0x118  // NAME 1: neutral (D10)
};

#endif
