// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkredirect.h (the name provisional: see the .cpp)
**
**	The packet class of client 0x8A1500-0x8A1630 (opcode 54).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKREDIRECT_H  // NAME 2 d24 [pkredirect.h]: pk + the stem of ClientRedirectPacketClass, between pkrecustomize and pkremove in retail's object order (D289); was pkserverredirect
#define PKREDIRECT_H

#include "pkserverready.h"

// Server_Ready 59's members and Build / Get_Data_Size (0x8A62A0, 0x8A63A0), its own type and Print.
// opcode 54 (0x0036, SERVER_REDIRECT): vtable 0xB0B6B4, constructor 0x8A1590, 0x18 bytes
class ClientRedirectPacketClass : public ServerReadyPacketClass  // NAME 5 thunk confirmed
{
public:
	ClientRedirectPacketClass(long sector, int ip, unsigned short port);	// 0x8A1500  // NAME 5 thunk probable [sector 2, ip 1, port 2]: long sector on order, the base 0x8A6140 takes it as long
	ClientRedirectPacketClass(PacketClass *raw);	// 0x8A1590
	virtual bool Process_Packet(void *client);	// +0x08 0x766FC0 (tsk_game.cpp)
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A15E0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8A15C0
};

#endif
