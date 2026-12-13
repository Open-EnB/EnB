// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkmsgstring.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x89E110-0x89E5B0 (opcode 29).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKMSGSTRING_H  // NAME 2 d24 [pkmsgstring.h]: pk + the stem of MessageStringPacketClass, msg as the window needs, between pkmsgline and pkmsgtime in retail's object order (D289); was pkmessagestring
#define PKMSGSTRING_H

#include "pk.h"

// opcode 29 (0x001D, MESSAGE_STRING): vtable 0xB0B444, constructor 0x89E310, 0x14 bytes
class MessageStringPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	MessageStringPacketClass(unsigned char color, char *text);	// 0x89E120 (String is text's, not copied)
	MessageStringPacketClass(unsigned char color, const std::string &text);	// 0x89E200 (String a copy)
	MessageStringPacketClass(PacketClass *raw);	// 0x89E310
	virtual ~MessageStringPacketClass();	// +0x00 0x89E1D0 / 0x89E3E0
	virtual PacketClass *Encode();	// +0x04 0x89E420  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x736760 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x89E500
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89E520  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(0); }	// +0x1C 0x89E190
	virtual int Get_Channel() { return(-2); }	// +0x18 0x89E1B0  // NAME 5 thunk confirmed: override

	char *String;	// +0x0C (Size bytes, the text and its 0)  // NAME 2 gen: the client's Print text 'String='
	short Size;	// +0x10  // NAME 2 gen: the client's Print text 'Size='
	unsigned char Color;	// +0x12  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Color='
	bool Owned;	// +0x13 (String new[]'d by the packet: the destructor deletes it)  // NAME 2: what it means
};

#endif
