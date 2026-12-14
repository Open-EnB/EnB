// Earth & Beyond client (reconstruction): app\packets\pkgroupserver.cpp. Notes at the end of the file.
#include "pkgroupserver.h"
#include <stdio.h>

GroupMemberInfo::GroupMemberInfo() :  // NAME 5 thunk confirmed
	Unknown00(""),
	Unknown10(0),
	Unknown18(0)
{
}

GroupMemberInfo::GroupMemberInfo(const std::string &unknown00, __int64 unknown10, __int64 unknown18) :  // NAME 5 thunk confirmed [unknown00 1, unknown10 1, unknown18 1]
	Unknown00(unknown00),
	Unknown10(unknown10),
	Unknown18(unknown18)
{
}

int GroupServerBasePacketClass::Get_Size(const GroupMemberInfo &entry)  // NAME 2 builder [entry 2]
{
	return(PacketClass::Get_Size(entry.Unknown00) + sizeof(entry.Unknown10) + sizeof(entry.Unknown18));
}

bool GroupServerBasePacketClass::Write(const GroupMemberInfo &entry, PacketClass *raw)  // NAME 2 builder [entry 2, raw 2]
{
	raw->Add_Data(entry.Unknown00);
	raw->Add_Data(entry.Unknown10);
	raw->Add_Data(entry.Unknown18);
	return(true);
}

bool GroupServerBasePacketClass::Read(GroupMemberInfo &entry, PacketClass *raw)  // NAME 2 builder [entry 2, raw 2]
{
	raw->Get_Data(&entry.Unknown00);
	raw->Get_Data(&entry.Unknown10);
	raw->Get_Data(&entry.Unknown18);
	return(true);
}

int GroupServerBasePacketClass::Get_Size(const std::vector<GroupMemberInfo> &list)  // NAME 2 builder [list 2]
{
	int size = sizeof(unsigned char);
	for (std::vector<GroupMemberInfo>::const_iterator it = list.begin(); it != list.end(); it++) {  // NAME 2 builder
		size += Get_Size(*it);
	}
	return(size);
}

bool GroupServerBasePacketClass::Write(const std::vector<GroupMemberInfo> &list, PacketClass *raw)  // NAME 2 builder [list 2, raw 2]
{
	unsigned char count = list.size();
	raw->Add_Data(&count, sizeof(count));
	for (std::vector<GroupMemberInfo>::const_iterator it = list.begin(); it != list.end(); it++) {  // NAME 2 builder
		Write(*it, raw);
	}
	return(true);
}

bool GroupServerBasePacketClass::Read(std::vector<GroupMemberInfo> &list, PacketClass *raw)  // NAME 2 builder [list 2, raw 2]
{
	unsigned char count = 0;
	raw->Get_Data(&count, sizeof(count));
	list.reserve(count);
	for (unsigned char i = 0; i < count; i++) {
		GroupMemberInfo entry;  // NAME 2 builder
		Read(entry, raw);
		list.push_back(entry);
	}
	return(true);
}

GroupMemberInfo::~GroupMemberInfo()  // NAME 5 thunk confirmed
{
}

GroupServerLoginPacketClass::GroupServerLoginPacketClass(int unknown0c, const std::string &unknown10, __int64 unknown20, __int64 unknown28) :  // NAME 5 thunk confirmed [unknown0c 1, unknown10 1, unknown20 1, unknown28 1]
	Unknown0C(unknown0c)
{
	Unknown10.Unknown00 = unknown10;
	Unknown10.Unknown10 = unknown20;
	Unknown10.Unknown18 = unknown28;
}

GroupServerLoginPacketClass::GroupServerLoginPacketClass(PacketClass *raw) :  // NAME 5 thunk confirmed [raw 2]
	Unknown0C(0)
{
	raw->Get_Data(&Unknown0C);
	Read(Unknown10, raw);
}

PacketClass *GroupServerLoginPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(173, Get_Data_Size());
	raw->Add_Data(Unknown0C);
	Write(Unknown10, raw);
	return(raw);
}

int GroupServerLoginPacketClass::Get_Data_Size()  // NAME 5 thunk confirmed
{
	return(Get_Size(Unknown10) + sizeof(Unknown0C));
}

int GroupServerLoginPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "GroupServerLoginPacketClass"));
}

GroupServerRequestPacketClass::GroupServerRequestPacketClass(int unknown0c, int unknown10, __int64 unknown18, __int64 unknown20) :
	Unknown0C(unknown0c),
	Unknown10(unknown10),
	Unknown18(unknown18),
	Unknown20(unknown20)
{
}

GroupServerRequestPacketClass::GroupServerRequestPacketClass(PacketClass *raw) :
	Unknown0C(0),
	Unknown10(0),
	Unknown18(0),
	Unknown20(0)
{
	raw->Get_Data(&Unknown0C);
	raw->Get_Data(&Unknown10, sizeof(Unknown10));
	raw->Get_Data(&Unknown18);
	raw->Get_Data(&Unknown20);
}

PacketClass *GroupServerRequestPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(174, Get_Data_Size());
	raw->Add_Data(Unknown0C);
	raw->Add_Data(&Unknown10, sizeof(Unknown10));
	raw->Add_Data(Unknown18);
	raw->Add_Data(Unknown20);
	return(raw);
}

int GroupServerRequestPacketClass::Get_Data_Size()
{
	return(sizeof(Unknown0C) + sizeof(Unknown10) + sizeof(Unknown18) + sizeof(Unknown20));
}

int GroupServerRequestPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "GroupServerRequestPacketClass"));
}

GroupServerResponsePacketClass::GroupServerResponsePacketClass(int unknown0_c, int unknown10) : Unknown0C(unknown0_c), Unknown10(unknown10)
{
}

GroupServerResponsePacketClass::GroupServerResponsePacketClass(PacketClass *raw) : Unknown0C(0), Unknown10(0)
{
	raw->Get_Data(&Unknown0C);
	raw->Get_Data(&Unknown10, sizeof(Unknown10));
}

PacketClass *GroupServerResponsePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(175, Get_Data_Size());
	raw->Add_Data(Unknown0C);
	raw->Add_Data(&Unknown10, sizeof(Unknown10));
	return(raw);
}

int GroupServerResponsePacketClass::Get_Data_Size()
{
	return(sizeof(Unknown0C) + sizeof(Unknown10));
}

int GroupServerResponsePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "GroupServerResponsePacketClass"));
}

GroupServerCreatePacketClass::GroupServerCreatePacketClass(__int64 unknown10) :
	Unknown10(unknown10),
	Unknown38(true),
	Unknown3C(0)
{
}

GroupServerCreatePacketClass::GroupServerCreatePacketClass(PacketClass *raw) :
	Unknown10(0),
	Unknown38(true),
	Unknown3C(0)
{
	raw->Get_Data(&Unknown10);
	Read(Unknown18, raw);
	Read(Unknown28, raw);
	raw->Get_Data(&Unknown38, sizeof(Unknown38));
	raw->Get_Data(&Unknown3C);
}

PacketClass *GroupServerCreatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(176, Get_Data_Size());
	raw->Add_Data(Unknown10);
	Write(Unknown18, raw);
	Write(Unknown28, raw);
	raw->Add_Data(&Unknown38, sizeof(Unknown38));
	raw->Add_Data(Unknown3C);
	return(raw);
}

int GroupServerCreatePacketClass::Get_Data_Size()
{
	return(Get_Size(Unknown18) + Get_Size(Unknown28) + sizeof(Unknown10) + sizeof(Unknown38) + sizeof(Unknown3C));
}

int GroupServerCreatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "GroupServerCreatePacketClass"));
}

void GroupServerCreatePacketClass::Add_Unknown18(const GroupMemberInfo &entry)  // NAME 2 builder [entry 2]
{
	Unknown18.push_back(entry);
}

void GroupServerCreatePacketClass::Add_Unknown28(const GroupMemberInfo &entry)  // NAME 2 builder [entry 2]
{
	Unknown28.push_back(entry);
}

GroupServerUpdatePacketClass::GroupServerUpdatePacketClass(__int64 unknown10, int unknown38) :
	Unknown10(unknown10),
	Unknown38(unknown38),
	Unknown3C(0)
{
}

GroupServerUpdatePacketClass::GroupServerUpdatePacketClass(PacketClass *raw) :
	Unknown10(0),
	Unknown38(0),
	Unknown3C(0)
{
	raw->Get_Data(&Unknown10);
	raw->Get_Data(&Unknown38, sizeof(Unknown38));
	Read(Unknown18, raw);
	raw->Get_Data(&Unknown3C);
}

PacketClass *GroupServerUpdatePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(177, Get_Data_Size());
	raw->Add_Data(Unknown10);
	raw->Add_Data(&Unknown38, sizeof(Unknown38));
	Write(Unknown18, raw);
	raw->Add_Data(Unknown3C);
	return(raw);
}

int GroupServerUpdatePacketClass::Get_Data_Size()
{
	return(Get_Size(Unknown18) + sizeof(Unknown10) + sizeof(Unknown38) + sizeof(Unknown3C));
}

int GroupServerUpdatePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "GroupServerUpdatePacketClass"));
}

void GroupServerUpdatePacketClass::Set_Unknown18(const GroupMemberInfo &entry)  // NAME 2 builder [entry 2]
{
	Unknown18 = entry;
}


/*
**	Reconstruction notes (pkgroupserver.cpp)
**
**	* Client 0x888B60-0x88BD10 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is by convention from its class GroupServer... (4) (thunk order) and its place in retail's object order (between pkgroup and the guild packets), NAME 3; no assert names it.
**	* Opcode 174 (its Print: GroupServerRequestPacketClass) written by hand (builder P3, 2026-10-26),
**	  5 of 5 exact in appfile.py match: an int and two __int64 in network order around a raw int.
**	* Opcode 173 (Print 'GroupServerLoginPacketClass') written by hand (builder P5, 2026-10-27) over an empty
**	  base (vtable 0xB0A794) that 176 / 177's objects share; its constructors and Build exact once its string
**	  and two __int64 became the entry below (builder P6).
**	* Builder P6 (2026-10-27): the object opens with a 0x20-byte entry (a string, two __int64) and the base's
**	  helpers that read and write one entry or a vector of them (0x888B60-0x889230: they ignore this, and
**	  the packets inline them; 176's constructor calls Read for its second vector). 173 holds one entry at
**	  +0x10, 177 (Print 'GroupServerUpdatePacketClass') one at +0x18 (the client stores the entry's members
**	  through a pointer to it), 176 (Print 'GroupServerCreatePacketClass') two vectors of them.
*/
