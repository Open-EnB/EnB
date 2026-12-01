// Earth & Beyond client (reconstruction): app\client\ui_option_slider.cpp, the options' slider pages ('opt04a': the
// graphics, the sound or the interface). No string names the file (no asserts): the name is provisional (NAME 1, D137).
// Notes at the end.
#include <stdio.h>
#include <string.h>
#include "ui_option_slider.h"
#include "ui_chat_panel.h"
#include "client.h"
#include "sclient.h"
#include "gadget.h"
#include "gd_robj.h"
#include "gd_slider.h"
#include "option.h"
#include "fontmanager.h"
#include "local_interface_sort.h"
#include "..\audio\soundlib.h"
#include "..\shared\auth_product.h"
// The check box (unknown_7e7e00.h: 0x68 bytes, table 0xB075E4)
#include "unknown_7e7e00.h"



// The buttons Unknown_54 makes (0xB8369C), each page's ini (0xB836B0) and texts (0xB836BC)
static const char *Unknown_B8369C[4] = { "exit", "ok", "cancel", "resolution" };	// NAME 1: neutral (D10)
static const char *Unknown_B836B0[3] = { "fa_opt04a-graphics.ini", "fa_opt04a-sound.ini", "fa_opt04a-interface.ini" };	// NAME 1: neutral (D10)
static const char *Unknown_B836BC[3][4] = {	// NAME 1: neutral (D10)
	{ NULL, "ok_opt04a", "cancel_opt04a", "resolution_opt04a" },
	{ NULL, "ok_opt04a", "cancel_opt04a", NULL },
	{ NULL, "ok_opt04a", "cancel_opt04a", NULL },
};

// The option each page's check shows (0xB836EC; option.cpp's bools), NULL for none
static const char *Unknown_B836EC[3] = { "Graphics_Default", "Doppler_Enabled", NULL };	// NAME 1: neutral (D10)

// The option each page's sliders show (0xB836F8; option.cpp's floats), NULL for an unused slider
static const char *Unknown_B836F8[3][5] = {	// NAME 1: neutral (D10)
	{ "Graphics_Gamma", "Graphics_Land_Poly", "Graphics_Land_Detail", "Graphics_Space_Poly", "Graphics_Texture_Size" },
	{ "Sound_Music", "Sound_SFX", "Sound_Dialog" },
	{ "Interface_Tooltip_Delay" },
};

// 0x5CEDD0
UIOptionSliderClass::UIOptionSliderClass(SpaceClientClass *client, int page, bool mode) :
	ChatPanelUIBase(client),
	Page(page),
	Mode(mode),
	CheckBox(NULL)
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(Sliders, 0, sizeof(Sliders));
	memset(SavedValues, 0, sizeof(SavedValues));
}

// 0x5CEEC0
UIOptionSliderClass::~UIOptionSliderClass()
{
	if (Active) {
		InterfaceClass::Deactivate();
	}
	for (int i = 0; i < 5; i++) {
		if (Sliders[i]) {
			Sliders[i]->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
		}
	}
}

// 0x5CEFB0
void UIOptionSliderClass::Unknown_54()
{
	if (Load_Interface_Mesh("opt04a", Unknown_B836B0[Page])) {
		int i;
		for (i = 0; i < 4; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B8369C[i], Unknown_B836BC[Page][i]);
			GadgetClass::Set_Tooltip(Buttons[i], "UI_OPTION_SLIDER", Unknown_B8369C[i]);
		}
		for (i = 0; i < 5; i++) {
			Sliders[i] = Add_Slider(i + 6, 0);
			Sliders[i]->Attach(InterfaceMesh, 1, i);
			if (Unknown_B836F8[Page][i]) {
				Sliders[i]->Enable(true);
				Sliders[i]->Unknown_8C(false);
			} else {
				char name[32];
				_snprintf(name, sizeof(name), "track%02d", i);
				RefCountPtr<RenderObjClass> track = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name(name));	// NAME 3 agree qwen+sonnet: neutral (D10)
				track->Set_Hidden(true);
				Sliders[i]->Enable(false);
				Sliders[i]->Unknown_8C(true);
			}
		}
		CheckBox = Add_Check_Button(12, "check00", NULL);
		if (Page) {
			Buttons[3]->Enable(false);
			((RenderObjGadgetClass *)Buttons[3])->Unknown_8C(true);
		}
		Add_Back_Gadget(0, Vector3(0.0f, 0.0f, 0.0f));
	}
}

// 0x5CF230
void UIOptionSliderClass::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort(this);	// NAME 3 agree qwen+sonnet: neutral (D10)
		ChatPanelUIBase::Activate();
		Unknown_5CF6C0();
		Unknown_5CF580();
	}
}

// 0x5CF2C0
void UIOptionSliderClass::Deactivate()
{
	if (Active) {
		InterfaceClass::Deactivate();
	}
}

// 0x5CF2E0
void UIOptionSliderClass::Unknown_60()
{
	if (!Closed) {
		Apply_Sound_Options(false);
	}
}

// 0x5CF310
bool UIOptionSliderClass::Process_Input(int key)
{
	SpaceClientClass *sclient = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();	// NAME 3 agree qwen+sonnet: neutral (D10)
	ChatPanelInterface *chat = sclient->ChatPanel.Peek();	// NAME 1: neutral (D10)
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Apply_Sound_Options(true);
			((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->MainView->Unknown_514480();
			((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->MainView->Update_Settings();
			Deactivate();
			Closed = 1;
			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			if (!Mode) {
				chat->Unknown_565F30(1);
			}
			Unknown_5CF7E0();
			((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->MainView->Unknown_514480();
			((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->MainView->Update_Settings();
			Deactivate();
			Closed = 1;
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			if (!Mode) {
				chat->Unknown_565F30(1);
			}
			Apply_Sound_Options(true);
			((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->MainView->Unknown_514480();
			((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->MainView->Update_Settings();
			Deactivate();
			Closed = 1;
			return(true);
		case 4:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			chat->Unknown_565F30(10);
			Deactivate();
			Closed = 1;
			return(true);
		case 12:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Unknown_5CF580();
			((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->MainView->Unknown_514480();
			((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->MainView->Update_Settings();
			return(true);
	}
	return(false);
}


// 0x5CF580
void UIOptionSliderClass::Unknown_5CF580()
{
	if (Page == 0) {
		for (int i = 0; i < 5; i++) {
			char name[32];
			_snprintf(name, sizeof(name), "text%02d_opt04a", i + 1);
			RefCountPtr<FontSys> text = TheFontManager->Unknown_6D2700(name, InterfaceMesh);	// NAME 3 agree qwen+sonnet: neutral (D10)
			if (CheckBox->Checked) {
				text->Set_Alpha(0.33f);
				Sliders[i]->Enable(false);
			} else {
				text->Set_Alpha(1.0f);
				Sliders[i]->Enable(true);
			}
		}
	}
}

// 0x5CF6C0
void UIOptionSliderClass::Unknown_5CF6C0()
{
	OptionManagerClass *options = OptionManagerClass::Instance;	// NAME 3 agree qwen+sonnet: neutral (D10)
	if (Unknown_B836EC[Page]) {
		BoolOptionStruct *option = options->Find_Bool(Unknown_B836EC[Page]);	// NAME 3 agree qwen+sonnet: neutral (D10)
		if (option) {
			CheckBox->Set_Checked(option->Get_Value());
		}
	} else {
		((RenderObjGadgetClass *)CheckBox)->Unknown_8C(true);
		CheckBox->Enable(false);
	}
	for (int i = 0; i < 5; i++) {
		if (Unknown_B836F8[Page][i]) {
			Sliders[i]->Set_Range(100.0f, 1.0f, true);
			FloatOptionStruct *option = options->Find_Float(Unknown_B836F8[Page][i]);	// NAME 3 agree qwen+sonnet: neutral (D10)
			if (option) {
				Sliders[i]->Set_Value(option->Get_Value(), false);
			}
			SavedValues[i] = option->Get_Value();
		}
	}
}

// 0x5CF7E0
void UIOptionSliderClass::Unknown_5CF7E0()
{
	OptionManagerClass *options = OptionManagerClass::Instance;	// NAME 3 agree qwen+sonnet: neutral (D10)
	if (Unknown_B836EC[Page]) {
		BoolOptionStruct *option = options->Find_Bool(Unknown_B836EC[Page]);	// NAME 3 agree qwen+sonnet: neutral (D10)
		if (option) {
			option->Set_Value(CheckBox->Checked);
		}
	}
	for (int i = 0; i < 5; i++) {
		if (Unknown_B836F8[Page][i]) {
			FloatOptionStruct *option = options->Find_Float(Unknown_B836F8[Page][i]);	// NAME 3 agree qwen+sonnet: neutral (D10)
			if (option) {
				option->Set_Value(Sliders[i]->Get_Value());
			}
		}
	}
}

// 0x5CF880
void UIOptionSliderClass::Apply_Sound_Options(bool restore)
{
	if (Page == 1) {
		OptionManagerClass *options = OptionManagerClass::Instance;	// NAME 3 agree qwen+sonnet: neutral (D10)
		for (int i = 0; i < 5; i++) {
			if (Unknown_B836F8[Page][i]) {
				FloatOptionStruct *option = options->Find_Float(Unknown_B836F8[Page][i]);	// NAME 3 agree qwen+sonnet: neutral (D10)
				if (option) {
					if (restore) {
						option->Set_Value(SavedValues[i]);
					} else {
						option->Set_Value(Sliders[i]->Get_Value());
					}
				}
			}
		}
	}
}


/*
**	Notes.
**	Object 0x5CEDD0-0x5CF95F: the adjustor thunks 0x5CF940 / 0x5CF950 of the second and third tables close it. The
**	ui_option_check.cpp pattern (ChatPanelUIBase, the option tables per page); the client calls the four helpers
**	out of line: Apply_Sound_Options writes through the option's Set_Value and the slider's Get_Value
**	(the accessors' cost keeps it out of Unknown_60 and Process_Input; the plain field copy is inlined there). Unknown_5CF6C0 reads the float option's
**	value into Values even when Find_Float found none (as the client does). Page 1 (sound) previews the sliders every frame
**	(Unknown_60) and puts the kept values back on exit or cancel; MainView's 0x514480 / 0x5146D0 apply the options.
*/
