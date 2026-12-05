// Earth & Beyond client (reconstruction): app\client\ui_missn.h, the character info window's missions tab (the client's
// ui_missn.cpp, 'e:\build\beta\G\app\Client\ui_missn.cpp' at 0xB82708; this header's name is provisional, NAME 1).
// Laid out from the constructor 0x5C4170 and the destructor 0x5C42E0.
#ifndef UI_MISSN_H  // NAME 1 [ui_missn.h]: provisional header name for ui_missn.cpp
#define UI_MISSN_H
#include "sclient.h"
#include <vector>
#include <algorithm>
#include <string>
class DeltaMission;	// aux_roots.h's (not included: ui_cinfo.cpp's client object has no permstr.h static)

class GadgetSlider;			// gd_slider.h's slider (+0xB8)
class GadgetClass;
class ButtonGadgetClass;
class TextureClass;
class RenderObjClass;
class DialogBoxInterface;
// The missions tab (0xEC bytes, tables 0xAF3C9C / 0xAF3C90 / 0xAF3C84; 0x5738B0 makes it, the second of the character
// info window's tabs): a 'TSI22A' mesh, the strings of 'fa_TSI22A.ini', a slider, a description panel, a dialog box and the current
// missions (three a page)
class MissionInterface : public MeshInterfaceClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	enum { MISSIONS_PER_PAGE = 3 };						// NAME 2 builder: the G_ASSERTs' (l.397, 473, 528); its value from 0x5C4C90's loop
	enum { NO_CURRENT_MISSION = -1 };					// NAME 2 builder: the G_ASSERT's (l.688); its value from the constructor's +0xC8
	enum { MAX_GADGETS = 5 };							// NAME 1: the constructor clears 5 (+0xD8..+0xE8)
	MissionInterface(SpaceClientClass *client);						// 0x5C4170 (0xEC bytes; deleting 0x5C42B0)  // NAME 3 agree qwen+sonnet [client]: as BioInterface's
	virtual ~MissionInterface();							// 0x5C42E0 ('fa_TSI22A.ini' unloaded)
	virtual void One_Time();							// 0x5C4610 (FAIL_IFs '!DescriptionPanel' / '!forfeit', G_ASSERTs on the button textures)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x5C4BB0 (activated: 0x5C5330(true) under a sort scope)	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x5C4C40 (deactivated: the dialog box's +0x5C, 0x5C5DB0(-1))	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// 0x5C4C90 (FAIL_IFs '!sclient' / '!ad_player')  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x5C4EA0 (keys 1..3 a mission, 6 the slider)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// 0x5C4490 (the dialog box made again over the view)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Unknown_5C4FC0(std::vector<DeltaMission *> &missions);	// 0x5C4FC0 (FAIL_IFs '!sclient' / '!ad_player' / '!ad_missions' / '!delta_item': the player's named missions, the newest first)  // NAME 3 agree qwen+sonnet [missions]: neutral
	void Unknown_5C5500(unsigned int cur_mission_idx);	// 0x5C5500 (FAIL_IFs / G_ASSERT l.397-450: a row's number, title and description)  // NAME 2 builder [cur_mission_idx]: the FAIL_IF's
	private: void Render_Time(unsigned int cur_mission_idx, bool arg) const; public:	// 0x5C5AC0 (a row's time left, 'Time%02d_TSI22A'; FAIL_IF l.473 'cur_mission_idx >= MISSIONS_PER_PAGE')  // NAME 1 [arg]: neutral (cur_mission_idx: the FAIL_IF's)  // NAME 5: thunk order probable, binary.md 5.11
	void Unknown_5C5330(bool arg);						// 0x5C5330 (the page shown again; no asserts of its own: l.397-450 are 0x5C5500's)  // NAME 1 [arg]: neutral
	void Select_Mission(int new_mission);				// 0x5C5DB0 (FAIL_IFs l.528-538: the selected mission's details, the forfeit button)  // NAME 3 agree qwen+sonnet [new_mission 2 builder]; was Unknown_5C5DB0: the FAIL_IFs'
	// (Get_Client: InterfaceMemberClass's inline; 0x5C5DB0's FAIL_IF '!Get_Client()', as CharacterInfoInterface's)
	void Unknown_5C6610();								// 0x5C6610 (G_ASSERTs l.688-690)
	void Unknown_5C66D0();								// 0x5C66D0
	void Unknown_5C68C0(bool arg); bool Unknown_5C6960(); // NAME 1: neutral helpers (D10); arg neutral. 0x5C68C0 / 0x5C6960
	RenderObjClass *DescriptionPanel;					// +0xAC (the 'tsi23a' model: its fonts added to the font manager; 'FORFEIT', 'Forfeit_TSI22A')  // NAME 2 builder: the FAIL_IF's (l.123)
	TextureClass *StandardBttnTexture;					// +0xB0  // NAME 2 builder: the G_ASSERT's (l.147)
	TextureClass *SelectedBttnTexture;					// +0xB4  // NAME 2 builder: the G_ASSERT's (l.151)
	GadgetSlider *Slider;							// +0xB8 (the destructor takes its model off)	// NAME 3 agree qwen+sonnet; was UnknownB8
	int UnknownBC;										// +0xBC (the slider's value, as an int; 0 on activation)
	bool UnknownC0;										// +0xC0
	DialogBoxInterface *UnknownC4;						// +0xC4 (a dialog box over the view: made again by +0x7C, 'UI_MISSN')  // NAME 2 builder [UnknownC4 1]
	int CurrentMission;									// +0xC8 (NO_CURRENT_MISSION, else 0..2)  // NAME 2 builder: the G_ASSERT's (l.688)
	DeltaMission *CurrentMissions[MISSIONS_PER_PAGE];			// +0xCC  // NAME 2 builder: the G_ASSERT's (l.689)
	ButtonGadgetClass *UnknownD8[MAX_GADGETS];				// +0xD8 (1..3: 'HIGHLIGHT%02d', gadgets 1..3; 4 (+0xE8): the forfeit button, 'FORFEIT')
};
void Unknown_Strip_Tags(std::string &text);				// 0x5C69D0 (ui_missn.cpp): the text without its <...> tags  // NAME 1: neutral (D10)
#endif // UI_MISSN_H
