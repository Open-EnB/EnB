// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkincapacitancerequest.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x871F70-0x873770 (opcode 141, 142, 143, 144, 145).
**
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKINCAPACITANCEREQUEST_H  // NAME 1 [pkincapacitancerequest]: provisional, pk + its first named class's name
#define PKINCAPACITANCEREQUEST_H

#include "pk.h"
#include "..\shared\avatar_desc.h"

// opcode 141 (0x008D, INCAPACITANCE_REQUEST): vtable 0xB099F4, constructor 0x871FE0, 0x10 bytes
class IncapacitanceDetailsRequestPacket : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	IncapacitanceDetailsRequestPacket(int game_id);	// 0x871F70
	IncapacitanceDetailsRequestPacket(PacketClass *raw);	// 0x871FE0
	virtual PacketClass *Encode();	// +0x04 0x872070  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x868A30 (clientstub.cpp l.263)
	virtual int Get_Data_Size();	// +0x0C 0x872130
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x872150  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C  // NAME 2 gen: the client's Print text 'GameID='
};

// opcode 142 (0x008E, ?): vtable 0xB09A24, constructor 0x872200, 0x14 bytes
class IncapacitanceDistressBeaconPacket : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	IncapacitanceDistressBeaconPacket(int game_id, bool on);	// 0x872180
	IncapacitanceDistressBeaconPacket(PacketClass *raw);	// 0x872200
	virtual PacketClass *Encode();	// +0x04 0x8722A0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x868A60 (clientstub.cpp l.266)
	virtual int Get_Data_Size();	// +0x0C 0x872370
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x872390  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int GameID;	// +0x0C (network order; -1 by default)  // NAME 2 gen: the client's Print text 'GameID='
	bool On;	// +0x10 (true by default)  // NAME 2 gen: the client's Print text 'On='
};

// opcode 143 (0x008F, ?): vtable 0xB09A54, constructor 0x872450, 0x10 bytes
class IncapacitanceRequestRescuePacket : public VirtualPacketClass  // NAME 5 thunk confirmed; was Packet_008FClass
{
public:
	IncapacitanceRequestRescuePacket(int game_id);  // NAME 2 builder [game_id 2]: 0x8723E0
	IncapacitanceRequestRescuePacket(PacketClass *raw);  // NAME 2 builder [raw 1]: 0x872450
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
	IncapacitanceDetailsPacket(const std::string &unknown0C, const AvatarDescriptionClass &desc, const std::string &unknown128, const std::string &answer1, const std::string &answer2, const std::string &answer3, const std::string &reply1, const std::string &reply2, const std::string &reply3);	// 0x8725F0	// NAME 3 agree qwen+sonnet [unknown0C 1, desc 2, unknown128 1, answer1 2, answer2 2, answer3 2, reply1 2, reply2 2, reply3 2]
	// the destructor is the implicit one: +0x00 0x872840 / 0x872870
	IncapacitanceDetailsPacket(PacketClass *raw);	// 0x872A80
	virtual PacketClass *Encode();	// +0x04 0x872F70  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x739BB0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x873100
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x873230  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	std::string Unknown0C;	// +0x0C  // NAME 1: neutral (D10)
	AvatarDescriptionClass Desc;	// +0x1C (its Read / Write called directly on the message's buffer)  // NAME 2: what it holds
	std::string Unknown128;	// +0x128  // NAME 1: neutral (D10)
	std::string Answer1;	// +0x138  // NAME 2 builder: 0x584690 gives it to Set_Answers; was Unknown138
	std::string Answer2;	// +0x148  // NAME 2 builder: 0x584690 gives it to Set_Answers; was Unknown148
	std::string Answer3;	// +0x158  // NAME 2 builder: 0x584690 gives it to Set_Answers; was Unknown158
	std::string Reply1;	// +0x168  // NAME 2 builder: 0x584690 gives it to Set_Replies; was Unknown168
	std::string Reply2;	// +0x178  // NAME 2 builder: 0x584690 gives it to Set_Replies; was Unknown178
	std::string Reply3;	// +0x188  // NAME 2 builder: 0x584690 gives it to Set_Replies; was Unknown188
};

// opcode 145 (0x0091, ?): vtable 0xB09AB4, constructor 0x8734E0, 0x1C bytes
class IncapacitanceRescueConfirmationPacket : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	IncapacitanceRescueConfirmationPacket(const std::string &unknown);	// 0x873260  // NAME 1 [unknown]: neutral (D10)
	IncapacitanceRescueConfirmationPacket(PacketClass *raw);	// 0x8734E0
	virtual PacketClass *Encode();	// +0x04 0x873650  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x739CD0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x873720
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x873740  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	std::string Unknown0C;	// +0x0C
};

#endif
