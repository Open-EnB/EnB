// Earth & Beyond client (reconstruction)
/*
**	PROVISIONAL file name (no assert or __FILE__ names it): the character slot
**	(unknown_login_data.h), client 0x8C06E0-0x8C1570, linked after WWOnline's wnet.
*/


#include "kv_encoder_base.h"
#include "kv_encoder.h"
#include "unknown_login_data.h"
#include "auxdata\linearbu.h"
#include <winsock.h>

#include "unknown_8b4560.h"


// 0x8C06E0
CharacterInfoClass::CharacterInfoClass() :	// NAME 5 thunk A
	Slot(0), Sector(0), Galaxy_ID(0), Save_Count(0), ID(0), Account_ID(0), Admin_Level(0), GM_Flag(0),
	Level_Combat(0), Level_Explore(0), Level_Trade(0)
{
	Sector_Name[0] = 0;
}

// 0x8C0750
CharacterInfoClass::~CharacterInfoClass()	// NAME 5 thunk A
{
}

// 0x8C0770
bool CharacterInfoClass::Write(LinearBuffer *buffer)	// NAME 2 builder [buffer 2]
{
	{
		int net = htonl(Slot);
		buffer->Write(&net, 4);
	}
	{
		int net = htonl(Sector);
		buffer->Write(&net, 4);
	}
	{
		int net = htonl(Galaxy_ID);
		buffer->Write(&net, 4);
	}
	{
		int net = htonl(Save_Count);
		buffer->Write(&net, 4);
	}
	{
		__int64 net = Unknown_8B4510(ID);
		buffer->Write(&net, 8);
	}
	{
		__int64 net = Unknown_8B4510(Account_ID);
		buffer->Write(&net, 8);
	}
	{
		int net = htonl(Admin_Level);
		buffer->Write(&net, 4);
	}
	{
		int net = htonl(GM_Flag);
		buffer->Write(&net, 4);
	}
	{
		int net = htonl(Level_Combat);
		buffer->Write(&net, 4);
	}
	{
		int net = htonl(Level_Explore);
		buffer->Write(&net, 4);
	}
	{
		int net = htonl(Level_Trade);
		buffer->Write(&net, 4);
	}
	buffer->Write(Sector_Name, sizeof(Sector_Name));
	return(true);
}

// 0x8C0940
bool CharacterInfoClass::Read(LinearBuffer *buffer)	// NAME 2 builder [buffer 2]
{
	buffer->Read(&Slot, 4);
	Slot = ntohl(Slot);
	buffer->Read(&Sector, 4);
	Sector = ntohl(Sector);
	buffer->Read(&Galaxy_ID, 4);
	Galaxy_ID = ntohl(Galaxy_ID);
	buffer->Read(&Save_Count, 4);
	Save_Count = ntohl(Save_Count);
	buffer->Read(&ID, 8);
	ID = Unknown_8B4560(ID);
	buffer->Read(&Account_ID, 8);
	Account_ID = Unknown_8B4560(Account_ID);
	buffer->Read(&Admin_Level, 4);
	Admin_Level = ntohl(Admin_Level);
	buffer->Read(&GM_Flag, 4);
	GM_Flag = ntohl(GM_Flag);
	buffer->Read(&Level_Combat, 4);
	Level_Combat = ntohl(Level_Combat);
	buffer->Read(&Level_Explore, 4);
	Level_Explore = ntohl(Level_Explore);
	buffer->Read(&Level_Trade, 4);
	Level_Trade = ntohl(Level_Trade);
	buffer->Read(Sector_Name, sizeof(Sector_Name));
	return(true);
}

// 0x8C0AC0
int CharacterInfoClass::Get_Encoded_Size()
{
	return(0x85);
}

// 0x8C0AE0
void CharacterInfoClass::Add_Pairs(KVEncoderClass *object)	// NAME 5 thunk probable [object 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
{
	KVEncoderClass *visitor = object;

	visitor->Add_Pointer(0x3FF, "slot", &Slot);
	visitor->Add_Pointer(0x3FF, "sector", &Sector);
	visitor->Add_Pointer(0x3FF, "shard_id", &Galaxy_ID);
	visitor->Add_Pointer(0x3FF, "save_count", &Save_Count);
	visitor->Add_Pointer(0x3FF, "avatar_id", &ID);
	visitor->Add_Pointer(0x3FF, "account_id", &Account_ID);
	visitor->Add_Pointer(0x3FF, "admin_level", &Admin_Level);
	visitor->Add_Pointer(0x3FF, "gm_flag", &GM_Flag);
	visitor->Add(0x3FF, "sector_name", Sector_Name, sizeof(Sector_Name));
	visitor->Add_Pointer(0x3FF, "lvl_combat", &Level_Combat);
	visitor->Add_Pointer(0x3FF, "lvl_explore", &Level_Explore);
	visitor->Add_Pointer(0x3FF, "lvl_trade", &Level_Trade);
}

// 0x8C0F90 the quad pair's text: the client loads both of the value's halves before buf / size, as a
// reference local bound to Accessor->Get() compiles (kv_pair.h's body loads them between the pushes;
// the money pair's 0x4A7630, same bytes, delta_money.cpp)
template<> char *KVPairTemplateClass<__int64>::Get_Value_String(char *buf, int size) const	// NAME 5 thunk probable [buf 2, size 2]
{
	const __int64 &value = Accessor->Get();	// NAME 2 builder
	return Value_To_String(buf, size, value);
}

/*
**	Reconstruction notes
**
**	The module's other functions, 0x8C0C40-0x8C1570, are the key/value templates the slot's
**	visitor instantiates (the encoder's adds for __int64 0x8C0C40 and a 4-byte value 0x8C0D80,
**	their pairs and pointer accessors: vtables 0xB0C570-0xB0C5CC); not rebuilt (unknown_packetdata.h
**	declares the adds).
**	CharacterTicketClass (0x8C15F0-0x8C1B40) lives in unknown_login_ticket.cpp by object boundary.
*/
