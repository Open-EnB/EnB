// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Packets\gameedit\pkgeplan.h (the .cpp named by its asserts)
**
**	The packet classes of client 0x860D30-0x861730 (opcode 30025).
**
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGEPLAN_H  // NAME 2 d24 [pkgeplan.h]: the header of the client's gameedit\pkgeplan.cpp
#define PKGEPLAN_H

#include "..\pk.h"

// opcode 30023 (0x7547, ?): vtable 0xB09188, constructor 0x860DA0, 0xC bytes
class GameEditorRequestPlanetUnitTypesPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameEditorRequestPlanetUnitTypes {' and the VirtualPacketClass convention
{
public:
	GameEditorRequestPlanetUnitTypesPacketClass();	// 0x860D30	// NAME 3 agree qwen+sonnet
	GameEditorRequestPlanetUnitTypesPacketClass(PacketClass *raw);	// 0x860DA0
	virtual ~GameEditorRequestPlanetUnitTypesPacketClass();	// NAME 3 agree qwen+sonnet
	virtual PacketClass *Encode();	// +0x04 0x860E00  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8682E0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x860E90
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x860EB0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
};

// 0x7548 (30024, not in the packet switch: sent only): vtable 0xB091B8, constructor 0x860F80, 0x18 bytes
class GameEditorPlanetUnitTypesPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GameEditorPlanetUnitTypesPacketClass(char *data, int size);	// 0x860F00 (Data is the caller's, not copied)
	GameEditorPlanetUnitTypesPacketClass(PacketClass *raw);	// 0x860F80
	virtual ~GameEditorPlanetUnitTypesPacketClass();	// +0x00 0x861060 / 0x860F50
	virtual PacketClass *Encode();	// +0x04 0x8610A0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8611D0
	virtual int Get_Data_Size();	// +0x0C 0x861180
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8611A0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	char *Data;	// +0x0C (Size bytes; printed as a string)  // NAME 2 builder: the client's assert 'Data' and Print text 'Types='
	int Size;	// +0x10  // NAME 2: what it holds
	bool Owned;	// +0x14 (Data new[]'d by the packet: the destructor deletes it)  // NAME 2: what it means, as MessageStringPacketClass's
};

// opcode 30025 (0x7549, ?): vtable 0xB091E8, constructor 0x861260, 0x10 bytes
class GameEditorRequestPlanetUnitDetailsPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GameEditorRequestPlanetUnitDetailsPacketClass(int unit_type);	// 0x8611F0
	GameEditorRequestPlanetUnitDetailsPacketClass(PacketClass *raw);	// 0x861260
	virtual ~GameEditorRequestPlanetUnitDetailsPacketClass();	// 0x8612F0 (pkgeplan.obj emits it after the packet constructor)  // NAME 5 thunk A: the class's name
	virtual PacketClass *Encode();	// +0x04 0x861310  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868310 (clientstub.cpp l.149)
	virtual int Get_Data_Size();	// +0x0C 0x8613D0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8613F0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int UnitType;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'UnitType='
};

// 0x754A (30026, not in the packet switch: sent only): vtable 0xB09218, constructor 0x8614A0, 0x18 bytes
class GameEditorPlanetUnitDetailsPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GameEditorPlanetUnitDetailsPacketClass(char *data, int size);	// 0x861420 (Data is the caller's, not copied)
	GameEditorPlanetUnitDetailsPacketClass(PacketClass *raw);	// 0x8614A0
	virtual ~GameEditorPlanetUnitDetailsPacketClass();	// +0x00 0x861590 / 0x861470
	virtual PacketClass *Encode();	// +0x04 0x8615D0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x861710
	virtual int Get_Data_Size();	// +0x0C 0x8616C0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8616E0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	char *Data;	// +0x0C (Size bytes; printed as a string)  // NAME 2 builder: the client's assert 'Data' and Print text 'Details='
	int Size;	// +0x10  // NAME 2: what it holds
	bool Owned;	// +0x14 (Data new[]'d by the packet: the destructor deletes it)  // NAME 2: what it means, as MessageStringPacketClass's
};

#endif
