// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Common\faction_and_reputation.cpp (the client's __FILE__:
**	the FAIL_IFs of 0x835890, lines 52 and 53, and of 0x835980, lines 72 and 73)
**
**	How a mob or an NPC reacts to a player from the player's reputation with its faction, and the
**	formation state's text converters. Client 0x835860-0x835DC0, the whole object:
**
**	  0x835860            ReactionValue's constructor
**	  0x835890, 0x835930  the mob reaction's Value_To_String / String_To_Value (the names 0xBA9614)
**	  0x835980, 0x835A20  the NPC reaction's (the names 0xBA9624)
**	  0x835A70-0x835C30   three classes of three reputation limits, alike (mob, NPC, port): the constructors (-2000,
**	                      2000, 5000 by default) and the reaction a reputation gives
**	  0x835C80-0x835CC0   the same for a gate, of one limit
**	  0x835CF0-0x835D80   FormationState's Type_Name / String_To_Value / Value_To_String (the table
**	                      0xB08A88), which KVPairTemplateClass<FormationState> calls (0x759E80, 0x75A200,
**	                      0x759EA0)
**
**	Its start: 0x835830 before it is the closing <string> initialiser (guard 0xC416FC, atexit 0x42B320)
**	of the object before, which so holds the four functions of an 8-byte bit field 0x835770-0x8357F0
**	(after EffectGeneratorUsageBF's converters 0x835370-0x835590). Its end: GalaxyMapClass's constructor
**	0x835DD0 (galaxy_map.cpp). No <string> initialiser closes this object: the client's file saw no
**	header that includes <string>. That the formation state's converters are this file's and not a
**	small object's of their own between the two is not shown by anything (interim, D137).
**
**	Only the mob reaction's Value_To_String is called (the relationship packets' Print, 0x873E10 and
**	0x8743C0) besides the formation state's three: the classes and the other converters are the
**	server's side of the file.
*/


#include "faction_and_reputation.h"
#include <string.h>
#include "..\shared\g_assert.h"

#include "..\shared\unknown_4a1590.h"

static const char *MobReactionNames[MOB_REACTION_COUNT] = { "Attack", "Shun", "Friendly", "Adoration" };	// 0xBA9614  // NAME 1: what it holds
static const char *NPCReactionNames[NPC_REACTION_COUNT] = { "Rude", "Shun", "Friendly", "Adoration" };	// 0xBA9624  // NAME 1: what it holds

// @0x835860
ReactionValue::ReactionValue(int reputation, bool can_be_lowest) :  // NAME 5 thunk confirmed [reputation 2, can_be_lowest 2]
	Reputation(reputation),
	CanBeLowest(can_be_lowest)
{
}

// @0x835890
char *Value_To_String(char *buf, int size, MOBReactionEnum reaction)  // NAME 2 builder
{
	FAIL_IF(reaction < 0) return(Safe_Strncpy(buf, size, "BadReaction"));
	FAIL_IF(reaction >= MOB_REACTION_COUNT) return(Safe_Strncpy(buf, size, "BadReaction"));
	return(Safe_Strncpy(buf, size, MobReactionNames[reaction]));
}

// @0x835930
bool String_To_Value(const char *text, MOBReactionEnum *reaction)  // NAME 2 builder [reaction 2]
{
	for (int i = 0; i < MOB_REACTION_COUNT; i++) {
		if (stricmp(text, MobReactionNames[i]) == 0) {
			*reaction = (MOBReactionEnum)i;
			return(true);
		}
	}
	return(false);
}

// @0x835980
char *Value_To_String(char *buf, int size, NPCReactionEnum reaction)  // NAME 2 builder
{
	FAIL_IF(reaction < 0) return(Safe_Strncpy(buf, size, "BadReaction"));
	FAIL_IF(reaction >= NPC_REACTION_COUNT) return(Safe_Strncpy(buf, size, "BadReaction"));
	return(Safe_Strncpy(buf, size, NPCReactionNames[reaction]));
}

// @0x835A20
bool String_To_Value(const char *text, NPCReactionEnum *reaction)  // NAME 2 builder [reaction 2]
{
	for (int i = 0; i < NPC_REACTION_COUNT; i++) {
		if (stricmp(text, NPCReactionNames[i]) == 0) {
			*reaction = (NPCReactionEnum)i;
			return(true);
		}
	}
	return(false);
}

// @0x835A70
MOBReactionThresholds::MOBReactionThresholds() :  // NAME 5 thunk confirmed
	Shun(-2000),
	Friendly(2000),
	Adoration(5000)
{
}

// @0x835AA0
MOBReactionThresholds::MOBReactionThresholds(int shun, int friendly, int adoration) :  // NAME 5 thunk confirmed [shun 2, friendly 2, adoration 2]
	Shun(shun),
	Friendly(friendly),
	Adoration(adoration)
{
}

// @0x835AD0
MOBReactionEnum MOBReactionThresholds::operator()(const ReactionValue &reputation) const
{
	if (reputation.CanBeLowest && reputation.Reputation < Shun) {
		return(MOB_REACTION_ATTACK);
	}
	if (reputation.Reputation < Friendly) {
		return(MOB_REACTION_SHUN);
	}
	return((reputation.Reputation < Adoration) ? MOB_REACTION_FRIENDLY : MOB_REACTION_ADORATION);
}

// @0x835B20
NPCReactionThresholds::NPCReactionThresholds() :  // NAME 5 thunk confirmed
	Shun(-2000),
	Friendly(2000),
	Adoration(5000)
{
}

// @0x835B50
NPCReactionThresholds::NPCReactionThresholds(int shun, int friendly, int adoration) :  // NAME 5 thunk confirmed [shun 2, friendly 2, adoration 2]
	Shun(shun),
	Friendly(friendly),
	Adoration(adoration)
{
}

// @0x835B80
NPCReactionEnum NPCReactionThresholds::operator()(const ReactionValue &reputation) const
{
	if (reputation.CanBeLowest && reputation.Reputation < Shun) {
		return(NPC_REACTION_RUDE);
	}
	if (reputation.Reputation < Friendly) {
		return(NPC_REACTION_SHUN);
	}
	return((reputation.Reputation < Adoration) ? NPC_REACTION_FRIENDLY : NPC_REACTION_ADORATION);
}

// @0x835BD0
PortReactionThresholds::PortReactionThresholds() :  // NAME 5 thunk confirmed
	Second(-2000),
	Third(2000),
	Fourth(5000)
{
}

// @0x835C00
PortReactionThresholds::PortReactionThresholds(int second, int third, int fourth) :  // NAME 5 thunk confirmed [second 2, third 2, fourth 2]
	Second(second),
	Third(third),
	Fourth(fourth)
{
}

// @0x835C30
PortReactionEnum PortReactionThresholds::operator()(const ReactionValue &reputation) const
{
	if (reputation.CanBeLowest && reputation.Reputation < Second) {
		return((PortReactionEnum)0);
	}
	if (reputation.Reputation < Third) {
		return((PortReactionEnum)1);
	}
	return((reputation.Reputation < Fourth) ? (PortReactionEnum)2 : (PortReactionEnum)3);
}

// @0x835C80
GateReactionThresholds::GateReactionThresholds() :  // NAME 5 thunk confirmed
	Limit(-2000)
{
}

// @0x835CA0
GateReactionThresholds::GateReactionThresholds(int limit) :  // NAME 5 thunk confirmed [limit 2]
	Limit(limit)
{
}

// @0x835CC0
GateReactionEnum GateReactionThresholds::operator()(const ReactionValue &reputation) const
{
	if (reputation.CanBeLowest && reputation.Reputation < Limit) {
		return((GateReactionEnum)0);
	}
	return((GateReactionEnum)1);
}

struct FormationStateNameStruct  // NAME 1: what it holds
{
	FormationState State;		// +0x00  // NAME 1: what it holds
	const char *Name;			// +0x04  // NAME 1: what it holds
};

static const FormationStateNameStruct FormationStateNames[] = {	// 0xB08A88  // NAME 1: what it holds
	{ FORMATION_STATE_NOT_FORMING, "NotForming" },
	{ FORMATION_STATE_JOINING, "Joining" },
	{ FORMATION_STATE_IN_FORMATION, "InFormation" },
	{ FORMATION_STATE_LEADER, "Leader" },
};

// @0x835CF0
const char *Type_Name(FormationState)
{
	return("FormationState");
}

// @0x835D10
bool String_To_Value(const char *text, FormationState *value)
{
	for (int i = 0; i < (int)(sizeof(FormationStateNames) / sizeof(FormationStateNames[0])); i++) {
		if (stricmp(FormationStateNames[i].Name, text) == 0) {
			*value = FormationStateNames[i].State;
			return(true);
		}
	}
	return(false);
}

// @0x835D80
char *Value_To_String(char *buf, int size, FormationState value)
{
	for (int i = 0; i < (int)(sizeof(FormationStateNames) / sizeof(FormationStateNames[0])); i++) {
		if (FormationStateNames[i].State == value) {
			return(Safe_Strncpy(buf, size, FormationStateNames[i].Name));
		}
	}
	return(Safe_Strncpy(buf, size, FormationStateNames[0].Name));
}
