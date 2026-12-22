// Earth & Beyond client (reconstruction): app\common\effect_description.h
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\common\effect_description.h (name assumed from
**	effect_description.cpp, its asserts' file; no assert names the header)
**
**	An effect's description: its name and description texts with '%value...%' tags the values
**	fill in (effect_description.cpp, client 0x8320D0-0x834D30), and an item's effect, an effect
**	description with its usage and flags (item_effect.cpp, client 0x834D30 on).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef EFFECT_DESCRIPTION_H  // NAME 1 [effect_description.h]: header name assumed from the client's effect_description.cpp
#define EFFECT_DESCRIPTION_H

#include <string>
#include <vector>
#include "unknown_835040.h"	// EffectGeneratorUsageBF (ItemEffectClass::Usage)

class PacketClass;

// An effect's usage (EffectGeneratorSummary::Usage) is an EffectGeneratorUsageBF (aux_roots.h; the client's
// Value_To_String 0x835590 names its values from item_effect.cpp's table: 0 'none', 1 'activated', 2 'permanent',
// 4 'toggled')

// An effect's texts and the values their '%value...%' tags show (0x50 bytes; the client has its implicit operator= out
// of line, 0x83EE00, called where EffectGeneratorSummary's own operator= 0x83EBF0 is inlined: the vector's insert 0x83E810)
class EffectDescription  // NAME 5 thunk confirmed; was EffectDescriptionClass: 6 of 16 slots land, chance 3.6e-11 (FS 2026-12-04)
{
public:
	EffectDescription();																			// 0x8320D0  // NAME 5 thunk confirmed
	EffectDescription(const std::string &unknown, const std::string &name, const std::string &description);	// 0x832200  // NAME 5 thunk confirmed [unknown 2, name 2, description 2]
	void Push_Name_Value(float value);																	// 0x832310  // NAME 5 thunk probable: what it does
	void Push_Description_Value(float value);															// 0x832530  // NAME 5 thunk probable: what it does
	void Get_Name_Values(std::vector<float> &values) const;												// 0x832750  // NAME 2: what it does
	void Get_Description_Values(std::vector<float> &values) const;										// 0x832930  // NAME 3 agree qwen+sonnet: what it does
	int Get_Size();																						// 0x832B10 (its bytes in a message)  // NAME 2: as the packets'
	void Write(PacketClass *raw);																	// 0x832B90  // NAME 2: as the packets'
	void Read(PacketClass *raw);																		// 0x832CA0  // NAME 2: as the packets'
	void Set_Name(const std::string &name);																// 0x832F20  // NAME 3 agree qwen+sonnet: what it does
	std::string Get_Name_Text() const;																	// 0x833D00 (the name with its values filled in)  // NAME 2: what it returns
	std::string Get_Description() const;															// 0x833D40 (the description with its values filled in)  // NAME 3 agree qwen+sonnet; was Get_Description_Text: what it returns
	std::string Get_Summary() const;																	// 0x833FE0 (the values as text)  // NAME 2: the client's 'summary_strings'
	void Set_Summary(const std::string &summary);														// 0x8342A0 (the values from that text)  // NAME 2: the client's 'summary_strings'

	std::string Unknown00;																				// +0x00  // NAME 1: neutral
	std::string Name;																					// +0x10 (filled with NameValues)  // NAME 2: the client's 'NameValues', 'name_and_description'
	std::string Description;																			// +0x20 (filled with DescriptionValues)  // NAME 3 agree qwen+sonnet: the client's 'DescriptionValues', 'name_and_description'
	std::vector<float> NameValues;																		// +0x30  // NAME 5 assert: effect_description.cpp l.347
	std::vector<float> DescriptionValues;																// +0x40  // NAME 5 assert: effect_description.cpp l.348
};

// An effect's targets: TargetGeneratorSummaryBF's bits (target_generator_summary.h; 0x83DB40 tests them as bit fields; sent as their 4 bytes)
struct ItemEffectFlagsStruct  // NAME 1: what it is
{
	unsigned Self : 1;	// 1  // NAME 2 builder: TargetGeneratorSummaryBF's 'self'; was Unknown0
	unsigned Group : 1;	// (0x83DB40: the effect uses the radius)  // NAME 2 builder: TargetGeneratorSummaryBF's 'group'; was Unknown1
	unsigned AOE : 1;	// (0x83DB40: the effect uses the range and the radius)  // NAME 2 builder: TargetGeneratorSummaryBF's 'aoe'; was Unknown2
	unsigned Pointblank : 1;	// (0x83DB40: the effect uses the radius)  // NAME 2 builder: TargetGeneratorSummaryBF's 'pointblank'; was Unknown3
	unsigned Target : 3;	// (0x83DB40: not 0, the effect uses the range)  // NAME 2 builder: TargetGeneratorSummaryBF's 'friend' 0x10, 'enemy' 0x20 and an unnamed 0x40; was Unknown4
};

// One effect of an item (0x58 bytes; its copy 0x5293B0 and destructors 0x5295C0 / 0x5296D0 are the implicit ones)
class EffectGeneratorSummary : public EffectDescription  // NAME 5 thunk confirmed: 14 of 22 slots, chance 2.7e-44; was ItemEffectClass
{
public:
	EffectGeneratorSummary();																					// 0x834D30
	EffectGeneratorSummary(const EffectDescription &description, EffectGeneratorUsageBF usage, ItemEffectFlagsStruct flags);	// 0x834D60 (no caller in the client)
	int Get_Size();																						// 0x834F20 (its bytes in a message)  // NAME 2: as the packets'
	void Write(PacketClass *raw);																	// 0x834F40  // NAME 2: as the packets'
	void Read(PacketClass *raw);																		// 0x834F80  // NAME 2: as the packets'
	std::string Get_Summary() const;																	// 0x834FC0 (one of the '#'-joined summary_strings)  // NAME 2: the client's 'summary_strings'
	void Set_Summary(const std::string &summary);														// 0x834FF0  // NAME 2: the client's 'summary_strings'
	bool Is_Group() const { return(Flags.Group); }			// (a one-member accessor, real code: lever 3, D246 2026-12-09, provisional; 0x83DB40 / 0x83E7C0 need it: without it the vector copy's _Ucopy inlines)  // NAME 2 builder; was Is_Unknown1  // PLACEMENT: provisional (D137): Is_Group / Is_AOE / Is_Pointblank / Has_Target as one-member accessors (lever 3); an out-of-line copy or a name would settle them
	bool Is_AOE() const { return(Flags.AOE); }			// (a one-member accessor, real code: lever 3, D246 2026-12-09, provisional; 0x83DB40 / 0x83E7C0 need it: without it the vector copy's _Ucopy inlines)  // NAME 2 builder; was Is_Unknown2
	bool Is_Pointblank() const { return(Flags.Pointblank); }			// (a one-member accessor, real code: lever 3, D246 2026-12-09, provisional; 0x83DB40 / 0x83E7C0 need it: without it the vector copy's _Ucopy inlines)  // NAME 2 builder; was Is_Unknown3
	bool Has_Target() const { return(Flags.Target != 0); }		// (a one-member accessor, real code: lever 3, D246 2026-12-09, provisional; 0x83DB40 / 0x83E7C0 need it: without it the vector copy's _Ucopy inlines)  // NAME 2 builder; was Is_Unknown4

	EffectGeneratorUsageBF Usage;																							// +0x50 (an EffectGeneratorUsageBF: 0x83DB40 gives an activated effect the duration)  // NAME 3 agree qwen+sonnet: the client's enum
	ItemEffectFlagsStruct Flags;																		// +0x54  // NAME 3 agree qwen+sonnet: what it is
};

#endif
