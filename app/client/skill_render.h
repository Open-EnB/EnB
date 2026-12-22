// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\skill_render.h (name assumed from skill_render.cpp, whose __FILE__ is
**	'e:\build\beta\G\app\Client\skill_render.cpp' at 0xB91528; the client holds no string of this header)
**
**	What draws a skill's slot: the ability's indicators, its 'REACTOR_BAR1' gauge and its range gauge. Table 0xAFD664,
**	constructor 0x6A5EA0, destructor 0x6A6070 (deleting 0x6A6040), 0x5C bytes.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef SKILL_RENDER_H
#define SKILL_RENDER_H

#include "slot_data_render.h"

class GaugeGadget;	// gd_gauge.h
class ShortcutRangeGauge;	// shortcut_range_gauge.h
class SkillDataClass;
class SlotDataGadget;

class SkillRenderClass : public SlotDataRenderClass	// NAME 3 agree qwen+sonnet: (2 d24) / class-from-file (D24) for app\Client\skill_render.cpp
{
public:
	protected: SkillRenderClass(); friend SlotDataRenderClass *Unknown_6A90A0(int kind, SlotDataInterface *iface, RenderObjClass *robj); public:	// 0x6A5EA0	// NAME 5 thunk probable: protected constructor (IAE), the factory 0x6A90A0 a friend
	virtual ~SkillRenderClass();										// +0x04 0x6A6070 (deleting 0x6A6040)
	virtual bool Init(SlotDataClass *sd, RenderObjClass *robj);	// +0x08 0x6A6250  // NAME 5 thunk confirmed [sd 1, robj 2]
	virtual void Unknown_0C(std::string &out);							// +0x0C 0x6A6A80  // NAME 3 agree qwen+sonnet [out]: neutral
	virtual const char *Unknown_10(const char *serial_string);			// +0x10 0x6A6C00  // NAME 3 agree qwen+sonnet [serial_string]: as 0x6A90A0's assert
	virtual SkillRenderClass *Unknown_20() { return(this); }			// +0x20 0x6A6020
	virtual const char *Get_Tooltip_String(std::string *string);				// +0x28 0x6A7150  // NAME 5 thunk confirmed [string 2]; was Unknown_28: all five slots land
	virtual void Update_Render(bool force);								// +0x2C 0x6A6550  // NAME 5 thunk [force 3 agree]: neutral / thunk order confirmed, binary.md 5.11
	virtual TextureClass *Unknown_34();									// +0x34 0x6A6EA0
	virtual bool Unknown_38(Vector3 &color);							// +0x38 0x6A6EC0  // NAME 3 agree qwen+sonnet [color]: neutral
	virtual void Set_Slot(int slot);									// +0x40 0x6A7020  // NAME 5 thunk confirmed [slot 1]
	virtual void Unknown_44(SlotDataRenderClass *render);				// +0x44 0x6A6F90  // NAME 2 builder [render]: its FAIL_IF
	virtual const char *Unknown_4C();											// +0x4C 0x6A72C0

	void Set_Ability_Index(int ability, bool update);						// 0x6A72E0 (gd_attrb_skills.cpp's)  // NAME 5 thunk probable [ability 2, update 2] ; was Unknown_6A72E0
	int Get_34() { return(Ability); }									// (gd_attrb_skills.cpp's registers)  // NAME 1: neutral (D10)
	SkillDataClass *Peek_Skill_Data() const;								// 0x6A7310 (the slot data's skill; asserts 'sd', 'skill')  // NAME 5 thunk probable
	protected: void Set_Indicator(bool on, const RefCountPtr<RenderObjClass> &robj); public:	// 0x6A73C0 (onto or off the container)  // NAME 5 thunk probable agree qwen+sonnet [on 1 neutral, robj 1 neutral]; was Unknown_6A73C0: neutral: one access edit on the class, chance per slot in sigpass (probable)

	RefCountPtr<RenderObjClass> ActiveIndicator;								// +0x2C ('itemon01')	// NAME 3 agree qwen+sonnet; was Unknown2C
	GaugeGadget *Unknown30;										// +0x30 (the 'REACTOR_BAR1' gauge)  // NAME 2 builder
	int Ability;														// +0x34 (the ability; -1)	// NAME 3 agree qwen+sonnet; was Unknown34
	int SlotType;														// +0x38 (0 and 1: shortcuts, 2: the skill list)	// NAME 3 agree qwen+sonnet; was Unknown38
	RefCountPtr<RenderObjClass> ValidityIndicator;						// +0x3C ('item_dark')  // NAME 5 assert: skill_render.cpp l.114
	RefCountPtr<RenderObjClass> WrongTargetTypeIndicator;				// +0x40 ('item_noskill')  // NAME 5 assert: skill_render.cpp l.115
	RefCountPtr<RenderObjClass> RechargeIndicator;						// +0x44 ('item_timer')  // NAME 5 assert: skill_render.cpp l.116
	ShortcutRangeGauge *RangeGauge;										// +0x48 (the range gauge)	// NAME 3 agree qwen+sonnet; was Unknown48
	float TargetDistance;													// +0x4C (the target's distance; -1)	// NAME 3 agree qwen+sonnet; was Unknown4C
	float AbilityRange;													// +0x50 (the ability's range)	// NAME 3 agree qwen+sonnet; was Unknown50
	unsigned int LastFlags;												// +0x54 (the flags last shown)	// NAME 3 agree qwen+sonnet; was Unknown54
	bool Unknown58;														// +0x58 (ready, last shown)
};

SkillRenderClass *Unknown_6A7380(SlotDataGadget *gadget);			// 0x6A7380 (FAIL_IF '!slot_render')  // NAME 3 agree qwen+sonnet [gadget]: neutral

#endif
