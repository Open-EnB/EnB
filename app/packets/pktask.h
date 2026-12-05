// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pktask.h (the .cpp named by an assert)
**
**	The packet classes of client 0x8A8610-0x8AAA80 rebuilt so far (opcode 5000, 5001, 5002, 5003, 5004, 5005, 5006, 5009, 5010, 5011); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKTASK_H
#define PKTASK_H

#include "pk.h"
#include <list>

// The data of opcode 5000 (Print 'Task Hello'): 0x210 bytes, sent as they are
struct Unknown1388Struct  // NAME 1: neutral (D10): opcode 0x1388's data
{
	Unknown1388Struct();	// 0x8A8610
	Unknown1388Struct(int unknown00, int unknown04, short unknown08, const char *unknown0a, const char *unknown10a, int unknown20c);	// 0x8A8640
	Unknown1388Struct(const Unknown1388Struct &that);	// 0x8A86D0
	Unknown1388Struct &operator=(const Unknown1388Struct &that);	// 0x8A8750

	int Unknown00;	// +0x00
	int Unknown04;	// +0x04
	short Unknown08;	// +0x08
	char Unknown0A[0x100];	// +0x0A (strncpy'd)
	char Unknown10A[0x100];	// +0x10A (strncpy'd)
	int Unknown20C;	// +0x20C
};

// The data of opcode 5001 (Print 'Sector Hello') and of 5010's list entries: 0x218 bytes, sent as they are
struct Unknown1389Struct : public Unknown1388Struct  // NAME 1: neutral (D10): opcode 0x1389's data
{
	Unknown1389Struct();	// 0x8A87D0
	Unknown1389Struct(int unknown00, int unknown04, short unknown08, const char *unknown0a, const char *unknown10a, int unknown210, int unknown214);	// 0x8A8810 (unknown214 also goes to Unknown20C)
	Unknown1389Struct(const Unknown1389Struct &that);	// 0x8A88B0
	Unknown1389Struct &operator=(const Unknown1389Struct &that);	// 0x8A8970

	int Unknown210;	// +0x210
	int Unknown214;	// +0x214
};

// opcode 5000 (0x1388, ?): vtable 0xB0BD80, constructor 0x8A8B20, 0x21C bytes
class TaskHelloPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	TaskHelloPacketClass(const Unknown1388Struct &data);	// 0x8A8A10
	TaskHelloPacketClass(PacketClass *raw);	// 0x8A8B20
	virtual PacketClass *Encode();	// +0x04 0x8A8BC0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868400 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A8CB0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A8CD0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8A8C90  // NAME 2: as TaskStartPacketClass's

	Unknown1388Struct Data;	// +0x0C  // NAME 2: what it holds
};

// opcode 5001 (0x1389, ?): vtable 0xB0BDB4, constructor 0x8A8E30, 0x224 bytes
class SectorHelloPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	SectorHelloPacketClass(const Unknown1389Struct &data);	// 0x8A8D00
	SectorHelloPacketClass(PacketClass *raw);	// 0x8A8E30
	virtual PacketClass *Encode();	// +0x04 0x8A8EF0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868430 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A8FE0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A9000  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8A8FC0  // NAME 2: as TaskStartPacketClass's

	Unknown1389Struct Data;	// +0x0C  // NAME 2: what it holds
};

// opcode 5002 (0x138A, ?): vtable 0xB0BDE8, constructor 0x8A90D0, 0x14 bytes
class TaskStartPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	TaskStartPacketClass(int type, int num);	// 0x8A9030
	TaskStartPacketClass(PacketClass *raw);	// 0x8A90D0
	virtual PacketClass *Encode();	// +0x04 0x8A9170  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868460 (clientstub.cpp l.170)
	virtual int Get_Data_Size();	// +0x0C 0x8A9260
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A9280  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8A9240  // NAME 2: what it returns (the opcode Build sends), as MessageLinePacketClass's

	int Type;	// +0x0C  // NAME 2 gen: the client's Print text 'Type='
	int Num;	// +0x10  // NAME 2 gen: the client's Print text 'Num='
};

// opcode 5003 (0x138B, ?): vtable 0xB0BE1C, constructor 0x8A9360, 0x14 bytes
class TaskStopPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	TaskStopPacketClass(int type, int num);	// 0x8A92C0
	TaskStopPacketClass(PacketClass *raw);	// 0x8A9360
	virtual PacketClass *Encode();	// +0x04 0x8A9400  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868490 (clientstub.cpp l.173)
	virtual int Get_Data_Size();	// +0x0C 0x8A94F0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A9510  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8A94D0  // NAME 2: what it returns (the opcode Build sends), as MessageLinePacketClass's

	int Type;	// +0x0C  // NAME 2 gen: the client's Print text 'Type='
	int Num;	// +0x10  // NAME 2 gen: the client's Print text 'Num='
};

// opcode 5004 (0x138C, ?): vtable 0xB0BE50, constructor 0x8A95F0, 0x18 bytes
class TaskRequestPacketClass : public TaskStartPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	TaskRequestPacketClass(int type, int num);	// 0x8A9550 (TaskStartPacketClass's inlined)
	TaskRequestPacketClass(PacketClass *raw);	// 0x8A95F0 (TaskStartPacketClass's inlined)
	virtual bool Process_Packet(void *client);	// +0x08 0x8684C0 (clientstub.cpp)
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A96D0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8A96B0  // NAME 2: as TaskStartPacketClass's

	int Unknown14;	// +0x14 (zeroed; not sent)
};

// opcode 5005 (0x138D, ?): vtable 0xB0BE84, constructor 0x8A9800, 0x1C bytes
class TaskPingPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	TaskPingPacketClass(unsigned long ip, unsigned short port, char *string);	// 0x8A9710  // NAME 5: thunk order confirmed, binary.md 5.11
	TaskPingPacketClass(PacketClass *raw);	// 0x8A9800
	virtual ~TaskPingPacketClass();	// +0x00 0x8A97D0 / 0x8A98D0
	virtual PacketClass *Encode();	// +0x04 0x8A9910  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8684F0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8A9A20
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A9A40  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8A9A00  // NAME 2: as TaskStartPacketClass's

	int Ip;	// +0x0C (4 bytes as they are)  // NAME 2 gen: the client's Print text 'Ip='
	unsigned short Port;	// +0x10 (2 bytes as they are)  // NAME 2 gen: the client's Print text 'Port='
	char *String;	// +0x14 (Size bytes: nstrdup'd or new[]'d)  // NAME 3 agree qwen+sonnet: what it holds
	short Size;	// +0x18 (2 bytes as they are: the string's length with its 0)  // NAME 2: what it holds
};

// opcode 5006 (0x138E, ?): vtable 0xB0BEB8, constructor 0x8A9BB0, 0x1C bytes
class TaskPongPacketClass : public TaskPingPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	TaskPongPacketClass(unsigned long ip, unsigned short port);	// 0x8A9A80 (TaskPingPacketClass's with "" inlined)  // NAME 5: thunk order probable, binary.md 5.11
	TaskPongPacketClass(PacketClass *raw);	// 0x8A9BB0 (TaskPingPacketClass's inlined)
	virtual bool Process_Packet(void *client);	// +0x08 0x868520 (clientstub.cpp)
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8A9CB0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8A9C90  // NAME 2: as TaskStartPacketClass's
};

// opcode 5009 (0x1391, ?): vtable 0xB0BEEC, constructor 0x8A9E80, 0x40 bytes
class PlayerStatusPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	PlayerStatusPacketClass(char *name, __int64 character_object_id, char *account, __int64 account_id, int ip, unsigned short port, int sector, int status, __int64 unknown38);	// 0x8A9CF0
	PlayerStatusPacketClass(PacketClass *raw);	// 0x8A9E80
	virtual ~PlayerStatusPacketClass();	// +0x00 0x8A9E50 / 0x8A9F90
	virtual PacketClass *Encode();	// +0x04 0x8AA050  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868550 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8AA1B0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8AA1F0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8AA190  // NAME 2: as TaskStartPacketClass's

	char *Name;	// +0x0C (nstrdup'd; sent as a string)  // NAME 2 gen: the client's Print text 'Name=' and assert 'name && account'
	__int64 CharacterObjectID;	// +0x10 (8 bytes as they are)  // NAME 2 gen: the client's Print text 'CharacterObjectID='
	char *Account;	// +0x18 (nstrdup'd; sent as a string)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Account='
	__int64 AccountID;	// +0x20  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'AccountID='
	int Ip;	// +0x28 (4 bytes as they are)  // NAME 2 gen: the client's Print text 'Ip='
	unsigned short Port;	// +0x2C (2 bytes as they are)  // NAME 2 gen: the client's Print text 'Port='
	int Sector;	// +0x30 (network order)  // NAME 2 gen: the client's Print text 'Sector='
	int Status;	// +0x34 (4 bytes as they are)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Status='
	__int64 Unknown38;	// +0x38 (8 bytes as they are; not printed)
};

// opcode 5010 (0x1392, ?): vtable 0xB0BF20, constructor 0x8AA490, 0x18 bytes
class SectorListPacketClass : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	SectorListPacketClass(const std::list<Unknown1389Struct> &list);	// 0x8AA280
	SectorListPacketClass(PacketClass *raw);	// 0x8AA490
	virtual PacketClass *Encode();	// +0x04 0x8AA670  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868580 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8AA780
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8AA7B0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8AA760  // NAME 2: as TaskStartPacketClass's

	std::list<Unknown1389Struct> List;	// +0x0C (a 4-byte count, then the entries as they are)  // NAME 2: what it holds
};

// opcode 5011 (0x1393, ?): vtable 0xB0BF54, constructor 0x8AA870, 0xC bytes
class RequestSectorListPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	RequestSectorListPacket();	// 0x8AA7E0
	RequestSectorListPacket(PacketClass *raw);	// 0x8AA870
	virtual PacketClass *Encode();	// +0x04 0x8AA8B0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8685B0 (clientstub.cpp l.191)
	virtual int Get_Data_Size();	// +0x0C 0x8AA970
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8AA990  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Type();	// +0x28 0x8AA950  // NAME 2: what it returns (the opcode Build sends), as MessageLinePacketClass's

};

#endif
