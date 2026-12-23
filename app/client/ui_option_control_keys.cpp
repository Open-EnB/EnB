// Earth & Beyond client (reconstruction): app\client\ui_option_control_keys.cpp, the options' controls page ('tsi31a').
// The client's asserts name the file; the asserts sit on its lines (D25). Notes at the end.
#include <stdio.h>
#include <string.h>
#include "ui_option_control_keys.h"
#include "ui_chat_panel.h"
#include "client.h"
#include "gadget.h"
#include "gd_robj.h"
#include "gd_slider.h"
#include "unknown_66b770.h"
#include "fontmanager.h"
#include "control_keys_manager.h"
#include "..\input\inpkeys.h"
#include "..\audio\soundlib.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"


#include "gd_key_press.h"
#include <utility>











// The buttons Unknown_54 makes, ids 1-11 (0xB82F58)
static const char *Unknown_B82F58[CONTROL_KEYS_ROWS] = { "exit", "BUTTON03", "BUTTON00", "BUTTON01", "BUTTON02", "TOP_BUTTON00", "TOP_BUTTON01", "TOP_BUTTON02", "TOP_BUTTON03", "TOP_BUTTON04", "TOP_BUTTON05" };	// NAME 1: neutral (D10)

// kernel.h's input event (KernelEventClass), as ui_option_main.cpp's (Unknown_54's Escape_Text)










static int Button_Width;								// 0xBE5D1C (Set_Key_Text: the buttons' width, measured once)  // NAME 3 agree qwen+sonnet; was Unknown_BE5D1C: neutral (D10)

// 0x5CA010
OptionControlKeysInterface::OptionControlKeysInterface(SpaceClientClass *client, bool mode) :
	ChatPanelUIBase(client),
	Context(0),
	Slider(NULL),
	TopRow(0),
	KeyPress(NULL),
	EditKey(NULL),
	EditPrimary(false),
	DialogBoxID(NULL),
	Mode(mode)
{
	memset(Primary, 0, sizeof(Primary));
	memset(Secondary, 0, sizeof(Secondary));
	memset(Buttons, 0, sizeof(Buttons));
}

// 0x5CA1B0
OptionControlKeysInterface::~OptionControlKeysInterface()
{
	Slider = NULL;
	KeyPress = NULL;
	for (int lp = 0; lp < CONTROL_KEYS_ROWS; lp++) {
		KeyName[lp] = NULL;
		HardCodedKey[lp] = NULL;
		Primary[lp] = NULL;
		Secondary[lp] = NULL;
	}
}

// 0x5CA330
void OptionControlKeysInterface::One_Time()
{
	if (Load_Interface_Mesh("tsi31a", "tsi31a.ini")) {
		KeyList.Add(KernelEventClass(0x1B), (void *)1);
		std::string text;
		for (int i = 0; i < CONTROL_KEYS_ROWS; i++) {
			int id = i + 1;								// NAME 3 agree qwen+sonnet: neutral (D10)
			if (id == 1) {
				Buttons[i] = Add_Button(id, Unknown_B82F58[i], NULL);
			} else {
				text = Unknown_B82F58[i];
				text += "_tsi31a";
				Buttons[i] = Add_Button(id, Unknown_B82F58[i], text.c_str());
			}
			GadgetClass::Set_Tooltip(Buttons[i], "UI_OPTION_CONTROL_KEYS", Unknown_B82F58[i]);
		}
		for (int lp = 0; lp < CONTROL_KEYS_ROWS; lp++) {
			char name[64];
			char bttn_name[64];
			sprintf(name, "LABEL_TEXT%02d_tsi31a", lp);
			KeyName[lp] = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh.Peek()));
			sprintf(bttn_name, "Prime_Key%02d", lp);
			sprintf(name, "PRIME_KEY%02d_tsi31a", lp);
			Primary[lp] = Add_Button(lp + 15, bttn_name, name);
			((RenderObjButtonClass *)Primary[lp])->Unknown60 |= 5;
			HardCodedKey[lp] = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh.Peek()));
			sprintf(bttn_name, "Alt_Key%02d", lp);
			sprintf(name, "ALT_KEY%02d_tsi31a", lp);
			Secondary[lp] = Add_Button(lp + 26, bttn_name, name);
			((RenderObjButtonClass *)Secondary[lp])->Unknown60 |= 5;
		}
		Slider = Add_Slider(13, false);
		Slider->Attach(InterfaceMesh, false, 0);
		KeyPress = new KeyPressGadget;
		Unknown64.Unknown_6870E0(KeyPress, 14, View, true, false);
		Add_Back_Gadget(0, Vector3(0.0f, 0.0f, 0.0f));
		InterfaceMemberClass::One_Time();
		Set_Context(0);
	}
}











































// 0x5CA910
void OptionControlKeysInterface::Activate()
{
	if (!Active) {
		ControlKeysManager *key_manager = ControlKeysRegistry::Get(Client->As_Space_Client());	// NAME 2 builder: holds ControlKeysRegistry::Get(Client->As_Space_Client())
		FAIL_IF(!key_manager) return;
		ChatPanelUIBase::Activate();
	}
}

// 0x5CA980
void OptionControlKeysInterface::Deactivate()
{
	if (Active) {
		if (DialogBoxUI) {
			DialogBoxUI->Deactivate();
			DialogBoxUI = NULL;
			DialogBoxID = NULL;
		}
		InterfaceMemberClass::Deactivate();
	}
}
// The row first and the button by it, and the font in a local: the client's lea eax for the row and its Create_Peek temp in eax
// 0x5CA9F0
bool OptionControlKeysInterface::Process_Input(int key)
{
	if (DialogBoxUI) return(true);

	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 1: neutral (D10)
	ChatPanelInterface *chat_panel = sclient->ChatPanel.Peek();	// NAME 3 agree qwen+sonnet; was chat: neutral (D10)
	if (key == 14) return(true);

	if (EditKey) {
		KeyPress->Enable(false);
		EditKey = NULL;
		Refresh();
	}











	ControlKeysManager *key_manager = ControlKeysRegistry::Get(Client->As_Space_Client());	// NAME 2 builder: holds ControlKeysRegistry::Get(Client->As_Space_Client())
	FAIL_IF(!key_manager) return(true);
	if (key != 13) {
		SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
	}
	switch (key) {
		case 1:
			key_manager->Restore_User_Keys();
			Close();

			return(true);
		case 2:
			key_manager->Restore_User_Keys();
			Close();

			if (!Mode) {
				chat_panel->Unknown_565F30(1);
			}
			return(true);
		case 3:
			key_manager->Save_User_Keys();
			Close();

			if (!Mode) {
				chat_panel->Unknown_565F30(1);
			}
			return(true);
		case 4:
			key_manager->Set_Default_PSW();
			Set_Context(Context);
			break;
		case 5:
			key_manager->Set_Default_SIM();
			Set_Context(Context);
			break;
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
			Set_Context(Key_To_Context(key));
			break;
		case 13:
			if ((int)Slider->Get_Value() != TopRow) {
				Refresh();
			}
			break;
	}

	GadgetClass *bttn;									// NAME 1: neutral (D10)
	int lp;												// NAME 1: neutral (D10)
	if (key >= 15 && key <= 25) {
		lp = key - 15;
		bttn = Primary[lp];
		EditPrimary = true;
	} else if (key >= 26 && key <= 36) {
		lp = key - 26;
		bttn = Secondary[lp];
		EditPrimary = false;
	} else {
		return(false);
	}
	if (!bttn) return(false);















	std::vector<ControlKeysManager::KeyMappingClass *>::iterator keys_it = CurrentKeys.begin();  // NAME 2 builder
	int count = (int)(Slider->Get_Value() + lp);		// NAME 1: neutral (D10)
	while (count--) {
		FAIL_IF(keys_it == CurrentKeys.end()) break;
		keys_it++;
	}

	if (keys_it != CurrentKeys.end()) {
		EditKey = *keys_it;
		if (EditKey) {
			FontSys *font = ((RenderObjGadgetClass *)bttn)->FontStyle;	KeyPress->Set_Text(Create_Peek(font));	// NAME 1 [font]: what it holds
			KeyPress->Enable(true);
			return(true);
		}
		G_ASSERT(false);
	}
	return(true);
}











// 0x5CB000
void OptionControlKeysInterface::Update_Render()
{
	if (EditKey && !DialogBoxUI && !KeyPress->Is_Enabled()) {
		ControlKeysManager *key_manager = ControlKeysRegistry::Get(Client->As_Space_Client());	// NAME 2 builder: holds ControlKeysRegistry::Get(Client->As_Space_Client())
		FAIL_IF(!key_manager) return;
		KernelEventClass &key_event = KeyPress->Event;		// NAME 3 agree qwen+sonnet; was event: neutral (D10)
		bool allowed = true;							// NAME 3 agree qwen+sonnet: neutral (D10)
		switch (key_event.Key) {
			case 0:
			case 0x2C:
			case 0x5B:
			case 0x5C:
				allowed = false;
				break;
			default:
				if (key_event.Flags == 0x400) {
					const char *name = Get_Keyboard_Key_Name(key_event.Key).c_str();	// NAME 1: neutral (D10)
					if (name != NULL && name[0] != '\0' && name[1] == '\0') {
						if (name[0] >= 'A' && name[0] <= 'Z') allowed = false;
						if (name[0] >= '0' && name[0] <= '9') allowed = false;
					}
				}
				break;
		}
		bool refresh = true;							// NAME 3 agree qwen+sonnet: neutral (D10)
		if (allowed) {
			int set = EditPrimary ? 0 : 1;				// NAME 2 builder: control_keys_manager.cpp's 'set'
			if (key_event.Key == 0x1B && (key_event.Flags & 0x700) == 0) {
				KernelEventClass combo = *(ControlKeyValueStruct *)&EditKey->Keys[set];	// NAME 1: neutral (D10)
				if (combo.Key != 0) {
					std::string key_name;				// NAME 3 agree qwen+sonnet: neutral (D10)
					Unknown_42B7E0(*(KernelEventClass *)&combo, key_name);
					std::string text("Do you wish to clear ");	// NAME 1: neutral (D10)

					text += key_name;
					text += " from ";
					text += EditKey->Get_Text();
					text += "?";
					Show_Dialog_Box("YES_NO", text.c_str());
					KeyPress->Clear_Event();
				} else {
					EditKey = NULL;
					allowed = false;
				}
			} else {
				ControlKeyValueStruct key_value(*(ControlKeyValueStruct *)&key_event);	// NAME 3 agree qwen+sonnet; was value: neutral (D10)
				ControlKeysManager::KeyMappingClass *tied = key_manager->Set_Key(EditKey, set, *(ControlKeyStruct *)&key_value, false);	// NAME 1: neutral (D10)
				if (tied != NULL) {
					std::string text;					// NAME 1: neutral (D10)
					Unknown_42B7E0(KeyPress->Event, text);
					text += " is already tied to:\n";
					text += tied->Get_Text() + "\nDo you want to change it to:\n" + EditKey->Get_Text() + "?";
					if (Show_Dialog_Box("YES_NO", text.c_str())) refresh = false;
				} else {
					EditKey = NULL;
				}
			}
		}
		if (!allowed) {
			std::string text;							// NAME 1: neutral (D10)
			if (key_event.Key != 0) {
				Unknown_42B7E0(KeyPress->Event, text);
				text += "\nis not allowed as a hot key!\n";
			} else {
				text = "Ctrl, Alt, and Shift cannot be used alone.  They can be used as modifiers to other keys.";
			}
			Show_Dialog_Box("OK", text.c_str());
			EditKey = NULL;
		}
		if (refresh) {
			Refresh();
		}
	}



































	if (DialogBoxUI) {
		FAIL_IF(!DialogBoxID) return;
		DialogBoxUI->Update_Browser();
		int button = DialogBoxUI->Unknown_5890B0(DialogBoxID);	// NAME 1: tsk_login.h's
		if (button) {
			if (button == 1 && EditKey) {
				ControlKeysManager *key_manager = ControlKeysRegistry::Get(Client->As_Space_Client());	// NAME 2 builder: holds ControlKeysRegistry::Get(Client->As_Space_Client())








				FAIL_IF(!key_manager) return;
				ControlKeyValueStruct key_value(*(ControlKeyValueStruct *)&KeyPress->Event);	// NAME 3 agree qwen+sonnet; was value: neutral (D10)
				key_manager->Set_Key(EditKey, !EditPrimary, *(ControlKeyStruct *)&key_value, true);
			}
			DialogBoxUI->Deactivate();
			DialogBoxUI = NULL;
			DialogBoxID = NULL;
			EditKey = NULL;
			Refresh();
		}
	}
}










// 0x5CB8F0
void OptionControlKeysInterface::Set_Context(int context)
{
	ControlKeysManager *key_manager = ControlKeysRegistry::Get(Client->As_Space_Client());	// NAME 2 builder: holds ControlKeysRegistry::Get(Client->As_Space_Client())
	FAIL_IF(!key_manager) return;
	Context = context;
	key_manager->Find_Mappings(&CurrentKeys, context);
	Slider->Set_Range((float)CurrentKeys.size(), 11.0f, false);
	Slider->Set_Value(0.0f, false);
	Refresh();
}



























// 0x5CB9D0
void OptionControlKeysInterface::Refresh()
{
	std::vector<ControlKeysManager::KeyMappingClass *>::iterator keys_it = CurrentKeys.begin();  // NAME 2 builder
	TopRow = (int)Slider->Get_Value();
	if (TopRow > 0) {
		keys_it += TopRow;
	}
	for (int lp = 0; lp < CONTROL_KEYS_ROWS; lp++) {
		FAIL_IF(!KeyName[lp]) continue;
		FAIL_IF(!Primary[lp]) continue;
		FAIL_IF(!Secondary[lp]) continue;
		FAIL_IF(!HardCodedKey[lp]) continue;
		if (keys_it == CurrentKeys.end()) {
			Primary[lp]->Enable(false);
			Secondary[lp]->Enable(false);
			HardCodedKey[lp]->Set_Hidden(true);
			KeyName[lp]->Change_Text("", 0);
			continue;
		}
		const std::string &hard_coded = (*keys_it)->Get_Unknown20();	// NAME 3 agree qwen+sonnet: neutral (D10)
		if (hard_coded.length() == 0) {
			Primary[lp]->Enable(true);
			Secondary[lp]->Enable(true);
			std::string key_text;						// NAME 1: neutral (D10)
			Set_Key_Text(Primary[lp], (*keys_it)->Get_Key_Text(0, key_text));
			Set_Key_Text(Secondary[lp], (*keys_it)->Get_Key_Text(1, key_text));
		} else {
			Primary[lp]->Enable(false);
			Secondary[lp]->Enable(false);
			HardCodedKey[lp]->Change_Text(hard_coded.c_str(), 0);
			HardCodedKey[lp]->Set_Hidden(false);
			HardCodedKey[lp]->Set_Has_Focus(false);
		}
		KeyName[lp]->Change_Text((*keys_it)->Get_Text().c_str(), 0);
		keys_it++;
	}
}











// 0x5CBCC0
int OptionControlKeysInterface::Key_To_Context(int key)  // NAME 2 builder
{
	switch (key) {
		case 6: return(0);
		case 7: return(3);
		case 8: return(4);
		case 9: return(1);
		case 10: return(5);
		case 11: return(2);
		default:
			G_ASSERT(false);
			return(-1);
	}
}
// 0x5CBD50
int OptionControlKeysInterface::Context_To_Key(int context)  // NAME 2 builder
{
	switch (context) {
		case 0: return(6);
		case 3: return(7);
		case 4: return(8);
		case 1: return(9);
		case 5: return(10);
		case 2: return(11);
		default:
			G_ASSERT(false);
	}
	return(6);
}

// 0x5CBDE0
bool OptionControlKeysInterface::Show_Dialog_Box(const char *dialog_name, const char *text)  // NAME 2 builder
{
	FAIL_IF(!dialog_name) return(false);

	SpaceClientClass *sclient = Client ? Client->As_Space_Client() : NULL;	// NAME 2 builder: holds Client ? Client->As_Space_Client() : NULL
	FAIL_IF(!sclient) return(false);
	FAIL_IF(!sclient->CurrentView) return(false);

	UIViewClass *uiview = sclient->CurrentView->Unknown_1C();
	FAIL_IF(!uiview) return(false);

	DialogBoxUI = Create_Peek(uiview->Get_Unknown34());
	FAIL_IF(!DialogBoxUI) return(false);
	DialogBoxID = dialog_name;
	DialogBoxUI->Unknown_588A70(dialog_name, false, text, 320, false, false);
	return(true);
}


// 0x5CC030
void OptionControlKeysInterface::Set_Key_Text(GadgetClass *bttn, const std::string &text)  // NAME 2 builder
{
	FAIL_IF(!bttn) return;

	FontSys *font = ((RenderObjGadgetClass *)bttn)->FontStyle;	// NAME 2 builder [font 2]: the button's text
	FAIL_IF(!font) return;




	if (Button_Width < 1.0f) {
		Button_Width = 320;
		StringInfo *sinfo = &font->Info;
		if (!sinfo) {
			G_ASSERT(sinfo);
		} else {
			RenderObjClass *sub_object = InterfaceMesh->Get_Sub_Object_By_Name(sinfo->Attach);
			if (!sub_object) {
				G_ASSERT(sub_object);
			} else {
				const AABoxClass box = sub_object->Get_Bounding_Box();	// NAME 2 builder: the sub-object bounds at 0x5CC11A
				Button_Width = (int)(box.Extent.X * 2.0f);
			}
		}
	}

	std::string str(text);
	// NAME 2 builder [style]: the font style and its Font32Bit at +0x24C (0x5CC158)
	const std::pair<FontSys *, const Font32Bit *> style = std::make_pair(font, font->Font.Peek());
	const Font32Bit *f32 = style.second;	// NAME 5 assert: f32 at line 634
	G_ASSERT(f32);
	style.first->Change_Text(str.c_str(), 0);
}

/*
**	Notes.
**	Object 0x5CA010-0x5CC34F: the constructor 0x5CA010 opens it, after ui_option_check.cpp's adjustor thunks; the
**	template instances 0x5CC250 (the vector's _Tidy), 0x5CC290 / 0x5CC2C0 (RefCountPtr<DialogBoxInterface>'s Create_Peek
**	and destructor) and this page's adjustor thunks 0x5CC330 / 0x5CC340 close it; ui_option_font.cpp's 0x5CC350 follows.
**	The chat panel's request 8 makes it (the options' main page's 'Control' button). Set_Context is inlined into
**	Unknown_54 and Unknown_68, Key_To_Context into Unknown_68; Context_To_Key has no caller.
*/
