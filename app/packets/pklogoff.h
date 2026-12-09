// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pklogoff.h (the file name assumed: see pklogoff.cpp)
**
**	The log-off packets (opcodes 3, 185, 186, 187): client 0x89AB30-0x89B340.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKLOGOFF_H  // NAME 2 [pklogoff.h]: the file's name assumed from its classes and its place in the link order
#define PKLOGOFF_H

#include "pk.h"

// opcode 3 (0x0003, LOGOFF): vtable 0xB0B044, constructor 0x89ABE0, 0x10 bytes
class LogoffPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Logoff' and the VirtualPacketClass convention
{
public:
	LogoffPacketClass(int player_id);					// 0x89AB30	// NAME 3 agree qwen+sonnet
	LogoffPacketClass(PacketClass *raw);				// 0x89ABE0
	virtual ~LogoffPacketClass() {}						// +0x00 0x89AB90 (0x89ABC0)
	virtual PacketClass *Encode();					// +0x04 0x89AC70  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);			// +0x08 0x867B00 (clientstub.cpp l.20)
	virtual int Get_Data_Size();						// +0x0C 0x89AD30
	virtual int Get_Debug_String(char *buffer, int len);			// +0x10 0x89AD50  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual bool Is_Final() { return(true); }		// +0x24 0x89AB70  // NAME 5 thunk confirmed; was Close_Channel

	int PlayerID;	// +0x0C  // NAME 2 gen: the client's Print text 'PlayerID=%d'
};

// opcode 185 (0x00B9, LOGOFF_REQUEST): vtable 0xB0B074, constructor 0x89ADF0, 0x10 bytes
class LogoffRequestPacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Logoff Request {' and the VirtualPacketClass convention
{
public:
	LogoffRequestPacketClass(int player_id);			// 0x89AD80	// NAME 3 agree qwen+sonnet
	LogoffRequestPacketClass(PacketClass *raw);		// 0x89ADF0
	virtual PacketClass *Encode();					// +0x04 0x89AE80  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);			// +0x08 0x867B30 (clientstub.cpp l.23)
	virtual int Get_Data_Size();						// +0x0C 0x89AF40
	virtual int Get_Debug_String(char *buffer, int len);			// +0x10 0x89AF60  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int PlayerID;	// +0x0C  // NAME 2 gen: the client's Print text 'PlayerID=%d'
};

// opcode 186 (0x00BA, LOGOFF_CONFIRMATION): vtable 0xB0B0A4, constructor 0x89B020, 0xC bytes
class LogoffConfirmationPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	LogoffConfirmationPacketClass();					// 0x89AF90
	LogoffConfirmationPacketClass(PacketClass *raw);	// 0x89B020
	virtual ~LogoffConfirmationPacketClass() {}			// +0x00 0x89AFD0 (0x89B000)
	virtual PacketClass *Encode();					// +0x04 0x89B060  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);			// +0x08 0x7333B0 (cpacket.cpp)
	virtual int Get_Data_Size();						// +0x0C 0x89B0F0
	virtual int Get_Debug_String(char *buffer, int len);			// +0x10 0x89B110  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
};

// opcode 187 (0x00BB, ?): vtable 0xB0B0D4, constructor 0x89B1D0, 0xC bytes; its Print text is 186's
class LogoffEndConnectionPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed; was Packet_00BBClass
{
public:
	LogoffEndConnectionPacketClass();  // NAME 2 builder: 0x89B140
	LogoffEndConnectionPacketClass(PacketClass *raw);  // NAME 2 builder [raw 1]: 0x89B1D0
	virtual ~LogoffEndConnectionPacketClass() {}  // NAME 2 builder: +0x00 0x89B180 (0x89B1B0)
	virtual PacketClass *Encode();					// +0x04 0x89B210  // NAME 2 d24: override of the NAME 5 virtual Encode
	virtual bool Process_Packet(void *client);			// +0x08 0x867B60 (clientstub.cpp l.26)
	virtual int Get_Data_Size();						// +0x0C 0x89B2A0
	virtual int Get_Debug_String(char *buffer, int len);			// +0x10 0x89B2C0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual bool Is_Final();						// +0x24 0x89B2F0  // NAME 5 thunk confirmed; was Close_Channel
};

#endif
