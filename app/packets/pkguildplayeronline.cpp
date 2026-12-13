// Earth & Beyond client (reconstruction): app\packets\pkguildplayeronline.cpp. Notes at the end of the file.
#include "pkguildplayeronline.h"
#include <stdio.h>
#include "..\shared\auth_product.h"
GuildPlayerOnlineSectorPacket::GuildPlayerOnlineSectorPacket(__int64 player_id, const char *player_name, __int64 account_id) :
	PlayerID(player_id),
	PlayerName(player_name),
	AccountID(account_id)
{
}

GuildPlayerOnlineSectorPacket::GuildPlayerOnlineSectorPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&PlayerName);
	raw->Get_Data(&AccountID);
}

GuildPlayerOnlineSectorPacket::~GuildPlayerOnlineSectorPacket()
{
}

PacketClass *GuildPlayerOnlineSectorPacket::Encode()
{
	PacketClass *raw = new PacketClass(193, Get_Data_Size());
	raw->Add_Data(PlayerID);
	raw->Add_Data(PlayerName);
	raw->Add_Data(AccountID);
	return(raw);
}

int GuildPlayerOnlineSectorPacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(PlayerName) + sizeof(PlayerID) + sizeof(AccountID));
}

int GuildPlayerOnlineSectorPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char player_id[32];
	char account_id[32];
	return(_snprintf(buffer, len, "GuildPlayerOnline { PlayerID=%s PlayerName=%s AccountID=%s }", Unknown_8B44E0(PlayerID, player_id), PlayerName.c_str(), Unknown_8B44E0(PlayerID, account_id)));
}

GuildSimpleGuildSectorPacket::GuildSimpleGuildSectorPacket(int type, __int64 player_id, const char *optional_param) :
	Type(type),
	PlayerID(player_id),
	OptionalParam(optional_param)
{
}

GuildSimpleGuildSectorPacket::GuildSimpleGuildSectorPacket(PacketClass *raw)
{
	raw->Get_Data(&Type, sizeof(Type));
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&OptionalParam);
}

GuildSimpleGuildSectorPacket::~GuildSimpleGuildSectorPacket()
{
}

PacketClass *GuildSimpleGuildSectorPacket::Encode()
{
	PacketClass *raw = new PacketClass(203, Get_Data_Size());
	raw->Add_Data(&Type, sizeof(Type));
	raw->Add_Data(PlayerID);
	raw->Add_Data(OptionalParam);
	return(raw);
}

int GuildSimpleGuildSectorPacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(OptionalParam) + sizeof(Type) + sizeof(PlayerID));
}

int GuildSimpleGuildSectorPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];
	return(_snprintf(buffer, len, "GuildSimpleGuildSectorPacket {Type=%d PlayerID=%s OptionalParam=%s}", Type, Unknown_8B44E0(PlayerID, id), OptionalParam.c_str()));
}

GuildSimpleSectorGuildPacket::GuildSimpleSectorGuildPacket(int type, __int64 player_id, const char *optional_param) :
	Type(type),
	PlayerID(player_id),
	OptionalParam(optional_param)
{
}

GuildSimpleSectorGuildPacket::GuildSimpleSectorGuildPacket(PacketClass *raw)
{
	raw->Get_Data(&Type, sizeof(Type));
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&OptionalParam);
}

GuildSimpleSectorGuildPacket::~GuildSimpleSectorGuildPacket()
{
}

PacketClass *GuildSimpleSectorGuildPacket::Encode()
{
	PacketClass *raw = new PacketClass(206, Get_Data_Size());
	raw->Add_Data(&Type, sizeof(Type));
	raw->Add_Data(PlayerID);
	raw->Add_Data(OptionalParam);
	return(raw);
}

int GuildSimpleSectorGuildPacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(OptionalParam) + sizeof(Type) + sizeof(PlayerID));
}

int GuildSimpleSectorGuildPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];
	return(_snprintf(buffer, len, "GuildSimpleSectorGuildPacket {Type=%d PlayerID=%s OptionalParam=%s}", Type, Unknown_8B44E0(PlayerID, id), OptionalParam.c_str()));
}

GuildAdjustContribPacket::GuildAdjustContribPacket(__int64 player_id, int contrib, float amount) :
	PlayerID(player_id),
	Contrib(contrib),
	Amount(amount)
{
}

GuildAdjustContribPacket::GuildAdjustContribPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&Contrib, sizeof(Contrib));
	raw->Get_Data(&Amount, sizeof(Amount));
}

GuildAdjustContribPacket::~GuildAdjustContribPacket()
{
}

PacketClass *GuildAdjustContribPacket::Encode()
{
	PacketClass *raw = new PacketClass(194, Get_Data_Size());
	raw->Add_Data(PlayerID);
	raw->Add_Data(&Contrib, sizeof(Contrib));
	raw->Add_Data(&Amount, sizeof(Amount));
	return(raw);
}

int GuildAdjustContribPacket::Get_Data_Size()
{
	return(sizeof(PlayerID) + sizeof(Contrib) + sizeof(Amount));
}

int GuildAdjustContribPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];
	return(_snprintf(buffer, len, "GuildAdjustContrib {PlayerID=%s Contrib=%d Amount=%g}", Unknown_8B44E0(PlayerID, id), Contrib, Amount));
}

GuildBeginCreationPacket::GuildBeginCreationPacket(__int64 leader, const std::vector<__int64> &founders, const char *guild_name) :
	Leader(leader),
	Founders(founders),
	GuildName(guild_name)
{
}

GuildBeginCreationPacket::GuildBeginCreationPacket(PacketClass *raw)
{
	raw->Get_Data(&Leader);
	int count;
	raw->Get_Data(&count);
	for (int i = 0; i < count; i++) {
		__int64 founder;
		raw->Get_Data(&founder);
		Founders.push_back(founder);
	}
	raw->Get_Data(&GuildName);
}

GuildBeginCreationPacket::~GuildBeginCreationPacket()
{
}

PacketClass *GuildBeginCreationPacket::Encode()
{
	PacketClass *raw = new PacketClass(196, Get_Data_Size());
	raw->Add_Data(Leader);
	int count = Founders.size();
	raw->Add_Data(count);
	for (int i = 0; i < count; i++) {
		raw->Add_Data(Founders[i]);
	}
	raw->Add_Data(GuildName);
	return(raw);
}

int GuildBeginCreationPacket::Get_Data_Size()
{
	return(sizeof(Leader) + sizeof(int) + Founders.size() * sizeof(__int64) + PacketClass::Get_Size(GuildName));
}

int GuildBeginCreationPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];
	return(_snprintf(buffer, len, "GuildBeginCreation {Leader=%s Founders[%u] GuildName=%s}", Unknown_8B44E0(Leader, id), Founders.size(), GuildName.c_str()));
}

GuildLeaderAcceptSectorPacket::GuildLeaderAcceptSectorPacket(__int64 player_id, const char *guild_name, bool accept) :
	PlayerID(player_id),
	GuildName(guild_name),
	Accept(accept)
{
}

GuildLeaderAcceptSectorPacket::GuildLeaderAcceptSectorPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&GuildName);
	raw->Get_Data(&Accept, sizeof(Accept));
}

GuildLeaderAcceptSectorPacket::~GuildLeaderAcceptSectorPacket()
{
}

PacketClass *GuildLeaderAcceptSectorPacket::Encode()
{
	PacketClass *raw = new PacketClass(198, Get_Data_Size());
	raw->Add_Data(PlayerID);
	raw->Add_Data(GuildName);
	raw->Add_Data(&Accept, sizeof(Accept));
	return(raw);
}

int GuildLeaderAcceptSectorPacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(GuildName) + 9);
}

int GuildLeaderAcceptSectorPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];
	return(_snprintf(buffer, len, "GuildLeaderAcceptSector {PlayerID=%s GuildName=%s Accept=%s}", Unknown_8B44E0(PlayerID, id), GuildName.c_str(), Accept ? "true" : "false"));
}

GuildRecruitConfirmGuildPacket::GuildRecruitConfirmGuildPacket(__int64 player_id, const char *inviter_name, const char *guild_name) :
	PlayerID(player_id),
	InviterName(inviter_name),
	GuildName(guild_name)
{
}

GuildRecruitConfirmGuildPacket::GuildRecruitConfirmGuildPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&InviterName);
	raw->Get_Data(&GuildName);
}

GuildRecruitConfirmGuildPacket::~GuildRecruitConfirmGuildPacket()
{
}

PacketClass *GuildRecruitConfirmGuildPacket::Encode()
{
	PacketClass *raw = new PacketClass(199, Get_Data_Size());
	raw->Add_Data(PlayerID);
	raw->Add_Data(InviterName);
	raw->Add_Data(GuildName);
	return(raw);
}

int GuildRecruitConfirmGuildPacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(GuildName) + PacketClass::Get_Size(InviterName) + 8);
}

int GuildRecruitConfirmGuildPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];
	return(_snprintf(buffer, len, "GuildRecruitConfirmGuild {PlayerID=%s InviterName=%s GuildName=%s}", Unknown_8B44E0(PlayerID, id), InviterName.c_str(), GuildName.c_str()));
}

GuildRecruitAcceptSectorPacket::GuildRecruitAcceptSectorPacket(__int64 player_id, const char *inviter_name, const char *guild_name, bool accept) :
	PlayerID(player_id),
	InviterName(inviter_name),
	GuildName(guild_name),
	Accept(accept)
{
}

GuildRecruitAcceptSectorPacket::GuildRecruitAcceptSectorPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&InviterName);
	raw->Get_Data(&GuildName);
	raw->Get_Data(&Accept, sizeof(Accept));
}

GuildRecruitAcceptSectorPacket::~GuildRecruitAcceptSectorPacket()
{
}

PacketClass *GuildRecruitAcceptSectorPacket::Encode()
{
	PacketClass *raw = new PacketClass(202, Get_Data_Size());
	raw->Add_Data(PlayerID);
	raw->Add_Data(InviterName);
	raw->Add_Data(GuildName);
	raw->Add_Data(&Accept, sizeof(Accept));
	return(raw);
}

int GuildRecruitAcceptSectorPacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(GuildName) + PacketClass::Get_Size(InviterName) + 9);
}

int GuildRecruitAcceptSectorPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];
	return(_snprintf(buffer, len, "GuildRecruitAcceptSector {PlayerID=%s InviterName=%s GuildName=%s Accept=%s}", Unknown_8B44E0(PlayerID, id), InviterName.c_str(), GuildName.c_str(), Accept ? "true" : "false"));
}

GuildMessageGuildPacket::GuildMessageGuildPacket(__int64 player_id, int message_type, const char *other_name, const char *guild_name) :
	PlayerID(player_id),
	MessageType(message_type),
	OtherName(other_name),
	GuildName(guild_name)
{
}

GuildMessageGuildPacket::GuildMessageGuildPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&MessageType, sizeof(MessageType));
	raw->Get_Data(&OtherName);
	raw->Get_Data(&GuildName);
}

GuildMessageGuildPacket::~GuildMessageGuildPacket()
{
}

PacketClass *GuildMessageGuildPacket::Encode()
{
	PacketClass *raw = new PacketClass(207, Get_Data_Size());
	raw->Add_Data(PlayerID);
	raw->Add_Data(&MessageType, sizeof(MessageType));
	raw->Add_Data(OtherName);
	raw->Add_Data(GuildName);
	return(raw);
}

int GuildMessageGuildPacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(GuildName) + PacketClass::Get_Size(OtherName) + 12);
}

int GuildMessageGuildPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];
	return(_snprintf(buffer, len, "GuildMessageGuild {PlayerID=%s MessageType=%d OtherName=%s GuildName=%s}", Unknown_8B44E0(PlayerID, id), MessageType, OtherName.c_str(), GuildName.c_str()));
}

GuildStatusUpdatePacket::GuildStatusUpdatePacket(__int64 player_id, int unknown18, const char *rank_name, Vector3 same_guild_tag_color, Vector3 other_guild_tag_color, const char *new_guild_name) :
	PlayerID(player_id),
	Unknown18(unknown18),
	RankName(rank_name),
	SameGuildTagColor(same_guild_tag_color),
	OtherGuildTagColor(other_guild_tag_color),
	NewGuildName(new_guild_name)
{
}

GuildStatusUpdatePacket::GuildStatusUpdatePacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&Unknown18, sizeof(Unknown18));
	raw->Get_Data(&RankName);
	raw->Get_Data(&SameGuildTagColor, sizeof(SameGuildTagColor));
	raw->Get_Data(&OtherGuildTagColor, sizeof(OtherGuildTagColor));
	raw->Get_Data(&NewGuildName);
}

GuildStatusUpdatePacket::~GuildStatusUpdatePacket()
{
}

PacketClass *GuildStatusUpdatePacket::Encode()
{
	PacketClass *raw = new PacketClass(195, Get_Data_Size());	// NAME 2 builder
	raw->Add_Data(PlayerID);
	raw->Add_Data(&Unknown18, sizeof(Unknown18));
	raw->Add_Data(RankName);
	raw->Add_Data(&SameGuildTagColor, sizeof(SameGuildTagColor));
	raw->Add_Data(&OtherGuildTagColor, sizeof(OtherGuildTagColor));
	raw->Add_Data(NewGuildName);
	return(raw);
}

int GuildStatusUpdatePacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(NewGuildName) + PacketClass::Get_Size(RankName) + 36);
}

int GuildStatusUpdatePacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];	// NAME 2 builder
	return(_snprintf(buffer, len, "GuildStatusUpdate {PlayerID=%s RankName='%s' SameGuildTagColor=(%g,%g,%g) OtherGuildTagColor=(%g,%g,%g) NewGuildName='%s'}",
		Unknown_8B44E0(PlayerID, id), RankName.c_str(),
		SameGuildTagColor.X, SameGuildTagColor.Y, SameGuildTagColor.Z,
		OtherGuildTagColor.X, OtherGuildTagColor.Y, OtherGuildTagColor.Z, NewGuildName.c_str()));
}

GuildPermissionsPacket::GuildPermissionsPacket(__int64 player_id, Unknown_GuildPermissionsEnum unknown18, int unknown1c, int unknown20, int unknown24) :
	PlayerID(player_id),
	Unknown18(unknown18),
	Unknown1C(unknown1c),
	Unknown20(unknown20),
	Unknown24(unknown24)
{
}

GuildPermissionsPacket::GuildPermissionsPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	int value;
	raw->Get_Data(&value);
	Unknown18 = (Unknown_GuildPermissionsEnum)value;
	raw->Get_Data(&Unknown1C);
	raw->Get_Data(&Unknown20);
	raw->Get_Data(&Unknown24);
}

GuildPermissionsPacket::~GuildPermissionsPacket()
{
}

PacketClass *GuildPermissionsPacket::Encode()
{
	PacketClass *raw = new PacketClass(209, Get_Data_Size());
	raw->Add_Data(PlayerID);
	int value = Unknown18;
	raw->Add_Data(value);
	raw->Add_Data(Unknown1C);
	raw->Add_Data(Unknown20);
	raw->Add_Data(Unknown24);
	return(raw);
}

int GuildPermissionsPacket::Get_Data_Size()
{
	return(sizeof(PlayerID) + sizeof(int) + sizeof(Unknown1C) + sizeof(Unknown20) + sizeof(Unknown24));
}

int GuildPermissionsPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];
	return(_snprintf(buffer, len, "GuildPermissionsPacket {PlayerID=%s}", Unknown_8B44E0(PlayerID, id)));
}

GuildRankNamesRequestSectorPacket::GuildRankNamesRequestSectorPacket(__int64 player_id) :
	PlayerID(player_id)
{
}

GuildRankNamesRequestSectorPacket::GuildRankNamesRequestSectorPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
}

PacketClass *GuildRankNamesRequestSectorPacket::Encode()
{
	PacketClass *raw = new PacketClass(214, Get_Data_Size());	// NAME 2 builder
	raw->Add_Data(PlayerID);
	return(raw);
}

int GuildRankNamesRequestSectorPacket::Get_Data_Size()
{
	return(sizeof(PlayerID));
}

int GuildRankNamesRequestSectorPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];	// NAME 2 builder
	return(_snprintf(buffer, len, "GuildRankNamesRequestSector {PlayerID=%s}", Unknown_8B44E0(PlayerID, id)));
}

GuildRankNamesGuildPacket::GuildRankNamesGuildPacket(__int64 player_id, const std::vector<RankNamesStruct> &ranks) :	// NAME 2 builder
	PlayerID(player_id),
	Ranks(ranks)
{
}

GuildRankNamesGuildPacket::GuildRankNamesGuildPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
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

PacketClass *GuildRankNamesGuildPacket::Encode()
{
	PacketClass *raw = new PacketClass(213, Get_Data_Size());
	raw->Add_Data(PlayerID);
	int count = Ranks.size();
	raw->Add_Data(count);
	for (std::vector<RankNamesStruct>::iterator it = Ranks.begin(); it != Ranks.end(); ++it) {	// NAME 2 builder
		raw->Add_String(it->Name.c_str());
		raw->Add_Data(it->Rank);
	}
	return(raw);
}

int GuildRankNamesGuildPacket::Get_Data_Size()
{
	int size = sizeof(PlayerID) + sizeof(int);
	for (std::vector<RankNamesStruct>::iterator it = Ranks.begin(); it != Ranks.end(); ++it) {	// NAME 2 builder
		size += sizeof(it->Rank) + PacketClass::Get_Size(it->Name.c_str());
	}
	return(size);
}

int GuildRankNamesGuildPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];
	return(_snprintf(buffer, len, "GuildRankNamesGuild {PlayerID=%s}", Unknown_8B44E0(PlayerID, id)));
}

void GuildRankNamesGuildPacket::Add_Rank_Name(const std::string &name, int rank)  // NAME 5 thunk probable [name 2, rank 2]
{
	RankNamesStruct entry;	// NAME 2 builder
	entry.Name = name;
	entry.Rank = rank;
	Ranks.push_back(entry);
}

GuildGMRenameConfirmGuildPacket::GuildGMRenameConfirmGuildPacket(__int64 player_id, const char *old_guild_name, const char *new_guild_name) :
	PlayerID(player_id),
	OldGuildName(old_guild_name),
	NewGuildName(new_guild_name)
{
}

GuildGMRenameConfirmGuildPacket::GuildGMRenameConfirmGuildPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&OldGuildName);
	raw->Get_Data(&NewGuildName);
}

GuildGMRenameConfirmGuildPacket::~GuildGMRenameConfirmGuildPacket()
{
}

PacketClass *GuildGMRenameConfirmGuildPacket::Encode()
{
	PacketClass *raw = new PacketClass(215, Get_Data_Size());
	raw->Add_Data(PlayerID);
	raw->Add_Data(OldGuildName);
	raw->Add_Data(NewGuildName);
	return(raw);
}

int GuildGMRenameConfirmGuildPacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(NewGuildName) + PacketClass::Get_Size(OldGuildName) + sizeof(PlayerID));
}

int GuildGMRenameConfirmGuildPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];
	return(_snprintf(buffer, len, "GuildGMRenameConfirmGuild {PlayerID=%s OldGuildName=%s NewGuildName=%s}", Unknown_8B44E0(PlayerID, id), OldGuildName.c_str(), NewGuildName.c_str()));
}

GuildGMRenameAcceptSectorPacket::GuildGMRenameAcceptSectorPacket(__int64 player_id, const char *old_guild_name, const char *new_guild_name) :
	PlayerID(player_id),
	OldGuildName(old_guild_name),
	NewGuildName(new_guild_name)
{
}

GuildGMRenameAcceptSectorPacket::GuildGMRenameAcceptSectorPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&OldGuildName);
	raw->Get_Data(&NewGuildName);
}

GuildGMRenameAcceptSectorPacket::~GuildGMRenameAcceptSectorPacket()
{
}

PacketClass *GuildGMRenameAcceptSectorPacket::Encode()
{
	PacketClass *raw = new PacketClass(217, Get_Data_Size());
	raw->Add_Data(PlayerID);
	raw->Add_Data(OldGuildName);
	raw->Add_Data(NewGuildName);
	return(raw);
}

int GuildGMRenameAcceptSectorPacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(NewGuildName) + PacketClass::Get_Size(OldGuildName) + sizeof(PlayerID));
}

int GuildGMRenameAcceptSectorPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char id[32];
	return(_snprintf(buffer, len, "GuildGMRenameAcceptSector {PlayerID=%s OldGuildName=%s NewGuildName=%s}", Unknown_8B44E0(PlayerID, id), OldGuildName.c_str(), NewGuildName.c_str()));
}

GuildDeletePlayerPacket::GuildDeletePlayerPacket(__int64 player_id, int slot, const char *account_name, __int64 account_id) :
	PlayerID(player_id),
	Slot(slot),
	AccountID(account_id)
{
	Safe_Strncpy(AccountName, sizeof(AccountName), account_name);
}

GuildDeletePlayerPacket::GuildDeletePlayerPacket(PacketClass *raw)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&Slot);
	raw->Get_Data(AccountName, sizeof(AccountName));
	raw->Get_Data(&AccountID);
}

GuildDeletePlayerPacket::~GuildDeletePlayerPacket()
{
}

PacketClass *GuildDeletePlayerPacket::Encode()
{
	PacketClass *raw = new PacketClass(218, Get_Data_Size());
	raw->Add_Data(PlayerID);
	raw->Add_Data(Slot);
	raw->Add_Data(AccountName, sizeof(AccountName));
	raw->Add_Data(AccountID);
	return(raw);
}

int GuildDeletePlayerPacket::Get_Data_Size()
{
	return(sizeof(PlayerID) + sizeof(Slot) + sizeof(AccountName) + sizeof(AccountID));
}

int GuildDeletePlayerPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char player_id[32];
	char account_id[32];
	return(_snprintf(buffer, len, "GuildDeletePlayer { PlayerID=%s Slot=%d AccountName=%s AccountID=%s }", Unknown_8B44E0(PlayerID, player_id), Slot, AccountName, Unknown_8B44E0(AccountID, account_id)));
}

GuildPlayerInfoDeletedPacket::GuildPlayerInfoDeletedPacket(__int64 player_id, int slot, const char *account_name, __int64 account_id) :
	PlayerID(player_id),
	Slot(slot),
	AccountID(account_id),
	Unknown68(0),
	Unknown6C(0)
{
	Safe_Strncpy(AccountName, sizeof(AccountName), account_name);
}

GuildPlayerInfoDeletedPacket::GuildPlayerInfoDeletedPacket(PacketClass *raw) :
	Unknown68(0),
	Unknown6C(0)
{
	raw->Get_Data(&PlayerID);
	raw->Get_Data(&Slot);
	raw->Get_Data(AccountName, sizeof(AccountName));
	raw->Get_Data(&AccountID);
}

GuildPlayerInfoDeletedPacket::~GuildPlayerInfoDeletedPacket()
{
}

PacketClass *GuildPlayerInfoDeletedPacket::Encode()
{
	PacketClass *raw = new PacketClass(219, Get_Data_Size());
	raw->Add_Data(PlayerID);
	raw->Add_Data(Slot);
	raw->Add_Data(AccountName, sizeof(AccountName));
	raw->Add_Data(AccountID);
	return(raw);
}

int GuildPlayerInfoDeletedPacket::Get_Data_Size()
{
	return(sizeof(PlayerID) + sizeof(Slot) + sizeof(AccountName) + sizeof(AccountID));
}

int GuildPlayerInfoDeletedPacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char player_id[32];
	char account_id[32];
	return(_snprintf(buffer, len, "GuildPlayerInfoDeleted { PlayerID=%s Slot=%d AccountName=%s AccountID=%s }", Unknown_8B44E0(PlayerID, player_id), Slot, AccountName, Unknown_8B44E0(AccountID, account_id)));
}

GuildDeductFeePacket::GuildDeductFeePacket(__int64 player_id, const MoneyType &num_credits, const char *description) :	// NAME 2 builder [player_id 2, num_credits 2, description 2]
	PlayerID(player_id),
	NumCredits(num_credits),
	Description(description)
{
}

GuildDeductFeePacket::GuildDeductFeePacket(PacketClass *raw) :
	PlayerID(0),
	NumCredits(),
	Description("")
{
	raw->Get_Data(&PlayerID);
	MoneyPacketDataClass money(&NumCredits);
	raw->Get_Data(money);
	raw->Get_Data(&Description);
}

GuildDeductFeePacket::~GuildDeductFeePacket()
{
}

PacketClass *GuildDeductFeePacket::Encode()
{
	PacketClass *raw = new PacketClass(220, Get_Data_Size());
	raw->Add_Data(PlayerID);
	MoneyPacketDataClass money(&NumCredits);
	raw->Add_Data(money);
	raw->Add_Data(Description);
	return(raw);
}

int GuildDeductFeePacket::Get_Data_Size()
{
	return(PacketClass::Get_Size(Description) + sizeof(PlayerID) + MoneyPacketDataClass(&NumCredits).Get_Encoded_Size());
}

int GuildDeductFeePacket::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	char player_id[32];
	return(_snprintf(buffer, len, "GuildDeductFeePacket { PlayerID=%s NumCredits=%s Description=%s }", Unknown_8B44E0(PlayerID, player_id), NumCredits.Amount_As_Text(false).c_str(), Description.c_str()));
}


/*
**	Reconstruction notes (pkguildplayeronline.cpp)
**
**	* Client 0x88EC70-0x894390 (0x88EC40 is the previous object's guarded static, 0xC416FC; this one's
**	  is 0x894390): the guild packets 193-220 not in pkguildranknamesrequestclient.cpp. MessageCount by hand
**	  (builder P4, 2026-10-27); each class's value constructor comes first, then the raw one.
**	* The file name is provisional (no assert names it).
**	* Opcode 220 written by hand (builder P5, 2026-10-27): NumCredits goes through the packet-data wrapper
**	  MoneyPacketDataClass (pkunknown_873a00.cpp, vtable 0xB0ADC4) and Print through money.cpp's 0x4F00C0.
*/
