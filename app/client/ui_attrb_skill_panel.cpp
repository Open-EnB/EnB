// Earth & Beyond client (reconstruction): app\client\ui_attrb_skill_panel.cpp, PROVISIONAL file name (D137), the character
// info window's skill panel (split from ui_attrb.cpp by the CRT table). Notes at the end of the file.
#define __INTRFACE_MEMBERS	// intrface.h's members (the constructor 0x540D30)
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
#include "..\shared\auxdata\permstr.h"	// (its PermStringInitClass static: 0x5495F0)
extern FontManagerClass *TheFontManager;			// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: 0xBE67C4
#include "avatar.h"
#include "gd_uiback.h"		// UIBackGadget (0x674260)
#include "assetmgr.h"
#include "avatar_pip.h"
#include "co.h"
#include "..\shared\avatar_desc.h"
#include "..\shared\money.h"
#include "..\shared\auxdata\auxdata.h"
#include "..\shared\auxdata\delta_string.h"
#include "..\shared\g_assert.h"
#include "..\common\race.h"		// RaceNames (0xBB06E0)
#include "ui_experience.h"	// ExperienceBarsClass (+0x8C)
// What 0x6A5640 returns for a skill (0x548D60 reads it), as far as this file reads it
struct SkillLevelAvailabilityStruct  // NAME 3 agree qwen+sonnet: neutral (D10)
{
	int Unknown00;										// +0x00 (3: no further level)
	union {
		unsigned int Unknown04;							// +0x04 (0: the upgrade allowed)
		struct {
			unsigned int Upgrade_Requires_Level : 1;				// bit 0: 'Upgrade requires level %d'	// NAME 3 agree qwen+sonnet; was Unknown04_00
			unsigned int InsufficientSkillPoints : 1;				// bit 1: 'Insufficient skill points'	// NAME 3 agree qwen+sonnet; was Unknown04_01
			unsigned int Unknown04_02 : 1;				// bit 2
			unsigned int RequiresCombatLevel : 1;				// bit 3: 'Requires combat level %d'	// NAME 3 agree qwen+sonnet; was Unknown04_03
			unsigned int RequiresTradeLevel : 1;				// bit 4: 'Requires trade level %d'	// NAME 3 agree qwen+sonnet; was Unknown04_04
			unsigned int RequiresExploreLevel : 1;				// bit 5: 'Requires explore level %d'	// NAME 3 agree qwen+sonnet; was Unknown04_05
			unsigned int MaxLevelAttained : 1;				// bit 6: 'Maximum Level Attained'	// NAME 3 agree qwen+sonnet; was Unknown04_06
			unsigned int AffiliationOnly : 1;				// bit 7: '%s Only.'	// NAME 3 agree qwen+sonnet; was Unknown04_07
		};
	};
	bool Is_Upgrade_Requires_Level() const { return(Upgrade_Requires_Level); }			// NAME 3 agree qwen+sonnet; was Is_Bit00: neutral (D10): a bool accessor (the client's word load, shr, test 1)
	bool Is_Insufficient_Skill_Points() const { return(InsufficientSkillPoints); }			// NAME 3 agree qwen+sonnet; was Is_Bit01: neutral (D10): a bool accessor (the client's word load, shr, test 1)
	bool Is_Requires_Combat_Level() const { return(RequiresCombatLevel); }			// NAME 3 agree qwen+sonnet; was Is_Bit03: neutral (D10): a bool accessor (the client's word load, shr, test 1)
	bool Is_Requires_Trade_Level() const { return(RequiresTradeLevel); }			// NAME 3 agree qwen+sonnet; was Is_Bit04: neutral (D10): a bool accessor (the client's word load, shr, test 1)
	bool Is_Requires_Explore_Level() const { return(RequiresExploreLevel); }			// NAME 3 agree qwen+sonnet; was Is_Bit05: neutral (D10): a bool accessor (the client's word load, shr, test 1)
	bool Is_Bit06() const { return(MaxLevelAttained); }			// NAME 1: neutral (D10): a bool accessor (the client's word load, shr, test 1)
	bool Is_Affiliation_Only() const { return(AffiliationOnly); }			// NAME 3 agree qwen+sonnet; was Is_Bit07: neutral (D10): a bool accessor (the client's word load, shr, test 1)
	int RequiredLevel;										// +0x08: the level the bits ask for	// NAME 3 agree qwen+sonnet; was Unknown08
	int Unknown0C;										// +0x0C: the upgrade's cost in skill points
};
#include "..\shared\auth_product.h"
// The skill base's +0x50 (ui_attrb_skills.cpp's name), as far as this file calls it
class SkillDataPeekClass  // NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	SkillLevelAvailabilityStruct &Get_Availability(int skill);		// 0x6A5640  // NAME 3 agree qwen+sonnet [skill]: neutral
	int Get_Level(int skill);						// 0x6A54B0: the skill's level  // NAME 3 agree qwen+sonnet [skill]: neutral
	int Get_Quest_Only_Levels(int skill);						// 0x6A5970: its highest level  // NAME 3 agree qwen+sonnet [skill]: neutral
	std::string Get_Affiliations(int skill);				// 0x6A5730: who may train it ('%s Only.')  // NAME 3 agree qwen+sonnet [skill]: neutral
};
// What ui_attrb_skills.cpp passes (its name), as far as this file calls it
class SkillDataClass  // NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	int Get_Skill_Points();								// 0x6A47E0: the skill points available
	char Unknown00[0x50];								// +0x00
	SkillDataPeekClass Unknown50;						// +0x50
};

// skillnam.cpp's, as far as this file calls them (cdecl)
class SkillNamesDatabase { public: static int Max_Skill();	// 0x818590 (skillnam.h's)
	static const char *Get_Category(int skill);	// 0x8184D0: 'Combat', 'Trade' or 'Explore'  // NAME 3 agree qwen+sonnet; was Unknown_8184D0: neutral (D10)
	static const char *Unknown_818200(int skill);					// 0x818200: the skill's name  // NAME 1: neutral (D10)
	static const char *Get_Skill_Description(int skill);					// 0x818250: its description  // NAME 3 agree qwen+sonnet; was Unknown_818250: neutral (D10)
	static const char *Unknown_8182A0(int skill, int level);		// 0x8182A0: a level's detail  // NAME 1: neutral (D10)
	static const char *Unknown_818640(int skill, int index); };	// 0x818640: not yet trained  // NAME 1: neutral (D10)

// The level names (0xB79F04)
static const char *Unknown_B79F04[] = { "", "", "Improved", "Advanced", "Expert", "Super", "Ultra", "Master", "Extreme", "Awesome" };	// NAME 1: neutral (D10)
// @0x5482B0
SkillPanelClass::SkillPanelClass(SpaceClientClass *client) :
	Unknown5BB320Class(new UIMeshClass("TSI12C", 1), client),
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
SkillPanelClass::~SkillPanelClass()
{
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	Unknown_BE67BC->Unload("fa_tsi12c.ini");
}

// @0x548610
void SkillPanelClass::Unknown_54()
{
	ExitButton = new ButtonGadgetClass(InterfaceMesh, "EXIT", 0x55, 3);
	Unknown64.Unknown_6870E0(ExitButton, 1, View, 1, 0);
	UpgradeButton = new ButtonGadgetClass(InterfaceMesh, "UPGRADE", 0x55, 3);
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
bool SkillPanelClass::Process_Input(int key)
{
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Deactivate();
			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("skill_train_1.wav", 2);
			{
				int id = ((ClientClass *)Client)->AvatarID;
				((ClientClass *)Client)->Send_Packet(&SkillPacketClass(id, 1, UnknownAC));
			}
			return(true);
	}
	return(false);
}

// FontSys as 0x548D60 sets a style's colour (+0x494, its copy +0x4A4: ManagedFontClass::Set_Style_Color's stores), inline
class AttrbFontSys : public FontSys	// NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	void Set_Color(float r, float g, float b) { CurrentColor.Color.X = r; FontStyleColorStruct &c = CurrentColor; CurrentColor.Color.Y = g; CurrentColor.Color.Z = b; TargetColor = c; }	// NAME 1 [Set_Color, r, g, b]: neutral (D10)
};

// 0x548D60 (exact; FontSys color stores take &CurrentColor after storing X so eax/ecx match)
//
// @0x548D60
void SkillPanelClass::Unknown_548D60(SkillDataClass *list, int skill, int index)
{
	UnknownAC = skill;
	SkillLevelAvailabilityStruct *info = &list->Unknown50.Get_Availability(skill);
	int level = list->Unknown50.Get_Level(UnknownAC);
	int max = list->Unknown50.Get_Quest_Only_Levels(UnknownAC);
	bool maxed = (info->Unknown00 == 3 || level >= max);
	const char *category = SkillNamesDatabase::Get_Category(UnknownAC);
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
	UnknownBC->Unknown_6D0A70("WRAP_SKILL_DESC_ATT", SkillNamesDatabase::Get_Skill_Description(UnknownAC));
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
			_snprintf(buffer, sizeof(buffer), "%s Only.", list->Unknown50.Get_Affiliations(UnknownAC).c_str());
		} else if (maxed) {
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
	if (!maxed && !info->Is_Bit06()) {
		_snprintf(buffer, sizeof(buffer), "Upgrade costs %d skill points", info->Unknown0C);
	} else {
		_snprintf(buffer, sizeof(buffer), " ");
	}
	UnknownD8->Change_Text(buffer, 0);
	Activate();
	if (info->Unknown04 == 0 && !maxed) {
		Set_Upgrade_Enabled(true);
	} else {
		Set_Upgrade_Enabled(false);
	}
}

#pragma auto_inline(off)
// @0x5494E0
void SkillPanelClass::Set_Upgrade_Enabled(bool on)
{
	if (on) {
		UpgradeButton->Enable(true);
		UpgradeButton->Unknown_8C(false);
		UnknownCC->Set_Hidden(false);
		UnknownD4->Set_Hidden(true);
		return;
	}
	UpgradeButton->Enable(false);
	UpgradeButton->Unknown_8C(true);
	UnknownCC->Set_Hidden(true);
	UnknownD4->Set_Hidden(false);
}
#pragma auto_inline(on)

/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown; no assert, no __FILE__: the name is PROVISIONAL (D137), sorted between ui_attrb.cpp and
**	ui_attrb_skills.cpp, whose +0xFC the panel is.
**
**	Client 0x548260-0x5495EF, an object of its own by the CRT initialiser table (PS, run 2026-11-18): ui_attrb.cpp's entries
**	are 223-225 (permstr.h's static 0x546A30, <string>'s initialiser 0x548190, the Delta numbering 0x548210); entries
**	226-227 open and close this one: permstr.h's PermStringInit static 0x548260 (atexit 0x548290, the static
**	0xBE5B2C) and <string>'s guarded initialiser 0x5495A0; ui_attrb_skills.cpp's static 0x5495F0 follows. The panel
**	(SkillPanelClass, AT2's notes in ui_attrb.cpp): the constructor 0x5482B0, the deleting destructor 0x548410, the
**	destructor 0x548440, slots +0x54 0x548610 and +0x68 0x548C50, pkskill.h's inline ~SkillPacketClass 0x548D40, 0x548D60,
**	0x5494E0 (auto_inline(off): 0x548D60 calls it out of line) and the
**	adjustor thunks 0x5495D0 / 0x5495E0. The level names 0xB79F04 are this object's (0x548D60 alone reads them).
*/
