// Earth & Beyond client (reconstruction): app\client\ui_radio_list.cpp, the chat channel list window ('cht02').
// No string names the file (no asserts): the name is provisional (NAME 1, D137). Notes at the end.
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <string>
#include <vector>
#include <list>
#include "ui_radio_list.h"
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

// The buttons Unknown_54 makes: their models' names (0xB856CC)
static const char *Unknown_B856CC[3] = { "EXIT", "BUTTON01", "BUTTON02" };	// NAME 1: neutral (D10)

// 0x5E7500
RadioListInterface::RadioListInterface(SpaceClientClass *client, int state) :  // NAME 5 thunk confirmed
	ChatPanelUIBase(client),
	State(state),
	Slider(NULL),
	Top(0),
	Selection(-1)
{
	int i;
	memset(Buttons, 0, sizeof(Buttons));
	memset(Rows, 0, sizeof(Rows));
	for (i = 0; i < 7; i++) {
		Texts[i] = NULL;
	}
}

// 0x5E76B0
// the deactivation through Unknown_5C, as ui_playeropt.cpp's: the client's vector and list erase calls sit one
// layer down (Unknown_5C -> the clear helper -> clear), out of line
RadioListInterface::~RadioListInterface()
{
	Deactivate();
	if (Slider) {
		Slider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
}

// 0x5E78B0
void RadioListInterface::One_Time()
{
	if (Load_Interface_Mesh("cht02", "cht02.ini")) {
		int i;
		for (i = 0; i < 3; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B856CC[i], NULL);
		}
		for (i = 0; i < 7; i++) {
			char name[0x20];	// NAME 3 agree qwen+sonnet: neutral (D10)
			_snprintf(name, sizeof(name), "NAME%02d", i);
			Rows[i] = Add_Button(i + 5, name, NULL);
			Rows[i]->Unknown2C_0A = true;
			_snprintf(name, sizeof(name), "name%02d_Cht02", i);
			Texts[i] = Create_Peek(TheFontManager->Get_Style(name, Interface_Mesh()));
		}
		Unknown_5E8C20();
		Slider = Add_Slider(0x0D, 0);
		Slider->Attach(InterfaceMesh, 0, 0);
		Add_Back_Gadget(0, Vector3(0.0f, 0.0f, 0.0f));
	}
}

// 0x5E7AD0
void RadioListInterface::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort_scope(this);	// NAME 3 agree qwen+sonnet; was sort: neutral (D10)
		ChatPanelUIBase::Activate();
		Clear_Players();
		Unknown_5E81A0();
		Top = -1;
		Setup_List_Slider(0);
		Request_List();
		Enable_Buttons(true);
		Update_Slots();
		if (Buttons[0]) {
			((RenderObjGadgetClass *)Buttons[0])->Unknown_66C360();
		}
	}
}

// 0x5E7C80
void RadioListInterface::Deactivate()
{
	if (Active) {
		Enable_Buttons(false);
		Clear_Players();
		Unknown_5E81A0();
		InterfaceMemberClass::Deactivate();
	}
}

// 0x5E7DA0
void RadioListInterface::Update_Render()
{
	Update_List_Slider();
	Update_Highlights();
}

// 0x5E7E60
bool RadioListInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Close();

			return(true);
		case 2:
		case 3:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Unknown_5E85F0(key);
			return(true);
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Process_Selection(key - 5);
			return(true);
	}
	return(false);
}

// 0x5E7F90
void RadioListInterface::Setup_List_Slider(int count)	// NAME 5 thunk confirmed; was Unknown_5E7F90
{
	Slider->Set_Range((float)count, 7.0f, true);
	Update_List_Slider();
}

// 0x5E8000
void RadioListInterface::Update_List_Slider()	// NAME 5 thunk confirmed; was Update_Top
{
	int top = (int)Slider->Value;	// NAME 3 agree qwen+sonnet: neutral (D10)
	if (Top != top) {
		Top = top;
		Update_Slots();
	}
}

// 0x5E8040
void RadioListInterface::Update_Slots()	// NAME 5 thunk confirmed; was Unknown_5E8040
{
	for (int i = 0; i < 7; i++) {
		unsigned int index = Top + i;	// NAME 1: neutral (D10)
		if (index < Names.size()) {
			Texts[i]->Change_Text(Names[index].c_str(), 0);
			Rows[i]->Enable(true);
		} else {
			Texts[i]->Change_Text("", 0);
			Rows[i]->Enable(false);
		}
	}
}

// 0x5E80E0
void RadioListInterface::Clear_Players()	// NAME 5 thunk confirmed; was Clear_Names
{
	Names.clear();
}

// 0x5E81A0
void RadioListInterface::Unknown_5E81A0()
{
	Unknown0C0.clear();
}

// 0x5E8240
// the client's loop form: ++ on the list iterator, the wcscoll result in a named int (with it++ and the
// test inline, the inner copy's destructor is merged into one _Tidy call and the copies' slots swap)
void RadioListInterface::Update_Players()	// NAME 5 thunk probable; was Unknown_5E8240
{
	Clear_Players();
	for (std::list<std::string>::iterator it = Unknown0C0.begin(); it != Unknown0C0.end(); ++it) {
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
}

// 0x5E84F0
void RadioListInterface::Update_Highlights()	// NAME 5 thunk confirmed; was Unknown_5E84F0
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

// 0x5E8580
void RadioListInterface::Process_Selection(int index)	// NAME 5 thunk confirmed; was Unknown_5E8580
{
	if (State != 1) {
		Selection = index + Top;
		if (Selection >= 0 && Selection < (int)Names.size()) {
			Buttons[1]->Enable(true);
		}
	}
}

// 0x5E85F0
// 0x5E85F0 (the two dead Names.size() after the packet's name assign spend the inline budget: its self-assign branch's erase called out of line, as the client's; D272)
void RadioListInterface::Unknown_5E85F0(int key)  // NAME 1 neutral
{
	SpaceClientClass *space_client = Client->As_Space_Client();	// NAME 3 agree qwen+sonnet; was sclient: neutral (D10)
	ChatPanelInterface *chat_panel = space_client->ChatPanel.Peek();	// NAME 3 agree qwen+sonnet; was chat: neutral (D10)
	switch (State) {
		case 0:
			if (key == 2) {
				Close();

				if (Selection >= 0) {
					int player_id = Client->Get_Unknown1138();	// NAME 3 agree qwen+sonnet; was id: neutral (D10)
					ClientChatRequestPacketClass packet(6, player_id);
					packet.Unknown24 = Names[Selection];
					Client->Send_Packet(&packet);
				}
			} else if (key == 3) {
				Close();

				if (chat_panel) {
					chat_panel->Set_Window(2);
				}
			}
			break;
		case 1:
			if (key == 2) {
				Close();

				if (chat_panel) {
					chat_panel->Set_Window(1);
				}
			}
			break;
	}
}

// 0x5E8860
void RadioListInterface::Enable_Buttons(bool on)	// NAME 5 thunk confirmed; was Unknown_5E8860
{
	int i;
	for (i = 0; i < 3; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(on);
		}
	}
	for (i = 0; i < 7; i++) {
		if (Rows[i]) {
			Rows[i]->Enable(on);
		}
	}
	if (on && Selection < 0) {
		if (State == 0) {
			Buttons[1]->Enable(false);
		} else if (State == 1) {
			((RenderObjGadgetClass *)Buttons[2])->Unknown_8C(true);
			Buttons[2]->Enable(false);
		}
	}
}

// 0x5E8930
void RadioListInterface::Request_List()
{
	SpaceClientClass *space_client = Client->As_Space_Client();	// NAME 3 agree qwen+sonnet; was sclient: neutral (D10)
	ChatPanelInterface *chat_panel = space_client->ChatPanel.Peek();	// NAME 3 agree qwen+sonnet; was chat: neutral (D10)
	if (State == 0) {
		int player_id = Client->Get_Unknown1138();	// NAME 3 agree qwen+sonnet; was id: neutral (D10)
		ClientChatRequestPacketClass packet(0x19, player_id);
		packet.Unknown24 = chat_panel->Unknown_5682C0();
		Client->Send_Packet(&packet);
	} else if (State == 1) {
		int player_id = Client->Get_Unknown1138();	// NAME 3 agree qwen+sonnet; was id: neutral (D10)
		ClientChatRequestPacketClass packet(0x1B, player_id);
		packet.Unknown24 = chat_panel->Unknown_5682C0();
		Client->Send_Packet(&packet);
	}
}

// 0x5E8C20
void RadioListInterface::Unknown_5E8C20()
{
	RefCountPtr<FontSys> title = Create_Peek(TheFontManager->Get_Style("TITLE_Cht02", Interface_Mesh()));	// NAME 1: neutral (D10)
	RefCountPtr<FontSys> button1 = Create_Peek(TheFontManager->Get_Style("BUTTON01_Cht02", Interface_Mesh()));	// NAME 1: neutral (D10)
	RefCountPtr<FontSys> button2 = Create_Peek(TheFontManager->Get_Style("BUTTON02_Cht02", Interface_Mesh()));	// NAME 1: neutral (D10)
	switch (State) {
		case 0:
			if (title) {
				title->Change_Text("Public Channels", 0);
			}
			if (button1) {
				button1->Change_Text("Join", 0);
			}
			if (button2) {
				button2->Change_Text("Private", 0);
			}
			break;
		case 1:
			if (title) {
				title->Change_Text("Channel Members", 0);
			}
			if (button1) {
				button1->Change_Text("OK", 0);
			}
			if (button2) {
				button2->Change_Text(" ", 0);
			}
			break;
	}
}

// 0x5E8E30
void RadioListInterface::Set_Channel_List(int state, std::vector<std::string> names)
{
	if (state != State) {
		return;
	}
	Unknown_5E81A0();
	for (std::vector<std::string>::iterator it = names.begin(); it != names.end(); it++) {
		Unknown0C0.push_back(*it);
	}
	Update_Players();
	Enable_Buttons(true);
	Update_Slots();
}

// 0x5E8FF0
void RadioListInterface::Unknown_5E8FF0(int state, std::string name)  // NAME 1 neutral
{
	if (state != State) {
		return;
	}
	Unknown0C0.push_back(name);
	Update_Players();
	Update_Slots();
}

// 0x5E9160
void RadioListInterface::Unknown_5E9160(int state, std::string name)  // NAME 1 neutral
{
	if (state != State) {
		return;
	}
	for (std::list<std::string>::iterator it = Unknown0C0.begin(); it != Unknown0C0.end(); it++) {
		std::string other = *it;	// NAME 3 agree qwen+sonnet: neutral (D10)
		if (strcmp(other.c_str(), name.c_str()) == 0) {
			Unknown0C0.erase(it);
			break;
		}
	}
	Update_Players();
	Update_Slots();
}

/*
**	Notes.
**	Object 0x5E7500-0x5E940F: the constructor 0x5E7500 opens it, after ui_radio_entry.cpp's adjustor thunks
**	0x5E74E0 / 0x5E74F0; this window's adjustor thunks 0x5E93F0 / 0x5E9400 close it and ui_radio_main.cpp's
**	constructor 0x5E9410 follows. ui_chat_panel.cpp makes it (+0xE4) as RadioListInterface; cpacket.cpp calls 0x5E8E30,
**	0x5E8FF0 and 0x5E9160 through the panel's UnknownE4, a RadioListInterface * (the state is the first argument: the
**	client pushes it last). Requests: 6 joins the selected channel, 25 (0x19) asks for the public channels, 27 (0x1B)
**	for the channel's members.
*/
