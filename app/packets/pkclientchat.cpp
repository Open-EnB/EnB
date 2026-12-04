// Earth & Beyond client (reconstruction): app\packets\pkclientchat.cpp. Notes at the end of the file.

#include "pkclientchat.h"
#include "..\shared\chat_edit_stream.h"
#include <stdio.h>
#include <string.h>

static char *ChatTypeNames[] = {	// 0xBB363C (Print's Type)  // NAME 3 agree qwen+sonnet: what it holds
	"To_Target",
	"To_Group",
	"To_Guild",
	"To_Local_Area",
	"To_Entire_Sector",
	0
};

ClientChatPacketClass::ClientChatPacketClass(int game_id, char *string, char type, char *target) :
	GameID(game_id),
	String(0),
	Size(0),
	Type(type),
	Target(0),
	TargetSize(0),
	Owned(false)
{
	Size = (short)(strlen(string) + 1);
	String = string;
	if (target != 0) {
		TargetSize = (short)(strlen(target) + 1);
		Target = target;
	}
}

ClientChatPacketClass::ClientChatPacketClass(PacketClass *raw) :
	Target(0),
	Owned(true)
{
	raw->Get_Data(&GameID, sizeof(GameID));
	raw->Get_Data(&Type, sizeof(Type));
	raw->Get_Data(&Size, sizeof(Size));
	String = new char[Size];
	raw->Get_Data(String, Size);
	raw->Get_Data(&TargetSize, sizeof(TargetSize));
	if (TargetSize != 0) {
		Target = new char[TargetSize];
		raw->Get_Data(Target, TargetSize);
	}
}

ClientChatPacketClass::~ClientChatPacketClass()
{
	if (Owned) {
		if (String != 0) {
			delete [] String;
			String = 0;
		}
		if (Target != 0) {
			delete [] Target;
			Target = 0;
		}
	}
}

PacketClass *ClientChatPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(51, Get_Data_Size());
	raw->Add_Data(&GameID, sizeof(GameID));
	raw->Add_Data(&Type, sizeof(Type));
	raw->Add_Data(&Size, sizeof(Size));
	raw->Add_Data(String, Size);
	raw->Add_Data(&TargetSize, sizeof(TargetSize));
	if (Target != 0) {
		raw->Add_Data(Target, TargetSize);
	}
	return(raw);
}

int ClientChatPacketClass::Get_Data_Size()
{
	return(sizeof(GameID) + sizeof(Type) + sizeof(Size) + Size + sizeof(TargetSize) + TargetSize);
}

int ClientChatPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	char *type = ChatTypeNames[Type];
	char text[128];
	short len = Size;
	if (len >= 128) {
		len = 128;
	}
	strncpy(text, String, len);
	return(sprintf(buffer, "%s {GameID=%d Type=%s String=%s Size=%hd Target=%s}", "Client_Chat", GameID, type, text, Size, Target));
}

ClientChatRequestPacketClass::ClientChatRequestPacketClass(int unknown10, int unknown0c) :
	Unknown0C(unknown0c),
	Unknown10(unknown10),
	Unknown44(0),
	Unknown48(0),
	Unknown4C(false)
{
}

ClientChatRequestPacketClass::ClientChatRequestPacketClass(PacketClass *raw) :
	Unknown0C(0),
	Unknown10(-1),
	Unknown44(0),
	Unknown48(0),
	Unknown4C(false)
{
	raw->Get_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Get_Data(&Unknown10, sizeof(Unknown10));
	raw->Get_Data(&Unknown14);
	raw->Get_Data(&Unknown24);
	raw->Get_Data(&Unknown34);
	raw->Get_Data(&Unknown48, sizeof(Unknown48));
	if (Unknown48 != 0) {
		Unknown4C = true;
		Unknown44 = new char[Unknown48];
		raw->Get_Data(Unknown44, Unknown48);
	}
}

ClientChatRequestPacketClass::~ClientChatRequestPacketClass()
{
	if (Unknown4C && Unknown44 != 0) {
		delete [] Unknown44;
		Unknown44 = 0;
	}
}

void ClientChatRequestPacketClass::Unknown_878D90(ChatEditStream *stream)  // NAME 1 neutral
{
	Unknown48 = stream->Get_Size();
	Unknown44 = (char *)stream->Unknown04;
}

PacketClass *ClientChatRequestPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(163, Get_Data_Size());
	raw->Add_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Add_Data(&Unknown10, sizeof(Unknown10));
	raw->Add_Data(Unknown14);
	raw->Add_Data(Unknown24);
	raw->Add_Data(Unknown34);
	raw->Add_Data(&Unknown48, sizeof(Unknown48));
	if (Unknown48 != 0) {
		raw->Add_Data(Unknown44, Unknown48);
	}
	return(raw);
}

int ClientChatRequestPacketClass::Get_Data_Size()
{
	int size = sizeof(Unknown0C) + sizeof(Unknown10);
	size += PacketClass::Get_Size(Unknown14);
	size += PacketClass::Get_Size(Unknown24);
	size += PacketClass::Get_Size(Unknown34);
	return(size + sizeof(Unknown48) + Unknown48);
}

int ClientChatRequestPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "ClientChatRequestPacketClass"));
}

ClientChatEventPacketClass::ClientChatEventPacketClass(int unknown0c) :
	Unknown0C(unknown0c),
	Unknown10(0),
	Unknown74(0),
	Unknown78(0),
	Unknown7C(false)
{
}


ClientChatEventPacketClass::ClientChatEventPacketClass(PacketClass *raw) :
	Unknown0C(0),
	Unknown10(0),
	Unknown74(0),
	Unknown78(0),
	Unknown7C(false)
{
	raw->Get_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Get_Data(&Unknown10, sizeof(Unknown10));
	raw->Get_Data(&Unknown14);
	raw->Get_Data(&Unknown24);
	raw->Get_Data(&Unknown34);
	raw->Get_Data(&Unknown44);
	raw->Get_Data(&Unknown54);
	raw->Get_Data(&Unknown64);
	raw->Get_Data(&Unknown78, sizeof(Unknown78));
	if (Unknown78 != 0) {
		Unknown7C = true;
		Unknown74 = new char[Unknown78];
		raw->Get_Data(Unknown74, Unknown78);
	}
}

ClientChatEventPacketClass::~ClientChatEventPacketClass()
{
	if (Unknown7C && Unknown74 != 0) {
		delete [] Unknown74;
		Unknown74 = 0;
	}
}

PacketClass *ClientChatEventPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(165, Get_Data_Size());
	raw->Add_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Add_Data(&Unknown10, sizeof(Unknown10));
	raw->Add_Data(Unknown14);
	raw->Add_Data(Unknown24);
	raw->Add_Data(Unknown34);
	raw->Add_Data(Unknown44);
	raw->Add_Data(Unknown54);
	raw->Add_Data(Unknown64);
	raw->Add_Data(&Unknown78, sizeof(Unknown78));
	if (Unknown74 != 0) {
		raw->Add_Data(Unknown74, Unknown78);
	}
	return(raw);
}

int ClientChatEventPacketClass::Get_Data_Size()
{
	int size = sizeof(Unknown0C) + sizeof(Unknown10);
	size += PacketClass::Get_Size(Unknown14);
	size += PacketClass::Get_Size(Unknown24);
	size += PacketClass::Get_Size(Unknown34);
	size += PacketClass::Get_Size(Unknown44);
	size += PacketClass::Get_Size(Unknown54);
	size += PacketClass::Get_Size(Unknown64);
	return(size + sizeof(Unknown78) + Unknown78);
}

int ClientChatEventPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "ClientChatEventPacketClass"));
}

ClientChatListPacketClass::ClientChatListPacketClass(int unknown0c, const std::string &unknown10) :
	Unknown0C(unknown0c),
	Unknown10(unknown10)
{
}

ClientChatListPacketClass::ClientChatListPacketClass(PacketClass *raw) :
	Unknown0C(-1)
{
	raw->Get_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Get_Data(&Unknown10);
	unsigned int count = 0;
	raw->Get_Data(&count, sizeof(count));
	Unknown20.reserve(count);
	unsigned int i;
	for (i = 0; i < count; i++) {
		std::string name;
		raw->Get_Data(&name);
		Unknown20.push_back(name);
	}
	count = 0;
	raw->Get_Data(&count, sizeof(count));
	Unknown30.reserve(count);
	for (i = 0; i < count; i++) {
		std::string name;
		raw->Get_Data(&name);
		Unknown30.push_back(name);
	}
}

PacketClass *ClientChatListPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(164, Get_Data_Size());
	raw->Add_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Add_Data(Unknown10);
	int count = Unknown20.size();
	raw->Add_Data(&count, sizeof(count));
	std::vector<std::string>::iterator it;
	for (it = Unknown20.begin(); it != Unknown20.end(); ++it) {
		raw->Add_Data(*it);
	}
	count = Unknown30.size();
	raw->Add_Data(&count, sizeof(count));
	for (it = Unknown30.begin(); it != Unknown30.end(); ++it) {
		raw->Add_Data(*it);
	}
	return(raw);
}

int ClientChatListPacketClass::Get_Data_Size()
{
	int size = PacketClass::Get_Size(Unknown10) + sizeof(Unknown0C) + sizeof(int);
	std::vector<std::string>::iterator it;
	for (it = Unknown20.begin(); it != Unknown20.end(); ++it) {
		size += PacketClass::Get_Size(*it);
	}
	size += sizeof(int);
	for (it = Unknown30.begin(); it != Unknown30.end(); ++it) {
		size += PacketClass::Get_Size(*it);
	}
	return(size);
}

void ClientChatListPacketClass::Add_Unknown20(const std::string &name)
{
	Unknown20.push_back(name);
}

void ClientChatListPacketClass::Add_Unknown30(const std::string &name)
{
	Unknown30.push_back(name);
}

int ClientChatListPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "ClientChatListPacketClass"));
}

ClientChatErrorPacketClass::ClientChatErrorPacketClass(int unknown0c) :
	Unknown0C(unknown0c),
	Unknown10(-1),
	Unknown14(""),
	Unknown24(""),
	Unknown34("")
{
}

ClientChatErrorPacketClass::ClientChatErrorPacketClass(PacketClass *raw) :
	Unknown0C(1),
	Unknown10(-1),
	Unknown14(""),
	Unknown24(""),
	Unknown34("")
{
	raw->Get_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Get_Data(&Unknown10, sizeof(Unknown10));
	raw->Get_Data(&Unknown14);
	raw->Get_Data(&Unknown24);
	raw->Get_Data(&Unknown34);
}

PacketClass *ClientChatErrorPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(166, Get_Data_Size());
	raw->Add_Data(&Unknown0C, sizeof(Unknown0C));
	raw->Add_Data(&Unknown10, sizeof(Unknown10));
	raw->Add_Data(Unknown14);
	raw->Add_Data(Unknown24);
	raw->Add_Data(Unknown34);
	return(raw);
}

int ClientChatErrorPacketClass::Get_Data_Size()
{
	int size = PacketClass::Get_Size(Unknown14) + sizeof(Unknown0C) + sizeof(Unknown10);
	size += PacketClass::Get_Size(Unknown24);
	return(size + PacketClass::Get_Size(Unknown34));
}

int ClientChatErrorPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "ClientChatErrorPacketClass"));
}

/*
**	Reconstruction notes (pkclientchat.cpp)
**
**	* Client 0x8785B0-0x87A910 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320): the chat packets 51, 163, 165, 164, 166 in that order. Opcodes 51, 163
**	  and 165 (CLIENT_CHAT_EVENT, the class named by its Print) written by hand (builder P3, 2026-10-26),
**	  18 of 18 exact in appfile.py match: length-counted strings (51) or std::strings and a
**	  length-counted buffer the packet owns once it has read one (163, 165). The value constructors
**	  count a string before storing it (strlen first: the zero store of the initialiser stays).
**	  Get_Data_Size adds one string per statement and the buffer's count and bytes last.
**	* Opcodes 164 (two std::vector<std::string>, a 4-byte count each; the raw constructor zeroes the
**	  count again before the second) and 166 (three strings, "" by default) by builder P4 (2026-10-26),
**	  10 of 10 exact. 163's
**	  0x878D90 (it sets the buffer from another object's virtual +4 and member +4) is not rebuilt.
**	* The file name is provisional (no assert names it). Not rebuilt yet: opcode 164, 166 (vectors of strings)
**	  (declared in pk_classes.h).
*/
