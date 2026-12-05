// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkguildranknamesrequestclient.h (the name provisional: see the .cpp)
**
**	The packet classes of client 0x88BD40-0x88EC40 rebuilt so far (opcode 204, 205, 197, 200, 201, 208, 210, 212, 211, 216); the file's other classes
**	are still declared in pk_classes.h.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKGUILDRANKNAMESREQUESTCLIENT_H  // NAME 1 [pkguildranknamesrequestclient]: provisional, pk + its first named class's name
#define PKGUILDRANKNAMESREQUESTCLIENT_H

#include "pk.h"
#include <string>
#include <vector>

// A guild permission kind (GUILD_PLAYER_PERMISSIONS reads it through an int: a 4-byte enum)
enum GuildPermissionEnum  // NAME 3 agree qwen+sonnet: neutral placeholder (D10)
{
	GUILD_PERMISSION_NONE = 0	// NAME 3 agree qwen+sonnet: neutral placeholder (D10)
};

// opcode 204 (0x00CC, GUILD_SIMPLE_SECTOR_CLIENT): vtable 0xB0A884, constructor 0x88BED0, 0x20 bytes
class GuildSimpleSectorClientPacket : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	GuildSimpleSectorClientPacket(int type, const char *optional_param);	// 0x88BD40  // NAME 2: the stores (no caller left)
	GuildSimpleSectorClientPacket(PacketClass *raw);	// 0x88BED0
	virtual ~GuildSimpleSectorClientPacket();	// +0x00 0x88BEA0 / 0x88BF90
	virtual PacketClass *Encode();	// +0x04 0x88C000  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73DD00 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x88C0D0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88C0F0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Type;	// +0x0C  // NAME 2 gen: the client's Print text 'Type='
	std::string OptionalParam;	// +0x10  // NAME 2 gen: the client's Print text 'OptionalParam='
};

// opcode 205 (0x00CD, GUILD_SIMPLE_CLIENT_SECTOR): vtable 0xB0A8B4, constructor 0x88C2D0, 0x24 bytes
class GuildSimpleClientSectorPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildSimpleClientSectorPacket(int type, int player_id, const char *optional_param);	// 0x88C130 (SpaceClientClass 0x74EDB0)  // NAME 1 [type, player_id, optional_param]: its fields
	GuildSimpleClientSectorPacket(PacketClass *raw);	// 0x88C2D0
	virtual ~GuildSimpleClientSectorPacket();	// +0x00 0x88C3A0 (out of line: SpaceClientClass 0x74EDB0 calls it)
	virtual PacketClass *Encode();	// +0x04 0x88C410  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x868F70 (clientstub.cpp l.347)
	virtual int Get_Data_Size();	// +0x0C 0x88C4E0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88C500  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int Type;	// +0x0C  // NAME 2 gen: the client's Print text 'Type='
	int PlayerID;	// +0x10  // NAME 2 gen: the client's Print text 'PlayerID='
	std::string OptionalParam;	// +0x14  // NAME 2 gen: the client's Print text 'OptionalParam='
};

// opcode 197 (0x00C5, GUILD_LEADER_ACCEPT_CLIENT): vtable 0xB0A8E4, constructor 0x88C6E0, 0x24 bytes
class GuildLeaderAcceptClientPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildLeaderAcceptClientPacket(int player_id, const char *guild_name, bool accept);	// 0x88C540
	GuildLeaderAcceptClientPacket(PacketClass *raw);	// 0x88C6E0
	virtual ~GuildLeaderAcceptClientPacket();	// +0x00 0x88C6B0 / 0x88C7B0
	virtual PacketClass *Encode();	// +0x04 0x88C820  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x869030 (clientstub.cpp l.359)
	virtual int Get_Data_Size();	// +0x0C 0x88C8F0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88C910  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int PlayerID;	// +0x0C (network order)  // NAME 2 gen: the client's Print text 'PlayerID='
	std::string GuildName;	// +0x10  // NAME 2 gen: the client's Print text 'GuildName='
	bool Accept;	// +0x20  // NAME 2 gen: the client's Print text 'Accept='
};

// opcode 200 (0x00C8, GUILD_RECRUIT_CONFIRM_SECTOR): vtable 0xB0A914, constructor 0x88CB70, 0x2C bytes
class GuildRecruitConfirmSectorPacket : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	GuildRecruitConfirmSectorPacket(const char *inviter_name, const char *guild_name);	// 0x88C960  // NAME 1 [inviter_name, guild_name]: its fields
	GuildRecruitConfirmSectorPacket(PacketClass *raw);	// 0x88CB70
	virtual ~GuildRecruitConfirmSectorPacket();	// +0x00 0x88CB40 / 0x88CC40
	virtual PacketClass *Encode();	// +0x04 0x88CCE0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73E720 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x88CDB0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88CDE0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	std::string InviterName;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'InviterName='
	std::string GuildName;	// +0x1C  // NAME 2 gen: the client's Print text 'GuildName='
};

// opcode 201 (0x00C9, GUILD_RECRUIT_ACCEPT_CLIENT): vtable 0xB0A944, constructor 0x88CEB0, 0x14 bytes
class GuildRecruitAcceptClientPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildRecruitAcceptClientPacket(int player_id, bool accept);	// 0x88CE30
	GuildRecruitAcceptClientPacket(PacketClass *raw);	// 0x88CEB0
	virtual ~GuildRecruitAcceptClientPacket();	// +0x00 0x88CF50 (out of line: SpaceClientClass 0x74EDB0 calls it)
	virtual PacketClass *Encode();	// +0x04 0x88CF70  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8690C0 (clientstub.cpp l.368)
	virtual int Get_Data_Size();	// +0x0C 0x88D040
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88D060  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int PlayerID;	// +0x0C (network order)  // NAME 2 gen: the client's Print text 'PlayerID='
	bool Accept;	// +0x10  // NAME 2 gen: the client's Print text 'Accept='
};

// opcode 208 (0x00D0, GUILD_MESSAGE_SECTOR): vtable 0xB0A974, constructor 0x88D2B0, 0x30 bytes
class GuildMessageSectorPacket : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	GuildMessageSectorPacket(int message_type, const char *other_name, const char *guild_name);	// 0x88D0A0  // NAME 1 [message_type, other_name, guild_name]: its fields
	GuildMessageSectorPacket(PacketClass *raw);	// 0x88D2B0
	virtual ~GuildMessageSectorPacket();	// +0x00 0x88D390
	virtual PacketClass *Encode();	// +0x04 0x88D430  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73E9E0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x88D500
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88D540  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int MessageType;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'MessageType='
	std::string OtherName;	// +0x10  // NAME 2 gen: the client's Print text 'OtherName='
	std::string GuildName;	// +0x20  // NAME 2 gen: the client's Print text 'GuildName='
};

// opcode 210 (0x00D2, GUILD_PLAYER_PERMISSIONS): vtable 0xB0A9A4, constructor 0x88D630, 0x1C bytes
class GuildPlayerPermissionsPacket : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	GuildPlayerPermissionsPacket(GuildPermissionEnum unknown0c, int unknown10, int unknown14, int unknown18);	// 0x88D590
	GuildPlayerPermissionsPacket(PacketClass *raw);	// 0x88D630
	virtual PacketClass *Encode();	// +0x04 0x88D710  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73ED40 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x88D800
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88D820 ('GuildPlayerPermissionsPacket {Permissions}')  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	GuildPermissionEnum Unknown0C;	// +0x0C (network order)
	int Unknown10;	// +0x10 (network order)
	int Unknown14;	// +0x14 (network order)
	int Unknown18;	// +0x18 (network order)
};

// opcode 212 (0x00D4, GUILD_RANK_NAMES_REQUEST_CLIENT): vtable 0xB0A9D4, constructor 0x88D8C0, 0x10 bytes
class GuildRankNamesRequestClientPacket : public VirtualPacketClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	GuildRankNamesRequestClientPacket(int player_id);	// 0x88D850
	GuildRankNamesRequestClientPacket(PacketClass *raw);	// 0x88D8C0
	virtual PacketClass *Encode();	// +0x04 0x88D950  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x8691B0 (clientstub.cpp l.383)
	virtual int Get_Data_Size();	// +0x0C 0x88DA10
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88DA30  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	int PlayerID;	// +0x0C  // NAME 2 gen: the client's Print text 'PlayerID='
};

// One guild rank: its number and name (0x14 bytes)
struct GuildRankNameStruct  // NAME 2: what it holds (GuildRankNamesSector's entries)
{
	GuildRankNameStruct() : Rank(-1), Name("") {}

	int Rank;	// +0x00 (network order; -1 by default)  // NAME 2: what it holds
	std::string Name;	// +0x04 (sent as a string)  // NAME 2: what it holds
};

// opcode 211 (0x00D3, GUILD_RANK_NAMES_SECTOR): vtable 0xB0AA04, constructor 0x88DE10, 0x1C bytes
class GuildRankNamesSectorPacket : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GuildRankNamesSector {}'
{
public:
	GuildRankNamesSectorPacket(const std::vector<GuildRankNameStruct> &ranks);	// 0x88DA60  // NAME 3 agree qwen+sonnet [ranks 3 agree]: its field
	GuildRankNamesSectorPacket(PacketClass *raw);	// 0x88DE10
	virtual PacketClass *Encode();	// +0x04 0x88E080  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73EE20 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x88E1B0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88E220  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	void Add(const std::string &name, int rank);	// 0x88E250  // NAME 2: what it does

	std::vector<GuildRankNameStruct> Ranks;	// +0x0C (a network-order count, then name and rank each)  // NAME 3 agree qwen+sonnet: what it holds
};

// opcode 216 (0x00D8, ?): vtable 0xB0AA34, constructor 0x88E580, 0x2C bytes
class GuildGMRenameConfirmSectorPacket : public VirtualPacketClass  // NAME 5 thunk confirmed
{
public:
	GuildGMRenameConfirmSectorPacket(const char *old_guild_name, const char *new_guild_name);	// 0x88E370  // NAME 1 [old_guild_name, new_guild_name]: its fields
	GuildGMRenameConfirmSectorPacket(PacketClass *raw);	// 0x88E580
	virtual ~GuildGMRenameConfirmSectorPacket();	// +0x00 0x88E550 / 0x88E650
	virtual PacketClass *Encode();	// +0x04 0x88E6F0  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Process_Packet(void *client);	// +0x08 0x73EEF0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x88E7C0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x88E7F0  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print

	std::string OldGuildName;	// +0x0C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'OldGuildName='
	std::string NewGuildName;	// +0x1C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'NewGuildName='
};

#endif
