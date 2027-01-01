// Earth & Beyond client (reconstruction): app\client\skill_render.cpp, what draws a skill's slot
// (the client's file per its asserts, 'e:\build\beta\G\app\Client\skill_render.cpp' at 0xB91528). Notes at the end.
#include "shared/auxdata/permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include <string>
#include <vector>
#include "..\shared\g_assert.h"
#include "skill_render.h"
#include "gd_slot_data.h"
#include "assetmgr.h"
#include "rendobj.h"
#include "vector3.h"
class ClientObjectClass;
#include "..\shared\auth_product.h"
#include "sclient.h"	// (0x744FE0 Get_Target, the slot +0x28 Get_Avatar, the client clock +0x10BC)

#include "skill_data.h"	// SkillDataClass (0x6A45D0): its Skills (+0x50) and SkillAbilities (+0xB0) are members
struct UnknownDurationSum { UnknownDurationSum(__int64 v) : Value(v) {} UnknownDurationSum operator+(const UnknownDurationSum &r) const { return(UnknownDurationSum(Value + r.Value)); } __int64 Value; };	// (added with a member operator, 0x6A6550; duration.h's class has none yet)  // NAME 2: describes what it does





// gd_gauge.cpp's gauge (ui_faction.cpp's), shortcut_range_gauge.cpp's
#include "gd_gauge.h"	// GaugeGadget (0x669570)
#include "shortcut_range_gauge.h"	// ShortcutRangeGauge (0x6A3D60)

// skill_ability_names.cpp's, skillnam.cpp's, slot_data_render.cpp's, ro_funcs.cpp's, distance_calc_client.cpp's
#include "skill_ability_names.h"	// Unknown815320Struct, SkillAbilitiesStruct, SkillAbilityDatabase


#include "distance_calc_client.h"	// 0x7E6060 / 0x7E6130

#include "skillnam.h"	// SkillNamesDatabase

#include "..\shared\ro_funcs.h"	// ro_funcs.cpp's

// 0x6A5EA0
SkillRenderClass::SkillRenderClass() :
	Unknown30(0),
	Ability(-1),
	SlotType(0),
	RangeGauge(0),
	TargetDistance(-1.0f),
	AbilityRange(0),
	LastFlags(0),
	Unknown58(false)
{
	ActiveIndicator = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("itemon01"));
	Unknown30 = new GaugeGadget(ActiveIndicator.Peek(), "REACTOR_BAR1");
}

// 0x6A6070
SkillRenderClass::~SkillRenderClass()
{
	if (ActiveIndicator) {
		ActiveIndicator->Remove();
		ActiveIndicator = NULL;
	}
	if (Unknown30) {
		GadgetClass::Destroy(Unknown30);
		Unknown30 = 0;
	}
	if (ValidityIndicator) {
		ValidityIndicator->Remove();
		ValidityIndicator = NULL;
	}
	if (WrongTargetTypeIndicator) {
		WrongTargetTypeIndicator->Remove();
		WrongTargetTypeIndicator = NULL;
	}
	if (RechargeIndicator) {
		RechargeIndicator->Remove();
		RechargeIndicator = NULL;
	}
	delete RangeGauge;
	RangeGauge = 0;
}



























// 0x6A6250
bool SkillRenderClass::Init(SlotDataClass *sd, RenderObjClass *robj)
{
	if (!SlotDataRenderClass::Init(sd, robj)) {
		return(false);
	}
	ValidityIndicator = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("item_dark"));
	WrongTargetTypeIndicator = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("item_noskill"));
	RechargeIndicator = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("item_timer"));
	G_ASSERT(ValidityIndicator);
	G_ASSERT(WrongTargetTypeIndicator);
	G_ASSERT(RechargeIndicator);

	RenderObjClass *render_object = Mesh;
	FAIL_IF(!render_object) return(false);
	RangeGauge = new ShortcutRangeGauge(*render_object);
	return(true);
}















// 0x6A6550
void SkillRenderClass::Update_Render(bool force)
{
	SkillDataClass *skills = Peek_Skill_Data();
	FAIL_IF(!skills) return;

	int slot = Unknown20;
	if (slot != -1 && skills->Skills.Unknown_6A5470(slot)) {
		force = true;
	}
	SlotDataRenderClass::Update_Render(force);

	if (SlotType == 0 || SlotType == 1) {
		int active = skills->Get_Skill_Powerup_Ability_Number();
		if (active == Ability && Ability != -1) {
			if (!ActiveIndicator->Get_Container()) {
				RenderObjClass *robj = Mesh;
				if (Container && robj) {
					Container->Add_Sub_Object(ActiveIndicator.Peek());
					Unknown_496730(ActiveIndicator.Peek(), robj->Get_Sort_Level() - 1, 0);
				}
			}
			Unknown30->Update_Render(skills->Unknown_6A4C20());
		} else {
			if (ActiveIndicator->Get_Container()) {
				ActiveIndicator->Remove();
			}
		}
	}

	TargetDistance = -1.0f;
	switch (SlotType) {
		case 0:
		case 1:
			break;
		case 2:
			if (force) {
				Remove_Sub_Object(ValidityIndicator.Peek());
				Remove_Sub_Object(WrongTargetTypeIndicator.Peek());
				Remove_Sub_Object(RechargeIndicator.Peek());
			}
			return;
		default:
			if (force) {
				Remove_Sub_Object(ValidityIndicator.Peek());
				Remove_Sub_Object(WrongTargetTypeIndicator.Peek());
				Remove_Sub_Object(RechargeIndicator.Peek());












				G_ASSERT(0);
			}
			return;
	}

	SpaceClientClass *sclient = Peek_Skill_Data()->Get_Client();  // NAME 2 builder: what it holds

	FAIL_IF(!sclient) return;
	ClientObjectClass *a = sclient->Get_Target();
	if (a) {
		ClientObjectClass *b = sclient->Get_Avatar();
		if (b) {
			TargetDistance = Unknown_7E6060(a, b);
		}
	}

	SkillDataClass *skill_data = Peek_Skill_Data();







	FAIL_IF(!skill_data) return;
	SkillDataPeekClass &skill = skill_data->Skills;  // NAME 2 builder: what it holds
	SkillAbilityDataPeekClass &ability = skill_data->SkillAbilities;  // NAME 2 builder: what it holds

	unsigned int flags = ability.Validity(Ability);  // NAME 2 builder
	unsigned int flags2 = ability.Targets(Ability);  // NAME 2 builder
	float range = (float)ability.Range(Ability);  // NAME 2 builder
	AbilityRange = range;
	if (RangeGauge) {
		RangeGauge->Update(TargetDistance, range, (flags & 0x3F8) ? 0 : (((flags2 & 0x34) != 0) ? 2 : 0), true);
	}

	__int64 now = sclient->CurrentTime;
	bool ready = (((const UnknownDurationSum &)skill.LastActivation(slot) + (const UnknownDurationSum &)skill.RecycleTime(slot)).Value <= now);  // NAME 2 builder: the last activation plus the recycle time has passed
	if (force || flags != LastFlags || Unknown58 != ready) {
		Set_Indicator((flags & 0x170) != 0, WrongTargetTypeIndicator);
		Set_Indicator(flags != 0 || !ready, ValidityIndicator);
		Set_Indicator(!ready, RechargeIndicator);
		LastFlags = flags;
		Unknown58 = ready;
	}
}

// 0x6A6A80
void SkillRenderClass::Unknown_0C(std::string &out)
{
	SlotDataRenderClass::Unknown_0C(out);
	const char *name = SkillNamesDatabase::Unknown_818200(Unknown20);
	std::string string;	// NAME 3 agree qwen+sonnet
	Unknown_6A93E0(name, string);
	Unknown_6A93E0(SkillAbilityDatabase::Get_Ability_Record(Ability)->Name.c_str(), string);
	out += string;
}
























// 0x6A6C00
const char *SkillRenderClass::Unknown_10(const char *serial_string)
{
	const char *state = SlotDataRenderClass::Unknown_10(serial_string);
	FAIL_IF(!state) return(0);

	std::string string;	// NAME 3 agree qwen+sonnet
	state = Unknown_6A9660(state, string);



	FAIL_IF(string.empty()) return(0);
	int slot = SkillNamesDatabase::Get_Index(string.c_str());  // NAME 2 builder

	FAIL_IF(slot < 0) return(0);

	state = Unknown_6A9660(state, string);





	FAIL_IF(string.empty()) return(0);
	Set_Ability_Index(SkillAbilityDatabase::Get_Ability_Index(string), false);
	Set_Slot(slot);
	return(state);
}

// 0x6A6EA0
TextureClass *SkillRenderClass::Unknown_34()
{
	return(SkillNamesDatabase::Get_Skill_Icon(Get_Slot()));
}

// 0x6A6EC0
bool SkillRenderClass::Unknown_38(Vector3 &color)
{
	unsigned int level = Peek_Skill_Data()->Get_Level(Unknown20);
	color.Set(0.2f, 0.2f, 0.2f);
	if (Ability >= 0) {
		Unknown815320Struct *ability = SkillAbilityDatabase::Get_Ability_Record(Ability);	// NAME 2 builder: ability at the requested index
		if (ability->Unknown18 <= level) {
			color.X = ability->Color.X;
			color.Y = ability->Color.Y;
			color.Z = ability->Color.Z;
		}
	}
	return(true);
}






// 0x6A6F90
void SkillRenderClass::Unknown_44(SlotDataRenderClass *render)
{
	FAIL_IF(!render) return;

	SkillRenderClass *skill_render = render->Unknown_20();
	FAIL_IF(!skill_render) return;
	Ability = skill_render->Ability;
	SlotDataRenderClass::Unknown_44(render);
}





// 0x6A7020
void SkillRenderClass::Set_Slot(int slot)
{
	if (slot == -1) {
		Ability = -1;
	} else if (Ability == -1) {
		const SkillAbilitiesStruct &s_ability = SkillAbilityDatabase::Get_Skill_Abilities(slot);	// NAME 2 builder: abilities for this skill
		FAIL_IF(!s_ability.NumActivatable) return;

		SkillDataClass *skill_data = Peek_Skill_Data();

		FAIL_IF(!skill_data) return;
		unsigned int level = skill_data->Get_Level(slot);
		for (std::vector<Unknown815320Struct *>::const_iterator it = s_ability.Abilities.begin(); it != s_ability.Abilities.end(); ++it) {
			Unknown815320Struct *ability = *it;
			if (ability->Unknown1C && ability->Unknown18 <= level) {
				Ability = ability->Unknown10;
			}
		}
	}
	SlotDataRenderClass::Set_Slot(slot);
}









// 0x6A7150
const char *SkillRenderClass::Get_Tooltip_String(std::string *string)
{
	FAIL_IF(!string) return(0);

	SlotDataRenderClass::Get_Tooltip_String(string);
	if (SlotType == 1) {
		return("LOC_SHORTCUT_OPEN");
	}
	Unknown815320Struct *ability = SkillAbilityDatabase::Get_Ability_Record(Ability);	// NAME 2 builder: ability at the requested index
	unsigned int level = Peek_Skill_Data()->Get_Level(Unknown20);
	bool enough = ability->Unknown18 <= level;
	SkillAbilityDatabase::Unknown_815720(string, ability->Unknown10, !enough, level);
	switch (SlotType) {
		default:












			G_ASSERT(false);
			return("LOC_SKILL_LIST_NA");
		case 2:
			return(enough ? "LOC_SKILL_LIST" : "LOC_SKILL_LIST_NA");
		case 0:
			return("LOC_SHORTCUT");
	}
}

// 0x6A72C0
const char *SkillRenderClass::Unknown_4C() { return(0); }

// 0x6A72E0
void SkillRenderClass::Set_Ability_Index(int ability, bool update)  // NAME 5 thunk probable [ability 2, update 2]
{
	Ability = ability;
	if (update) Update_Render(true);
}


// 0x6A7310
SkillDataClass *SkillRenderClass::Peek_Skill_Data() const
{
	SlotDataClass *sd = SlotData; FAIL_IF(!sd) return(0);

	SkillDataClass *skill = sd->Unknown_14();
	G_ASSERT(skill);
	return(skill);
}



// 0x6A7380
SkillRenderClass *Unknown_6A7380(SlotDataGadget *gadget)
{
	SlotDataRenderClass *slot_render = gadget->SlotRender;
	FAIL_IF(!slot_render) return(0);
	return(slot_render->Unknown_20());
}

// 0x6A73C0
void SkillRenderClass::Set_Indicator(bool on, const RefCountPtr<RenderObjClass> &robj)
{
	if (on) {
		Add_Sub_Object(robj.Peek());
	} else {
		Remove_Sub_Object(robj.Peek());
	}
}

/*
**	Reconstruction notes.
**
**	Object boundaries: <string>'s guarded initialiser ends the previous object at 0x6A5E00 and this one at 0x6A73F0.
**	The constructor 0x6A5EA0 uses the literals just below this file's __FILE__ ('REACTOR_BAR1' 0xB914EC, 'itemon01'
**	0xB914FC). 0x6A7420-0x6A7B50 is another object: it ends at its own initialiser 0x6A7B20.
**
**	0x6A7310 ('!sd', 'skill' on lines 429 and 432) is inlined into 0x6A6550, 0x6A6EC0, 0x6A7020 and 0x6A7150, and
**	0x6A73C0 three times into 0x6A6550; both are defined after those callers, as the line numbers say. The default of
**	0x6A7150's switch comes first in the source: its 'LOC_SKILL_LIST_NA' has the highest address of the three literals.
**	Forms the bytes needed: Get_Level as an inline on the skill (0x6A6EC0, 0x6A7150: `add ecx, 0x50` after the argument),
**	operator+ on the time value (0x6A6550: the load order of the sum), __int64 now before the two calls (the same),
**	if / else if with the base's call after it in 0x6A7020 (tail duplication keeps `push ebx`; an early return folds it to
**	the -1 in eax), Get_Slot in 0x6A6EA0, Set_Ability_Index in 0x6A6C00 (spends the inline budget that leaves the first ~string to _Tidy).
**	Unknown_2C's ready test sums LastActivation + RecycleTime: the right operand is called first,
**	the client calls RecycleTime (0x6A55B0) at +0x2F3 and LastActivation (0x6A5520) at +0x306 (relocaudit.py, run 2026-11-21 PRESET).
*/
