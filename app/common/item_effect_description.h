// Earth & Beyond client (reconstruction): app\common\item_effect_description.h
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\common\item_effect_description.h (name assumed from
**	item_effect_description.cpp, the FAIL_IF of 0x83E5F0; no assert names the header)
**
**	An item's effects: what an item's info (item_info.h) holds twice, once for the effects the
**	item has when activated and once for those it has when equipped (item_effect_description.cpp,
**	client 0x83DB00-0x83E7C0). ItemEffectDescriptionClass moved here from client_item_property_builder.h,
**	where it was declared for its first caller; EffectGeneratorSummary is effect_description.h's.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef ITEM_EFFECT_DESCRIPTION_H  // NAME 1 [item_effect_description.h]: header name assumed from the client's item_effect_description.cpp
#define ITEM_EFFECT_DESCRIPTION_H

#include "shared/duration.h"
#include "effect_description.h"
#include <string>
#include <vector>

class PacketClass;

class ItemEffectParameterClass;

// An item's effects (0x28 bytes, aligned to 8 by its duration: an item's info holds one at +0x40 and one at +0x68)
class ItemEffectDescriptionClass  // NAME 3 agree qwen+sonnet: item_effect_description.cpp's 0x83E5F0
{
public:
	ItemEffectDescriptionClass();																		// 0x83DB00 (no effects, everything else 0)	// NAME 3 agree qwen+sonnet
	ItemEffectDescriptionClass(const std::vector<EffectGeneratorSummary> &effects, DurationClass duration, int unused, ItemEffectParameterClass *parameters);	// 0x83DB40 (no caller in the client)  // NAME 1 [unused, parameters, effects 2, duration 2]: what they are
	const std::vector<EffectGeneratorSummary> &Get_Effects() const { return(Effects); }	// NAME 3 agree qwen+sonnet: neutral
	void Clear_Effects();																				// 0x83DD40 (erases Effects)  // NAME 2: what it does
	bool Has_Effects() const;																			// 0x83DE30 (no caller in the client)  // NAME 2: what it returns
	int Get_Size();																						// 0x83DE70 (its bytes in a message)  // NAME 3 agree qwen+sonnet: what it returns
	void Write(PacketClass *raw);																	// 0x83DF10  // NAME 3 agree qwen+sonnet: what it does
	void Read(PacketClass *raw);																		// 0x83E040  // NAME 2: what it does
	std::string Get_Summary() const;																	// 0x83E3A0 (no caller in the client: each effect's summary and '#')  // NAME 3 agree qwen+sonnet: the client's 'summary_strings'
	void Set_Summary(const std::string &summary);														// 0x83E5F0 (an instance's Get_Instance_..._Effect_Info)  // NAME 3 agree qwen+sonnet: the client's 'summary_strings'

	std::vector<EffectGeneratorSummary> Effects;																// +0x00  // NAME 3 agree qwen+sonnet: the client's 'Effects.size()'
	DurationClass Duration;																				// +0x10 (written as an int, 'Time > INT_MAX')  // NAME 3 agree qwen+sonnet: its type
	float Unknown18;																					// +0x18 (Write 0x83DF10 sends it with PacketClass::Add(const float &))  // NAME 1: neutral
	int Range;																							// +0x1C (0x83DB40: the parameters' "Range", rounded)  // NAME 3 agree qwen+sonnet: the client's string
	int Radius;																							// +0x20 (0x83DB40: the parameters' "Radius", rounded)  // NAME 3 agree qwen+sonnet: the client's string
};

// What 0x83DB40 reads "Range" and "Radius" from (its second virtual function; no class of the client's known yet)
class ItemEffectParameterClass  // NAME 1: neutral, what it gives
{
public:
	virtual void Unknown_00() = 0;																		// NAME 1: neutral
	virtual void Get(const char *name, float *value) = 0;												// NAME 1: what it does
};

#endif
