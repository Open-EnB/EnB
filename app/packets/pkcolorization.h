// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkcolorization.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x87F2F0-0x87F8F0 (opcode 17).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKCOLORIZATION_H  // NAME 1 [pkcolorization]: provisional, pk + its class's name
#define PKCOLORIZATION_H

#include "pk.h"
#include <vector>
#include "vector3.h"
#include <utility>
// One region of a COLORIZATION packet: 32 bytes, read and written field by field (its vector's
// copy and insert are another object's instances, 0x62A560 / 0x62A0A0)
// Half a region: an int and a Vector3. The client copies a region as two of these (the inline copy in
// 0x87F320 addresses each region from its last dword, as a nested copy constructor does)
struct ColorizationHalfStruct  // NAME 3 agree qwen+sonnet: neutral (D10), half of a region
{
	int Unknown00;	// +0x00
	Vector3 Unknown04;	// +0x04
};

// A region: two halves, a plain struct and not a std::pair of them (avatar.obj emits the half's copy constructor 0x780AC0
// right after 0x780810, which makes the regions; over a pair VC6 emits it behind the file, with the vector's members).
// The vector's insert assigns the halves (0x62A5D0).
struct RegionMaterialDefStruct  // NAME 5 thunk confirmed: 7 of 11 slots; was ColorizationRegionStruct
{
	RegionMaterialDefStruct() {}	// NAME 1 neutral: the struct's name
	RegionMaterialDefStruct(const ColorizationHalfStruct &primary, const ColorizationHalfStruct &secondary) : Primary(primary), Secondary(secondary) {}	// (inline: avatar.cpp 0x780810, scriptedmovie.cpp)  // NAME 2 builder [primary 2, secondary 2]: 0x780810 passes Shirt_Primary_* and Shirt_Secondary_*

	ColorizationHalfStruct Primary;		// +0x00  // NAME 2 builder: 0x780810's
	ColorizationHalfStruct Secondary;	// +0x10  // NAME 2 builder: 0x780810's
};


// opcode 17 (0x0011, COLORIZATION): vtable 0xB0A110, constructor 0x87F510, 0x24 bytes
class ColorizationPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	ColorizationPacketClass(int game_id, const std::vector<RegionMaterialDefStruct> &regions);	// 0x87F320	// NAME 1 neutral: neutral (D10); NAME 2 builder [game_id, regions]
	ColorizationPacketClass(PacketClass *raw);	// 0x87F510
	virtual PacketClass *Encode();	// +0x04 0x87F730  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x735ED0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x87F870
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x87F8A0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x87F480

	int GameID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameID='
	std::vector<RegionMaterialDefStruct> Regions;	// +0x10 (a short count, then the regions)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'NumRegions='
	int Channel;	// +0x20 (VirtualPacketClass::Get_Object_Channel of GameID; not read from the message)  // NAME 3 agree qwen+sonnet: Get_Channel returns it
};

#endif
