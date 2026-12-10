// Earth & Beyond client (reconstruction): app\client\ui_guild_list.cpp, the guild list window (no __FILE__; client
// 0x81E030-0x81F0FF after ui_guild.cpp's end 0x81E02F, its data 0xBA8204-0xBA8267 before verbmanager.cpp's __FILE__).
// PLACEMENT: provisional (D137): the file name from the tooltip section 'UI_GUILD_LIST' (the windows' UI_<file> pattern) and the model 'tsi36a'; a __FILE__ or an assert would place it
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include "ui_guild_list.h"
#include "gadget.h"
#include "gd_slider.h"
#include "fontmanager.h"
#include "gd_robj.h"
#include "rendobj.h"
#include "..\audio\soundlib.h"
#include "..\shared\auth_product.h"


// The buttons' models (0xBA8204)
static const char *Button_Models[3] = { "exit", "button01", NULL };	// NAME 3 agree qwen+sonnet; was Unknown_BA8204: neutral (D10)

// The buttons' tooltips (0xBA8210)
static const char *Button_Tooltips[3] = { "EXIT", "CLOSE", NULL };	// NAME 3 agree qwen+sonnet; was Unknown_BA8210: neutral (D10)

// 0x81E030
GuildListInterface::GuildListInterface(SpaceClientClass *client) :
	ChatPanelUIBase(client),
	Slider(NULL),
	Top(0),
	State(0),
	Lines(0)
{
	memset(Buttons, 0, sizeof(Buttons));
	for (int i = 0; i < 9; i++) {
		Rows[i] = NULL;
	}
}

// 0x81E1E0
GuildListInterface::~GuildListInterface()
{
	Deactivate();
	if (Slider) {
		Slider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
}

// 0x81E3E0
void GuildListInterface::One_Time()
{
	if (Load_Interface_Mesh("tsi36a", "fa_tsi36a.ini")) {
		int i;
		for (i = 0; i < 2; i++) {
			Buttons[i] = Add_Button(i + 1, Button_Models[i], NULL);
			GadgetClass::Set_Tooltip(Buttons[i], "UI_GUILD_LIST", Button_Tooltips[i]);
		}
		for (i = 0; i < 9; i++) {
			char name[0x20];
			_snprintf(name, sizeof(name), "name%02d_TSI36a", i);
			Rows[i] = Create_Peek(TheFontManager->Get_Style(name, Interface_Mesh()));
		}
		Slider = Add_Slider(0x0E, 0);
		Slider->Attach(InterfaceMesh, 0, 0);
		Add_Back_Gadget(1, Vector3(0.0f, 0.0f, 0.0f));
	}
}

// 0x81E5C0
void GuildListInterface::Activate()
{
	if (!Is_Active()) {
		ChatPanelUIBase::Activate();
		Lines.clear();
		Top = -1;
		Setup_List_Slider(0);
		Slider->Set_Value(0.0f, false);
		Enable_Buttons(true);
		if (Buttons[0]) {
			((RenderObjGadgetClass *)Buttons[0])->Unknown_66C360();
		}
		State = 0;
	}
}

// 0x81E770
void GuildListInterface::Deactivate()
{
	if (Is_Active()) {
		State = 0;
		Enable_Buttons(false);
		Clear_Lines();
		InterfaceMemberClass::Deactivate();
	}
}

// 0x81E860
void GuildListInterface::Update_Render()
{
	Update_List_Slider();
	Slider->Refresh(false);
}

// 0x81E920
bool GuildListInterface::Process_Input(int key)
{
	if (key > 0 && key <= 2) {
		SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
		State = 1;
		return(true);
	}
	return(false);
}

// 0x81E970
void GuildListInterface::Change_View(UIViewClass *view, bool arg)  // NAME 1 neutral
{
	if (View != view) {
		InterfaceMemberClass::Change_View(view, arg);
	}
}

// 0x81E9A0
void GuildListInterface::Setup_List_Slider(int count)	// NAME 5 thunk confirmed; was Unknown_81E9A0
{
	Slider->Set_Range((float)count, 9.0f, true);
	Update_List_Slider();
}

// 0x81EA70
void GuildListInterface::Update_List_Slider()	// NAME 5 thunk confirmed; was Unknown_81EA70
{
	int top = (int)Slider->Value;
	if (Top != top) {
		Top = top;
		Refresh_Rows();
	}
}

// 0x81EB10
void GuildListInterface::Refresh_Rows()
{
	for (int i = 0; i < 9; i++) {
		unsigned int index = Top + i;
		if (index < Lines.size()) {
			Rows[i]->Change_Text(Lines[index].c_str(), 0);
		} else {
			Rows[i]->Change_Text("", 0);
		}
	}
}

// 0x81EB90
void GuildListInterface::Clear_Lines()
{
	Lines.clear();
}

// 0x81EC50
void GuildListInterface::Enable_Buttons(bool on)	// NAME 5 thunk confirmed; was Unknown_81EC50
{
	for (int i = 0; i < 2; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(on);
		}
	}
}

// 0x81EC90
void GuildListInterface::Add_Lines(std::vector<std::string> lines)
{
	std::vector<std::string>::iterator it;
	for (it = lines.begin(); it != lines.end(); it++) {
		Lines.push_back(*it);
	}
	Refresh_Rows();
	Setup_List_Slider(Lines.size());
}

// 0x81EEA0
void GuildListInterface::Set_Slots(std::vector<std::string> lines)
{
	Lines.clear();
	std::vector<std::string>::iterator it;
	for (it = lines.begin(); it != lines.end(); it++) {
		Lines.push_back(*it);
	}
	Top = -1;
	Setup_List_Slider(Lines.size());
	Refresh_Rows();
	Enable_Buttons(true);
}

/*
**	Reconstruction notes (GL1, 2026-11-09)
**
**	The object runs 0x81E030-0x81F0FF: the constructor 0x81E030, the deleting destructor 0x81E1B0, the destructor
**	0x81E1E0, the slots +0x54 0x81E3E0, +0x58 0x81E5C0, +0x5C 0x81E770, +0x60 0x81E860, +0x68 0x81E920, +0x7C 0x81E970,
**	the helpers 0x81E9A0-0x81EEA0, then the deleting destructor's adjustor entries 0x81F0E0 / 0x81F0F0 (tables 0xB082F8,
**	0xB082EC). The next object (0x81F100, std::map templates) ends before verbmanager.cpp's __FILE__ 0xBA8268. Its data
**	0xBA8204-0xBA8267 (the models, the tooltips, 'name%02d_TSI36a', 'UI_GUILD_LIST', 'tsi36a', 'fa_tsi36a.ini').
*/
