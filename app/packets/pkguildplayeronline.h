// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkguildplayeronline.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x88EC70-0x894390 (opcode 193, 194, 195, 196, 198, 199, 202, 203, 206, 207, 209, 213, 214, 215, 217, 218, 219).
**
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGUILDPLAYERONLINE_H  // NAME 1 [pkguildplayeronline]: provisional, pk + its first class's name
#define PKGUILDPLAYERONLINE_H

#include "pk.h"
#include "vector3.h"
#include "pknotelist.h"
#include "pkguildranknamesrequestclient.h"
#include "pkunknown_873a00.h"
#include <string>
#include <vector>

#include "..\shared\unknown_8b4560.h"

// GuildPermissions' second field (read and sent through an int)
enum Unknown_GuildPermissionsEnum  // NAME 1: neutral placeholder (D10)
{
	UNKNOWN_GUILDPERMISSIONS_0	// NAME 1: neutral placeholder (D10)
};

// opcode 193 (0x00C1, ?): vtable 0xB0AA64, constructor 0x88EE20, 0x30 bytes
class GuildPlayerOnlineSectorPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildPlayerOnlineSectorPacket(__int64 player_id, const char *player_name, __int64 account_id);	// 0x88EC70
	GuildPlayerOnlineSectorPacket(PacketClass *raw);	// 0x88EE20
	virtual ~GuildPlayerOnlineSectorPacket();	// +0x00 0x88EDF0 / 0x88EEF0
	virtual PacketClass *Encode();	// +0x04 0x88EF60  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8692A0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x88F030
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88F050 (its AccountID= shows PlayerID, as the client's)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	std::string PlayerName;	// +0x18  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'PlayerName='
	__int64 AccountID;	// +0x28  // NAME 2 gen: the client's Print text 'AccountID='
};

// opcode 195 (0x00C3, ?): vtable 0xB0AC14, constructor 0x891A20, 0x58 bytes
class GuildStatusUpdatePacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildStatusUpdatePacket(__int64 player_id, int unknown18, const char *rank_name, Vector3 same_guild_tag_color, Vector3 other_guild_tag_color, const char *new_guild_name);	// 0x8917D0  // NAME 5 thunk A [player_id 2, unknown18 1, rank_name 2, same_guild_tag_color 2, other_guild_tag_color 2, new_guild_name 2]
	GuildStatusUpdatePacket(PacketClass *raw);	// 0x891A20  // NAME 5 thunk A [raw 2]
	virtual ~GuildStatusUpdatePacket();	// +0x00 0x8919F0 / 0x891B30  // NAME 5 thunk A
	virtual PacketClass *Encode();	// +0x04 0x891BD0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869150 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x891CE0  // NAME 5 thunk confirmed
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x891D20  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	int Unknown18;	// +0x18 (4 bytes as they are; not printed)
	std::string RankName;	// +0x1C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'RankName='
	Vector3 SameGuildTagColor;	// +0x2C (12 bytes as they are)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'SameGuildTagColor='
	Vector3 OtherGuildTagColor;	// +0x38 (12 bytes as they are)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'OtherGuildTagColor='
	std::string NewGuildName;	// +0x44  // NAME 2 gen: the client's Print text 'NewGuildName='
};

// opcode 203 (0x00CB, ?): vtable 0xB0AA94, constructor 0x88F280, 0x28 bytes
class GuildSimpleGuildSectorPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildSimpleGuildSectorPacket(int type, __int64 player_id, const char *optional_param);	// 0x88F0E0
	GuildSimpleGuildSectorPacket(PacketClass *raw);	// 0x88F280
	virtual ~GuildSimpleGuildSectorPacket();	// +0x00 0x88F250 / 0x88F350
	virtual PacketClass *Encode();	// +0x04 0x88F3C0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868F40 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x88F490
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88F4B0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Type;	// +0x0C (4 bytes as they are)  // NAME 2 gen: the client's Print text 'Type='
	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	std::string OptionalParam;	// +0x18  // NAME 2 gen: the client's Print text 'OptionalParam='
};

// opcode 206 (0x00CE, ?): vtable 0xB0AAC4, constructor 0x88F6C0, 0x28 bytes
class GuildSimpleSectorGuildPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildSimpleSectorGuildPacket(int type, __int64 player_id, const char *optional_param);	// 0x88F520
	GuildSimpleSectorGuildPacket(PacketClass *raw);	// 0x88F6C0
	virtual ~GuildSimpleSectorGuildPacket();	// +0x00 0x88F690 / 0x88F790
	virtual PacketClass *Encode();	// +0x04 0x88F800  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868FA0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x88F8D0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88F8F0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Type;	// +0x0C (4 bytes as they are)  // NAME 2 gen: the client's Print text 'Type='
	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	std::string OptionalParam;	// +0x18  // NAME 2 gen: the client's Print text 'OptionalParam='
};

// opcode 194 (0x00C2, ?): vtable 0xB0AAF4, constructor 0x88FA00, 0x20 bytes
class GuildAdjustContribPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildAdjustContribPacket(__int64 player_id, int contrib, float amount);	// 0x88F960
	GuildAdjustContribPacket(PacketClass *raw);	// 0x88FA00
	virtual ~GuildAdjustContribPacket();	// NAME 5 thunk A
	virtual PacketClass *Encode();	// +0x04 0x88FAE0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868FD0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x88FBC0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88FBE0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	int Contrib;	// +0x18 (4 bytes as they are)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Contrib='
	float Amount;	// +0x1C (4 bytes as they are)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Amount='
};

// opcode 196 (0x00C4, ?): vtable 0xB0AB24, constructor 0x88FE40, 0x38 bytes
class GuildBeginCreationPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildBeginCreationPacket(__int64 leader, const std::vector<__int64> &founders, const char *guild_name);	// 0x88FC30
	GuildBeginCreationPacket(PacketClass *raw);	// 0x88FE40
	virtual ~GuildBeginCreationPacket();	// +0x00 0x88FE10 / 0x890130
	virtual PacketClass *Encode();	// +0x04 0x8901B0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869000 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8902D0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x890320  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 Leader;	// +0x10  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Leader='
	std::vector<__int64> Founders;	// +0x18 (a network-order count, then each)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Founders['
	std::string GuildName;	// +0x28  // NAME 2 gen: the client's Print text 'GuildName='
};

// opcode 198 (0x00C6, ?): vtable 0xB0AB54, constructor 0x890540, 0x30 bytes
class GuildLeaderAcceptSectorPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildLeaderAcceptSectorPacket(__int64 player_id, const char *guild_name, bool accept);	// 0x8903A0
	GuildLeaderAcceptSectorPacket(PacketClass *raw);	// 0x890540
	virtual ~GuildLeaderAcceptSectorPacket();	// +0x00 0x890510 / 0x890610
	virtual PacketClass *Encode();	// +0x04 0x890680  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869060 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x890750
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x890770  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	std::string GuildName;	// +0x18  // NAME 2 gen: the client's Print text 'GuildName='
	bool Accept;	// +0x28 (1 byte as it is)  // NAME 2 gen: the client's Print text 'Accept='
};

// opcode 199 (0x00C7, ?): vtable 0xB0AB84, constructor 0x890A00, 0x38 bytes
class GuildRecruitConfirmGuildPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildRecruitConfirmGuildPacket(__int64 player_id, const char *inviter_name, const char *guild_name);	// 0x8907F0
	GuildRecruitConfirmGuildPacket(PacketClass *raw);	// 0x890A00
	virtual ~GuildRecruitConfirmGuildPacket();	// +0x00 0x8909D0 / 0x890AE0
	virtual PacketClass *Encode();	// +0x04 0x890B80  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869090 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x890C50
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x890C90  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	std::string InviterName;	// +0x18  // NAME 2 gen: the client's Print text 'InviterName='
	std::string GuildName;	// +0x28  // NAME 2 gen: the client's Print text 'GuildName='
};

// opcode 202 (0x00CA, ?): vtable 0xB0ABB4, constructor 0x890F30, 0x40 bytes
class GuildRecruitAcceptSectorPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildRecruitAcceptSectorPacket(__int64 player_id, const char *inviter_name, const char *guild_name, bool accept);	// 0x890D00
	GuildRecruitAcceptSectorPacket(PacketClass *raw);	// 0x890F30
	virtual ~GuildRecruitAcceptSectorPacket();	// +0x00 0x890F00 / 0x891020
	virtual PacketClass *Encode();	// +0x04 0x8910C0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8690F0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8911A0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8911E0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	std::string InviterName;	// +0x18  // NAME 2 gen: the client's Print text 'InviterName='
	std::string GuildName;	// +0x28  // NAME 2 gen: the client's Print text 'GuildName='
	bool Accept;	// +0x38 (1 byte as it is)  // NAME 2 gen: the client's Print text 'Accept='
};

// opcode 207 (0x00CF, ?): vtable 0xB0ABE4, constructor 0x8914A0, 0x40 bytes
class GuildMessageGuildPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildMessageGuildPacket(__int64 player_id, int message_type, const char *other_name, const char *guild_name);	// 0x891270
	GuildMessageGuildPacket(PacketClass *raw);	// 0x8914A0
	virtual ~GuildMessageGuildPacket();	// +0x00 0x891470 / 0x891590
	virtual PacketClass *Encode();	// +0x04 0x891630  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869120 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x891710
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x891750  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	int MessageType;	// +0x18 (4 bytes as they are)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'MessageType='
	std::string OtherName;	// +0x1C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'OtherName='
	std::string GuildName;	// +0x2C  // NAME 2 gen: the client's Print text 'GuildName='
};

// opcode 209 (0x00D1, ?): vtable 0xB0AC44, constructor 0x891E90, 0x28 bytes
class GuildPermissionsPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildPermissionsPacket(__int64 player_id, Unknown_GuildPermissionsEnum unknown18, int unknown1c, int unknown20, int unknown24);	// 0x891DE0
	GuildPermissionsPacket(PacketClass *raw);	// 0x891E90
	virtual ~GuildPermissionsPacket();	// NAME 5 thunk A
	virtual PacketClass *Encode();	// +0x04 0x891F80  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869180 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x892070
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x892090  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	Unknown_GuildPermissionsEnum Unknown18;	// +0x18 (network order)
	int Unknown1C;	// +0x1C (network order)
	int Unknown20;	// +0x20 (network order)
	int Unknown24;	// +0x24 (network order)
};

// opcode 213 (0x00D5, GUILD_RANK_NAMES_GUILD): vtable 0xB0ACA4, constructor 0x892670, 0x28 bytes
class GuildRankNamesGuildPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildRankNamesGuildPacket(__int64 player_id, const std::vector<GuildRankNameStruct> &ranks);	// 0x892340  // NAME 1 [player_id, ranks]: the members'
	GuildRankNamesGuildPacket(PacketClass *raw);	// 0x892670
	virtual PacketClass *Encode();	// +0x04 0x8928E0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869210 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x892A20
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x892A90  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	void Add(const std::string &name, int rank);	// 0x892AE0  // NAME 2: what it does (as GuildRankNamesSectorPacket's)

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	std::vector<GuildRankNameStruct> Ranks;	// +0x18 (a network-order count, then name and rank each)  // NAME 3 agree qwen+sonnet: as GuildRankNamesSectorPacket's
};

// opcode 214 (0x00D6, ?): vtable 0xB0AC74, constructor 0x892180, 0x18 bytes
class GuildRankNamesRequestSectorPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildRankNamesRequestSectorPacket(__int64 player_id);	// 0x8920E0  // NAME 5 thunk A [player_id 2]
	GuildRankNamesRequestSectorPacket(PacketClass *raw);	// 0x892180  // NAME 5 thunk A [raw 2]
	virtual PacketClass *Encode();	// +0x04 0x892210  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8691E0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8922D0  // NAME 5 thunk confirmed
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8922F0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
};

// opcode 215 (0x00D7, ?): vtable 0xB0ACD4, constructor 0x892E10, 0x38 bytes
class GuildGMRenameConfirmGuildPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildGMRenameConfirmGuildPacket(__int64 player_id, const char *old_guild_name, const char *new_guild_name);	// 0x892C00
	GuildGMRenameConfirmGuildPacket(PacketClass *raw);	// 0x892E10
	virtual ~GuildGMRenameConfirmGuildPacket();	// +0x00 0x892DE0 / 0x892EF0
	virtual PacketClass *Encode();	// +0x04 0x892F90  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869240 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x893060
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8930A0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	std::string OldGuildName;	// +0x18  // NAME 2 gen: the client's Print text 'OldGuildName='
	std::string NewGuildName;	// +0x28  // NAME 2 gen: the client's Print text 'NewGuildName='
};

// opcode 217 (0x00D9, ?): vtable 0xB0AD04, constructor 0x893320, 0x38 bytes
class GuildGMRenameAcceptSectorPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildGMRenameAcceptSectorPacket(__int64 player_id, const char *old_guild_name, const char *new_guild_name);	// 0x893110
	GuildGMRenameAcceptSectorPacket(PacketClass *raw);	// 0x893320
	virtual ~GuildGMRenameAcceptSectorPacket();	// +0x00 0x8932F0 / 0x893400
	virtual PacketClass *Encode();	// +0x04 0x8934A0  // NAME 2 d24: override of the NAME 5 virtual Encode
	virtual bool Process_Packet(void *client);	// +0x08 0x869270 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x893570
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8935B0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	std::string OldGuildName;	// +0x18  // NAME 2 gen: the client's Print text 'OldGuildName='
	std::string NewGuildName;	// +0x28  // NAME 2 gen: the client's Print text 'NewGuildName='
};

// opcode 218 (0x00DA, ?): vtable 0xB0AD34, constructor 0x893710, 0x68 bytes
class GuildDeletePlayerPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildDeletePlayerPacket(__int64 player_id, int slot, const char *account_name, __int64 account_id);	// 0x893620
	GuildDeletePlayerPacket(PacketClass *raw);	// 0x893710
	virtual ~GuildDeletePlayerPacket();	// NAME 5 thunk A
	virtual PacketClass *Encode();	// +0x04 0x8937F0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8692D0 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x8938D0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x8938F0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	int Slot;	// +0x18 (network order)  // NAME 2 gen: the client's Print text 'Slot='
	char AccountName[0x41];	// +0x1C (sent as its 0x41 bytes)  // NAME 2 gen: the client's Print text 'AccountName='
	__int64 AccountID;	// +0x60  // NAME 2 gen: the client's Print text 'AccountID='
};

// opcode 219 (0x00DB, ?): vtable 0xB0AD64, constructor 0x893A70, 0x70 bytes
class GuildPlayerInfoDeletedPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildPlayerInfoDeletedPacket(__int64 player_id, int slot, const char *account_name, __int64 account_id);	// 0x893970
	GuildPlayerInfoDeletedPacket(PacketClass *raw);	// 0x893A70
	virtual ~GuildPlayerInfoDeletedPacket();	// NAME 5 thunk A
	virtual PacketClass *Encode();	// +0x04 0x893B50  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869300 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x893C30
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x893C50  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	int Slot;	// +0x18 (network order)  // NAME 2 gen: the client's Print text 'Slot='
	char AccountName[0x41];	// +0x1C (sent as its 0x41 bytes)  // NAME 2 gen: the client's Print text 'AccountName='
	__int64 AccountID;	// +0x60  // NAME 2 gen: the client's Print text 'AccountID='
	int Unknown68;	// +0x68 (zeroed; not sent: an 8-byte member written as two ints, as opcode 108's)
	int Unknown6C;	// +0x6C (zeroed; not sent)
};

// opcode 220 (0x00DC, ?): vtable 0xB0AD94, constructor 0x893E80, 0x30 bytes
class GuildDeductFeePacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildDeductFeePacket(__int64 player_id, const MoneyType &num_credits, const char *description);	// 0x893CD0	// NAME 2 builder [player_id 2, num_credits 2, description 2]
	GuildDeductFeePacket(PacketClass *raw);	// 0x893E80
	virtual ~GuildDeductFeePacket();	// +0x00 0x893FE0 / 0x893E50
	virtual PacketClass *Encode();	// +0x04 0x894050  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869330 (clientstub.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x894130
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x894180  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	__int64 PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	MoneyType NumCredits;	// +0x18 (8 bytes, through MoneyPacketDataClass)  // NAME 2 gen: the client's Print text 'NumCredits='
	std::string Description;	// +0x20 (a 2-byte length, then the bytes)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Description='
};

#endif
