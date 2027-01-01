// Earth & Beyond client (reconstruction): app\client\ui_option_control_keys.h, the options' controls page (its model
// 'tsi31a', 'tsi31a.ini'; the tooltips' section 'UI_OPTION_CONTROL_KEYS'). The client's asserts name the file
// (e:\build\beta\G\app\Client\ui_option_control_keys.cpp); this header's name follows it (NAME 1, provisional).
#ifndef UI_OPTION_CONTROL_KEYS_H  // NAME 1 [ui_option_control_keys.h]: provisional header name for ui_option_control_keys.cpp
#define UI_OPTION_CONTROL_KEYS_H

#include <vector>
#include "ui_chat_panel_base.h"

class FontSys;
class GadgetSlider;
class DialogBoxInterface;
class KeyPressGadget;			// gd_key_press.h's (0x66A700, 0x48 bytes: the key pressed while it is on)
#include "control_keys_manager.h"	// ControlKeysManager::KeyMappingClass (nested: no forward declaration)

#define CONTROL_KEYS_ROWS	11	// NAME 1: neutral (D10): the rows the page shows ('LABEL_TEXT%02d_tsi31a' 00-10)

// The controls page (0x1B0 bytes, tables 0xAF43EC / 0xAF43E0 / 0xAF43D4): the chat panel's request 8 (the options'
// 'Control' button). Eleven rows of key definitions under a slider, each with its name, its hard-coded key or its two
// mapped keys (buttons: a click lets the key-press gadget take the next key); six buttons pick the set shown.
class OptionControlKeysInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UIOptionControlKeysClass: 8 of 14 slots land, chance 5.2e-17 (FS 2026-12-04)
{
public:
	OptionControlKeysInterface(SpaceClientClass *client, bool mode);	// 0x5CA010 (deleting 0x5CA180)  // NAME 3 agree qwen+sonnet [client 1 neutral, mode 1 neutral]: what it does with them
	virtual ~OptionControlKeysInterface();				// 0x5CA1B0  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5CA330 ('tsi31a': the buttons, the rows, the slider, the key-press gadget, Escape_Text)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5CA910 (FAIL_IF '!key_manager'; the base's when not Active)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5CA980 (the dialog box closed; InterfaceMemberClass's when Active)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5CB000 (the key taken, checked and set; the dialog box's answer)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5CA9F0 (1 exit, 2 cancel, 3 ok; 4 / 5 the default sets; 6-11 the sets; 13 the slider; 15-36 the keys)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual

	void Set_Context(int context);						// 0x5CB8F0 (FAIL_IF '!key_manager': the mappings of one set, the slider reset)  // NAME 3 agree qwen+sonnet [context, Set_Context 1 neutral]: ControlKeysManager::KeyDefinitionClass's
	void Refresh();										// 0x5CB9D0 (the rows from the slider's position: FAIL_IF '!KeyName[lp]' ...)  // NAME 3 agree qwen+sonnet: neutral
	static int Key_To_Context(int key);						// 0x5CBCC0 (keys 6-11 to the sets 0, 3, 4, 1, 5, 2)  // NAME 3 agree qwen+sonnet [key]: Unknown_68's
	static int Context_To_Key(int context);					// 0x5CBD50 (the reverse; nothing calls it)  // NAME 3 agree qwen+sonnet [context]: as Set_Context's
	bool Show_Dialog_Box(const char *dialog_name, const char *text);	// 0x5CBDE0 (FAIL_IF '!dialog_name', '!DialogBoxUI': the view's dialog box)  // NAME 2 builder [dialog_name]: the FAIL_IF's; NAME 1 [text]: 0x588A70's
	void Set_Key_Text(GadgetClass *bttn, const std::string &text);	// 0x5CC030 (FAIL_IF '!bttn', '!font': the button's text)  // NAME 2 builder [bttn]: the FAIL_IF's; NAME 1 [text]: neutral

	std::vector<ControlKeysManager::KeyMappingClass *> CurrentKeys;		// +0xA0 (ControlKeysManager::Find_Mappings)  // NAME 5 assert: ui_option_control_keys.cpp l.293
	int Context;										// +0xB0 (the set shown: Find_Mappings' argument)  // NAME 3 agree qwen+sonnet: ControlKeysManager::KeyDefinitionClass's 'context'
	GadgetSlider *Slider;								// +0xB4 (id 13)  // NAME 2: what it is
	int TopRow;											// +0xB8 (the slider's position at the last Refresh)  // NAME 2: what it holds
	RefCountPtr<FontSys> KeyName[CONTROL_KEYS_ROWS];	// +0xBC 'LABEL_TEXT%02d_tsi31a'  // NAME 2 builder: the FAIL_IF '!KeyName[lp]'
	RefCountPtr<FontSys> HardCodedKey[CONTROL_KEYS_ROWS];	// +0xE8 'PRIME_KEY%02d_tsi31a'  // NAME 2 builder: the FAIL_IF '!HardCodedKey[lp]'
	GadgetClass *Primary[CONTROL_KEYS_ROWS];			// +0x114 'Prime_Key%02d' (ids 15-25)  // NAME 2 builder: the FAIL_IF '!Primary[lp]'
	GadgetClass *Secondary[CONTROL_KEYS_ROWS];			// +0x140 'Alt_Key%02d' (ids 26-36)  // NAME 2 builder: the FAIL_IF '!Secondary[lp]'
	KeyPressGadget *KeyPress;							// +0x16C (id 14)  // NAME 2: its class
	ControlKeysManager::KeyMappingClass *EditKey;							// +0x170 (the mapping whose key the gadget takes)  // NAME 2: what it holds
	bool EditPrimary;									// +0x174 (true: its first key; false: its second)  // NAME 2: what it holds
	RefCountPtr<DialogBoxInterface> DialogBoxUI;		// +0x178  // NAME 2 builder: the FAIL_IF '!DialogBoxUI'
	const char *DialogBoxID;							// +0x17C  // NAME 2 builder: the FAIL_IF '!DialogBoxID'
	bool Mode;											// +0x180 (the constructor's; false: ok and cancel go back to the chat panel's page 1)  // NAME 3 agree qwen+sonnet: as OptionCheckInterface's
	GadgetClass *Buttons[CONTROL_KEYS_ROWS];			// +0x184 'exit', 'BUTTON03', 'BUTTON00'-'BUTTON02', 'TOP_BUTTON00'-'05' (ids 1-11)  // NAME 2: what they are
};

#endif // UI_OPTION_CONTROL_KEYS_H
