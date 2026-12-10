// Earth & Beyond client (reconstruction): app\client\ui_attrb_skill_panel.cpp, PROVISIONAL file name (D137), the character
// info window's skill panel (split from ui_attrb.cpp by the CRT table). Notes at the end of the file.

#include <stdio.h>
#include <string.h>
#include <string>
#include "pdaint.h"			// (before sclient.h: its PDAInterfaceClass)
#include "sclient.h"
#include "client.h"
#include "rendobj.h"
#include "..\..\wwlib\ref_ptr.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "fontmanager.h"
#include "..\packets\pkskill.h"
#include "..\audio\soundlib.h"
#include "ui_attrb.h"
#include "shared/auxdata/permstr.h"	// (its PermStringInitClass static: 0x5495F0)

#include "avatar.h"
#include "gd_uiback.h"		// UIBackGadget (0x674260)
#include "assetmgr.h"
#include "avatar_pip.h"
#include "co.h"
#include "..\shared\avatar_desc.h"
#include "..\shared\money.h"
#include "shared/auxdata/auxdata.h"
#include "shared/auxdata/delta_string.h"
#include "..\shared\g_assert.h"
#include "..\common\race.h"		// RaceNames (0xBB06E0)
#include "..\common\skill_level_availability.h"	// SkillLevelAvailabilityStruct (0x6A5640 returns it; 0x548D60 reads it)



























#include "..\shared\auth_product.h"
#include "skill_data.h"	// SkillDataClass, its Skills (+0x50)

















#include "skillnam.h"	// SkillNamesDatabase







// The level names (0xB79F04)
static const char *Unknown_B79F04[12] = { "", "", "Improved", "Advanced", "Expert", "Super", "Ultra", "Master", "Extreme", "Awesome" };	// 0xB79F04: 12 entries in the client (two zero dwords 0xB79F2C / 0xB79F30 inside the section)  // NAME 1 neutral: placeholder kept (D10)
// @0x5482B0
SkillInfoPanelInterface::SkillInfoPanelInterface(SpaceClientClass *client) :
	MeshInterfaceClass(new UIMeshClass("TSI12C", 1), client),
	UnknownAC(0),
	UnknownB0(0),
	UpgradeButton(NULL),
	ExitButton(NULL),
	UnknownBC(NULL)
{
	Unknown_BE67BC->Load("fa_tsi12c.ini");
	TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
}

// @0x548440
SkillInfoPanelInterface::~SkillInfoPanelInterface()  // NAME 5 thunk confirmed
{
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	Unknown_BE67BC->Unload("fa_tsi12c.ini");
}

// @0x548610
void SkillInfoPanelInterface::One_Time()
{
	ExitButton = new UIMeshBttnClass(InterfaceMesh, "EXIT", GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
	Unknown64.Unknown_6870E0(ExitButton, 1, View, 1, 0);
	UpgradeButton = new UIMeshBttnClass(InterfaceMesh, "UPGRADE", GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
	Unknown64.Unknown_6870E0(UpgradeButton, 2, View, 1, 0);
	UnknownBC = TheFontManager->Find(InterfaceMesh->Peek_Mesh_Object());
	UnknownC0 = Create_Peek(TheFontManager->Get_Style("LVL_ATT", InterfaceMesh->Peek_Mesh_Object()));
	UnknownC4 = Create_Peek(TheFontManager->Get_Style("NOT_ACQUIRED_ATT", InterfaceMesh->Peek_Mesh_Object()));
	UnknownC8 = Create_Peek(TheFontManager->Get_Style("NEXT_LVL_ATT", InterfaceMesh->Peek_Mesh_Object()));
	UnknownCC = Create_Peek(TheFontManager->Get_Style("UPGRADE_BUTTON_ATT", InterfaceMesh->Peek_Mesh_Object()));
	UnknownD0 = Create_Peek(TheFontManager->Get_Style("POINTS_AVAILABLE_ATT", InterfaceMesh->Peek_Mesh_Object()));
	UnknownD4 = Create_Peek(TheFontManager->Get_Style("UPGRADE_REQUIRES_ATT", InterfaceMesh->Peek_Mesh_Object()));
	UnknownD8 = Create_Peek(TheFontManager->Get_Style("UPGRADE_COSTS_ATT", InterfaceMesh->Peek_Mesh_Object()));
	GadgetClass *gadget = new UIBackGadget(Create_Peek(InterfaceMesh->Peek_Object()));
	Unknown64.Unknown_6870E0(gadget, 3, View, 1, 0);
	Initialize();
}

// @0x548C50
bool SkillInfoPanelInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Deactivate();
			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("skill_train_1.wav", 2);
			{
				int id = Client->AvatarID;	// NAME 2 builder: the client's AvatarID
				Client->Send_Packet(&SkillPacketClass(id, 1, UnknownAC));
			}
			return(true);
	}
	return(false);
}

// FontSys as 0x548D60 sets a style's colour (+0x494, its copy +0x4A4: FontGroup::Set_Style_Color's stores), inline
class AttrbFontSys : public FontSys	// NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	void Set_Color(float r, float g, float b) { CurrentColor.Color.X = r; FontStyleColorStruct &c = CurrentColor; CurrentColor.Color.Y = g; CurrentColor.Color.Z = b; TargetColor = c; }	// NAME 1 [Set_Color, r, g, b]: neutral (D10)
};

// 0x548D60 (exact; FontSys color stores take &CurrentColor after storing X so eax/ecx match)
//
// @0x548D60
void SkillInfoPanelInterface::Unknown_548D60(SkillDataClass *list, int skill, int index)  // NAME 1 neutral
{
	UnknownAC = skill;
	SkillLevelAvailabilityStruct *info = &list->Skills.Get_Availability(skill);  // NAME 2 builder: what it holds
	int level = list->Skills.Level(UnknownAC);  // NAME 2 builder: what it holds
	int quest_only_levels = list->Skills.Get_Quest_Only_Levels(UnknownAC);  // NAME 2 builder: what it holds
	bool quest_only = (info->Qualification == CLASS_QUALIFICATION_QUEST_ONLY || level >= quest_only_levels);  // NAME 2 builder: what it holds
	const char *category = SkillNamesDatabase::Get_Type(UnknownAC);  // NAME 2 builder
	const char *name = SkillNamesDatabase::Unknown_818200(UnknownAC);
	RefCountPtr<FontSys> title = Create_Peek(TheFontManager->Get_Style("TITLE_ATT", InterfaceMesh->Peek_Mesh_Object()));
	char buffer[0x40];
	if (strcmp(category, "Combat") == 0) {
		_snprintf(buffer, sizeof(buffer), "%s %s", Unknown_B79F04[level], name);
		title->Change_Text(buffer, 0);
		((AttrbFontSys *)title.Peek())->Set_Color(0.5f, 1.0f, 0.5f);
	} else if (strcmp(category, "Trade") == 0) {
		_snprintf(buffer, sizeof(buffer), "%s %s", Unknown_B79F04[level], name);
		title->Change_Text(buffer, 0);
		((AttrbFontSys *)title.Peek())->Set_Color(0.75f, 0.25f, 1.0f);
	} else if (strcmp(category, "Explore") == 0) {
		_snprintf(buffer, sizeof(buffer), "%s %s", Unknown_B79F04[level], name);
		title->Change_Text(buffer, 0);
		((AttrbFontSys *)title.Peek())->Set_Color(0.2f, 0.5f, 1.0f);
	} else {
		_snprintf(buffer, sizeof(buffer), "%s Level %d", name, level);
		title->Change_Text(buffer, 0);
		((AttrbFontSys *)title.Peek())->Set_Color(0.0f, 1.0f, 1.0f);
	}
	UnknownBC->Unknown_6D0A70("WRAP_SKILL_DESC_ATT", SkillNamesDatabase::Get_Description(UnknownAC));
	const char *detail;
	if (level) {
		UnknownC0->Set_Hidden(false);
		UnknownC4->Set_Hidden(true);
		detail = SkillNamesDatabase::Unknown_8182A0(UnknownAC, level);
	} else {
		UnknownC0->Set_Hidden(true);
		UnknownC4->Set_Hidden(false);
		detail = SkillNamesDatabase::Unknown_818640(UnknownAC, index);
	}
	UnknownBC->Unknown_6D0A70("WRAP_LEVEL_DETAIL_ATT", detail);
	if (info->Is_Bit06()) {
		UnknownBC->Unknown_6D0A70("WRAP_NEXT_LEVEL_DETAIL_ATT", "You have already attained the maximum level for this skill.");
		_snprintf(buffer, sizeof(buffer), "Maximum Level Attained");
	} else {
		UnknownBC->Unknown_6D0A70("WRAP_NEXT_LEVEL_DETAIL_ATT", SkillNamesDatabase::Unknown_8182A0(UnknownAC, level + 1));
		if (info->Is_Affiliation_Only()) {
			_snprintf(buffer, sizeof(buffer), "%s Only.", list->Skills.Get_Affiliations(UnknownAC).c_str());
		} else if (quest_only) {
			buffer[0] = 0;
		} else if (info->Is_Upgrade_Requires_Level()) {
			_snprintf(buffer, sizeof(buffer), "Upgrade requires level %d", info->RequiredLevel);
		} else if (info->Is_Requires_Combat_Level()) {
			_snprintf(buffer, sizeof(buffer), "Requires combat level %d", info->RequiredLevel);
		} else if (info->Is_Requires_Trade_Level()) {
			_snprintf(buffer, sizeof(buffer), "Requires trade level %d", info->RequiredLevel);
		} else if (info->Is_Requires_Explore_Level()) {
			_snprintf(buffer, sizeof(buffer), "Requires explore level %d", info->RequiredLevel);
		} else if (info->Is_Insufficient_Skill_Points()) {
			_snprintf(buffer, sizeof(buffer), "Insufficient skill points");
		} else {
			_snprintf(buffer, sizeof(buffer), " ");
		}
	}
	UnknownD4->Change_Text(buffer, 0);
	_snprintf(buffer, sizeof(buffer), "Skill points available: %d", list->Get_Skill_Points());
	UnknownD0->Change_Text(buffer, 0);
	if (!quest_only && !info->Is_Bit06()) {
		_snprintf(buffer, sizeof(buffer), "Upgrade costs %d skill points", info->SkillPointCost);
	} else {
		_snprintf(buffer, sizeof(buffer), " ");
	}
	UnknownD8->Change_Text(buffer, 0);
	Activate();
	if (info->Restrictions == 0 && !quest_only) {
		Set_Upgrade_Enabled(true);
	} else {
		Set_Upgrade_Enabled(false);
	}
}


// @0x5494E0
void SkillInfoPanelInterface::Set_Upgrade_Enabled(bool on)
{
	if (on) {
		UpgradeButton->Enable(true);
		UpgradeButton->Unknown_8C(false);
		UnknownCC->Set_Hidden(false);
		UnknownD4->Set_Hidden(true);
	} else {
	UpgradeButton->Enable(false);
	UpgradeButton->Unknown_8C(true);
	UnknownCC->Set_Hidden(true);
	UnknownD4->Set_Hidden(false);
	}
}


/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown; no assert, no __FILE__: the name is PROVISIONAL (D137), sorted between ui_attrb.cpp and
**	ui_attrb_skills.cpp, whose +0xFC the panel is.
**
**	Client 0x548260-0x5495EF, an object of its own by the CRT initialiser table (PS, run 2026-11-18): ui_attrb.cpp's entries
**	are 223-225 (permstr.h's static 0x546A30, <string>'s initialiser 0x548190, the Delta numbering 0x548210); entries
**	226-227 open and close this one: permstr.h's PermStringInit static 0x548260 (atexit 0x548290, the static
**	0xBE5B2C) and <string>'s guarded initialiser 0x5495A0; ui_attrb_skills.cpp's static 0x5495F0 follows. The panel
**	(SkillInfoPanelInterface, AT2's notes in ui_attrb.cpp): the constructor 0x5482B0, the deleting destructor 0x548410, the
**	destructor 0x548440, slots +0x54 0x548610 and +0x68 0x548C50, pkskill.h's inline ~SkillPacketClass 0x548D40, 0x548D60,
**	0x5494E0 (if / else: 0x548D60 calls it out of line, no pragma needed) and the
**	adjustor thunks 0x5495D0 / 0x5495E0. The level names 0xB79F04 are this object's (0x548D60 alone reads them).
*/
