// Earth & Beyond client (reconstruction): app\client\ui_option_font.cpp, the options' fonts page ('opt04a').
// The client's asserts name the file; the asserts sit on its lines (D25). Notes at the end.
#include <stdio.h>
#include <string.h>
#include "ui_option_font.h"
#include "ui_chat_panel.h"
#include "client.h"
#include "gadget.h"
#include "gd_slider.h"
#include "unknown_7e7e00.h"
#include "fontmanager.h"
#include "fontdatabase.h"
#include "control_keys_manager.h"
#include "..\shared\unknown_signalbase.h"
#include "..\shared\g_assert.h"


// fontDatabase (0xBE67B8) is declared by fontdatabase.h / tsk_game.h under the client's FAIL_IF name


static const float FontScaleMin = 0.5f;		// 0xAF451C: the font scale at the slider's 0 (Process_Input 0x5CD318, Update_Slider 0x5CDA62)  // NAME 2 builder
static const float FontScaleStep = 0.1f;	// 0xAF4520: the scale per slider step (Process_Input 0x5CD312, Update_Slider 0x5CDA6D)  // NAME 2 builder
// The buttons Unknown_54 makes, ids 1-4: their models' names and their texts (0xB832D8 / 0xB832E8)
static const char *Unknown_B832D8[4] = { "exit", "ok", "cancel", "resolution" };	// NAME 1: neutral (D10)
static const char *Unknown_B832E8[4] = { NULL, "ok_opt_font", "cancel_opt_font", "next_opt_font" };	// NAME 1: neutral (D10)

// kernel.h's input event (KernelEventClass), as ui_option_main.cpp's (Unknown_54's Escape_Text)










// 0x5CC350
OptionFontInterface::OptionFontInterface(SpaceClientClass *client, const char **font_names, const char **labels, const std::string &title) :
	ChatPanelUIBase(client),
	SameCheck(NULL),
	Title(title),
	Selected(0),
	OkPressed(false)
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(Sliders, 0, sizeof(Sliders));
	for (int i = 0; font_names[i] ? (*font_names[i] ? (labels[i] ? *labels[i] != 0 : false) : false) : false; i++) {
		const char *name = font_names[i];				// NAME 3 agree qwen+sonnet: neutral (D10)
		{ std::string font(name); FontNames.push_back(font); }		// NAME 3 agree qwen+sonnet: temporary font name
		{ std::string label(labels[i]); FontLabels.push_back(label); }	// NAME 3 agree qwen+sonnet: temporary label
		Settings.push_back(OptionFontSettingStruct(fontDatabase->Get_Font_File_Index(name), fontDatabase->Get_Scale(name), fontDatabase->Get_Spacing(name), fontDatabase->Get_Unknown98(name)));
	}
}

// 0x5CC780
OptionFontInterface::~OptionFontInterface()
{
	for (int i = 0; i < OPTION_FONT_SLIDERS; i++) {
		if (Sliders[i]) {
			Sliders[i]->Attach(RefCountPtr<RenderObjClass>(), false, 0);
			Sliders[i] = NULL;
		}
	}
}


























































// The Escape_Text event is a named local: the client keeps its slot apart from the loops' buffers (frame 0xD4)
// 0x5CC9D0
void OptionFontInterface::One_Time()
{
	if (Load_Interface_Mesh("opt04a", "fc_option_font.ini")) {
		KernelEventClass escape(0x1B);	KeyList.Add(escape, (void *)1);	// NAME 3 agree qwen+sonnet: neutral (D10)
		FAIL_IF(FontNames.empty()) return;

		RefCountPtr<FontSys> title = TheFontManager->Unknown_6D2700("title_opt_font", InterfaceMesh);	// NAME 3 agree qwen+sonnet: neutral (D10)
		if (title) {
			title->Change_Text(Title.c_str(), 0);
		} else {
			G_ASSERT(false);
		}
		for (int i = 0; i < 4; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B832D8[i], Unknown_B832E8[i]);
			GadgetClass::Set_Tooltip(Buttons[i], "UI_OPTION_FONT", Unknown_B832D8[i]);
		}
		SameCheck = Add_Check_Button(12, "check00", NULL);

		const char *name = FontNames[0].c_str();		// NAME 3 agree qwen+sonnet: neutral (D10)
		OptionFontSettingStruct first(fontDatabase->Get_Font_File_Index(name), fontDatabase->Get_Scale(name), fontDatabase->Get_Spacing(name), fontDatabase->Get_Unknown98(name));	// NAME 3 agree qwen+sonnet: neutral (D10)
		bool same = true;								// NAME 3 agree qwen+sonnet: neutral (D10)
		for (int j = 1; j < (int)FontNames.size(); j++) {
			name = FontNames[j].c_str();
			same = false;
			if (first.Index != fontDatabase->Get_Font_File_Index(name)) break;
			if (first.Scale != fontDatabase->Get_Scale(name)) break;
			if (first.Spacing != fontDatabase->Get_Spacing(name)) break;
			if (first.Unknown98 != fontDatabase->Get_Unknown98(name)) break;
			same = true;
		}
		SameCheck->Set_Checked(same);
		if (FontNames.size() <= 1) {
			SameCheck->Enable(false);
			SameCheck->Unknown_8C(true);
			RefCountPtr<FontSys> same_text = TheFontManager->Unknown_6D2700("same_opt_font", InterfaceMesh);	// NAME 3 agree qwen+sonnet: neutral (D10)
			if (same_text) {
				same_text->Set_Hidden(true);
			}
		}
		for (int k = 0; k < OPTION_FONT_SLIDERS; k++) {
			char text_name[128];							// NAME 3 agree qwen+sonnet: neutral (D10)
			sprintf(text_name, "slider_text_opt_font_%02d", k);
			SliderTexts[k] = TheFontManager->Unknown_6D2700(text_name, InterfaceMesh);
			Sliders[k] = Add_Slider(k + 6, false);
			Sliders[k]->Attach(InterfaceMesh, true, k);
			char track_name[32];						// NAME 3 agree qwen+sonnet: neutral (D10)
			_snprintf(track_name, sizeof(track_name), "track%02d", k);
			SliderTracks[k] = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name(track_name)); if (0) { RefCountPtr<RenderObjClass> track = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name(track_name)); track->Set_Hidden(true); }	// NAME 2 builder: track: a stand-in for the compiled-out block (the client's unwind map, FuncInfo of 0x5CC9D0, keeps its object's NULL-action state 4 -> 0; OptionSliderInterface::One_Time hides a track this way)
			Update_Slider(k, true);
		}
		Add_Back_Gadget(1, Vector3(0.0f, 0.0f, 0.0f));
		InterfaceMemberClass::One_Time();
	}
}

// 0x5CCFC0
void OptionFontInterface::Activate()
{
	ChatPanelUIBase::Activate();
}

// 0x5CCFE0
void OptionFontInterface::Deactivate()
{
	InterfaceMemberClass::Deactivate();
	if (OkPressed) {
		fontDatabase->Unknown_6C49C0();
		return;
	}
	for (unsigned int i = 0; i < FontNames.size(); i++) {
		fontDatabase->Set_Font(FontNames[i].c_str(), Settings[i].Index, Settings[i].Scale, Settings[i].Spacing, Settings[i].Unknown98, false);
	}
	InterfaceMemberClass::Get_Signal_Map().emit(this, OptionFontInterfaceEvent());
}

// 0x5CD0C0
bool OptionFontInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
		case 3:
			OkPressed = false;
			Close();

			return(true);
		case 2:
			OkPressed = true;
			Close();

			return(true);
		case 4: {
			fontDatabase->Restore_Font(FontNames[Selected].c_str());
			for (int i = 0; i < OPTION_FONT_SLIDERS; i++) {
				Update_Slider(i, false);
			}
			if (SameCheck->Checked) {
				Apply_To_All();
			}
			InterfaceMemberClass::Get_Signal_Map().emit(this, OptionFontInterfaceEvent());
			return(false); }
		case 12:
			Update_Slider(0, false);
			if (SameCheck->Checked) {
				Apply_To_All();
				InterfaceMemberClass::Get_Signal_Map().emit(this, OptionFontInterfaceEvent());
			}
			return(false);
		case 6: {
			Selected = (int)Sliders[0]->Get_Value();
			if (Selected >= FontNames.size()) {
				Selected = 0;
			}
			for (int j = 0; j < OPTION_FONT_SLIDERS; j++) {
				Update_Slider(j, false);
			}
			return(false); }
		case 7: {
			int index = (int)Sliders[1]->Get_Value();	// NAME 1: neutral (D10)
			if (SameCheck->Checked) {
				for (unsigned int i = 0; i < FontNames.size(); i++) {
					fontDatabase->Set_Font(FontNames[i].c_str(), index, 16777215.0f, 0xFFFFFF, 0xFFFFFF, false);
				}
			} else {
				fontDatabase->Set_Font(FontNames[Selected].c_str(), index, 16777215.0f, 0xFFFFFF, 0xFFFFFF, false);
			}
			Update_Slider(1, false);
			InterfaceMemberClass::Get_Signal_Map().emit(this, OptionFontInterfaceEvent());
			return(false);
		}
		case 8: {
			float scale = Sliders[2]->Get_Value() * FontScaleStep + FontScaleMin;	// NAME 3 agree qwen+sonnet: neutral (D10)
			if (SameCheck->Checked) {
				for (unsigned int i = 0; i < FontNames.size(); i++) {
					fontDatabase->Set_Font(FontNames[i].c_str(), 0xFFFFFF, scale, 0xFFFFFF, 0xFFFFFF, false);
				}
			} else {
				fontDatabase->Set_Font(FontNames[Selected].c_str(), 0xFFFFFF, scale, 0xFFFFFF, 0xFFFFFF, false);
			}
			Update_Slider(2, false);
			InterfaceMemberClass::Get_Signal_Map().emit(this, OptionFontInterfaceEvent());
			return(false);
		}
		case 9: {
			int spacing = (int)Sliders[3]->Get_Value();	// NAME 3 agree qwen+sonnet: neutral (D10)
			if (SameCheck->Checked) {
				for (unsigned int i = 0; i < FontNames.size(); i++) {
					fontDatabase->Set_Font(FontNames[i].c_str(), 0xFFFFFF, 16777215.0f, spacing - 3, 0xFFFFFF, false);
				}
			} else {
				fontDatabase->Set_Font(FontNames[Selected].c_str(), 0xFFFFFF, 16777215.0f, spacing - 3, 0xFFFFFF, false);
			}
			Update_Slider(3, false);
			InterfaceMemberClass::Get_Signal_Map().emit(this, OptionFontInterfaceEvent());
			return(false);
		}
		case 10: {
			int value = (int)Sliders[4]->Get_Value();	// NAME 3 agree qwen+sonnet: neutral (D10)
			if (SameCheck->Checked) {
				for (unsigned int i = 0; i < FontNames.size(); i++) {
					fontDatabase->Set_Font(FontNames[i].c_str(), 0xFFFFFF, 16777215.0f, 0xFFFFFF, value - 12, false);
				}
			} else {
				fontDatabase->Set_Font(FontNames[Selected].c_str(), 0xFFFFFF, 16777215.0f, 0xFFFFFF, value - 12, false);
			}
			Update_Slider(4, false);
			InterfaceMemberClass::Get_Signal_Map().emit(this, OptionFontInterfaceEvent());
			return(false);
		}
	}
	return(false);
}

// 0x5CD720
void OptionFontInterface::Update_Render()
{
}

// 0x5CD740
void OptionFontInterface::Unknown_9C()
{
	for (int i = 0; i < OPTION_FONT_SLIDERS; i++) {
		Sliders[i]->Refresh(true);
	}
	Update_Slider(0, false);
}

























































// 0x5CD780
void OptionFontInterface::Update_Slider(int index, bool init)
{
	FAIL_IF(!::fontDatabase) return;

	GadgetSlider *slider = Sliders[index];
	FAIL_IF(!slider) return;
	RefCountPtr<FontSys> text = SliderTexts[index];
	switch (index) {
		case 0:
			if (init) {
				slider->Set_Range((float)FontLabels.size(), 1.0f, true);
			}
			slider->Set_Value((float)Selected, false);
			if (SameCheck->Checked) {
				if (text) {
					text->Set_Hidden(true);
				}
				slider->Unknown_8C(true);
				SliderTracks[0]->Set_Hidden(true);
			} else {
				if (text) {
					text->Change_Text(FontLabels[Selected].c_str(), 0);
					text->Set_Hidden(false);
				}
				slider->Unknown_8C(false);
				SliderTracks[0]->Set_Hidden(false);
			}
			break;
		case 1: {
			if (init) {
				slider->Set_Range((float)fontDatabase->AllFonts.size(), 1.0f, true);
			}
			int file_index = fontDatabase->Get_Font_File_Index(FontNames[Selected].c_str());
			slider->Set_Value((float)file_index, false);
			if (text) {
				int length = strlen("font_");
				char *file_name = (char *)fontDatabase->Get_Font_File_Name(file_index);
				if (_strnicmp(file_name, "font_", length) == 0) file_name += length;
				char *dot = strchr(file_name, '.');
				if (dot) {
					*dot = '\0';
				}
				text->Set_Text(0, "Select Font (%s)", file_name);
				if (dot) {
					*dot = '.';
				}
			}
			break;
		}
		case 2: {

			if (init) {
				slider->Set_Range(16.0f, 1.0f, true);
			}
			float scale = fontDatabase->Get_Scale(FontNames[Selected].c_str());	// NAME 3 agree qwen+sonnet
			if (text) {
				text->Set_Text(0, "Scale Font (%1.1f)", scale);
			}
			float position = (scale - FontScaleMin) / FontScaleStep;	// NAME 2 builder: the slider position for the font scale
			slider->Set_Value(position, false);
			break;
		}
		case 3: {
			if (init) {
				slider->Set_Range(8.0f, 1.0f, true);
			}
			int spacing = fontDatabase->Get_Spacing(FontNames[Selected].c_str());	// NAME 3 agree qwen+sonnet
			if (text) {
				text->Set_Text(0, "Letter Spacing (%1d)", spacing);
			}
			slider->Set_Value((float)(spacing + 3), false);
			break;
		}
		case 4: {
			if (init) {
				slider->Set_Range(18.0f, 1.0f, true);
			}
			int value = fontDatabase->Get_Unknown98(FontNames[Selected].c_str());	// NAME 3 agree qwen+sonnet
			if (text) {
				text->Set_Text(0, "Line Spacing (%1d)", value);
			}
			slider->Set_Value((float)(value + 12), false);
			break;
		} }
}

// 0x5CDCC0
void OptionFontInterface::Apply_To_All()
{
	const char *name = FontNames[Selected].c_str();		// NAME 3 agree qwen+sonnet: neutral (D10)
	OptionFontSettingStruct shown(fontDatabase->Get_Font_File_Index(name), fontDatabase->Get_Scale(name), fontDatabase->Get_Spacing(name), fontDatabase->Get_Unknown98(name));	// NAME 3 agree qwen+sonnet: neutral (D10)
	for (unsigned int i = 0; i < FontNames.size(); i++) {
		if (i != Selected) {
			fontDatabase->Set_Font(FontNames[i].c_str(), shown.Index, shown.Scale, shown.Spacing, shown.Unknown98, false);
		}
	}
}

/*
**	Notes.
**	Object 0x5CC350-0x5CE23F: the constructor 0x5CC350 opens it, after ui_option_control_keys.cpp's adjustor thunks; the
**	template instances 0x5CDDD0 (a vector's _Tidy) and 0x5CDE10 (vector<OptionFontSettingStruct>::insert) and this page's
**	adjustor thunks 0x5CE220 / 0x5CE230 close it; ui_option_main.cpp's 0x5CE240 follows. The chat panel's 0x56C7E0
**	(request 12, ui_chat_panel.cpp's) makes it and listens for OptionFontInterfaceEvent (0x56C7B0).
*/
