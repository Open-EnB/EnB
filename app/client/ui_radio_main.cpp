// Earth & Beyond client (reconstruction): app\client\ui_radio_main.cpp, the chat channel window ('cht01').
// No string names the file (no asserts): the name is provisional (NAME 1, D137). Notes at the end.
#include <stdio.h>
#include <string.h>
#include <string>
#include "ui_radio_main.h"
#include "ui_chat_panel.h"
#include "client.h"
#include "gadget.h"
#include "gd_robj.h"
#include "local_interface_sort.h"
#include "..\packets\pkclientchat.h"
#include "..\audio\soundlib.h"
#include "..\shared\auth_product.h"
extern FontManagerClass *TheFontManager;	// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: neutral (D10)

// The chat panel's request flag (+0x225), read through an inline as the client does (al loaded, then tested)
static inline bool Is_Request_Pending(ChatPanelInterface *chat) { return(chat->RequestPending); }	// NAME 1: neutral (D10)

// The buttons Unknown_54 makes: their models' names (0xB85774)
static const char *Unknown_B85774[4] = { "EXIT", "BUTTON01", "BUTTON02", "BUTTON03" };	// NAME 1: neutral (D10)

// 0x5E9410
UIRadioMainClass::UIRadioMainClass(SpaceClientClass *client, int state, std::string channel) :
	ChatPanelUIBase(client),
	State(state),
	Channel(channel)
{
}

// 0x5E9600
UIRadioMainClass::~UIRadioMainClass()
{
	if (Active) {
		Set_Buttons_Enabled(false);
		InterfaceClass::Deactivate();
	}
}

// 0x5E96F0
void UIRadioMainClass::Unknown_54()
{
	if (Load_Interface_Mesh("cht01", "cht01.ini")) {
		for (int i = 0; i < 4; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B85774[i], NULL);
			GadgetClass::Set_Tooltip(Buttons[i], "UI_RADIO_MAIN", Unknown_B85774[i]);
		}
		Add_Back_Gadget(0, Vector3(0.0f, 0.0f, 0.0f));
		Update_Texts();
	}
}

// 0x5E97C0
void UIRadioMainClass::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort(this);	// NAME 1: neutral (D10)
		ChatPanelUIBase::Activate();
		Set_Buttons_Enabled(true);
		if (Buttons[0]) {
			((RenderObjGadgetClass *)Buttons[0])->Unknown_66C360();
		}
	}
}

// 0x5E9860
void UIRadioMainClass::Deactivate()
{
	if (Active) {
		Set_Buttons_Enabled(false);
		InterfaceClass::Deactivate();
	}
}

// 0x5E9890
bool UIRadioMainClass::Process_Input(int key)
{
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Deactivate();
			Closed = 1;
			return(true);
		case 2:
		case 3:
		case 4:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Unknown_5E9910(key);
			return(true);
	}
	return(false);
}

// 0x5E9910
void UIRadioMainClass::Unknown_5E9910(int key)
{
	SpaceClientClass *sclient = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();	// NAME 1: neutral (D10)
	ChatPanelInterface *chat = sclient->ChatPanel.Peek();	// NAME 1: neutral (D10)
	switch (State) {
		case 0:
			Deactivate();
			Closed = 1;
			if (key == 2) {
				Leave_Channel();
			} else if (key == 3) {
				if (chat) {
					chat->Set_Window(10);
				}
			} else if (key == 4) {
				if (chat) {
					chat->Set_Window(2);
				}
			}
			break;
		case 1:
			Deactivate();
			Closed = 1;
			if (key == 2) {
				if (chat) {
					chat->Set_Window(3);
				}
			} else if (key == 4) {
				Leave_Channel();
				Unknown_5EA370();
			}
			break;
		case 2:
			if (key == 2) {
				Deactivate();
				Closed = 1;
				if (chat) {
					chat->Set_Window(2);
				}
			}
			break;
		case 3:
			if (key == 2) {
				Deactivate();
				Closed = 1;
				Unknown_5EA550();
			} else if (key == 4) {
				Deactivate();
				Closed = 1;
				if (chat) {
					chat->Set_Window(9);
				}
			}
			break;
	}
}

// 0x5E9AD0
void UIRadioMainClass::Set_Button_Text(RefCountPtr<FontSys> font, const char *text, int id)
{
	if (font) {
		font->Change_Text(text, 0);
	}
	if (id) {
		if (text && *text && *text != ' ') {
			GadgetClass::Set_Tooltip(Buttons[id - 1], "UI_RADIO_MAIN", text);
		} else {
			GadgetClass::Set_Tooltip(Buttons[id - 1], "UI_RADIO_MAIN", "EMPTY");
		}
	}
}

// 0x5E9BB0
void UIRadioMainClass::Update_Texts()
{
	RefCountPtr<FontSys> title = Create_Peek(TheFontManager->Get_Style("title_Cht01", Interface_Mesh()));	// NAME 1: neutral (D10)
	RefCountPtr<FontSys> button1 = Create_Peek(TheFontManager->Get_Style("BUTTON01_CHT01", Interface_Mesh()));	// NAME 1: neutral (D10)
	RefCountPtr<FontSys> button2 = Create_Peek(TheFontManager->Get_Style("BUTTON02_CHT01", Interface_Mesh()));	// NAME 1: neutral (D10)
	RefCountPtr<FontSys> button3 = Create_Peek(TheFontManager->Get_Style("BUTTON03_CHT01", Interface_Mesh()));	// NAME 1: neutral (D10)
	ManagedFontClass *font = TheFontManager->Find(Interface_Mesh());	// NAME 1: neutral (D10)
	char buffer[256];	// NAME 1: neutral (D10)
	switch (State) {
		case 0:
			if (Channel != "") {
				_snprintf(buffer, sizeof(buffer), "Channel %s", Channel.c_str());
				Set_Button_Text(title, buffer, 0);
				_snprintf(buffer, sizeof(buffer), "You are currently monitoring Channel %s.", Channel.c_str());
				font->Unknown_6D0A70("WRAP_MESSAGE_Cht01", buffer);
				Set_Button_Text(button1, "Leave", 2);
				Set_Button_Text(button2, "Members", 3);
				Set_Button_Text(button3, "Change", 4);
				break;
			}
			Set_Button_Text(title, "No Channel", 0);
			font->Unknown_6D0A70("WRAP_MESSAGE_Cht01", "You are not monitoring a Channel. Click 'join' to join or create a Channel.");
			Set_Button_Text(button1, "Cancel", 2);
			Set_Button_Text(button2, " ", 3);
			Set_Button_Text(button3, "Join", 4);
			break;
		case 1:
			Set_Button_Text(title, "Private Channels", 0);
			font->Unknown_6D0A70("WRAP_MESSAGE_Cht01", "Which Channel do you wish to join?");
			Set_Button_Text(button1, "Existing", 2);
			Set_Button_Text(button2, " ", 3);
			Set_Button_Text(button3, "New", 4);
			break;
		case 2:
			Set_Button_Text(title, "No Channels Available", 0);
			font->Unknown_6D0A70("WRAP_MESSAGE_Cht01", "Sorry, there are no private channels available. Please try again later.");
			Set_Button_Text(button1, "OK", 2);
			Set_Button_Text(button2, " ", 3);
			Set_Button_Text(button3, " ", 4);
			break;
		case 3:
			_snprintf(buffer, sizeof(buffer), "Channel %s Created!", Channel.c_str());
			Set_Button_Text(title, buffer, 0);
			_snprintf(buffer, sizeof(buffer), "You are the first person in channel %s. Do you wish to create a password?", Channel.c_str());
			font->Unknown_6D0A70("WRAP_MESSAGE_Cht01", buffer);
			Set_Button_Text(button1, "No", 2);
			Set_Button_Text(button2, " ", 3);
			Set_Button_Text(button3, "Yes", 4);
			break;
	}
}

// 0x5EA260
void UIRadioMainClass::Set_Buttons_Enabled(bool on)
{
	for (int i = 0; i < 4; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(on);
		}
	}
	if (State == 1 || State == 3 || Channel == "") {
		((RenderObjGadgetClass *)Buttons[2])->Unknown_8C(true);
		Buttons[2]->Enable(false);
	}
	if (State == 2) {
		((RenderObjGadgetClass *)Buttons[3])->Unknown_8C(true);
		Buttons[3]->Enable(false);
	}
}

// 0x5EA370
void UIRadioMainClass::Unknown_5EA370()
{
	SpaceClientClass *sclient = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();	// NAME 1: neutral (D10)
	ChatPanelInterface *chat = sclient->ChatPanel.Peek();	// NAME 1: neutral (D10)
	if (Is_Request_Pending(chat)) {
		((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->Unknown_74D990(0x13, "Another request is pending. Cannot create a new channel.", 0);
		return;
	}
	int id = ((ClientClass *)Client)->Unknown1138;	// NAME 1: neutral (D10)
	ClientChatRequestPacketClass packet(4, id);
	packet.Unknown24 == "";	// a dead comparison (D130; not the client's): it spends VC6's inline budget, so the assignment's assign and the temporary's _Eos stay out of line as the client's
	packet.Unknown24 = std::string("");
	((ClientClass *)Client)->Send_Packet(&packet);
	chat->RequestPending = true;
}

// 0x5EA550
void UIRadioMainClass::Unknown_5EA550()
{
	SpaceClientClass *sclient = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();	// NAME 1: neutral (D10)
	ChatPanelInterface *chat = sclient->ChatPanel.Peek();	// NAME 1: neutral (D10)
	int id = ((ClientClass *)Client)->Unknown1138;	// NAME 1: neutral (D10)
	ClientChatRequestPacketClass packet(0x15, id);
	packet.Unknown34 = std::string("none");
	packet.Unknown24 = chat->Unknown_5682C0();
	((ClientClass *)Client)->Send_Packet(&packet);
}

// 0x5EA7F0
void UIRadioMainClass::Leave_Channel()
{
	SpaceClientClass *sclient = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();	// NAME 1: neutral (D10)
	ChatPanelInterface *chat = sclient->ChatPanel.Peek();	// NAME 1: neutral (D10)
	if (Is_Request_Pending(chat)) {
		((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->Unknown_74D990(0x13, "Another request is pending. Cannot leave the channel.", 0);
		return;
	}
	if (chat->Unknown_5682C0() != "") {
		int id = ((ClientClass *)Client)->Unknown1138;	// NAME 1: neutral (D10)
		ClientChatRequestPacketClass packet(7, id);
		packet.Unknown24 = chat->Unknown_5682C0();
		((ClientClass *)Client)->Send_Packet(&packet);
	}
}

/*
**	Notes.
**	Object 0x5E9410-0x5EAB3F: the constructor 0x5E9410 opens it, after the 'cht02' window's adjustor thunks
**	0x5E93F0 / 0x5E9400 (that window's file is unknown: ui_radio_entry.cpp's one assert is in the 'cht04' window);
**	this window's adjustor thunks 0x5EAB20 / 0x5EAB30 close it and the 'cht03' window's constructor 0x5EAB40
**	(ui_radio_join.cpp) follows. The pattern is ui_option_channel.cpp's (ChatPanelUIBase). ui_chat_panel.cpp's
**	0x566AF0 makes it (states 0-3) as its stand-in Unknown5E9410Class.
*/
