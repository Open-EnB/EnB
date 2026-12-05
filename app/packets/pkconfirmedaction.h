// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkconfirmedaction.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x8703C0-0x870E60 (opcodes 190, 191, 192).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKCONFIRMEDACTION_H  // NAME 1 [pkconfirmedaction]: provisional, pk + its classes' common name
#define PKCONFIRMEDACTION_H

#include "pk.h"

// A confirmed action's type (read through an int and stored: a 4-byte enum)
enum ConfirmedActionEnum  // NAME 1: neutral placeholder (D10)
{
	CONFIRMED_ACTION_NONE = 0	// NAME 1: neutral placeholder (D10)
};

// opcode 190 (0x00BE, CONFIRMED_ACTION_OFFER): vtable 0xB0989C, constructor 0x870650, 0x24 bytes
class ConfirmedActionOfferPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	ConfirmedActionOfferPacket(int id, const std::string &message, ConfirmedActionEnum type);	// 0x8703D0
	ConfirmedActionOfferPacket(PacketClass *raw);	// 0x870650
	virtual PacketClass *Encode();	// +0x04 0x870800  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8692A0 (clientstub.cpp l.398)
	virtual int Get_Data_Size();	// +0x0C 0x8708E0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x870900  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int ID;	// +0x0C (network order)  // NAME 2 gen: the client's Print text 'ID='
	std::string Message;	// +0x10  // NAME 2 gen: the client's Print text 'Message='
	ConfirmedActionEnum Type;	// +0x20 (network order)  // NAME 2 gen: the client's Print text 'Type='
};

// opcode 191 (0x00BF, ?): vtable 0xB098CC, constructor 0x8709E0, 0x14 bytes
class ConfirmedActionTimeoutPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	ConfirmedActionTimeoutPacket(ConfirmedActionEnum type, int id);	// 0x870940
	ConfirmedActionTimeoutPacket(PacketClass *raw);	// 0x8709E0
	virtual PacketClass *Encode();	// +0x04 0x870AA0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73DCB0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x870B70
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x870B90  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int ID;	// +0x0C (network order)  // NAME 2 gen: the client's Print text 'ID='
	ConfirmedActionEnum Type;	// +0x10 (network order)  // NAME 2 gen: the client's Print text 'Type='
};

// opcode 192 (0x00C0, CONFIRMED_ACTION_RESPONSE): vtable 0xB098FC, constructor 0x870C50, 0x18 bytes
class ConfirmedActionResponsePacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	ConfirmedActionResponsePacket(int avatar_id, int id, bool response);	// 0x870BD0
	ConfirmedActionResponsePacket(PacketClass *raw);	// 0x870C50
	virtual PacketClass *Encode();	// +0x04 0x870D20  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868E20 (clientstub.cpp l.326)
	virtual int Get_Data_Size();	// +0x0C 0x870E00
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x870E20  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int AvatarID;	// +0x0C (network order)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'AvatarID ='
	int ID;	// +0x10 (network order)  // NAME 2 gen: the client's Print text 'ID='
	bool Response;	// +0x14 (sent as a network-order int, > 0 when read)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Response='
};

#endif
