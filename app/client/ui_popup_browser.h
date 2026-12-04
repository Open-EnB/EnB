// Earth & Beyond client (reconstruction): app\client\ui_popup_browser.h, the pop-up browser panel of ui_popup_browser.cpp
// (the client's __FILE__ 'e:\build\beta\G\app\Client\ui_popup_browser.cpp'); the header's name follows the file's.
#ifndef UI_POPUP_BROWSER_H
#define UI_POPUP_BROWSER_H

#include <string>
#include "ui_chat_panel_base.h"

// The pop-up browser panel ('fc_jweb01.ini', 'JWEB01'; 0xCC bytes, table 0xAF59F8): the chat panel's request 11
// ('Credits', id 5) and its slot +0x68's key 16 ('Online Manual', id 6)
class PopupBrowserInterface : public ChatPanelUIBase  // NAME 5: thunk order A, binary.md 5.11
{
public:
	PopupBrowserInterface(SpaceClientClass *client, int browser_id, const char *title, const char *url = NULL);	// 0x5DAE90  // NAME 1 [client, browser_id, title, url]: neutral
	virtual ~PopupBrowserInterface();						// 0x5DB170 (deleting 0x5DB140; adjustors 0x5DB650 / 0x5DB660)

	virtual void One_Time();							// +0x54 0x5DB2D0 ('JWEB01': the exit button, the title 'TITLE_JWEB01', the back gadget; FAIL_IF '!font')  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5DB4A0 (activated: the base's, the software mouse hidden)	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5DB4E0 (deactivated: the browser closed, the mouse shown)	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// +0x60 0x5DB580 (every frame: the browser opened on the count's last frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int id);					// +0x68 0x5DB530 (a button: 1 closes the panel)  // NAME 1 [id]: neutral  // NAME 2 d24: override of the NAME 5 virtual

	GadgetClass *ExitButton;							// +0xA0 'exit_button' (Unknown_54)  // NAME 3 agree qwen+sonnet: its model's name
	int UnknownA4;										// +0xA4 (frames until the browser opens)
	std::string Url;									// +0xA8 (empty: none)  // NAME 3 agree qwen+sonnet: neutral
	std::string Title;									// +0xB8  // NAME 3 agree qwen+sonnet: neutral
	int BrowserID;										// +0xC8 (the browser's id at the settings store)	// NAME 3 agree qwen+sonnet; was UnknownC8
};

#endif // UI_POPUP_BROWSER_H
