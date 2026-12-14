// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkgroupserver.h (the name by convention: see the .cpp)
**
**	The packet classes of client 0x888B60-0x88BD10 (opcodes 173-177).
**
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGROUPSERVER_H  // NAME 2 d24 [pkgroupserver.h]: by convention from its class GroupServer... (4) (thunk order) and its place in retail's object order (between pkgroup and the guild packets)
#define PKGROUPSERVER_H

#include "pk.h"
#include <string>

#include <vector>

// 0x20 bytes: a string with a 2-byte length and two __int64 in network order. GroupServerLogin 173 holds one
// at +0x10, GroupServerUpdate 177 at +0x18, GroupServerCreate 176 two vectors of them; the packets' base
// reads and writes them (0x888E10-0x8891A8)
struct GroupMemberInfo  // NAME 5 thunk A: binary.md 5.11
{
	GroupMemberInfo();	// 0x888B60  // NAME 5 thunk confirmed
	GroupMemberInfo(const std::string &unknown00, __int64 unknown10, __int64 unknown18);	// 0x888C90  // NAME 5 thunk confirmed [unknown00 1, unknown10 1, unknown18 1]
	~GroupMemberInfo();	// 0x889230  // NAME 5 thunk confirmed

	std::string Unknown00;	// +0x00  // NAME 1: neutral (D10)
	__int64 Unknown10;	// +0x10  // NAME 1: neutral (D10)
	__int64 Unknown18;	// +0x18  // NAME 1: neutral (D10)
};

// The group-server packets' base (vtable 0xB0A794: VirtualPacketClass's defaults; its implicit destructor 0x889520 /
// 0x8895B0 out of line here): opcodes 173, 176 and 177. Its helpers read and write the entries (they don't
// use this; 176's constructor calls Read through its packet)
class GroupServerBasePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed; was Unknown_B0A794PacketClass: its 3 destructor slots land, 0.00043 expected by chance over 1.85M class names (run 2026-12-04 PK); neutral (D10): its vtable
{
public:
	protected: int Get_Size(const GroupMemberInfo &entry); public:	// 0x888E10: protected (IAE), both overloads by the thunk order  // NAME 5 thunk probable [entry 2]
	bool Write(const GroupMemberInfo &entry, PacketClass *raw);	// 0x888E40  // NAME 3 agree qwen+sonnet: what it does
	bool Read(GroupMemberInfo &entry, PacketClass *raw);	// 0x888E80  // NAME 2: what it does
	protected: int Get_Size(const std::vector<GroupMemberInfo> &list); public:	// 0x888EC0 (a 1-byte count, then the entries): protected (IAE)
	bool Write(const std::vector<GroupMemberInfo> &list, PacketClass *raw);	// 0x888F10	// NAME 3 agree qwen+sonnet
	bool Read(std::vector<GroupMemberInfo> &list, PacketClass *raw);	// 0x888FB0
};

// opcode 173 (0x00AD, ?): vtable 0xB0A764, constructor 0x8895E0, 0x30 bytes
class GroupServerLoginPacketClass : public GroupServerBasePacketClass  // NAME 5 thunk confirmed; was Packet_00ADClass: class-renames.tsv keep: 6 of 6 slots, chance 2.7e-18 (t1d); its Get_Debug_String slot lands too, run 2026-12-04 PK; neutral (D10): opcode 0x00AD (its Print says 'GroupServerLoginPacketClass')
{
public:
	GroupServerLoginPacketClass(int unknown0c, const std::string &unknown10, __int64 unknown20, __int64 unknown28);	// 0x889280  // NAME 5 thunk confirmed [unknown0c 1, unknown10 1, unknown20 1, unknown28 1]
	GroupServerLoginPacketClass(PacketClass *raw);	// 0x8895E0  // NAME 5 thunk confirmed [raw 2]
	virtual PacketClass *Encode();	// +0x04 0x889740  // NAME 2 d24: override of the NAME 5 virtual Encode
	virtual bool Process_Packet(void *client);	// +0x08 0x868E50 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x889820
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x889840  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Unknown0C;	// +0x0C (network order)
	GroupMemberInfo Unknown10;	// +0x10  // NAME 1 neutral: placeholder, its use not shown
};

// opcode 174 (0x00AE, ?): vtable 0xB0A7C4, constructor 0x889940, 0x28 bytes
class GroupServerRequestPacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	GroupServerRequestPacketClass(int unknown0c, int unknown10, __int64 unknown18, __int64 unknown20);	// 0x889870
	GroupServerRequestPacketClass(PacketClass *raw);	// 0x889940
	virtual PacketClass *Encode();	// +0x04 0x889A10  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x868E80 (clientstub.cpp l.332)
	virtual int Get_Data_Size();	// +0x0C 0x889AF0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x889B10  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Unknown0C;	// +0x0C (in network order)
	int Unknown10;	// +0x10
	__int64 Unknown18;	// +0x18 (in network order)
	__int64 Unknown20;	// +0x20 (in network order)
};

// opcode 175 (0x00AF, ?): vtable 0xB0A7F4, constructor 0x889BE0, 0x14 bytes
class GroupServerResponsePacketClass : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	GroupServerResponsePacketClass(int unknown0_c, int unknown10);	// 0x889B40
	GroupServerResponsePacketClass(PacketClass *raw);	// 0x889BE0
	virtual PacketClass *Encode();	// +0x04 0x889C80  // NAME 5 thunk probable
	virtual bool Process_Packet(void *client);	// +0x08 0x868EB0 (clientstub.cpp l.335)
	virtual int Get_Data_Size();	// +0x0C 0x889D50
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x889D70  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Unknown0C;	// +0x0C
	int Unknown10;	// +0x10
};

// opcode 176 (0x00B0, ?): vtable 0xB0A824, constructor 0x889F30, 0x40 bytes
class GroupServerCreatePacketClass : public GroupServerBasePacketClass  // NAME 5 thunk confirmed
{
public:
	GroupServerCreatePacketClass(__int64 unknown10);	// 0x889DA0
	GroupServerCreatePacketClass(PacketClass *raw);	// 0x889F30
	virtual PacketClass *Encode();	// +0x04 0x88A2F0  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x868EE0 (clientstub.cpp l.338)
	virtual int Get_Data_Size();	// +0x0C 0x88A4B0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88A530  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	void Add_Unknown18(const GroupMemberInfo &entry);	// 0x88A560 (push_back)  // NAME 1 neutral [entry 2]: D10
	void Add_Unknown28(const GroupMemberInfo &entry);	// 0x88A780 (push_back)  // NAME 1 neutral [entry 2]: D10

	__int64 Unknown10;	// +0x10 (network order)
	std::vector<GroupMemberInfo> Unknown18;	// +0x18  // NAME 1 neutral: placeholder, its use not shown
	std::vector<GroupMemberInfo> Unknown28;	// +0x28  // NAME 1 neutral: placeholder, its use not shown
	bool Unknown38;	// +0x38 (true by default; 1 byte as it is)
	int Unknown3C;	// +0x3C (network order)
};

// opcode 177 (0x00B1, ?): vtable 0xB0A854, constructor 0x88ABC0, 0x40 bytes
class GroupServerUpdatePacketClass : public GroupServerBasePacketClass  // NAME 5 thunk confirmed
{
public:
	GroupServerUpdatePacketClass(__int64 unknown10, int unknown38);	// 0x88A9A0
	GroupServerUpdatePacketClass(PacketClass *raw);	// 0x88ABC0
	virtual PacketClass *Encode();	// +0x04 0x88AD40  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x868F10 (clientstub.cpp l.341)
	virtual int Get_Data_Size();	// +0x0C 0x88AE50
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88AE70  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	void Set_Unknown18(const GroupMemberInfo &entry);	// 0x88AEA0 (no caller left in the client)  // NAME 1 neutral [entry 2]: D10

	__int64 Unknown10;	// +0x10 (network order)
	GroupMemberInfo Unknown18;	// +0x18  // NAME 1 neutral: placeholder, its use not shown
	int Unknown38;	// +0x38 (4 bytes as they are)
	int Unknown3C;	// +0x3C (network order)
};

#endif
