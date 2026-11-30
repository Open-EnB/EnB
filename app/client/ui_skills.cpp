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
// What InterfaceClass's +0x40 points to, as far as this file calls it (as ui_inv.cpp declares it)
class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();					// +0x18
};

#include "drag_slot_data.h"	// SlotDragClass (SlotDataInterface's +0xA0)












struct UISkillsViewUnknown44Struct	// NAME 1: neutral (D10): the view's slot +0x44, as this file reads it (as ui_inv.cpp's)
{
	char Unknown00[0x2C];
	SlotDragClass *Unknown2C;						// +0x2C (the drag under way)
};



#include "ui_skill_info.h"	// SkillInfoInterfaceClass over ui_slot_info.h's SlotInfoInterfaceClass (SlotDataInterface's +0x9C)
























// 0x62D1F0
SkillsInterfaceClass::SkillsInterfaceClass(SpaceClientClass *client) :
	SlotDataInterface(client)
{
	UnknownB8_3 = false;
	UnknownB0 = -1;
}

// 0x62D270
SlotDataClass *SkillsInterfaceClass::Unknown_88()
{
	return(new SkillDataClass((SpaceClientClass *)Client));
}

// 0x62D300
SkillsInterfaceClass::~SkillsInterfaceClass()
{
}

// 0x62D330
void SkillsInterfaceClass::Unknown_54()
{
	SlotDataInterface::Unknown_54();
	Create_Shortcut_UI();
}

// 0x62D360
bool SkillsInterfaceClass::Unknown_98(SlotDataGadget *gadget, KernelEventClass *event, unsigned int mask)
{
	bool up = event->Up;
	bool right = (mask & 0xF0) != 0;
	if (!up) {
		SoundLibrary::Play_2D_Sound("TextClick03.wav", 2);
	}
	SkillInfoInterfaceClass *info = SlotInfo->Unknown_8C();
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
		if (mask & 0x1000) {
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
bool SkillsInterfaceClass::Unknown_A0(SlotDataGadget *gadget)
{
	SkillInfoInterfaceClass *skill_info = SlotInfo->Unknown_8C();
	FAIL_IF(!skill_info) return(false);
	return(skill_info->Set_Gadget(gadget));
}

// 0x62D590
void SkillsInterfaceClass::Unknown_A4(std::string &name, int index, int arg)
{
	const char *skill = SkillNamesDatabase::Unknown_818200(index);
	name = skill ? skill : "Unknown Skill";
}





// 0x62D6A0
SlotDataGadget *SkillsInterfaceClass::Unknown_AC(RenderObjClass *robj, const int *slot)
{
	SlotDataGadget *gadget = SlotDataInterface::Unknown_AC(robj, slot);	// NAME 3 agree qwen+sonnet
	SkillRenderClass *render = Unknown_6A7380(gadget);
	if (render) render->SlotType = 2; else G_ASSERT(render);
	return(gadget);
}

// 0x62D710
SkillDataClass *SkillsInterfaceClass::Get_Skill_Data()
{
	return(SlotData->Unknown_14());
}









// 0x62D730
// NOT EXACT: functional (D64), from the pseudocode
void SkillsInterfaceClass::Use_Ability(SlotDataGadget *gadget)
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
		if (!abilities.Get_Can_Be_Used_While_Incapacitated(ability) && Client->As_Space_Client()->Unknown_750B60()) {
			Client->As_Space_Client()->Unknown_74D990(0x11, "Cannot perform action while incapacitated.", 0);
		} else {
			((ClientClass *)Client)->Send_Packet(&SkillAbilityPacketClass(((ClientClass *)Client)->AvatarID, 0, ability));
		}
	}
}











// 0x62D960
void SkillsInterfaceClass::Unknown_62D960(SlotDataGadget *gadget, KernelEventClass *event)
{
	if (((UISkillsViewUnknown44Struct *)View->Unknown_44())->Unknown2C == NULL) {
		int slot = gadget->Get_Slot();
		SlotDrag->Unknown_685500(slot, 1, false);
		SlotDataRenderClass *render = SlotDrag->SlotRender;
		FAIL_IF(!render) return;
		SkillRenderClass *srender = render->Unknown_20();

		FAIL_IF(!srender) return;
		srender->Unknown_44(Unknown_6A7380(gadget));
	}
}






// 0x62DA30
void SkillsInterfaceClass::On_Drop(SlotDataGadget *gadget)
{
	if (((UISkillsViewUnknown44Struct *)View->Unknown_44())->Unknown2C == SlotDrag) {
		int from_slot = gadget->Get_Slot();
		FAIL_IF(from_slot != SlotDrag->Get_Slot()) return;
		if (!SlotDrag->Drop()) {
			Use_Ability((SlotDataGadget *)gadget->As_SlotDataShortcutGadget());
			return;
		}
		SlotDrag->Cancel();
		if (from_slot != -1) {
			GadgetClass *target = GadgetClass::Unknown_65F5F0((GadgetListManagerClass *)Client->As_Space_Client()->Unknown1278, true, false);
			if (target) {
				UIScutProxyGadgetClass *button = (UIScutProxyGadgetClass *)target->As_UIScutProxyGadget();
				if (button && ShortcutUI) {
					SkillRenderClass *render = Unknown_6A7380((SlotDataGadget *)gadget->As_SlotDataGadget());
					int ability = render->Ability;
					int slot = render->Get_Slot();
					RenderObjGadgetClass *shortcut = ShortcutUI->Create_Shortcut(from_slot, button);
					SkillRenderClass *new_render = Unknown_6A7380((SlotDataGadget *)shortcut->As_SlotDataGadget());



















					FAIL_IF(!new_render) return;
					new_render->Unknown_6A72E0(ability, true);
					new_render->Set_Slot(slot);
					ShortcutUI->Save_Current();
				}
			}
		}
	}
}

// 0x62DC00
bool SkillsInterfaceClass::Unknown_9C(int slot, bool arg)
{
	const SkillAbilitiesStruct &abilities = SkillAbilityNamesDatabase::Get_Skill_Abilities(slot);
	if (abilities.NumActivatable) {
		unsigned int level = Get_Skill_Data()->Skills.Get_Level(slot);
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
**	0x62DCC0. SkillsInterfaceClass is the class-from-file name (D24) of the window ui_attrb_skills.h's attributes tab is over
**	(it was flattened there as Unknown62D1F0Class). MessageCount from the pseudocode, the asserts on the client's lines;
**	the functions so marked (D64) are functional only. 0x62D360 inlines 0x62D960 (its FAIL_IFs l.224 / 227).
*/
