// Earth & Beyond client (reconstruction): app\packets\pktask.cpp. Notes at the end of the file.
#include "pktask.h"
#include "pkguildplayeronline.h"
#include "..\shared\g_assert.h"
#include "nstrdup.h"
#include <string.h>
#include <stdio.h>


PacketTaskInfo::PacketTaskInfo() :  // NAME 2 builder
	Unknown00(0),
	Unknown04(0),
	Unknown08(0)
{
	Unknown0A[0] = 0;
	Unknown10A[0] = 0;
}

PacketTaskInfo::PacketTaskInfo(int unknown00, int unknown04, short unknown08, const char *unknown0a, const char *unknown10a, int unknown20c) :  // NAME 2 builder [unknown00 1, unknown04 1, unknown08 1, unknown0a 1, unknown10a 1, unknown20c 1]
	Unknown00(unknown00),
	Unknown04(unknown04),
	Unknown08(unknown08),
	Unknown20C(unknown20c)
{
	Unknown0A[0] = 0;
	Unknown10A[0] = 0;
	if (unknown0a) {
		strncpy(Unknown0A, unknown0a, sizeof(Unknown0A));
	}
	if (unknown10a) {
		strncpy(Unknown10A, unknown10a, sizeof(Unknown10A));
	}
}

PacketTaskInfo::PacketTaskInfo(const PacketTaskInfo &that)  // NAME 2 builder [that 2]
{
	Unknown00 = that.Unknown00;
	Unknown04 = that.Unknown04;
	Unknown08 = that.Unknown08;
	strncpy(Unknown0A, that.Unknown0A, sizeof(Unknown0A));
	strncpy(Unknown10A, that.Unknown10A, sizeof(Unknown10A));
	Unknown20C = that.Unknown20C;
}

PacketTaskInfo &PacketTaskInfo::operator=(const PacketTaskInfo &that)	// 0x8A8750	// NAME 2 builder [that 2]: the copy
{
	Unknown00 = that.Unknown00;
	Unknown04 = that.Unknown04;
	Unknown08 = that.Unknown08;
	strncpy(Unknown0A, that.Unknown0A, sizeof(Unknown0A));
	strncpy(Unknown10A, that.Unknown10A, sizeof(Unknown10A));
	Unknown20C = that.Unknown20C;
	return(*this);
}

PacketSectorInfo::PacketSectorInfo() :  // NAME 5 thunk confirmed
	Unknown210(0),
	Unknown214(0)
{
}

PacketSectorInfo::PacketSectorInfo(int unknown00, int unknown04, short unknown08, const char *unknown0a, const char *unknown10a, int unknown210, int unknown214) :  // NAME 5 thunk confirmed [unknown00 1, unknown04 1, unknown08 1, unknown0a 1, unknown10a 1, unknown210 1, unknown214 1]
	PacketTaskInfo(unknown00, unknown04, unknown08, unknown0a, unknown10a, unknown214),
	Unknown210(unknown210),
	Unknown214(unknown214)
{
}

PacketSectorInfo::PacketSectorInfo(const PacketSectorInfo &that)  // NAME 5 thunk confirmed [that 2]
{
	*this = that;
}

PacketSectorInfo &PacketSectorInfo::operator=(const PacketSectorInfo &that)	// 0x8A8970	// NAME 2 builder [that 2]: the copy
{
	PacketTaskInfo::operator=(that);
	Unknown210 = that.Unknown210;
	Unknown214 = that.Unknown214;
	return(*this);
}

TaskHelloPacketClass::TaskHelloPacketClass(const PacketTaskInfo &data) :  // NAME 2 builder [data 2]
	Data(data)
{
}

TaskHelloPacketClass::TaskHelloPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Data, sizeof(Data));
}

PacketClass *TaskHelloPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(&Data, sizeof(Data));
	return(raw);
}

int TaskHelloPacketClass::Get_Type()
{
	return(5000);
}

int TaskHelloPacketClass::Get_Data_Size()
{
	return(sizeof(Data));
}

int TaskHelloPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Task Hello"));
}

SectorHelloPacketClass::SectorHelloPacketClass(const PacketSectorInfo &data) :  // NAME 2 builder [data 2]
	Data(data)
{
}

SectorHelloPacketClass::SectorHelloPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Data, sizeof(Data));
}

PacketClass *SectorHelloPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(&Data, sizeof(Data));
	return(raw);
}

int SectorHelloPacketClass::Get_Type()
{
	return(5001);
}

int SectorHelloPacketClass::Get_Data_Size()
{
	return(sizeof(Data));
}

int SectorHelloPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Sector Hello"));
}

TaskStartPacketClass::TaskStartPacketClass(int type, int num) : Type(type), Num(num)
{
}

TaskStartPacketClass::TaskStartPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Type, sizeof(Type));
	raw->Get_Data(&Num, sizeof(Num));
}

PacketClass *TaskStartPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(&Type, sizeof(Type));
	raw->Add_Data(&Num, sizeof(Num));
	return(raw);
}

int TaskStartPacketClass::Get_Type()
{
	return(5002);
}

int TaskStartPacketClass::Get_Data_Size()
{
	return(sizeof(Type) + sizeof(Num));
}

int TaskStartPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {Type=%d Num=%d}", "Task Start", Type, Num));
}

TaskStopPacketClass::TaskStopPacketClass(int type, int num) : Type(type), Num(num)
{
}

TaskStopPacketClass::TaskStopPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Type, sizeof(Type));
	raw->Get_Data(&Num, sizeof(Num));
}

PacketClass *TaskStopPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(&Type, sizeof(Type));
	raw->Add_Data(&Num, sizeof(Num));
	return(raw);
}

int TaskStopPacketClass::Get_Type()
{
	return(5003);
}

int TaskStopPacketClass::Get_Data_Size()
{
	return(sizeof(Type) + sizeof(Num));
}

int TaskStopPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {Type=%d Num=%d}", "Task Stop", Type, Num));
}

TaskRequestPacketClass::TaskRequestPacketClass(int type, int num) :
	TaskStartPacketClass(type, num)
{
	Unknown14 = 0;
}

TaskRequestPacketClass::TaskRequestPacketClass(PacketClass *raw) :
	TaskStartPacketClass(raw)
{
	Unknown14 = 0;
}

int TaskRequestPacketClass::Get_Type()
{
	return(5004);
}

int TaskRequestPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {Type=%d Num=%d}", "Task Request", Type, Num));
}

TaskPingPacketClass::TaskPingPacketClass(unsigned long ip, unsigned short port, char *string) :
	Ip(ip),
	Port(port)
{
	Size = strlen(string) + 1;
	String = nstrdup(string);
}

TaskPingPacketClass::TaskPingPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Ip, sizeof(Ip));
	raw->Get_Data(&Port, sizeof(Port));
	raw->Get_Data(&Size, sizeof(Size));
	String = new char[Size];
	raw->Get_Data(String, Size);
}

TaskPingPacketClass::~TaskPingPacketClass()
{
	delete [] String;
	String = NULL;
}

PacketClass *TaskPingPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(&Ip, sizeof(Ip));
	raw->Add_Data(&Port, sizeof(Port));
	raw->Add_Data(&Size, sizeof(Size));
	raw->Add_Data(String, Size);
	return(raw);
}

int TaskPingPacketClass::Get_Type()
{
	return(5005);
}

int TaskPingPacketClass::Get_Data_Size()
{
	return(Size + sizeof(Ip) + sizeof(Port) + sizeof(Size));
}

int TaskPingPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {Ip=%x Port=%hx}", "Task Ping", Ip, Port));
}

TaskPongPacketClass::TaskPongPacketClass(unsigned long ip, unsigned short port) :
	TaskPingPacketClass(ip, port, "")
{
}

TaskPongPacketClass::TaskPongPacketClass(PacketClass *raw) :
	TaskPingPacketClass(raw)
{
}

int TaskPongPacketClass::Get_Type()
{
	return(5006);
}

int TaskPongPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {Ip=%x Port=%hx}", "Task Pong", Ip, Port));
}














































































































PlayerStatusPacketClass::PlayerStatusPacketClass(char *name, __int64 character_object_id, char *account, __int64 account_id, int ip, unsigned short port, int sector, int status, __int64 unknown38) :
	Name(NULL),
	CharacterObjectID(character_object_id),
	Account(NULL),
	AccountID(account_id),
	Ip(ip),
	Port(port),
	Sector(sector),
	Status(status),
	Unknown38(unknown38)
{
	G_ASSERT(name && account);
	Name = nstrdup(name);
	Account = nstrdup(account);
	G_ASSERT(Name && Account);
}

PlayerStatusPacketClass::PlayerStatusPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Name);
	raw->Get_Data(&CharacterObjectID, sizeof(CharacterObjectID));
	raw->Get_Data(&Account);
	raw->Get_Data(&AccountID);
	raw->Get_Data(&Ip, sizeof(Ip));
	raw->Get_Data(&Port, sizeof(Port));
	raw->Get_Data(&Sector);
	raw->Get_Data(&Status, sizeof(Status));
	raw->Get_Data(&Unknown38, sizeof(Unknown38));
}


PlayerStatusPacketClass::~PlayerStatusPacketClass()
{
	G_ASSERT(Name && Account);
	delete [] Name;
	delete [] Account;
	Account = NULL;
	Name = NULL;
}

PacketClass *PlayerStatusPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	raw->Add_Data(Name);
	raw->Add_Data(&CharacterObjectID, sizeof(CharacterObjectID));
	raw->Add_Data(Account);
	raw->Add_Data(AccountID);
	raw->Add_Data(&Ip, sizeof(Ip));
	raw->Add_Data(&Port, sizeof(Port));
	raw->Add_Data(Sector);
	raw->Add_Data(&Status, sizeof(Status));
	raw->Add_Data(&Unknown38, sizeof(Unknown38));
	return(raw);
}

int PlayerStatusPacketClass::Get_Type()
{
	return(5009);
}

int PlayerStatusPacketClass::Get_Data_Size()
{
	return(strlen(Account) + strlen(Name) + 2 * (sizeof(int) + 1) + sizeof(CharacterObjectID) + sizeof(AccountID) + sizeof(Ip) + sizeof(Port) + sizeof(Sector) + sizeof(Status) + sizeof(Unknown38));
}

int PlayerStatusPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	char object_id[32];
	char account_id[32];
	Unknown_8B44E0(CharacterObjectID, object_id);
	Unknown_8B44E0(AccountID, account_id);
	return(sprintf(buffer, "%s { Name=%s CharacterObjectID=%s Account=%s AccountID=%s Ip=%x Port=%hx Sector=%d Status=%d }", "PlayerStatus", Name, object_id, Account, account_id, Ip, Port, Sector, Status));
}

SectorListPacketClass::SectorListPacketClass(const std::list<PacketSectorInfo> &list) :  // NAME 2 builder [list 2]
	List(list)
{
}

SectorListPacketClass::SectorListPacketClass(PacketClass *raw)
{
	List.clear();
	int count = 0;
	raw->Get_Data(&count, sizeof(count));
	PacketSectorInfo entry;  // NAME 2 builder
	for (int i = 0; i < count; i++) {
		raw->Get_Data(&entry, sizeof(entry));
		List.push_back(entry);
	}
}

PacketClass *SectorListPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	int count = List.size();
	raw->Add_Data(&count, sizeof(count));
	for (std::list<PacketSectorInfo>::iterator it = List.begin(); it != List.end(); ++it) {  // NAME 2 builder
		raw->Add_Data(&*it, sizeof(*it));
	}
	return(raw);
}

int SectorListPacketClass::Get_Type()
{
	return(5010);
}

int SectorListPacketClass::Get_Data_Size()
{
	return(List.size() * sizeof(PacketSectorInfo) + sizeof(int));
}

int SectorListPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "SectorList"));
}

RequestSectorListPacket::RequestSectorListPacket()
{
}

RequestSectorListPacket::RequestSectorListPacket(PacketClass *)
{
}

PacketClass *RequestSectorListPacket::Encode()
{
	PacketClass *raw = new PacketClass(Get_Type(), Get_Data_Size());
	return(raw);
}

int RequestSectorListPacket::Get_Type()
{
	return(5011);
}

int RequestSectorListPacket::Get_Data_Size()
{
	return(0);
}

int RequestSectorListPacket::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s", "Request Sector List"));
}


/*
**	Reconstruction notes (pktask.cpp)
**
**	* Client 0x8A8610-0x8AAA80 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* Opcodes 5004 (TaskStartPacketClass's derived class), 5005, 5006 (its derived class) and 5009 written by hand (builder P4, 2026-10-27);
**	  5009's asserts sit on the client's lines 422, 425 and 444 (blank lines above them).
**	* Opcodes 5000, 5001 and 5010 with their two structs written by hand (builder P5, 2026-10-27): the
**	  structs' members are out of line at the top of the object (0x8A8610-0x8A8970), each the client's
**	  first function; the copy constructor and operator= of the 0x210-byte struct are the same bytes
**	  (0x8A86D0 / 0x8A8750: one pattern at two addresses, not counted), and so are std::list's erase
**	  0x8AAA30 and its _Tidy-like clear 0x8AA9C0 for every POD list (D54).
*/
