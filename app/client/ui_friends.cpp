// Earth & Beyond client (reconstruction): app\client\ui_friends.cpp (the client's __FILE__
// 'e:\build\beta\G\app\Client\ui_friends.cpp', 0x58F090-0x5928AF by its asserts and its string order).
// Every function from 0x58F0F0 written (FR1, FR2: the constructor, the destructor, slots +0x54 / +0x68, 0x591C30); the near misses carry their not-exact markers.
#include "..\shared\auxdata\permstr.h"	// PermStringInit: the client's CRT stretch opens with it

#include <string.h>
#include <wchar.h>
#include <string>
#include <vector>
#include <list>
#include "ui_friends.h"
#include "ui_group.h"
#include "gadget.h"
#include "gd_slider.h"
#include "fontmanager.h"
#include "client.h"
#include "..\input\input.h"
#include "..\packets\pkclientchat.h"
#include "co.h"
#include "gd_robj.h"
#include "local_interface_sort.h"
#include "option.h"
#include "..\audio\soundlib.h"
#include "..\shared\g_assert.h"








#include "..\shared\auth_product.h"
// 0x58F0F0
FriendsInfoClass::FriendsInfoClass(std::string name, std::string location)
{
	Name = name;
	Location = location;
}







// The check box (unknown_7e7e00.h: 0x68 bytes, table 0xB075E4)
#include "unknown_7e7e00.h"










// The buttons' models and tooltips (0xB7F268)
static const char *Unknown_B7F268[] = { "exit", "add", "remove", "add_target", "send_message", "name", "status", "add_group" };	// NAME 1: neutral (D10)

// 0x58F210
FriendsInterface::FriendsInterface(SpaceClientClass *client) :
	ChatPanelUIBase(client),
	Slider(NULL),
	Top(0),
	Selection(-1),
	SortByLocation(true),
	RestrictedStatus(false),
	Unknown0AE(false),
	PlayersInfo(0),
	Unknown0C4(0)
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(Unknown0F0, 0, sizeof(Unknown0F0));
	memset(CheckButtons, 0, sizeof(CheckButtons));
	for (int i = 0; i < 7; i++) {
		Unknown114[i] = NULL;
		Unknown130[i] = NULL;
	}
	if (OptionManagerClass::Instance) {
		RestrictedStatus = OptionManagerClass::Instance->Get_Bool("RestrictedStatus");
	}
}

// BoolOptionStruct's Get_Value / Set_Value load the option's value first, as the client (the dead Unknown0B0.Peek() reads once here are not needed since 2026-12-04, DV2)
// 0x58F450
FriendsInterface::~FriendsInterface()
{
	Unknown0B0->Deactivate();
	Unknown0B0 = NULL;
	Deactivate();
	if (Slider) {
		Slider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
	OptionManagerClass *options = OptionManagerClass::Instance;
	if (options) {
		BoolOptionStruct *option = options->Find_Bool("RestrictedStatus");
		if (option && option->Get_Value() != RestrictedStatus) {
			option->Set_Value(RestrictedStatus);
			options->Save();
		}
	}
}

// 0x58F6B0
void FriendsInterface::One_Time()
{
	if (Load_Interface_Mesh("tsi28a", "fa_tsi28a.ini")) {
		int i;
		for (i = 0; i < 8; i++) {
			Buttons[i] = Add_Button(i + 1, Unknown_B7F268[i], NULL);
			GadgetClass::Set_Tooltip(Buttons[i], "UI_FRIENDS", Unknown_B7F268[i]);
		}
		char name[0x20];
		for (i = 0; i < 7; i++) {
			_snprintf(name, sizeof(name), "name%02d", i);
			Unknown0F0[i] = Add_Button(i + 0xD, name, NULL);
			Unknown0F0[i]->Unknown2C_0A = true;
			_snprintf(name, sizeof(name), "name%02d_TSI28A", i);
			Unknown114[i] = Create_Peek(TheFontManager->Get_Style(name, Interface_Mesh()));
			_snprintf(name, sizeof(name), "LOCATION%02d_TSI28A", i);
			Unknown130[i] = Create_Peek(TheFontManager->Get_Style(name, Interface_Mesh()));
		}
		for (i = 0; i < 2; i++) {
			_snprintf(name, sizeof(name), "check%02d", i);
			CheckButtons[i] = Add_Check_Button(i + 10, name, NULL);
		}
		CheckButtons[0]->Set_Checked(!RestrictedStatus);
		CheckButtons[1]->Set_Checked(RestrictedStatus);
		Slider = Add_Slider(0x15, 0);
		Slider->Attach(InterfaceMesh, 0, 0);
		Unknown0B0 = Create_NEW(new StringEntryInterface(Client->As_Space_Client(), 1, 0x14));
		Unknown0B0->One_Time();
		Unknown0B0->ConvertText = true;
		Unknown0B0->Unknown_64A270("Friend Player");
		GadgetClass::Set_Tooltip(Buttons[1], "UI_FRIEND", "ADD_PLAYER");
		GadgetClass::Set_Tooltip(Buttons[2], "UI_FRIEND", "REMOVE_PLAYER");
		GadgetClass::Set_Tooltip(Buttons[3], "UI_FRIEND", "ADD_TARGET");
		GadgetClass::Set_Tooltip(Buttons[4], "UI_FRIEND", "CHAT_WITH");
		GadgetClass::Set_Tooltip(Buttons[7], "UI_FRIEND", "ADD_GROUP");
		Add_Back_Gadget(1, Vector3(0.0f, 0.0f, 0.0f));
	}
}

// The vector's clear() (one layer over erase) with eight dead Unknown0B0.Peek() reads (D272; 8-12 exact, swept; the fewest kept, BD1): the erase 0x592640 out of line as the client; 0x591350 inline (the packet destroyed before 0x591030)
// 0x58FBA0
void FriendsInterface::Activate()
{
	if (!Is_Active()) {
		InterfaceSortScopeClass sort(this);
		ChatPanelUIBase::Activate();
		std::vector<FriendsInfoClass *>::iterator it;
		for (it = PlayersInfo.begin(); it != PlayersInfo.end(); it++) {
			delete *it;
		}
		PlayersInfo.clear(); Unknown0B0.Peek(); Unknown0B0.Peek(); Unknown0B0.Peek(); Unknown0B0.Peek(); Unknown0B0.Peek(); Unknown0B0.Peek(); Unknown0B0.Peek(); Unknown0B0.Peek();	// device (D302): dead-read x8, holds 0x58FBA0 0x5922E0 0x592710 (N36 2026-12-06 measure) (the client's Clear_Players 0x5906C0 in place of the loop and clear() does not stand for them, D10)
		Unknown_590810();
		Top = -1;
		Setup_List_Slider(0);
		Request_Friend_List();


		Enable_Buttons(true);
		if (Buttons[0]) {
			((RenderObjGadgetClass *)Buttons[0])->Unknown_66C360();
		}
	}
}

// 0x58FDD0
void FriendsInterface::Deactivate()
{
	if (Active) {
		Enable_Buttons(false);
		Clear_Players();
		Unknown_590810();
		InterfaceMemberClass::Deactivate();
	}
}

// 0x58FF00
void FriendsInterface::Update_Render()
{
	if (Unknown0AE) {
		Unknown0AE = false;
		Request_Friend_List();
	}
	Update_List_Slider();
	Update_Highlights();
	Unknown_590E50();
	SpaceClientClass *sclient = Client->As_Space_Client();
	SpaceClientClass *space = Client->As_Space_Client();
	ClientObjectClass *target;
	if (!space->Is_In_Space() && space && space->MainView && (target = space->MainView->Get_Target_Object()) != NULL && target->Unknown_6F5A40()) {
		Buttons[3]->Enable(true);
	} else {
		Buttons[3]->Enable(false);
	}
	if (sclient->Is_In_Group()) {
		Buttons[7]->Enable(true);
	} else {
		Buttons[7]->Enable(false);
	}
}

// 0x590020
bool FriendsInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Close();

			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Unknown0B0->Activate();
			Unknown0B0->Unknown_64A2B0("");
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Remove_Selected_Friend();
			return(true);
		case 4:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Add_Target_As_Friend();
			return(true);
		case 5:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Chat_With_Selected();
			return(true);
		case 10:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			CheckButtons[0]->Set_Checked(true);
			CheckButtons[1]->Set_Checked(false);
			if (RestrictedStatus) {
				RestrictedStatus = false;
				int id = Client->PlayerID; Client->Send_Packet(&ClientChatRequestPacketClass(0x1D, id));	// NAME 2 builder: the client's PlayerID
			}
			return(true);
		case 11:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			CheckButtons[0]->Set_Checked(false);
			CheckButtons[1]->Set_Checked(true);
			if (!RestrictedStatus) {
				RestrictedStatus = true;
				int id = Client->PlayerID; Client->Send_Packet(&ClientChatRequestPacketClass(0x1C, id));	// NAME 2 builder: the client's PlayerID
			}
			return(true);
		case 6:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			SortByLocation = false;
			Unknown_5908B0();
			Update_Slots();
			return(true);
		case 7:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			SortByLocation = true;
			Unknown_5908B0();
			Update_Slots();
			return(true);
		case 8:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Unknown_591C30();
			return(true);
		case 13:
		case 14:
		case 15:
		case 16:
		case 17:
		case 18:
		case 19:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Process_Selection(key - 13);
			return(true);
	}
	return(false);
}

// 0x590430
void FriendsInterface::Change_View(UIViewClass *view, bool arg)  // NAME 1 neutral
{
	if (View != view) {
		if (Unknown0B0) {
			Unknown0B0->Change_View(view, false);
		}
		Unknown0AE = true;
		InterfaceMemberClass::Change_View(view, arg);
	}
}

// 0x590480
void FriendsInterface::Setup_List_Slider(int count)	// NAME 5 thunk confirmed; was Set_Slider_Range
{
	Slider->Set_Range((float)count, 7.0f, true);
	Update_List_Slider();
}

// 0x590500
void FriendsInterface::Update_List_Slider()	// NAME 5 thunk confirmed; was Unknown_590500
{
	int top = (int)Slider->Value;
	if (Top != top) {
		Top = top;
		Update_Slots();
	}
	Slider->Unknown_66FD80(false);
}

// 0x590550
void FriendsInterface::Update_Slots()
{
	for (int i = 0; i < 7; i++) {
		unsigned int index = Top + i;
		if (index < PlayersInfo.size()) {
			FriendsInfoClass *info = PlayersInfo[index];
			Unknown114[i]->Change_Text(info->Name.c_str(), 0);
			Unknown130[i]->Change_Text(info->Location.c_str(), 0);
			Unknown0F0[i]->Enable(true);
			if (stricmp(info->Location.c_str(), "offline") == 0) {
				Unknown114[i]->Set_Underline(false);
				Unknown114[i]->Set_Alpha(0.5f);
				Unknown130[i]->Set_Alpha(0.5f);
			} else {
				Unknown114[i]->Set_Underline(true);
				Unknown114[i]->Set_Alpha(1.0f);
				Unknown130[i]->Set_Alpha(1.0f);
			}
		} else {
			Unknown114[i]->Change_Text(" ", 0);
			Unknown130[i]->Change_Text(" ", 0);
			Unknown0F0[i]->Enable(false);
		}
	}
}

// 0x5906C0
void FriendsInterface::Clear_Players()	// NAME 5 thunk confirmed; was Clear_Players_Info
{
	std::vector<FriendsInfoClass *>::iterator it;
	for (it = PlayersInfo.begin(); it != PlayersInfo.end(); it++) {
		delete *it;
	}
	PlayersInfo.erase(PlayersInfo.begin(), PlayersInfo.end());
}

// 0x590810
void FriendsInterface::Unknown_590810()
{
	std::list<FriendsInfoClass *>::iterator it;
	for (it = Unknown0C4.begin(); it != Unknown0C4.end(); ++it) {
		delete *it;
	}
	Unknown0C4.clear();
}

// 0x5908B0
void FriendsInterface::Unknown_5908B0()
{
	Clear_Players();

	for (std::list<FriendsInfoClass *>::iterator node = Unknown0C4.begin(); node != Unknown0C4.end(); node++) {
		FriendsInfoClass *info = *node;
		std::vector<FriendsInfoClass *>::iterator pos;
		for (pos = PlayersInfo.begin(); pos != PlayersInfo.end(); pos++) {
			FriendsInfoClass *other = *pos;
			int result;
			if (SortByLocation) {
				if (stricmp(info->Location.c_str(), "offline") == 0 && stricmp(other->Location.c_str(), "offline") != 0) {
					continue;
				}
				result = wcscoll((const wchar_t *)info->Location.c_str(), (const wchar_t *)other->Location.c_str());
				if (result < 0) {
					break;
				}
				if (result == 0 && (result = wcscoll((const wchar_t *)info->Name.c_str(), (const wchar_t *)other->Name.c_str())) < 0) {
					break;
				}
			} else {
				if ((result = wcscoll((const wchar_t *)info->Name.c_str(), (const wchar_t *)other->Name.c_str())) < 0) {
					break;
				}
			}
		}
		PlayersInfo.insert(pos, new FriendsInfoClass(info->Name, info->Location));
	}

	Top = -1;
	Setup_List_Slider(PlayersInfo.size());
	Selection = -1;
	Buttons[2]->Enable(false);
	Buttons[4]->Enable(false);
}

// 0x590C70
void FriendsInterface::Update_Highlights()	// NAME 5 thunk confirmed; was Unknown_590C70
{
	float x;
	float y;
	Unknown_42ECF0(&x, &y);
	for (int i = 0; i < 7; i++) {
		int selected = (Top + i == Selection);
		if (Unknown0F0[i]->Is_Over(x, y) || selected) {
			Unknown114[i]->Set_Has_Focus(true);
			Unknown114[i]->Set_Alpha(1.0f);
			if (selected) {
				Unknown130[i]->Set_Has_Focus(true);
				Unknown130[i]->Set_Alpha(1.0f);
			}
		} else {
			Unknown114[i]->Set_Has_Focus(false);
			Unknown130[i]->Set_Has_Focus(false);
			if (stricmp(Unknown130[i]->Unknown_6D87D0(), "offline") == 0) {
				Unknown114[i]->Set_Alpha(0.5f);
				Unknown130[i]->Set_Alpha(0.5f);
			}
		}
	}
}


// 0x590DB0
void FriendsInterface::Process_Selection(int index)	// NAME 5 thunk confirmed; was Unknown_590DB0
{
	if (index >= 0 && index < 7) {
		int size = PlayersInfo.size();
		if (Top + index < size) {
			int selection = Top + index;
			if (Selection == selection && Unknown0F0[index]->Is_Double_Clicked())
				Chat_With_Selected();
			else {
				Selection = selection;
				Buttons[2]->Enable(true);
				Buttons[4]->Enable(true);
			}
		}
	}
}


// 0x590E50
void FriendsInterface::Unknown_590E50()
{
	if (Unknown0B0.Peek() != NULL && Unknown0B0->Is_Active()) {
		int state = Unknown0B0->Unknown_64A220();
		if (state) {
			int length;
			if (state == 2 && (length = strlen(Unknown0B0->Unknown_64A240())) != 0) {
				int id = Client->PlayerID;	// NAME 2 builder: the client's PlayerID
	ClientChatRequestPacketClass packet(8, id);
				packet.Unknown14 = std::string(Unknown0B0->Unknown_64A240());
				Client->Send_Packet(&packet);
			}
			Unknown0B0->Deactivate();
		}
	}
}

// 0x591030
void FriendsInterface::Enable_Buttons(bool on)	// NAME 5 thunk confirmed; was Set_Buttons_Enabled
{
	int i;
	for (i = 0; i < 8; i++) {
		if (Buttons[i]) {
			Buttons[i]->Enable(on);
		}
	}
	for (i = 0; i < 7; i++) {
		if (Unknown0F0[i]) {
			Unknown0F0[i]->Enable(on);
		}
	}
	if (on && Selection < 0) {
		Buttons[2]->Enable(false);
		Buttons[4]->Enable(false);
	}
}







































































































// 0x5910D0
void FriendsInterface::Remove_Selected_Friend()
{
	int list_size = PlayersInfo.size();
	FAIL_IF(Selection < 0 || Selection >= list_size) return;
	FriendsInfoClass *info = PlayersInfo[Selection];
	int id = Client->PlayerID;	// NAME 2 builder: the client's PlayerID
	ClientChatRequestPacketClass packet(9, id);
	packet.Unknown14 = std::string(info->Name.c_str());
	Client->Send_Packet(&packet);
}

// 0x591350
void FriendsInterface::Request_Friend_List()
{
	int id = Client->PlayerID;	// NAME 2 builder: the client's PlayerID
	ClientChatRequestPacketClass packet(0x18, id);
	Client->Send_Packet(&packet);
}



// Both iterators declared first and set in the for's init (the client's names iterator in edi, the location at a stacked offset); ++it in 0x590810 keeps its list ++ inline
// 0x5913E0
void FriendsInterface::Unknown_5913E0(std::vector<std::string> names, std::vector<std::string> locations)  // NAME 1 neutral
{
	int player_list_size = names.size();
	int location_list_size = locations.size();
	FAIL_IF(player_list_size != location_list_size) return;
	Unknown_590810(); std::vector<std::string>::iterator it, loc;
	for (it = names.begin(), loc = locations.begin(); it != names.end(); ++it, ++loc) {
		Unknown0C4.push_back(new FriendsInfoClass(*it, *loc));
	}
	Unknown_5908B0();
	Update_Slots();
	Enable_Buttons(true);
}

// 0x5916B0
void FriendsInterface::Add_Friend(std::string name, std::string location)
{
	Unknown0C4.push_back(new FriendsInfoClass(name, location));
	Unknown_5908B0();
	Update_Slots();
}

// 0x591880
void FriendsInterface::Remove_Player(std::string name)
{
	for (std::list<FriendsInfoClass *>::iterator it = Unknown0C4.begin(); it != Unknown0C4.end(); it++) {
		FriendsInfoClass *info = *it;
		if (strcmp(info->Name.c_str(), name.c_str()) == 0) {
			delete info;
			Unknown0C4.erase(it);
			break;
		}
	}
	Unknown_5908B0();
	Update_Slots();
}

// 0x591A30
void FriendsInterface::Add_Target_As_Friend()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	ClientObjectClass *target;
	if (!sclient->Is_In_Space() && sclient && sclient->MainView && (target = sclient->MainView->Get_Target_Object()) != NULL && target->Unknown_6F5A40()) {
		// (the packet sent through InterfaceMemberClass's inline Get_Client(): with the id read through Get_Unknown1138() it keeps the name's _Tidy(false) out of line, as in the client; D10, in place of a dead PlayersInfo.size())
		std::string name;
		target->Get_Name(name);
		int id = Client->Get_Unknown1138();	// NAME 2 builder: the player id the request packet carries
		ClientChatRequestPacketClass packet(8, id);
		packet.Unknown14 = std::string(name.c_str());
		Get_Client()->Send_Packet(&packet);
	}
}

#include "..\shared\auxdata\auxdata.h"
#include "..\shared\auxdata\aux_group.h"				// (after auxdata.h: its Type_Name(int) for kv_pair.h, C2665 without)

// 0x591C30's lookup through auxdata.h's Find_Valid and its id through client.h's Get_Unknown1138() (BD1: the client's inline cuts, the find 0x5927E0 out of line,
// without the invented one-level find and its dead read); the member's name read through delta_string.h's inline Get() keeps the name's _Eos out of line as in the client (NX7: it stands for the dead PlayersInfo.size() the loop held it with, D272)

// 0x591C30
void FriendsInterface::Unknown_591C30()
{
	AuxDataClass *aux = (AuxDataClass *)Client->As_Space_Client()->AuxData;	// NAME 2 builder: the space client's AuxData, the player root

	const DeltaGroupContainer *group = Find_Valid<DeltaGroupContainer>(aux, "GroupInfo");	// NAME 2 builder: the player's GroupInfo aux field, when set
	if (group) {
		for (int i = 0; i < 5; i++) {
			DeltaGroupMember *member = (DeltaGroupMember *)group->Members.Items[i];	// NAME 2 builder
			std::string name(member->Name.Get());	// NAME 2 builder: the group member's name

			if (name.length()) {
				int id = Client->Get_Unknown1138();	// NAME 2 builder: the player id the request packet carries
				ClientChatRequestPacketClass packet(8, id);
				packet.Unknown14 = std::string(name.c_str());
				Client->Send_Packet(&packet);
			}
		}
	}
}
























// 0x591EE0
void FriendsInterface::Chat_With_Selected()
{
	FAIL_IF(Selection < 0 || Selection >= (int)PlayersInfo.size()) return;

	SpaceClientClass *sclient = Client->As_Space_Client();
	FAIL_IF(!sclient) return;

	ChatPanelInterface *cpanel = sclient->ChatPanel.Peek();
	FAIL_IF(!cpanel) return;


	FriendsInfoClass *friend_info = PlayersInfo[Selection];
	FAIL_IF(!friend_info) return;
	if (strcmp(friend_info->Location.c_str(), "offline") == 0) {
		sclient->Unknown_74D990(0x11, "Friend not online.", 0);
		return;
	}
	cpanel->Unknown_5658B0(friend_info->Name.c_str());
	sclient->Unknown_744E70(true);
	cpanel->Bring_To_Front();
}

// 0x592090
void FriendsInterface::Unknown_592090()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	SpaceClientClass *space = Client->As_Space_Client();
	ClientObjectClass *target;
	if (!space->Is_In_Space() && space && space->MainView && (target = space->MainView->Get_Target_Object()) != NULL && target->Unknown_6F5A40()) {
		Buttons[3]->Enable(true);
	} else {
		Buttons[3]->Enable(false);
	}
	if (sclient->Is_In_Group()) {
		Buttons[7]->Enable(true);
	} else {
		Buttons[7]->Enable(false);
	}
}

// 0x592150
ClientObjectClass *FriendsInterface::Get_Target_Player()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	if (sclient->Is_In_Space()) {
		return(NULL);
	}
	ClientObjectClass *target = NULL;
	if (sclient && sclient->MainView) {
		target = sclient->MainView->Get_Target_Object();
		if (target == NULL || !target->Unknown_6F5A40()) {
			return(NULL);
		}
	}
	return(target);
}
