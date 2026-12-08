// Earth & Beyond client (reconstruction): app\client\ui_playeropt.h, the player options window (the client's
// ui_playeropt.cpp per its assert; this header's name is provisional, NAME 1). Laid out from the constructor 0x5D8C40
// and the destructor 0x5D8E90 (CP1, 2026-11-06); declared as far as the rebuilt functions use it.
#ifndef UI_PLAYEROPT_H  // NAME 1 [ui_playeropt.h]: provisional header name for ui_playeropt.cpp
#define UI_PLAYEROPT_H

#include <string>
#include <vector>
#include <list>
#include "ui_chat_panel.h"

class GadgetClass;			// gadget.cpp's
class GadgetSlider;			// gd_slider.h's
class FontSys;				// fontmanager.h's
class ClientObjectClass;	// co.h's
class StringEntryInterface;	// sclient.h's: the text entry (ui_ptrade.cpp's credits entry; here 'Ignore Player')

// ui_playeropt.cpp's player options window: the ignore list (0x114 bytes; constructor 0x5D8C40 over
// ui_chat_panel_base.cpp's 0x56D280, destructor 0x5D8E90, tables 0xAF58B0 / 0xAF58A4 / 0xAF5898)
class PlayerOptionsInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed
{
public:
	PlayerOptionsInterface(SpaceClientClass *client);					// 0x5D8C40  // NAME 3 agree qwen+sonnet [client]: ChatPanelUIBase's
	virtual ~PlayerOptionsInterface();						// 0x5D8E90 (deleting 0x5D8E60)
	virtual void One_Time();							// +0x54 0x5D9100 ('tsi27a', 'fa_tsi27a.ini': the buttons, the rows, the slider, the 'Ignore Player' entry)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5D9410 (activated: both lists emptied, request 0x17 sent, the buttons on)  // NAME 5 thunk probable
	virtual void Deactivate();							// +0x5C 0x5D9610 (deactivated: the buttons off, both lists emptied)	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// +0x60 0x5D9730 (every frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5D9870 (the buttons 1-4, the rows 6-12)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x5D99F0 (the entry moved too)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	private: void Setup_List_Slider(int count); public:						// 0x5D9A40 (the slider over count rows, 7 shown)	// NAME 5 thunk confirmed [count 2]; was Unknown_5D9A40: Setup_List_Slider 8 of 10 role slots land, chance 1.1e-18; hash-tied with Refresh_Scroller_Limit: the code pairs it with Update_List_Slider (LX 2026-12-04)
	private: void Update_List_Slider(); public:								// 0x5D9AC0 (Top from the slider's value; the rows refreshed when it moved)	// NAME 5 thunk confirmed; was Unknown_5D9AC0: Update_List_Slider 7 of 9 role slots land, chance 1.2e-16 (LX 2026-12-04)
	private: void Update_Slots(); public:								// 0x5D9B10 (the rows from Top)	// NAME 5 thunk confirmed; was Unknown_5D9B10: Update_Slots 5 of 8 role slots land, chance 6.6e-12 (LX 2026-12-04)
	private: void Clear_Players(); public:								// 0x5D9BB0 (the names emptied)	// NAME 5 thunk confirmed; was Unknown_5D9BB0: Clear_Players 2 of 2 role slots land, chance 3.3e-5 (LX 2026-12-04)
	void Unknown_5D9C70();								// 0x5D9C70 (the list emptied)
	private: void Update_Players(); public:								// 0x5D9D10 (the names rebuilt from the list, sorted; the selection cleared)	// NAME 5 thunk probable; was Unknown_5D9D10: Update_Players NS: 3 of 3 REBUILD slots land, chance 4.6e-4 (L1 12,088 x 9 groups) (NS 2026-12-04)
	private: void Update_Highlights(); public:								// 0x5D9FD0 (the rows under the pointer or selected lit)	// NAME 5 thunk probable; was Unknown_5D9FD0
	private: void Process_Selection(int index); public:						// 0x5DA060 (a row clicked)	// NAME 5 thunk confirmed [index 2]; was Unknown_5DA060: Process_Selection 5 of 11 role slots land, chance 6.6e-11 (LX 2026-12-04)
	void Unknown_5DA0D0();								// 0x5DA0D0 (the entry answered: request 10 with the name typed)
	private: void Enable_Buttons(bool on); public:						// 0x5DA2B0 (the buttons and rows' slot +0x40; [2] off while nothing is selected)	// NAME 5 thunk probable [on 3 agree]; was Unknown_5DA2B0
	void Unknown_5DA340();								// 0x5DA340 (FAIL_IF 'Selection < 0 || Selection >= list_size', line 395: request 11 with the selected name)
	void Unknown_5DA570();								// 0x5DA570 (request 0x17)
	void Unknown_5DA600(std::vector<std::string> names);	// 0x5DA600 (the list replaced)  // NAME 3 agree qwen+sonnet [names]: neutral
	void Unknown_5DA780(std::string name);				// 0x5DA780 (a name added)  // NAME 3 agree qwen+sonnet [name]: neutral
	void Remove_Player(std::string name);				// 0x5DA8C0 (a name removed)	// NAME 5 thunk probable [name 3 agree]; was Unknown_5DA8C0
	void Update_Target_Button();								// 0x5DAAD0 ([3] on with a player target)	// NAME 5 thunk probable; was Unknown_5DAAD0
	void Unknown_5DAB50();								// 0x5DAB50 (request 10 with the target's name, when the target is a player)
	ClientObjectClass *Get_Current_Target();				// 0x5DAD50 (the main view's target when it is a player, else NULL)  // NAME 5 thunk probable; was Unknown_5DAD50

	GadgetSlider *Slider;								// +0xA0 (0xE)  // NAME 3 agree qwen+sonnet: neutral
	int Top;											// +0xA4 (the first row's index: the slider's value)  // NAME 3 agree qwen+sonnet: as ui_friends.h's
	int Selection;										// +0xA8 (-1 from the constructor)  // NAME 2 builder: the assert's
	RefCountPtr<StringEntryInterface> IgnoreEntry;		// +0xAC ('Ignore Player')	// NAME 3 agree qwen+sonnet; was Unknown0AC
	std::vector<std::string> SortedNames;				// +0xB0 the names, sorted (the assert's 'list_size')	// NAME 3 agree qwen+sonnet; was Unknown0B0
	std::list<std::string> Unknown0C0;					// +0xC0 the names as received
	GadgetClass *ButtonGadgets[4];							// +0xCC the buttons ('exit', 'button01' .. 'button03', ids 1-4)	// NAME 3 agree qwen+sonnet; was Unknown0CC
	GadgetClass *Unknown0DC[7];							// +0xDC the rows ('name%02d', ids 6-12)
	RefCountPtr<FontSys> Unknown0F8[7];					// +0xF8 the rows' names ('name%02d_tsi27a')
};

#endif // UI_PLAYEROPT_H
