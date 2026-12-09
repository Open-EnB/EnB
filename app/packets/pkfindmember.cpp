// Earth & Beyond client (reconstruction): app\packets\pkfindmember.cpp. Notes at the end of the file.
#include "pkfindmember.h"
#include "..\shared\g_assert.h"
#include <stdio.h>

FindMemberPacketClass::FindMemberPacketClass() :
	NumPlayers(0)
{
}

void FindMemberPacketClass::Add_Player(int unknown00, int unknown04, char unknown08, char unknown0c)
{
	FindMemberStruct *player = new FindMemberStruct;
	player->ObjectID = unknown00;
	player->Unknown04 = unknown04;
	player->Unknown08 = unknown08;
	player->Unknown0C = unknown0c;
	PlayerList.push_back(player);
	NumPlayers++;
}

FindMemberPacketClass::FindMemberPacketClass(PacketClass *raw)
{
	raw->Get_Data(&NumPlayers, sizeof(NumPlayers));
	for (int i = 0; i < NumPlayers; i++) {
		FindMemberStruct *player = new FindMemberStruct;
		raw->Get_Data(&player->ObjectID);
		raw->Get_Data(&player->Unknown04);
		raw->Get_Data(&player->Unknown08);
		raw->Get_Data(&player->Unknown0C);
		PlayerList.push_back(player);
	}
}

FindMemberPacketClass::~FindMemberPacketClass()
{


	G_ASSERT(NumPlayers == (int)PlayerList.size());
	for (std::list<FindMemberStruct *>::iterator it = PlayerList.begin(); it != PlayerList.end(); ++it) {	// NAME 1 neutral: the loop's iterator
		delete *it;
	}
	PlayerList.clear();
}

PacketClass *FindMemberPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(83, Get_Data_Size());
	raw->Add_Data(&NumPlayers, sizeof(NumPlayers));
	for (std::list<FindMemberStruct *>::iterator it = PlayerList.begin(); it != PlayerList.end(); ++it) {  // NAME 2 builder: the loop iterator
		FindMemberStruct *player = *it;
		raw->Add_Data(player->ObjectID);
		raw->Add_Data(player->Unknown04);
		raw->Add_Data(player->Unknown08);
		raw->Add_Data(player->Unknown0C);
	}
	return(raw);
}

int FindMemberPacketClass::Get_Data_Size()
{
	int size = sizeof(NumPlayers);
	for (std::list<FindMemberStruct *>::iterator it = PlayerList.begin(); it != PlayerList.end(); ++it) {  // NAME 2 builder: the loop iterator
		size += sizeof(FindMemberStruct);
	}
	return(size);
}

int FindMemberPacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "%s {NumPlayers=%d}", NumPlayers));
}


/*
**	Reconstruction notes (pkfindmember.cpp)
**
**	* The client's app\Packets\pkfindmember.cpp (its assert's __FILE__), 0x886580-0x886C40 (0x886C40 is the
**	  guarded static, 0xC416FC): FIND_MEMBER 83 written by hand (builder A-opus, 2026-10-27). The players are
**	  new'd 16-byte records in a std::list of pointers; the destructor's G_ASSERT is on line 39.
**	* Print passes NumPlayers where its format wants the name first (the client's own slip: four arguments).
**	* The object also holds std::list's out-of-line ~list body (0x886B60), erase (0x886BD0) and the
**	  iterator's post-increment (0x886C20).
**	* The destructor's delete loop steps with ++it and empties the list with clear(): the client's inline erase
**	  with its out-of-line it++ (0x886C20), with no dead read (DV1, run 2026-12-04; workflow.md §3.9's form).
*/
