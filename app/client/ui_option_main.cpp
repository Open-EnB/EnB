// Earth & Beyond client (reconstruction): app\client\ui_option_main.cpp, the options' main page ('opt01a').
// No string names the file (no asserts): the name is provisional (NAME 1, D137). Notes at the end.
#include <stdio.h>
#include <string.h>
#include "ui_option_main.h"
#include "ui_chat_panel.h"
#include "client.h"
#include "gadget.h"
#include "option.h"
#include "control_keys_manager.h"
#include "..\audio\soundlib.h"
#include "..\shared\auth_product.h"
// The buttons Unknown_54 makes: their models' names and their texts (0xB834B0 / 0xB834D4)
static const char *Unknown_B834B0[8] = { "exit", "bttn00", "bttn01", "bttn02", "bttn03", "bttn04", "bttn05", "bttn06" };	// NAME 1: neutral (D10)
static const char *Unknown_B834D4[8] = { NULL, "Camera_opt01a", "Control_opt01a", "Interface_opt01a", "Graphics_opt01a", "Sound_opt01a", "Credits_opt01a", "Fonts_opt01a" };	// NAME 1: neutral (D10)

// kernel.h's input event, as ui_option_account.cpp's (Unknown_54's Escape_Text)










// 0x5CE240
OptionMainInterface::OptionMainInterface(SpaceClientClass *client) :  // NAME 2 builder [client 2]
	ChatPanelUIBase(client)
{
	memset(Buttons, 0, sizeof(Buttons));
}

// 0x5CE2C0
OptionMainInterface::~OptionMainInterface()
{
	if (Active) {
		InterfaceMemberClass::Deactivate();
	}
}

// 0x5CE350
void OptionMainInterface::Unknown_54()
{
	if (Load_Interface_Mesh("opt01a", "fa_opt01a.ini")) {
		for (int i = 0; i < 8; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B834B0[i], Unknown_B834D4[i]);
			GadgetClass::Set_Tooltip(Buttons[i], "UI_OPTION_MAIN", Unknown_B834B0[i]);
		}
		Add_Back_Gadget(0, Vector3(0.0f, 0.0f, 0.0f));
		KeyList.Add(KernelEventClass(0x1B), (void *)1);
	}
}

// 0x5CE460
void OptionMainInterface::Activate()
{
	if (!Active) {
		ChatPanelUIBase::Activate();
	}
}

// 0x5CE480
void OptionMainInterface::Deactivate()
{
	if (Active) {
		InterfaceMemberClass::Deactivate();
	}
}

// 0x5CE4A0
bool OptionMainInterface::Process_Input(int button_id)
{
	SpaceClientClass *space_client = Client->As_Space_Client();	// NAME 3 agree qwen+sonnet; was sclient: neutral (D10)
	ChatPanelInterface *chat_panel = space_client->ChatPanel.Peek();	// NAME 3 agree qwen+sonnet; was chat: neutral (D10)
	SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
	switch (button_id) {
		case 1:
			OptionManagerClass::Instance->Save();
			Deactivate();
			Closed = 1;
			return(true);
		case 2:
			Deactivate();
			Closed = 1;
			chat_panel->Unknown_565F30(4);
			return(true);
		case 3:
			Deactivate();
			Closed = 1;
			chat_panel->Unknown_565F30(8);
			return(true);
		case 4:
			Deactivate();
			Closed = 1;
			chat_panel->Unknown_565F30(7);
			return(true);
		case 5:
			Deactivate();
			Closed = 1;
			chat_panel->Unknown_565F30(5);
			return(true);
		case 6:
			Deactivate();
			Closed = 1;
			chat_panel->Unknown_565F30(6);
			return(true);
		case 7:
			Deactivate();
			Closed = 1;
			chat_panel->Unknown_565F30(11);
			return(true);
		case 8:
			Deactivate();
			Closed = 1;
			chat_panel->Unknown_565F30(12);
			return(true);
	}
	return(false);
}

// 0x5CE670
void OptionMainInterface::Unknown_5CE670(bool on)  // NAME 1 neutral
{
	for (int i = 0; i < 8; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(on);
		}
	}
}

/*
**	Notes.
**	Object 0x5CE240-0x5CE6FF: the adjustor thunks 0x5CE6E0 / 0x5CE6F0 of the second and third tables close it; the quit
**	page's constructor 0x5CE700 follows. The ui_option_account.cpp pattern (ChatPanelUIBase). The pages the buttons open
**	are the chat panel's 0x565F30 requests: 4 the camera checks, 8 the controls (0x5CA010), 7 / 5 / 6 the slider pages
**	(interface, graphics, sound), 11 the credits, 12 the fonts.
*/
