// Earth & Beyond client (reconstruction): app\client\ui_attrb.h, the character info window's attributes and skill panels (the client's
// ui_attrb.cpp per its strings, 'e:\build\beta\G\app\Client\ui_attrb.cpp'; this header's name is provisional, NAME 1).
// Laid out from the constructors 0x546A80 / 0x5482B0 and the destructors 0x546B50 / 0x548440.
#ifndef UI_ATTRB_H  // NAME 1 [ui_attrb.h]: provisional header name for ui_attrb.cpp
#define UI_ATTRB_H

#include "sclient.h"
#include "..\..\wwlib\ref_ptr.h"

class RenderObjClass;
class AvatarPIPClass;		// avatar_pip.h's (+0xA8)
class ExperienceDisplayClass;	// ui_experience.h's experience bars (+0x8C)
class FontSys;
template<class T> class DeltaTemplate; class DeltaContainer; class MoneyType;

// The attributes panel (0xB0 bytes, tables 0xAEF26C / 0xAEF260 / 0xAEF254; ui_attrb_skills.cpp's 0x549AA0 makes it with
// the tab's mesh and keeps it at +0xC0): a 'TSI12A' mesh on the tab mesh's bone 'CHAR_ATTRIB', the strings of
// 'fa_att.ini', the avatar's picture, name, class, levels, rank, credits and experience debt
class AttributesInterface : public InterfaceMemberClass  // NAME 5 thunk confirmed; was AttributesPanelClass: 8 of 13 slots land, chance 2.8e-15 (FS 2026-12-04)
{
public:
	AttributesInterface(SpaceClientClass *client, const RefCountPtr<RenderObjClass> &mesh);	// 0x546A80 (the client to 0x540D30)  // NAME 5 thunk confirmed [client 2, mesh 2]
	virtual ~AttributesInterface();						// 0x546B50 (deleting 0x546B20)  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x546DD0 (the mesh, the experience display, the picture, the styles)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x5472C0 (the base's)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	virtual void Activate();							// +0x58 0x5472F0 (onto the tab mesh, every text set)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x547370	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	void Unknown_5473B0();								// 0x5473B0 (the picture's avatar unless +0xAC; StarbaseInterface::Update_Render calls it)  // NAME 1 neutral
	virtual void Update_Render();							// +0x60 0x5473F0 (every frame: the picture, the changed texts)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x547550 (false)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	void Unknown_547570();								// 0x547570 (the name and the class; G_ASSERT 'avatar' line 237)  // NAME 1 neutral
	int Set_Level_Text(const DeltaTemplate<int> *field, const char *style);	// 0x547730 (the field's value, or -1, into the style; 0x5477C0 inlines it)  // NAME 3 agree qwen+sonnet [field 1 neutral, style 1 neutral]; was Unknown_547730: neutral
	void Update_Levels(bool all);						// 0x5477C0 (the three levels and their sum; then the experience display)  // NAME 3 agree qwen+sonnet [all 3 agree]; was Unknown_5477C0: neutral (true: every set field, false: the changed ones)
	void Update_Credits(bool all);						// 0x547C20 ('Credits: %s')  // NAME 3 agree qwen+sonnet [all 3 agree]; was Unknown_547C20: neutral
	private: void Update_Rank(bool all); public:						// 0x547E40 (the rank; G_ASSERT 'avatar' line 382)  // NAME 5 thunk probable agree qwen+sonnet [all 3 agree]; was Unknown_547E40: neutral: one access edit on the class, chance per slot in sigpass (probable)
	void Update_XP_Debt(bool all);						// 0x547FD0 ('XP Debt: %d')  // NAME 3 agree qwen+sonnet [all 3 agree]; was Unknown_547FD0: neutral
	RefCountPtr<RenderObjClass> TabMesh;				// +0x84 (the tab's mesh: the constructor's)	// NAME 3 agree qwen+sonnet; was Unknown84
	RefCountPtr<RenderObjClass> InterfaceMesh;			// +0x88 ('TSI12A')  // NAME 3 agree qwen+sonnet: as pdaint.h's
	ExperienceDisplayClass *Experience;						// +0x8C (0x58C450, 0x28 bytes)  // NAME 3 agree qwen+sonnet: as pdaint.h's
	RefCountPtr<FontSys> Unknown90;						// +0x90 'CHARACTER_NAME_ATT'
	RefCountPtr<FontSys> LevelFont;						// +0x94 'CHARACTER_LEVEL_ATT'	// NAME 3 agree qwen+sonnet; was Unknown94
	RefCountPtr<FontSys> ClassNameFont;						// +0x98 'CHARACTER_CLASS_NAME_ATT'	// NAME 3 agree qwen+sonnet; was Unknown98
	RefCountPtr<FontSys> RankFont;						// +0x9C 'CHARACTER_RANK_ATT'	// NAME 3 agree qwen+sonnet; was Unknown9C
	RefCountPtr<FontSys> CreditsFont;						// +0xA0 'CHARACTER_CREDITS_ATT'	// NAME 3 agree qwen+sonnet; was UnknownA0
	RefCountPtr<FontSys> UnknownA4;						// +0xA4 'EXP_DEBT_ATT'
	AvatarPIPClass *AvatarPip;							// +0xA8 (0x3C bytes; the 'PICTURE' sub-object)  // NAME 3 agree qwen+sonnet: its class's
	bool UnknownAC;										// +0xAC (true from Unknown_58 until Unknown_60 sets the picture up)
};

class UIMeshBttnClass;	// gd_uimesh.h's (+0xB4, +0xB8)
class FontGroup;		// fontmanager.h's (+0xBC)
class FontSys;				// fontmanager.h's (+0xC0..+0xD8)

// The skill panel (0xDC bytes, tables 0xAEF3B0 / 0xAEF3A4 / 0xAEF398; ui_attrb_skills.cpp's 0x549AA0 makes it and
// keeps it at +0xFC): a 'TSI12C' mesh, the strings of 'fa_tsi12c.ini', the buttons 'EXIT' (gadget 1) and 'UPGRADE' (2)
// and a 0x674260 gadget (3)
class SkillInfoPanelInterface : public MeshInterfaceClass  // NAME 5 thunk confirmed; was SkillPanelClass: 6 of 7 slots land, chance 7.5e-11 over 27,000,000 (x42 classes 3.2e-9) (NS2 2026-12-04)
{
public:
	SkillInfoPanelInterface(SpaceClientClass *client);				// 0x5482B0 (0xDC bytes)  // NAME 1 [client]: as BioInterface's
	virtual ~SkillInfoPanelInterface();						// 0x548440 (deleting 0x548410)  // NAME 5 thunk confirmed
	virtual void One_Time();							// 0x548610 (the buttons, the styles, the gadget)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual bool Process_Input(int key);					// 0x548C50 (key 1 closes, key 2 sends SkillPacketClass)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	void Unknown_548D60(class SkillDataClass *list, int skill, int index);	// 0x548D60: the selected skill's texts (ui_attrb_skills.cpp calls it)  // NAME 3 agree qwen+sonnet [skill, list 1 neutral, index 1 neutral]: as ui_attrb_skills.cpp's
	void Set_Upgrade_Enabled(bool on);						// 0x5494E0 ('UPGRADE' on, its style shown and the requirement hidden; or the other way)  // NAME 3 agree qwen+sonnet [on 3 agree]; was Unknown_5494E0: neutral

	int UnknownAC;										// +0xAC (the skill SkillPacketClass carries)
	int UnknownB0;										// +0xB0
	UIMeshBttnClass *UpgradeButton;						// +0xB4 'UPGRADE' (gadget 2)	// NAME 3 agree qwen+sonnet; was UnknownB4
	UIMeshBttnClass *ExitButton;						// +0xB8 'EXIT' (gadget 1)	// NAME 3 agree qwen+sonnet; was UnknownB8
	FontGroup *UnknownBC;  // NAME 1 neutral: +0xBC (the mesh's font)
	RefCountPtr<FontSys> UnknownC0;						// +0xC0 'LVL_ATT'
	RefCountPtr<FontSys> UnknownC4;						// +0xC4 'NOT_ACQUIRED_ATT'
	RefCountPtr<FontSys> UnknownC8;						// +0xC8 'NEXT_LVL_ATT'
	RefCountPtr<FontSys> UnknownCC;						// +0xCC 'UPGRADE_BUTTON_ATT'
	RefCountPtr<FontSys> UnknownD0;						// +0xD0 'POINTS_AVAILABLE_ATT'
	RefCountPtr<FontSys> UnknownD4;						// +0xD4 'UPGRADE_REQUIRES_ATT'
	RefCountPtr<FontSys> UnknownD8;						// +0xD8 'UPGRADE_COSTS_ATT'
};

#endif // UI_ATTRB_H
