// Earth & Beyond client (reconstruction): app\client\ui_cinfo.h, the character info window (the client's ui_cinfo.cpp,
// 'e:\build\beta\G\app\Client\ui_cinfo.cpp' at 0xB7DCA4; this header's name is provisional, NAME 1). Laid out from the
// constructor 0x5734D0 and the tabs' builder 0x5738B0.
#ifndef UI_CINFO_H  // NAME 1 [ui_cinfo.h]: provisional header name for ui_cinfo.cpp
#define UI_CINFO_H
#include "sclient.h"
#include "..\..\wwlib\ref_ptr.h"
class ButtonGadgetClass;
class AttributeSkillsInterface;	// ui_attrb_skills.h's attributes tab (0x124 bytes; 'ATTRIBUTES_MENU')
class MissionInterface;			// ui_missn.h's missions tab (0xEC bytes; 'MISSIONS_MENU')
class FactionInterface;		// ui_faction.h's faction tab (0xE4 bytes; 'FACTION_MENU')
class BioInterface;			// ui_bio.h's bio tab (0xB0 bytes)
// The character info window (0xD8 bytes, tables 0xAF06E4 / 0xAF06D8 / 0xAF06CC; 0x693230 makes it): a 'TSI15A' mesh,
// the strings of 'fa_cinfo.ini', three tab buttons and an exit button (tooltips from section 'UI_CINFO') and four tabs
class CharacterInfoInterface : public MeshInterfaceClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	enum { MAX_BUTTONS = 5 };							// NAME 3 agree qwen+sonnet: the constructor's loop (buttons 1..4)
	CharacterInfoInterface(SpaceClientClass *client);						// 0x5734D0 (0xD8 bytes; deleting 0x573740)  // NAME 3 agree qwen+sonnet [client]: what the base's 0x5BB320 takes
	virtual ~CharacterInfoInterface();							// 0x573770 ('fa_cinfo.ini' unloaded)
	virtual void One_Time();							// 0x5738B0 (the four tabs made, parented and initialised)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x573CE0 (activated: the mesh's fonts, the tab +0xB0 shown, the exit button on)	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x573D50 (deactivated: the shown tab kept in +0xB0)	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// 0x573DA0 (the base's)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x573DC0 (keys 1..3 the tabs, 4 the PDA, 6 taken)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// 0x573C70 (the base's, then each tab's with false)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Unknown_573E80(int tab);						// 0x573E80 (the shown tab, 1..3 or 0: the old one off, the new one on)  // NAME 3 agree qwen+sonnet [tab]: neutral
	void Update_Menu_Fonts();								// 0x5741A0 (the menu fonts: the shown tab's lit)	// NAME 3 agree qwen+sonnet; was Unknown_5741A0
	bool Unknown_574220(int index);						// 0x574220 (index 0..2: that tab shown, or kept to show; G_ASSERT 'false' otherwise)  // NAME 3 agree qwen+sonnet [index]: neutral
	void Unknown_5742B0(int index);						// 0x5742B0 (index 0..2: that tab shown, or kept for activation)  // NAME 3 agree qwen+sonnet [index]: neutral
	// (Get_Client: InterfaceMemberClass's inline; 0x573E80's FAIL_IF '!Get_Client()')

	int CurrentTab;										// +0xAC (the shown tab, 1..3; 0 none)	// NAME 3 agree qwen+sonnet; was UnknownAC
	int PendingTab;										// +0xB0 (the tab to show on activation; the constructor: 1)	// NAME 3 agree qwen+sonnet; was UnknownB0
	RefCountPtr<AttributeSkillsInterface> AttributesTab;			// +0xB4 (the first tab, ui_attrb_skills.cpp's)	// NAME 3 agree qwen+sonnet; was UnknownB4
	RefCountPtr<MissionInterface> MissionTab;				// +0xB8 (the second tab, ui_missn.cpp's)	// NAME 3 agree qwen+sonnet; was UnknownB8
	RefCountPtr<FactionInterface> FactionTab;				// +0xBC (the third tab, ui_faction.cpp's)	// NAME 3 agree qwen+sonnet; was UnknownBC
	RefCountPtr<BioInterface> UnknownC0;					// +0xC0 (the bio tab)
	ButtonGadgetClass *Buttons[MAX_BUTTONS];			// +0xC4 (the constructor fills 1..4: 'TSI15A.BUTTON00'..'02', 'TSI15A.EXIT')	// NAME 3 agree qwen+sonnet; was UnknownC4
};
#endif // UI_CINFO_H
