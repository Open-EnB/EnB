// Earth & Beyond client (reconstruction): app\client\ui_gm_view_missions.cpp, the GM tools' mission log window
// ('tsi27a'). No string names the file (no asserts): the name is provisional (NAME 1, D137). Notes at the end.
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include "ui_gm_view_missions.h"
#include "client.h"
#include "gadget.h"
#include "gd_robj.h"
#include "gd_slider.h"
#include "fontmanager.h"
#include "local_interface_sort.h"
#include "..\input\input.h"
#include "..\packets\pkgmresetmission.h"
#include "..\audio\soundlib.h"
#include "..\shared\auth_product.h"

// The buttons Unknown_54 makes: their models' names (0xB91C40)
static const char *Unknown_B91C40[5] = { "exit", "button01", "button02", "button03", NULL };	// NAME 1: neutral (D10)

// 0x6B2460
GMViewMissionsInterfaceClass::GMViewMissionsInterfaceClass(SpaceClientClass *client) :  // NAME 5 thunk confirmed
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
}

// 0x6B25D0
GMViewMissionsInterfaceClass::~GMViewMissionsInterfaceClass()  // NAME 5 thunk confirmed
{
	Deactivate();
	if (Slider) {
		Slider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
}

// 0x6B27E0
void GMViewMissionsInterfaceClass::One_Time()
{
	if (Load_Interface_Mesh("tsi27a", "fa_tsi27a.ini")) {
		char name[0x40];
		int i;
		for (i = 0; i < 4; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B91C40[i], NULL);
			if (i > 0) {
				_snprintf(name, sizeof(name), "button%02d_tsi27a", i);
				FontSys *style = TheFontManager->Get_Style(name, Interface_Mesh());
				if (style) {
					if (i == 1) {
						style->Change_Text("Reset", 0);
					} else if (i == 2) {
						style->Change_Text("Reset All", 0);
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
			Rows[i]->HighlightDisabled = true;
			_snprintf(name, 0x20, "name%02d_tsi27a", i);
			RowTexts[i] = Create_Peek(TheFontManager->Get_Style(name, Interface_Mesh()));
		}
		FontSys *title = TheFontManager->Get_Style("ignore00_tsi27a", Interface_Mesh());
		if (title) {
			title->Change_Text("Mission Log", 0);
		}
		Slider = Add_Slider(0xE, 0);
		Slider->Attach(InterfaceMesh, 0, 0);
		Add_Back_Gadget(1, Vector3(0.0f, 0.0f, 0.0f));
	}
}

// 0x6B2AB0
void GMViewMissionsInterfaceClass::Activate()
{
	if (!Is_Active()) {
		InterfaceSortScopeClass sort(this);
		ChatPanelUIBase::Activate();
		Clear_List();
		Top = -1;
		Setup_List_Slider(0);
		Enable_Buttons(true);
		if (Buttons[0]) {
			((RenderObjGadgetClass *)Buttons[0])->Unknown_66C360();
		}
		ChatPanelUIBase::Activate();
	}
}

// 0x6B2C30
void GMViewMissionsInterfaceClass::Deactivate()
{
	if (Active) {
		Enable_Buttons(false);
		Clear_List();
		InterfaceMemberClass::Deactivate();
	}
}

// 0x6B2D10
void GMViewMissionsInterfaceClass::Update_Render()
{
	Update_List_Slider();
	Update_Highlights();
}

// 0x6B2DF0
bool GMViewMissionsInterfaceClass::Process_Input(int key)
{
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Close();

			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Remove_Item();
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
			Process_Selection(key - 6);
			return(true);
	}
	return(false);
}

// 0x6B2F30
void GMViewMissionsInterfaceClass::Change_View(UIViewClass *view, bool arg)
{
	if (View != view) {
		InterfaceMemberClass::Change_View(view, arg);
	}
}

// 0x6B2F60
void GMViewMissionsInterfaceClass::Setup_List_Slider(int count)	// NAME 5 thunk confirmed; was Set_Slider_Range
{
	Slider->Set_Range((float)count, 7.0f, true);
	Update_List_Slider();
}

// 0x6B2FE0
void GMViewMissionsInterfaceClass::Update_List_Slider()	// NAME 5 thunk confirmed; was Unknown_6B2FE0
{
	int top = (int)Slider->Value;
	if (Top != top) {
		Top = top;
		Update_Slots();
	}
	Slider->Refresh(false);
}

// 0x6B3030
void GMViewMissionsInterfaceClass::Update_Slots()	// NAME 5 thunk confirmed; was Unknown_6B3030
{
	for (int i = 0; i < 7; i++) {
		unsigned int index = Top + i;
		if (index < Items.size()) {
			RowTexts[i]->Change_Text(Items[index].c_str(), 0);
			Rows[i]->Enable(true);
		} else {
			RowTexts[i]->Change_Text("", 0);
			Rows[i]->Enable(false);
		}
	}
}

// 0x6B30D0
void GMViewMissionsInterfaceClass::Unknown_6B30D0()  // NAME 1 neutral
{
	Top = -1;
	Setup_List_Slider(Items.size());
	Selected = -1;
	Buttons[1]->Enable(false);
}

// 0x6B31A0
void GMViewMissionsInterfaceClass::Update_Highlights()	// NAME 5 thunk probable; was Unknown_6B31A0
{
	float x = 0.0f;
	float y = 0.0f;
	Get_Pointer_Position(&x, &y);
	for (int i = 0; i < 7; i++) {
		if (Rows[i]->Is_Over(x, y) || Top + i == Selected) {
			RowTexts[i]->Set_Has_Focus(true);
		} else {
			RowTexts[i]->Set_Has_Focus(false);
		}
	}
}

// 0x6B3240
void GMViewMissionsInterfaceClass::Process_Selection(int row)	// NAME 5 thunk confirmed; was Select_Row
{
	int size = Items.size();
	if (Top + row < size) {
		Selected = Top + row;
		Buttons[1]->Enable(true);
	}
}

// 0x6B32B0
void GMViewMissionsInterfaceClass::Enable_Buttons(bool on)	// NAME 5 thunk confirmed; was Unknown_6B32B0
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

// 0x6B3340
void GMViewMissionsInterfaceClass::Set_Mission_List(int unknown, std::vector<std::string> *strings)
{
	PlayerID = unknown;
	Items = *strings;
	Unknown_6B38B0(0);
	Enable_Buttons(true);
}

// 0x6B35F0
void GMViewMissionsInterfaceClass::Remove_Item()	// NAME 5 thunk probable; was Reset_Selected_Mission
{
	int index = Selected;
	if (index != -1) {
		index += Top;
		GMResetMissionRequestPacketClass packet(PlayerID, Items[index].c_str(), false);
		Client->Send_Packet(&packet);
		Items.erase(Items.begin() + index);
		Unknown_6B38B0(0);
	}
}

// 0x6B3810
void GMViewMissionsInterfaceClass::Remove_All()	// NAME 5 thunk probable; was Reset_All_Missions
{
	GMResetMissionRequestPacketClass packet(PlayerID, NULL, true);
	Client->Send_Packet(&packet);
	Close();

}

// 0x6B38B0
void GMViewMissionsInterfaceClass::Unknown_6B38B0(int unknown)  // NAME 1 neutral
{
	Unknown_6B30D0();
	Update_Slots();
}

// 0x6B3980
void GMViewMissionsInterfaceClass::Clear_List()
{
	Items.clear();
	PlayerID = -1;
}

/*
**	Notes.
**	Object 0x6B2460-0x6B3A8F: the constructor 0x6B2460 opens it, this window's adjustor thunks 0x6B3A70 / 0x6B3A80
**	close it (user_click_indicator.cpp's 0x6B3A90 follows; the sibling window ui_gm_edit_inv.cpp, GM_EDIT_PLAYER_
**	INVENTORY's, precedes it). cpacket.cpp's 0x73F1F0 makes it for GM_VIEW_MISSION_LOG 235 (it includes this
**	window's header). The base is ChatPanelUIBase (0x56D280, 40 slots); the layout is ui_gm_edit_inv.cpp's without
**	its map of headings. 0x6B35F0 reads Items[Selected + Top] although 0x6B3240 already stores Top plus the row in
**	Selected: the client's own code, kept.
*/
