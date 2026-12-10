// Earth & Beyond client (reconstruction)
/*
**	PROVISIONAL file name (D137: no assert or __FILE__ names it). FormationState's text converters, an object of
**	their own linked after faction_and_reputation.cpp: client 0x835CF0-0x835DC0, Type_Name / String_To_Value /
**	Value_To_String (the table 0xB08A88), which KVPairTemplateClass<FormationState> calls (0x759E80, 0x75A200,
**	0x759EA0). Their declarations stay in faction_and_reputation.h with the enum.
**
**	Why an object of its own: VC6 emits a file's tables (and their literals, reversed) before any literal of
**	its code. The client has the table's literals 'Leader' 0xBA9700, 'InFormation' 0xBA9708, 'Joining'
**	0xBA9718, 'NotForming' 0xBA9724 behind faction_and_reputation.cpp's last code literal ('reaction >=
**	NPC_REACTION_COUNT' 0xBA96D8) and before Type_Name's 'FormationState' 0xBA9734: a second object's data
**	pass, which no form of the table inside faction_and_reputation.cpp gives (a file static, extern const, a
**	static local of an inline accessor, a class template's static member: all tried, run 2026-12-10).
*/

#include "faction_and_reputation.h"
#include <string.h>

#include "..\shared\unknown_4a1590.h"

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
const char *Type_Name(FormationState)	// NAME 2 builder: strconv_lib.h's overload, which KVPairTemplateClass<FormationState> calls (0x759E80)
{
	return("FormationState");
}

// @0x835D10
bool String_To_Value(const char *text, FormationState *value)	// NAME 2 builder [text 2 builder, value 1 neutral]: strconv_lib.h's overload (KVPairTemplateClass<FormationState>, 0x75A200)
{
	for (int i = 0; i < (int)(sizeof(FormationStateNames) / sizeof(FormationStateNames[0])); i++) {	// NAME 1 neutral [i]: a loop index
		if (stricmp(FormationStateNames[i].Name, text) == 0) {
			*value = FormationStateNames[i].State;
			return(true);
		}
	}
	return(false);
}

// @0x835D80
char *Value_To_String(char *buf, int size, FormationState value)	// NAME 2 builder [buf 2 builder, size 2 builder, value 1 neutral]: strconv_lib.h's overload (KVPairTemplateClass<FormationState>, 0x759EA0)
{
	for (int i = 0; i < (int)(sizeof(FormationStateNames) / sizeof(FormationStateNames[0])); i++) {	// NAME 1 neutral [i]: a loop index
		if (FormationStateNames[i].State == value) {
			return(Safe_Strncpy(buf, size, FormationStateNames[i].Name));
		}
	}
	return(Safe_Strncpy(buf, size, FormationStateNames[0].Name));
}
