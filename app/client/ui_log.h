// Earth & Beyond client (reconstruction): app\client\ui_log.h, the captain's log window of ui_log.cpp
// (0x5AAE40, 0xCC bytes). One definition of the class, ui_log.cpp's; ui_chat_panel.cpp held a constructor-only
// view (audit 2026-11-29, item #2).
#ifndef UI_LOG_H  // NAME 2 builder [ui_log.h]: named after ui_log.cpp, the file that defines its class
#define UI_LOG_H

#include <string>
#include "ui_chat_panel_base.h"	// ChatPanelUIBase

class SpaceClientClass;
class GadgetClass;
class GadgetSlider;
class TextEditorGadget;
class UnknownTextGadgetClass;

class LogEntryInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UILogClass: 9 of 15 slots land, chance 3.4e-21 over 13,844 (NS 2026-12-04)
{
public:
	LogEntryInterface(SpaceClientClass *client);						// 0x5AAE40  // NAME 3 agree qwen+sonnet [client, LogEntryInterface 2 builder]: ChatPanelUIBase's
	virtual ~LogEntryInterface();								// 0x5AAF60 (deleting 0x5AAF30)	// NAME 2 builder
	virtual void One_Time();							// +0x54 0x5AB030 ('log00a', 'fa_log00a.ini': the buttons, the slider, the editor, the page entry)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5AB3F0 (activated: the page from the options, loaded)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Update_Render();							// +0x60 0x5AB510 (every frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5AB720 (the buttons 1-5, the editor 7, the entry's 8 and the slider 9)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	void Previous_Page();								// 0x5AB9E0  // NAME 3 agree qwen+sonnet: what it does
	void Next_Page();									// 0x5AB8B0  // NAME 3 agree qwen+sonnet: what it does
	void Insert_Date_Stamp();									// 0x5ABB10 ('%B %d, %Y: ' at the cursor)  // NAME 3 agree qwen+sonnet; was Insert_Date: what it does
	void Load_Page();									// 0x5ABCC0 (player%d_log-%d.ini's LINE-%04d)  // NAME 2: what it does
	void Save_Page();									// 0x5AC0D0 (the same, unless the text is '<blank>')  // NAME 3 agree qwen+sonnet: what it does
	std::string Escape_Text(const std::string &text);		// 0x5AC580 (';' to '/:,': the ini's comment character)  // NAME 3 agree qwen+sonnet [text 1 neutral]; was Escape: what it does / neutral
	std::string Unescape_Text(const std::string &text);		// 0x5AC750 ('/:,' back to ';')  // NAME 3 agree qwen+sonnet [text 1 neutral]; was Unescape: what it does / neutral

	GadgetClass *Buttons[6];							// +0xA0 by id ('exit2', 'previous', 'next', 'date_stamp', 'Entry_Field00', ids 1-5; [0] unused)  // NAME 3 agree qwen+sonnet: neutral
	GadgetSlider *Slider;								// +0xB8 (id 9)  // NAME 3 agree qwen+sonnet: neutral
	TextEditorGadget *Editor;						// +0xBC ('message', id 7)  // NAME 3 agree qwen+sonnet: neutral
	UnknownTextGadgetClass *PageEntry;							// +0xC0 ('PAGE_EDIT_log00a' on 'Entry_Field00', id 8)  // NAME 3 agree qwen+sonnet: neutral
	int Page;											// +0xC4 (1-999; the option 'Current_Log_Page')  // NAME 2: what it holds
	bool DateInserted;									// +0xC8 (a date inserted: the editor redrawn next frame)	// NAME 3 agree qwen+sonnet; was Unknown0C8
	bool Unknown0C9;									// +0xC9 (the page entry open)	// NAME 1 neutral
};

#endif // UI_LOG_H
