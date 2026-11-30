// Earth & Beyond client (reconstruction): app\client\ui_playeropt.cpp (the client's __FILE__
// 'e:\build\beta\G\app\Client\ui_playeropt.cpp', 0x5D8C40-0x5DAE8F by its assert, its tables and its neighbours).
#include <string.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <list>
#include "ui_playeropt.h"
#include "sclient.h"
#include "gadget.h"
#include "gd_slider.h"
#include "fontmanager.h"
#include "client.h"
#include "..\input\input.h"
#include "..\packets\pkclientchat.h"
#include "co.h"
#include "gd_robj.h"
#include "local_interface_sort.h"
#include "..\audio\soundlib.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
// The client at InterfaceClass +0x40, as ui_chat_panel.cpp declares it
class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();					// +0x18 (SpaceClientClass's returns itself)  // NAME 2 builder: ui_manu.cpp's FAIL_IF's
};

extern FontManagerClass *TheFontManager;				// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: 0xBE67C4

// The buttons' models and tooltips (0xB84594)
static const char *Unknown_B84594[] = { "exit", "button01", "button02", "button03" };	// NAME 1: neutral (D10)

// 0x5D8C40
PlayerOptionsInterface::PlayerOptionsInterface(SpaceClientClass *client) :
	ChatPanelUIBase(client),
	Slider(NULL),
	Top(0),
	Selection(-1),
	SortedNames(0),
	Unknown0C0(0)
{
	memset(ButtonGadgets, 0, sizeof(ButtonGadgets));
	memset(Unknown0DC, 0, sizeof(Unknown0DC));
	for (int i = 0; i < 7; i++) {
		Unknown0F8[i] = NULL;
	}
}

// 0x5D8E90
PlayerOptionsInterface::~PlayerOptionsInterface()
{
	IgnoreEntry->Deactivate();
	IgnoreEntry = NULL;
	Deactivate();
	if (Slider) {
		Slider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
}

// 0x5D9100
void PlayerOptionsInterface::Unknown_54()
{
	if (Load_Interface_Mesh("tsi27a", "fa_tsi27a.ini")) {
		int i;
		for (i = 0; i < 4; i++) {
			ButtonGadgets[i] = Add_Button(i + 1, Unknown_B84594[i], NULL);
			GadgetClass::Set_Tooltip(ButtonGadgets[i], "UI_PLAYEROPT", Unknown_B84594[i]);
		}
		char name[0x20];	// NAME 3 agree qwen+sonnet
		for (i = 0; i < 7; i++) {
			_snprintf(name, sizeof(name), "name%02d", i);
			Unknown0DC[i] = Add_Button(i + 6, name, NULL);
			Unknown0DC[i]->Unknown2C_0A = true;
			_snprintf(name, sizeof(name), "name%02d_tsi27a", i);
			Unknown0F8[i] = Create_Peek(TheFontManager->Get_Style(name, Interface_Mesh()));
		}
		Slider = Add_Slider(0xE, 0);
		Slider->Attach(InterfaceMesh, 0, 0);
		IgnoreEntry = Create_Get(new UIPTradeCreditsClass(Client->As_Space_Client(), 1, 0x14));
		IgnoreEntry->Unknown_54();
		IgnoreEntry->ConvertText = true;
		IgnoreEntry->Unknown_64A270("Ignore Player");
		Add_Back_Gadget(1, Vector3(0.0f, 0.0f, 0.0f));
	}
}

// 0x5D9410
void PlayerOptionsInterface::Activate()
{
	if (!Is_Active()) {
		InterfaceSortScopeClass sort(this);
		ChatPanelUIBase::Activate();
		Unknown_5D9BB0();
		Unknown_5D9C70();
		Top = -1;
		Unknown_5D9A40(0);
		Unknown_5DA570();
		Enable_Buttons(true);
		if (ButtonGadgets[0]) {
			((RenderObjGadgetClass *)ButtonGadgets[0])->Unknown_66C360();
		}
	}
}

// 0x5D9610
void PlayerOptionsInterface::Deactivate()
{
	if (Active) {
		Enable_Buttons(false);
		Unknown_5D9BB0();
		Unknown_5D9C70();
		InterfaceClass::Deactivate();
	}
}

// 0x5D9730
void PlayerOptionsInterface::Unknown_60()
{
	Unknown_5D9AC0();
	Update_Highlights();
	Update_Target_Button();
	Unknown_5DA0D0();
}

// 0x5D9870
bool PlayerOptionsInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Deactivate();
			Closed = 1;
			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			IgnoreEntry->Activate();
			IgnoreEntry->Unknown_64A2B0("");
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Unknown_5DA340();
			return(true);
		case 4:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Unknown_5DAB50();
			return(true);
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Unknown_5DA060(key - 6);
			return(true);
	}
	return(false);
}

// 0x5D99F0
void PlayerOptionsInterface::Unknown_7C(UIViewClass *view, bool arg)
{
	if (View != view) {
		if (IgnoreEntry) {
			IgnoreEntry->Unknown_7C(view, false);
		}
		InterfaceClass::Unknown_7C(view, arg);
	}
}

// 0x5D9A40
void PlayerOptionsInterface::Unknown_5D9A40(int count)
{
	Slider->Set_Range((float)count, 7.0f, true);
	Unknown_5D9AC0();
}

// 0x5D9AC0
void PlayerOptionsInterface::Unknown_5D9AC0()
{
	int top = (int)Slider->Value;
	if (Top != top) {
		Top = top;
		Unknown_5D9B10();
	}
	Slider->Unknown_66FD80(false);
}

// 0x5D9B10
void PlayerOptionsInterface::Unknown_5D9B10()
{
	for (int i = 0; i < 7; i++) {
		unsigned int index = Top + i;	// NAME 3 agree qwen+sonnet
		if (index < SortedNames.size()) {
			Unknown0F8[i]->Change_Text(SortedNames[index].c_str(), 0);
			Unknown0DC[i]->Enable(true);
		} else {
			Unknown0F8[i]->Change_Text("", 0);
			Unknown0DC[i]->Enable(false);
		}
	}
}

// 0x5D9BB0
void PlayerOptionsInterface::Unknown_5D9BB0()
{
	SortedNames.clear();
}

// 0x5D9C70
void PlayerOptionsInterface::Unknown_5D9C70()
{
	Unknown0C0.clear();
}

// the client's loop form: ++ on the list iterator, the wcscoll result in a named int (as ui_radio_list 0x5E8240)
// 0x5D9D10
void PlayerOptionsInterface::Unknown_5D9D10()
{
	Unknown_5D9BB0();
	for (std::list<std::string>::iterator node = Unknown0C0.begin(); node != Unknown0C0.end(); ++node) {
		std::string name = *node;	// NAME 3 agree qwen+sonnet
		std::vector<std::string>::iterator pos;
		for (pos = SortedNames.begin(); pos != SortedNames.end(); pos++) {
			std::string other = *pos;
			int result = wcscoll((const wchar_t *)name.c_str(), (const wchar_t *)other.c_str());
			if (result < 0) {
				break;
			}
		}
		SortedNames.insert(pos, name);
	}
	Top = -1;
	Unknown_5D9A40(SortedNames.size());
	Selection = -1;
	ButtonGadgets[2]->Enable(false);
}

// 0x5D9FD0
void PlayerOptionsInterface::Update_Highlights()
{
	float x;
	float y;
	Unknown_42ECF0(&x, &y);
	for (int i = 0; i < 7; i++) {
		if (Unknown0DC[i]->Is_Over(x, y) || Top + i == Selection) {
			Unknown0F8[i]->Set_Has_Focus(true);
		} else {
			Unknown0F8[i]->Set_Has_Focus(false);
		}
	}
}

// 0x5DA060
void PlayerOptionsInterface::Unknown_5DA060(int index)
{
	int size = SortedNames.size();
	int selection = Top + index;
	if (selection < size) {
		Selection = selection;
		ButtonGadgets[2]->Enable(true);
	}
}

// 0x5DA0D0
void PlayerOptionsInterface::Unknown_5DA0D0()
{
	if (IgnoreEntry.Peek() != NULL && IgnoreEntry->Is_Active()) {
		int state = IgnoreEntry->Unknown_64A220();
		if (state) {
			int length;
			if (state == 2 && (length = strlen(IgnoreEntry->Unknown_64A240())) != 0) {
				int id = ((ClientClass *)Client)->Unknown1138;
				ClientChatRequestPacketClass packet(10, id);
				packet.Unknown14 = std::string(IgnoreEntry->Unknown_64A240());
				((ClientClass *)Client)->Send_Packet(&packet);
			}
			IgnoreEntry->Deactivate();
		}
	}
}

// 0x5DA2B0
void PlayerOptionsInterface::Enable_Buttons(bool on)
{
	int i;
	for (i = 0; i < 4; i++) {
		if (ButtonGadgets[i]) {
			ButtonGadgets[i]->Enable(on);
		}
	}
	for (i = 0; i < 7; i++) {
		if (Unknown0DC[i]) {
			Unknown0DC[i]->Enable(on);
		}
	}
	if (!on) {
		return;
	}
	if (Selection < 0) {
		ButtonGadgets[2]->Enable(false);
	}
}



















































































// 0x5DA340
void PlayerOptionsInterface::Unknown_5DA340()
{
	int list_size = SortedNames.size();
	FAIL_IF(Selection < 0 || Selection >= list_size) return;
	std::string name = SortedNames[Selection];	// NAME 3 agree qwen+sonnet
	int id = ((ClientClass *)Client)->Unknown1138;
	ClientChatRequestPacketClass packet(0xB, id);
	packet.Unknown14 = std::string(name.c_str());
	((ClientClass *)Client)->Send_Packet(&packet);
}

// 0x5DA570
void PlayerOptionsInterface::Unknown_5DA570()
{
	int id = ((ClientClass *)Client)->Unknown1138;
	ClientChatRequestPacketClass packet(0x17, id);
	((ClientClass *)Client)->Send_Packet(&packet);
}

// 0x5DA600
void PlayerOptionsInterface::Unknown_5DA600(std::vector<std::string> names)
{
	Unknown_5D9C70();
	for (std::vector<std::string>::iterator it = names.begin(); it != names.end(); it++) {
		Unknown0C0.push_back(*it);
	}
	Unknown_5D9D10();
	Unknown_5D9B10();
	Enable_Buttons(true);
}

// 0x5DA780
void PlayerOptionsInterface::Unknown_5DA780(std::string name)
{
	Unknown0C0.push_back(name);
	Unknown_5D9D10();
	Unknown_5D9B10();
}

// 0x5DA8C0
void PlayerOptionsInterface::Remove_Player(std::string name)
{
	for (std::list<std::string>::iterator it = Unknown0C0.begin(); it != Unknown0C0.end(); it++) {
		std::string other = *it;
		if (strcmp(other.c_str(), name.c_str()) == 0) {
			Unknown0C0.erase(it);
			break;
		}
	}
	Unknown_5D9D10();
	Unknown_5D9B10();
}

// 0x5DAAD0
void PlayerOptionsInterface::Update_Target_Button()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	ClientObjectClass *target;
	if (!sclient->Unknown_744B60() && sclient && sclient->MainView && (target = sclient->MainView->Get_Target_Object()) != NULL && target->Unknown_6F5A40()) {
		ButtonGadgets[3]->Enable(true);
	} else {
		ButtonGadgets[3]->Enable(false);
	}
}

// 0x5DAB50
void PlayerOptionsInterface::Unknown_5DAB50()
{
	ClientObjectClass *target = Unknown_5DAD50();
	if (target) {
		std::string name;	// NAME 3 agree qwen+sonnet
		target->Get_Name(name);
		int id = ((ClientClass *)Client)->Unknown1138;
		ClientChatRequestPacketClass packet(10, id);
		packet.Unknown14 = std::string(name.c_str());
		((ClientClass *)Client)->Send_Packet(&packet);
	}
}

// 0x5DAD50
ClientObjectClass *PlayerOptionsInterface::Unknown_5DAD50()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	if (sclient->Unknown_744B60()) {
		return(NULL);
	}
	ClientObjectClass *target = NULL;
	if (sclient && sclient->MainView) {
		target = sclient->MainView->Get_Target_Object();
		if (target == NULL || !target->Unknown_6F5A40()) {
			return(NULL);
		}
	}
	return(target);
}

/*
**	Reconstruction notes (CP1, 2026-11-06)
**
**	The object runs 0x5D8C40-0x5DAE8F: the constructor, the destructor, the slots +0x54-+0x7C and the list helpers
**	in address order, then the list's insert(it, n, x) 0x5DADC0, a static initialiser 0x5DAE40 and the deleting
**	destructor's two this-adjusting entries 0x5DAE70 / 0x5DAE80 (tables 0xAF58A4, 0xAF5898). ui_popup_browser.cpp's
**	window follows at 0x5DAE90. The window is ui_friends.cpp's twin: the same slider, rows and request packets over
**	a list of names (requests 0x17, 10, 11); its text entry is ui_ptrade.cpp's credits entry (0x649890) asking
**	'Ignore Player'. Compiler-generated: 0x5D8E60 (deleting destructor), 0x5DADC0, 0x5DAE40, 0x5DAE70, 0x5DAE80.
**
**	Every function is byte-exact. The levers: 0x5D9D10's loop with ++node and a named wcscoll result; the lists emptied with clear() in
**	0x5D9BB0 / 0x5D9C70 (an extra inline level: the destructor's inlined slot +0x5C then calls the erases out of
**	line); 0x5DA2B0 written with an early return, which the client never inlines; 0x5D9410 sending through
**	0x5DA570 and 0x5DAB50 asking 0x5DAD50 (inlined helpers take the budget the client spent there); the model
**	through Interface_Mesh() (0x5D9100) and the entry through Peek() / Is_Active() (0x5DA0D0).
*/
