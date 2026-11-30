// Earth & Beyond client (reconstruction): app\client\ui_radio_join.cpp, the private channel's join window ('cht03').
// No string names the file (no asserts): the name is provisional (NAME 1, D137). Notes at the end.
#include <stdio.h>
#include <string.h>
#include <string>
#include "ui_radio_join.h"
#include "ui_chat_panel.h"
#include "client.h"
#include "gadget.h"
#include "gd_robj.h"
#include "textgadg.h"
#include "local_interface_sort.h"
#include "..\packets\pkclientchat.h"
#include "..\audio\soundlib.h"
#include "..\shared\auth_product.h"
extern FontManagerClass *TheFontManager;	// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: neutral (D10)
extern const int Unknown_B08C98;			// 0xB08C98 (4)  // NAME 1: neutral (D10)
extern const int Unknown_B08CA8;			// 0xB08CA8 (0x40)  // NAME 1: neutral (D10)

// The chat panel's request flag (+0x225), read through an inline as the client does (al loaded, then tested)
static inline bool Is_Request_Pending(ChatPanelInterface *chat) { return(chat->RequestPending); }	// NAME 3 agree qwen+sonnet [chat 3 agree]: neutral (D10)

// The buttons Unknown_54 makes: their models' names (0xB85AB0)
static const char *Unknown_B85AB0[4] = { "EXIT", "TEXT_FIELD", "BUTTON01", "BUTTON03" };	// NAME 1: neutral (D10)

// 0x5EAB40
UIRadioJoinClass::UIRadioJoinClass(SpaceClientClass *client, int state) :
	ChatPanelUIBase(client),
	State(state),
	Entry(NULL),
	EntryFocused(false)
{
}

// 0x5EABC0
UIRadioJoinClass::~UIRadioJoinClass()
{
	if (Active) {
		InterfaceClass::Deactivate();
	}
}

// 0x5EAC50
void UIRadioJoinClass::Unknown_54()
{
	if (Load_Interface_Mesh("cht03", "cht03.ini")) {
		for (int i = 0; i < 4; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B85AB0[i], NULL);
		}
		Entry = new UnknownTextGadgetClass(this, 4, "TEXTFIELD_Cht03", Interface_Mesh(), Unknown_B08C98 | Unknown_B08CA8 | Unknown_B08CAC, 0);
		Entry->Set_Text("", 0);
		Unknown64.Unknown_6870E0(Entry, 6, View, 1, 0);
		Add_Back_Gadget(0, Vector3(0.0f, 0.0f, 0.0f));
		Unknown_5EB140();
	}
}

// 0x5EADD0
void UIRadioJoinClass::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort(this);	// NAME 1: neutral (D10)
		ChatPanelUIBase::Activate();
		if (Buttons[0]) {
			((RenderObjGadgetClass *)Buttons[0])->Unknown_66C360();
		}
		Entry->Unknown_74(true);
		Entry->Set_Text("", 0);
		EntryFocused = true;
	}
}

// 0x5EAEA0
void UIRadioJoinClass::Deactivate()
{
	if (Active) {
		InterfaceClass::Deactivate();
	}
}

// 0x5EAEC0
void UIRadioJoinClass::Unknown_60()
{
	if (Entry) {
		Entry->Update();
		if (EntryFocused && !Entry->Active) {
			Deactivate();
			Closed = 1;
			Unknown_5EB2F0();
		}
	}
}

// 0x5EAF30
bool UIRadioJoinClass::Process_Input(int button_id)
{
	SpaceClientClass *sclient = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();	// NAME 1: neutral (D10)
	ChatPanelInterface *chat = sclient->ChatPanel.Peek();	// NAME 3 agree qwen+sonnet: neutral (D10)
	switch (button_id) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Entry->Unknown_74(false);
			Deactivate();
			Closed = 1;
			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			if (Entry) {
				Entry->Unknown_74(true);
				Entry->Set_Text("", 0);
				EntryFocused = true;
			}
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Entry->Unknown_74(false);
			Deactivate();
			Closed = 1;
			if (chat) {
				chat->Set_Window(2);
			}
			return(true);
		case 4:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Entry->Unknown_74(false);
			Deactivate();
			Closed = 1;
			Unknown_5EB2F0();
			return(true);
	}
	return(false);
}

// 0x5EB0B0
void UIRadioJoinClass::Set_Font_Text(RefCountPtr<FontSys> font, const char *text)
{
	if (font) {
		font->Change_Text(text, 0);
	}
}

// 0x5EB140
void UIRadioJoinClass::Unknown_5EB140()
{
	RefCountPtr<FontSys> title = Create_Peek(TheFontManager->Get_Style("TITLE01_Cht03", Interface_Mesh()));	// NAME 1: neutral (D10)
	RefCountPtr<FontSys> wrap = Create_Peek(TheFontManager->Get_Style("WRAP_TITLE01_Cht03", Interface_Mesh()));	// NAME 1: neutral (D10)
	ManagedFontClass *font = TheFontManager->Find(Interface_Mesh());	// NAME 3 agree qwen+sonnet: neutral (D10)
	switch (State) {
		case 0:
			Set_Font_Text(title, "Join Private Channel");
			font->Unknown_6D0A70("WRAP_TITLE01_Cht03", "Enter the channel number you wish to join.");
			break;
		case 1:
			Set_Font_Text(title, "Channel Does not exist");
			font->Unknown_6D0A70("WRAP_TITLE01_Cht03", "The channel you have selected does not exist. Please enter another channel.");
			break;
	}
}
static inline const std::string &Channel_Text(const std::string &text) { return(text); }	// not the client's: a codeless layer (D272) after the final temporary's constructor, as string1 / string2 have their operator= after theirs: its _Tidy is called and its assign inlines as the client's
// 0x5EB2F0
// the final chat string: the char* temporary, passed through Channel_Text
void UIRadioJoinClass::Unknown_5EB2F0()
{
	SpaceClientClass *sclient = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();	// NAME 1: neutral (D10)
	ChatPanelInterface *chat = sclient->ChatPanel.Peek();	// NAME 3 agree qwen+sonnet: neutral (D10)
	if (Is_Request_Pending(chat)) {
		((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->Unknown_74D990(0x13, "Another request is pending. Cannot join a new channel. ", 0);
		return;
	}
	if (chat->Unknown_5682C0() != "") {
		int id = ((ClientClass *)Client)->Unknown1138;	// NAME 1: neutral (D10)
		ClientChatRequestPacketClass packet(7, id);
		packet.Unknown24 = chat->Unknown_5682C0();
		((ClientClass *)Client)->Send_Packet(&packet);
	}
	int id = ((ClientClass *)Client)->Unknown1138;	// NAME 1: neutral (D10)
	ClientChatRequestPacketClass packet(6, id);
	packet.Unknown24 = std::string(Entry->Get_Text());
	packet.Unknown34 = std::string("");
	((ClientClass *)Client)->Send_Packet(&packet);
	chat->Unknown_5680B0(Channel_Text(std::string(Entry->Get_Text())));
	chat->RequestPending = true;
}

/*
**	Notes.
**	Object 0x5EAB40-0x5EB7BF: the constructor 0x5EAB40 opens it, after ui_radio_main.cpp's adjustor thunks
**	(0x5EAB20 / 0x5EAB30); this window's adjustor thunks 0x5EB7A0 / 0x5EB7B0 close it and ui_refinery.cpp's
**	PermStringInit initialiser 0x5EB7C0 follows. ui_chat_panel.cpp's 0x566AF0 makes it (states 0, 1) as its
**	stand-in Unknown5EAB40Class. Entry->Get_Text() returns a copy the client never deletes (twice in 0x5EB2F0).
*/
