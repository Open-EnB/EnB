// Earth & Beyond client (reconstruction): app\client\unknown_644e50.cpp, PROVISIONAL file name (D137). Notes at the end of the file.

// The starbase interface (constructor 0x6333E0, SB1), its helpers 0x638FF0-0x6437A0 as far as rebuilt (SB1, run 2026-11-09b), its lights helpers 0x640CC0-0x640F30 and the lights panel (0x646170-0x648238, ST1, at the end); the set-up 0x634140 (SU1) and the functions with asserts sit on the client's lines (862, 2004-4180).
#include "eff_o.h"	// first: client.h then skips its partial EffectObjectClass
#include "pdaint.h"	// first, before sclient.h: the PDA's character window (0x638390)
#include <stdio.h>
#include <string.h>
#include <vector>
#include "ui_chat_panel.h"
#include "sbaseview.h"
#include "gd_slider.h"
#include "fontmanager.h"
#include "..\..\ww3d2\light.h"
#include "wwmath.h"
#include "aabox.h"
#include "matrix3d.h"
#include "rendobj.h"
#include "scene.h"
#include "assetmgr.h"
#include "starbase_lights.h"
#include "..\audio\soundlib.h"
#include "control_keys_manager.h"
#include "avatar.h"
#include "tasks\tsk_login.h"
#include "..\shared\g_assert.h"
#include "..\packets\pksbaseavatar.h"
#include "..\packets\pkaction.h"	// ActionPacketClass (0x63DFE0)
#include "env_map_manager.h"	// EnvironmentMapManagerClass (0x6366A0)
#include "ui_talkt.h"	// UITalkTreeClass, the view's +0x190 (0x6390A0)
#include "camera.h"	// CameraClass, the view's +0x6C (0x63F490)
#include "..\..\ww3d2\ww3d.h"
#include "..\shared\message.h"
#include "local_interface_sort.h"
#include "gd_uimesh.h"	// ButtonGadgetClass
#include "hanim.h"
#include "ui_cinfo.h"
#include "ui_attrb_skills.h"
#include "ui_attrb.h"
#include "..\shared\auth_product.h"
















#include "..\shared\ro_funcs.h"	// Unknown_496C00, Unknown_496AE0 (ro_funcs.cpp)
#include "..\input\input.h"	// Unknown_42ECF0 / Unknown_42EC60 (input.cpp)




// The starbase view's +0x70 scene: unknown_761c80.h's LightSceneClass. The starbase interface gives its avatars
// and ships a light environment of their own (Add_Light_Environment 0x7621A0) and sets the environments' fill
// intensity and ambient (Set_Fill_Intensity 0x762920, Set_Ambient_Color 0x762940) from the room's lights.
// (These lines keep the file's line count: the asserts below sit on the client's __LINE__.)

#include "unknown_761c80.h"



#include "unknown_78a910.h"	// StarbaseAvatarClass (0x78A910, 0x3E4 bytes)













#include "sbase_info.h"
// The four rooms (the constructor's index): the key 0x698730 looks up (0xB8A870), the room's model part (0xB8A880),
// and the race letters by the starbase's column +0x18 (0xB8A950)

#include "co.h"

#include "postate.h"
#include "coltest.h"
#include "random.h"
// (ui_starbase.cpp's auxdata.h left out: the client's object opens with no _PermStringInit)
#include "..\main\unknown_4441e0.h"	// GlobalRandom 0xBDBB84, The_Camera_Random 0xBDB1C0
// The docking sounds by the starbase's column +0x18 (0xB8A8B0: 0x6415B0)
// What 0x634140 news for the starbase interface's +0xB8: StarbaseViewButton (0x44 bytes, constructor 0x6B6050,
// table 0xAFE174), defined in viewbttn.cpp (the end of its object: 0x6B6050-0x6B619F, then the <string> guard 0x6B6180)
#include "viewbttn.h"
//
//
//
//
//
#include "dynamic_window_class.h"
#include "gd_dynamicwindow.h"
#include "unknown_51c800.h"
// What 0x634140 news for the starbase interface's +0x1F8 (0xA4 bytes, constructor 0x644F80 with the space client, table
// 0xAF84CC, its other sides 0xAF84C0 / 0xAF84B4): the symbol chat menu ('fc_symbolchat.ini'; SYMBOL_CHAT_WINDOW with one
// SYMBOL_CHAT_SECTION, an option a row: Cancel, Chat, Trade, Group Invite); interim placement in this file, D137
#include "unknown_644e50.h"	// UIStarbaseSymbolChatOptionStruct (0x644E50 / 0x644E70)







// (StarbaseActionInterface: sbaseview.h, for the starbase interface's RefCountPtr at +0x1F8; these lines kept blank)




















// The symbol chat menu (0x644E50-0x645E80, the starbase interface's +0x1F8)
// @0x00644E50
UIStarbaseSymbolChatOptionStruct::UIStarbaseSymbolChatOptionStruct() :
	Window(NULL),
	Text(NULL),
	Gadget(NULL)
{
}

// 0x644E70
UIStarbaseSymbolChatOptionStruct::~UIStarbaseSymbolChatOptionStruct()
{
	if (Window) {
		Window->Remove_All_Objects(false);
		Window = NULL;
	}
	if (Text) {
		Text = NULL;
	}
	if (Gadget) {
		GadgetClass::Destroy(Gadget);
		Gadget = NULL;
	}
}

// The gadget made over the window's raw pointer (Window.Peek()), as the chat reply list 0x56E2A0
// 0x644F80
StarbaseActionInterface::StarbaseActionInterface(SpaceClientClass *sclient) :  // NAME 5 thunk confirmed
	InterfaceMemberClass((ClientClass *)sclient),
	ChosenOption(0),
	Window(NULL),
	Section(NULL),
	Gadget(NULL),
	Options(0)
{
	InterfaceSortScopeClass scope(this);
	Unknown_BE67BC->Load("fc_symbolchat.ini");
	Window = Create_NEW(new DynamicWindowClass("SYMBOL_CHAT_WINDOW", 3));
	Window->Set_Sort_Level(8);
	Section = Create_NEW(new DynamicWindowClass("SYMBOL_CHAT_SECTION", 1));
	Window->Add_Object(Section.Peek(), 0);
	Gadget = new DynamicWindowGadgetClass(Window.Peek(), GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3, false);
	Unknown64.Unknown_6870E0(Gadget, 0, View, true, true);
	Gadget->Set_Sort_Order(-1);
}

// The options removed through Remove_Options, as the chat reply list's destructor 0x56E5A0
// 0x6452C0
StarbaseActionInterface::~StarbaseActionInterface()  // NAME 5 thunk confirmed
{
	if (Active) {
		InterfaceMemberClass::Deactivate();
		Window->Remove_Scene();
	}
	Remove_Options();








	if (Gadget) {
		Unknown64.Remove_Gadget(Gadget);
		GadgetClass::Destroy(Gadget);
		Gadget = NULL;
	}
	if (Section) {
		Section->Remove_All_Objects(false);
		Section = NULL;
	}
	if (Window) {
		Window->Remove_All_Objects(false);
		Window = NULL;
	}
	Unknown_BE67BC->Unload("fc_symbolchat.ini");
}

// 0x645510 (the four options made, those the player cannot use greyed; the loop's bound is i < 5: cmp esi, 5 / jl)
// 0x645510
void StarbaseActionInterface::Create_Options()
{
	InterfaceSortScopeClass scope(this);
	SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder
	for (int i = 1; i < 5; i++) {
		char name[32];
		bool usable = false;
		switch (i) {
			case 1:
				_snprintf(name, sizeof(name), "Cancel");
				usable = true;
				break;
			case 2:
				_snprintf(name, sizeof(name), "Chat");
				usable = true;
				break;
			case 3:
				_snprintf(name, sizeof(name), "Trade");
				usable = true;
				break;
			case 4:
				_snprintf(name, sizeof(name), "Group Invite");
				if (client->Is_Group_Leader() || !client->Is_In_Group()) {
					usable = true;
				}
				break;
		}
		RefCountPtr<FontSys> text;
		if (usable) {
			text = Create_NEW(new FontSys("Symbol_Chat_Default", NULL, NULL));
		} else {
			text = Create_NEW(new FontSys("Symbol_Chat_Unusable", NULL, NULL));
		}
		text->Change_Text(name, 0);
		UIStarbaseSymbolChatOptionStruct *option = new UIStarbaseSymbolChatOptionStruct;
		option->Window = Create_NEW(new DynamicWindowClass("SYMBOL_CHAT_OPTION", 1));
		Section->Add_Object(option->Window.Peek(), i);
		option->Text = Create_NEW(new Unknown51C800Class(text.Peek(), 6));
		option->Window->Add_Object((DynamicWindowElement *)option->Text.Peek(), 0);
		option->Gadget = new DynamicWindowGadgetClass(option->Window.Peek(), GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3, false);
		Unknown64.Unknown_6870E0(option->Gadget, i, View, true, true);
		option->Gadget->Set_Sort_Order(-1);
		option->Gadget->Enable(usable);
		Options.push_back(option);
	}
}

// 0x645A60
void StarbaseActionInterface::Remove_Options()
{
	for (std::vector<UIStarbaseSymbolChatOptionStruct *>::iterator it = Options.begin(); it != Options.end(); it++) {
		UIStarbaseSymbolChatOptionStruct *option = *it;
		Unknown64.Remove_Gadget(option->Gadget);
		delete option;
	}
	Options.clear();
	if (Section) {
		Section->Remove_All_Objects(false);
	}
}

// 0x645B20
void StarbaseActionInterface::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass scope(this);
		float x;
		float y;
		Unknown_42ECF0(&x, &y);
		x = x * 640.0f - 320.0f;
		y = 240.0f - y * 480.0f;
		Window->Set_Center(Vector2(x, y));
		Window->Add_Scene(View->Unknown_50());
		InterfaceMemberClass::Activate();
		SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
	}
}

// 0x645C50
void StarbaseActionInterface::Deactivate()
{
	if (Active) {
		InterfaceMemberClass::Deactivate();
		Window->Remove_Scene();
	}
}

// 0x645C80
bool StarbaseActionInterface::Process_Input(int key)
{
	if (key) {
		ChosenOption = key;
		SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
		return(true);
	}
	return(false);
}

// 0x645CC0
void StarbaseActionInterface::Unknown_645CC0()  // NAME 1 neutral
{
}


// 0x645CE0
void StarbaseActionInterface::Rebuild_Options()
{
	if (!Active) {
		Remove_Options();
		Create_Options();
	}
}

// 0x645DC0
int StarbaseActionInterface::Take_Chosen_Option()  // NAME 1 neutral
{
	int option = ChosenOption;	// NAME 2 builder
	ChosenOption = 0;
	return(option);
}



/*
**	Notes
**
**	RECONSTRUCTED (S2, run 2026-11-18): client 0x644E50-0x646160, an object of its own by the CRT initialiser table
**	(SG): the starbase interface's symbol chat menu (its +0x1F8: UIStarbaseSymbolChatOptionStruct,
**	StarbaseActionInterface 0x644F80-0x645DC0, their vector instances 0x645DF0-0x645E80), then <string>'s guarded
**	initialiser 0x646120 (entry 418, the object's only one) and the class's vector deleting destructors 0x646150 /
**	0x646160. ui_starbase.cpp's object ends with its own guard 0x644DE0 (entry 417); the lights panel
**	(ui_starbase_light.cpp) follows with 0x648380 (entry 419). The preamble is ui_starbase.cpp's (its includes and
**	declarations, no definitions) without aux_group.h, which would define and number the Delta globals the client's
**	object does not. No assert or string names the file: PROVISIONAL (D137); the client links objects in name order,
**	so its name sorts after ui_starbase.cpp.
*/
