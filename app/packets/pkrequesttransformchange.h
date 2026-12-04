// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkrequesttransformchange.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8A27B0-0x8A2B40 rebuilt so far (opcode 67); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKREQUESTTRANSFORMCHANGE_H  // NAME 1 [pkrequesttransformchange]: provisional, pk + its first named class's name
#define PKREQUESTTRANSFORMCHANGE_H

#include "pk.h"
#include "vector3.h"
#include "quat.h"

// opcode 67 (0x0043, REQUEST_TRANSFORM_CHANGE): vtable 0xB0B808, constructor 0x8A28C0, 0x3C bytes
class RequestTransformChangePacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name REQUEST_TRANSFORM_CHANGE (the Net-7 opcode table; no structure check)
{
public:
	RequestTransformChangePacketClass(int player_id, int game_id, const Vector3 &position, const Quaternion &orientation, const Vector3 &velocity);	// 0x8A27B0  // NAME 3 agree qwen+sonnet: the stores (no caller left)
	RequestTransformChangePacketClass(PacketClass *raw);	// 0x8A28C0
	virtual PacketClass *Encode();	// +0x04 0x8A2990  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x867EC0 (clientstub.cpp l.80)
	virtual int Get_Data_Size();	// +0x0C 0x8A2A80
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A2AA0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int PlayerID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'PlayerID='
	int GameID;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	Vector3 Position;	// +0x14  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Position='
	Quaternion Orientation;	// +0x20  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Orientation='
	Vector3 Velocity;	// +0x30  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Velocity='
};

#endif
