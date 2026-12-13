// Earth & Beyond client (reconstruction): app\packets\guild_rank_name.h. PROVISIONAL file name (D137): the guild rank entry the
// guild packets and the guild window (ui_guild.h) share. Its own header because ui_guild.cpp's object emits the members of
// the window's member vector and list (0x81D600-0x81D6D0) before vector<RankNamesStruct>'s (0x81D720): no packet
// class with a vector of it was declared before the window.
#ifndef GUILD_RANK_NAME_H  // NAME 1 [guild_rank_name.h]: PROVISIONAL (D137), after its struct
#define GUILD_RANK_NAME_H

#include <string>

// One guild rank: its number and name (0x14 bytes)
struct RankNamesStruct  // NAME 5 thunk confirmed: contained-type search (IM8 ccs.py), 6 of 8 slots, 1e-11 expected false; was GuildRankNameStruct
{
	RankNamesStruct() : Rank(-1), Name("") {}  // NAME 2 builder

	int Rank;	// +0x00 (network order; -1 by default)  // NAME 2: what it holds
	std::string Name;	// +0x04 (sent as a string)  // NAME 2: what it holds
};

#endif // GUILD_RANK_NAME_H
