// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkmsgline.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x89D730-0x89E0F0 (opcodes 36 and 35) and their
**	MessageLinePacketClass with its message lines 32-34.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKMSGLINE_H  // NAME 2 d24 [pkmsgline.h]: pk + the stem of the MessageLinePacketClass family, msg as the window needs, between pkmsgchatstream and pkmsgstring in retail's object order (D289); was pkmessageline
#define PKMSGLINE_H

#include "pk.h"
#include <limits.h>

// the base of PriorityMessageLinePacketClass, QueueMessageLinePacketClass, PushMessageLinePacketClass
// (opcodes 32-34, below): vtable 0xB0B3A4, constructor 0x89D8A0, 0x1C bytes
class MessageLinePacketClass : public VirtualPacketClass  // NAME 2 d24: by convention from its derived classes PriorityMessageLinePacketClass, QueueMessageLinePacketClass, PushMessageLinePacketClass
{
public:
	MessageLinePacketClass(char *string, char *ephemeral_type, __int64 time_ms, int display_priority);	// 0x89D760
	MessageLinePacketClass(PacketClass *raw);	// 0x89D8A0
	virtual ~MessageLinePacketClass();	// +0x00 0x89D870 / 0x89D970
	virtual PacketClass *Encode();	// +0x04 0x89D9C0  // NAME 5 thunk confirmed
	virtual int Get_Data_Size();	// +0x0C 0x89DAB0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89DAF0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print: public, its slot lands as UAE, not as MAE (the 2026-11-25 protected Print was a single-slot chance hit)
	virtual int Get_Priority() { return(0); }	// +0x1C 0x86E680
	virtual int Get_Channel() { return(-2); }	// +0x18 0x86E6A0  // NAME 5 thunk confirmed: the base's slot
	virtual int Get_Type() = 0;	// +0x28  // NAME 2: what the derived classes' return (their opcode)
	protected: virtual const char *Get_Debug_Name() const = 0; public:	// +0x2C  // NAME 5 thunk confirmed; was Get_Name: protected const, the overrides' slots land as MBE
	char *Get_String() { return(String); }	// inline (the handlers 32-34 read it)  // NAME 2: what it returns
	int Get_Time_MS() { return(TimeMS); }	// inline  // NAME 2: what it returns
	char *Get_Ephemeral_Type() { return(Ephemeral_Type); }	// inline  // NAME 3 agree qwen+sonnet: what it returns
	int Get_Display_Priority() { return(Display_Priority); }	// inline  // NAME 3 agree qwen+sonnet: what it returns

	char *String;	// +0x0C (new[]'d)  // NAME 2 gen: the client's Print text 'String='
	char *Ephemeral_Type;	// +0x10 (new[]'d)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Ephemeral_Type='
	int TimeMS;	// +0x14  // NAME 2 gen: the client's Print text 'TimeMS='
	int Display_Priority;	// +0x18  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Display_Priority='
};

// The three message lines: their constructors are inlined over the base's where the packet switch
// builds them, so their inline virtuals and deleting destructors are pk.cpp's (0x86E6C0-0x86E850).
// opcode 32 (0x0020, PRIORITY_MESSAGE): vtable 0xB09760, constructor 0x89D8A0, 0x1C bytes
class PriorityMessageLinePacketClass : public MessageLinePacketClass
{
public:
	PriorityMessageLinePacketClass(PacketClass *raw) : MessageLinePacketClass(raw) {}	// inline (the case stores the vtable)
	virtual bool Process_Packet(void *client);	// +0x08 0x736A20 (cpacket.cpp)
	virtual int Get_Type() { return(0x20); }	// +0x28 0x86E6C0
	protected: virtual const char *Get_Debug_Name() const { return("PriorityMessage"); } public:	// +0x2C 0x86E6E0  // NAME 5 thunk confirmed; was Get_Name
};

// opcode 33 (0x0021, ?): vtable 0xB09724, constructor 0x89D8A0, 0x1C bytes
class QueueMessageLinePacketClass : public MessageLinePacketClass
{
public:
	QueueMessageLinePacketClass(PacketClass *raw) : MessageLinePacketClass(raw) {}	// inline (the case stores the vtable)
	virtual bool Process_Packet(void *client);	// +0x08 0x736AE0 (cpacket.cpp)
	virtual int Get_Type() { return(0x21); }	// +0x28 0x86E750
	protected: virtual const char *Get_Debug_Name() const { return("QueueMessage"); } public:	// +0x2C 0x86E770  // NAME 5 thunk confirmed; was Get_Name
};

// opcode 34 (0x0022, PUSH_MESSAGE): vtable 0xB096E8, constructor 0x89D8A0, 0x1C bytes
class PushMessageLinePacketClass : public MessageLinePacketClass
{
public:
	PushMessageLinePacketClass(PacketClass *raw) : MessageLinePacketClass(raw) {}	// inline (the case stores the vtable)
	virtual bool Process_Packet(void *client);	// +0x08 0x736BA0 (cpacket.cpp)
	virtual int Get_Type() { return(0x22); }	// +0x28 0x86E7E0
	protected: virtual const char *Get_Debug_Name() const { return("PushMessage"); } public:	// +0x2C 0x86E800  // NAME 5 thunk confirmed; was Get_Name
};


// opcode 36 (0x0024, ?): vtable 0xB0B3E0, constructor 0x89DC60, 0xC bytes
class ClearMessageLinePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	ClearMessageLinePacketClass();	// 0x89DBB0
	ClearMessageLinePacketClass(PacketClass *raw);	// 0x89DC60
	virtual ~ClearMessageLinePacketClass();	// NAME 5 thunk confirmed
	virtual PacketClass *Encode();	// +0x04 0x89DCC0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x736D00 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x89DD40
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89DD60  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(0); }	// +0x1C 0x89DBF0
	virtual int Get_Channel() { return(-2); }	// +0x18 0x89DC10  // NAME 5 thunk confirmed: the base's slot
};

// opcode 35 (0x0023, ?): vtable 0xB0B410, constructor 0x89DEB0, 0x10 bytes
class SuperLinePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	SuperLinePacketClass(char *string);	// 0x89DD90 (a copy: nstrdup)
	SuperLinePacketClass(PacketClass *raw);	// 0x89DEB0
	virtual ~SuperLinePacketClass();	// +0x00 0x89DE80 / 0x89DF40
	virtual PacketClass *Encode();	// +0x04 0x89DF80  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x736C60 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x89E050
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x89E080  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(0); }	// +0x1C 0x89DE20
	virtual int Get_Channel() { return(-2); }	// +0x18 0x89DE40  // NAME 5 thunk confirmed: the base's slot
	virtual int Get_Type() { return(35); }	// +0x28 0x89DE60  // NAME 2: what it returns (the opcode Build sends), as MessageLinePacketClass's
	char *Get_String() { return(String); }	// inline (the handler 35 reads it)  // NAME 2: what it returns

	char *String;	// +0x0C (new[]'d, a 0-terminated string)  // NAME 2 gen: the client's Print text 'String='
};

#endif
