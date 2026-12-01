#define __INTRFACE_MEMBERS	// Earth & Beyond client (reconstruction): app\client\ui_option_quit.cpp, the options' quit page ('opt02a').
// No string names the file (no asserts): the name is provisional (NAME 1, D137). Notes at the end.
#include <stdio.h>
#include <string.h>
#include "ui_option_quit.h"
#include "ui_chat_panel.h"
#include "client.h"
#include "gadget.h"
#include "option.h"
#include "fontmanager.h"
#include "control_keys_manager.h"
#include "local_interface_sort.h"
#include "..\audio\soundlib.h"
#include "..\shared\auth_product.h"


// The buttons Unknown_54 makes: their models' names and their texts (0xB835F0 / 0xB83608)
static const char *Unknown_B835F0[5] = { "exit", "bttn03", "bttn00", "bttn01", "bttn02" };	// NAME 1: neutral (D10)
static const char *Unknown_B83608[5] = { NULL, "cancel_opt02a", "Quit_opt02a", "Login_opt02a", NULL };	// NAME 1: neutral (D10)












// 0x5CE700
UIOptionQuitClass::UIOptionQuitClass(SpaceClientClass *client, bool mode) :
	ChatPanelUIBase(client),
	Mode(mode)
{
	memset(Buttons, 0, sizeof(Buttons));
}

// 0x5CE7A0
UIOptionQuitClass::~UIOptionQuitClass()
{
	if (Active) {
		InterfaceClass::Deactivate();
	}
}

// 0x5CE830
void UIOptionQuitClass::Unknown_54()
{
	if (Load_Interface_Mesh("opt02a", "fa_opt02a.ini")) {
		for (int i = 0; i < 5; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B835F0[i], Unknown_B83608[i]);
			GadgetClass::Set_Tooltip(Buttons[i], "UI_OPTION_QUIT", Unknown_B835F0[i]);
		}
		Add_Back_Gadget(0, Vector3(0.0f, 0.0f, 0.0f));
		Unknown4C.Add(KernelEventClass(0x1B, 0), (void *)1);
		Unknown4C.Add(KernelEventClass('Q', 0x400), (void *)3);
		Unknown4C.Add(KernelEventClass('C', 0x400), (void *)4);
		Unknown4C.Add(KernelEventClass('L', 0x400), (void *)5);
	}
}

// 0x5CE9C0
void UIOptionQuitClass::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort_scope(this);	// NAME 3 agree qwen+sonnet; was sort: neutral (D10)
		ChatPanelUIBase::Activate();
		Update_Note_Visibility();
	}
}

// 0x5CEAE0
void UIOptionQuitClass::Deactivate()
{
	if (Active) {
		InterfaceClass::Deactivate();
	}
}

// 0x5CEB00
bool UIOptionQuitClass::Process_Input(int key)
{
	SpaceClientClass *space_client = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();	// NAME 3 agree qwen+sonnet; was sclient: neutral (D10)
	ChatPanelInterface *chat_panel = space_client->ChatPanel.Peek();	// NAME 3 agree qwen+sonnet; was chat: neutral (D10)
	SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
	switch (key) {
		case 1:
			Deactivate();
			Closed = 1;
			return(true);
		case 2:
			Deactivate();
			Closed = 1;
			if (!Mode) {
				chat_panel->Unknown_565F30(1);
			}
			return(true);
		case 3:
			OptionManagerClass::Instance->Save();
			space_client->Unknown_74BB50(1);
			Deactivate();
			Deactivate();
			Closed = 1;
			return(true);
		case 4:
			OptionManagerClass::Instance->Save();
			space_client->Unknown_74BB50(3);
			Deactivate();
			Deactivate();
			Closed = 1;
			return(true);
		case 5:
			OptionManagerClass::Instance->Save();
			space_client->Unknown_74BB50(2);
			Deactivate();
			Deactivate();
			Closed = 1;
			return(true);
	}
	return(false);
}

// 0x5CEC30
void UIOptionQuitClass::Unknown_7C(UIViewClass *view, bool arg)
{
	if (View != view) {
		InterfaceClass::Unknown_7C(view, arg);
		Update_Note_Visibility();
	}
}

// 0x5CEC70
void UIOptionQuitClass::Unknown_5CEC70(bool on)
{
	for (int i = 0; i < 5; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(on);
		}
	}
}

// 0x5CECB0
void UIOptionQuitClass::Update_Note_Visibility()
{
	RefCountPtr<FontSys> note = TheFontManager->Unknown_6D2700("Note_opt02a", InterfaceMesh);	// NAME 1: neutral (D10)
	SpaceClientClass *space_client = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();	// NAME 3 agree qwen+sonnet; was sclient: neutral (D10)
	if (space_client->Is_In_Space()) {
		note->Set_Hidden(true);
	} else {
		note->Set_Hidden(false);
	}
}

/*
**	Notes.
**	Object 0x5CE700-0x5CEDCF: the adjustor thunks 0x5CEDB0 / 0x5CEDC0 of the second and third tables close it; the
**	slider pages' constructor 0x5CEDD0 follows. The ui_option_account.cpp pattern (ChatPanelUIBase); Unknown_58 is
**	ui_option_check.cpp's (a sort scope around the base's). Keys 3-5 ('Q', 'C', 'L' with 0x400) leave the game:
**	SpaceClientClass's 0x74BB50 takes 1 (desktop), 3 (character selection), 2 (login screen); the client calls slot +0x5C twice.
**	ui_option_quit.cpp sees intrface.h's real members (__INTRFACE_MEMBERS on line 1, as frameint.cpp and 29 other files):
**	the +0x4C key list is a ControlKeyListClass, and the declarations' keys put 0x5CE830 in its tie-break window
**	(D1, key % 64; NX1 2026-11-30: exact with them, residue 8 without).
*/
