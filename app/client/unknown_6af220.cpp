// Earth & Beyond client (reconstruction): app\client\unknown_6af220.cpp, the GM tools' player inventory window
// ('tsi27a'). No string names the file (no asserts): the name is provisional (NAME 1, D137). Notes at the end.
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include <map>
#include "unknown_6af220.h"
#include "client.h"
#include "gadget.h"
#include "gd_robj.h"
#include "gd_slider.h"
#include "fontmanager.h"
#include "local_interface_sort.h"
#include "..\input\input.h"
#include "..\packets\pkgmdestroyitem.h"
#include "..\audio\soundlib.h"
#include "..\shared\auth_product.h"
extern FontManagerClass *TheFontManager;	// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: neutral (D10)

// The buttons Unknown_54 makes: their models' names (0xB91B80)
static const char *Unknown_B91B80[4] = { "exit", "button01", "button02", "button03" };	// NAME 1: neutral (D10)

// 0x6AF220
GMInventoryWindowClass::GMInventoryWindowClass(SpaceClientClass *client) :
	ChatPanelUIBase(client),
	Slider(NULL),
	Top(0),
	Selected(-1),
	PlayerID(0)
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(Rows, 0, sizeof(Rows));
	for (int i = 0; i < 7; i++) {
		RowTexts[i] = NULL;
	}
	Names["InvShipEquipped"] = "Equipped:";
	Names["InvShipCargo"] = "Cargo:";
	Names["InvPlayerSecure"] = "Vault:";
}

// 0x6AF810
GMInventoryWindowClass::~GMInventoryWindowClass()
{
	Deactivate();
	if (Slider) {
		Slider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
}

// 0x6AFB10
void GMInventoryWindowClass::Unknown_54()
{
	if (Load_Interface_Mesh("tsi27a", "fa_tsi27a.ini")) {
		char name[0x40];
		int i;
		for (i = 0; i < 4; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B91B80[i], NULL);
			if (i > 0) {
				_snprintf(name, sizeof(name), "button%02d_tsi27a", i);
				FontSys *style = TheFontManager->Get_Style(name, Interface_Mesh());
				if (style) {
					if (i == 1) {
						style->Change_Text("Remove", 0);
					} else if (i == 2) {
						style->Change_Text("Remove All", 0);
					} else if (i == 3) {
						style->Change_Text("", 0);
					}
				}
			}
		}
		((RenderObjGadgetClass *)Buttons[3])->Unknown_8C(true);
		for (i = 0; i < 7; i++) {
			_snprintf(name, 0x20, "name%02d", i);
			Rows[i] = Add_Button(i + 6, name, NULL);
			Rows[i]->Unknown2C_0A = true;
			_snprintf(name, 0x20, "name%02d_tsi27a", i);
			RowTexts[i] = Create_Peek(TheFontManager->Get_Style(name, Interface_Mesh()));
		}
		FontSys *title = TheFontManager->Get_Style("ignore00_tsi27a", Interface_Mesh());
		if (title) {
			title->Change_Text("Inventory", 0);
		}
		Slider = Add_Slider(0xE, 0);
		Slider->Attach(InterfaceMesh, 0, 0);
		Add_Back_Gadget(1, Vector3(0.0f, 0.0f, 0.0f));
	}
}

// 0x6AFDE0
void GMInventoryWindowClass::Activate()
{
	if (!Is_Active()) {
		InterfaceSortScopeClass sort(this);
		ChatPanelUIBase::Activate();
		Unknown_6B1000();
		Top = -1;
		Set_Slider_Range(0);
		Unknown_6B0940(true);
		if (Buttons[0]) {
			((RenderObjGadgetClass *)Buttons[0])->Unknown_66C360();
		}
		ChatPanelUIBase::Activate();
	}
}

// 0x6AFF60
void GMInventoryWindowClass::Deactivate()
{
	if (Active) {
		Unknown_6B0940(false);
		Unknown_6B1000();
		InterfaceClass::Deactivate();
	}
}

// 0x6B0040
void GMInventoryWindowClass::Unknown_60()
{
	Update_Scroll();
	Update_Highlights();
}

// 0x6B0090
bool GMInventoryWindowClass::Process_Input(int key)
{
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Deactivate();
			Closed = 1;
			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Remove_Selected();
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Remove_All();
			return(true);
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Select_Row(key - 6);
			Items.size();	// dead read (D130, not the client's code): spends the inline budget so the expanded 0x6B0820 calls the map's lower_bound 0x6B18E0 out of line as the client does
			return(true);
	}
	return(false);
}

// 0x6B0290
void GMInventoryWindowClass::Unknown_7C(UIViewClass *view, bool arg)
{
	if (View != view) {
		InterfaceClass::Unknown_7C(view, arg);
	}
}

// 0x6B02C0
void GMInventoryWindowClass::Set_Slider_Range(int count)
{
	Slider->Set_Range((float)count, 7.0f, true);
	Update_Scroll();
}

// 0x6B0340
void GMInventoryWindowClass::Update_Scroll()
{
	int top = (int)Slider->Value;
	if (Top != top) {
		Top = top;
		Update_Rows();
	}
	Slider->Unknown_66FD80(false);
}

// 0x6B0390
bool GMInventoryWindowClass::Is_Heading(unsigned int index)
{
	if (index < Items.size()) {
		if (Names.find(Items[index]) != Names.end()) {
			return(true);
		}
	}
	return(false);
}

// 0x6B0460
void GMInventoryWindowClass::Update_Rows()
{
	for (int i = 0; i < 7; i++) {
		unsigned int index = Top + i;
		if (index < Items.size()) {
			if (Is_Heading(index)) {
				RowTexts[i]->Change_Text(Names[Items[index]].c_str(), 0);
				Rows[i]->Enable(false);
			} else {
				RowTexts[i]->Change_Text(Items[index].c_str(), 0);
				Rows[i]->Enable(true);
			}
		} else {
			RowTexts[i]->Change_Text("", 0);
			Rows[i]->Enable(false);
		}
	}
}

// 0x6B05F0
void GMInventoryWindowClass::Reset_Selection()
{
	Top = -1;
	Set_Slider_Range(Items.size());
	Selected = -1;
	Buttons[1]->Enable(false);
}

// 0x6B06C0
void GMInventoryWindowClass::Update_Highlights()
{
	float x = 0.0f;
	float y = 0.0f;
	Names.size();	// dead read (D130, not the client's code): spends the inline budget so slot +0x60 calls this function out of line as the client does
	Unknown_42ECF0(&x, &y);
	for (int i = 0; i < 7; i++) {
		if (Rows[i]->Is_Over(x, y) || Top + i == Selected || Is_Heading(Top + i)) {
			RowTexts[i]->Set_Has_Focus(true);
		} else {
			RowTexts[i]->Set_Has_Focus(false);
		}
	}
}

// 0x6B0820
void GMInventoryWindowClass::Select_Row(int row)
{
	int size = Items.size();
	if (Top + row < size) {
		int index = Top + row;
		Selected = index;
		if (Is_Heading(index)) {
			Buttons[1]->Enable(false);
		} else {
			Buttons[1]->Enable(true);
		}
	}
}

// 0x6B0940
void GMInventoryWindowClass::Unknown_6B0940(bool on)
{
	int i;
	for (i = 0; i < 4; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(on);
		}
	}
	for (i = 0; i < 7; i++) {
		if (Rows[i]) {
			Rows[i]->Enable(on);
		}
	}
	if (on) {
		if (Selected < 0) {
			Buttons[1]->Enable(false);
		}
	}
}

// 0x6B09D0
void GMInventoryWindowClass::Set_Inventory(int unknown, std::vector<std::string> *strings)
{
	PlayerID = unknown;
	Items = *strings;
	Refresh_List(0);
	Unknown_6B0940(true);
}

// 0x6B0C80
void GMInventoryWindowClass::Remove_Selected()
{
	int index = Selected;
	if (index != -1) {
		GMDestroyItemRequestPacketClass packet(PlayerID, Items[index].c_str(), false);
		((ClientClass *)Client)->Send_Packet(&packet);
		Items.erase(Items.begin() + index);
		Refresh_List(0);
	}
}

// 0x6B0E90
void GMInventoryWindowClass::Remove_All()
{
	GMDestroyItemRequestPacketClass packet(PlayerID, NULL, true);
	((ClientClass *)Client)->Send_Packet(&packet);
	Deactivate();
	Closed = 1;
}

// 0x6B0F30
void GMInventoryWindowClass::Refresh_List(int unknown)
{
	Reset_Selection();
	Update_Rows();
}

// 0x6B1000
void GMInventoryWindowClass::Unknown_6B1000()
{
	Items.clear();
	PlayerID = -1;
}

/*
**	Notes.
**	Object 0x6AF220-0x6B245F: the constructor 0x6AF220 opens it; its map<string, string> and vector<string>
**	instances 0x6B1250-0x6B23E0 follow its last function 0x6B1000, and this window's adjustor thunks 0x6B2440 /
**	0x6B2450 close it (the sibling window 0x6B2460, GM_VIEW_MISSION_LOG's, follows). cpacket.cpp's 0x73F2E0 makes
**	it for GM_EDIT_PLAYER_INVENTORY 234 (it includes this window's header). The base is ChatPanelUIBase
**	(0x56D280, 40 slots), which the table 0xAFDC6C shares slots 1-20, 25, 27-30 and 32-39 with.
**	Every function is written and exact. Two dead reads (D130, marked, not the client's code): Names.size() in
**	0x6B06C0 and Items.size() in slot +0x68. 0x6B0940's last test is two nested ifs: with 'on && Selected < 0'
**	its four callers expand it, the client calls it. 0x6B1000 empties the list with clear(), one inline layer over
**	erase(begin(), end()): with the erase written out the destructor (through the expanded slot +0x5C) keeps the
**	copy's end in a stack slot and slot +0x58 walks other registers. 0x6B0F30 takes one argument it never reads
**	(the client's 'ret 4').
*/
