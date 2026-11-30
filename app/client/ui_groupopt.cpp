// Earth & Beyond client (reconstruction): app\client\ui_groupopt.cpp (the client's __FILE__
// 'e:\build\beta\G\app\Client\ui_groupopt.cpp', 0x59AD10-0x59BEDF by its asserts and its object's end).
#include <string.h>
#include "ui_groupopt.h"
#include "ui_groupfind.h"
#include "gadget.h"
#include "gd_robj.h"
#include "fontmanager.h"
#include "client.h"
#include "co.h"
#include "unknown_7e7e00.h"
#include "local_interface_sort.h"
#include "..\packets\pkaction.h"
#include "..\packets\pkoption.h"
#include "..\audio\soundlib.h"
#include "..\shared\auxdata\auxdata.h"
#include "aux_group.h"				// (after auxdata.h: its Type_Name(int *) for kv_pair.h, C2665 without)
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

static inline bool Is_Checked(const CheckBoxGadgetClass *button) { return(button->Checked); }	// NAME 3 agree qwen+sonnet; was Unknown_Group_Checked: neutral (D10)
static const char *Unknown_B7FD34[] = { "exit", "looking", "find", "leave", "disband", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B7FD4C[] = { NULL, "LOOKING_opt00", "FIND_opt00", "LEAVE_opt00", "DISBAND_opt00", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B7FD64[] = { "EXIT", "LOOK_FOR_GROUP", "AVAILABLE_RECRUITS", "LEAVE_GROUP", "DISBAND_GROUP", NULL };	// NAME 1: neutral (D10)
// The check buttons' models and texts (0xB7FD7C, 0xB7FD94)
static const char *Unknown_B7FD7C[] = { "invites_check", "non combat_chec", "question mark_c", "auto split_chec", "looting_check", NULL };	// NAME 1: neutral (D10)
static const char *Check_Button_Texts[] = { "INVITES_opt00", "AUTO_SPLIT_opt00", "LOOTING_opt00", "AUTO_RELEASE_LOOTING_opt00", NULL, NULL };	// NAME 3 agree qwen+sonnet; was Unknown_B7FD94: neutral (D10)
// The 'looking' button's text by LookingForGroup (0xB7FDAC), the 'find' button's by the list's state (0xB7FDB8)
static const char *Looking_Button_Texts[] = { "Look for new Group", "Stop Looking", NULL };	// NAME 3 agree qwen+sonnet; was Unknown_B7FDAC: neutral (D10)
static const char *Find_Button_Texts[] = { "Available Recruits", "Close List", NULL };	// NAME 3 agree qwen+sonnet; was Unknown_B7FDB8: neutral (D10)

// 0x59AD10
UIGroupOptClass::UIGroupOptClass(SpaceClientClass *client) :
	ChatPanelUIBase(client),
	Unknown0A0(false),
	LastAvatarID(0)
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(CheckButtons, 0, sizeof(CheckButtons));
	GroupFindWindow = Create_NEW(new UIGroupFindClass(client));
}

// 0x59AEE0
UIGroupOptClass::~UIGroupOptClass()
{
	if (GroupFindWindow) {
		GroupFindWindow = NULL;
	}
	Deactivate();
}

// 0x59AFF0
void UIGroupOptClass::Unknown_54()
{
	if (Load_Interface_Mesh("tsi24a", "fa_tsi24a.ini")) {
		GroupFindWindow->Unknown_54();
		GroupFindWindow->Unknown_7C(View, true);
		int i;
		for (i = 0; i < 5; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B7FD34[i], Unknown_B7FD4C[i]);
			if (Unknown_B7FD64[i] && Buttons[i]) {
				GadgetClass::Set_Tooltip(Buttons[i], "UI_FIND_LEAVE", Unknown_B7FD64[i]);
			}
			if (i >= 3) {
				Buttons[i]->Enable(false);
			}
		}
		for (i = 0; i < 5; i++) {
			CheckButtons[i] = Add_Check_Button(i + 7, Unknown_B7FD7C[i], Check_Button_Texts[i]);
			if (i >= 1) {
				CheckButtons[i]->Enable(false);
			}
		}
		Add_Back_Gadget(0, Vector3(0.0f, 0.0f, 0.0f));
	}
}

// 0x59B150
void UIGroupOptClass::Activate()
{
	if (!Is_Active()) {
		InterfaceSortScopeClass sort(this);
		Update_Button_States();
		ChatPanelUIBase::Activate();
		LastAvatarID = 0;
		Update_From_Group_Info();
	}
}

// 0x59B1F0
void UIGroupOptClass::Deactivate()
{
	if (Active) {
		GroupFindWindow->Deactivate();
		InterfaceClass::Deactivate();
	}
}











































































// NOT EXACT: inline budget (explain.py: relocation first, the draft's auxdata.h path, then 12 calls vs 13: the client calls rtti.h's cast 0x598D80 out of line in the GroupInfo find, as ui_group.cpp's 0x598370; attempts.py show 0x59B220)
// 0x59B220
void UIGroupOptClass::Unknown_60()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	FAIL_IF(!sclient) return;
	AuxDataName name("GroupInfo"); DeltaGroupInfoClass *group = (DeltaGroupInfoClass *)Unknown_Find_Field<DeltaContainer>(sclient->AuxData, name);
	if (group && group->Unknown70 > 1) {
		Update_Button_States();
		Update_From_Group_Info();
	}
	ClientObjectClass *avatar = sclient->Get_Avatar();
	if (avatar && avatar->GameID != LastAvatarID) {
		GroupFindWindow->Deactivate();
		LastAvatarID = avatar->GameID;
	}
	if (!GroupFindWindow->Is_Active()) {
		((RenderObjGadgetClass *)Buttons[2])->Unknown34->Change_Text(Find_Button_Texts[0], 0);
		GadgetClass::Set_Tooltip(Buttons[2], "UI_FIND_LEAVE", "AVAILABLE_RECRUITS");
	}
}


// 0x59B380
bool UIGroupOptClass::Process_Input(int key)
{
	int game_id; switch (key) {	// NAME 1 [game_id]: neutral (D10)
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Deactivate();
			Closed = 1;
			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Unknown0A0 = !Unknown0A0;
			((ClientClass *)Client)->Send_Packet(&OptionPacketClass(game_id = ((ClientClass *)Client)->AvatarID, 0, Unknown0A0));
			((RenderObjGadgetClass *)Buttons[1])->Unknown34->Change_Text(Looking_Button_Texts[Unknown0A0], 0);
			if (Unknown0A0) {
				GadgetClass::Set_Tooltip(Buttons[1], "UI_FIND_LEAVE", "STOP_LOOKING");
			} else {
				GadgetClass::Set_Tooltip(Buttons[1], "UI_FIND_LEAVE", "LOOK_FOR_GROUP");
			}
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			if (GroupFindWindow->Is_Active()) {
				GroupFindWindow->Deactivate();
			} else {
				((ClientClass *)Client)->Send_Packet(&ActionPacketClass(((ClientClass *)Client)->AvatarID, 16, ((ClientClass *)Client)->AvatarID, 0));
				GroupFindWindow->Activate();
				((RenderObjGadgetClass *)Buttons[2])->Unknown34->Change_Text(Find_Button_Texts[1], 0);
				GadgetClass::Set_Tooltip(Buttons[2], "UI_FIND_LEAVE", "CLOSE_LIST");
			}
			return(true);
		case 4:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			((ClientClass *)Client)->Send_Packet(&ActionPacketClass(((ClientClass *)Client)->AvatarID, 14, ((ClientClass *)Client)->AvatarID, 0));
			return(true);
		case 5:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			((ClientClass *)Client)->Send_Packet(&ActionPacketClass(((ClientClass *)Client)->AvatarID, 13, ((ClientClass *)Client)->AvatarID, 0));
			return(true);
		case 7:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			((ClientClass *)Client)->Send_Packet(&OptionPacketClass(game_id = ((ClientClass *)Client)->AvatarID, 1, Is_Checked(CheckButtons[0])));
			return(true);
		case 8:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			((ClientClass *)Client)->Send_Packet(&OptionPacketClass(game_id = ((ClientClass *)Client)->AvatarID, 3, Is_Checked(CheckButtons[1])));
			return(true);
		case 9: {
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			bool checked = Is_Checked(CheckButtons[2]);
			((ClientClass *)Client)->Send_Packet(&OptionPacketClass(game_id = ((ClientClass *)Client)->AvatarID, 4, checked));
			if (checked) {
				CheckButtons[3]->Unknown_7E8030(false);
			}
			return(true);
		}
		case 10: {
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			bool checked = Is_Checked(CheckButtons[3]);
			((ClientClass *)Client)->Send_Packet(&OptionPacketClass(game_id = ((ClientClass *)Client)->AvatarID, 5, checked));
			if (checked) {
				CheckButtons[2]->Unknown_7E8030(false);
			}
			return(true);
		}
	}
	return(false);
}

// 0x59B8D0
void UIGroupOptClass::Unknown_7C(UIViewClass *view, bool arg)
{
	if (View != view) {
		InterfaceClass::Unknown_7C(view, arg);
		GroupFindWindow->Unknown_7C(view, false);
	}
}

// 0x59B910
void UIGroupOptClass::Unknown_59B910(bool on)
{
	int i;
	for (i = 0; i < 5; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(on);
		}
	}
	for (i = 0; i < 5; i++) {
		if (CheckButtons[i]) {
			CheckButtons[i]->Enable(on);
		}
	}
	if (on) {
		Update_Button_States();
	}
}

// 0x59B990
void UIGroupOptClass::Update_Button_States()
{
	if (Unknown_59BBC0()) {
		Buttons[1]->Enable(false);
		if (Unknown_59BC00()) {
			Buttons[4]->Enable(true);
			CheckButtons[1]->Enable(true);
			CheckButtons[2]->Enable(true);
			CheckButtons[3]->Enable(true);
		} else {
			Buttons[3]->Enable(true);
			CheckButtons[1]->Enable(false);
			CheckButtons[2]->Enable(false);
			CheckButtons[3]->Enable(false);
		}
		CheckButtons[1]->Unknown_8C(false);
		CheckButtons[2]->Unknown_8C(false);
		CheckButtons[3]->Unknown_8C(false);
	} else {
		Buttons[1]->Enable(true);
		Buttons[3]->Enable(false);
		Buttons[4]->Enable(false);
		CheckButtons[1]->Enable(false);
		CheckButtons[2]->Enable(false);
		CheckButtons[1]->Unknown_8C(true);
		CheckButtons[2]->Unknown_8C(true);
		CheckButtons[3]->Enable(true);
		CheckButtons[3]->Unknown_8C(false);
	}
	CheckButtons[4]->Enable(false);
	CheckButtons[4]->Unknown_8C(true);
}























































// 0x59BBC0
bool UIGroupOptClass::Unknown_59BBC0()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	FAIL_IF(!sclient) return(false);
	return(sclient->Is_In_Group());
}

// 0x59BC00
bool UIGroupOptClass::Unknown_59BC00()
{
	SpaceClientClass *sclient = Client->As_Space_Client();

	FAIL_IF(!sclient) return(false);
	return(sclient->Is_Group_Leader());
}


// NOT EXACT: inline budget (explain.py as 0x59B220: the client calls rtti.h's cast 0x598D80 out of line; a file-end inline_depth(1) matched it but broke the constructor and destructor; attempts.py show 0x59BC40)
// 0x59BC40
void UIGroupOptClass::Update_From_Group_Info()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	FAIL_IF(!sclient) return;
	FAIL_IF(!sclient->AuxData) return;
	AuxDataName name("GroupInfo"); DeltaGroupInfoClass *group = (DeltaGroupInfoClass *)Unknown_Find_Field<DeltaContainer>(sclient->AuxData, name);
	if (group && group->Unknown70) {
		Unknown0A0 = group->LookingForGroup.Value;
		((RenderObjGadgetClass *)Buttons[1])->Unknown34->Change_Text(Looking_Button_Texts[Unknown0A0], 0);
		CheckButtons[0]->Unknown_7E8030(group->AllowGroupInvite.Value);
		CheckButtons[1]->Unknown_7E8030(group->ForceAutoSplit.Value);
		CheckButtons[2]->Unknown_7E8030(group->RestrictedLootingRights.Value);
		CheckButtons[3]->Unknown_7E8030(group->AutoReleaseLootingRestrictions.Value);
	}
}


/*
** Reconstruction notes (O7, 2026-11-13). The asserts sit on the client's lines (D25): 0x59B220's FAIL_IF l.187,
** 0x59BBC0 / 0x59BC00's l.394 / 403 (0x59B990 expands both), 0x59BC40's l.413 / 414. The object runs from the
** constructor 0x59AD10 to its guarded <string> initialiser 0x59BE70 and the adjustor thunks 0x59BEC0 / 0x59BED0.
** The class name follows the file (D24). 0x59B8B0 (~OptionPacketClass), 0x59BDD0 (Create_NEW) and 0x59BE00
** (~RefCountPtr<UIGroupFindClass>) are the compiler's copies. The button tables are NULL-terminated as the
** client's data shows (0xB7FD34-0xB7FDC0).
*/

// 0x59B380 is exact: assign the avatar ID at existing OptionPacket arguments and read checkbox state
// through an inline getter. ActionPacket expressions, callback order and packet temporary lifetimes stay intact.
