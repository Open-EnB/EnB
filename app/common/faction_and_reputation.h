// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Common\faction_and_reputation.h (name assumed from
**	faction_and_reputation.cpp, the FAIL_IFs of 0x835890 and 0x835980; no assert names it)
**
**	How a mob or an NPC reacts to a player from the player's reputation with its faction: the
**	reactions and their names, the reputation limits between them, and the formation state's text
**	converters (faction_and_reputation.cpp 0x835860-0x835DC0).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef FACTION_AND_REPUTATION_H  // NAME 2 d24 [faction_and_reputation.h]: header name assumed from the client's faction_and_reputation.cpp (D57)
#define FACTION_AND_REPUTATION_H

// MOBReactionEnum and its Value_To_String live here (P-L19-2; relationship.h includes this header without adding a <string> initialiser)

// A mob's reaction to the player (app\Common\faction_and_reputation.cpp's FAIL_IFs: 'reaction < 0',
// 'reaction >= MOB_REACTION_COUNT'; the names are the table's, 0xBA9614, read by 0x835890)
enum MOBReactionEnum  // NAME 5 thunk confirmed: MOBReactionThresholds\' operator() returns it; was MobReactionType
{
	MOB_REACTION_ATTACK,			// 'Attack'  // NAME 2: the client's text
	MOB_REACTION_SHUN,			// 'Shun'  // NAME 2: the client's text
	MOB_REACTION_FRIENDLY,		// 'Friendly'  // NAME 2: the client's text
	MOB_REACTION_ADORATION,		// 'Adoration'  // NAME 2: the client's text
	MOB_REACTION_COUNT	// NAME 5 assert: FAIL_IF 'reaction >= MOB_REACTION_COUNT' (4: cmp eax, 4 at 0x8358C1)
};

// An NPC's reaction to the player (the FAIL_IF 'reaction >= NPC_REACTION_COUNT'; the names are the table's, 0xBA9624)
enum NPCReactionEnum  // NAME 5 thunk confirmed: NPCReactionThresholds\' operator() returns it; was NPCReactionType
{
	NPC_REACTION_RUDE,			// 'Rude'  // NAME 2: the client's text
	NPC_REACTION_SHUN,			// 'Shun'  // NAME 2: the client's text
	NPC_REACTION_FRIENDLY,		// 'Friendly'  // NAME 2: the client's text
	NPC_REACTION_ADORATION,		// 'Adoration'  // NAME 2: the client's text
	NPC_REACTION_COUNT
};

// Where a ship is in its group's formation (the names are the table's, 0xB08A88)
enum FormationState  // NAME 5: the client's Type_Name 'FormationState'
{
	FORMATION_STATE_NOT_FORMING,	// 'NotForming'  // NAME 2: the client's text
	FORMATION_STATE_JOINING,		// 'Joining'  // NAME 2: the client's text
	FORMATION_STATE_IN_FORMATION,	// 'InFormation'  // NAME 2: the client's text
	FORMATION_STATE_LEADER			// 'Leader'  // NAME 2: the client's text
};

// The mob reactions' names are 'Attack', 'Shun', 'Friendly', 'Adoration' (0xBA9614); 'BadReaction' out of range
char *Value_To_String(char *buf, int size, MOBReactionEnum reaction);			// 0x835890 (the reaction's name)  // NAME 3 agree qwen+sonnet [buf 2 builder, size 2 builder, reaction 2 builder]: as strconv_lib.h's pairs
bool String_To_Value(const char *text, MOBReactionEnum *reaction);			// 0x835930  // NAME 2 builder [reaction 2]
char *Value_To_String(char *buf, int size, NPCReactionEnum reaction);		// 0x835980  // NAME 2 builder
bool String_To_Value(const char *text, NPCReactionEnum *reaction);			// 0x835A20  // NAME 2 builder [reaction 2]

const char *Type_Name(FormationState value);									// 0x835CF0
bool String_To_Value(const char *text, FormationState *value);				// 0x835D10
char *Value_To_String(char *buf, int size, FormationState value);			// 0x835D80 ('NotForming' for a value not in the table)

// A player's reputation with a faction, as the limits below judge it (8 bytes). Nothing in the client calls
// this file's classes: the server's code, compiled into the client with the file.
class ReactionValue  // NAME 5 thunk confirmed: the four operator() take it; was FactionReputationStruct
{
public:
	ReactionValue(int reputation, bool can_be_lowest);				// 0x835860  // NAME 5 thunk confirmed [reputation 2, can_be_lowest 2]

	int Reputation;				// +0x00  // NAME 1: what the limits compare
	bool CanBeLowest;			// +0x04: only then a reputation under the lowest limit gives the lowest reaction  // NAME 1: what it does
};

// The reputation limits between a mob's four reactions (0x0C bytes)
class MOBReactionThresholds  // NAME 5 thunk confirmed; was MobReactionLimitsClass
{
public:
	MOBReactionThresholds();													// 0x835A70 (-2000, 2000, 5000)  // NAME 5 thunk confirmed
	MOBReactionThresholds(int shun, int friendly, int adoration);				// 0x835AA0  // NAME 5 thunk confirmed [shun 2, friendly 2, adoration 2]
	MOBReactionEnum operator()(const ReactionValue &reputation) const;	// 0x835AD0  // NAME 5 thunk confirmed [reputation 2]; was Get_Reaction

	int Shun;					// +0x00: under it Attack, when the reputation can be the lowest  // NAME 1: the reaction from it on
	int Friendly;				// +0x04  // NAME 1: the reaction from it on
	int Adoration;				// +0x08  // NAME 1: the reaction from it on
};

// The same for an NPC's four reactions (0x0C bytes)
class NPCReactionThresholds  // NAME 5 thunk confirmed; was NPCReactionLimitsClass
{
public:
	NPCReactionThresholds();													// 0x835B20 (-2000, 2000, 5000)  // NAME 5 thunk confirmed
	NPCReactionThresholds(int shun, int friendly, int adoration);				// 0x835B50  // NAME 5 thunk confirmed [shun 2, friendly 2, adoration 2]
	NPCReactionEnum operator()(const ReactionValue &reputation) const;	// 0x835B80  // NAME 5 thunk confirmed [reputation 2]; was Get_Reaction

	int Shun;					// +0x00: under it Rude, when the reputation can be the lowest  // NAME 1: the reaction from it on
	int Friendly;				// +0x04  // NAME 1: the reaction from it on
	int Adoration;				// +0x08  // NAME 1: the reaction from it on
};

// The same for a port's four reactions (0x0C bytes)
enum PortReactionEnum  // NAME 5 thunk confirmed: PortReactionThresholds' operator() returns it
{
	PORT_REACTION_COUNT = 4	// NAME 2 builder: as MOB_REACTION_COUNT (0x835C30 gives 0 to 3)
};

class PortReactionThresholds  // NAME 5 thunk confirmed; was Unknown835BD0Class
{
public:
	PortReactionThresholds();														// 0x835BD0 (-2000, 2000, 5000)  // NAME 5 thunk confirmed
	PortReactionThresholds(int second, int third, int fourth);						// 0x835C00  // NAME 5 thunk confirmed [second 2, third 2, fourth 2]
	PortReactionEnum operator()(const ReactionValue &reputation) const;	// 0x835C30 (0 to 3)  // NAME 5 thunk confirmed [reputation 2]; was Get_Reaction

	int Second;					// +0x00: under it reaction 0, when the reputation can be the lowest  // NAME 1: the reaction from it on
	int Third;					// +0x04  // NAME 1: the reaction from it on
	int Fourth;					// +0x08  // NAME 1: the reaction from it on
};

// A gate's one limit (4 bytes): 0 for a reputation under it that can be the lowest, else 1
enum GateReactionEnum  // NAME 5 thunk confirmed: GateReactionThresholds' operator() returns it
{
	GATE_REACTION_COUNT = 2	// NAME 2 builder: as MOB_REACTION_COUNT (0x835CC0 gives 0 or 1)
};

class GateReactionThresholds  // NAME 5 thunk confirmed; was Unknown835C80Class
{
public:
	GateReactionThresholds();														// 0x835C80 (-2000)  // NAME 5 thunk confirmed
	GateReactionThresholds(int limit);												// 0x835CA0  // NAME 5 thunk confirmed [limit 2]
	GateReactionEnum operator()(const ReactionValue &reputation) const;	// 0x835CC0  // NAME 5 thunk confirmed [reputation 2]; was Get_Reaction

	int Limit;					// +0x00  // NAME 1: what it holds
};

#endif
