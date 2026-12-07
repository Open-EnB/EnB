// Earth & Beyond client (reconstruction): app\common\guild_defs.h
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Common\guild_defs.h (name assumed from guild_defs.cpp,
**	whose __FILE__ is 0xBA9AB8; no assert names the header)
**
**	A guild member's rank and its text converters (guild_defs.cpp, 0x83D7D0-0x83D8B5). aux_roots.h
**	includes this header for the Player root's GuildRank field. Every file sees every declaration
**	(the __GUILD_DEFS_ALL guard, a pad-window device, went in run 2026-11-30).
**
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef GUILD_DEFS_H  // NAME 2 d24 [guild_defs.h]: header name assumed from the client's guild_defs.cpp
#define GUILD_DEFS_H

// NAME 5: the client's Get_Type_Name string 'GuildRankType' (KVPair vtable 0xB01AF4, 0x708240, Type_Name 0x83D8B0), leaf vtable 0xB00A58
// (no names for the ranks: a guild has ten, 0-9 in '/gc rankname', and names them itself)
enum GuildRankType	// vtable 0xB00A58, 4 bytes
{
	GUILD_RANK_NONE = -1,	// NAME 1 neutral: what String_To_Value stores for a number out of range; no client string names it
	NUM_GUILD_RANKS = 10	// NAME 3 agree qwen+sonnet: String_To_Value's bound; no client string names it
};
const char *Type_Name(GuildRankType value);	// 0x83D8B0 ('GuildRankType')
bool String_To_Value(const char *text, GuildRankType *value);	// 0x83D7D0
char *Value_To_String(char *buf, int size, GuildRankType value);	// 0x83D860

#endif
