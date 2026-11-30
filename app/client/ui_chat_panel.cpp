// Earth & Beyond client (reconstruction): app\Client\ui_chat_panel.cpp. Notes at the end of the file.
#include "..\shared\auxdata\permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <list>
#include "ui_chat_panel.h"
#include "client.h"
#include "..\audio\soundlib.h"
#include "rendobj.h"
#include "option.h"
#include "..\packets\pkclientchat.h"
#include "texture.h"
#include "..\shared\g_assert.h"
#include "control_keys_manager.h"
#include "fontmanager.h"	// FontSys, FontManagerClass (0xBE67C4) and fontdatabase.h's FontStringFilesClass (0xBE67BC)
#include "..\shared\auth_product.h"






extern FontManagerClass *TheFontManager;	// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: neutral (D10)

// What the avatar pip's +0x2C holds (a render object), as far as 0x563C50 reads it
class AvatarClass : public RenderObjClass  // NAME 5: thunk order A, binary.md 5.11; avatar.h's (avatar_pip.h's +0x2C), as far as this file uses it
{
public:
	void Unknown_77E3D0(int arg); void Unknown_781760(const char *text); class ChatStreamClass *Get_Chat_Stream();	// 0x77E3D0 (avatar.cpp; 0x563910 passes 1 or 2); 0x781760, 0x7817E0 (avatar.h's: 0x569A00's emotes)  // NAME 3 agree qwen+sonnet [arg 1 neutral, text 1 neutral]; was Unknown_7817E0: neutral
	struct UnknownF8Struct { char Unknown00[0x18]; int Gender; char Unknown1C[0xD4 - 0x1C]; char Name[0x10C - 0xD4]; };	// NAME 1: neutral (D10): +0xD4 the name 0x563910 copies; +0x18 AvatarDescriptionClass's Gender (0x5689D0, 0x569A00)  // NAME 2 [Gender]: avatar_desc.h's
	UnknownF8Struct *Get_UnknownF8() { return(&UnknownF8); }	// NAME 1: neutral (D10): the client tests the address

	char Unknown_Pad[0xF8 - sizeof(RenderObjClass)];
	UnknownF8Struct UnknownF8;							// +0xF8
	int Unknown204;										// +0x204 (0x563C50: 0 hides the pip)
};

#include "avatar_pip.h"	// AvatarPipClass: the panel's +0x110 (0x7E36B0, 0x7E3A20, 0x7E4350; 0x563C50 tests its +0x2C's +0x204)











// The client at InterfaceClass +0x40, as this file calls it
class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();					// +0x18 (ClientClass::As_Space_Client; SpaceClientClass's returns itself)  // NAME 2 builder: ui_manu.cpp's FAIL_IF's
};

// local_interface_sort.cpp's sort object (8 bytes; as ui_cpit.cpp declares it)
#include "local_interface_sort.h"	// InterfaceSortScopeClass (0x541980 / 0x6E18B0)
#include <time.h>
#include "rawfile.h"	// RawFileClass: 0x563760's chat.log (the function-local static 0xBE5B48)
#include "unknown_67d430.h"	// ChatHistoryClass: the history at +0x13C (0x563760 adds to it)





#include "unknown_56e170.h"	// UIChatReplyListClass: the reply list at the panel's +0x1E8 (0x56E2A0, 0x56EED0, 0x56EFB0)







#include "..\..\ww3d2\ww3d.h"	// WW3D::Get_Frame_Time / Get_Sync_Time (0xBFAE3C / 0xBFAE40: WW3D::SyncTime / PreviousSyncTime, written by WW3D::Sync 0x918200, read inline)
bool Unknown_42EC60(int key, int b);						// 0x42EC60 (cdecl): *0xBDAA70's slot +0x0C (0x567760: 1, 0 and 2, 0)  // NAME 1 [a, b]: what 0x567760 passes
extern char *Unknown_BA8C20, *Unknown_BA8C24, *Unknown_BA8C28, *Unknown_BA8C2C, *Unknown_BA8C30, *Unknown_BA8C34, *Unknown_BA8C38, *Unknown_BA8C3C, *Unknown_BA8C40, *Unknown_BA8C44, *Unknown_BA8C48, *Unknown_BA8C4C, *Unknown_BA8C50;	// ui_option_channel.cpp's view of the chat channels' names (.data 0xBA8C20-0xBA8C50: General .. Enforcers)  // NAME 1: neutral (D10)
// The chat channels the panel offers (0xB7C530: name, option, the destination's number as text), NULL-ended
struct ChatChannelStruct	// NAME 1: neutral (D10)
{
	const char *Name;									// NAME 2: what it holds
	const char *OptionName;									// NAME 3 agree qwen+sonnet; was Option: the option tested (OptionManagerClass::Get_Bool)
	const char *Number;									// NAME 2: what 0x565390 passes to atoi
};
static ChatChannelStruct ChatChannelTable[18] = {	// NAME 3 agree qwen+sonnet; was Unknown_B7C530: neutral (D10): 17 entries and a NULL one (0x56B700 walks to 0xB7C5FC); entries 4-17 by the initialiser 0x568700 (the channels' names from 0xBA8C20, each "5")
	{ "Broadcast", "Channel_Broadcast", "0" },
	{ "Local", "Channel_Local", "1" },
	{ "Guild", "Channel_Guild", "2" },
	{ "Group", "Channel_Group", "3" },
	{ Unknown_BA8C20, "Channel_General", "5" }, { Unknown_BA8C24, "Channel_OOC", "5" }, { Unknown_BA8C28, "Channel_Market", "5" }, { Unknown_BA8C2C, "Channel_Newbie", "5" }, { Unknown_BA8C30, "Channel_Terran", "5" }, { Unknown_BA8C34, "Channel_Jenquai", "5" }, { Unknown_BA8C38, "Channel_Progen", "5" }, { Unknown_BA8C3C, "Channel_Explorers", "5" }, { Unknown_BA8C40, "Channel_Warriors", "5" }, { Unknown_BA8C44, "Channel_Traders", "5" }, { Unknown_BA8C48, "Channel_Sentinels", "5" }, { Unknown_BA8C4C, "Channel_Defenders", "5" }, { Unknown_BA8C50, "Channel_Enforcers", "5" },
	{ NULL, NULL, NULL } };
// What the +0xF8 window's events carry (an empty type: 0x5685C0 passes one to name the handler)
#include "ui_option_font.h"	// OptionFontInterface (0x5CC350, 0x138 bytes: request 12, 0x56C7E0) and OptionFontInterfaceEvent (the +0xF8 window's event)




















// The chat window's prompts by destination (0xB7C2B8)
static const char *ChatPrompts[] = { "Broadcast:", "Local:", "To Guild:", "To Group", "To Radio:", "To ", "Secure:", "Secure:", "Secure:", "Reply:" };	// NAME 3 agree qwen+sonnet; was Unknown_B7C2B8: neutral (D10)

// The chat window's icons by kind (0xB7C2E0)
static const char *ChatWindowIcons[] = { NULL, "if_chat.tga", "if_chat02.tga", "if_chat03.tga" };	// NAME 3 agree qwen+sonnet; was Unknown_B7C2E0: neutral (D10)

// The asset manager (*0xBFAEE0)
#include "assetmgr.h"	// WW3DAssetManager: 0xBFAEE0 is WW3DAssetManager::TheInstance (its constructor 0x91C2C0 stores it)

// The combos' items (0xB7C2F4 'b00' .. 0xB7C344 'b03': NULL-ended), the ship's emotes (0xB7C358: name, command) and the avatar's (0xB7C398: by gender, then the command)
static const char *ChatComboItems[] = { "Set Channels", "Set Messages", "Ignore List", "Reply List", "Private Channel", "---------------------", "-send to:-", NULL };	// NAME 3 agree qwen+sonnet; was Unknown_B7C2F4: neutral (D10)
static const char *GroupMenuItems[] = { "Find / Leave", "Friends List", "Guild Info", NULL };	// NAME 3 agree qwen+sonnet; was Unknown_B7C314: neutral (D10)
static const char *OptionsMenuItems[] = { "Camera", "Control", "Interface", "Graphics", "Sound", "Chat Font", "Credits", NULL };	// NAME 3 agree qwen+sonnet; was Unknown_B7C324: neutral (D10)
static const char *HelpMenuItems[] = { "Commands", "Get Help", "Self Help", "Captain's Log", NULL };	// NAME 3 agree qwen+sonnet; was Unknown_B7C344: neutral (D10)
static const char *ShipEmoteTable[][2] = { { "Loop", "/loop" }, { "Dive", "/dive" }, { "Barrel Left", "/leftroll" }, { "Barrel Right", "/rightroll" }, { "Spin Left", "/leftspin" }, { "Spin Right", "/rightspin" }, { "Wing Wave", "/wave" }, { NULL, NULL } };	// NAME 3 agree qwen+sonnet; was Unknown_B7C358: neutral (D10)
static const char *AvatarEmoteTable[][3] = { { "Agree", "Agree", "/agree" }, { "Bored", "Bored", "/bored" }, { "Bow", "Bow", "/bow" }, { "Celebrate", "Celebrate", "/celebrate" }, { "Chuckle", "Chuckle", "/chuckle" }, { "Clap", "Clap", "/clap" }, { "Crash", "Crash", "/crash" }, { "Crazy", "Crazy", "/crazy" }, { "Give", "Give", "/give" }, { "No", "No", "/no" }, { "No Way!", "No Way!", "/noway" }, { "Point", "Point", "/point" }, { "Rude", "Rude", "/rude" }, { "Shocked", "Shocked", "/shocked" }, { "Shoot", "Shoot", "/shoot" }, { "Shrug", "Shrug", "/shrug" }, { "Sick", "Sick", "/sick" }, { "Sleep", "Sleep", "/sleep" }, { "Smash", "Smash", "/smash" }, { "Take", "Take", "/take" }, { "Threaten", "Threaten", "/threaten" }, { "Thumbs", "Thumbs", "/thumbs" }, { "Wave", "Wave", "/handwave" }, { "Mime", "Mime", "/mime" }, { "Disco", "Disco", "/disco" }, { "Robot", "Robot", "/robot" }, { "Drunk", "Drunk", "/drunk" }, { "Drink", "Drink", "/drink" }, { "Sneak", "Sneak", "/sneak" }, { "Salute", "Salute", "/salute" }, { "Doh", "Flip", "/gender1" }, { "Judo", "Pirouette", "/gender2" }, { "Moonwalk", "Rumpshake", "/gender3" }, { NULL, NULL, NULL } };	// NAME 3 agree qwen+sonnet; was Unknown_B7C398: neutral (D10)

extern unsigned int Unknown_BE5F34;						// gadget.cpp's: the key modifiers (0x70 for slot +0x68's key 3)

// The windows the panel opens (slot +0x68's key 16 'Online Manual', 0x565F80's requests), each over the window base
#include "ui_popup_browser.h"	// UIPopupBrowserClass (0x5DAE90, 0xCC bytes: request 11 'Credits', key 16 'Online Manual')





#include "ui_option_main.h"	// UIOptionMainClass (0x5CE240, 0xC0 bytes: request 1)
#include "ui_option_quit.h"	// UIOptionQuitClass (0x5CE700, 0xB8 bytes: request 2)
#include "ui_option_check.h"	// UIOptionCheckClass (0x5C9910, 0xE4 bytes: requests 3, 4)
#include "ui_option_slider.h"	// UIOptionSliderClass (0x5CEDD0, 0xE4 bytes: requests 5-7)
#include "ui_option_control_keys.h"	// UIOptionControlKeysClass (0x5CA010, 0x1B0 bytes: request 8)
#include "ui_option_account.h"	// UIOptionAccountClass (0x5C8870, 0xAC bytes: requests 9, 10)

#include "ui_radio_main.h"	// UIRadioMainClass (0x5E9410, 0xC4 bytes: 0x566AF0's requests 1, 2, 5, 8: a state and a channel)
#include "ui_radio_join.h"	// UIRadioJoinClass (0x5EAB40, 0xBC bytes: requests 3, 4)
#include "ui_radio_entry.h"	// UIRadioEntryClass (0x5E6290, 0xC4 bytes: requests 6, 7, 9)
#include "ui_radio_admin.h"	// UIRadioAdminClass (0x5E4160, 0x11C bytes: request 10, kept at +0xE8 too)

// pdaint.cpp's PDA (SpaceClientClass +0x1284), as far as 0x565F80 calls it


// gadget.cpp's gadget and the panel's buttons (ChatPanelUIBase::Add_Button's, 0x56D510: gd_uimesh.h's
// ButtonGadgetClass; the model at +0x30 is gd_robj.h's RObj)
#include "gadget.h"
#include "gd_uimesh.h"



















RefCountPtr<RenderObjClass> Unknown_497300(RenderObjClass *robj);	// 0x497300 (cdecl): slot +0x58 hands the result to the pip  // NAME 3 agree qwen+sonnet [robj]: neutral
// 0x65EFB0 is GadgetClass::Set_Tooltip (variadic as gadget.h declares it)


class ChatGadgetClass { public: ChatGadgetClass(LineDisplayClientClass *client); char Unknown00[0x80]; };	// 0x65BFD0 (chatgadg.h, 0x80 bytes, slot +0x54)
#include "assetmgr.h"




// @0x561DD0
// 0x561DD0
ChatPanelInterface::ChatPanelInterface(SpaceClientClass *client) :
	ChatPanelUIBase(client),
	UnknownD8(NULL),
	UnknownDC(NULL),
	UnknownE0(NULL),
	UnknownE4(NULL),
	UnknownE8(NULL),
	UnknownEC(NULL),
	UnknownF4(false),
	UnknownFC(0),
	Unknown100(0),
	Unknown108(0),
	Unknown10C(false),
	Unknown10D(false),
	AvatarPip(NULL),
	Unknown118(0),
	Unknown11C(0),
	Unknown120(true),
	Unknown134(0),
	ChatHistory(0),
	ChatGadget(0),
	DefaultChannel(0),
	Unknown148(0),
	Unknown14C(6),
	Unknown150(0),
	Unknown154(false),
	Unknown1D8(""),
	ReplyListMode(0),
	Unknown1F0(false),
	Unknown1F4(""),
	Unknown204(""),
	PrivateChannelName(""),
	Unknown224(false),
	RequestPending(false),
	ChatRequestsSent(false),
	CurrentChannelName(""),
	Unknown248(""),
	LagFlag(false),
	Unknown260(0.0f),
	MessageShown(false),
	Unknown265(false),
	Unknown266(false),
	Unknown267(false)
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(Combos, 0, sizeof(Combos));
	int i;
	for (i = 0; i < 3; i++) {
		Unknown158[i] = "";
	}
	for (i = 0; i < 5; i++) {
		ReplyNames[i] = "";
	}
}


// The windows 0x569A00 opens from the combos (each over the window base; stored at +0xF8)
#include "ui_option_channel.h"	// UIOptionChannelClass (0x5C8DB0, 0x104 bytes: 'Set Channels')
#include "ui_playeropt.h"	// UIPlayerOptClass (0x5D8C40, 0x114 bytes: 'Ignore List', kept at +0xD8)
#include "ui_groupopt.h"	// UIGroupOptClass (0x59AD10, 0xD4 bytes: 'Find / Leave')
#include "ui_friends.h"	// UIFriendsClass (0x58F210, 0x14C bytes: 'Friends List', kept at +0xDC)
#include "ui_guild.h"	// UIGuildClass (0x819420, 0x190 bytes: 'Guild Info', kept at +0xE0)
#include "ui_commands.h"	// UICommandsClass (0x57BAD0, 0xFC bytes: 'Commands')
#include "ui_petition.h"	// UIPetitionClass (0x5D33B0, 0xCC bytes: 'Get Help')
class UILogClass : public ChatPanelUIBase { public: UILogClass(SpaceClientClass *client); char Unknown0A0[0xCC - 0xA0]; };	// ui_log.cpp's log book (0x5AAE40, 0xCC bytes: 'Captain's Log'; declared in ui_log.cpp, no header)	// NAME 3 agree qwen+sonnet [client]
#include "..\packets\pkchatstream.h"	// AvatarEmotePacketClass (0x87DEC0: the avatar's emotes)
#include "camera_manager.h"	// CameraManagerClass (SClient +0x12A8; 0x79B600 before the ship's emotes)
// (4 dead size() reads send _Eos out of line; the combo through 0x568910 and the chat window through 0x56C6A0 inlined give 0x56CC30, Remove 0x56CE40 and ChatInt=NULL 0x56CD50 out of line; the deletes' own null tests)
// @0x562440
// 0x562410 / 0x562440
ChatPanelInterface::~ChatPanelInterface()
{
	ChannelList.clear();
	Unknown_568910();
	if (LagLight) {
		if (InterfaceMesh) {
			InterfaceMesh->Remove_Sub_Object(LagLight.Peek());
		}
		LagLight->Remove();
		LagLight = NULL;
	}
	for (int i = 0; i < NUM_COMBO; i++) {
		Combos[i] = NULL;
	}
	delete AvatarPip;
	AvatarPip = NULL;


	Unknown_56C6A0();




	Unknown114 = NULL;
	delete (ChatHistoryClass *)ChatHistory;
	ChatHistory = 0;


	AvatarName.erase();
	if (ReplyList) ReplyList = NULL;
	GadgetClass::Destroy((GadgetClass *)ChatGadget);
	ChatGadget = 0; AvatarName.size(); AvatarName.size(); AvatarName.size(); AvatarName.size();
}























































































































































// The loop runs i = 1..6 over the tables at [i - 1] (the client's three induction variables); the two dead Unknown1F4.size() reads send string::assign 0x562D8E out of line (D272)
// @0x5629E0
// 0x5629E0
void ChatPanelInterface::Unknown_54()
{
	static const char *const buttons[6] = { "RESIZE_MAX00", "RESIZE_MIN00", "GIZMO_EXPAND", "B05", "AVATAR_THEM", "FRAME_DETAIL_MI" };	// 0xB7C284
	static const char *const texts[6] = { NULL, NULL, NULL, "message_TSI05B", NULL, NULL };	// 0xB7C268
	static const char *const tips[6] = { "RESIZE_MAX", "RESIZE_MIN", "GIZMO_EXPAND", NULL, "AVATAR_THEM", "AVATAR_THEM" };	// 0xB7C2A0
	if (!Load_Interface_Mesh("tsi05b", "fa_tsi05b.ini")) {
		return;
	}
	Unknown114 = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("cockpit"));
	Unknown114->Set_Hidden(1);
	LagLight = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("connect_break"));
	if (LagLight) {
		InterfaceMesh->Add_Sub_Object_To_Bone(LagLight.Peek(), "frame_detail");
	}
	LagFlag = false;
	Unknown260 = 0.0f;
	if (LagLight) {
		LagLight->Set_Hidden(1);
	}
	for (int i = 1; i < 7; i++) {
		Buttons[i] = Add_Button(i, buttons[i - 1], texts[i - 1]);
		if (tips[i - 1]) {
			GadgetClass::Set_Tooltip(Buttons[i], "UI_CHAT_PANEL", tips[i - 1]);
		}
		if (Buttons[i]->Unknown34) {
			Buttons[i]->Unknown34->Get_Sort_Level();
		}
	}
	if (Buttons[6] && Buttons[5]) {
		Buttons[6]->Unknown_65FFC0(-1, Buttons[5]);
		if (Buttons[1]) Buttons[1]->Unknown_65FFC0(-1, Buttons[6]);
		if (Buttons[2]) Buttons[2]->Unknown_65FFC0(-1, Buttons[6]);
	}
	Show_Message_Button(false, NULL);
	ReplyList = Create_Get((InterfaceClass *)new UIChatReplyListClass(Client->As_Space_Client()));
	ReplyList->Unknown_54();
	AvatarPip = new AvatarPipClass;
	Show_Avatar_Name(false);
	ChatHistory = (int)new ChatHistoryClass(200);
	ChatGadget = (int)new ChatGadgetClass(Client);
	Unknown_56C0C0();
	DefaultChannel = OptionManagerClass::Instance->Get_Int("Chat_Default_Channel");
	Unknown1F4 = OptionManagerClass::Instance->Get_String("Channel_Label");
	Unknown_5689D0(0);
	Unknown_5689D0(1);
	Unknown_5689D0(2);
	Unknown_5689D0(3);
	Unknown_5689D0(4);
	ActiveCombo = NULL;
	Initialize(); Unknown1F4.size(); Unknown1F4.size();
}

// 0x562F50
void ChatPanelInterface::Activate()
{
	InterfaceSortScopeClass sort(this);
	AvatarPip->Unknown_7E36B0(Client->As_Space_Client(), Unknown_497300(Buttons[5]->Peek_Render_Obj()), 0);
	ChatInt->Activate();
	ChatPanelUIBase::Activate();
	UIViewClass *view = View;
	ReplyList->Unknown_7C(view, 0);
}

// 0x563060
void ChatPanelInterface::Deactivate()
{
	if (ActiveCombo) ActiveCombo = NULL;
	ChatInt->Deactivate();
	InterfaceClass::Deactivate();
}


// 0x5630B0
void ChatPanelInterface::Unknown_60()
{
	Unknown_566AF0();
	Unknown_565F80();
	Unknown_567760();
	Unknown_563C50();
	if (ChatInt->Closed) Unknown_56C0C0();
	for (int i = 0; i < NUM_COMBO; i++) {
		Combos[i]->Unknown_60();
	}
	if (!ChatRequestsSent) {
		Send_Chat_Requests();
		ChatRequestsSent = true;
	}
	if (LagFlag) {
		Unknown260 += (float)(WW3D::Get_Frame_Time()) * 0.001f;
		if (Unknown260 > 0.5f) {
			Unknown260 -= 0.5f;
			if (LagLight) LagLight->Set_Hidden(!LagLight->Is_Hidden());
		}
	}
	bool changed = false;
	SpaceClientClass *sclient = Client->As_Space_Client();
	if (Unknown265 != sclient->Is_In_Group()) {
		Unknown265 = sclient->Is_In_Group();
		changed = true;
	}
	if (Unknown266 != sclient->Unknown_728300()) {
		Unknown266 = sclient->Unknown_728300();
		changed = true;
	}
	if (changed) Unknown_5689D0(0);
}


// 0x563260
void ChatPanelInterface::Unknown_64() {}

// 0x5698F0's NULL assignment goes through the uncalled 0x568910 (RefCountPtr's operator=(NULL) 0x56CC30 out of line as the client's) and case 16 reads the browser flag through Get_Unknown34() (al, as the client)
// 0x563280
bool ChatPanelInterface::Process_Input(int key)
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	bool modifier = (Unknown_BE5F34 & 0x70) != 0;
	switch (key) {
		case 1:
			Unknown_564030(true);
			return(true);
		case 2:
			Unknown_564030(false);
			return(true);
		case 3:
			if (modifier) {
				if (ChatInt) {
					ChatInt->Unknown_A8();
					return(true);
				}
			} else {
				Unknown_56C0C0();
			}
			return(true);
		case 4:
			sclient->Unknown_750800();
			if (Buttons[4]) Buttons[4]->Enable(false);
			return(true);
		case 5:
		case 6:
			Unknown_56BEF0();
			return(true);
		case 16:
			if (!Unknown_7CA2D0()->Get_Unknown34()) {
				Unknown_5685C0();
				UnknownF8 = Create_Get((ChatPanelUIBase *)new PopupBrowserInterface(Client->As_Space_Client(), 6, "Online Manual", 0));
				UnknownF8->Unknown_54();
				UnknownF8->Unknown_7C(View, 1);
				UnknownEC = UnknownF8.Peek();
			}
			return(true);
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			Unknown_5698F0(key);
			return(true);
		case 15:
			SoundLibrary::Play_2D_Sound("TextClick03.wav", 2);
			Unknown_569A00();
			if (ActiveCombo) ActiveCombo = NULL;
			return(true);
	}
	return(false);
}
// 0x563620
void ChatPanelInterface::Unknown_7C(UIViewClass *view, bool arg)
{
	if (View != view) {
		InterfaceSortScopeClass sort(this);
		InterfaceClass::Unknown_7C(view, arg);
		if (UnknownF0) UnknownF0->Unknown_7C(view, 0);
		if (ChatInt) ChatInt->Unknown_7C(view, 1);
		if (UnknownF8) UnknownF8->Unknown_7C(view, 0);
		if (OptionsWindow) OptionsWindow->Unknown_7C(view, 0);
		if (ReplyList) ReplyList->Unknown_7C(view, 0);
		Unknown_5689D0(4);
		for (int i = 0; i < NUM_COMBO; i++) {
			Combos[i]->Close_Drop_Down();
			Combos[i]->Unknown_7C(view, 1);
		}
	}
}
// 0x5638E0
bool ChatPanelInterface::Unknown_5638E0(int key)
{
	if (!ChatInt) return(false);
	return(ChatInt->Unknown_B8(key));
}
// (exact: the second branch's name copy inlines assign with _Grow out of line, as the client)
// 0x563910
void ChatPanelInterface::Unknown_563910(unsigned id, bool flag)
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	if (sclient->Unknown_744B60()) return;
	InterfaceSortScopeClass sort(this);
	ClientObjectClass *target = sclient->MainView->Get_Target_Object();
	ClientObjectClass *co = sclient->Find_Object(id);
	if (!co) {
		Unknown118 = 0;
		Unknown11C = 0;
	} else if (target == co || flag) {
		if (Unknown118 != id) {
			Unknown118 = id;
			AvatarPip->Unknown_7E4350();
			AvatarPip->Update_Avatar(0, Unknown118, 0);
		}
		Unknown11C = id;
		RefCountPtr<AvatarClass> avatar = AvatarPip->Unknown02C;
		if (avatar) {
			avatar->Unknown_77E3D0(1);
			if (avatar->Get_UnknownF8()) AvatarName = avatar->Get_UnknownF8()->Name;
		}
		Unknown_564030(Unknown120);
		Unknown267 = false;
	} else {
		if (Unknown118 != id) {
			Unknown118 = id;
			if (Unknown11C) AvatarPip->Unknown_7E4350();
			AvatarPip->Update_Avatar(0, Unknown118, 0);
			RefCountPtr<AvatarClass> avatar = AvatarPip->Unknown02C;
			if (avatar) {
				avatar->Unknown_77E3D0(2);
				if (avatar->Get_UnknownF8()) AvatarName = avatar->Get_UnknownF8()->Name;
			}
			Unknown_564030(Unknown120);
		}
	}
}

// 0x563C50
void ChatPanelInterface::Unknown_563C50()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	RefCountPtr<AvatarClass> object = AvatarPip->Unknown02C;
	if (Unknown118) {
		if (!sclient->Find_Object(Unknown118) || (object && !object->Unknown204)) {
			AvatarPip->Unknown_7E4350();
			Unknown114->Set_Hidden(1);
			if (Unknown118 == Unknown11C) {
				Unknown118 = 0;
				Unknown11C = 0;
			} else {
				Unknown118 = Unknown11C;
			}
		}
	}
	if (Unknown118 != 0) {
		if (Unknown120) AvatarPip->Update_Avatar(0, Unknown118, 0);
		if (!Unknown267) Show_Avatar_Name(true);
	} else {
		if (Unknown267) Show_Avatar_Name(false);
	}
}

// 0x563DC0
void ChatPanelInterface::Show_Avatar_Name(bool on)
{
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("avatar_name_TSI05B", Interface_Mesh()));
	FAIL_IF(!font) return;
	if (on) {
		if (strcmp(AvatarName.c_str(), font->Unknown_6D87D0()) != 0) font->Change_Text(AvatarName.c_str(), 0);
		if (Unknown120) {
			Unknown_564150(true);
			Unknown_564400(false);
		} else {
			Unknown_564150(false);
			Unknown_564400(true);
		}
		Unknown267 = true;
	} else {
		font->Change_Text("", 0);
		AvatarPip->Unknown_7E4350();
		Unknown114->Set_Hidden(true);
		Unknown_564150(false);
		Unknown_564400(false);
		Buttons[5]->Set_Unknown14(NULL);
		Buttons[5]->Enable(false);
		Unknown267 = false;
	}
}

// 0x564030
void ChatPanelInterface::Unknown_564030(bool on)
{
	Unknown120 = on;
	if (on) {
		InterfaceSortScopeClass sort(this);
		AvatarPip->Update_Avatar(0, Unknown118, 0);
		Unknown114->Set_Hidden(0);
		Unknown_564150(true);
		Unknown_564400(false);
	} else {
		AvatarPip->Unknown_7E4350();
		Unknown114->Set_Hidden(1);
		Unknown_564150(false);
		Unknown_564400(true);
	}
	SoundLibrary::Play_2D_Sound("TextClick01.wav", 2);
	SoundLibrary::Play_2D_Sound("vidscreen_1.wav", 2);
}

























// 0x564150
void ChatPanelInterface::Unknown_564150(bool on)
{
	RefCountPtr<RenderObjClass> big_robj = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("FRAME_DETAIL"));
	RefCountPtr<RenderObjClass> bigbutframe = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("RESIZE_MIN01"));
	FAIL_IF(!big_robj) return;
	FAIL_IF(!bigbutframe) return;
	big_robj->Set_Hidden(!on);
	bigbutframe->Set_Hidden(!on);
	Buttons[2]->Unknown_8C(!on);
	Buttons[2]->Enable(on);
	Buttons[5]->Enable(on);
	if (on) GadgetClass::Set_Tooltip(Buttons[5], "UI_CHAT_PANEL", "AVATAR_THEM");
}


// 0x564400
void ChatPanelInterface::Unknown_564400(bool on)
{
	RefCountPtr<RenderObjClass> small_robj = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("FRAME_DETAIL_MI"));
	RefCountPtr<RenderObjClass> smallbutframe = Create_Get(InterfaceMesh->Get_Sub_Object_By_Name("RESIZE_MAX01"));
	FAIL_IF(!small_robj) return;
	FAIL_IF(!smallbutframe) return;
	small_robj->Set_Hidden(!on);
	smallbutframe->Set_Hidden(!on);
	Buttons[1]->Unknown_8C(!on);
	Buttons[1]->Enable(on);
	Buttons[5]->Enable(!on);
	if (on) Buttons[5]->Set_Unknown14(NULL);
}

// 0x563760 (SpaceClientClass's 0x74D990): a chat line, logged to chat.log ('**' while the panel is inactive), kept in the
// history (+0x13C) and shown by the chat window
void ChatPanelInterface::Unknown_563760(int type, const std::string &text)
{
	if (text.length()) {
		static RawFileClass log;
		static int first = 1;
		time_t now;
		time(&now);
		struct tm *local = localtime(&now);
		if (first) {
			first = 0;
			log.Open("chat.log", 3);
			log.Seek(0, 2);
			log.Printf("\r\n\r\nLog Started at: %s\r\n", asctime(local));
		}
		log.Printf("%s(%d):%2d:%2d:%2d  %s\r\n", Active ? "  " : "**", type, local->tm_hour, local->tm_min, local->tm_sec, text.c_str());
		((ChatHistoryClass *)ChatHistory)->Unknown_67D780(type, text);
		if (ChatInt) ChatInt->Unknown_B0();
	}
}

// A device without bytes, not known to be the client's text (measured 2026-11-25, attempts.py show 0x5646A0): cases 2 and 3 share one ChatInt->Unknown_B4(ChatPrompts[Unknown148]) statement (goto show); with a copy in each of cases 0-3, which VC6 merges into the same single call, case 3's inlined "Group" _Eos stored [ecx+eax] where the client has [eax+ecx] (VC6 counts the copies before it merges them)
// @0x5646A0
// 0x5646A0: talk on channel 'channel' (0..5 channels, 6..8 +0x158 names, 9 reply); false on chat if unavailable (Guild/Group keeps channel)
bool ChatPanelInterface::Set_Channel(int channel)
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	int old = Unknown148;
	Unknown148 = channel; CurrentChannelName.size(); CurrentChannelName.size(); CurrentChannelName.size();	// dead reads: they spend the inline budget the client spent (D272), so case 3's and case 4's assigns inline _Eos and case 5 keeps its own Unknown_B4 call (3 or 4 with the shared label call; 1 without it)
	if (!ChatInt) return(true);
	if (channel == 9) {
		Unknown248 = Unknown1D8;
		if (strcmp(Unknown1D8.c_str(), "") == 0) {
			sclient->Unknown_74D990(17, "No one to reply to.", 0);
			return(false);
		}
		char buffer[64];
		_snprintf(buffer, sizeof(buffer), "To %s:", Unknown1D8.c_str());
		ChatInt->Set_Destination_Text(buffer);
		CurrentChannelName = Unknown1D8;
	} else if (channel >= 6) {
		Unknown248 = Unknown_565BC0();
		if (strcmp(Unknown_565BC0(), "") == 0) {
			sclient->Unknown_74D990(17, "No one to talk to.", 0);
			return(false);
		}
		char buffer[64];
		_snprintf(buffer, sizeof(buffer), "To %s:", Unknown_565BC0());
		ChatInt->Set_Destination_Text(buffer);
		CurrentChannelName = Unknown_565BC0();
	} else {
		switch (channel) {
			case -1:
				sclient->Unknown_74D990(17, "No valid default channel set.", 0);
				return(false);
			case 0:
				CurrentChannelName = "Broadcast";
				ChatInt->Set_Destination_Text(ChatPrompts[Unknown148]);
				break;
			case 1:
				CurrentChannelName = "Local";
				ChatInt->Set_Destination_Text(ChatPrompts[Unknown148]);
				break;
			case 2:
				if (!sclient->Unknown_728300()) {
					sclient->Unknown_74D990(17, "Not in a guild.", 0);
					Unknown148 = old;
					return(false);
				}
				CurrentChannelName = "Guild";
				goto show;	// one label call for cases 2 and 3: the device described above the function
			case 3:
				if (!sclient->Is_In_Group()) {
					sclient->Unknown_74D990(17, "Not in a group.", 0);
					Unknown148 = old;
					return(false);
				}
				CurrentChannelName = "Group";
show:
				ChatInt->Set_Destination_Text(ChatPrompts[Unknown148]);
				break;
			case 5: {
				if (strcmp(Unknown1F4.c_str(), "") == 0) {
					sclient->Unknown_74D990(17, "Not monitoring any public channel.", 0);
					return(false);
				}
				CurrentChannelName = Unknown1F4;
				char buffer[64];
				_snprintf(buffer, sizeof(buffer), "%s:", Unknown1F4.c_str());
				ChatInt->Set_Destination_Text(buffer);
				break;
			}
			case 4: {
				if (strcmp(PrivateChannelName.c_str(), "") == 0) {
					sclient->Unknown_74D990(17, "Not subscribed to any private channel.", 0);
					return(false);
				}
				CurrentChannelName = PrivateChannelName;
				char buffer[64];
				_snprintf(buffer, sizeof(buffer), "Private %s:", PrivateChannelName.c_str());
				ChatInt->Set_Destination_Text(buffer);
				break;
			}
		}
	}
	SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
	return(true);
}

// 0x564F50
bool ChatPanelInterface::Unknown_564F50()
{
	Unknown204 = Unknown1F4;
	return(Set_Channel(DefaultChannel));
}

// 0x565100
void ChatPanelInterface::Unknown_565100()
{
	Set_Channel(Unknown14C);
}

// 0x565120
void ChatPanelInterface::Unknown_565120()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	ChannelList.clear();
	for (int i = 0; ChatChannelTable[i].Name; i++) {
		if (OptionManagerClass::Instance->Get_Bool(ChatChannelTable[i].OptionName)) {
			if (strcmp(ChatChannelTable[i].Name, "Guild") || sclient->Unknown_728300()) {
				if (strcmp(ChatChannelTable[i].Name, "Group") || sclient->Is_In_Group()) {
					ChannelList.push_back(std::string(ChatChannelTable[i].Name));
				}
			}
		}
	}
	if (PrivateChannelName.length()) ChannelList.push_back(PrivateChannelName);
}

// (index is zeroed before the count test; the channel loop is a while over the first loop's i, stepped at the end of its body, its name a named local: the client stores the stepped counter before the name's destructor and destroys the name after the Unknown148 store; Chat_Default_Channel through the uncalled 0x567930; one dead Unknown228.size() after the loop sends the name's assign(const char *, n) out of line and three dead Unknown238.size() before the label copy give its _Grow the inlined first _Tidy(), as the client: D272, 0x5646A0's device)
// 0x565390
void ChatPanelInterface::Cycle_Channel(bool back)
{
	int count = ChannelList.size();
	int index = 0;
	if (count == 0) return;
	for (int i = 0; i < count; i++) {
		if (ChannelList[i] == CurrentChannelName) {
			index = i;
			break;
		}
	}
	if (back) {
		if (index > 0) {
			index--;
		} else {
			index = count - 1;
		}
	} else {
		index++;
		if (index >= count) index = 0;
	}
	CurrentChannelName = ChannelList[index];
	i = 0;
	while (ChatChannelTable[i].Name) {
		std::string text(ChatChannelTable[i].Name);
		if (text == CurrentChannelName) {
			Unknown148 = atoi(ChatChannelTable[i].Number);
			goto found;
		}
		i++;
	}
	ChannelList.size(); if (PrivateChannelName == CurrentChannelName) Unknown148 = 4;
found:
	if (ChatInt) {
		char buffer[64];
		if (Unknown148 < 6) {
			if (Unknown148 == 5) {
				Unknown204 = CurrentChannelName;
				_snprintf(buffer, sizeof(buffer), "%s:", CurrentChannelName.c_str());
				ChatInt->Set_Destination_Text(buffer);
			} else if (Unknown148 == 4) {
				_snprintf(buffer, sizeof(buffer), "Private %s:", CurrentChannelName.c_str());
				ChatInt->Set_Destination_Text(buffer);
			} else {
				ChatInt->Set_Destination_Text(ChatPrompts[Unknown148]);
			}
		}
		int kind = Unknown148;
		if (kind < 6) {
			Set_Default_Channel(kind);
			if (Unknown148 == 4) {
				Unknown1F4 = buffer;
			} else {
				Unknown1F4 = CurrentChannelName;
			}
			CurrentChannelName.size(); CurrentChannelName.size(); CurrentChannelName.size(); StringOptionStruct *label = OptionManagerClass::Instance->Find_String("Channel_Label");
			if (label) label->Value = Unknown1F4.c_str();
			Unknown_5689D0(0);
		}
	}
	SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
}

// 0x5658B0
void ChatPanelInterface::Unknown_5658B0(const char *name)
{
	for (int i = 0; i < 3; i++) {
		if (strcmp(Unknown158[i].c_str(), name) == 0) {
			Unknown14C = i + 6;
			Set_Channel(i + 6);
			return;
		}
	}
	for (i = 2; i > 0; i--) {
		Unknown158[i] = Unknown158[i - 1];
	}
	Unknown158[0] = name;
	Unknown14C = 6;
	Set_Channel(6);
}

// 0x565BA0
const char *ChatPanelInterface::Unknown_565BA0()
{
	return(Unknown248.c_str());
}

// 0x565BC0
const char *ChatPanelInterface::Unknown_565BC0()
{
	if (Unknown148 >= 6 && Unknown148 < 10) return(Unknown158[Unknown148 - 6].c_str());
	return(NULL);
}

// 0x565C00
const char *ChatPanelInterface::Unknown_565C00()
{
	if (Unknown150 >= 0 && Unknown150 < 5) return(ReplyNames[Unknown150].c_str());
	return(NULL);
}

// 0x565C40
void ChatPanelInterface::Unknown_565C40(int index)
{
	Unknown150 = index;
	Unknown148 = 9;
	Unknown248 = Unknown_565C00();
	if (ChatInt) {
		char buffer[64];
		_snprintf(buffer, sizeof(buffer), "To %s:", Unknown_565C00());
		ChatInt->Set_Destination_Text(buffer);
		SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
	}
}

// 0x565D80
void ChatPanelInterface::Unknown_565D80(const char *name)
{
	Unknown1D8 = name;
	for (int i = 0; i < 5; i++) {
		if (strcmp(ReplyNames[i].c_str(), name) == 0) {
			Unknown150 = i;
			return;
		}
	}
	for (i = 4; i > 0; i--) {
		ReplyNames[i] = ReplyNames[i - 1];
	}
	ReplyNames[0] = name;
	if (ReplyList->Is_Active()) {
		ReplyList->Deactivate();
		Unknown_567540(true);
	}
	return; Unknown1D8 = name;	// not the client's: a dead assign after the return (unreachable: no code) spends the inline budget the client spent (D130), so the last assign calls _Grow out of line as the client's
}

// 0x565F30
void ChatPanelInterface::Unknown_565F30(int arg)
{
	Unknown108 = arg;
	if (arg == 1) Unknown10C = true;
}

// 0x565F60
void ChatPanelInterface::Set_Window(int window)
{
	UnknownFC = window;
}

// 0x565F80
void ChatPanelInterface::Unknown_565F80()
{
	if (OptionsWindow && OptionsWindow->Closed) {
		OptionsWindow->Unknown_7C(NULL, 0);
		OptionsWindow = NULL;
	}
	if (OptionsWindow) return;
	if (!Unknown108) return;
	switch (Unknown108) {
		case 1:
			OptionsWindow = Create_Get((ChatPanelUIBase *)new UIOptionMainClass(Client->As_Space_Client()));
			break;
		case 2:
			OptionsWindow = Create_Get((ChatPanelUIBase *)new UIOptionQuitClass(Client->As_Space_Client(), 1));
			break;
		case 3:
			OptionsWindow = Create_Get((ChatPanelUIBase *)new UIOptionCheckClass(Client->As_Space_Client(), 0, 0));
			break;
		case 4:
			OptionsWindow = Create_Get((ChatPanelUIBase *)new UIOptionCheckClass(Client->As_Space_Client(), 1, 0));
			break;
		case 5:
			if (Unknown10C) {
				OptionsWindow = Create_Get((ChatPanelUIBase *)new UIOptionSliderClass(Client->As_Space_Client(), 0, 0));
			} else {
				OptionsWindow = Create_Get((ChatPanelUIBase *)new UIOptionSliderClass(Client->As_Space_Client(), 0, 1));
			}
			break;
		case 6:
			OptionsWindow = Create_Get((ChatPanelUIBase *)new UIOptionSliderClass(Client->As_Space_Client(), 1, 0));
			break;
		case 7:
			OptionsWindow = Create_Get((ChatPanelUIBase *)new UIOptionSliderClass(Client->As_Space_Client(), 2, 0));
			break;
		case 8:
			OptionsWindow = Create_Get((ChatPanelUIBase *)new UIOptionControlKeysClass(Client->As_Space_Client(), 0));
			break;
		case 9:
			OptionsWindow = Create_Get((ChatPanelUIBase *)new UIOptionAccountClass(Client->As_Space_Client(), 0));
			break;
		case 10:
			OptionsWindow = Create_Get((ChatPanelUIBase *)new UIOptionAccountClass(Client->As_Space_Client(), 1));
			break;
		case 11:
			if (!Unknown_7CA2D0()->Get_Unknown34()) {
				OptionsWindow = Create_Get((ChatPanelUIBase *)new PopupBrowserInterface(Client->As_Space_Client(), 5, "Credits", 0));
				UnknownEC = OptionsWindow.Peek();
			}
			break;
		case 12:
			Unknown_56C7E0();
			Unknown108 = 0;
			return;
	}
	if (OptionsWindow) {
		OptionsWindow->Unknown_54();
		OptionsWindow->Unknown_7C(View, 1);
		SpaceClientClass *sclient = Client->As_Space_Client();
		if (sclient->PDAWindow) sclient->PDAWindow->Unknown_695F40();
	}
	Unknown108 = 0;
}

// 0x566AF0
void ChatPanelInterface::Unknown_566AF0()
{
	if (UnknownF8 && UnknownF8->Closed) Unknown_5685C0();
	if (UnknownF8) return;
	if (!UnknownFC) return;
	switch (UnknownFC) {
		case 1:
			UnknownF8 = Create_Get((ChatPanelUIBase *)new UIRadioMainClass(Client->As_Space_Client(), 0, PrivateChannelName));
			break;
		case 2:
			UnknownF8 = Create_Get((ChatPanelUIBase *)new UIRadioMainClass(Client->As_Space_Client(), 1, ""));
			break;
		case 3:
			UnknownF8 = Create_Get((ChatPanelUIBase *)new UIRadioJoinClass(Client->As_Space_Client(), 0));
			break;
		case 4:
			UnknownF8 = Create_Get((ChatPanelUIBase *)new UIRadioJoinClass(Client->As_Space_Client(), 1));
			break;
		case 5:
			UnknownF8 = Create_Get((ChatPanelUIBase *)new UIRadioMainClass(Client->As_Space_Client(), 2, ""));
			break;
		case 6:
			UnknownF8 = Create_Get((ChatPanelUIBase *)new UIRadioEntryClass(Client->As_Space_Client(), 0));
			break;
		case 7:
			UnknownF8 = Create_Get((ChatPanelUIBase *)new UIRadioEntryClass(Client->As_Space_Client(), 1));
			break;
		case 8:
			UnknownF8 = Create_Get((ChatPanelUIBase *)new UIRadioMainClass(Client->As_Space_Client(), 3, Unknown_5682C0()));
			break;
		case 9:
			UnknownF8 = Create_Get((ChatPanelUIBase *)new UIRadioEntryClass(Client->As_Space_Client(), 2));
			break;
		case 10:
			UnknownF8 = Create_Get((ChatPanelUIBase *)new UIRadioAdminClass(Client->As_Space_Client()));
			UnknownE8 = (UIRadioAdminClass *)UnknownF8.Peek();
			break;
	}
	if (UnknownF8) {
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
	}
	UnknownFC = 0;
}

// (push_back and the sclient local, as the client: insert's _Buynode out of line, the constructor's inline; the reply failure calls As_Space_Client before its arguments)
// 0x567540
bool ChatPanelInterface::Unknown_567540(int arg)
{
	if (!ReplyList->Is_Active()) {
		ReplyListMode = arg;
		if (arg) {
			int count = 0;
			Unknown1F0 = false;
			std::list<std::string> names;
			for (int i = 0; i < 5; i++) {
				if (ReplyNames[i] == "") break;
				names.push_back(ReplyNames[i]);
				count++;
			}
			if (count) {
				((UIChatReplyListClass *)ReplyList.Peek())->Unknown_56EED0(names, ReplyListMode);
				ReplyList->Activate();
				return(true);
			}
			SpaceClientClass *sclient = Client->As_Space_Client(); sclient->Unknown_74D990(17, "Unable to reply - no one to reply to.", 0);
		}
	}
	return(false);
}

// (the eight dead Unknown1E8.Peek() after the +0x248 assignment spend the inline budget: string::assign(const char *, size_t) called out of line, as the client's; D272)
// 0x567760
void ChatPanelInterface::Unknown_567760()
{
	if (ReplyList->Is_Active()) {
		int index = ((UIChatReplyListClass *)ReplyList.Peek())->Get_Selected_Index();
		if (index != 0) {
			if (index > 0) {
				index--;
				Unknown148 = 9;
				Unknown150 = index;
				Unknown248 = Unknown_565C00(); ReplyList.Peek(); ReplyList.Peek(); ReplyList.Peek(); ReplyList.Peek(); ReplyList.Peek(); ReplyList.Peek(); ReplyList.Peek(); ReplyList.Peek();
				if (ChatInt) {
					char buffer[64];
					_snprintf(buffer, sizeof(buffer), "To %s:", Unknown_565C00());
					ChatInt->Set_Destination_Text(buffer);
					SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
				}
				Client->As_Space_Client()->Unknown_744E70(true);
			}
			ReplyList->Deactivate();
			ReplyListMode = 0;
		}
		if (!Unknown_42EC60(1, 0) && !Unknown_42EC60(2, 0)) {
			Unknown1F0 = true;
			return;
		}
		if (Unknown1F0) {
			Unknown1F0 = false;
			ReplyList->Deactivate();
			ReplyListMode = 0;
		}
	}
}

// 0x567930
void ChatPanelInterface::Set_Default_Channel(int channel)
{
	DefaultChannel = channel;
	IntOptionStruct *option = OptionManagerClass::Instance->Find_Int("Chat_Default_Channel");
	if (option) option->Value = channel;
}

// 0x567970
bool ChatPanelInterface::Unknown_567970()
{
	if (ReplyList && ReplyList->Is_Active()) return(true);
	return(false);
}


// 0x5679A0
void ChatPanelInterface::Unknown_5679A0(int event, const std::string &channel, const std::string &name, bool flag)
{
	switch (event) {
		case 9:
			Unknown_5680B0(channel);
			UnknownFC = 8;
			SoundLibrary::Play_2D_Sound("success_1.wav", 2);
			Unknown224 = true;
			RequestPending = false;
			break;
		case 7:
			if (strcmp(PrivateChannelName.c_str(), channel.c_str()) != 0) Unknown224 = false;
			if (flag) {
				SoundLibrary::Play_2D_Sound("success_1.wav", 2);
				RequestPending = false;
			}
			break;
		case 8:
			if (strcmp(PrivateChannelName.c_str(), channel.c_str()) == 0 && flag) {
				Unknown_5680B0(std::string(""));
				Unknown224 = false;
				SoundLibrary::Play_2D_Sound("success_1.wav", 2);
			}
			break;
		case 23:
			if (strcmp(PrivateChannelName.c_str(), channel.c_str()) == 0 && flag) Unknown224 = true;
			break;
		case 24:
			if (strcmp(PrivateChannelName.c_str(), channel.c_str()) == 0 && flag) Unknown224 = false;
			break;
	}
}

// (three dead Unknown228.size() after case 2's call take that site's nested budget: case 2 calls the temporary's _Eos and 0x5680B0's compare(const string &) out of line, case 10 the string("") assign, as the client; D272)
// 0x567DF0
void ChatPanelInterface::On_Chat_Error(int code)
{
	switch (code) {
		case 12:
			UnknownFC = 6;
			RequestPending = false;
			return;
		case 13:
			UnknownFC = 7;
			break;
		case 2:
			UnknownFC = 4;
			Unknown_5680B0(std::string("")); ChannelList.size(); ChannelList.size(); ChannelList.size();
			break;
		case 10:
			UnknownFC = 3;
			Unknown_5680B0(std::string(""));
			break;
		default:
			return;
	}
	SoundLibrary::Play_2D_Sound("cost.wav", 2);
	RequestPending = false;
}

// 0x5680B0
void ChatPanelInterface::Unknown_5680B0(const std::string &name)
{
	if (PrivateChannelName == name) return;
	PrivateChannelName = name;
	Unknown224 = false;
	Unknown_5689D0(0);
}

// 0x5682C0
std::string ChatPanelInterface::Unknown_5682C0()
{
	return(PrivateChannelName);
}

// 0x568440
std::string ChatPanelInterface::Unknown_568440()
{
	return(Unknown204);
}

#pragma auto_inline(off)	// the client calls 0x5685C0 out of line (0x56C0C0, slot +0x68)
// 0x5685C0
void ChatPanelInterface::Unknown_5685C0()
{
	if (UnknownF8) {
		if (Unknown10D) {
			InterfaceClass::Get_Signal_Map().Remove((OptionFontInterface *)UnknownF8.Peek(), this, &ChatPanelInterface::Unknown_56C7B0, OptionFontInterfaceEvent());
			Unknown10D = false;
		}
		UnknownF8->Unknown_7C(NULL, 0);
		UnknownF8 = NULL;
		UnknownD8 = NULL;
		UnknownDC = NULL;
		UnknownE0 = NULL;
		UnknownE4 = NULL;
		UnknownE8 = NULL;
		UnknownEC = NULL;
	}
}
#pragma auto_inline(on)

// 0x568690
void ChatPanelInterface::Unknown_568690()
{
	if (OptionsWindow) {
		OptionsWindow->Unknown_7C(NULL, 0);
		OptionsWindow = NULL;
		UnknownEC = NULL;
	}
}

// 0x5688E0
int ChatPanelInterface::Unknown_5688E0(void **list)
{
	int count = 0;
	while (list[count]) count++;
	return(count);
}

// 0x568910
void ChatPanelInterface::Unknown_568910()
{
	if (ActiveCombo) ActiveCombo = NULL;
}

// 0x568950
void ChatPanelInterface::Unknown_568950()
{
	Unknown_5689D0(0);
	Unknown_5689D0(1);
	Unknown_5689D0(2);
	Unknown_5689D0(3);
	Unknown_5689D0(4);
	ActiveCombo = NULL;
}
// (Chat_Default_Channel through the uncalled 0x567930; the emote combo arms in the client's order; three dead Get_View() after the first Channel_Label copy send its string::assign(const char *, n) out of line, as the client, D272; the channel table walked by an int index (the client's signed jl); the avatar id read into its own local, as 0x569A00)
// 0x5689D0
void ChatPanelInterface::Unknown_5689D0(int index)
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	if (!sclient) return;
	int id = ((ClientClass *)Client)->AvatarID; AvatarClass *avatar = sclient->Unknown_74C840(id);
	int gender = 0;
	if (avatar) gender = avatar->Get_UnknownF8()->Gender;
	InterfaceSortScopeClass sort(this);
	switch (index) {
		case 0: {
			if (Combos[0]) {
				Combos[0]->Close_Drop_Down();
				Combos[0]->Deactivate();
				Combos[0]->Clear_Items();
			} else {
				Combos[0] = Create_Get(new UIComboBoxClass(this, sclient, InterfaceMesh.Peek(), "b00", 15, 8, 20, 32, "Combo01"));
				Combos[0]->Set_Parent(this);
				Combos[0]->Unknown_54();
			}
			Combos[0]->Add_Items(ChatComboItems);
			Combos[0]->Set_Hover_Only(0, Unknown_5688E0((void **)ChatComboItems));
			Combos[0]->Hide_Arrow(true);
			Combos[0]->Set_Label("Chat");
			bool missing = false;
			bool chosen = false;
			std::string name("");
			int channel = -1;
			OptionManagerClass *options = OptionManagerClass::Instance;
			char buffer[64];
			for (int i = 0; i < 17; i++) { ChatChannelStruct *entry = &ChatChannelTable[i];
				if (entry->Name) {
					if (options->Get_Bool(entry->OptionName)
						&& (strcmp(entry->Name, "Guild") || sclient->Unknown_728300())
						&& (strcmp(entry->Name, "Group") || sclient->Is_In_Group())) {
						Combos[0]->Add_Item(entry->Name);
						if (!chosen) {
							name = entry->Name;
							channel = atoi(entry->Number);
							chosen = true;
						}
					} else if (!stricmp(entry->Name, Unknown1F4.c_str())) {
						missing = true;
					}
				}
			}
			if (PrivateChannelName.length() && options->Get_Bool("Channel_Private")) {
				_snprintf(buffer, sizeof(buffer), "Private %s", PrivateChannelName.c_str());
				Combos[0]->Add_Item(buffer);
				if (!chosen) {
					name = buffer;
					channel = 4;
					chosen = true;
				}
			} else if (!strncmp("Private", Unknown1F4.c_str(), 7)) {
				missing = true;
			}
			if (missing) {
				if (chosen) {
					_snprintf(buffer, sizeof(buffer), "Defaulting chat channel to %s.", name.c_str());
					sclient->Unknown_74D990(0x13, buffer, 0);
					Set_Default_Channel(channel);


					Unknown1F4 = name;
				} else {
					Unknown1F4 = "";
					sclient->Unknown_74D990(0x13, "No default destination available for chat.", 0);
					Set_Default_Channel(-1);


				}
				StringOptionStruct *label = OptionManagerClass::Instance->Find_String("Channel_Label");
				if (label) label->Value = Unknown1F4.c_str(); Get_View(); Get_View(); Get_View();
			} else if (chosen && !strcmp(Unknown1F4.c_str(), "")) {
				_snprintf(buffer, sizeof(buffer), "Defaulting chat channel to %s.", name.c_str());
				sclient->Unknown_74D990(0x13, buffer, 0);
				Set_Default_Channel(channel);


				Unknown1F4 = name;
				StringOptionStruct *label = OptionManagerClass::Instance->Find_String("Channel_Label");
				if (label) label->Value = Unknown1F4.c_str();
			}
			Combos[0]->Unknown_7C(Get_View(), 1);
			break;
		}
		case 1:
			if (!Combos[1]) {
				int count = Unknown_5688E0((void **)GroupMenuItems);
				Combos[1] = Create_Get(new UIComboBoxClass(this, sclient, InterfaceMesh.Peek(), "b01", 15, 9, 18, Unknown_5688E0((void **)GroupMenuItems), "Combo01"));
				Combos[1]->Set_Parent(this);
				Combos[1]->Unknown_54();
				Combos[1]->Add_Items(GroupMenuItems);
				Combos[1]->Set_Hover_Only(0, count);
				Combos[1]->Hide_Arrow(true);
				Combos[1]->Set_Label("Group");
			}
			break;
		case 2:
			if (!Combos[2]) {
				int count = Unknown_5688E0((void **)OptionsMenuItems);
				Combos[2] = Create_Get(new UIComboBoxClass(this, sclient, InterfaceMesh.Peek(), "b02", 15, 10, 18, Unknown_5688E0((void **)OptionsMenuItems), "Combo01"));
				Combos[2]->Set_Parent(this);
				Combos[2]->Unknown_54();
				Combos[2]->Add_Items(OptionsMenuItems);
				Combos[2]->Set_Hover_Only(0, count);
				Combos[2]->Hide_Arrow(true);
				Combos[2]->Set_Label("Options");
			}
			break;
		case 3:
			if (!Combos[3]) {
				int count = Unknown_5688E0((void **)HelpMenuItems);
				Combos[3] = Create_Get(new UIComboBoxClass(this, sclient, InterfaceMesh.Peek(), "b03", 15, 11, 18, Unknown_5688E0((void **)HelpMenuItems), "Combo01"));
				Combos[3]->Set_Parent(this);
				Combos[3]->Unknown_54();
				Combos[3]->Add_Items(HelpMenuItems);
				Combos[3]->Set_Hover_Only(0, count);
				Combos[3]->Hide_Arrow(true);
				Combos[3]->Set_Label("Help");
			}
			break;
		case 4: {
			if (Combos[4]) {
				Combos[4]->Close_Drop_Down();
				Combos[4]->Deactivate();
				Combos[4]->Clear_Items();
			} else {
				Combos[4] = Create_Get(new UIComboBoxClass(this, sclient, InterfaceMesh.Peek(), "b04", 15, 12, 18, 33, "Combo01"));
				Combos[4]->Set_Parent(this);
				Combos[4]->Unknown_54();
			}
			int count;
			if (sclient->Unknown_744B60()) {
				count = 33;
				for (int i = 0; i < 33; i++) {
					if (AvatarEmoteTable[i][gender]) Combos[4]->Add_Item(AvatarEmoteTable[i][gender]);
				}
			} else {
				count = 7;
				for (int i = 0; i < 7; i++) {
					if (ShipEmoteTable[i][0]) Combos[4]->Add_Item(ShipEmoteTable[i][0]);
				}
			}
			Combos[4]->Set_Hover_Only(0, count);
			Combos[4]->Hide_Arrow(true);
			Combos[4]->Set_Label("Emote");
			break;
		}
	}
}
















































































































































































































































































































































































































// 0x5698F0
void ChatPanelInterface::Unknown_5698F0(int id)
{
	int index = id - 8;
	FAIL_IF((index < 0) || (index >= NUM_COMBO)) return;
	SoundLibrary::Play_2D_Sound("SR_scifielectronic42.wav", 2);
	Unknown_568910();
	ActiveCombo = Combos[index];
	if (id == 8) ActiveCombo->Select_By_Text(Unknown1F4.c_str());
}
// Chat_Default_Channel through the uncalled 0x567930, the emote packet a temporary with the id read first; the avatar id read into its own local, the selected text through Get_Selected_Text, the emote and command tables compared as strcmp(table, text), the Private channel test in its own block (name shares the channel loop buffer's slot), PT3
// 0x569A00
void ChatPanelInterface::Unknown_569A00()
{
	if (!ActiveCombo) return;
	SpaceClientClass *sclient = Client->As_Space_Client(); int id = ((ClientClass *)Client)->AvatarID;
	AvatarClass *avatar = sclient->Unknown_74C840(id);
	std::string text(ActiveCombo->Get_Selected_Text());
	int gender = 0;
	if (avatar) gender = avatar->Get_UnknownF8()->Gender;
	if (!strcmp(text.c_str(), "Set Channels")) {
		Unknown_5685C0();
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UIOptionChannelClass(Client->As_Space_Client(), 1));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		return;
	}
	if (!strcmp(text.c_str(), "Set Messages")) {
		Unknown_5685C0();
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UIOptionCheckClass(Client->As_Space_Client(), 0, 1));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		return;
	}
	if (!strcmp(text.c_str(), "Ignore List")) {
		Unknown_5685C0();
		UnknownF8 = Create_Get((ChatPanelUIBase *)new PlayerOptionsInterface(Client->As_Space_Client()));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		UnknownD8 = (PlayerOptionsInterface *)UnknownF8.Peek();
		return;
	}
	if (!strcmp(text.c_str(), "Reply List")) {
		Unknown_567540(1);
		return;
	}
	if (!strcmp(text.c_str(), "Private Channel")) {
		Unknown_5685C0();
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UIRadioMainClass(Client->As_Space_Client(), 0, PrivateChannelName));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		return;
	}
	if (!strcmp(text.c_str(), "Font Size")) {
		sclient->Unknown_74D990(0x13, "Not implemented at this time", 0);
	} else if (!strcmp(text.c_str(), "Find / Leave")) {
		Unknown_5685C0();
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UIGroupOptClass(Client->As_Space_Client()));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		return;
	} else if (!strcmp(text.c_str(), "Friends List")) {
		Unknown_5685C0();
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UIFriendsClass(Client->As_Space_Client()));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		UnknownDC = (UIFriendsClass *)UnknownF8.Peek();
		return;
	} else if (!strcmp(text.c_str(), "Guild Info")) {
		Unknown_5685C0();
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UIGuildClass(Client->As_Space_Client()));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		UnknownE0 = (UIGuildClass *)UnknownF8.Peek();
		return;
	} else if (!strcmp(text.c_str(), "Camera")) {
		Unknown_5685C0();
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UIOptionCheckClass(Client->As_Space_Client(), 1, 1));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		return;
	} else if (!strcmp(text.c_str(), "Control")) {
		Unknown_5685C0();
		Unknown10C = false;
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UIOptionControlKeysClass(Client->As_Space_Client(), 1));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		return;
	} else if (!strcmp(text.c_str(), "Interface")) {
		Unknown_5685C0();
		Unknown10C = false;
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UIOptionSliderClass(Client->As_Space_Client(), 2, 1));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		return;
	} else if (!strcmp(text.c_str(), "Graphics")) {
		Unknown_5685C0();
		Unknown10C = false;
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UIOptionSliderClass(Client->As_Space_Client(), 0, 1));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		return;
	} else if (!strcmp(text.c_str(), "Sound")) {
		Unknown_5685C0();
		Unknown10C = false;
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UIOptionSliderClass(Client->As_Space_Client(), 1, 1));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		return;
	} else if (!strcmp(text.c_str(), "Chat Font")) {
		Unknown_56C7E0();
		return;
	} else if (!strcmp(text.c_str(), "Credits")) {
		if (!Unknown_7CA2D0()->Get_Unknown34()) {
			Unknown_5685C0();
			UnknownF8 = Create_Get((ChatPanelUIBase *)new PopupBrowserInterface(Client->As_Space_Client(), 5, "Credits", 0));
			UnknownF8->Unknown_54();
			UnknownF8->Unknown_7C(View, 1);
			UnknownEC = UnknownF8.Peek();
		}
		return;
	} else if (!strcmp(text.c_str(), "Self Help")) {
		if (!Unknown_7CA2D0()->Get_Unknown34()) {
			Unknown_5685C0();
			UnknownF8 = Create_Get((ChatPanelUIBase *)new PopupBrowserInterface(Client->As_Space_Client(), 0, "Knowledgebase", 0));
			UnknownF8->Unknown_54();
			UnknownF8->Unknown_7C(View, 1);
			UnknownEC = UnknownF8.Peek();
		}
		return;
	} else if (!strcmp(text.c_str(), "Commands")) {
		Unknown_5685C0();
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UICommandsClass(Client->As_Space_Client()));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		return;
	} else if (!strcmp(text.c_str(), "Get Help")) {
		Unknown_5685C0();
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UIPetitionClass(Client->As_Space_Client()));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		return;
	} else if (!strcmp(text.c_str(), "Captain's Log")) {
		Unknown_5685C0();
		UnknownF8 = Create_Get((ChatPanelUIBase *)new UILogClass(Client->As_Space_Client()));
		UnknownF8->Unknown_54();
		UnknownF8->Unknown_7C(View, 1);
		return;
	}
	int i;
	for (i = 0; i < 17; i++) {
		if (!strcmp(ChatChannelTable[i].Name, text.c_str())) {
			Unknown1F4 = ChatChannelTable[i].Name;
			StringOptionStruct *label = OptionManagerClass::Instance->Find_String("Channel_Label");
			if (label) label->Value = Unknown1F4.c_str();
			int channel = atoi(ChatChannelTable[i].Number);
			Set_Default_Channel(channel);


			char buffer[64];
			_snprintf(buffer, sizeof(buffer), "Setting chat channel to %s.", text.c_str());
			sclient->Unknown_74D990(0x13, buffer, 0);
			return;
		}
	}
	{ char name[64];
	_snprintf(name, sizeof(name), "Private %s", PrivateChannelName.c_str());
	if (!strcmp(text.c_str(), name)) {
		char buffer[64];
		_snprintf(buffer, sizeof(buffer), "Setting chat channel to %s.", text.c_str());
		sclient->Unknown_74D990(0x13, buffer, 0);
		Unknown1F4 = name;
		Set_Default_Channel(4);


		return;
	} }
	if (sclient->Unknown_744B60()) {
		for (i = 0; i < 33; i++) {
			if (!strcmp(AvatarEmoteTable[i][gender], text.c_str()) && avatar) {
				avatar->Unknown_781760(AvatarEmoteTable[i][2]);
				int id = ((ClientClass *)Client)->AvatarID;
				((ClientClass *)Client)->Send_Packet(&ChatstreamPacketClass(id, avatar->Get_Chat_Stream(), 1, NULL));
				return;
			}
		}
	} else if (sclient->CameraManager && !sclient->CameraManager->Unknown_79B600()) {
		for (i = 0; i < 7; i++) {
			if (!strcmp(ShipEmoteTable[i][0], text.c_str())) {
				((ClientClass *)Client)->Handle_Command(ShipEmoteTable[i][1]);
				return;
			}
		}
	}
}


















































































// NOT EXACT: order-only, 2 rows under verify (the loop end reloads this before options, the client options first; exact under trybatch and with 16-32 extern declarations before it: a declaration-count tie-break). The name in Unknown24 and " " in Unknown34 (the client's packet+0x24 / +0x34; ours wrote +0x14 / +0x24), the 6 packet's id through Get_Unknown1138(), the 0x1C / 0x1D ids in int locals; the channel table by int index (the client's jl); two dead Unknown228.size() after the " " temporary send the name temporary's _Tidy() and the " " one's assign out of line as the client, D272
// 0x56B700
void ChatPanelInterface::Send_Chat_Requests()
{
	OptionManagerClass *options = OptionManagerClass::Instance;
	if (options) {
		for (int i = 0; i < 17; i++) { ChatChannelStruct *channel = &ChatChannelTable[i];
			if (channel->Name && atoi(channel->Number) == 5 && options->Get_Bool(channel->OptionName)) {
				ClientChatRequestPacketClass packet(6, ((ClientClass *)Client)->Get_Unknown1138());
				packet.Unknown24 = std::string(channel->Name);
				packet.Unknown34 = std::string(" "); ChannelList.size(); ChannelList.size();
				((ClientClass *)Client)->Send_Packet(&packet);
			}
		}
		if (options->Get_Bool("RestrictedStatus")) {
			int id = ((ClientClass *)Client)->Unknown1138; ((ClientClass *)Client)->Send_Packet(&ClientChatRequestPacketClass(0x1C, id));
		} else {
			int id = ((ClientClass *)Client)->Unknown1138; ((ClientClass *)Client)->Send_Packet(&ClientChatRequestPacketClass(0x1D, id));
		}
	}
}

// 0x56BA40
void ChatPanelInterface::Unknown_56BA40(bool on)
{
	LagFlag = on;
	Unknown260 = 0;
	if (LagLight) LagLight->Set_Hidden(1);
}

// 0x56BA80
bool ChatPanelInterface::Unknown_56BA80()
{
	return(LagFlag);
}

// 0x56BAA0
void ChatPanelInterface::Show_Message_Button(bool show, const char *text)
{
	if (!Buttons[4]) return;
	Buttons[4]->Enable(show);
	Buttons[4]->Unknown_8C(!show);
	if (text) {
		RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style("message_TSI05B", Interface_Mesh()));
		FAIL_IF(!font) return;
		font->Change_Text(text, 0);
	}
	MessageShown = show;
}



// 0x56BC10
void ChatPanelInterface::Add_Keys(ControlKeysManager *manager)
{

	FAIL_IF(!manager) return;
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, std::string("Help"), (void *)16, 0);
}

// 0x56BD80
void ChatPanelInterface::Remove_Control_Keys(ControlKeysManager *manager)
{

	FAIL_IF(!manager) return;
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, std::string("Help"), 0);
}


// 0x56BEF0
void ChatPanelInterface::Unknown_56BEF0()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	FAIL_IF(!sclient) return;
	if (sclient->Unknown_744B60()) return;
	ClientObjectClass *co = NULL;
	if (sclient->MainView) {
		co = sclient->MainView->Get_Target_Object();
		if (!co) return;
		if (!co->Unknown_6F5A40()) return;
	}
	std::string name("");
	co->Get_Name(name);
	Unknown_5658B0(name.c_str());
	sclient->Unknown_744E70(true);
}



















#pragma auto_inline(off)	// the client calls 0x56C0C0 out of line (slot +0x60, slot +0x68)
// 0x56C0C0
void ChatPanelInterface::Unknown_56C0C0()
{
	unsigned int window = Unknown134;
	if (window == 0) {
		window = OptionManagerClass::Instance->Get_Int("DefaultChatWindow");
	} else {
		window++;
		if (Unknown10D) Unknown_5685C0();
	}
	if (window >= 4) window = 1;
	Set_Chat_Window(window);
	IntOptionStruct *option = OptionManagerClass::Instance->Find_Int("DefaultChatWindow");
	if (option) {
		option->Value = Unknown134;
		OptionManagerClass::Instance->Save();
		return;
	}
	G_ASSERT(false);
}
#pragma auto_inline(on)


// The old window goes through 0x56C6A0 (inlined: its Remove and operator=(NULL) 0x56CD50 out of line, &ChatInt in edi)
// 0x56C180
void ChatPanelInterface::Set_Chat_Window(int window)
{
	bool active = Active;
	Unknown_56C6A0();




	Unknown134 = window;
	switch (window) {
		case 1:
			ChatInt = Create_Get(new ChatWindowSplitInterface(Client->As_Space_Client(), (ChatHistoryClass *)ChatHistory, (ChatGadgetClass *)ChatGadget, 0));
			break;
		case 2:
			ChatInt = Create_Get(new ChatWindowSplitInterface(Client->As_Space_Client(), (ChatHistoryClass *)ChatHistory, (ChatGadgetClass *)ChatGadget, 1));
			break;
		case 3:
			ChatInt = Create_Get(new ChatWindowSplitInterface(Client->As_Space_Client(), (ChatHistoryClass *)ChatHistory, (ChatGadgetClass *)ChatGadget, 2));
			break;
		default:
			G_ASSERT(false);
			Unknown134 = 0;
			break;
	}
	if (ChatInt) {

		InterfaceClass::Get_Signal_Map().Add(ChatInt.Peek(), this, &ChatPanelInterface::Unknown_56C730);
		ChatInt->Set_Parent(this);
		ChatInt->Unknown_54();
		ChatInt->Unknown_7C(View, active); Get_View();
		Set_Channel(Unknown148);
	}



	const char *icon_name = ChatWindowIcons[window];
	FAIL_IF(!icon_name) return;

	RefCountPtr<TextureClass> texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture(icon_name, MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true));
	FAIL_IF(!texture) return;
	Buttons[3]->Set_Texture(texture.Peek());
}

// 0x56C6A0
void ChatPanelInterface::Unknown_56C6A0()
{
	if (ChatInt) {
		InterfaceClass::Get_Signal_Map().Remove(ChatInt.Peek(), this, &ChatPanelInterface::Unknown_56C730, ChatWindowInterfaceEvent());
		ChatInt->Unknown_7C(NULL, 0);
		ChatInt = NULL;
	}
}


// 0x56C730
void ChatPanelInterface::Unknown_56C730(ChatWindowInterfaceEvent *event, ChatWindowInterface *chat_int)
{
	FAIL_IF(chat_int != ChatInt.Peek()) return;
	if (event->Unknown00 == 1) {
		SoundLibrary::Play_2D_Sound("TextClick03.wav", 2);
		Unknown_565120();
		Cycle_Channel(0);
	}
}

// 0x56C7B0
void ChatPanelInterface::Unknown_56C7B0(OptionFontInterfaceEvent *event, OptionFontInterface *sender)
{
	if (sender == UnknownF8.Peek() && ChatInt) ChatInt->Unknown_571430();
}

// 0x56C7E0
void ChatPanelInterface::Unknown_56C7E0()
{
	Unknown_5685C0();
	Unknown10C = false;
	const char *split_names[] = { "FONT_CHAT_LINE_00", "FONT_CHAT_LINE_01", NULL };	// NAME 1: neutral (D10)
	const char *split_labels[] = { "Player Chat Font", "Game Message Font" };		// NAME 1: neutral (D10)
	const char *single_names[] = { "FONT_CHAT_LINE_00", NULL };					// NAME 1: neutral (D10)
	const char *single_labels[] = { " " };											// NAME 1: neutral (D10)
	if (Unknown134 == 1) {
		UnknownF8 = Create_Get((ChatPanelUIBase *)new OptionFontInterface(Client->As_Space_Client(), single_names, single_labels, std::string("Chat Font Settings")));
	} else {
		UnknownF8 = Create_Get((ChatPanelUIBase *)new OptionFontInterface(Client->As_Space_Client(), split_names, split_labels, std::string("Chat Font Settings")));
	}
	UnknownF8->Unknown_54();
	UnknownF8->Unknown_7C(View, 1);
	Unknown10D = true;
	InterfaceClass::Get_Signal_Map().Add((OptionFontInterface *)UnknownF8.Peek(), this, &ChatPanelInterface::Unknown_56C7B0);
}



/*
** Reconstruction notes (CH1, 2026-10-31)
**
** The chat panel: SpaceClientClass::Init news it (0x561DD0, 0x268 bytes) over ui_chat_panel_base.cpp's class (0x56D280, 0xA0
** bytes: InterfaceClass and five members of its own). Its table 0xAEFF1C: the destructor 0x562410, slots +0x54
** 0x5629E0, +0x58 0x562F50, +0x5C 0x563060, +0x60 0x5630B0, +0x64 0x563260 (empty), +0x68 0x563280, +0x70 / +0x74 the
** control keys, +0x7C 0x563620; +0x88 / +0x8C / +0x98 the base's, +0x90 / +0x94 / +0x9C the base's inline defaults
** (0x5623B0 / 0x5623D0 / 0x5623F0, emitted with this file's table).
**
** The asserts sit on the client's lines (D25); 0x5689D0 (the five combos) and 0x569A00 (the window the options combo's item
** opens, at +0xF8; O19) fill the blank runs between asserts, 0x56B700-0x56BA80 moved below 0x569A00 (no asserts). 0x56C7E0 (request 12, CP3) has no assert: it follows
** 0x56C7B0; a one-font list for the single chat window (+0x134 1, its label empty) or both chat fonts. docs/data/asserts.txt files the strings
** 0xB7CB6C-0xB7CD30 (if_chat*.tga, fa_tsi05b.ini, TextClick03.wav, SR_scifielectronic42.wav, the NUM_COMBO assert)
** under ui_buff.cpp: they are this file's (0x5629FC reads fa_tsi05b.ini; the NUM_COMBO assert passes this file's
** __FILE__).
**
** Handlers: the chat window's and the +0xF8 window's events are routed through intrface.cpp's signal map (0x540A20
** returns a function-local static SignalMap), with SignalMap's member templates as intrface.cpp declares them (OM1,
** P-CW1-1): Add news a SignalBaseClass::MemberCallback (0x10 bytes, its constructor 0x56D0F0) and connects it
** (0x4F9740); Remove (0x56CE40, 0x56CEC0) builds one on the stack and disconnects it (0x4F98D0). The handlers take
** the event by pointer, as MemberCallback::Call passes it; the last argument of Remove is a sample of the event type
** (a zeroed ChatWindowInterfaceEvent, an empty OptionFontInterfaceEvent). The callbacks' ??_G copies are
** byte-identical to the panel's own ??_G 0x562410: objmatch's range round tells them apart by their callees (P-CW1-1).
**
** Levers that made functions exact: inline accessors for the font owner (+0x84) and the gadget's +0x30 (0x563DC0,
** 0x56BAA0, 0x562F50), a local for View (0x562F50), the branch order that gives the client's EH states (0x563910,
** 0x566AF0's tail test), the table walked by index (0x565120), #pragma auto_inline(off) on 0x5685C0 and 0x56C0C0
** (the client calls them out of line everywhere), and case 5's test written on +0x10C itself (0x565F80).
*/

// Interim placement (D137): the chat channels' names (.data 0xBA8C20-0xBA8C50, after chartemplate.cpp's data, in
// the object 0x8300D0-0x830460 before chat_defs.cpp, which the tree does not have; here, where 0x568700 reads them,
// as ui_option_channel.cpp does)
char *Unknown_BA8C20 = "General", *Unknown_BA8C24 = "Out of Context", *Unknown_BA8C28 = "Market", *Unknown_BA8C2C = "New Players",
	*Unknown_BA8C30 = "Terran", *Unknown_BA8C34 = "Jenquai", *Unknown_BA8C38 = "Progen", *Unknown_BA8C3C = "Explorers",
	*Unknown_BA8C40 = "Warriors", *Unknown_BA8C44 = "Tradesmen", *Unknown_BA8C48 = "Sentinels", *Unknown_BA8C4C = "Defenders",
	*Unknown_BA8C50 = "Enforcers";  // NAME 1: neutral (D10)
