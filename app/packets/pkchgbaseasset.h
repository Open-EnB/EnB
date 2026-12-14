// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkchgbaseasset.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x87E420-0x87E7A0 (opcode 38).
**
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKCHGBASEASSET_H  // NAME 2 d24 [pkchgbaseasset.h]: pk + the stem of ChangeBaseAssetPacketClass, chg as the window needs, between pkchatstream and pkclickindicator in retail's object order (D289); was pkchangebaseasset
#define PKCHGBASEASSET_H

#include "pk.h"
#include "vector3.h"

// opcode 38 (0x0026, CHANGE_BASE_ASSET): vtable 0xB0A050, constructor 0x87E560, 0x28 bytes
class ChangeBaseAssetPacketClass : public VirtualPacketClass	// NAME 3 agree qwen+sonnet
{
public:
	ChangeBaseAssetPacketClass(int game_id, int base_asset, float scale, const Vector3 &hsv_shift);	// 0x87E420  // NAME 3 agree qwen+sonnet: the stores (no caller left)
	ChangeBaseAssetPacketClass(PacketClass *raw);	// 0x87E560
	virtual PacketClass *Encode();	// +0x04 0x87E620  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x737400 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x87E710
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x87E730  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Unknown24); }	// +0x18 0x87E4F0

	int GameID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	int BaseAsset;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'BaseAsset='
	float Scale;	// +0x14  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Scale='
	Vector3 HSVShift;	// +0x18  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'HSVShift='
	int Unknown24;	// +0x24
};

#endif
