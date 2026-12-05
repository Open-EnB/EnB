// Earth & Beyond client (reconstruction): app\client\ui_radio_admin.cpp, the private channel's admin window ('cht05').
// No string names the file (no asserts): the name is provisional (NAME 1, D137). Notes at the end.
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <string>
#include <vector>
#include <list>
#include "ui_radio_admin.h"
#include "ui_chat_panel.h"
#include "client.h"
#include "gadget.h"
#include "gd_robj.h"
#include "gd_slider.h"
#include "local_interface_sort.h"
#include "..\packets\pkclientchat.h"
#include "..\audio\soundlib.h"
#include "..\shared\auth_product.h"
#include "fontmanager.h"
#include "..\input\input.h"

// The buttons Unknown_54 makes: their models' names, also their tooltips (0xB85344)
static const char *Unknown_B85344[7] = { "EXIT", "BUTTON01", "BUTTON02", "BUTTON03", "BUTTON04", "BUTTON05", "BUTTON06" };	// NAME 1: neutral (D10)

// 0x5E4160
RadioAdminInterface::RadioAdminInterface(SpaceClientClass *client) :  // NAME 5 thunk confirmed
	ChatPanelUIBase(client),
	Slider(NULL),
	Top(0),
	Selection(-1)
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(Rows, 0, sizeof(Rows));
	for (int i = 0; i < 7; i++) {
		Texts[i] = NULL;
	}
}

// 0x5E4300
// the deactivation through Unknown_5C, as ui_playeropt.cpp's: the client's vector and list erase calls sit one
// layer down (Unknown_5C -> the clear helper -> clear), out of line
RadioAdminInterface::~RadioAdminInterface()
{
	Deactivate();
	if (Slider) {
		Slider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
}

// 0x5E4500
void RadioAdminInterface::One_Time()
{
	if (Load_Interface_Mesh("cht05", "cht05.ini")) {
		int i;
		for (i = 0; i < 7; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B85344[i], NULL);
			GadgetClass::Set_Tooltip(Buttons[i], "UI_RADIO_ADMIN", Unknown_B85344[i]);
		}
		for (i = 0; i < 7; i++) {
			char name[0x20];	// NAME 3 agree qwen+sonnet: neutral (D10)
			_snprintf(name, sizeof(name), "NAME%02d", i);
			Rows[i] = Add_Button(i + 9, name, NULL);
			Rows[i]->Unknown2C_0A = true;
			_snprintf(name, sizeof(name), "name%02d_Cht05", i);
			Texts[i] = Create_Peek(TheFontManager->Get_Style(name, Interface_Mesh()));
		}
		Slider = Add_Slider(0x11, 0);
		Slider->Attach(InterfaceMesh, 0, 0);
		Add_Back_Gadget(0, Vector3(0.0f, 0.0f, 0.0f));
	}
}

// 0x5E4720
void RadioAdminInterface::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort(this);	// NAME 3 agree qwen+sonnet: neutral (D10)
		ChatPanelUIBase::Activate();
		Clear_Players();
		Unknown_5E4E70();
		Top = -1;
		Setup_List_Slider(0);
		Unknown_5E5B10();
		Enable_Buttons(true);
		if (Buttons[0]) {
			((RenderObjGadgetClass *)Buttons[0])->Unknown_66C360();
		}
	}
}

// 0x5E49A0
void RadioAdminInterface::Deactivate()
{
	if (Active) {
		Enable_Buttons(false);
		Clear_Players();
		Unknown_5E4E70();
		InterfaceMemberClass::Deactivate();
	}
}

// 0x5E4AC0
void RadioAdminInterface::Update_Render()
{
	Update_List_Slider();
	Update_Highlights();
}

// 0x5E4B80
bool RadioAdminInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
		case 7:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Close();

			return(true);
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Unknown_5E5360(key);
			return(true);
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Unknown_5E5290(key - 9);
			return(true);
	}
	return(false);
}

// 0x5E4C60
void RadioAdminInterface::Setup_List_Slider(int count)	// NAME 5 thunk confirmed; was Unknown_5E4C60
{
	Slider->Set_Range((float)count, 7.0f, true);
	Update_List_Slider();
}

// 0x5E4CD0
void RadioAdminInterface::Update_List_Slider()	// NAME 5 thunk confirmed; was Update_Top
{
	int top = (int)Slider->Value;	// NAME 3 agree qwen+sonnet: neutral (D10)
	if (Top != top) {
		Top = top;
		Update_Slots();
	}
}

// 0x5E4D10
void RadioAdminInterface::Update_Slots()
{
	for (int i = 0; i < 7; i++) {
		unsigned int index = Top + i;	// NAME 3 agree qwen+sonnet: neutral (D10)
		if (index < Names.size()) {
			Texts[i]->Change_Text(Names[index].c_str(), 0);
			Rows[i]->Enable(true);
		} else {
			Texts[i]->Change_Text(" ", 0);
			Rows[i]->Enable(false);
		}
	}
}

// 0x5E4DB0
void RadioAdminInterface::Clear_Players()	// NAME 5 thunk confirmed; was Clear_Names
{
	Names.clear();
}

// 0x5E4E70
void RadioAdminInterface::Unknown_5E4E70()
{
	Unknown0BC.clear();
}

// 0x5E4F10
// the client's loop form: ++ on the list iterator, the wcscoll result in a named int (with it++ and the
// test inline, the inner copy's destructor is merged into one _Tidy call and the copies' slots swap)
void RadioAdminInterface::Rebuild_Sorted_Names()
{
	Clear_Players();
	for (std::list<std::string>::iterator it = Unknown0BC.begin(); it != Unknown0BC.end(); ++it) {
		std::string name = *it;	// NAME 3 agree qwen+sonnet: neutral (D10)
		std::vector<std::string>::iterator pos;
		for (pos = Names.begin(); pos != Names.end(); pos++) {
			std::string other = *pos;	// NAME 3 agree qwen+sonnet: neutral (D10)
			int result = wcscoll((const wchar_t *)name.c_str(), (const wchar_t *)other.c_str());
			if (result < 0) {
				break;
			}
		}
		Names.insert(pos, name);
	}
	Top = -1;
	Setup_List_Slider(Names.size());
	Selection = -1;
	Buttons[1]->Enable(false);
	Buttons[2]->Enable(false);
	Buttons[3]->Enable(false);
	Buttons[4]->Enable(false);
	Buttons[5]->Enable(false);
}

// 0x5E5200
void RadioAdminInterface::Update_Highlights()	// NAME 5 thunk confirmed; was Unknown_5E5200
{
	float x;
	float y;
	Unknown_42ECF0(&x, &y);
	for (int i = 0; i < 7; i++) {
		if (Rows[i]->Is_Over(x, y) || Top + i == Selection) {
			Texts[i]->Set_Has_Focus(true);
		} else {
			Texts[i]->Set_Has_Focus(false);
		}
	}
}

// 0x5E5290
void RadioAdminInterface::Unknown_5E5290(int index)  // NAME 1 neutral
{
	Selection = index + Top;
	if (Selection >= 0 && Selection < (int)Names.size()) {
		SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 3 agree qwen+sonnet: neutral (D10)
		ChatPanelInterface *chat = sclient->ChatPanel.Peek();	// NAME 3 agree qwen+sonnet: neutral (D10)
		if (chat && chat->Unknown224) {
			Buttons[1]->Enable(true);
			Buttons[2]->Enable(true);
			Buttons[3]->Enable(true);
			Buttons[4]->Enable(true);
			Buttons[5]->Enable(true);
		}
	}
}

// 0x5E5360
// case 6's dead size() read spends the inline budget as the client's does: its channel assign stays a call, the selected name's is expanded
void RadioAdminInterface::Unknown_5E5360(int key)  // NAME 1 neutral
{
	if (Selection < 0 || Selection >= (int)Names.size()) {
		return;
	}
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 3 agree qwen+sonnet: neutral (D10)
	ChatPanelInterface *chat = sclient->ChatPanel.Peek();	// NAME 3 agree qwen+sonnet: neutral (D10)
	switch (key) {
		case 2:
		{
			int id = Client->PlayerID;	// NAME 3 agree qwen+sonnet: neutral (D10)
			ClientChatRequestPacketClass packet(0x10, id);
			packet.Unknown24 = chat->Unknown_5682C0();
			packet.Unknown14 = Names[Selection];
			Client->Send_Packet(&packet);
			break;
		}
		case 3:
		{
			int id = Client->PlayerID;	// NAME 3 agree qwen+sonnet: neutral (D10)
			ClientChatRequestPacketClass packet(0x11, id);
			packet.Unknown24 = chat->Unknown_5682C0();
			packet.Unknown14 = Names[Selection];
			Client->Send_Packet(&packet);
			break;
		}
		case 4:
		{
			int id = Client->PlayerID;	// NAME 3 agree qwen+sonnet: neutral (D10)
			ClientChatRequestPacketClass packet(0x0E, id);
			packet.Unknown24 = chat->Unknown_5682C0();
			packet.Unknown14 = Names[Selection];
			Client->Send_Packet(&packet);
			break;
		}
		case 5:
		{
			int id = Client->PlayerID;	// NAME 3 agree qwen+sonnet: neutral (D10)
			ClientChatRequestPacketClass packet(0x14, id);
			packet.Unknown24 = chat->Unknown_5682C0();
			packet.Unknown14 = Names[Selection];
			Client->Send_Packet(&packet);
			break;
		}
		case 6:
		{
			int id = Client->PlayerID;	// NAME 3 agree qwen+sonnet: neutral (D10)
			ClientChatRequestPacketClass packet(0x12, id);
			packet.Unknown24 = chat->Unknown_5682C0(); (void)Names.size();
			packet.Unknown14 = Names[Selection];
			Client->Send_Packet(&packet);
			break;
		}
	}
}

// 0x5E5A40
void RadioAdminInterface::Enable_Buttons(bool on)	// NAME 5 thunk confirmed; was Unknown_5E5A40
{
	int i;
	for (i = 0; i < 7; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(on);
		}
	}
	for (i = 0; i < 7; i++) {
		if (Rows[i]) {
			Rows[i]->Enable(on);
		}
	}
	if (Selection < 0) {
		Buttons[1]->Enable(false);
		Buttons[2]->Enable(false);
		Buttons[3]->Enable(false);
		Buttons[4]->Enable(false);
		Buttons[5]->Enable(false);
	}
}

// 0x5E5B10
void RadioAdminInterface::Unknown_5E5B10()
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 3 agree qwen+sonnet: neutral (D10)
	ChatPanelInterface *chat = sclient->ChatPanel.Peek();	// NAME 3 agree qwen+sonnet: neutral (D10)
	int id = Client->PlayerID;	// NAME 3 agree qwen+sonnet: neutral (D10)
	ClientChatRequestPacketClass packet(0x1B, id);
	packet.Unknown24 = chat->Unknown_5682C0();
	Client->Send_Packet(&packet);
}

// 0x5E5D70
void RadioAdminInterface::Set_Member_List(std::vector<std::string> names)
{
	Unknown_5E4E70();
	for (std::vector<std::string>::iterator it = names.begin(); it != names.end(); it++) {
		Unknown0BC.push_back(*it);
	}
	Rebuild_Sorted_Names();
	Enable_Buttons(true);
	Update_Slots();
}

// 0x5E5EF0
void RadioAdminInterface::Add_Member(std::string name)
{
	Unknown0BC.push_back(name);
	Rebuild_Sorted_Names();
	Update_Slots();
}

// 0x5E6030
void RadioAdminInterface::Remove_Player(std::string name)
{
	for (std::list<std::string>::iterator it = Unknown0BC.begin(); it != Unknown0BC.end(); it++) {
		std::string other = *it;	// NAME 3 agree qwen+sonnet: neutral (D10)
		if (strcmp(other.c_str(), name.c_str()) == 0) {
			Unknown0BC.erase(it);
			break;
		}
	}
	Rebuild_Sorted_Names();
	Update_Slots();
}

/*
**	Notes.
**	Object 0x5E4160-0x5E628F: the constructor 0x5E4160 opens it, after ui_ptrade.cpp's adjustor thunks 0x5E4140 /
**	0x5E4150; this window's adjustor thunks 0x5E6270 / 0x5E6280 close it and ui_radio_entry.cpp's constructor
**	0x5E6290 follows. ui_chat_panel.cpp's 0x566AF0 makes it as RadioAdminInterface (request 10, also kept at +0xE8);
**	cpacket.cpp calls 0x5E5D70, 0x5E5EF0 and 0x5E6030 through this header. Requests: 27 (0x1B) asks for the
**	channel's members; buttons 2-6 send 16, 17, 14, 20 and 18 with the channel (Unknown24) and the selected member
**	(Unknown14).
*/
