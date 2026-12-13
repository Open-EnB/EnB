// Earth & Beyond client (reconstruction): app\packets\pkguildranknamesrequestclient.cpp. Notes at the end of the file.
#include "pkguildranknamesrequestclient.h"
#include <stdio.h>


GuildSimpleSectorClientPacket::GuildSimpleSectorClientPacket(int type, const char *optional_param) :
	Type(type),
	OptionalParam(optional_param)
{
}

GuildSimpleSectorClientPacket::GuildSimpleSectorClientPacket(PacketClass *raw)
{
	raw->Get_Data(&Type, sizeof(Type));
	raw->Get_Data(&OptionalParam);
}

GuildSimpleSectorClientPacket::~GuildSimpleSectorClientPacket()
{
}

PacketClass *GuildSimpleSectorClientPacket::Encode()
{
	PacketClass *raw = new PacketClass(204, Get_Data_Size());
	raw->Add_Data(&Type, sizeof(Type));
	raw->Add_Data(OptionalParam);
	return(raw);
}

int GuildSimpleSectorClientPacket::Get_Data_Size()
{
	return(sizeof(Type) + PacketClass::Get_Size(OptionalParam));
}

int GuildSimpleSectorClientPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "GuildSimpleSectorClientPacket {Type=%d OptionalParam=%s}", Type, OptionalParam.c_str()));
}

GuildSimpleClientSectorPacket::GuildSimpleClientSectorPacket(int type, int player_id, const char *optional_param) : Type(type), PlayerID(player_id), OptionalParam(optional_param)
{
}

GuildSimpleClientSectorPacket::GuildSimpleClientSectorPacket(PacketClass *raw)
{
	raw->Get_Data(&Type, sizeof(Type));
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&OptionalParam);
}

GuildSimpleClientSectorPacket::~GuildSimpleClientSectorPacket()
{
}

PacketClass *GuildSimpleClientSectorPacket::Encode()
{
	PacketClass *raw = new PacketClass(205, Get_Data_Size());
	raw->Add_Data(&Type, sizeof(Type));
	raw->Add_Data(PlayerID);
	raw->Add_Data(OptionalParam);
	return(raw);
}

int GuildSimpleClientSectorPacket::Get_Data_Size()
{
	return(sizeof(Type) + sizeof(PlayerID) + PacketClass::Get_Size(OptionalParam));
}

int GuildSimpleClientSectorPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "GuildSimpleClientSectorPacket {Type=%d PlayerID=%d OptionalParam=%s}", Type, PlayerID, OptionalParam.c_str()));
}

GuildLeaderAcceptClientPacket::GuildLeaderAcceptClientPacket(int player_id, const char *guild_name, bool accept) : PlayerID(player_id), GuildName(guild_name)
{
	Accept = accept;
}

GuildLeaderAcceptClientPacket::GuildLeaderAcceptClientPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&GuildName);
	raw->Get_Data(&Accept, sizeof(Accept));
}

GuildLeaderAcceptClientPacket::~GuildLeaderAcceptClientPacket()
{
}

PacketClass *GuildLeaderAcceptClientPacket::Encode()
{
	PacketClass *raw = new PacketClass(197, Get_Data_Size());
	raw->Add_Data(PlayerID);
	raw->Add_Data(GuildName);
	raw->Add_Data(&Accept, sizeof(Accept));
	return(raw);
}

int GuildLeaderAcceptClientPacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(GuildName) + sizeof(PlayerID) + sizeof(Accept));
}

int GuildLeaderAcceptClientPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "GuildLeaderAcceptClient {PlayerID=%d GuildName=%s Accept=%s}", PlayerID, GuildName.c_str(), Accept ? "true" : "false"));
}

GuildRecruitConfirmSectorPacket::GuildRecruitConfirmSectorPacket(const char *inviter_name, const char *guild_name) : InviterName(inviter_name), GuildName(guild_name)
{
}

GuildRecruitConfirmSectorPacket::GuildRecruitConfirmSectorPacket(PacketClass *raw)
{
	raw->Get_Data(&InviterName);
	raw->Get_Data(&GuildName);
}

GuildRecruitConfirmSectorPacket::~GuildRecruitConfirmSectorPacket()
{
}

PacketClass *GuildRecruitConfirmSectorPacket::Encode()
{
	PacketClass *raw = new PacketClass(200, Get_Data_Size());
	raw->Add_Data(InviterName);
	raw->Add_Data(GuildName);
	return(raw);
}

int GuildRecruitConfirmSectorPacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(InviterName) + PacketClass::Get_Size(GuildName));
}

int GuildRecruitConfirmSectorPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "GuildRecruitConfirmSector {InviterName=%s GuildName=%s}", InviterName.c_str(), GuildName.c_str()));
}

GuildRecruitAcceptClientPacket::GuildRecruitAcceptClientPacket(int player_id, bool accept) : PlayerID(player_id), Accept(accept)
{
}

GuildRecruitAcceptClientPacket::GuildRecruitAcceptClientPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&Accept, sizeof(Accept));
}

GuildRecruitAcceptClientPacket::~GuildRecruitAcceptClientPacket()
{
}

PacketClass *GuildRecruitAcceptClientPacket::Encode()
{
	PacketClass *raw = new PacketClass(201, Get_Data_Size());
	raw->Add_Data(PlayerID);
	raw->Add_Data(&Accept, sizeof(Accept));
	return(raw);
}

int GuildRecruitAcceptClientPacket::Get_Data_Size()
{
	return(sizeof(PlayerID) + sizeof(Accept));
}

int GuildRecruitAcceptClientPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "GuildRecruitAcceptClient {PlayerID=%d Accept=%s}", PlayerID, Accept ? "true" : "false"));
}

GuildMessageSectorPacket::GuildMessageSectorPacket(int message_type, const char *other_name, const char *guild_name) : MessageType(message_type), OtherName(other_name), GuildName(guild_name)
{
}

GuildMessageSectorPacket::GuildMessageSectorPacket(PacketClass *raw)
{
	raw->Get_Data(&MessageType, sizeof(MessageType));
	raw->Get_Data(&OtherName);
	raw->Get_Data(&GuildName);
}

GuildMessageSectorPacket::~GuildMessageSectorPacket()
{
}

PacketClass *GuildMessageSectorPacket::Encode()
{
	PacketClass *raw = new PacketClass(208, Get_Data_Size());
	raw->Add_Data(&MessageType, sizeof(MessageType));
	raw->Add_Data(OtherName);
	raw->Add_Data(GuildName);
	return(raw);
}

int GuildMessageSectorPacket::Get_Data_Size()
{
	return(sizeof(MessageType) + PacketClass::Get_Size(OtherName) + PacketClass::Get_Size(GuildName));
}

int GuildMessageSectorPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "GuildMessageSector {MessageType=%d OtherName=%s GuildName=%s}", MessageType, OtherName.c_str(), GuildName.c_str()));
}

GuildPlayerPermissionsPacket::GuildPlayerPermissionsPacket(GuildPermissionEnum unknown0c, int unknown10, int unknown14, int unknown18) : Unknown0C(unknown0c), Unknown10(unknown10), Unknown14(unknown14), Unknown18(unknown18)
{
}

GuildPlayerPermissionsPacket::GuildPlayerPermissionsPacket(PacketClass *raw)
{
	int value;
	raw->Get_Data(&value);
	Unknown0C = (GuildPermissionEnum)value;
	raw->Get_Data(&Unknown10);
	raw->Get_Data(&Unknown14);
	raw->Get_Data(&Unknown18);
}

GuildPlayerPermissionsPacket::~GuildPlayerPermissionsPacket()
{
}

PacketClass *GuildPlayerPermissionsPacket::Encode()
{
	PacketClass *raw = new PacketClass(210, Get_Data_Size());
	int value = Unknown0C;
	raw->Add_Data(value);
	raw->Add_Data(Unknown10);
	raw->Add_Data(Unknown14);
	raw->Add_Data(Unknown18);
	return(raw);
}

int GuildPlayerPermissionsPacket::Get_Data_Size()
{
	return(sizeof(int) + sizeof(Unknown10) + sizeof(Unknown14) + sizeof(Unknown18));
}

int GuildPlayerPermissionsPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "GuildPlayerPermissionsPacket {Permissions}"));
}

GuildRankNamesRequestClientPacket::GuildRankNamesRequestClientPacket(int player_id) : PlayerID(player_id)
{
}

GuildRankNamesRequestClientPacket::GuildRankNamesRequestClientPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
}

PacketClass *GuildRankNamesRequestClientPacket::Encode()
{
	PacketClass *raw = new PacketClass(212, Get_Data_Size());
	raw->Add_Data(PlayerID);
	return(raw);
}

int GuildRankNamesRequestClientPacket::Get_Data_Size()
{
	return(sizeof(PlayerID));
}

int GuildRankNamesRequestClientPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "GuildRankNamesRequestClient {PlayerID=%d}", PlayerID));
}

GuildRankNamesSectorPacket::GuildRankNamesSectorPacket(const std::vector<RankNamesStruct> &ranks) : Ranks(ranks)
{
}

GuildRankNamesSectorPacket::GuildRankNamesSectorPacket(PacketClass *raw)
{
	int count = 0;
	raw->Get_Data(&count);
	for (int i = 0; i < count; i++) {
		char *name = raw->Get_String();
		int rank = 0;
		raw->Get_Data(&rank);
		Add_Rank_Name(name, rank);
		delete [] name;
	}
}

PacketClass *GuildRankNamesSectorPacket::Encode()
{
	PacketClass *raw = new PacketClass(211, Get_Data_Size());
	int count = Ranks.size();
	raw->Add_Data(count);
	for (std::vector<RankNamesStruct>::iterator it = Ranks.begin(); it != Ranks.end(); ++it) {	// NAME 2 builder
		raw->Add_String(it->Name.c_str());
		raw->Add_Data(it->Rank);
	}
	return(raw);
}

int GuildRankNamesSectorPacket::Get_Data_Size()
{
	int size = sizeof(int);
	for (std::vector<RankNamesStruct>::iterator it = Ranks.begin(); it != Ranks.end(); ++it) {	// NAME 2 builder
		size += sizeof(it->Rank) + PacketClass::Get_Size(it->Name.c_str());
	}
	return(size);
}

int GuildRankNamesSectorPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "GuildRankNamesSector {}"));
}

void GuildRankNamesSectorPacket::Add_Rank_Name(const std::string &name, int rank)  // NAME 5 thunk probable [name 2, rank 2]
{
	RankNamesStruct entry;	// NAME 2 builder
	entry.Name = name;
	entry.Rank = rank;
	Ranks.push_back(entry);
}

GuildGMRenameConfirmSectorPacket::GuildGMRenameConfirmSectorPacket(const char *old_guild_name, const char *new_guild_name) : OldGuildName(old_guild_name), NewGuildName(new_guild_name)
{
}

GuildGMRenameConfirmSectorPacket::GuildGMRenameConfirmSectorPacket(PacketClass *raw)
{
	raw->Get_Data(&OldGuildName);
	raw->Get_Data(&NewGuildName);
}

GuildGMRenameConfirmSectorPacket::~GuildGMRenameConfirmSectorPacket()
{
}

PacketClass *GuildGMRenameConfirmSectorPacket::Encode()
{
	PacketClass *raw = new PacketClass(216, Get_Data_Size());
	raw->Add_Data(OldGuildName);
	raw->Add_Data(NewGuildName);
	return(raw);
}

int GuildGMRenameConfirmSectorPacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(OldGuildName) + PacketClass::Get_Size(NewGuildName));
}

int GuildGMRenameConfirmSectorPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	return(_snprintf(buffer, len, "GuildGMRenameConfirmSector {OldGuildName=%s NewGuildName=%s}", OldGuildName.c_str(), NewGuildName.c_str()));
}


/*
**	Reconstruction notes (pkguildranknamesrequestclient.cpp)
**
**	* Client 0x88BD40-0x88EC40 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). Drafted from the client by the packet decoder (tools/re/pkdecode.py,
**	  pkemit.py): members from the raw message's Get / Build's Add (sizes) and Print (types,
**	  names: 'Name=%d'), the constructors' stores in the initialiser list.
**	* The file name is provisional (provisional, pk + its first named class's name).
**
**	* The constructors from fields (0x88C960, 0x88D0A0, 0x88DA60, 0x88E370) have no caller in the client.
**	  The destructors 0x88BF90, 0x88CC40, 0x88D390, 0x88E650 are written out (empty): the implicit ones
**	  compiled 6 bytes shorter than the client's.
*/
