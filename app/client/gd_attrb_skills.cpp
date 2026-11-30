// Earth & Beyond client (reconstruction): app\client\gd_attrb_skills.cpp, the attributes tab's skill gadget
// (the client's file per its asserts, 'e:\build\beta\G\app\Client\gd_attrb_skills.cpp' at 0xB8CCCC). Notes at the end.
#include "..\shared\auxdata\permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include <stdio.h>
#include <string>
#include <vector>
#include "..\shared\g_assert.h"
#include "gd_attrb_skills.h"
#include "ui_attrb_skills.h"
#include "fontmanager.h"
#include "assetmgr.h"
#include "rendobj.h"
#include "texture.h"
#include "..\shared\split_string.h"
#include "gd_slot_data.h"
#include "skill_render.h"
extern const int TooltipWidth;	// 0xB0804C: 40, the tooltip's width (read as an int, so not a literal; no other reader)  // NAME 3 agree qwen+sonnet; was Unknown_B0804C: neutral (D10)
#define MAX_SKILLS 11	// NAME 2 builder: the assert's; the dots' array
// What the skill data holds about a skill, as far as this file calls it (0x6A5440's class, at the data's +0x50)
struct SkillLevelAvailabilityStruct { int Unknown00; int Unknown04; };	// NAME 1: neutral (D10), as ui_attrb.cpp's
class SkillDataPeekClass	// NAME 1: neutral (D10), as ui_attrb_skills.cpp's
{
public:
	bool Unknown_6A5470(int skill);	SkillLevelAvailabilityStruct &Get_Availability(int skill);	int Get_Level(int skill);	int Get_Max_Skill_Levels(int skill);	// NAME 3 agree qwen+sonnet [skill 3 agree]: neutral
};
// ui_attrb_skills.cpp's list (0x62D710's answer); its reference count sits at +0x18 here
class Unknown6A7A00Base { public: virtual void Unknown_00(); char Unknown04[0x14]; };	// NAME 1: neutral (D10)
class SkillDataClass : public Unknown6A7A00Base, public RefCountClass	// NAME 1: neutral (D10)
{
public:
	char Unknown20[0x30];	SkillDataPeekClass Unknown50;	// +0x50
};








struct Unknown815320Struct { char Unknown00[0x10]; int Unknown10; int Skill; unsigned int Unknown18; bool Unknown1C; unsigned int Get_18() { return(Unknown18); } };	// NAME 3 agree qwen+sonnet [Skill, Unknown815320Struct 1 neutral, Unknown00 1 neutral, Unknown10 1 neutral, Unknown18 1 neutral, Unknown1C 1 neutral, Get_18 1 neutral]; was Unknown14: neutral (D10)

struct SkillAbilitiesStruct { std::vector<Unknown815320Struct *> Abilities; int Unknown10; };	// NAME 3 agree qwen+sonnet [Abilities, SkillAbilitiesStruct]: its assert / was Unknown8155B0Struct
class SkillAbilityNamesDatabase { public: static Unknown815320Struct *Get_Ability(int ability); static const SkillAbilitiesStruct &Get_Skill_Abilities(int skill); };	// NAME 3 agree qwen+sonnet; was Unknown_815320: neutral (D10)
class SkillNamesDatabase { public: static const char *Unknown_818200(int skill); static const char *Get_Skill_Description(int skill); static const char *Unknown_8182A0(int skill, int level);	// as ui_attrb.cpp	// NAME 3 agree qwen+sonnet [skill 3 agree]; was Unknown_818250
	static unsigned int Unknown_8185C0(int skill, int index); };	// NAME 1: neutral (D10)
bool Unknown_496960(RenderObjClass *robj, float x, float y, const LayerClass &layer);	// ro_funcs.cpp's  // NAME 1: neutral (D10)
void Unknown_496AE0(RenderObjClass *robj, bool make_geometry_unique);	// ro_funcs.cpp's  // NAME 1: neutral (D10)
bool Unknown_495FD0(RenderObjClass *robj, TextureClass *texture, int stage);	// ro_funcs.cpp's  // NAME 1: neutral (D10)

// 0x662DC0
AttributeSkillsGadget::AttributeSkillsGadget() :
	ButtonGadgetClass((RenderObjClass *)NULL, 5, 3),
	Unknown6C(-1),
	Unknown88(-1),
	Unknown104(0),
	MaxLevels(MAX_SKILLS),
	Unknown10C(false),
	IsLarge(false),
	Unknown110(0)
{
	Unknown70 = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("TSI12D"));
	Unknown_496AE0(Unknown70.Peek(), 1);
	Unknown100 = Create_NEW(new FontSys("SKILL_NAME_ATT", 0, NULL));
	Unknown70->Add_Sub_Object_To_Bone(Unknown100.Peek(), "DESC00");
	LargeBttn = Create_Get(Unknown70->Get_Sub_Object_By_Name("HIGHLIGHT01"));












	G_ASSERT(LargeBttn);
	SmallBttn = Create_Get(Unknown70->Get_Sub_Object_By_Name("HIGHLIGHT00")); G_ASSERT(SmallBttn);
	LargeDarken = Create_Get(Unknown70->Get_Sub_Object_By_Name("DARKEN01")); G_ASSERT(LargeDarken);
	SmallDarken = Create_Get(Unknown70->Get_Sub_Object_By_Name("DARKEN00")); G_ASSERT(SmallDarken);
	UpgradeRObj = Create_Get(Unknown70->Get_Sub_Object_By_Name("UP00")); G_ASSERT(UpgradeRObj);
	LargeDarken->Set_Sort_Level(Unknown100->Get_Sort_Level() - 1);
	SmallDarken->Set_Sort_Level(Unknown100->Get_Sort_Level() - 1);
	char name[0x41];
	int lp;
	for (lp = 0; lp < MAX_SKILLS; lp++) {
		_snprintf(name, 0x41, "DOT00_%02d", lp);
		LevelDots[lp] = Create_Get(Unknown70->Get_Sub_Object_By_Name(name));
	}
	for (lp = 0; lp < 7; lp++) {
		_snprintf(name, 0x41, "SKILL_BOX%02d", lp);
		AbilityIconBox[lp] = Create_Get(Unknown70->Get_Sub_Object_By_Name(name));





		G_ASSERT(AbilityIconBox[lp]);
		_snprintf(name, 0x41, "ICON_BOX%02d", lp);
		AbilityIcons[lp] = Create_Get(Unknown70->Get_Sub_Object_By_Name(name));

		G_ASSERT(AbilityIcons[lp]);
	}
	RenderObjGadgetClass::Set_Render_Obj(SmallBttn.Peek());
}

// 0x6636E0
AttributeSkillsGadget::~AttributeSkillsGadget()
{
	RenderObjGadgetClass::Set_Render_Obj(NULL);
	Unknown100->Remove();
}

// 0x663950
bool AttributeSkillsGadget::Is_Over(float x, float y)
{
	if (RenderObjGadgetClass::Is_Over(x, y)) {
	bool changed = false;
	if (Unknown88 != -1) {
		if (Unknown_496960(LevelDots[Unknown88].Peek(), x, y, Layer)) {
			return(true);
		}
		Unknown88 = -1;
		changed = true;
	}
	RefCountPtr<RenderObjClass> dot;
	for (int lp = 0; lp < MaxLevels; lp++) {






		FAIL_IF(lp >= MAX_SKILLS) break;
		dot = LevelDots[lp];
		if (dot && Unknown_496960(dot.Peek(), x, y, Layer)) {
			Unknown88 = lp;
			changed = true;
			break;
		}
	}
	if (changed) {
		Unknown_664C60();
	}
	return(true);
	} else {
		if (Unknown88 != -1) {
			Unknown88 = -1;
			Unknown_664C60();
		}
		return(false);
	}
}

// 0x663B50
RenderObjClass *AttributeSkillsGadget::Unknown_24(Vector3 *position, float *frame, bool indicator)
{
	if (Unknown88 != -1) {
		*position = LevelDots[Unknown88]->Get_Position();
		return(LevelDots[Unknown88].Peek());
	}
	return(RenderObjGadgetClass::Unknown_24(position, frame, indicator));
}

// 0x663BE0
void AttributeSkillsGadget::Unknown_A4(bool arg)
{

	FAIL_IF(!AttachTo) return;
	SkillDataClass &data = *SkillData;
	if (!arg && !data.Unknown50.Unknown_6A5470(Unknown6C)) {
		return;
	}
	SkillLevelAvailabilityStruct *info = &(*SkillData).Unknown50.Get_Availability(Unknown6C);
	Unknown104 = data.Unknown50.Get_Level(Unknown6C);
	MaxLevels = data.Unknown50.Get_Max_Skill_Levels(Unknown6C);
	Unknown10C = info->Unknown04 == 0;
	if (info->Unknown00 != 4) {
		Unknown10C = false;
	}
	if (Unknown104 > 0) {
		if (IsLarge) {
			LargeDarken->Set_Hidden(true);
		} else {
			SmallDarken->Set_Hidden(true);
		}
	} else {
		if (IsLarge) {
			LargeDarken->Set_Hidden(false);
		} else {
			SmallDarken->Set_Hidden(false);
		}
	}
	UpgradeRObj->Set_Hidden(!Unknown10C);
	Unknown_6649F0();
	Unknown_664C60();
}

// 0x663DA0
void AttributeSkillsGadget::Unknown_28(LayerClass *layer)
{
	for (std::vector<SlotDataGadget *>::iterator it = SlotGadgets.begin(); it != SlotGadgets.end(); it++) {
		(*it)->Unknown_28(layer);
	}
	RenderObjGadgetClass::Unknown_28(layer);
}

// 0x663DF0
int AttributeSkillsGadget::Unknown_663DF0(AttributeSkillsInterface *ui, int skill, int index)
{















	FAIL_IF(!ui) return(-1);


	FAIL_IF(AttachTo) return(-1);
	FAIL_IF(SkillData) return(-1);

	FAIL_IF(!LargeBttn) return(-1);
	FAIL_IF(!SmallBttn) return(-1);
	FAIL_IF(!LargeDarken) return(-1);
	FAIL_IF(!SmallDarken) return(-1);
	AttachTo = ui->InterfaceMesh;

	FAIL_IF(!AttachTo) return(-1);
	SkillData = Create_Peek(ui->Get_Skill_Data());
	Unknown6C = skill;
	Unknown100->Change_Text(SkillNamesDatabase::Unknown_818200(skill), 0);
	const SkillAbilitiesStruct &skill_a = SkillAbilityNamesDatabase::Get_Skill_Abilities(skill);
	int count = 0;
	Unknown110 = skill_a.Unknown10;
	std::vector<Unknown815320Struct *>::const_iterator it = skill_a.Abilities.begin();
	for (int lp = 0; lp < 7; lp++) {
		RefCountPtr<RenderObjClass> a_robj = AbilityIcons[lp];
		RefCountPtr<RenderObjClass> box_robj = AbilityIconBox[lp];









		FAIL_IF(!a_robj) continue;
		FAIL_IF(!box_robj) continue;
		a_robj->Set_Hidden(true);
		box_robj->Set_Hidden(true);
		if (it == skill_a.Abilities.end()) {
			continue;
		}
		Unknown815320Struct *ability = *it;
		if (ability) {
			if (ability->Unknown1C && ability->Unknown18 <= SkillNamesDatabase::Unknown_8185C0(Unknown6C, index)) {
				SlotDataGadget *gadget = ui->Unknown_AC(a_robj.Peek(), &Unknown6C);
				if (gadget) {
					SlotGadgets.push_back(gadget);
					count++;
					SkillRenderClass *skill_render = Unknown_6A7380(gadget);
					if (skill_render) {
						skill_render->Unknown_6A72E0(ability->Unknown10, true);
					} else {











						G_ASSERT(skill_render);
					}
				} else {
					G_ASSERT(gadget);
				}
			}
		} else {

			G_ASSERT(ability);
		}
		it++;
	}



	G_ASSERT(it == skill_a.Abilities.end());
	if (count != Unknown110) {
		Unknown110 = count;
	}
	return(Unknown110);
}

// 0x664430
void AttributeSkillsGadget::Unknown_664430()
{
	Hide();
	AttachTo = NULL;
	SkillData = NULL;
	Unknown6C = -1;
	Unknown110 = 0;
	SlotGadgets.clear();
}

// 0x664500
void AttributeSkillsGadget::Unknown_664500()
{
	for (std::vector<SlotDataGadget *>::iterator it = SlotGadgets.begin(); it != SlotGadgets.end(); it++) {
		SlotDataGadget *gadget = *it;
		if (gadget->Is_Enabled()) {
			Unknown815320Struct *ability = SkillAbilityNamesDatabase::Get_Ability(Unknown_6A7380(gadget)->Get_34());
			bool on = ability->Get_18() <= (unsigned int)Unknown104;	// NAME 3 agree qwen+sonnet
			if (on != gadget->ReportEvents) {
				gadget->Unknown_670C90(on);
				gadget->Unknown_66C2D0();
				gadget->Unknown_66C360();
			}
		}
	}
}

// 0x6645A0
int AttributeSkillsGadget::Unknown_6645A0(int level, bool arg)
{
	if (Unknown88 != -1) {
		Unknown88 = -1;
		Unknown_664C60();
	}














	FAIL_IF(!AttachTo) return(0);
	char bone[0x40];
	_snprintf(bone, 0x40, "FILL_BONE%02d", level);
	AttachTo->Add_Sub_Object_To_Bone(Unknown70.Peek(), bone);
	IsLarge = Unknown110 && arg;
	LargeBttn->Set_Hidden(!IsLarge);
	SmallBttn->Set_Hidden(IsLarge);
	Set_Render_Obj(IsLarge ? LargeBttn.Peek() : SmallBttn.Peek());
	LargeDarken->Set_Hidden(true);
	SmallDarken->Set_Hidden(true);
	Unknown_664890(false);
	Unknown_A4(true);
	if (arg) {
		int lp = 0;
		for (std::vector<SlotDataGadget *>::iterator it = SlotGadgets.begin(); it != SlotGadgets.end(); it++) {
			SlotDataGadget *gadget = *it;
			AbilityIconBox[lp++]->Set_Hidden(false);
			gadget->Enable(true);
			gadget->Unknown_8C(false);
			SkillRenderClass *skill_render = Unknown_6A7380(gadget);











			FAIL_IF(!skill_render) continue;
			Unknown815320Struct *ability = SkillAbilityNamesDatabase::Get_Ability(skill_render->Get_34());
			gadget->Unknown_670C90(ability->Get_18() <= (unsigned int)Unknown104);
		}
	}
	Unknown_66B770Class::Enable(true);
	return(Unknown110);
}

// 0x6647F0
void AttributeSkillsGadget::Hide()
{
	if (Is_Enabled()) {
		Unknown_66B770Class::Enable(false);
		int lp = 0;
		for (std::vector<SlotDataGadget *>::iterator it = SlotGadgets.begin(); it != SlotGadgets.end(); it++) {
			SlotDataGadget *gadget = *it;
			gadget->Enable(false);
			gadget->Unknown_8C(true);
			gadget->Unknown_670C90(false);
			AbilityIconBox[lp++]->Set_Hidden(true);
		}
		Unknown70->Remove();
	}
}

// 0x664890
void AttributeSkillsGadget::Unknown_664890(bool on)
{
	RefCountPtr<TextureClass> texture;
	if (on) {
		texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("I_BLANK_SEL.tga", MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
	} else {
		texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("co0101.tga", MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
	}
	if (texture) {
		Set_Texture(texture.Peek());
	}
}

// 0x6649F0
void AttributeSkillsGadget::Unknown_6649F0()
{
	int lp;
	for (lp = 0; lp < Unknown104; lp++) {
		if (LevelDots[lp]) {
			Unknown_664AE0(lp, 1);
			LevelDots[lp]->Set_Hidden(false);
		}
	}
	for (lp = Unknown104; lp < MaxLevels; lp++) {
		if (LevelDots[lp]) {
			Unknown_664AE0(lp, 0);
			LevelDots[lp]->Set_Hidden(false);
		}
	}
	for (lp = MaxLevels; lp < MAX_SKILLS; lp++) {
		if (LevelDots[lp]) {
			LevelDots[lp]->Set_Hidden(true);
		}
	}
}

// 0x664AE0
void AttributeSkillsGadget::Unknown_664AE0(int index, int state)
{
	RefCountPtr<TextureClass> texture;
	if (state == 0) {
		texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("IF_DOT00.tga", MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
	} else if (state == 1) {
		texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("IF_DOT01.tga", MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
	}
	if (texture) {
		Unknown_495FD0(LevelDots[index].Peek(), texture.Peek(), 0);
	}
}

// 0x664C60
void AttributeSkillsGadget::Unknown_664C60()
{
	std::string text;
	if (Unknown88 == -1) {
		char buffer[256];
		if (Unknown104 > 0) {
			_snprintf(buffer, 256, "Level %d %s\n\n", Unknown104, Unknown110 ? "Activated Skill" : "Passive Skill");
		} else {
			_snprintf(buffer, 256, "Unavailable %s\n\n", Unknown110 ? "Activated Skill" : "Passive Skill");
		}
		text = buffer;
		SplitStringClass split(SkillNamesDatabase::Get_Skill_Description(Unknown6C), (float)TooltipWidth, 0);
		for (unsigned int lp = 0; lp < split.Count(); lp++) {
			text += split.Get(lp);
			text += "\n";
		}
		text += "\nClick for description";
	} else {
		text = SkillNamesDatabase::Unknown_8182A0(Unknown6C, Unknown88 + 1);
	}
	Set_Unknown14(text.c_str());
}

// The client's 40 (0xB0804C, .rdata just after a hash table's primes; only 0x664D5B reads it, fild): defined after its use so
// that the read isn't folded. Its real object isn't known: interim here (D137).
extern const int TooltipWidth = 40;

/*
**	Notes (AS1, 2026-11-06)
**
**	Placed by the client's __FILE__ 'e:\build\beta\G\app\Client\gd_attrb_skills.cpp' (0xB8CCCC) on the asserts of the
**	constructor 0x662DC0 (lines 79-104), 0x663950 (136), 0x663BE0 (171), 0x663DF0 (228-304) and 0x6645A0 (360, 391), and
**	for the unasserted 0x664890 / 0x664AE0 / 0x664C60 by their literals in the same block ('co0101.tga' .. 'Click for
**	description', 0xB8CE1C-0xB8CEB0, ending before 'index >= Elements.size()', gd_buffgadg.cpp's). The object runs from
**	0x662DC0 to the static's initialiser 0x665120 (gd_buffgadg.cpp's notes); 0x6650B0 / 0x6650E0 are Create_Peek and
**	~RefCountPtr of the skill data.
**
**	Forms: 0x663DF0's asserts run backwards (289, 292, 297) because each is the else of its if. 0x663BE0 keeps *SkillData
**	in a reference across 0x6A5640's own operator *. 0x6645A0 / 0x6647F0 walk the icon boxes by an index (post-increment
**	inside the subscript: `mov eax, ebx; add ebx, 4`), a pointer starts it outside the empty test; ability->Get_18() and
**	skill_render->Get_34() are inline accessors because they choose the registers.
**	Unknown_664C60's tooltip strings are the client's: 'Level %d %s\n\n' (0xB8CE90), 'Unavailable %s\n\n'
**	(0xB8CE7C), '\nClick for description' (0xB8CE60) (relocaudit.py, run 2026-11-21 PRESET).
*/
