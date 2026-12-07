// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkgloballock.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8653F0-0x865D30 (opcodes 227, 228, 229) over their common base
**	(vtable 0xB094F4).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGLOBALLOCK_H  // NAME 1 [pkgloballock]: provisional, pk + its classes' common name
#define PKGLOBALLOCK_H

#include "pk.h"

// the base of GlobalLockRequestPacketClass, GlobalLockResponsePacketClass, GlobalLockReleasePacketClass:
// vtable 0xB094F4, constructors 0x8653F0 / 0x865470 (inlined in the derived ones)
class GlobalLockBasePacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GlobalLockBasePacketClass(__int64 a, int b);	// 0x8653F0
	GlobalLockBasePacketClass(PacketClass *raw);	// 0x865470
	virtual ~GlobalLockBasePacketClass();	// NAME 5 thunk A
	virtual PacketClass *Encode() = 0;	// +0x04 _purecall  // NAME 2 d24: override of the NAME 5 virtual Encode
	virtual bool Process_Packet(void *client) = 0;	// +0x08 _purecall
	virtual int Get_Data_Size();	// +0x0C 0x865570
	virtual int Get_Debug_String(char *buffer, int len) = 0;	// +0x10 _purecall  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual void Unknown_28(PacketClass *raw);	// +0x28 0x865530: Adds the base's members  // NAME 1: neutral (D10)

	__int64 Unknown10;	// +0x10
	int Unknown18;	// +0x18
};

// opcode 227 (0x00E3, ?): vtable 0xB09528, constructor 0x865630, 0x28 bytes
class GlobalLockRequestPacketClass : public GlobalLockBasePacketClass  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GlobalLockRequest'
{
public:
	GlobalLockRequestPacketClass(__int64 a, int b, int x);	// 0x865590	// NAME 3 agree qwen+sonnet
	GlobalLockRequestPacketClass(PacketClass *raw);	// 0x865630
	virtual ~GlobalLockRequestPacketClass();	// NAME 3 agree qwen+sonnet
	virtual PacketClass *Encode();	// +0x04 0x865710  // NAME 5: thunk order probable, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8694E0 (clientstub.cpp l.434)
	virtual int Get_Data_Size();	// +0x0C 0x8657E0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x865800  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Unknown20;	// +0x20
};

// opcode 228 (0x00E4, ?): vtable 0xB0955C, constructor 0x8658D0, 0x28 bytes
class GlobalLockResponsePacketClass : public GlobalLockBasePacketClass  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GlobalLockResponse'
{
public:
	GlobalLockResponsePacketClass(int x, __int64 a, int b);	// 0x865830	// NAME 3 agree qwen+sonnet
	GlobalLockResponsePacketClass(PacketClass *raw);	// 0x8658D0
	virtual ~GlobalLockResponsePacketClass();	// NAME 3 agree qwen+sonnet
	virtual PacketClass *Encode();	// +0x04 0x8659B0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869510 (clientstub.cpp l.437)
	virtual int Get_Data_Size();	// +0x0C 0x865A80
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x865AA0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Unknown20;	// +0x20
};

// opcode 229 (0x00E5, ?): vtable 0xB09590, constructor 0x865B50, 0x20 bytes
class GlobalLockReleasePacketClass : public GlobalLockBasePacketClass  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GlobalLockRelease'
{
public:
	GlobalLockReleasePacketClass(__int64 a);	// 0x865AD0	// NAME 3 agree qwen+sonnet
	GlobalLockReleasePacketClass(PacketClass *raw);	// 0x865B50
	virtual ~GlobalLockReleasePacketClass();	// NAME 3 agree qwen+sonnet
	virtual PacketClass *Encode();	// +0x04 0x865C10  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869540 (clientstub.cpp l.440)
	virtual int Get_Data_Size();	// +0x0C 0x865CE0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x865D00  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
};

#endif
