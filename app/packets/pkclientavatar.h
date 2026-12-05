// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkclientavatar.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x877370-0x877610 rebuilt so far (opcode 55); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKCLIENTAVATAR_H  // NAME 1 [pkclientavatar]: provisional, pk + its first named class's name
#define PKCLIENTAVATAR_H

#include "pk.h"

// opcode 55 (0x0037, CLIENT_AVATAR): vtable 0xB09D1C, constructor 0x877470, 0x14 bytes
class ClientAvatarPacketClass : public VirtualPacketClass	// NAME 3 agree qwen+sonnet
{
public:
	ClientAvatarPacketClass(int avatar_id);	// 0x877370  // NAME 3 agree qwen+sonnet: the stores (no caller left)
	ClientAvatarPacketClass(PacketClass *raw);	// 0x877470
	virtual PacketClass *Encode();	// +0x04 0x877500  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x733590 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8775C0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8775E0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x877400

	int AvatarID;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'AvatarID='
	int Channel;	// +0x10	// NAME 3 agree qwen+sonnet; was Unknown10
};

#endif
