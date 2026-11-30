// Earth & Beyond client (reconstruction): app\client\ui_option_check.cpp, the options' check pages ('opt03a': the chat
// messages or the cameras). No string names the file (no asserts): the name is provisional (NAME 1, D137). Notes at the end.
#include <stdio.h>
#include <string.h>
#include "ui_option_check.h"
#include "ui_chat_panel.h"
#include "client.h"
#include "gadget.h"
#include "gd_robj.h"
#include "option.h"
#include "control_keys_manager.h"
#include "local_interface_sort.h"
#include "..\audio\soundlib.h"
#include "..\shared\auth_product.h"
// The buttons Unknown_54 makes (0xB82D68), each page's ini (0xB82D78) and texts (0xB82D80)
static const char *Unknown_B82D68[3] = { "exit", "ok", "cancel" };	// NAME 1: neutral (D10)
static const char *Unknown_B82D78[2] = { "fa_opt03a-chat.ini", "fa_opt03a-camera.ini" };	// NAME 1: neutral (D10)
static const char *Unknown_B82D80[2][3] = {	// NAME 1: neutral (D10)
	{ NULL, "ok_opt03a", "cancel_opt03a" },
	{ NULL, "ok_opt03a", "cancel_opt03a" },
};

// The option each page's checks show (0xB82D98; option.cpp's bools), NULL for an unused check
static const char *Option_Names[2][12] = {	// NAME 3 agree qwen+sonnet; was Unknown_B82D98: neutral (D10)
	{ "Chat_Tell", "Chat_NPC", "Chat_Tips", "Chat_Status_IC", "Chat_Warnings", "Chat_Errors_IC", "Chat_Attention" },
	{ "Camera_Ship", "Camera_Warp", "Camera_Loot", "Camera_Gate", "Camera_Land", "Camera_Dock", "Camera_Bridge" },
};

// The check box (unknown_7e7e00.h: 0x68 bytes, table 0xB075E4)
#include "unknown_7e7e00.h"








// kernel.h's input event, as ui_option_account.cpp's (Unknown_54's Escape_Text)










// 0x5C9910
UIOptionCheckClass::UIOptionCheckClass(SpaceClientClass *client, int page, bool mode) :
	ChatPanelUIBase(client),
	Page(page),
	Mode(mode)
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(CheckButtons, 0, sizeof(CheckButtons));
}

// 0x5C99C0
UIOptionCheckClass::~UIOptionCheckClass()
{
	if (Active) {
		InterfaceClass::Deactivate();
	}
}

// 0x5C9A50
void UIOptionCheckClass::Unknown_54()
{
	if (Load_Interface_Mesh("opt03a", Unknown_B82D78[Page])) {
		int i;
		for (i = 0; i < 3; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B82D68[i], Unknown_B82D80[Page][i]);
			GadgetClass::Set_Tooltip(Buttons[i], "UI_OPTION_CHECK", Unknown_B82D68[i]);
		}
		for (i = 0; i < 12; i++) {
			char name[32];
			_snprintf(name, sizeof(name), "check%02d", i);
			CheckButtons[i] = Add_Check_Button(i + 5, name, NULL);
			if (Option_Names[Page][i]) {
				CheckButtons[i]->Enable(true);
				((RenderObjGadgetClass *)CheckButtons[i])->Unknown_8C(false);
			} else {
				CheckButtons[i]->Enable(false);
				((RenderObjGadgetClass *)CheckButtons[i])->Unknown_8C(true);
			}
		}
		Add_Back_Gadget(0, Vector3(0.0f, 0.0f, 0.0f));
		((ControlKeyListClass *)&Unknown4C)->Add(KernelEventClass(0x1B), (void *)1);
	}
}

// 0x5C9C00
void UIOptionCheckClass::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort(this);	// NAME 1: neutral (D10)
		Unknown_5C9EB0();
		ChatPanelUIBase::Activate();
	}
}

// 0x5C9CE0
void UIOptionCheckClass::Deactivate()
{
	if (Active) {
		InterfaceClass::Deactivate();
	}
}

// 0x5C9D00
bool UIOptionCheckClass::Process_Input(int key)
{
	SpaceClientClass *sclient = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();	// NAME 1: neutral (D10)
	ChatPanelInterface *chat = sclient->ChatPanel.Peek();	// NAME 1: neutral (D10)
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Deactivate();
			Closed = 1;
			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			if (!Mode) {
				chat->Unknown_565F30(1);
			}
			Unknown_5C9F20();
			Deactivate();
			Closed = 1;
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			if (!Mode) {
				chat->Unknown_565F30(1);
			}
			break;
		case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			return(true);
		default:
			return(false);
	}
	Deactivate();
	Closed = 1;
	return(true);
}

// 0x5C9E40
void UIOptionCheckClass::Unknown_5C9E40(bool on)
{
	int i;
	for (i = 0; i < 3; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(on);
		}
	}
	for (i = 0; i < 12; i++) {
		if (CheckButtons[i]) {
			CheckButtons[i]->Enable(on);
		}
	}
}

// 0x5C9EB0
void UIOptionCheckClass::Unknown_5C9EB0()
{
	OptionManagerClass *options = OptionManagerClass::Instance;	// NAME 3 agree qwen+sonnet: neutral (D10)
	for (int i = 0; i < 12; i++) {
		if (Option_Names[Page][i]) {
			BoolOptionStruct *option = options->Find_Bool(Option_Names[Page][i]);	// NAME 3 agree qwen+sonnet: neutral (D10)
			if (option) {
				CheckButtons[i]->Unknown_7E8030(option->Get_Value());
			}
		}
	}
}

// 0x5C9F20
void UIOptionCheckClass::Unknown_5C9F20()
{
	OptionManagerClass *options = OptionManagerClass::Instance;	// NAME 3 agree qwen+sonnet: neutral (D10)
	for (int i = 0; i < 12; i++) {
		if (Option_Names[Page][i]) {
			BoolOptionStruct *option = options->Find_Bool(Option_Names[Page][i]);	// NAME 3 agree qwen+sonnet: neutral (D10)
			if (option) {
				option->Set_Value(CheckButtons[i]->Checked);
			}
		}
	}
	options->Save();
	if (Page == 0) {
		SpaceClientClass *sclient = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();	// NAME 1: neutral (D10)
		ChatPanelInterface *chat = sclient->ChatPanel.Peek();	// NAME 1: neutral (D10)
		if (chat) {
			chat->Unknown_5689D0(0);
		}
	}
}

/*
**	Notes.
**	Object 0x5C9910-0x5CA00F: the constructor 0x5C9910 opens it, after ui_option_channel.cpp's adjustor thunks; this
**	page's adjustor thunks 0x5C9FF0 / 0x5CA000 close it and 0x5CA010 follows. The pattern is ui_option_channel.cpp's.
**	0x5C9E40 has no caller; 0x5C9EB0 has none either and is inlined into Unknown_58.
*/
