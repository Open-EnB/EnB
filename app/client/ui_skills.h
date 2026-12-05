// Earth & Beyond client (reconstruction): app\client\ui_skills.h, the skill windows' base (the client's ui_skills.cpp per
// its asserts, 'e:\build\beta\G\app\Client\ui_skills.cpp' at 0xB8A428; this header's name is provisional, NAME 1, D137).
// Laid out from the constructor 0x62D1F0 (over ui_slot_data.cpp's 0x62DE80) and its tables 0xAF7DBC / 0xAF7DB0 / 0xAF7DA4.
#ifndef UI_SKILLS_H  // NAME 1 [ui_skills.h]: provisional header name for ui_skills.cpp
#define UI_SKILLS_H

#include "ui_slot_data.h"

class SpaceClientClass;
class SkillDataClass;	// skill_data.h's (what 0x62D710 returns; ui_attrb_skills.cpp declares it as far as it calls it)

// ui_skills.cpp's window (0xBC bytes, constructor 0x62D1F0, destructor 0x62D300 (deleting 0x62D240)): the slots of the
// avatar's skills; the attributes tab (ui_attrb_skills.h) is over it
class SkillsInterface : public SlotDataInterface  // NAME 5 thunk confirmed; was SkillsInterfaceClass: 5 of 8 slots land, chance 4.7e-10 (FS 2026-12-04)
{
public:
	SkillsInterface(SpaceClientClass *client);						// 0x62D1F0  // NAME 5 thunk confirmed [client 2]
	virtual ~SkillsInterface();							// 0x62D300 (deleting 0x62D240)  // NAME 5 thunk confirmed
	virtual void One_Time();							// 0x62D330 (the base's, then the shortcut bar)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual SlotDataClass *Unknown_88();				// +0x88 0x62D270 (a new SkillDataClass)  // NAME 1 neutral
	virtual InterfaceMemberClass *Unknown_94() { return(this); }	// +0x94 0x5497A0 (inline: emitted with the attributes tab's table)  // NAME 1 neutral
	virtual bool Unknown_98(SlotDataGadget *gadget, KernelEventClass *event, unsigned int mask);	// +0x98 0x62D360 ('TextClick03.wav'; FAIL_IFs l.224 / 227 through 0x62D960)  // NAME 3 agree qwen+sonnet [gadget, event 1 neutral, mask 1 neutral]: the base's
	virtual bool Unknown_9C(int slot, bool arg);		// +0x9C 0x62DC00 (the skill has an ability at its level)  // NAME 1 [slot, arg]: the base's
	virtual bool Unknown_A0(SlotDataGadget *gadget);	// +0xA0 0x62D540 (FAIL_IF '!skill_info' l.148)  // NAME 3 agree qwen+sonnet [gadget]: the base's
	virtual void Unknown_A4(std::string &name, int index, int arg);	// +0xA4 0x62D590 (the skill's name, or 'Unknown Skill')  // NAME 1 [name, index, arg]: the base's
	virtual const char *Unknown_A8() { return("Skills"); }	// +0xA8 0x5497C0 (inline: emitted with the attributes tab's table)
	virtual SlotDataGadget *Unknown_AC(RenderObjClass *robj, const int *slot);	// +0xAC 0x62D6A0 (G_ASSERT 'render' l.168: the base's, its render a skill list's)  // NAME 1 [robj, slot]: the base's
	SkillDataClass *Get_Skill_Data();					// 0x62D710 (SlotData's slot +0x14)	// NAME 3 agree qwen+sonnet; was Unknown_62D710
	void Use_Ability(SlotDataGadget *gadget);	// 0x62D730 (FAIL_IFs '!skill_render' l.193, '!data' l.195: the ability used)  // NAME 3 agree qwen+sonnet [gadget 3 agree]; was Unknown_62D730: neutral
	void Unknown_62D960(SlotDataGadget *gadget, KernelEventClass *event);	// 0x62D960 (FAIL_IFs '!render' l.224, '!srender' l.227: a drag starts; ret 8, the second unused)  // NAME 3 agree qwen+sonnet [gadget, event 1 neutral]: neutral
	void On_Drop(SlotDataGadget *gadget);	// 0x62DA30 (FAIL_IFs l.242 / 277: a drop, onto the shortcut bar)  // NAME 3 agree qwen+sonnet [gadget 3 agree]; was Unknown_62DA30: neutral
};

#endif // UI_SKILLS_H
