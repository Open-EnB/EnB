// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pksetzband.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8A4250-0x8A4760 rebuilt so far (opcode 42, 43); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKSETZBAND_H  // NAME 1 [pksetzband]: provisional, pk + its first named class's name
#define PKSETZBAND_H

#include "pk.h"
#include "vector2.h"

// opcode 42 (0x002A, SET_ZBAND): vtable 0xB0B9B8, constructor 0x8A42F0, 0x14 bytes
class SetZBandPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	SetZBandPacketClass(float min, float max);	// 0x8A4250
	SetZBandPacketClass(PacketClass *raw);	// 0x8A42F0
	virtual PacketClass *Encode();	// +0x04 0x8A4390  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x737520 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A4460
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A4480  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	float Min;	// +0x0C  // NAME 2 gen: the client's Print text 'Min='
	float Max;	// +0x10  // NAME 2 gen: the client's Print text 'Max='
};

// opcode 43 (0x002B, SET_BBOX): vtable 0xB0B9E8, constructor 0x8A4580, 0x1C bytes
class SetBBoxPacketClass : public VirtualPacketClass	// NAME 3 agree qwen+sonnet
{
public:
	SetBBoxPacketClass(const Vector2 &min, const Vector2 &max);	// 0x8A44C0  // NAME 3 agree qwen+sonnet: the stores (no caller left)
	SetBBoxPacketClass(PacketClass *raw);	// 0x8A4580
	virtual PacketClass *Encode();	// +0x04 0x8A4620  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x737590 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A46F0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A4710  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	Vector2 XMin;	// +0x0C  // NAME 2 gen: the client's Print text 'XMin='
	Vector2 XMax;	// +0x14  // NAME 2 gen: the client's Print text 'XMax='
};

#endif
