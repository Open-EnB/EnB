// Earth & Beyond client (reconstruction): app\client\ui_skill_info.h, a skill's information window (the client's
// ui_skill_info.cpp, 'e:\build\beta\G\app\Client\ui_skill_info.cpp' at 0xB8A3B8; this header's name is provisional,
// NAME 1). The object is 0x62B8E0-0x62D19F (its initialiser, then the constructor 0x62B930; the adjustor thunks 0x62D170 / 0x62D180 /
// 0x62D190 last); ui_slot_info.cpp's 0x630280 makes it, ui_skills.cpp's 0x62D540 shows a slot's skill in it.
#ifndef UI_SKILL_INFO_H  // NAME 1 [ui_skill_info.h]: provisional header name for ui_skill_info.cpp
#define UI_SKILL_INFO_H

#include "ui_slot_info.h"

class SkillDataClass;
class SkillRenderClass;
class SlotDataGadget;
class UISkillInfoAbilityClass;

// ui_skill_info.cpp's window (0xCC bytes; tables 0xAF7C64 / 0xAF7C58 / 0xAF7C4C / 0xAF7C34; 'SKILL_INFO_MAIN',
// 'fc_skillinfo.ini'): a skill's abilities, one row each, with the slot's shortcut button beside them
class SkillInfoInterface : public SlotInfoInterface  // NAME 5 thunk confirmed; was SkillInfoInterfaceClass: 6 of 13 slots land, chance 3.1e-14 (FS 2026-12-04)
{
public:
	SkillInfoInterface(ClientClass *client, SkillDataClass *skill);				// 0x62B930  // NAME 2 builder [client 1, skill 1]: what 0x630280 passes
	protected: virtual ~SkillInfoInterface(); public:															// 0x62BA70 (slot 0x62BA40)  // NAME 5 thunk confirmed
	virtual void Activate();																// 0x62C520 (beside the slot's shortcut: FAIL_IF '!window', '!scut_robj', '!bttn_sub')  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();																// 0x62C8E0 (the gadget let go)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D); (D10)
	virtual void Update_Render();																// 0x62C9B0 (UnknownA8: the gadget's bit 2 clear)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);														// 0x62C910 (key 1..n: the n-th ability into the shortcut)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual SkillInfoInterface *Unknown_8C() { return(this); }							// +0x8C 0x62BA20 (itself: ui_skills.cpp's 0x62D39B reads [eax+0xB0] of it)  // NAME 1: neutral (D10)
	virtual SlotDataClass *Peek_Slot_Data();													// +0x90 0x62C500 (SkillData)  // NAME 2 d24: override of the NAME 5 virtual
	virtual bool Unknown_94();																// +0x94 0x62BC40 (the abilities' rows rebuilt: FAIL_IF '!SkillRender', '!SkillData', '!font_group')  // NAME 1: neutral (D10)

	SkillDataClass *Peek_Skill_Data();														// 0x62C9E0 (no caller; FAIL_IF '!SkillData', its slot +0x14)  // NAME 5 thunk probable; was Unknown_62C9E0: neutral (D10)
	bool Set_Gadget(SlotDataGadget *gadget);										// 0x62CA20 (the gadget's skill render taken: FAIL_IF '!SkillRender'; NULL lets it go)  // NAME 3 agree qwen+sonnet [gadget 3 agree]; was Unknown_62CA20: what 0x62D540 passes
	void Clear_Abilities();																	// 0x62CBB0 (no caller: the rows removed)  // NAME 3 agree qwen+sonnet; was Unknown_62CBB0: neutral (D10)

	SlotDataGadget *UnknownB0;															// +0xB0 (the gadget shown)  // NAME 1: neutral (D10)
	RefCountPtr<SkillRenderClass> SkillRender;												// +0xB4 (its +0x38: 1 while shown here)  // NAME 3 agree qwen+sonnet: the FAIL_IFs'
	SkillDataClass *SkillData;																// +0xB8  // NAME 3 agree qwen+sonnet: the FAIL_IFs'
	std::vector<UISkillInfoAbilityClass *> UnknownBC;										// +0xBC (one per ability shown; Unknown_68's keys)  // NAME 1: neutral (D10)
};

#endif
