// Earth & Beyond client (reconstruction): app\client\ui_commands.h, the slash commands window (its model 'tsi29a',
// 'fa_tsi29a.ini'; the tooltips' section 'UI_COMMANDS'; the list from 'slash_commands.ini'). No string names the file:
// ui_commands.cpp and this header are provisional names (NAME 1, D137), between ui_combobox.cpp and ui_cpit.cpp in the
// client (its object 0x57BAD0-0x57D540).
#ifndef UI_COMMANDS_H  // NAME 1 [ui_commands.h]: provisional header name
#define UI_COMMANDS_H

#include <string>
#include <vector>
#include "ui_chat_panel_base.h"
#include "..\..\wwlib\ref_ptr.h"

class FontSys;
class GadgetSlider;
class UIViewClass;

// One entry of slash_commands.ini (0x20 bytes: a section 'SLASH-%03d', its keys 'Command' and 'Desc'; destructor 0x57C820)
struct SlashCommandStruct  // NAME 1: neutral, after the file it is read from
{
	SlashCommandStruct() : Command(""), Desc("") {}		// (0x57C480 builds each with two empty strings)
	std::string Command;								// +0x00 (the key 'Command', default 'Undefined')  // NAME 3 agree qwen+sonnet: the ini key
	std::string Desc;									// +0x10 (the key 'Desc', default 'No Description available')  // NAME 2 builder: the ini key
};

// The slash commands window (0xFC bytes, tables 0xAF0B9C / 0xAF0B90 / 0xAF0B84; the chat panel's 0x569A00 makes it):
// seven rows of command names under a slider, the selected one's description in the 'WRAP_DESC_TSI29A' text
class CommandsInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UICommandsClass: 8 of 13 slots land, chance 6.3e-18 (FS 2026-12-04)
{
public:
	CommandsInterface(SpaceClientClass *client);					// 0x57BAD0 (deleting 0x57BBB0)  // NAME 5 thunk confirmed [client 2]
	virtual ~CommandsInterface();							// 0x57BBE0  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x57BE50 ('tsi29a': the buttons 'exit', 'add', the rows 'name00'-'name06', the slider, the list)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x57C080 (when not Active: the base's, the rows from the top, the buttons on)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x57C1C0 (when Active: the buttons off, InterfaceMemberClass's)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x57C210 (every frame: the rows from the slider, the selected one lit)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x57C320 (1 exit, 2 add: close; 4-10 the rows: select)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x57C450 (InterfaceMemberClass's unless already on the view)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Load_Commands();								// 0x57C480 (the list from slash_commands.ini, 'SLASH-000' on until a section is missing)	// NAME 3 agree qwen+sonnet; was Unknown_57C480
	private: void Set_Slider_Range(int count); public:						// 0x57C8B0 (the slider's range, then 0x57C980; inlined into 0x57C080)  	// NAME 5 thunk probable [count 3 agree]: Set_Slider_Range kept (hash-identical to Refresh_Scroller_Limit / Setup_List_Slider / Initialize_Size: the code calls the slider's Set_Range, then the top-row update); private, family 3/3 0.0083 (MH 2026-12-04)
	void Update_Top_Row();								// 0x57C980 (the top row from the slider, then the rows' texts; inlined)	// NAME 3 agree qwen+sonnet; was Unknown_57C980
	void Update_Selection_Highlight();								// 0x57CA20 (the selected row lit; inlined into 0x57C210)	// NAME 3 agree qwen+sonnet; was Unknown_57CA20
	protected: void Update_Slots(); public:								// 0x57CAA0 (the rows' texts from the top row; inlined)	// NAME 5 thunk confirmed; was Update_Row_Texts (Unknown_57CAA0): Update_Slots family, 4/4 Refresh_Rows 8.3e-7 over 10,594 candidates, 5/5 with CommandsInterface 1.1e-4 over 766k (MH 2026-12-04); protected
	void Unknown_57CB20(bool on);						// 0x57CB20 (the buttons' slot +0x40; inlined)  // NAME 1 [on]: GadgetClass's
	void Unknown_57CB60(int row);						// 0x57CB60 (a row selected: its description shown; inlined into 0x57C320)  // NAME 3 agree qwen+sonnet [row]: neutral

	GadgetSlider *Slider;								// +0xA0 (Add_Slider's, id 12)  // NAME 3 agree qwen+sonnet: what it is
	int Top;											// +0xA4 (the list's index of the first row; the slider's value)  // NAME 2: what it holds
	int Selected;										// +0xA8 (the selected entry, -1 at first)  // NAME 3 agree qwen+sonnet: what it holds
	GadgetClass *Buttons[2];							// +0xAC 'exit', 'add'  // NAME 3 agree qwen+sonnet: what they are
	GadgetClass *Rows[7];								// +0xB4 'name00'-'name06' (ids 4-10)  // NAME 2: what they are
	RefCountPtr<FontSys> RowFonts[7];						// +0xD0 the rows' font styles 'name%02d_tsi29a'  // NAME 3 agree qwen+sonnet; was Texts: what they are
	std::vector<SlashCommandStruct> Commands;			// +0xEC (slash_commands.ini's entries)  // NAME 3 agree qwen+sonnet: what it holds
};

#endif // UI_COMMANDS_H
