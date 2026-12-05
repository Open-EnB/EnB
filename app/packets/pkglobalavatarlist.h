// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkglobalavatarlist.h (the name provisional: see the .cpp)
**
**	The packet class of client 0x8629A0-0x8633D0 (opcode 112).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGLOBALAVATARLIST_H  // NAME 1 [pkglobalavatarlist]: provisional, pk + its first named class's name
#define PKGLOBALAVATARLIST_H

#include "pk.h"
#include "..\shared\unknown_login_data.h"
#include "..\shared\avatar_desc.h"
#include "..\common\unknown_galaxy.h"
#include <list>

// opcode 112 (0x0070, GLOBAL_AVATAR_LIST): vtable 0xB09368, constructor 0x862D90, 0x20 bytes
class GlobalAvatarListPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: Net-7's opcode name GLOBAL_AVATAR_LIST (the Net-7 opcode table), the client's Print text 'Avatar List'
{
public:
	GlobalAvatarListPacketClass(CharacterInfoClass *characters, AvatarDescriptionClass *avatars, const std::list<LoginGalaxyClass> *galaxies);	// 0x8629A0  // NAME 2 builder [characters 1, avatars 1, galaxies 1]: what they hold
	GlobalAvatarListPacketClass(PacketClass *raw);	// 0x862D90
	virtual ~GlobalAvatarListPacketClass();	// +0x00 0x863050 / 0x862C60
	virtual PacketClass *Encode();	// +0x04 0x863170  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x76B520 (tsk_login.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8632A0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x863330  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	CharacterInfoClass *Characters;	// +0x0C (five, new[]'d when not given)  // NAME 3 agree qwen+sonnet: what it points to
	AvatarDescriptionClass *Avatars;	// +0x10 (five, new[]'d when not given)  // NAME 3 agree qwen+sonnet: what it points to
	std::list<LoginGalaxyClass> Galaxies;	// +0x14  // NAME 3 agree qwen+sonnet: copied to the login task's
};

#endif
