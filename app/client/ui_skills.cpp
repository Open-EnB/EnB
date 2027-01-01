// Earth & Beyond client (reconstruction): app\client\ui_skills.cpp, the skill windows' base (the client's file per its
// asserts, 'e:\build\beta\G\app\Client\ui_skills.cpp' at 0xB8A428). Notes at the end of the file.
#include "ui_skills.h"
#include "sclient.h"
#include "client.h"
#include "rendobj.h"
#include "skill_data.h"
#include "skill_render.h"
#include "gd_slot_data.h"
#include "skillnam.h"
#include "skill_ability_names.h"
#include "ui_scut_gadgets.h"
#include "..\packets\pkskill.h"
#include "..\audio\soundlib.h"
#include "..\kernel\kernel.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"









#include "drag_slot_data.h"	// DragSlotDataClass (SlotDataInterface's +0xA0)












#include "smouse.h"	// LoginUnknown18Class: the view's slot +0x44 (the software mouse) and its DragObject (+0x2C, the drag under way)
// (the stand-in UISkillsViewUnknown44Struct went, 2026-12-02; blank lines keep the asserts' __LINE__ values)






#include "ui_skill_info.h"	// SkillInfoInterface over ui_slot_info.h's SlotInfoInterface (SlotDataInterface's +0x9C)
























// 0x62D1F0
SkillsInterface::SkillsInterface(SpaceClientClass *client) :  // NAME 5 thunk confirmed
	SlotDataInterface(client)
{
	UnknownB8_3 = false;
	UnknownB0 = -1;
}

// 0x62D270
SlotDataClass *SkillsInterface::Unknown_88()
{
	return(new SkillDataClass((SpaceClientClass *)Client));
}

// 0x62D300
SkillsInterface::~SkillsInterface()
{
}

// 0x62D330
void SkillsInterface::One_Time()
{
	SlotDataInterface::One_Time();
	Create_Shortcut_UI();
}

// 0x62D360
bool SkillsInterface::Unknown_98(SlotDataGadget *gadget, KernelEventClass *event, unsigned int mask)  // NAME 1 neutral
{
	bool up = event->Up;
	bool right = (mask & (GadgetClass::RIGHTPRESS | GadgetClass::RIGHTHELD | GadgetClass::RIGHTRELEASE | GadgetClass::RIGHTUP)) != 0;  // NAME 2 builder: a right-button event (any RIGHT* flag)
	if (!up) {
		SoundLibrary::Play_2D_Sound("TextClick03.wav", 2);
	}
	SkillInfoInterface *info = SlotInfo->Unknown_8C();  // NAME 2 builder
	if (info && info->UnknownB0) {
		if (gadget == info->UnknownB0) {
			if (up) {
				info->Deactivate();
			}
			if (right) {
				return(true);
			}
		} else {
			info->Deactivate();
		}
	}
	if (!SlotDataInterface::Unknown_98(gadget, event, mask) && !right) {
		if (mask & GadgetClass::WHEEL) {
			if (up) {
				Use_Ability((SlotDataGadget *)gadget->As_SlotDataShortcutGadget());
				return(true);
			}
		} else {
			if (up) {
				On_Drop(gadget);
				return(true);
			}
			Unknown_62D960(gadget, event);
		}
	}
	return(true);
}








// 0x62D540
bool SkillsInterface::Unknown_A0(SlotDataGadget *gadget)  // NAME 1 neutral
{
	SkillInfoInterface *skill_info = SlotInfo->Unknown_8C();  // NAME 2 builder
	FAIL_IF(!skill_info) return(false);
	return(skill_info->Set_Gadget(gadget));
}

// 0x62D590
void SkillsInterface::Unknown_A4(std::string &name, int index, int arg)  // NAME 1 neutral
{
	const char *skill = SkillNamesDatabase::Unknown_818200(index);
	name = skill ? skill : "Unknown Skill";
}





// 0x62D6A0
SlotDataGadget *SkillsInterface::Unknown_AC(RenderObjClass *robj, const int *slot)  // NAME 1 neutral
{
	SlotDataGadget *gadget = SlotDataInterface::Unknown_AC(robj, slot);	// NAME 3 agree qwen+sonnet
	SkillRenderClass *render = Unknown_6A7380(gadget);
	if (render) render->SlotType = 2; else G_ASSERT(render);
	return(gadget);
}

// 0x62D710
SkillDataClass *SkillsInterface::Get_Skill_Data()
{
	return(SlotData->Unknown_14());
}









// (the send's two Client reads go through the inline InterfaceMemberClass::Get_Client: read plainly, ebp goes to skill_render and this is spilled)
// 0x62D730
void SkillsInterface::Use_Ability(SlotDataGadget *gadget)
{
	if (!gadget) return;
	if (gadget->Get_Slot() == -1) return;
	SkillRenderClass *skill_render = Unknown_6A7380(gadget);
	FAIL_IF(!skill_render) return;
	SkillDataClass *data = skill_render->Peek_Skill_Data();
	FAIL_IF(!data) return;
	SkillAbilityDataPeekClass abilities = data->SkillAbilities;
	int ability = skill_render->Ability;
	if (ability != -1) {
		if (!abilities.Can_Be_Used_While_Incapacitated(ability) && Client->As_Space_Client()->Is_Incapacitated()) {
			Client->As_Space_Client()->Show_Message(CHAT_TYPE_ERROR_CONTEXT, "Cannot perform action while incapacitated.", 0);
		} else {
			Get_Client()->Send_Packet(&SkillAbilityPacketClass(Get_Client()->Get_Avatar_ID(), 0, ability));
		}
	}
}











// 0x62D960
void SkillsInterface::Unknown_62D960(SlotDataGadget *gadget, KernelEventClass *event)  // NAME 1 neutral
{
	if (View->Unknown_44()->DragObject == NULL) {
		int slot = gadget->Get_Slot();
		SlotDrag->Unknown_685500(slot, 1, false);
		SlotDataRenderClass *render = SlotDrag->SlotRender;	// NAME 2 builder
		FAIL_IF(!render) return;
		SkillRenderClass *srender = render->Unknown_20();

		FAIL_IF(!srender) return;
		srender->Unknown_44(Unknown_6A7380(gadget));
	}
}






// 0x62DA30
void SkillsInterface::On_Drop(SlotDataGadget *gadget)
{
	if (View->Unknown_44()->DragObject == SlotDrag) {
		int from_slot = gadget->Get_Slot();
		FAIL_IF(from_slot != SlotDrag->Get_Slot()) return;
		if (!SlotDrag->Drop()) {
			Use_Ability((SlotDataGadget *)gadget->As_SlotDataShortcutGadget());
			return;
		}
		SlotDrag->Cancel();
		if (from_slot != -1) {
			GadgetClass *target = GadgetClass::Find_Under_Pointer(Client->As_Space_Client()->GadgetList, true, false);	// NAME 2 builder
			if (target) {
				UIScutProxyGadgetClass *button = target->As_UIScutProxyGadget();	// NAME 2 builder
				if (button && ShortcutUI) {
					SkillRenderClass *render = Unknown_6A7380(gadget->As_SlotDataGadget());	// NAME 2 builder
					int ability = render->Ability;
					int slot = render->Get_Slot();
					RenderObjGadgetClass *shortcut = ShortcutUI->Create_Shortcut(from_slot, button);
					SkillRenderClass *new_render = Unknown_6A7380(shortcut->As_SlotDataGadget());	// NAME 2 builder



















					FAIL_IF(!new_render) return;
					new_render->Set_Ability_Index(ability, true);
					new_render->Set_Slot(slot);
					ShortcutUI->Save_Current();
				}
			}
		}
	}
}

// 0x62DC00
bool SkillsInterface::Unknown_9C(int slot, bool arg)  // NAME 1 neutral
{
	const SkillAbilitiesStruct &abilities = SkillAbilityDatabase::Get_Skill_Abilities(slot);	// NAME 2 builder: abilities for this skill
	if (abilities.NumActivatable) {
		unsigned int level = Get_Skill_Data()->Skills.Level(slot);  // NAME 2 builder
		for (std::vector<Unknown815320Struct *>::const_iterator it = abilities.Abilities.begin(); it != abilities.Abilities.end(); it++) {
			if ((*it)->Unknown1C && (*it)->Unknown18 <= level) {
				return(true);
			}
		}
	}
	return(false);
}


/*
**	Notes (SK1, 2026-11-09).
**	The object runs from before 0x62D1F0 (its PermStringInit static, 0xBE5E50) to the adjustor thunks 0x62DCB0 /
**	0x62DCC0. SkillsInterface is the class-from-file name (D24) of the window ui_attrb_skills.h's attributes tab is over
**	(it was flattened there as Unknown62D1F0Class). MessageCount from the pseudocode, the asserts on the client's lines;
**	the functions so marked (D64) are functional only. 0x62D360 inlines 0x62D960 (its FAIL_IFs l.224 / 227).
*/
