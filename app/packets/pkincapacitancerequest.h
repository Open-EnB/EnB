// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkincapacitancerequest.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x871F70-0x873770 rebuilt so far (opcode 141, 142, 143, 144, 145); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKINCAPACITANCEREQUEST_H  // NAME 1 [pkincapacitancerequest]: provisional, pk + its first named class's name
#define PKINCAPACITANCEREQUEST_H

#include "pk.h"
#include "..\shared\avatar_desc.h"

// opcode 141 (0x008D, INCAPACITANCE_REQUEST): vtable 0xB099F4, constructor 0x871FE0, 0x10 bytes
class IncapacitanceDetailsRequestPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	IncapacitanceDetailsRequestPacket(int game_id);	// 0x871F70
	IncapacitanceDetailsRequestPacket(PacketClass *raw);	// 0x871FE0
	virtual PacketClass *Encode();	// +0x04 0x872070  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868A30 (clientstub.cpp l.263)
	virtual int Get_Data_Size();	// +0x0C 0x872130
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x872150  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
};

// opcode 142 (0x008E, ?): vtable 0xB09A24, constructor 0x872200, 0x14 bytes
class IncapacitanceDistressBeaconPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	IncapacitanceDistressBeaconPacket(int game_id, bool on);	// 0x872180
	IncapacitanceDistressBeaconPacket(PacketClass *raw);	// 0x872200
	virtual PacketClass *Encode();	// +0x04 0x8722A0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868A60 (clientstub.cpp l.266)
	virtual int Get_Data_Size();	// +0x0C 0x872370
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x872390  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C (network order; -1 by default)  // NAME 2 gen: the client's Print text 'GameID='
	bool On;	// +0x10 (true by default)  // NAME 2 gen: the client's Print text 'On='
};

// opcode 143 (0x008F, ?): vtable 0xB09A54, constructor 0x872450, 0x10 bytes
class Packet_008FClass : public VirtualPacketClass  // NAME 1: neutral (D10): opcode 0x008F
{
public:
	Packet_008FClass(int game_id);	// 0x8723E0
	Packet_008FClass(PacketClass *raw);	// 0x872450
	virtual PacketClass *Encode();	// +0x04 0x8724E0  // NAME 2 d24: override of the NAME 5 virtual Encode
	virtual bool Process_Packet(void *client);	// +0x08 0x868A90 (clientstub.cpp l.269)
	virtual int Get_Data_Size();	// +0x0C 0x8725A0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8725C0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
};

// opcode 144 (0x0090, ?): vtable 0xB09A84, constructor 0x872A80, 0x198 bytes
class IncapacitanceDetailsPacket : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Incapacitance Details' (kept from pk_classes.h)
{
public:
	IncapacitanceDetailsPacket(const std::string &unknown0C, const AvatarDescriptionClass &desc, const std::string &unknown128, const std::string &unknown138, const std::string &unknown148, const std::string &unknown158, const std::string &unknown168, const std::string &unknown178, const std::string &unknown188);	// 0x8725F0	// NAME 3 agree qwen+sonnet
	// the destructor is the implicit one: +0x00 0x872840 / 0x872870
	IncapacitanceDetailsPacket(PacketClass *raw);	// 0x872A80
	virtual PacketClass *Encode();	// +0x04 0x872F70  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x739BB0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x873100
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x873230  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	std::string Unknown0C;	// +0x0C  // NAME 1: neutral (D10)
	AvatarDescriptionClass Desc;	// +0x1C (its Read / Write called directly on the message's buffer)  // NAME 2: what it holds
	std::string Unknown128;	// +0x128  // NAME 1: neutral (D10)
	std::string Unknown138;	// +0x138  // NAME 1: neutral (D10)
	std::string Unknown148;	// +0x148  // NAME 1: neutral (D10)
	std::string Unknown158;	// +0x158  // NAME 1: neutral (D10)
	std::string Unknown168;	// +0x168  // NAME 1: neutral (D10)
	std::string Unknown178;	// +0x178  // NAME 1: neutral (D10)
	std::string Unknown188;	// +0x188  // NAME 1: neutral (D10)
};

// opcode 145 (0x0091, ?): vtable 0xB09AB4, constructor 0x8734E0, 0x1C bytes
class IncapacitanceRescueConfirmationPacket : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	IncapacitanceRescueConfirmationPacket(const std::string &unknown);	// 0x873260  // NAME 1 [unknown]: neutral (D10)
	IncapacitanceRescueConfirmationPacket(PacketClass *raw);	// 0x8734E0
	virtual PacketClass *Encode();	// +0x04 0x873650  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x739CD0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x873720
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x873740  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	std::string Unknown0C;	// +0x0C
};

#endif
