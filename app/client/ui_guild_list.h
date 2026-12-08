// Earth & Beyond client (reconstruction): app\client\ui_guild_list.h, the guild list window (ui_guild_list.cpp's; both
// names provisional, NAME 1). Laid out from the constructor 0x81E030 and the destructor 0x81E1E0 (GL1, 2026-11-09).
#ifndef UI_GUILD_LIST_H  // NAME 1 [ui_guild_list.h]: provisional header name for ui_guild_list.cpp
#define UI_GUILD_LIST_H

#include <string>
#include <vector>
#include "ui_chat_panel.h"

class GadgetClass;			// gadget.cpp's
class GadgetSlider;			// gd_slider.h's
class FontSys;				// fontmanager.h's

// The guild list window ('UI_GUILD_LIST', 'tsi36a': 0xE8 bytes, constructor 0x81E030 over ui_chat_panel_base.cpp's
// 0x56D280, destructor 0x81E1E0, tables 0xB08304 / 0xB082F8 / 0xB082EC); the guild window's +0xBC
class GuildListInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIGuildListClass: 7 of 12 slots land, chance 8.6e-15 (FS 2026-12-04)
{
public:
	GuildListInterface(SpaceClientClass *client);					// 0x81E030  // NAME 3 agree qwen+sonnet [client 3 agree]: ChatPanelUIBase's
	virtual ~GuildListInterface();						// 0x81E1E0 (deleting 0x81E1B0)  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x81E3E0 ('tsi36a', 'fa_tsi36a.ini': the two buttons, the nine rows, the slider)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x81E5C0 (activated: the lines emptied, the buttons on)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x81E770 (deactivated: the buttons off, the lines emptied)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x81E860 (every frame: the slider)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x81E920 (the buttons 1-2: Unknown0A8 set)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x81E970  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	private: void Setup_List_Slider(int count); public:						// 0x81E9A0 (the slider over count lines, 9 shown)	// NAME 5 thunk confirmed [count 2]; was Unknown_81E9A0: Setup_List_Slider 8 of 10 role slots land, chance 1.1e-18; hash-tied with Refresh_Scroller_Limit: the code pairs it with Update_List_Slider (LX 2026-12-04)
	private: void Update_List_Slider(); public:								// 0x81EA70 (Top from the slider's value; the rows refreshed when it moved)	// NAME 5 thunk confirmed; was Unknown_81EA70: Update_List_Slider 7 of 9 role slots land, chance 1.2e-16 (LX 2026-12-04)
	void Refresh_Rows();								// 0x81EB10 (the rows from Top)	// NAME 3 agree qwen+sonnet; was Unknown_81EB10
	void Clear_Lines();								// 0x81EB90 (the lines emptied)	// NAME 3 agree qwen+sonnet; was Unknown_81EB90
	private: void Enable_Buttons(bool on); public:						// 0x81EC50 (the buttons' slot +0x40)	// NAME 5 thunk confirmed [on 2]; was Unknown_81EC50: Enable_Buttons 4 of 6 role slots land, chance 2.8e-9 (LX 2026-12-04)
	void Add_Lines(std::vector<std::string> lines);	// 0x81EC90 (the guild window's 0x81C060: lines added)  // NAME 3 agree qwen+sonnet [lines 3 agree]; was Unknown_81EC90: neutral
	private: void Set_Slots(std::vector<std::string> lines); friend class GuildInterface; public:	// 0x81EEA0 (the guild window's 0x81C1F0: the lines replaced, the buttons on)  // NAME 5 thunk probable [lines 3 agree]; was Unknown_81EEA0: neutral

	GadgetSlider *Slider;								// +0xA0  // NAME 3 agree qwen+sonnet: as ui_friends.h's
	int Top;											// +0xA4 (the first row's index: the slider's value)  // NAME 3 agree qwen+sonnet: as ui_friends.h's
	int State;										// +0xA8 (1 once a button is pressed; the guild window's slot +0x60: 1 or 2 closes it)	// NAME 3 agree qwen+sonnet; was Unknown0A8
	std::vector<std::string> Lines;				// +0xAC the lines	// NAME 3 agree qwen+sonnet; was Unknown0AC
	GadgetClass *Buttons[2];							// +0xBC the buttons ('exit', 'button01')	// NAME 3 agree qwen+sonnet; was Unknown0BC
	RefCountPtr<FontSys> Rows[9];					// +0xC4 the rows ('name%02d_TSI36a')	// NAME 3 agree qwen+sonnet; was Unknown0C4
};

#endif // UI_GUILD_LIST_H
