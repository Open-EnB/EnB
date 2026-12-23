// Earth & Beyond client (reconstruction): app\common\item_info.h
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Common\item_info.h (name assumed from item_info.cpp,
**	whose asserts name the .cpp; no assert names the header)
**
**	An item's info: a sparse list of typed fields (an int, a float or a string each, keyed by an
**	ItemInfoEnum value) and the item's two effect descriptions. ITEM_BASE (opcode 37, pkitemba.h)
**	carries one per item template; an item instance's delta string is applied to a copy of it
**	(client_item_property_builder.cpp). item_info.cpp is client 0x83E7C0-0x842930.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef ITEM_INFO_H  // NAME 1 [item_info.h]: header name assumed from the client's item_info.cpp
#define ITEM_INFO_H

#include "refcount.h"
#include "item_effect_description.h"
#include <string>
#include <vector>

class PacketClass;

// Which field of an item's info (the client's asserts 'item_info <= ITEM_INFO_NONE' and
// 'item_info >= NUM_ITEM_INFO'; the values between them have no name in the client: named from
// client_item_property_builder.cpp's labels, D239)
enum ItemInfoEnum  // NAME 3 agree qwen+sonnet: the asserts' ITEM_INFO_NONE / NUM_ITEM_INFO and the parameter 'iteminfo'
{
	ITEM_INFO_NONE = -1,
	ITEM_INFO_00 = 0,							// 0: the builder's G_ASSERT(0): no property  // NAME 2: the builder's use
	ITEM_INFO_AMMO,							// 1: 'Ammo'  // NAME 2: the builder's use
	ITEM_INFO_AUTO_FIRE,					// 2: the auto-fire option  // NAME 2: the builder's use
	ITEM_INFO_PROFESSION_RESTRICTIONS,					// 3: the professions that can not use it (a mask; 0x52D900)  // NAME 2: the builder's use
	ITEM_INFO_COMBAT_LEVEL,					// 4: 'combat_level_required'  // NAME 2: the builder's use
	ITEM_INFO_DAMAGE,						// 5: 'Damage'  // NAME 2: the builder's use
	ITEM_INFO_DAMAGE_TYPE,							// 6: the type property's damage type  // NAME 2: the builder's use
	ITEM_INFO_EFFECT_RANGE,					// 7: 'Effect Range'  // NAME 2: the builder's use
	ITEM_INFO_EFFECT_RADIUS,				// 8: 'Effect Radius'  // NAME 2: the builder's use
	ITEM_INFO_ENERGY_USE,					// 9: 'Energy Use'  // NAME 2: the builder's use
	ITEM_INFO_ENERGY_DRAIN,					// 10: 'Energy Drain'  // NAME 2: the builder's use
	ITEM_INFO_EQUIP_SKILL,					// 11: the skill required to equip  // NAME 2: the builder's use
	ITEM_INFO_EXPLORE_LEVEL,				// 12: 'explore_level_required'  // NAME 2: the builder's use
	ITEM_INFO_13,							// 13: not read by the builder  // NAME 1: neutral (D10)
	ITEM_INFO_OVERALL_LEVEL,				// 14: 'total_level_required'  // NAME 2: the builder's use
	ITEM_INFO_MANEUVERABILITY,				// 15: 'Maneuverability'  // NAME 2: the builder's use
	ITEM_INFO_MAX_POWER,					// 16: 'Max Power'  // NAME 2: the builder's use
	ITEM_INFO_RACE,							// 17: a race that excludes another (0x52DB60: 1 the Progen, 2 the Jenquai)  // NAME 2: the builder's use
	ITEM_INFO_RACE_RESTRICTIONS,						// 18: the races that can not use it (a mask; 0x52E500)  // NAME 2: the builder's use
	ITEM_INFO_RANGE,						// 19: 'Range'  // NAME 2: the builder's use
	ITEM_INFO_RECHARGE,						// 20: 'Recharge' (energy)  // NAME 2: the builder's use
	ITEM_INFO_RELOAD_TIME,					// 21: 'Reload Time'  // NAME 2: the builder's use
	ITEM_INFO_ROUNDS_FIRED,					// 22: 'Rounds Fired'  // NAME 2: the builder's use
	ITEM_INFO_SHIELD_USE,					// 23: 'Shield Use'  // NAME 2: the builder's use
	ITEM_INFO_CAPACITY,						// 24: 'Capacity'  // NAME 2: the builder's use
	ITEM_INFO_SHIELD_DRAIN,					// 25: 'Shield Drain'  // NAME 2: the builder's use
	ITEM_INFO_SHIELD_RECHARGE,				// 26: 'Recharge' (shield)  // NAME 2: the builder's use
	ITEM_INFO_ACTIVATE_SKILL,				// 27: the skill required to activate  // NAME 2: the builder's use
	ITEM_INFO_ACTIVATE_SKILL_LEVEL,			// 28: its level  // NAME 2: the builder's use
	ITEM_INFO_SIGNATURE,					// 29: 'Signature'  // NAME 2: the builder's use
	ITEM_INFO_30,							// 30: not read by the builder  // NAME 1: neutral (D10)
	ITEM_INFO_THRUST,						// 31: 'Thrust'  // NAME 2: the builder's use
	ITEM_INFO_TRADE_LEVEL,					// 32: 'trade_level_required'  // NAME 2: the builder's use
	ITEM_INFO_WARP,							// 33: 'Warp'  // NAME 2: the builder's use
	ITEM_INFO_WARP_DRAIN,					// 34: 'Warp Drain'  // NAME 2: the builder's use
	ITEM_INFO_MODES,						// 35: 'Manufacturing' / 'Analyze' mode flags  // NAME 2: the builder's use
	ITEM_INFO_BUILD_VALUE,					// 36: 'Build Value'  // NAME 2: the builder's use
	ITEM_INFO_CRITICAL,						// 37: 'Critical'  // NAME 2: the builder's use
	NUM_ITEM_INFO = 38
};

// What ITEM_BASE's Info and an item's template info point at: 0x90 bytes, vtable 0xB08C34 over RefCountClass
// (Delete_This, the destructor 0x83F550).
class ItemInfoClass : public RefCountClass  // NAME 2: its file's name, D24 (ITEM_BASE's FAIL_IF '!Info'; D219 merged ItemTemplateInfoClass into it, D239 renamed it from ItemBaseInfoClass)
{
public: struct FieldStruct;
	ItemInfoClass();																				// 0x83F490
	ItemInfoClass(const ItemInfoClass &that);													// 0x83F710
	virtual ~ItemInfoClass();																		// 0x83F580 (0x83F550)
	const ItemInfoClass &operator=(const ItemInfoClass &that);										// 0x83F7E0  // NAME 5 thunk probable [that 2 builder]: const return on order

	void Reset();																						// 0x83F8A0 (no fields, no effects)  // NAME 2: what it does
	void Reset_Fields();																				// 0x83F940 (frees the strings)  // NAME 2: what it does
	void Reset_Effects();																				// 0x83F9E0  // NAME 2: what it does
	void Merge(const ItemInfoClass &that);															// 0x83FA10 (sets that's non-empty fields, copies its effects)  // NAME 2: what it does
	bool Has_Field(ItemInfoEnum iteminfo);																		// 0x83FD60  // NAME 2: what it returns
	int Get_Enum_Mapping(ItemInfoEnum iteminfo);																	// 0x83FDE0 (the field's index, 0xFF: none)  // NAME 2: what it returns
	unsigned int Get_Field_Count();																		// 0x83FE00  // NAME 2: what it returns
	int Get_Size();																						// 0x83FE30 (its bytes in a message)  // NAME 2: what it returns
	void Write(PacketClass *raw);																	// 0x83FEF0  // NAME 2: what it does
	void Read(PacketClass *raw);																		// 0x840030  // NAME 2: what it does
	void Set_Int(ItemInfoEnum iteminfo, int val, bool force);													// 0x840420 (a zero only when forced)  // NAME 2: what it does; NAME 1 [force]
	void Set_Float(ItemInfoEnum iteminfo, float val, bool force);												// 0x840540  // NAME 2: what it does; NAME 1 [force]
	void Set_String(ItemInfoEnum iteminfo, const char *val);														// 0x840670  // NAME 2: what it does
	void Set_String(ItemInfoEnum iteminfo, const std::string &val);												// 0x8407D0  // NAME 2: what it does
	int Get_Field_Info(unsigned int index);																// 0x840940 (the ItemInfoEnum of the field at index, ITEM_INFO_NONE: none)  // NAME 2: what it returns; NAME 1 [index]
	bool Get_String(std::string &val, unsigned int index);												// 0x840980 (the field at index as text)  // NAME 2: what it does
	bool Get_String(ItemInfoEnum iteminfo, std::string &val);													// 0x8409D0 (any field as text)  // NAME 2: what it does
	bool Get_Int(ItemInfoEnum iteminfo, int *val);																// 0x840A20  // NAME 2: what it does
	bool Get_Float(ItemInfoEnum iteminfo, float *val);															// 0x840AC0  // NAME 2: what it does
	void Set_Activated_Effects(const ItemEffectDescriptionClass &effects);								// 0x840B60  // NAME 2: what it does; NAME 1 [effects]
	void Set_Equip_Effects(const ItemEffectDescriptionClass &effects);									// 0x840DB0  // NAME 2: what it does
	FieldStruct *Add_Field(ItemInfoEnum iteminfo);															// 0x841000 (the field, added empty when missing)  // NAME 2 builder [iteminfo 2]: what it does
	FieldStruct *Find_Field(ItemInfoEnum iteminfo);															// 0x8410D0 (NULL: none)  // NAME 2 builder [iteminfo 2]: what it does
	bool Field_To_String(const FieldStruct *field, std::string &val);								// 0x841100 (does not use the info: its callers leave ecx as it is)  // NAME 2 builder [field 2, val 2]: what it does
	std::string Get_Delta();																			// 0x841410 ('id:value' per field, the text Apply_Delta reads)  // NAME 2: what it returns
	void Apply_Delta(const std::string &delta);															// 0x8417B0 (applies an encoded delta)  // NAME 2: what it does; NAME 1 [delta]

	const ItemEffectDescriptionClass &Get_Activated_Effects() const { return(ActivatedEffects); }	// (a one-member accessor, real code: lever 3, D246 2026-12-09, provisional; 0x527F40 reads it)  // NAME 3 agree qwen+sonnet: its member
	const ItemEffectDescriptionClass &Get_Equip_Effects() const { return(EquipEffects); }			// (a one-member accessor, real code: lever 3, D246 2026-12-09, provisional; 0x527F40 reads it)  // NAME 2: its member

	std::vector<FieldStruct> Fields;																// +0x08 (the client's 'Fields.size()')  // NAME 2 builder
	unsigned char EnumMapping[NUM_ITEM_INFO];															// +0x18 (the client's 'EnumMapping[iteminfo]': the field's index in Fields, 0xFF: none)
	ItemEffectDescriptionClass ActivatedEffects;														// +0x40  // NAME 3 agree qwen+sonnet: the instance's Get_Activated_Effect_Info delta is applied to it
	ItemEffectDescriptionClass EquipEffects;															// +0x68  // NAME 2: the instance's Get_Equip_Effect_Info delta is applied to it
};

// One field: which one, and its value by the field's type (_ItemField's table in item_info.cpp)
struct ItemInfoClass::FieldStruct	// NAME 5 thunk confirmed; was ItemFieldStruct: the asserts' 'field->ItemInfo' and '_ItemField'
{
	ItemInfoEnum ItemInfo;																						// +0x00 (the client's 'field->ItemInfo')  // NAME 5 assert: the client's 'field->ItemInfo' (typed ItemInfoEnum, was int)
	union {
		int Int;																						// +0x04  // NAME 2: its type
		float Float;																					// +0x04  // NAME 2: its type
		char *String;																					// +0x04 (new[]: the info owns it)  // NAME 2: its type
	};
};

#endif
