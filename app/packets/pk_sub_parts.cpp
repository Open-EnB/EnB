// Earth & Beyond client (reconstruction): app\Packets\pk_sub_parts.cpp (the client's __FILE__).
// SUBPARTS 180: a game id and a list of named values. Notes at the end of the file.
//
// The message (numbers in network byte order):
//	GameID		4 bytes
//	count		4 bytes
//	count times:
//		Name	a string (PacketClass::Add_String / Get_String)
//		Value	4 bytes
//
// Layout (0x24 bytes, vtable 0xB09BE4):
//	+0x0C	GameID (-1 when the raw constructor starts)
//	+0x10	Channel: VirtualPacketClass::Get_Object_Channel of the game id for a packet made here, -1 for a
//			received one (Get_Channel returns it)
//	+0x14	SubParts, a std::vector<SubPart> (0x14 bytes each: a std::string and an int)
//
// The raw constructor adds each received part through Add (inlined there). Get returns an empty
// part (a function-local static, 0xBF4130) for an index out of range.
//
// Function order is the client's (0x8754D0-0x875CF0); the vector's insert (0x4408F0) and the
// part's constructor and destructor are copies from earlier objects or this one's (COMDAT).
//
#include "pk_sub_parts.h"
#include "..\shared\g_assert.h"
#include <stdio.h>

SubPartsPacket::SubPartsPacket(int game_id) :
	GameID(game_id),
	Channel(Get_Object_Channel(game_id, -1))
{
}

SubPartsPacket::SubPartsPacket(PacketClass *raw) :
	GameID(-1),
	Channel(-1)
{
	raw->Get_Data(&GameID);
	int count = 0;
	raw->Get_Data(&count);
	for (int i = 0; i < count; i++) {
		char *name = raw->Get_String();
		int value = 0;
		raw->Get_Data(&value);
		Add_Sub_Part(name, value);
		delete [] name;
	}
}

void SubPartsPacket::Add_Sub_Part(const std::string &name, int value)  // NAME 5 thunk probable [name 2, value 1]
{
	SubPart part;  // NAME 2 builder: the part added
	part.Name = name;
	part.Value = value;
	SubParts.push_back(part);
}

int SubPartsPacket::Get_Count()
{
	return(SubParts.size());
}

const SubPart &SubPartsPacket::Get(unsigned int index)  // NAME 2 builder [index 2]: the client's assert 'index >= SubParts.size()' names it
{
	FAIL_IF(index >= SubParts.size()) {
		static SubPart empty;  // NAME 2 builder: what Get returns for a bad index
		return(empty);
	}
	return(SubParts[index]);
}

PacketClass *SubPartsPacket::Encode()
{
	PacketClass *raw = new PacketClass(180, Get_Data_Size());
	raw->Add_Data(GameID);
	int count = SubParts.size();
	raw->Add_Data(count);
	for (std::vector<SubPart>::iterator it = SubParts.begin(); it != SubParts.end(); ++it) {  // NAME 2 builder: the part visited
		raw->Add_String(it->Name.c_str());
		raw->Add_Data(it->Value);
	}
	return(raw);
}

int SubPartsPacket::Get_Data_Size()
{
	int size = sizeof(GameID) + sizeof(int);
	for (std::vector<SubPart>::iterator it = SubParts.begin(); it != SubParts.end(); ++it) {  // NAME 2 builder: the part visited
		size += sizeof(it->Value) + PacketClass::Get_Size(it->Name.c_str());
	}
	return(size);
}

int SubPartsPacket::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "Sub Parts {GameID=%d Count=%d}", GameID, SubParts.size()));
}


/*
**	Reconstruction notes (pk_sub_parts.cpp)
**
**	* Client 0x8754D0-0x876330 (0x8754A0 is the previous object's guarded static); written by hand
**	  (builder P4, 2026-10-26). Get's FAIL_IF is on the client's line 64.
*/
