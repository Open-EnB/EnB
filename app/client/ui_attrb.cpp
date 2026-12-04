// Earth & Beyond client (reconstruction): app\Client\ui_attrb.cpp, the character info window's attributes and skill panels. Notes at the
// end of the file.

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
#include "..\shared\auxdata\delta_numbering.h"	// 0x548210 numbers the int field's global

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
// (the skill panel's declarations left with it for ui_attrb_skill_panel.cpp; the blank lines below keep the asserts
// on the client's lines 237 and 382)
#include "..\shared\auth_product.h"













































#include "skillnam.h"


















#include "..\common\chartemplate.h"











// @0x546A80
AttributesPanelClass::AttributesPanelClass(SpaceClientClass *client, RefCountPtr<RenderObjClass> &mesh) :
	InterfaceClass(client),
	TabMesh(mesh),
	Experience(NULL),
	AvatarPip(NULL),
	UnknownAC(false)
{
}

// @0x546B50
AttributesPanelClass::~AttributesPanelClass()
{
	if (Active) {
		InterfaceMesh->Remove();
		AvatarPip->Unknown_7E4350();
		InterfaceClass::Deactivate();
	}
	if (Experience) {
		Experience->Remove_Bars();
		delete Experience;
		Experience = NULL;
	}
	if (AvatarPip) {
		delete AvatarPip;
		AvatarPip = NULL;
	}
	TheFontManager->Remove(InterfaceMesh.Peek());
	Unknown_BE67BC->Unload("fa_att.ini");
}

// @0x546DD0
void AttributesPanelClass::Unknown_54()
{
	InterfaceMesh = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("TSI12A"));
	Unknown_BE67BC->Load("fa_att.ini");
	TheFontManager->Add(InterfaceMesh.Peek());
	Experience = new ExperienceBarsClass(InterfaceMesh.Peek(), this);
	if (Experience) {
		Experience->Unknown_08(Client->Get_Avatar());
	}
	AvatarPip = new AvatarPipClass;
	Unknown90 = Create_Peek(TheFontManager->Get_Style("CHARACTER_NAME_ATT", InterfaceMesh.Peek()));
	LevelFont = Create_Peek(TheFontManager->Get_Style("CHARACTER_LEVEL_ATT", InterfaceMesh.Peek()));
	ClassNameFont = Create_Peek(TheFontManager->Get_Style("CHARACTER_CLASS_NAME_ATT", InterfaceMesh.Peek()));
	RankFont = Create_Peek(TheFontManager->Get_Style("CHARACTER_RANK_ATT", InterfaceMesh.Peek()));
	CreditsFont = Create_Peek(TheFontManager->Get_Style("CHARACTER_CREDITS_ATT", InterfaceMesh.Peek()));
	UnknownA4 = Create_Peek(TheFontManager->Get_Style("EXP_DEBT_ATT", InterfaceMesh.Peek()));
	Initialize();
}

// @0x5472C0
void AttributesPanelClass::Unknown_7C(UIViewClass *view, bool arg)
{
	InterfaceClass::Unknown_7C(view, arg);
}

// @0x5472F0
void AttributesPanelClass::Activate()
{
	if (!Active) {
		InterfaceClass::Activate();
		TabMesh->Add_Sub_Object_To_Bone(InterfaceMesh.Peek(), "CHAR_ATTRIB");
		Unknown_547570();
		Update_Levels(true);
		Update_Credits(true);
		Update_XP_Debt(true);
		UnknownAC = true;
	}
}

// @0x547370
void AttributesPanelClass::Deactivate()
{
	if (Active) {
		InterfaceMesh->Remove();
		AvatarPip->Unknown_7E4350();
		InterfaceClass::Deactivate();
	}
}

// @0x5473B0
void AttributesPanelClass::Unknown_5473B0()
{
	if (!UnknownAC) {
		AvatarPip->Update_Avatar(NULL, Client->AvatarID, NULL);
	}
}

// @0x5473F0
void AttributesPanelClass::Unknown_60()
{
	if (UnknownAC) {
		UnknownAC = false;
		AvatarPip->Initialize(Client->As_Space_Client(), Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("PICTURE")), true);
		Unknown_5473B0();
	} else if (!Client->As_Space_Client()->Is_In_Space()) {
		Unknown_5473B0();
	}
	Update_Credits(false);
	Update_Levels(false);
	Update_Rank(false);
	Update_XP_Debt(false);
}

// @0x547550
bool AttributesPanelClass::Process_Input(int key)
{
	return(false);
}

// @0x547570
void AttributesPanelClass::Unknown_547570()
{
	if (SkillNamesDatabase::Max_Skill()) {
		AvatarClass *avatar = Client->As_Space_Client()->Unknown_74C840(Client->Get_Avatar_ID());	// NAME 2 builder: holds Client->As_Space_Client()->Unknown_74C840(Client->Get_Avatar_ID())









		G_ASSERT(avatar);
		std::string name("Not Found");
		int race = 0;
		int profession = 0;
		if (avatar) {
			AvatarDescriptionClass *desc = &avatar->Desc;
			desc->Get_Full_Name(name);
			race = desc->Race;
			profession = desc->Profession;
		}
		Unknown90->Change_Text(name.c_str(), 0);
		char text[64];
		_snprintf(text, sizeof(text), "%s %s", RaceNames[race], Unknown_82F3C0(Unknown_82F350(race, profession)));
		ClassNameFont->Change_Text(text, 0);
		Update_Rank(true);
	}
}

// @0x547730
int AttributesPanelClass::Set_Level_Text(DeltaTemplate<int> *field, const char *style)
{
	int value = field ? field->Value : -1;
	char text[256];
	_snprintf(text, sizeof(text), "%d", value);
	FontSys *font = TheFontManager->Get_Style(style, InterfaceMesh.Peek());
	font->Change_Text(text, 0);
	return(value);
}

// @0x5477C0
void AttributesPanelClass::Update_Levels(bool all)
{
	DeltaContainer *aux = (DeltaContainer *)Get_Client()->As_Space_Client()->AuxData;	// NAME 2 builder: the space client's aux data root
	bool changed = false;
	DeltaTemplate<int> *field;  // NAME 2 builder
	if (all) {
		field = Unknown_Find_Set_Field<DeltaTemplate<int> >(aux, "RPGInfo.CombatLevel");
	} else {
		field = Unknown_Find_Changed_Field_By_Name<DeltaTemplate<int> >(aux, "RPGInfo.CombatLevel");
	}
	if (field || all) {
		Set_Level_Text(field, "Combat_val");
		changed = true;
	}
	if (all) {
		field = Unknown_Find_Set_Field<DeltaTemplate<int> >(aux, "RPGInfo.TradeLevel");
	} else {
		field = Unknown_Find_Changed_Field_By_Name<DeltaTemplate<int> >(aux, "RPGInfo.TradeLevel");
	}
	if (field || all) {
		Set_Level_Text(field, "Trade_val");
		changed = true;
	}
	if (all) {
		field = Unknown_Find_Set_Field<DeltaTemplate<int> >(aux, "RPGInfo.ExploreLevel");
	} else {
		field = Unknown_Find_Changed_Field_By_Name<DeltaTemplate<int> >(aux, "RPGInfo.ExploreLevel");
	}
	if (field || all) {
		Set_Level_Text(field, "Exploration_val");
		changed = true;
	}
	if (changed || all) {
		int level = Unknown_Find_Set_Field<DeltaTemplate<int> >(aux, "RPGInfo.CombatLevel")->Value;  // NAME 2 builder
		level += Unknown_Find_Set_Field<DeltaTemplate<int> >(aux, "RPGInfo.TradeLevel")->Value;
		char text[32];
		_snprintf(text, sizeof(text), "Level: %d", Unknown_Find_Set_Field<DeltaTemplate<int> >(aux, "RPGInfo.ExploreLevel")->Value + level);
		LevelFont->Change_Text(text, 0);
	}
	if (Experience) {
		int value = (int)Experience->Object;
		if (value != (int)Get_Client()->Get_Avatar()) {
			Experience->Unknown_08(Get_Client()->Get_Avatar());
		}
		Experience->Unknown_10();
	}
}


// The set Money field under aux (0x547C20's valid branch): the find's null result merges one inline level above the shared
// set find's, so it stays unthreaded (xor eax, eax; test eax, eax) as the client's
inline DeltaTemplate<MoneyType> *AttributesPanelClass::Find_Money(DeltaContainer *aux)	// NAME 2 builder [aux 2 builder]: the space client's aux data root, as the caller's
{
	return(Unknown_Find_Set_Field<DeltaTemplate<MoneyType> >(aux, "Money"));
}

// The set XPDebt field under aux (0x547FD0's valid branch), as Find_Money
inline DeltaTemplate<int> *AttributesPanelClass::Find_XP_Debt(DeltaContainer *aux)	// NAME 2 builder [aux 2 builder]: the space client's aux data root, as the caller's
{
	return(Unknown_Find_Set_Field<DeltaTemplate<int> >(aux, "XPDebt"));
}

// @0x547C20
void AttributesPanelClass::Update_Credits(bool all)
{
	DeltaContainer *aux = (DeltaContainer *)Client->As_Space_Client()->AuxData;
	MoneyType money;	// NAME 2 builder
	DeltaTemplate<MoneyType> *field;	// NAME 2 builder
	if (all) {
		field = Find_Money(aux);
	} else {
		field = Unknown_Find_Changed_Field_By_Name<DeltaTemplate<MoneyType> >(aux, "Money");
		if (!field) return;
	}
	if (field) {
		money = field->Value;
	}
	char text[32];
	_snprintf(text, sizeof(text), "Credits: %s", money.Amount_As_Text(true).c_str());
	CreditsFont->Change_Text(text, 0);
}






























// @0x547E40
void AttributesPanelClass::Update_Rank(bool all)
{
	ClientObjectClass *avatar = Client->Get_Avatar();
	G_ASSERT(avatar);
	if (avatar && avatar->AuxData) {
		DeltaString *rank = all ? Unknown_Find_Set_Field<DeltaString>((DeltaContainer *)avatar->AuxData, "Rank") : Unknown_Find_Changed_Field_By_Name<DeltaString>((DeltaContainer *)avatar->AuxData, "Rank");	// NAME 2 builder: the avatar's Rank field (set, or changed)
		if (rank) {
			RankFont->Change_Text(rank->Get(), 0);
			return;
		}
	}
	if (all) {
		RankFont->Change_Text("", 0);
	}
}


// @0x547FD0
void AttributesPanelClass::Update_XP_Debt(bool all)
{
	DeltaContainer *aux = (DeltaContainer *)Get_Client()->As_Space_Client()->AuxData;	// NAME 2 builder: the space client's aux data root
	DeltaTemplate<int> *debt;  // NAME 2 builder
	if (all) {
		debt = Find_XP_Debt(aux);
	} else {
		debt = Unknown_Find_Changed_Field_By_Name<DeltaTemplate<int> >(aux, "XPDebt");
		if (!debt) return;
	}
	char text[64];
	int value = debt ? debt->Get_Value() : 0;	// NAME 2 builder: the debt's value (0 without the field)
	if (value > 0) {
		_snprintf(text, sizeof(text), "XP Debt: %d", value);
	} else {
		_snprintf(text, sizeof(text), " ");
	}
	UnknownA4->Change_Text(text, 0);
}

/*
**	Notes (AT2, 2026-11-06)
**
**	The client's object ui_attrb.obj runs 0x546A80-0x54962F (after ui_analyze.obj, before ui_attrb_skills.obj 0x549640):
**	two classes. First the attributes panel at ui_attrb_skills.cpp's +0xC0 (AttributesPanelClass, 0xB0 bytes; AT3,
**	2026-11-08): the constructor 0x546A80 (InterfaceClass through the __INTRFACE_MEMBERS constructor 0x540D30), the
**	deleting destructor 0x546B20, the destructor 0x546B50 (the slot +0x5C body written out: the client does not call it),
**	slots +0x54 0x546DD0, +0x7C 0x5472C0, +0x58 0x5472F0, +0x5C 0x547370, +0x60 0x5473F0, +0x68 0x547550, 0x5473B0, 0x547570
**	(G_ASSERT 'avatar' line 237; the avatar's AvatarDescriptionClass is its +0xF8), 0x547730 (inlined in 0x5477C0, emitted for
**	nobody), 0x5477C0 and 0x547E40 (G_ASSERT 'avatar' line 382) exact; RefCountPtr<FontSys>::operator= 0x548150 (the
**	sixth style's assignment goes out of line), the Cast instance 0x5481C0 and the thunks 0x548240 / 0x548250 come with
**	them. The forms that matter: the root by reference for 0x547E40 (it reads the avatar's +0x88 again after each
**	AuxDataName), plain roots elsewhere; 0x547570 reads the id through ClientClass::Get_Avatar_ID(); 0x5477C0 takes the
**	experience display's +0x04 into a local before the compare (the inline getter costs the third find's inlining);
**	auto_inline(off) around 0x547E40 keeps it out of 0x5472F0 / 0x5473F0 as the client has it (0x547FD0 stays out of line there through its Get_Client() read, D1). 0x547C20
**	and 0x547FD0 find their valid field through the members Find_Money / Find_XP_Debt (B3b, 2026-12-03). PS (run 2026-11-18): the object ends at 0x54825F (CRT
**	entries 223-225: permstr.h's static, <string>'s initialiser 0x548190, the numbering 0x548210); permstr.h's static
**	0x548260 opens the next object, so the skill panel below now lives in ui_attrb_skill_panel.cpp. Then the skill panel at ui_attrb_skills.cpp's
**	+0xFC (SkillPanelClass): the constructor 0x5482B0, the deleting destructor 0x548410, the destructor 0x548440, slots
**	+0x54 0x548610 and +0x68 0x548C50, 0x5494E0 exact (written as if / else, 0x548D60 calls it out of line); 0x548D60
**	(the selected skill's texts, called by ui_attrb_skills.cpp) exact (ui_attrb_skill_panel.cpp's ledger row; tried for the title's colour stores: Vector3
**	assignment, Set, a FontSys pointer helper, a reference to +0x494, a local pointer, memcpy, a chained Set returning the
**	struct; attempts.csv). Its flags are bit fields read through bool accessors (the client's word load, shr, test 1;
**	plain shifts or bare bit fields give a byte test), the last call's argument an if / else of two calls. pkskill.h's inline ~SkillPacketClass 0x548D40 is emitted here between them. After the slots: the adjustor
**	thunks 0x5495D0 (-4) / 0x5495E0 (-0x38) of the deleting destructor and permstr.h's PermStringInit static
**	(0x5495A0 here; ui_attrb_skills.cpp's notes name 0x5495F0 / 0x549620).
*/
