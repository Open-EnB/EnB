// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkgadget.h (the name provisional: see the .cpp)
**
**	The packet class of client 0x887900-0x887EF0 (opcode 103).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGADGET_H  // NAME 1 [pkgadget]: provisional, pk + its class's name
#define PKGADGET_H

#include "pk.h"

// opcode 103 (0x0067, ?): vtable 0xB0A65C, constructor 0x887A20, 0x18 bytes
class GadgetPacketClass : public VirtualPacketClass  // NAME 2 gen: the client's Print text 'Gadget Control'
{
public:
	GadgetPacketClass(int function, char *name);	// 0x887900 (Name not copied, not owned)
	GadgetPacketClass(PacketClass *raw);	// 0x887A20
	virtual ~GadgetPacketClass();	// +0x00 0x8879F0 / 0x887AF0
	virtual PacketClass *Encode();	// +0x04 0x887B30  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x739180 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x887C10
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x887C30  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Priority() { return(0); }	// +0x1C 0x887970
	virtual int Get_Channel() { return(-2); }	// +0x18 0x887990  // NAME 5 thunk confirmed: override
	virtual int Get_Type() { return(103); }	// +0x28 0x8879B0  // NAME 2: what it returns (the opcode Build sends), as SuperLinePacketClass's
	protected: virtual const char *Get_Name() { return("Gadget Control"); }	// +0x2C 0x8879D0  // NAME 2: what it returns (Print's name), as MessageLinePacketClass's

	public: int Function;	// +0x0C (4 bytes as they are)  // NAME 2 gen: the client's Print text 'Function='
	char *Name;	// +0x10 (Size bytes)  // NAME 2 gen: the client's Print text 'Name='
	short Size;	// +0x14 (2 bytes as they are: the name's length with its 0)  // NAME 2 gen: the client's Print text 'Size='
	bool Owned;	// +0x16 (the raw constructor's new[]'d Name; the destructor deletes it then)  // NAME 2: what it means
};

// opcode 104 (0x0068, ?): vtable 0xB0A698, constructor 0x887DB0, 0x1C bytes
class RequestGadgetPacketClass : public GadgetPacketClass  // NAME 5 thunk confirmed; was Packet_0068Class: class-renames.tsv keep: 6 of 6 slots, chance 4.1e-18 (t1d); neutral (D10): opcode 0x0068 (Get_Name 'Request Gadget Control')
{
public:
	RequestGadgetPacketClass(int unknown18, int function, char *name);	// 0x887CC0  // NAME 5 thunk confirmed [unknown18 1, function 2, name 2]
	RequestGadgetPacketClass(PacketClass *raw);	// 0x887DB0  // NAME 5 thunk confirmed [raw 2]
	virtual PacketClass *Encode();	// +0x04 0x887EC0  // NAME 2 d24: override of the NAME 5 virtual Encode
	virtual bool Process_Packet(void *client);	// +0x08 0x868640 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x887EA0
	virtual int Get_Type() { return(104); }	// +0x28 0x887D40  // NAME 2: as GadgetPacketClass's
	protected: virtual const char *Get_Name() { return("Request Gadget Control"); }	// +0x2C 0x887D60  // NAME 5 thunk confirmed: protected lands (MAE bucket 5881), the public form does not; 2 of 9 Get_Name packet slots land protected, 0.03 expected

	int AvatarID;	// +0x18 (4 bytes as they are)	// NAME 3 agree qwen+sonnet; was Unknown18
};

#endif
