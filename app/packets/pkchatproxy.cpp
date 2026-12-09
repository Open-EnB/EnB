// Earth & Beyond client (reconstruction): app\packets\pkchatproxy.cpp. Notes at the end of the file.
#include "pkchatproxy.h"
#include <stdio.h>
#include <algorithm>

ChatProxyLoginPacketClass::ChatProxyLoginPacketClass() :
	Unknown0C(0),
	Unknown10(""),
	Unknown20(""),
	Unknown30(0),
	Unknown34(0),
	Unknown38(0),
	Unknown40(0)
{
}

static void Read_Strings(std::vector<std::string> &list, PacketClass *raw)	// device (D302): inline-helper, holds 0x87AE80 0x603BB0 0x87DD20 0x87DE60 0x87DE90 (written out at both sites: the constructor residue 161, four library copies lost; DV5)	// NAME 2 builder [list 2, raw 2]: what it does
{
	unsigned int count = 0;
	raw->Get_Data(&count, sizeof(count));
	list.reserve(count);
	for (unsigned int i = 0; i < count; i++) {
		std::string string;
		raw->Get_Data(&string);
		list.push_back(string);
	}
}

ChatProxyLoginPacketClass::ChatProxyLoginPacketClass(PacketClass *raw) :
	Unknown0C(0),
	Unknown10(""),
	Unknown20(""),
	Unknown30(0),
	Unknown34(0),
	Unknown38(0),
	Unknown40(0)
{
	raw->Get_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Get_Data(&Unknown10);
	raw->Get_Data(&Unknown20);
	raw->Get_Data(&Unknown30);
	raw->Get_Data(&Unknown34, sizeof(Unknown34));
	raw->Get_Data(&Unknown38);
	raw->Get_Data(&Unknown40);
	Read_Strings(Unknown48, raw);
	Read_Strings(Unknown58, raw);
}

ChatProxyLoginPacketClass::~ChatProxyLoginPacketClass()
{
}

static void Write_Strings(std::vector<std::string> &list, PacketClass *raw)
{
	int count = list.size();
	raw->Add_Data(&count, sizeof(count));
	for (std::vector<std::string>::iterator it = list.begin(); it != list.end(); it++) {
		raw->Add_Data(*it);
	}
}

PacketClass *ChatProxyLoginPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(168, Get_Data_Size());
	raw->Add_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Add_Data(Unknown10);
	raw->Add_Data(Unknown20);
	raw->Add_Data(Unknown30);
	raw->Add_Data(&Unknown34, sizeof(Unknown34));
	raw->Add_Data(Unknown38);
	raw->Add_Data(Unknown40);
	Write_Strings(Unknown48, raw);
	Write_Strings(Unknown58, raw);
	return(raw);
}

static int Get_Size_Strings(std::vector<std::string> &list)
{
	int size = sizeof(int);
	for (std::vector<std::string>::iterator it = list.begin(); it != list.end(); it++) {
		size += PacketClass::Get_Size(*it);
	}
	return(size);
}

int ChatProxyLoginPacketClass::Get_Data_Size()
{
	int size = PacketClass::Get_Size(Unknown10) + sizeof(Unknown0C);
	size += PacketClass::Get_Size(Unknown20) + sizeof(Unknown30) + sizeof(Unknown34) + sizeof(Unknown38) + sizeof(Unknown40);
	size += Get_Size_Strings(Unknown48);
	return(Get_Size_Strings(Unknown58) + size);
}

int ChatProxyLoginPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "ChatProxyLoginPacketClass"));
}

ChatProxyRequestPacketClass::ChatProxyRequestPacketClass() :
	Unknown0C(0),
	Unknown10(-1),
	Data(0),
	Size(0),
	Owned(false)
{
}

ChatProxyRequestPacketClass::ChatProxyRequestPacketClass(PacketClass *raw) :
	Unknown0C(0),
	Unknown10(-1),
	Data(0),
	Size(0),
	Owned(false)
{
	raw->Get_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Get_Data(&Unknown10, sizeof(Unknown10));
	raw->Get_Data(&Unknown14);
	raw->Get_Data(&Unknown24);
	raw->Get_Data(&Unknown34);
	raw->Get_Data(&Unknown44);
	raw->Get_Data(&Unknown54);
	unsigned int count = 0;
	raw->Get_Data(&count, sizeof(count));
	Unknown64.reserve(count);
	for (unsigned int i = 0; i < count; i++) {
		std::string string;
		raw->Get_Data(&string);
		Unknown64.push_back(string);
	}
	raw->Get_Data(&Size, sizeof(Size));
	if (Size != 0) {
		Owned = true;
		Data = new char[Size];
		raw->Get_Data(Data, Size);
	}
}

ChatProxyRequestPacketClass::~ChatProxyRequestPacketClass()
{
	if (Owned && Data != 0) {
		delete [] Data;
		Data = 0;
	}
}

PacketClass *ChatProxyRequestPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(169, Get_Data_Size());
	raw->Add_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Add_Data(&Unknown10, sizeof(Unknown10));
	raw->Add_Data(Unknown14);
	raw->Add_Data(Unknown24);
	raw->Add_Data(Unknown34);
	raw->Add_Data(Unknown44);
	raw->Add_Data(Unknown54);
	int count = Unknown64.size();
	raw->Add_Data(&count, sizeof(count));
	for (std::vector<std::string>::iterator it = Unknown64.begin(); it != Unknown64.end(); it++) {
		raw->Add_Data(*it);
	}
	raw->Add_Data(&Size, sizeof(Size));
	if (Size != 0) {
		raw->Add_Data(Data, Size);
	}
	return(raw);
}

int ChatProxyRequestPacketClass::Get_Data_Size()
{
	int size = PacketClass::Get_Size(Unknown14) + sizeof(Unknown0C) + sizeof(Unknown10);
	size += PacketClass::Get_Size(Unknown24);
	size += PacketClass::Get_Size(Unknown34);
	size += PacketClass::Get_Size(Unknown44);
	size += PacketClass::Get_Size(Unknown54) + sizeof(int);
	for (std::vector<std::string>::iterator it = Unknown64.begin(); it != Unknown64.end(); it++) {
		size += PacketClass::Get_Size(*it);
	}
	return(Size + size + sizeof(Size));
}

void ChatProxyRequestPacketClass::Add_Unknown64(const std::string &string)
{
	Unknown64.push_back(string);
}

int ChatProxyRequestPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "ChatProxyRequestPacketClass"));
}

ChatProxyResponsePacketClass::ChatProxyResponsePacketClass(int unknown0_c, int unknown10) : Unknown0C(unknown0_c), Unknown10(unknown10)
{
}

ChatProxyResponsePacketClass::ChatProxyResponsePacketClass(PacketClass *raw) : Unknown0C(0), Unknown10(0)
{
	raw->Get_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Get_Data(&Unknown10, sizeof(Unknown10));
}

PacketClass *ChatProxyResponsePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(170, Get_Data_Size());
	raw->Add_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Add_Data(&Unknown10, sizeof(Unknown10));
	return(raw);
}

int ChatProxyResponsePacketClass::Get_Data_Size()
{
	return(sizeof(Unknown0C) + sizeof(Unknown10));
}

int ChatProxyResponsePacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "ChatProxyResponsePacketClass"));
}

ChatProxyResponseListPacketClass::ChatProxyResponseListPacketClass(const std::string &unknown0c) :
	Unknown0C(unknown0c),
	Unknown1C(""),
	Unknown2C(-1)
{
}

ChatProxyResponseListPacketClass::ChatProxyResponseListPacketClass(PacketClass *raw) :
	Unknown0C(""),
	Unknown1C(""),
	Unknown2C(-1)
{
	unsigned int count = 0;
	raw->Get_Data(&Unknown0C);
	raw->Get_Data(&Unknown1C);
	raw->Get_Data(&Unknown2C, sizeof(Unknown2C));
	raw->Get_Data(&count, sizeof(count));
	Unknown30.reserve(count);
	for (unsigned int i = 0; i < count; i++) {
		std::string string;
		raw->Get_Data(&string);
		Unknown30.push_back(string);
	}
	raw->Get_Data(&count, sizeof(count));
	Unknown40.reserve(count);
	for (i = 0; i < count; i++) {
		std::string string;
		raw->Get_Data(&string);
		Unknown40.push_back(string);
	}
}

PacketClass *ChatProxyResponseListPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(171, Get_Data_Size());
	raw->Add_Data(Unknown0C);
	raw->Add_Data(Unknown1C);
	raw->Add_Data(&Unknown2C, sizeof(Unknown2C));
	int count = Unknown30.size();
	raw->Add_Data(&count, sizeof(count));
	for (std::vector<std::string>::iterator it = Unknown30.begin(); it != Unknown30.end(); it++) {
		raw->Add_Data(*it);
	}
	count = Unknown40.size();
	raw->Add_Data(&count, sizeof(count));
	for (it = Unknown40.begin(); it != Unknown40.end(); it++) {
		raw->Add_Data(*it);
	}
	return(raw);
}

int ChatProxyResponseListPacketClass::Get_Data_Size()
{
	int size = PacketClass::Get_Size(Unknown0C);
	size += sizeof(Unknown2C) + sizeof(int) + PacketClass::Get_Size(Unknown1C);
	for (std::vector<std::string>::iterator it = Unknown30.begin(); it != Unknown30.end(); it++) {
		size += PacketClass::Get_Size(*it);
	}
	size += sizeof(int);
	for (it = Unknown40.begin(); it != Unknown40.end(); it++) {
		size += PacketClass::Get_Size(*it);
	}
	return(size);
}

void ChatProxyResponseListPacketClass::Add_NPC(const std::string &string)
{
	Unknown30.push_back(string);
}

void ChatProxyResponseListPacketClass::Add_Unknown40(const std::string &string)
{
	Unknown40.push_back(string);
}

int ChatProxyResponseListPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "ChatProxyResponseListPacketClass"));
}

ChatProxyEventPacketClass::ChatProxyEventPacketClass() :
	Unknown1C(0),
	Data(0),
	Size(0),
	Owned(false)
{
}

ChatProxyEventPacketClass::ChatProxyEventPacketClass(PacketClass *raw) :
	Unknown1C(0),
	Data(0),
	Size(0),
	Owned(false)
{
	unsigned int count = 0;
	raw->Get_Data(&count, sizeof(count));
	Unknown0C.reserve(count);
	for (unsigned int i = 0; i < count; i++) {
		std::string string;
		raw->Get_Data(&string);
		Unknown0C.push_back(string);
	}
	raw->Get_Data(&Unknown1C, sizeof(Unknown1C));
	raw->Get_Data(&Unknown20);
	raw->Get_Data(&Unknown30);
	raw->Get_Data(&Unknown40);
	raw->Get_Data(&Unknown50);
	raw->Get_Data(&Unknown60);
	raw->Get_Data(&Unknown70);
	raw->Get_Data(&Size, sizeof(Size));
	if (Size != 0) {
		Owned = true;
		Data = new char[Size];
		raw->Get_Data(Data, Size);
	}
}

ChatProxyEventPacketClass::~ChatProxyEventPacketClass()
{
	if (Owned && Data != 0) {
		delete [] Data;
		Data = 0;
	}
}

PacketClass *ChatProxyEventPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(172, Get_Data_Size());
	int count = Unknown0C.size();
	raw->Add_Data(&count, sizeof(count));
	for (std::vector<std::string>::iterator it = Unknown0C.begin(); it != Unknown0C.end(); it++) {
		raw->Add_Data(*it);
	}
	raw->Add_Data(&Unknown1C, sizeof(Unknown1C));
	raw->Add_Data(Unknown20);
	raw->Add_Data(Unknown30);
	raw->Add_Data(Unknown40);
	raw->Add_Data(Unknown50);
	raw->Add_Data(Unknown60);
	raw->Add_Data(Unknown70);
	raw->Add_Data(&Size, sizeof(Size));
	if (Size != 0) {
		raw->Add_Data(Data, Size);
	}
	return(raw);
}

int ChatProxyEventPacketClass::Get_Data_Size()
{
	int size = sizeof(int);
	for (std::vector<std::string>::iterator it = Unknown0C.begin(); it != Unknown0C.end(); it++) {
		size += PacketClass::Get_Size(*it);
	}
	size += PacketClass::Get_Size(Unknown20) + sizeof(Unknown1C);
	size += PacketClass::Get_Size(Unknown30);
	size += PacketClass::Get_Size(Unknown40);
	size += PacketClass::Get_Size(Unknown50);
	size += PacketClass::Get_Size(Unknown60);
	size += PacketClass::Get_Size(Unknown70);
	return(Size + size + sizeof(Size));
}

int ChatProxyEventPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "ChatProxyEventPacketClass"));
}

void ChatProxyEventPacketClass::Add_Recipient(const std::string &string)  // NAME 5 thunk probable [string 1]
{
	if (std::find(Unknown0C.begin(), Unknown0C.end(), string) == Unknown0C.end()) {
		Unknown0C.push_back(string);
	}
}


/*
**	Reconstruction notes (pkchatproxy.cpp)
**
**	* Client 0x87ACD0-0x87DE90 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is by convention from its class ChatProxy... (5) (thunk order) and its place in retail's object order (after pkchatbasicrequest), NAME 3; no assert names it.
**	* Opcode 168 (Print 'ChatProxyLoginPacketClass') written by hand (builder P6, 2026-10-27): two strings,
**	  numbers and two std::vectors of strings behind 4-byte counts.
**	* Opcode 169 (Print 'ChatProxyRequestPacketClass') written by hand (builder P6, 2026-10-27): five strings,
**	  a string list and a sized data block it owns when read.
**	* Opcode 171 (Print 'ChatProxyResponseListPacketClass') written by hand (builder P6, 2026-10-27).
**	* Opcode 172 (Print 'ChatProxyEventPacketClass') written by hand (builder P6, 2026-10-27): a string list,
**	  an int, six strings and a sized data block it owns when read.
*/
