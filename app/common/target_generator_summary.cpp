// Earth & Beyond client (reconstruction): the object at client 0x84B360 (INTERIM file name, see the notes at the end).
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include "target_generator_summary.h"

struct TargetSummaryStrings  // NAME 5 thunk confirmed
{
	std::string Scope;		// +0x00 ("to group", "to targets", ...)  // NAME 2: what it holds
	std::string Radius;		// +0x10 ("Effect Radius : %d")  // NAME 3 agree qwen+sonnet: what it holds
	int Unknown20;			// +0x20 (only ever copied here, never initialised)
	int Unknown24;			// +0x24 (likewise)
};

// 0x84B360 (the implicit destructor is 0x84B8A0, the implicit copy constructor 0x84B930)
TargetSummaryStrings Target_Summary_Text(unsigned char flags, int radius)	// NAME 2: what it does; NAME 1 [flags, radius]: neutral
{
	TargetSummaryStrings text;
	char buffer[128];
	sprintf(buffer, "Effect Radius : %d", radius);
	if (flags & TARGET_SUMMARY_GROUP) {
		text.Scope = "to group";
		text.Radius.assign(buffer);
		return(text);
	}
	if (flags & TARGET_SUMMARY_FRIEND) {
		if (flags & TARGET_SUMMARY_AOE) {
			text.Scope = "to targets";
			text.Radius.assign(buffer);
			return(text);
		}
		if (flags & TARGET_SUMMARY_POINTBLANK) {
			text.Scope = "to targets";
			return(text);
		}
		text.Scope = "to target";
		return(text);
	}
	if (flags & TARGET_SUMMARY_ENEMY) {
		if (flags & TARGET_SUMMARY_AOE) {
			text.Scope = "to enemies";
			text.Radius.assign(buffer);
			return(text);
		}
		if (flags & TARGET_SUMMARY_POINTBLANK) {
			text.Scope = "to enemies";
			text.Radius.assign(buffer);
			return(text);
		}
		text.Scope = "to enemy";
		return(text);
	}
	return(text);
}

// The flags type and its converters: one declaration, in this file's header (aux_roots_types.h held a copy)

#include "..\shared\unknown_4fac20.h"
#include "..\shared\unknown_4a1590.h"

static std::string The_Flag_Separator("|");	// 0xBF3F80 (the separator of the bits' names)  // NAME 3 agree qwen+sonnet; was Unknown_BF3F80: neutral (D10)

// One bit's name (0x14 bytes)
struct TargetGeneratorFlagEntryStruct	// NAME 3 agree qwen+sonnet; was TargetGeneratorFlagStruct: neutral (D10)
{
	// 0x84BCB0 (the implicit destructor is 0x84BDF0, the array's atexit 0x84BDC0)
	TargetGeneratorFlagEntryStruct(unsigned int flag, const char *name) : Flag(flag), Name(name) {}	// NAME 2 [flag, name]: what they hold

	unsigned int Flag;		// +0x00  // NAME 2: what it holds
	std::string Name;		// +0x04  // NAME 2: what it holds
};

// 0xBF3F90 (the client gives 'enemy' 8, as 'pointblank', where 0x84B360 reads 0x20)
static TargetGeneratorFlagEntryStruct Unknown_BF3F90[7] = {	// NAME 1: neutral (D10)
	TargetGeneratorFlagEntryStruct(TARGET_SUMMARY_NONE, "none"),
	TargetGeneratorFlagEntryStruct(TARGET_SUMMARY_SELF, "self"),
	TargetGeneratorFlagEntryStruct(TARGET_SUMMARY_GROUP, "group"),
	TargetGeneratorFlagEntryStruct(TARGET_SUMMARY_AOE, "aoe"),
	TargetGeneratorFlagEntryStruct(TARGET_SUMMARY_POINTBLANK, "pointblank"),
	TargetGeneratorFlagEntryStruct(TARGET_SUMMARY_FRIEND, "friend"),
	TargetGeneratorFlagEntryStruct(TARGET_SUMMARY_POINTBLANK, "enemy"),
};

// @0x84BE40
const char *Type_Name(TargetGeneratorSummaryBF)
{
	return("TargetGeneratorSummaryBF");
}
static inline const std::string &Unknown_Pass(const std::string &s) { return(s); }	// device (D302): inline-helper, holds 0x84BE60 (not exact, residue 23; without the layer 33: it holds the temporary's _Eos call, N35; DV5)	// NAME 1 neutral [Unknown_Pass 1, s 2]: neutral (D10): a pass-through on the split's one argument sends the temporary's _Eos out of line, as the client
// @0x84BE60
// NOT EXACT: register-only (res 13, was 23; value in ebx and found in value's slot; left: it in ebp vs edi, word hoisted before inner loop)
bool String_To_Value(const char *text, TargetGeneratorSummaryBF *value)
{
	*value = TARGET_SUMMARY_NONE;
	std::vector<std::string> list;
	Split_String(list, Unknown_Pass(std::string(text)), The_Flag_Separator);
	bool found = false;
	for (std::vector<std::string>::iterator it = list.begin(); it != list.end(); ++it) {
		const char *word = it->c_str();	// NAME 2 builder: the current split token
		for (unsigned int i = 0; i < sizeof(Unknown_BF3F90) / sizeof(Unknown_BF3F90[0]); i++) {
			const TargetGeneratorFlagEntryStruct &entry = Unknown_BF3F90[i];
			if (_stricmp(entry.Name.c_str(), word) == 0) {
				*value = (TargetGeneratorSummaryBF)(*value | entry.Flag);
				found = true;
				break;
			}
		}
	}
	return(found);
}

// @0x84C060
char *Value_To_String(char *buf, int size, TargetGeneratorSummaryBF value)
{
	std::string text;
	for (const TargetGeneratorFlagEntryStruct *entry = Unknown_BF3F90; entry < Unknown_BF3F90 + 7; entry++) {
		if (entry->Flag != 0 && (value & entry->Flag) == entry->Flag) {
			text += entry->Name + The_Flag_Separator;
		}
	}
	if (text.size() == 0) {
		return(NULL);
	}
	return(Safe_Strncpy(buf, size, text.c_str()));
}

/*
**	Reconstruction notes. The client holds no __FILE__ for this object: it starts after stredit.cpp's <string>
**	initialiser (0x84B330) and sits before vendor_defs.cpp (0x84C270), and it has no caller. Its neighbours 0x84BE40-0x84C060
**	are the converters of TargetGeneratorSummaryBF (aux_roots.h), whose 'self / group / aoe /
**	pointblank / friend / enemy' names are the bits read here (2 group, 4 aoe, 8 pointblank, 0x10 friend, 0x20 enemy): hence the
**	interim file name, D137, NAME 3. `text.Radius.assign(buffer)` against `= buffer`: the operator's extra inline level
**	put the seventh return's destructor out of line and merged it with the last return (0.82); assign on Scope instead of
**	Radius is exact as well, so which of the two the original used is not decided by the bytes.
*/
