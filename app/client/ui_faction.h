// Earth & Beyond client (reconstruction): app\client\ui_faction.h, the character info window's faction tab (the client's
// ui_faction.cpp, 'e:\build\beta\G\app\Client\ui_faction.cpp' at 0xB7F120; this header's name is provisional, NAME 1).
// Laid out from the constructor 0x58D080 and the destructor 0x58D1E0.
#ifndef UI_FACTION_H  // NAME 1 [ui_faction.h]: provisional header name for ui_faction.cpp
#define UI_FACTION_H
#include "sclient.h"
#include "..\..\wwlib\ref_ptr.h"
class GadgetSlider;			// gd_slider.h's slider (+0xBC)
class TextureClass;
class FontSys;
class FactionPanelInterface;	// ui_faction_panel.cpp's panel (+0xAC; 200 bytes)
class Unknown58E210Class;	// the faction buttons (0x7C bytes; 0x58E210 makes them)
// The faction tab (0xE4 bytes, tables 0xAF1774 / 0xAF1768 / 0xAF175C; 0x5738B0 makes it, the third of the character info
// window's tabs): a 'tsi30a' mesh, the strings of 'fa_tsi30a.ini', six faction buttons, a slider (gadget 8) and a panel
class FactionInterface : public MeshInterfaceClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	enum { MAX_BUTTONS = 7 };							// NAME 3 agree qwen+sonnet: the constructor clears 7, 0x58D400 makes 6 (keys 1..6)
	FactionInterface(SpaceClientClass *client);					// 0x58D080 (0xE4 bytes; deleting 0x58D1B0)  // NAME 3 agree qwen+sonnet [client]: as BioInterface's
	virtual ~FactionInterface();							// 0x58D1E0 ('fa_tsi30a.ini' unloaded)
	virtual void One_Time();							// 0x58D400 (the panel, the buttons, the slider; FAIL_IFs '!InterfaceMesh' / '!mesh')  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x58D9F0 (activated: 0x58DC20(true) under a sort scope)  // NAME 5: thunk order probable, binary.md 5.11
	virtual void Deactivate();							// 0x58DA80 (deactivated: the panel's +0x5C)	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// 0x58DAB0 (FAIL_IFs '!sclient' / '!ad_player': 0x58DC20(false))  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x58DB30 (keys 1..6 a faction, 8 the slider, 9 taken)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// 0x58D3C0 (the panel's with false, then the base's)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Unknown_58DC20(bool arg);						// 0x58DC20 (FAIL_IFs '!Get_Client()' / '!sclient' / '!aux_data': the reputations)  // NAME 1 [arg]: neutral
	// (Get_Client: InterfaceMemberClass's inline; 0x58DC20's FAIL_IF '!Get_Client()', as CharacterInfoInterface's)
	void Unknown_Select(int index);						// (inline, defined in ui_faction.cpp: 0x58DB30's two forms)  // NAME 1: neutral (D10)  // NAME 1 [index]: neutral

	RefCountPtr<FactionPanelInterface> FactionPanel;			// +0xAC (the panel, 0x58D400 makes it)	// NAME 3 agree qwen+sonnet; was UnknownAC
	RefCountPtr<TextureClass> StandardBttnTexture;		// +0xB0 (0x58D400: 0x66C4A0's)  // NAME 2 builder: the G_ASSERT's (l.139)
	RefCountPtr<TextureClass> SelectedBttnTexture;		// +0xB4 ('I_blank_SEL.tga')  // NAME 2 builder: the G_ASSERT's (l.143)
	RefCountPtr<FontSys> AffiliationFont;						// +0xB8 ('AFFILIATED_TSI30A')	// NAME 3 agree qwen+sonnet; was UnknownB8
	GadgetSlider *Slider;							// +0xBC (gadget 8; the destructor takes its model off)	// NAME 3 agree qwen+sonnet; was UnknownBC
	int UnknownC0;										// +0xC0 (the slider's value, as an int)
	int SelectedFaction;										// +0xC4 (the selected faction, 0..5; -1 none)	// NAME 3 agree qwen+sonnet; was UnknownC4
	Unknown58E210Class *FactionButtons[MAX_BUTTONS];			// +0xC8 (the faction buttons, gadgets 1..6)	// NAME 3 agree qwen+sonnet; was UnknownC8
};
#endif // UI_FACTION_H
