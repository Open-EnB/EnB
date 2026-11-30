// Earth & Beyond client (reconstruction): app\Client\ui_login.cpp. Notes at the end of the file.
#include <stdio.h>
#include <time.h>
#include <string.h>
#include "sclient.h"
#include "tasks\tsk_login.h"
#include "rendobj.h"
#include "layer.h"
#include "camera.h"
#include "WWAudio.h"
#include <map>
#include <string>
#include "..\..\wwlib\ref_ptr.h"
#include "refcount.h"
#include "..\audio\soundlib.h"
#include "..\shared\g_assert.h"
// (no permstr.h: 0x5AF980 follows this object's <string> initialiser 0x5AF900, so it opens ui_manu.cpp's)
#include "tutorial_manager.h"

// gadget.cpp's gadget: gadget.h
#include "gadget.h"






















// fontmanager.h's FontManagerClass at 0xBE67C4 and its text style; fontdatabase.h's FontStringFilesClass at 0xBE67BC
// fontmanager.h (with fontdatabase.h; its 0xBE67B8 is tsk_game.h's since P-H12-3)

#include "fontmanager.h"

extern FontManagerClass *TheFontManager;			// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: 0xBE67C4

















// textgadg.cpp's text gadgets (the name and password boxes)
#include "textgadg.h"


















extern const int TEXT_GADGET_FLAGS;						// NAME 3 agree qwen+sonnet; was Unknown_B08CC4: neutral (D10): what the text gadgets get

#include "gd_uimesh.h"







void Unknown_496AE0(RenderObjClass *robj, bool make_geometry_unique);	// 0x496AE0 (ro_funcs.cpp, cdecl)  // NAME 3 agree qwen+sonnet [robj, make_geometry_unique 1 neutral]: as eff_o.cpp's
RefCountPtr<RenderObjClass> Unknown_497300(RenderObjClass *robj);	// 0x497300 (cdecl)  // NAME 3 agree qwen+sonnet [robj]: as ui_avatr.cpp's

// The asset manager (*0xBFAEE0)
#include "assetmgr.h"	// WW3DAssetManager: 0xBFAEE0 is WW3DAssetManager::TheInstance (its constructor 0x91C2C0 stores it)







// intrface.cpp's scope object (constructor 0x541980 over an interface, destructor 0x6E18B0)
#include "local_interface_sort.h"







// The control keys event (0x10 bytes) and InterfaceClass +0x4C, as ui_manu.cpp declares them
#include "control_key_list.h"	// ControlKeyListClass: InterfaceClass +0x4C (Add 0x721E60, Remove 0x721EF0), keyed by kernel.h's KernelEventClass










// The character view: charview.h's CharacterViewClass (its +0x198 the narrator, avatar.cpp's model)
#include "charview.h"
typedef CharacterViewClass LoginViewClass;	// NAME 3 agree qwen+sonnet: neutral (D10)


























































// The gadget events' callbacks (vtable 0xAEDB58) and what 0x65ECE0 returns, as ui_avatr.cpp declares them
// (SignalBaseClass::MemberCallback: unknown_signalbase.h)
#include "unknown_signalbase.h"
typedef SignalBaseClass::CallbackClass LoginCallbackBaseClass;	// NAME 1 [LoginCallbackBaseClass]: neutral (D10)



// (the signal map: unknown_signalbase.h's SignalMap, its Add / Remove)





// (0x65ECE0: gadget.h's GadgetClass::Get_Signal_Map; FlashingGadgetEvent: gadget.h)






class EnvMapManagerClass { public: void Unknown_760770(int base_asset, bool a); };	// NAME 3 agree qwen+sonnet [EnvMapManagerClass, Unknown_760770 2 d24]; was EnvironmentMapManagerClass: by convention (D24) from the client's env_map_manager.cpp
bool Unknown_5FAE70();									// NAME 1 [Unknown_5FAE70]: ui_registration.cpp











// The login screen (0xDC bytes, table 0xAF2BF0; charview.cpp's 0x679160 makes it for step 1)
class LoginInterface : public InterfaceClass	// NAME 5: the client's RTTI (0xB817A8: SignalBaseClass::MemberCallback<GadgetClass,LoginInterface,...>)
{
public:
	LoginInterface(UIViewClass *view, LayerClass *layer);	// 0x5ACB80 (charview.cpp's 0x679160: the view and its +0x74)  // NAME 1 [view, layer]: what 0x679160 passes
	virtual ~LoginInterface();							// 0x5AD380 (slot 0x5AD350)
	virtual void Unknown_60();							// 0x5AD540 (every frame)
	virtual bool Process_Input(int key);					// 0x5AD610 (the buttons)  // NAME 2 d24: override of the NAME 5 virtual
	void Unknown_5ADA50();								// 0x5ADA50 (slot +0x60's first call)
	void Unknown_5AEA60();								// 0x5AEA60 (once the task's +0x1D is set: the account expiry)
	bool Unknown_5AE120();								// 0x5AE120: no character in any of the five slots
	void Enable_Buttons();								// 0x5AE160: the buttons on	// NAME 5 thunk probable; was Unknown_5AE160
	void Disable_Buttons();								// 0x5AE240: the buttons off	// NAME 5 thunk probable; was Unknown_5AE240
	void Unknown_5AE320();								// 0x5AE320 (FAIL_IF '!textptr')
	void Unknown_5AE390();								// 0x5AE390: the focus to the next text gadget
	void Unknown_5AE450();								// 0x5AE450: the name and password handed to the task
	void Unknown_5AE590();								// 0x5AE590: the account menu shown (G_ASSERT 'AccountMenu')
	void Unknown_5AE7F0();								// 0x5AE7F0: the account menu hidden (G_ASSERT 'AccountMenu')
	void Unknown_5AE8E0(bool on);						// 0x5AE8E0: the account menu's buttons  // NAME 3 agree qwen+sonnet [on]: neutral
	void Unknown_5AE9D0(FlashingGadgetEvent *event, GadgetClass *sender);	// 0x5AE9D0 (FAIL_IFs '!event', '!gadget': the event's gadget)  // NAME 3 agree qwen+sonnet [event, sender 1 neutral]: the FAIL_IF's / the callback's type

	GadgetClass *AccountButtons[4];						// +0x84 (the account menu's 'BUTTON01' ..)  // NAME 3 agree qwen+sonnet: neutral (D10)
	RefCountPtr<RenderObjClass> AccountMenu;			// +0x94 ('FE13A')  // NAME 2 builder: the G_ASSERT's
	LoginViewClass *Get_Character_View() { return(CharacterView); }	// NAME 3 agree qwen+sonnet: neutral (D10)
	LoginViewClass *CharacterView;						// +0x98 (the view's slot +0x28)  // NAME 3 agree qwen+sonnet: tsk_login.h's
	LoginTaskClass *Get_Task() { return(Task); }		// NAME 3 agree qwen+sonnet: neutral (D10)
	LoginTaskClass *Task;								// +0x9C (the character view's +0x14's slot +0x08)  // NAME 3 agree qwen+sonnet: neutral (D10)
	int AccountMenuStep;										// +0x0A0 (the account menu's step: 11, 12)	// NAME 3 agree qwen+sonnet; was Unknown0A0
	UnknownTextGadgetClass *NameGadget;						// +0xA4 ('Name_fe01a')  // NAME 3 agree qwen+sonnet: its model's name
	UnknownTextGadgetClass *PasswordGadget;					// +0xA8 ('Password_fe01a')  // NAME 3 agree qwen+sonnet: its model's name
	bool Unknown0AC;									// +0xAC
	int Unknown0B0;										// +0xB0 (the rejections: 'RejectedOnce', 'RejectedTwice')
	GadgetClass *Buttons[5];							// +0xB4 ('BUTTON_NAME' ..)  // NAME 3 agree qwen+sonnet: neutral (D10)
	bool Unknown0C8;									// +0xC8
	bool Unknown0C9;									// +0xC9
	bool Unknown0CA;									// +0xCA
	bool Unknown0CB;									// +0xCB
	bool Unknown0CC;									// +0xCC
	bool Unknown0CD;									// +0xCD
	bool NarratorSpeaking;									// +0xCE	// NAME 3 agree qwen+sonnet; was Unknown0CE
	int Focus;											// +0xD0 (0 the name, 1 the password, -1 none)  // NAME 3 agree qwen+sonnet: what it holds
	LayerClass *Layer;									// +0xD4  // NAME 3 agree qwen+sonnet: what it holds
	bool Unknown0D8;									// +0xD8
	bool Unknown0D9;									// +0xD9
	bool AccountExpiryShown;									// +0xDA	// NAME 3 agree qwen+sonnet; was Unknown0DA
};

// The window's FlashingGadgetEvent callback: SignalBaseClass::MemberCallback (vtable 0xAF2BBC over 0xAEDB58; its
// members out of line after the settings map's: the destructor 0x5AF7F0, 0x5AF810, 0x5AF830, 0x5AF850, 0x5AF8D0 and
// the deleting destructor 0x5AF930)
typedef SignalBaseClass::MemberCallback<GadgetClass, LoginInterface, void (LoginInterface::*)(FlashingGadgetEvent *, GadgetClass *), FlashingGadgetEvent> LoginCallbackClass;	// NAME 1 [LoginCallbackClass]: neutral (D10)







static const char *Unknown_B810DC[] = { "BUTTON_NAME", "BUTTON_PASSWORD", "BUTTON_NEW", "BUTTON_REGISTRA", "EXIT" };	// NAME 1: neutral (D10)
static const char *Unknown_B810F4[] = { "Name_fe01a", "Password_fe01a", "New_fe01a", "Register_fe01a", "Quit_fe01a" };	// NAME 1: neutral (D10)
static const char *AccountButtonNames[] = { "BUTTON01", "BUTTON02", "BUTTON03", "BUTTON04" };	// NAME 3 agree qwen+sonnet; was Unknown_B8110C: neutral (D10)
static const char *Unknown_B8111C[] = { "BUTTON01_FE13A", "BUTTON02_FE13A", "BUTTON03_FE13A", "BUTTON04_FE13A" };	// NAME 1: neutral (D10)


// NOT EXACT: scheduling (the client clears the buttons in the member stores' run, ours before it, and loads
// the model's address before the font manager for Add) (0x5ACB80)
LoginInterface::LoginInterface(UIViewClass *view, LayerClass *layer) :
	InterfaceClass(view, (int)layer->Peek_Scene()),
	CharacterView(NULL),
	Task(NULL),
	AccountMenuStep(0),
	NameGadget(NULL),
	PasswordGadget(NULL),
	Unknown0AC(false),
	Unknown0B0(0),
	Unknown0C8(false),
	Unknown0C9(false),
	Unknown0CA(false),
	Unknown0CB(false),
	Unknown0CC(false),
	Unknown0CD(false),
	NarratorSpeaking(false),
	Focus(-1),
	Layer(layer),
	Unknown0D8(false),
	Unknown0D9(false),
	AccountExpiryShown(false)
{
	for (int i = 0; i < 5; i++) {
		Buttons[i] = NULL;
	}
	for (int j = 0; j < 4; j++) {
		AccountButtons[j] = NULL;
	}
	SettingsStoreClass *settings = Unknown_7CA2D0(); settings->Settings.clear();	// NAME 3 agree qwen+sonnet; was store: neutral (D10)
	CharacterView = (LoginViewClass *)View->Unknown_28();
	Task = (LoginTaskClass *)Get_Character_View()->Unknown14->Unknown_08();
	Get_Task()->Close_Global_Connection();
	Get_Task()->Unknown_64();
	InterfaceSortScopeClass scope(this);
	Get_Character_View()->Unknown_67A250();
	Get_Character_View()->Unknown_67AB20(0, "FE01A");
	RefCountPtr<RenderObjClass> model = Unknown_497300(CharacterView->Peek_Model());
	Get_Character_View()->Unknown068->Set_Clip_Planes(1.0f, 1000.0f);
	Get_Character_View()->Unknown_67AB20(3, "comp00a");
	CharacterView->Unknown_67C440(0, 1);
	CharacterView->Unknown_67AB20(4, "FE_NAR_AGG");
	CharacterView->Create_Narrator();
	CharacterView->Unknown_67B4F0(0);
	Unknown_BE67BC->Load("fa_fe01a.ini");
	TheFontManager->Add(model);
	for (int n = 0; n < 5; n++) {
		RefCountPtr<RenderObjClass> robj = Create_Get(model->Get_Sub_Object_By_Name(Unknown_B810DC[n]));	// NAME 3 agree qwen+sonnet
		Unknown_496AE0(robj.Peek(), 0);
		Buttons[n] = new ButtonGadgetClass(robj.Peek(), *layer, 0x55, 3);
		Unknown64.Unknown_6870E0(Buttons[n], n + 1, View, 1, 1);
	}
	NameGadget = new UnknownTextGadgetClass(this, 0x14, "Name_fe01a", model.Peek(), TEXT_GADGET_FLAGS, 0);
	NameGadget->Set_Text(Get_Task()->Username, 0);
	NameGadget->Unknown_28(Layer);
	Unknown64.Unknown_6870E0(NameGadget, 7, View, 1, 1);
	PasswordGadget = new UnknownTextGadgetClass(this, 0x14, "Password_fe01a", model.Peek(), TEXT_GADGET_FLAGS, 0);
	PasswordGadget->Unknown5C = true;
	PasswordGadget->Set_Text("", 0);
	PasswordGadget->Unknown_28(Layer);
	Unknown64.Unknown_6870E0(PasswordGadget, 8, View, 1, 1);
	((ControlKeyListClass *)Unknown4C)->Add(KernelEventClass(0x1B), (void *)5);
	((ControlKeyListClass *)Unknown4C)->Add(KernelEventClass(0x0D), (void *)3);
	((ControlKeyListClass *)Unknown4C)->Add(KernelEventClass(0x09), (void *)9);
	RefCountPtr<FontSys> banner = TheFontManager->Unknown_6D2700("Banner_fe01a", model);
	RefCountPtr<FontSys> demo = TheFontManager->Unknown_6D2700("DemoBanner_fe01a", model);
	if (Unknown_5FADE0()) {
		if (banner) banner->Set_Hidden(true);
		if (demo) demo->Set_Hidden(false);
	} else {
		if (banner) banner->Set_Hidden(false);
		if (demo) demo->Set_Hidden(true);
	}
	if (CharacterView->Unknown_67AD30(0, "FE01A.FE01A-1")) {
		CharacterView->Unknown_67AE20(0);
	}
	Unknown0CA = true;
	Disable_Buttons();
	CharacterView->EnvironmentMapManager->Unknown_760770(100000, true);
	void (LoginInterface::*function)(FlashingGadgetEvent *, GadgetClass *) = &LoginInterface::Unknown_5AE9D0;
	SignalMap *notifier = &GadgetClass::Get_Signal_Map();
	notifier->Add(0, new LoginCallbackClass(this, function));
	if (WWAudioClass::Get_Instance()) {
		WWAudioClass::Get_Instance()->Unknown_Resume_All();
	}
}


// 0x5AD380
LoginInterface::~LoginInterface()
{
	if (CharacterView->NarratorRObj) {
		CharacterView->NarratorRObj->Unknown_784E00();
	}
	Deactivate();
	for (int i = 0; i < 5; i++) {
		if (Buttons[i]) {
			GadgetClass::Destroy(Buttons[i]);
			Buttons[i] = NULL;
		}
	}
	GadgetClass::Destroy(NameGadget);
	GadgetClass::Destroy(PasswordGadget);
	NameGadget = NULL;
	PasswordGadget = NULL;
	TheFontManager->Remove(CharacterView->Peek_Model());
	Unknown_BE67BC->Unload("fa_fe01a.ini");
	CharacterView->Unknown_67A9B0(0);
	void (LoginInterface::*function)(FlashingGadgetEvent *, GadgetClass *) = &LoginInterface::Unknown_5AE9D0;
	SignalMap *notifier = &GadgetClass::Get_Signal_Map();
	LoginCallbackClass callback(this, function);
	notifier->Remove(0, callback);
}


// 0x5AD540
void LoginInterface::Unknown_60()
{
	bool tab = false;
	Unknown_5ADA50();
	if (NameGadget) {
		NameGadget->Update();
		if (NameGadget->EnterPressed) {
			NameGadget->EnterPressed = false;
			Unknown_5AE390();
		}
	}
	if (PasswordGadget) {
		PasswordGadget->Update();
		if (PasswordGadget->EnterPressed) {
			PasswordGadget->EnterPressed = false;
			Focus = -1;
			tab = true;
		}
	}
	if (PasswordGadget->EscapePressed) {
		PasswordGadget->EscapePressed = false;
		Unknown0AC = false;
	} else if (tab || AccountMenu) {
		Unknown0AC = false;
	} else if (Unknown0AC && !PasswordGadget->Active) {
		Unknown_5AE450();
	}
}


// 0x5AD610
bool LoginInterface::Process_Input(int key)
{
	if (Unknown0C8) return(false);
	if (Unknown0C9) return(false);
	if (Unknown0CA) return(false);
	if (Unknown0CB) return(false);
	if (Unknown0CC) return(false);
	if (Unknown0CD) return(false);
	if (!AccountMenu) {
		switch (key) {
			case 1:
				Focus = 0;
				PasswordGadget->Unknown_74(false);
				NameGadget->Unknown_74(true);
				NameGadget->Set_Text(NULL, 0);
				Unknown0AC = false;
				break;
			case 2:
				Focus = 1;
				NameGadget->Unknown_74(false);
				PasswordGadget->Unknown_74(true);
				PasswordGadget->Set_Text(NULL, 0);
				Unknown0AC = true;
				break;
			case 3:
				Unknown_5AE450();
				break;
			case 5:
				Disable_Buttons();
				CharacterView->Unknown_67B270();
				break;
			case 4:
				NameGadget->Unknown_74(false);
				PasswordGadget->Unknown_74(false);
				Disable_Buttons();
				Unknown_5AE590();
				break;
			case 9:
				Unknown_5AE390();
				break;
			default:
				return(false);
		}
		SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
		return(true);
	}
	SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
	switch (key) {
		case 4:
		case 5:
			Unknown_5AE7F0();
			Enable_Buttons();
			return(false);
		case 1:
			Unknown0D8 = true;
			CharacterView->Unknown34->Unknown_588A70("YES_NO", 0, "This will exit Earth & Beyond and take you to the EA.COM Account Management Website.\nDo you wish to proceed?", 320, 0, 0);
			return(false);
		case 2:
			if (Unknown_5FAE70()) {
				CharacterView->NarratorRObj->Unknown_784E00();
				Unknown_5AE7F0();
				AccountMenuStep = 12;
				CharacterView->Unknown_67A8D0(1);
				NarratorSpeaking = true;
				if (CharacterView->Unknown_67AD30(0, "FE01A.FE01A-2")) {
					CharacterView->Unknown_67AE20(0);
				} else {
					CharacterView->Unknown_67AE60(0);
				}
				Unknown_5AE320();
				Unknown0CB = true;
			} else {
				CharacterView->Unknown34->Unknown_588A70("OK", 0, "Sorry, This feature is not implemented yet.", 320, 0, 0);
			}
			break;
		case 3:
			if (Unknown_5FAE70()) {
				CharacterView->NarratorRObj->Unknown_784E00();
				Unknown_5AE7F0();
				AccountMenuStep = 11;
				CharacterView->Unknown_67A8D0(1);
				NarratorSpeaking = true;
				if (CharacterView->Unknown_67AD30(0, "FE01A.FE01A-2")) {
					CharacterView->Unknown_67AE20(0);
				} else {
					CharacterView->Unknown_67AE60(0);
				}
				Unknown_5AE320();
				Unknown0CB = true;
			} else {
				CharacterView->Unknown34->Unknown_588A70("OK", 0, "Sorry, This feature is not implemented yet.", 320, 0, 0);
			}
			break;
	}
	return(false);
}


// 0x5ADA50
void LoginInterface::Unknown_5ADA50()
{
	if (CharacterView->Get_Unknown198()->Is_Unknown220() && Unknown0CA && CharacterView->Unknown_67AEA0(0)) {
		Unknown0CA = false;
		Unknown0C9 = false;
		Enable_Buttons();
		std::string speech;
		if (CharacterView->Get_Previous_Mode() == 9) {
			speech = "WelcomeReg";
		} else {
			speech = "Welcome";
		}
		if (!TutorialManagerClass::TheTutorialManager->Is_Completed(speech.c_str())) {
			CharacterView->Get_Unknown198()->Unknown_784C90(speech.c_str(), 0);
			TutorialManagerClass::TheTutorialManager->Set_Completed("Welcome");
			TutorialManagerClass::TheTutorialManager->Set_Completed("WelcomeReg");
		} else {
			char name[64];
			_snprintf(name, 64, "ReturningUser%d", time(NULL) % 3);
			if (!TutorialManagerClass::TheTutorialManager->Is_Completed(name)) {
				CharacterView->Get_Unknown198()->Unknown_784C90(name, 1);
				TutorialManagerClass::TheTutorialManager->Set_Completed("ReturningUser0");
				TutorialManagerClass::TheTutorialManager->Set_Completed("ReturningUser1");
			}
			Focus = 1;
			PasswordGadget->Unknown_74(true);
			PasswordGadget->Set_Text(NULL, 0);
			Unknown0AC = true;
		}
	}
	if (NarratorSpeaking) {
		if (CharacterView->Get_Unknown198()->Unknown_7863E0()) {
			NarratorSpeaking = false;
		}
	}
	if (!NarratorSpeaking && Unknown0CB && CharacterView->Unknown_67AEA0(0)) {
		CharacterView->Get_Unknown198()->Unknown_784E00();
		if (AccountMenuStep == 10) {
			Get_Task()->Set_Step(3, false);
		} else if (AccountMenuStep == 11) {
			Get_Task()->Set_Step(10, false);
		} else if (AccountMenuStep == 12) {
			Get_Task()->Set_Step(11, false);
		} else {
			CharacterView->Unknown1CC[3] = true;
			CharacterView->Unknown1CC[4] = true;
			Get_Task()->Go_Next_Step();
			CharacterView->Stop_Speech();
		}
		CharacterView->Unknown_67ACE0(4);
		CharacterView->Remove_Narrator();
	}
	if (Get_Task()->Unknown001D) {
		if (!AccountExpiryShown) {
			AccountExpiryShown = true;
			Unknown_5AEA60();
		}
		if (!CharacterView->Get_Message_Box()->Active) {
			Get_Task()->Unknown001D = false;
			Unknown_7CA2D0()->Set_String("lkey", Get_Task()->Ticket_Info.Login_Key.c_str());
			if (Unknown_5AE120()) {
				AccountMenuStep = 10;
			} else {
				AccountMenuStep = 13;
			}
			CharacterView->Unknown_67A8D0(1);
			NarratorSpeaking = true;
			if (CharacterView->Unknown_67AD30(0, "FE01A.FE01A-2")) {
				CharacterView->Unknown_67AE20(0);
			} else {
				CharacterView->Unknown_67AE60(0);
			}
			Unknown_5AE320();
			Unknown0CB = true;
		}
	}
	if (CharacterView->Unknown_67B2B0()) {
		Enable_Buttons();
	}
	if (CharacterView->Get_Message_Box()->Active && !AccountExpiryShown) {
		if (!Unknown0C9) {
			Unknown0C9 = true;
			Disable_Buttons();
		}
		Unknown0D9 = false;
	} else if (Unknown0C9 && !Unknown0D9 && !Unknown0CA) {
		Unknown0C9 = false;
		Enable_Buttons();
	}
	if (Unknown0D8) {
		int button = CharacterView->Get_Message_Box()->Unknown_5890B0("YES_NO");
		if (button) {
			if (button == 1) {
				CharacterView->Get_Message_Box()->Deactivate();
				Unknown_7CA2D0()->Unknown_7CB2E0("https://jump-subs.ea.com/SubscribeEntry.jsp?prodID=REG-EB&iPath=3&CancelURL=http%3A%2F%2Fwww.earthandbeyond.ea.com%2F", 1);
				Unknown0D8 = false;
				Get_Task()->Quit();
				return;
			}
			CharacterView->Get_Message_Box()->Deactivate();
			Unknown0D8 = false;
		}
	}
}


// 0x5AE120
bool LoginInterface::Unknown_5AE120()
{
	int empty = 0;
	for (int i = 0; i < 5; i++) {
		if (Task->Characters[i].ID == 0) {
			empty++;
		}
	}
	bool result = (empty == 5);
	return(result);
}


// 0x5AE160
void LoginInterface::Enable_Buttons()
{
	if (AccountMenu) {
		Unknown_5AE8E0(true);
		return;
	}
	for (int i = 0; i < 5; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(true);
			FontSys *text = TheFontManager->Get_Style(Unknown_B810F4[i], CharacterView->Peek_Model());
			if (text) {
				text->Set_Alpha(1.0f);
			}
		}
	}
	NameGadget->Text->Set_Alpha(1.0f);
	PasswordGadget->Text->Set_Alpha(1.0f);
}


// 0x5AE240
void LoginInterface::Disable_Buttons()
{
	if (AccountMenu) {
		Unknown_5AE8E0(false);
		return;
	}
	for (int i = 0; i < 5; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(false);
			FontSys *text = TheFontManager->Get_Style(Unknown_B810F4[i], CharacterView->Peek_Model());
			if (text) {
				text->Set_Alpha(0.33f);
			}
		}
	}
	NameGadget->Text->Set_Alpha(0.33f);
	PasswordGadget->Text->Set_Alpha(0.33f);
}














// 0x5AE320
void LoginInterface::Unknown_5AE320()
{
	FontSys *textptr = TheFontManager->Get_Style("Banner_fe01a", CharacterView->Peek_Model());
	FAIL_IF(!textptr) return;
	textptr->Unknown_6CE7D0(2);
}


// 0x5AE390
void LoginInterface::Unknown_5AE390()
{
	Focus++;
	if (Focus == 2) {
		Focus = -1;
	}
	if (Focus == 0) {
		PasswordGadget->Unknown_74(false);
		NameGadget->Unknown_74(true);
		NameGadget->Set_Text(NULL, 0);
	} else if (Focus == 1) {
		NameGadget->Unknown_74(false);
		PasswordGadget->Unknown_74(true);
		PasswordGadget->Set_Text(NULL, 0);
		Unknown0AC = true;
	}
}


// 0x5AE450
void LoginInterface::Unknown_5AE450()
{
	Unknown0D9 = true;
	Unknown0C9 = true;
	Unknown0AC = false;
	NameGadget->Unknown_74(false);
	PasswordGadget->Unknown_74(false);
	Disable_Buttons();
	char *name = NameGadget->Get_Text();
	char *password = PasswordGadget->Get_Text();
	Task->Set_Username(name);
	Task->Set_Password(password);
	delete name;
	delete password;
	CharacterView->NarratorRObj->Unknown_784E00();
	if (Task->Unknown_4C()) {
		if (Unknown0B0 < 1) {
			CharacterView->NarratorRObj->Unknown_784C90("RejectedOnce", 1);
		} else {
			CharacterView->NarratorRObj->Unknown_784C90("RejectedTwice", 1);
		}
		Unknown0B0++;
		Enable_Buttons();
		Unknown0C9 = false;
		Unknown0D9 = false;
	}
}















// 0x5AE590
void LoginInterface::Unknown_5AE590()
{
	Deactivate();
	RenderObjClass *model = CharacterView->ViewRObjs[0];
	AccountMenu = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("FE13A"));
	G_ASSERT(AccountMenu);
	model->Add_Sub_Object(AccountMenu.Peek());
	Unknown_BE67BC->Load("fa_fe13a.ini");
	TheFontManager->Add(AccountMenu);
	for (int i = 0; i < 4; i++) {
		RefCountPtr<RenderObjClass> robj = Create_Get(AccountMenu->Get_Sub_Object_By_Name(AccountButtonNames[i]));	// NAME 3 agree qwen+sonnet
		Unknown_496AE0(robj.Peek(), 0);
		AccountButtons[i] = new ButtonGadgetClass(robj.Peek(), *Layer, 0x55, 3);
		Unknown64.Unknown_6870E0(AccountButtons[i], i + 1, View, 1, 0);
	}
	Unknown_5AE8E0(true);
	InterfaceClass::Activate();
	Activate();
}














// 0x5AE7F0
void LoginInterface::Unknown_5AE7F0()
{
	Deactivate();
	for (int i = 0; i < 4; i++) {
		Unknown64.Remove_Gadget(AccountButtons[i]);
		AccountButtons[i] = NULL;
	}
	TheFontManager->Remove(AccountMenu.Peek());
	Unknown_BE67BC->Unload("fa_fe13a.ini");
	RenderObjClass *model = CharacterView->ViewRObjs[0];
	G_ASSERT(AccountMenu);
	model->Remove_Sub_Object(AccountMenu.Peek());
	AccountMenu = NULL;
	InterfaceClass::Activate();
	Activate();
}


// 0x5AE8E0
void LoginInterface::Unknown_5AE8E0(bool on)
{
	for (int i = 0; i < 4; i++) {
		if (AccountButtons[i]) {
			AccountButtons[i]->Enable(on);
			FontSys *text = TheFontManager->Get_Style(Unknown_B8111C[i], AccountMenu.Peek());
			if (text) {
				text->Set_Alpha(on ? 1.0f : 0.33f);
			}
		}
	}
	if (Unknown_5FADE0()) {
		AccountButtons[2]->Enable(false);
		FontSys *text = TheFontManager->Get_Style("BUTTON03_FE13A", AccountMenu.Peek());
		if (text) {
			text->Set_Alpha(0.33f);
		}
	}
}





// 0x5AE9D0
void LoginInterface::Unknown_5AE9D0(FlashingGadgetEvent *event, GadgetClass *sender)
{
	FAIL_IF(!event) return;
	GadgetClass *gadget = event->Gadget;


	FAIL_IF(!gadget) return;
	if (gadget->Flash && gadget->Is_Mouse_Over()) {
		SoundLibrary::Play_2D_Sound("Login_Mouse_Over_Buttons", 2);
	}
}


// 0x5AEA60
void LoginInterface::Unknown_5AEA60()
{
	LoginTicketInfoClass info = Task->Ticket_Info;
	time_t created = info.Create_Time;
	struct tm today = *gmtime(&created);
	today.tm_hour = 0;
	today.tm_isdst = 0;
	today.tm_min = 0;
	today.tm_sec = 0;
	today.tm_wday = 0;
	today.tm_yday = 0;
	time_t now = mktime(&today);
	if (now != -1) {
		struct tm expiry;
		memset(&expiry, 0, sizeof(expiry));
		sscanf(info.Entitlement_Expiry.c_str(), "%d/%d/%d", &expiry.tm_mon, &expiry.tm_mday, &expiry.tm_year);
		expiry.tm_mon--;
		expiry.tm_year -= 1900;
		time_t expires = mktime(&expiry);
		if (expires != -1) {
			int days = (int)(difftime(expires, now) * (1.0 / 86400.0) - 1.0);
			if (days < 0) {
				days = 0;
			}
			if (days <= 7) {
				char text[1024];
				if (!Unknown_5FADE0()) {
					_snprintf(text, 1024, "It appears your Earth & Beyond account will expire on %s. Please use the \"Account Management\" menu to update your billing information or add a Game Time code.", info.Entitlement_Expiry.c_str());
				} else {
					char when[20];
					if (days == 0) {
						strcpy(when, "today");
					} else {
						_snprintf(when, 20, "in %d days", days);
					}
					_snprintf(text, 1024, "Your Trial of Earth & Beyond will expire %s. If you like Earth & Beyond and wish to continue your adventures, you can buy an Earth & Beyond Upgrade Registration Code at www.eabuddystore.com <http://www.eabuddystore.com>. Enter your new Registration Code by using the \"Account Management\" menu on the login screen and you'll be back in the galaxy in just minutes.\n\nThank you for playing Earth & Beyond!", when);
				}
				ViewUnknown34Class *box = CharacterView->Unknown34;
				box->Unknown_588A70("OK_SMALL", 0, text, 320, 0, 0);
			}
		}
	}
}

/*
**	Reconstruction notes (app\Client\ui_login.cpp, the login screen: charview.cpp's 0x679160 makes it for step 1).
**
**	The class is LoginInterface (the client's RTTI: its FlashingGadgetEvent callback's type name 0xB817A8,
**	SignalBaseClass::MemberCallback<GadgetClass,LoginInterface,...>), 0xDC bytes over intrface.cpp's InterfaceClass
**	(the constructor calls 0x540A90 directly), tables 0xAF2BF0 / 0xAF2BE4 / 0xAF2BD8; its own slots are the
**	destructor, +0x60 (0x5AD540, every frame) and +0x68 (0x5AD610, the buttons). The object runs from the constructor
**	0x5ACB80 (after the adjustor thunks 0x5ACB60 / 0x5ACB70 of the file before) to the PermStringInit static at
**	0x5AF980 (permstr.h's); 0x5AF130-0x5AF970 are the settings map's template members, the callback's virtuals and
**	the adjustor thunks this file emits. Its asserts sit on the client's lines 713 ('!textptr', 0x5AE320, which
**	0x5AD610 and 0x5ADA50 inline), 787 / 826 ('AccountMenu') and 862 / 866 ('!event', '!gadget') (D25).
**
**	Every function of the window is here; the constructor is NOT EXACT (its note above it). 0x5ADA50 (slot +0x60's
**	first call: the welcome speech and the step changes) reads the view's and the task's members through inline
**	getters: they spend the inline budget, so the string's _Tidy and _Eos stay out of line as in the client.
**	Slot +0x68 takes its block order from if /
**	else plus break in the account cases (the shared box last); the account expiry box 0x5AEA60 nests its ifs (one
**	exit through the ticket copy's destructors) and its frame says LoginTicketInfoClass is 0xA0 bytes. Forms: the zero test over the five characters keeps its count in a named bool (0x5AE120); the account
**	menu's button loop indexes the name table (a jl pointer loop, 0x5AE590); the gadget's
**	mouse-over flag is a bitfield read through an inline getter (shr / test al, 1: 0x5AE9D0); the model's texts are
**	looked up through an inline Peek_Model (the font manager loaded before the model, 0x5AE160 / 0x5AE320).
*/
