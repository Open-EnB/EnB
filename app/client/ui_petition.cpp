// Earth & Beyond client (reconstruction): app\client\ui_petition.cpp, the petition window ('hsi01a'). No string
// names the file (NAME 1, provisional: D137). Notes at the end.
#include <string.h>
#include "ui_petition.h"
#include "ui_petition_player.h"
#include "ui_petition_stuck.h"
#include "ui_popup_browser.h"
#include "client.h"
#include "unknown_66b770.h"
#include "..\audio\soundlib.h"
#include "..\shared\auth_product.h"
#include "..\shared\ro_funcs.h"	// Unknown_496110 (ro_funcs.cpp): a model's highlight

// The buttons' colours (initialisers 0x5D3320 / 0x5D3350 / 0x5D3380)
static Vector3 GreenColor(0.0f, 0.66f, 0.0f);		// NAME 3 agree qwen+sonnet; was Unknown_BE5D58: neutral (D10)
static Vector3 YellowColor(0.99f, 0.99f, 0.33f);	// NAME 3 agree qwen+sonnet; was Unknown_BE5D48: neutral (D10)
static Vector3 RedColor(0.66f, 0.0f, 0.0f);		// NAME 3 agree qwen+sonnet; was Unknown_BE5D38: neutral (D10)

// The buttons Unknown_54 makes (ids 1-7): their models' names (also their tooltips), font styles and colours
static const char *Unknown_B83CCC[9] = { NULL, "EXIT2", "KNOWLEDGE", "BUG", "BILLING", "GAMEPLAY", "STUCK", "PLAYER", NULL };	// NAME 1: neutral (D10); was Unknown_B83CD0; entry 0 NULL: the client's .data holds a zero before EXIT2 (provisional: a lone zero static gives the same bytes)
static const char *Unknown_B83CF0[8] = { NULL, "KNOWLEDGE_hsi01a", "BUG_hsi01a", "BILLING_hsi01a", "GAMEPLAY_hsi01a", "STUCK_hsi01a", "PLAYER_hsi01a", NULL };	// NAME 1: neutral (D10)
static const Vector3 *Button_Colors[8] = { NULL, &GreenColor, &YellowColor, &YellowColor, &RedColor, &RedColor, &RedColor, NULL };	// NAME 3 agree qwen+sonnet; was Unknown_B83D10: neutral (D10)

// 0x5D33B0
PetitionInterface::PetitionInterface(SpaceClientClass *client) :
	PetitionAvatarPIPInterface(client)
{
	memset(Buttons, 0, sizeof(Buttons));


}

// 0x5D3450
PetitionInterface::~PetitionInterface()
{
}

// 0x5D34F0
void PetitionInterface::One_Time()
{
	if (Load_Interface_Mesh("hsi01a", "fa_hsi01a.ini")) {
		for (int i = 1; i < 8; i++) {
			GadgetClass *button = Add_Button(i, Unknown_B83CCC[i], Unknown_B83CF0[i - 1]);	// NAME 3 agree qwen+sonnet: neutral (D10)
			Buttons[i] = button;
			GadgetClass::Set_Tooltip(button, "UI_PETITION", Unknown_B83CCC[i]);
			((RenderObjButtonClass *)button)->Unknown60 = (((RenderObjButtonClass *)button)->Unknown60 & ~3) | 4;
			((RenderObjButtonClass *)button)->Unknown5C_03 = false;
			const Vector3 *color = Button_Colors[i - 1];	// NAME 3 agree qwen+sonnet: neutral (D10)
			RenderObjClass *robj = ((RenderObjButtonClass *)button)->RObj;	// NAME 3 agree qwen+sonnet: neutral (D10)
			if (color) {
				Unknown_496110(robj, color->X, color->Y, color->Z);
			}
		}
		Vector3 offset(0.0f, 0.0f, 0.0f);	// NAME 3 agree qwen+sonnet: neutral (D10)
		RefCountPtr<RenderObjClass> frame = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("frame04"));	// NAME 3 agree qwen+sonnet: neutral (D10)
		if (frame) {
			offset = frame->Get_Transform().Get_Translation();
		}
		Add_Back_Gadget(1, offset);
		PetitionAvatarPIPInterface::One_Time();
	}
}

// 0x5D36D0
void PetitionInterface::Change_View(UIViewClass *view, bool arg)  // NAME 1 neutral
{
	InterfaceMemberClass::Change_View(view, arg);
	if (Page) {
		Page->Change_View(view, arg);
	}
}

// 0x5D3710
void PetitionInterface::Update_Render()
{
	Unknown_5D3F80();
	PetitionAvatarPIPInterface::Update_Render();
}

// 0x5D3800
void PetitionInterface::Unknown_64()
{
	Unknown_5D3F80();
}

// 0x5D38F0
bool PetitionInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			if (Page) {
				Page->Unknown_94();
			} else {
				Deactivate();
				Closed = 2;
			}
			return(true);
		case 2:
			if (!Page) {
				Deactivate();
				Page = Create_NEW(new PopupBrowserInterface(Client->As_Space_Client(), 0, "Knowledgebase", NULL));
				Page->One_Time();
				Page->Change_View(View, 1);
				SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			}
			break;
		case 3:
			if (!Page) {
				Deactivate();
				Page = Create_NEW(new PopupBrowserInterface(Client->As_Space_Client(), 2, "Bug Submission", NULL));
				Page->One_Time();
				Page->Change_View(View, 1);
				SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			}
			break;
		case 4:
			if (!Page) {
				Deactivate();
				Page = Create_NEW(new PopupBrowserInterface(Client->As_Space_Client(), 1, "Tech Support", NULL));
				Page->One_Time();
				Page->Change_View(View, 1);
				SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			}
			break;
		case 5:
			if (Buttons[5]) {
				GadgetClass::Set_Tooltip(Buttons[5], "UI_PETITION", "GAMEPLAY2");
			}
		case 6:
			if (Page) {
				return(true);
			}
			Page = Create_NEW(new PetitionStuckInterface(Client->As_Space_Client(), (key == 6) ? 2 : 1));
			Page->Set_Parent(this);
			Page->One_Time();
			Page->Unknown_88(InterfaceMesh, "TRANS_BONE");
			Page->Change_View(View, 1);
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Unknown_5D4070(key);
			return(true);
		case 7:
			if (Page) {
				return(true);
			}
			Deactivate();
			Page = Create_NEW(new PetitionPlayerInterface(Client->As_Space_Client()));
			Page->Set_Parent(this);
			Page->One_Time();
			Page->Change_View(View, 1);
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			break;
		default:
			return(false);
	}
	return(true);
}

// 0x5D3F80
void PetitionInterface::Unknown_5D3F80()
{
	if (Page && Page->Closed) {
		Page->Change_View(NULL, 0);
		if (Page->Closed == 2) {
			Deactivate();
			Closed = 2;
		} else if (!Active) {
			Activate();
		}
		Page = NULL;
		Unknown_5D40B0();
	}
}

// 0x5D4070
void PetitionInterface::Unknown_5D4070(int key)  // NAME 1 neutral
{
	for (int i = 2; i <= 7; i++) {
		Buttons[i]->Enable(i == key);
	}
}

// 0x5D40B0
void PetitionInterface::Unknown_5D40B0()
{
	for (int i = 2; i < 8; i++) {
		Buttons[i]->Enable(true);
	}
	if (Buttons[5]) {
		GadgetClass::Set_Tooltip(Buttons[5], "UI_PETITION", "GAMEPLAY");
	}
}

/*
**	Notes.
**	Object 0x5D3320-0x5D4147: the colours' initialisers 0x5D3320 / 0x5D3350 / 0x5D3380 (the previous object's
**	adjustor thunk 0x5D3310 precedes them), the constructor 0x5D33B0, the deleting destructor
**	0x5D3420, the functions in the client's order, the guarded std::ctype<unsigned short>::id initialiser 0x5D40F0
**	(the object's <string>), then the adjustor thunks 0x5D4130 / 0x5D4140 of the second and third tables;
**	ui_petition_avatar_pip.cpp's 0x5D4150 follows. No string names the file: the name follows the tooltips' section
**	'UI_PETITION' and the link order (ui_petition.cpp sorts before ui_petition_avatar_pip.cpp). The pattern of
**	ui_petition_entry.cpp's window and ui_option_quit.cpp's buttons.
*/
