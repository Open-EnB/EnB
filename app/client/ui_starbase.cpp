#include "shared/auxdata/permstr.h"	// Earth & Beyond client (reconstruction): app\client\ui_starbase.cpp (the client's __FILE__ 'e:\build\beta\G\app\Client\ui_starbase.cpp', 0x632E50-0x648340 by its asserts, its string order and ui_slot_scut.cpp's end).

// The starbase interface (constructor 0x6333E0, SB1), its helpers 0x638FF0-0x6437A0 as far as rebuilt (SB1, run 2026-11-09b), its lights helpers 0x640CC0-0x640F30 (the symbol chat menu and the lights panel are objects of their own by the CRT table: unknown_644e50.cpp / ui_starbase_light.cpp, S2); the set-up 0x634140 (SU1) and the functions with asserts sit on the client's lines (862, 2004-4180).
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
#include "shiputils.h"	// Play_State_Animation
#include "tasks\settings_store.h"














#include "..\shared\ro_funcs.h"	// Unknown_496C00, Unknown_496AE0 (ro_funcs.cpp)
#include "..\input\input.h"	// Unknown_42ECF0 / Unknown_42EC60 (input.cpp)




// The starbase view's +0x70 scene: unknown_761c80.h's LightSceneClass. The starbase interface gives its avatars
// and ships a light environment of their own (Add_Light_Environment 0x7621A0) and sets the environments' fill
// intensity and ambient (Set_Fill_Intensity 0x762920, Set_Ambient_Color 0x762940) from the room's lights.
// (These lines keep the file's line count: the asserts below sit on the client's __LINE__.)

#include "unknown_761c80.h"



#include "unknown_78a910.h"	// StarbaseAvatarClass (0x78A910, 0x3E4 bytes)









// The four rooms (the constructor's index): the key 0x698730 looks up (0xB8A870), the room's model part (0xB8A880),
// and the race letters by the starbase's column +0x18 (0xB8A950)

static int Unknown_B8A860[4] = { 0, 1, 3, 2 };	// NAME 1 [Unknown_B8A860]: client .data 0xB8A860 (unread; the same four keys as 0xB8A870)
#include "sbase_info.h"
static int Unknown_B8A870[4] = { 0, 1, 3, 2 };	// NAME 1: neutral (D10)
static const char *Unknown_B8A880[4] = { "hangar", "main", "bazaar", "lounge" };	// NAME 1: neutral (D10)
static const char *Unknown_B8A890[4] = { "HANGER_DEF.DAT", "MAIN_DECK_DEF.DAT", "VENDOR_DEF.DAT", "LOUNGE_DEF.DAT" };	// NAME 1 [Unknown_B8A890]: client .data 0xB8A890 (unread)
static const char *Unknown_B8A8A0[4] = { "B", "08_H", "08_V", "08" };	// NAME 1: neutral (D10)
static const char *Unknown_B8A8B0[10] = { "terren_space_ship_dock_1.wav", "jenquai_space_ship_dock_1.wav", "progen_space_ship_dock_1.wav", "terren_space_ship_dock_1.wav", "terren_space_ship_dock_1.wav", "terren_space_ship_dock_1.wav", "terren_space_ship_dock_1.wav", "terren_space_ship_dock_1.wav", "terren_space_ship_dock_1.wav", "terren_space_ship_dock_1.wav" };	// NAME 1: neutral (D10)
static const char *Unknown_B8A8D8[10] = { "terren_space_ship_undock_1.wav", "jenquai_space_ship_undock_1.wav", "progen_space_ship_undock_1.wav", "terren_space_ship_undock_1.wav", "terren_space_ship_undock_1.wav", "terren_space_ship_undock_1.wav", "terren_space_ship_undock_1.wav", "terren_space_ship_undock_1.wav", "terren_space_ship_undock_1.wav", "terren_space_ship_undock_1.wav" };	// NAME 1: neutral (D10): the undocking sounds (0x638500)
static const char *Unknown_B8A900[10] = { "terren_station_door_1.wav", "jenquai_station_door_1.wav", "progen_station_door_1.wav", "terren_station_door_1.wav", "terren_station_door_1.wav", "terren_station_door_1.wav", "terren_station_door_1.wav", "terren_station_door_1.wav", "terren_station_door_1.wav", "terren_station_door_1.wav" };	// NAME 1: neutral (D10)
static const char *Unknown_B8A928[10] = { "terran_station_door_close", "jenquai_station_door_close", "progen_station_door_close", "terran_station_door_close", "terran_station_door_close", "terran_station_door_close", "terran_station_door_close", "terran_station_door_close", "terran_station_door_close", "terran_station_door_close" };	// NAME 1: neutral (D10)
static const char *Unknown_B8A950[10] = { "t", "j", "p", "n", "n", "n", "n", "n", "n", "n" };	// NAME 1: neutral (D10)
// @0x00632E50
UIStarbaseUnknownCCClass::~UIStarbaseUnknownCCClass()
{
	if (Avatar) {
		Avatar->Clear_Teleport_Effect();
		Avatar->Remove();
		Avatar = NULL;
	}
	if (NameTag) {
		NameTag->Remove();
		NameTag = NULL;
	}
	if (GuildText) {
		GuildText->Remove();
		GuildText = NULL;
	}
	if (Gadget) {
		GadgetClass::Destroy(Gadget);
		Gadget = NULL;
	}
}
// 0x633010
bool UIStarbaseUnknownCCClass::Is_Busy()	// NAME 1: neutral (D10)
{
	bool r = false;	// NAME 1: neutral
	if ((ActionFlags & 0x3E) || Avatar->Unknown318.size()) r = true;
	return(r);
}

// 0x633040
void UIStarbaseUnknownCCClass::Update_Chat_Bubble()	// NAME 1: neutral (D10)
{
	if (ChatBubbleTime > 0.0f) {
		ChatBubbleTime -= WW3D::Get_Frame_Time() / 1000.0f;
		if (ChatBubbleTime < 0.0f) {
			ChatBubbleTime = 0;
			NameTag->Change_Text(Avatar->Desc.First_Name, 0);
			NameTag->Unknown_6D8A80(false);
		}
	}
}

// 0x6330E0
void UIStarbaseUnknownCCClass::Show_Chat_Bubble(const Vector3 &color)	// NAME 1 [color 2]: neutral (D10)
{
	ChatBubbleTime = 2.0f;
	((FontSys *)NameTag.Peek())->Change_Text("\".....\"", 0);
	FontSys *tag = (FontSys *)NameTag.Peek();	// NAME 2: NameTag
	tag->Change_Color(color);

	((FontSys *)NameTag.Peek())->Unknown_6D8A80(true);
}


























































































































































































































// 0x633180
void UIStarbaseUnknownCCClass::Update_Name_Text()	// NAME 1 neutral
{
	FAIL_IF(!Avatar && !AmbientAvatar) return;
	FAIL_IF(!NameTag) return;
	std::string name = "";	// NAME 2 builder
	if (Avatar) {
		name = Avatar->Desc.Get_Full_Name();
	} else if (AmbientAvatar) {
		name = AmbientAvatar->Desc.Get_Full_Name();
	}
	NameTag->Change_Text(name.c_str(), 0);
	NameTag->Set_Hidden(true);
	NameTag->Unknown_6CE7D0(2);
	if (GuildText) {
		GuildText->Change_Text(GuildName.c_str(), 0);
		GuildText->Set_Hidden(true);
		GuildText->Unknown_6CE7D0(2);
	}
}





// 0x6333E0
StarbaseInterface::StarbaseInterface(UIViewClass *view, LayerClass *layer, int index, const char *name) :	// NAME 1 neutral
	MeshInterfaceClass(new UIMeshClass(name, 1), view, *layer),
	Room(index),
	StarbaseView((StarbaseViewClass *)view),
	RoomInfo(NULL),
	ViewButton(0),
	ExtraBones(NULL),
	UnknownD4(100),
	ExitGadget(0),
	ShipModel(NULL),
	Unknown188(NULL),
	RebuildShip(false),
	ShipObject(0),
	AttachedModels(NULL),
	AnimatedModels(NULL),
	ArrivalDelay(0),
	BlackMarketOpen(false),
	IsCameraReturning(false),
	IsLeaving(false),
	IsAutoForward(false),
	PositionSendTimer(-1.0f),
	SortTimer(0.5f),
	LastFreePosition(0.0f, 0.0f, 0.0f),
	SymbolChatMenu(NULL),
	AwaitingCamera(false),
	IsSuspended(false),
	Unknown1FE(false),
	Unknown1FF(false),
	IsArriving(false),
	IsDeparting(false),
	MoveForwardHeld(false),
	MoveBackwardHeld(false),
	TurnLeftHeld(false),
	TurnRightHeld(false),
	TiltUpHeld(false),
	TiltDownHeld(false),
	IsMouseSteering(false),
	Unknown21B(false),
	HasLeftRoom(false),
	TeleportEffectID(0)
{
	int i;	// NAME 1 neutral
	for (i = 0; i < 4; i++) {
		FacilityGadgets[i] = 0;
		FacilityModels[i] = NULL;
	}
	for (i = 0; i < 4; i++) {
		DoorGadgets[i] = 0;
		DoorModels[i] = NULL;
		DoorOpen[i] = false;
	}
	for (i = 0; i < 14; i++) {
		NPCSlots[i] = 0;
	}
	StarbaseView = View->Unknown_30();
	KeyList.Add(KernelEventClass(2, 0), (void *)0x2B);
	KeyList.Add(KernelEventClass(2, 0x1000), (void *)0x2C);
	StarbaseInfoClass *info_list = StarbaseView->Info;	// NAME 2 builder
	RoomInfo = info_list->Find_Room(Unknown_B8A870[Room]);
	info_list = StarbaseView->Info;	// 0x6337FE reloads the view after Find_Room.
	int column = info_list->Style;	// NAME 2 builder
	char model[32];	// NAME 2 builder
	if (RoomInfo->Unknown0B) {
		_snprintf(model, sizeof(model), "%sextra_%s_3", Unknown_B8A950[column], Unknown_B8A880[Room]);
	} else if (RoomInfo->Unknown0A) {
		_snprintf(model, sizeof(model), "%sextra_%s_2", Unknown_B8A950[column], Unknown_B8A880[Room]);
	} else {
		_snprintf(model, sizeof(model), "%sextra_%s", Unknown_B8A950[column], Unknown_B8A880[Room]);
	}
	ExtraBones = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(model));
	if (ExtraBones) {
		InterfaceMesh->Peek_Mesh_Object()->Add_Sub_Object(ExtraBones.Peek());
	}
}

// @0x00633B50
StarbaseInterface::~StarbaseInterface()	// NAME 1 neutral
{
	int i;	// NAME 1 neutral
	if (ShipObject) {
		Client->Remove_Object(ShipObject->Get_Game_ID());
		delete ShipObject;
		ShipObject = NULL;
	}
	StarbaseInterface::Deactivate();
	SymbolChatMenu = NULL;
	RoomInfo = NULL;
	InterfaceMesh->Unknown_5B9930(-1);
	if (ExtraBones) {
		ExtraBones->Remove();
		ExtraBones = NULL;
	}
	delete UnknownC0.D;
	if (ExitGadget) {
		GadgetClass::Destroy(ExitGadget);
		ExitGadget = NULL;
	}
	if (ShipModel) {
		ShipModel->Remove();
		ShipModel = NULL;
	}
	for (i = 0; i < 14; i++) {
		delete NPCSlots[i];
	}
	for (i = 0; i < 4; i++) {
		if (DoorModels[i]) {
			DoorModels[i]->Remove();
			DoorModels[i] = NULL;
		}
	}
	for (i = 0; i < 4; i++) {
		if (FacilityModels[i]) {
			FacilityModels[i]->Remove();
			FacilityModels[i] = NULL;
		}
	}
	std::list<RefCountPtr<RenderObjClass> >::iterator it;	// NAME 1 neutral
	for (it = AttachedModels.begin(); it != AttachedModels.end(); it++) {
		RefCountPtr<RenderObjClass> robj = *it;	// NAME 2 builder
		InterfaceMesh->Peek_Object()->Remove_Sub_Object(robj.Peek());
		robj->Remove();
	}
	AttachedModels.clear();
	for (it = AnimatedModels.begin(); it != AnimatedModels.end(); it++) {
		RefCountPtr<RenderObjClass> robj = *it;	// NAME 2 builder
		InterfaceMesh->Peek_Object()->Remove_Sub_Object(robj.Peek());
		robj->Set_Animation();
		robj->Remove();
	}
	AnimatedModels.clear();
}



// Out of line, as the client: its lights panel below calls 0x640D80-0x640F30 (auto_inline off, as co.cpp's 0x6F3ED0)






































































#include "co.h"

#include "postate.h"
#include "coltest.h"
#include "random.h"
#include "shared/auxdata/aux_group.h"
#include "shared/auxdata/auxdata.h"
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



















// The VB_ models of 0x634140's NPC slots (0xB8AA18, by the NPC's 0x6976C0), the ico_ models of its terminals (0xB90C2C),
// the door bones by room (0xB8AA3C, four a room) and their 0x698730 keys (0xB8AABC), the starbase models of the door
// signs (0xB8A9A0 plain, 0xB8A9B8 / 0xB8A9D0 / 0xB8A9E8 / 0xB8AA00 by the column when the key's +0x0B is set), the
// monitor models by column (0xB8A978), the bar parts by room (0xB8A8A0) and the '%s_%dmd' names by room and column (0xB8ABBC)
static const char *Unknown_B8A978[10] = { "tsd01", "jsd01", "psd01", "tsd07", "tsd07", "tsd07", "tsd07", "tsd07", "tsd07", "tsd07" };	// NAME 1: neutral (D10)
static const char *Unknown_B8A9A0[6] = { "sn_hangar", "sn_maindeck", "sn_npclounge", "sn_merchants", "sn_lounge", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B8A9B8[6] = { "sn_hangar", "sn_maindeck", "sn_npclounge", "sn_merchants", "sn_lounge", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B8A9D0[6] = { "sn_hangar", "sn_maindeck", "sn_npclounge", "sn_const", "sn_lounge", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B8A9E8[6] = { "sn_hangar", "sn_maindeck", "sn_npclounge", "sn_merchants", "sn_lounge", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B8AA00[6] = { "sn_hangar", "sn_maindeck", "sn_casino", "sn_merchants", "sn_lounge", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B8AA18[9] = { "VB_WEAPON", "VB_SYSTEM", "VB_CORE", "VB_CONSUMABLE", "VB_JUNK", "VB_COMPONENT", "VB_RESOURCE", "VB_BLACKMKT", NULL };	// NAME 1: neutral (D10)
static const char *Unknown_B8AA3C[16] = { "door_forward", NULL, NULL, NULL, "door_forward", "door_left", "door_back", "door_right", "door_forward", "door_left", "door_back", "door_right", "door_forward", "door_left", "door_back", "door_right" };	// NAME 1: neutral (D10)
static const char *Unknown_B8AA7C[16] = { "cam_door_fd_out", "", "", "", "cam_door_fd_out", "cam_door_lf_out", "cam_door_bk_out", "cam_door_rt_out", "", "cam_door_lf_out", "", "", "", "", "", "cam_door_rt_out" };	// NAME 1: neutral (D10): the doors' camera bones by room and column (0x63FCB0)
static int Unknown_B8AABC[16] = { 1, -1, -1, -1, -1, 2, 0, 3, -1, 1, -1, -1, -1, -1, -1, 1 };	// NAME 1: neutral (D10)
static const char *Unknown_B8AAFC[16] = { "To Main Deck", NULL, NULL, NULL, "To Player Hall", "To Lounge", "To Hangar", "To Bazaar", NULL, "To Main Deck", NULL, NULL, NULL, NULL, NULL, "To Main Deck" };	// NAME 1: neutral (D10): the doors' tooltips by room and column (0x639630)
static int Unknown_B8AB3C[16] = { 1, -1, -1, -1, -1, 3, 0, 2, -1, 1, -1, -1, -1, -1, -1, 1 };	// NAME 1: neutral (D10): the room each door leads to (0x63FCB0)
static const char *Unknown_B8AB7C[16] = { "cam_door_fd_in", "", "", "", "cam_door_fd_in", "cam_door_lf_in", "cam_door_bk_in", "cam_door_rt_in", "", "cam_door_lf_in", "", "", "", "", "", "cam_door_rt_in" };	// NAME 1: neutral (D10): the doors' arrival camera bones by room and column (0x6366A0)

static const char *Unknown_B8ABBC[4][10] = {	// NAME 1: neutral (D10)
	{ "tsd01a", "jsd01a", "psd01a", "tsd07a", "tsd07a", "tsd07a", "tsd07a", "tsd07a", "tsd07a", "tsd07a" },
	{ "tbar01_h", "jbar01_h", "pbar01_h", "nbar01_h", "nbar01_h", "nbar01_h", "nbar01_h", "nbar01_h", "nbar01_h", "nbar01_h" },
	{ "tbar01_v", "jbar01_v", "pbar01_v", "nbar01_v", "nbar01_v", "nbar01_v", "nbar01_v", "nbar01_v", "nbar01_v", "nbar01_v" },
	{ "tbar01", "jbar01", "pbar01", "nbar01", "nbar01", "nbar01", "nbar01", "nbar01", "nbar01", "nbar01" },
};

void Unknown_496DB0(RenderObjClass *robj);	// 0x496DB0 (ro_funcs.cpp, cdecl), as avatar.cpp's; StarbaseViewClass::Get_Unknown80 / SpaceClientClass::Peek_Environment_Map_Manager: the starbase view's +0x80 layer and the space client's map manager through inlines (0x634140's three NPC buttons and its NPC avatars take the client's registers so)  // NAME 1 neutral [Unknown_496DB0, robj]: avatar.cpp's; the layer helper and ro_funcs.cpp's function not named here

// Each 0x38-byte allocation (0x6342D4, 0x63459D, 0x634751, 0x63CA8F) clears +0x00 through +0x20,
// constructs the empty string at +0x24 and stores -1 at +0x34.
inline UIStarbaseUnknownCCClass::UIStarbaseUnknownCCClass()	// NAME 1 neutral: the avatar entry at +0xCC, +0x13C or in the +0xD4 map
	: AvatarID(0), Avatar(NULL), AmbientAvatar(NULL), NameTag(NULL), GuildText(NULL),
	  Gadget(0), ActionFlags(0), Unknown1C(0), ChatBubbleTime(0), GuildName(""), GuildRank(-1) {}

// 0x634140 tests each of the fourteen slots before fetching its NPC again. The two kinds of NPC share
// the loop increment. Only the ordinary avatar path needs a bone on the interface mesh.
// 0x634140
void StarbaseInterface::One_Time()
{
	RefCountPtr<RenderObjClass> robj;
	StarbaseInfoClass *info_list = StarbaseView->Info;	// NAME 2 builder
	int column = info_list->Style;	// NAME 2 builder
	{
		InterfaceSortScopeClass scope(this);
		ViewButton = new StarbaseViewButton(0, 0, 640, 480, StarbaseView);
		ViewButton->Set_Last_Sort_Group(true);
		ViewButton->Set_Sort_Order(1000);
		Unknown64.Unknown_6870E0(ViewButton, 0x2D, View, true, false);
		Unknown_5BB4F0(ViewButton);
		InterfaceMesh->Peek_Mesh_Object()->Set_Ignore_LOD_Cost(true);
		SymbolChatMenu = Create_NEW(new StarbaseActionInterface(Get_Client()->As_Space_Client()));
		SymbolChatMenu->One_Time();
		WW3D::Enable_Overbright_Modify_On_Load(true);
		UnknownC0.D = new UIStarbaseUnknownCCClass;
		StarbaseView->Create_Text(UnknownC0.D->NameTag, 0);
		unsigned int id = Client->AvatarID;	// NAME 1 neutral: the client's AvatarID, a bare id
		UnknownC0.D->Avatar = Create_Get((AvatarClass *)Get_Client()->As_Space_Client()->Get_Avatar_Object(id));
		UnknownC0.D->NameTag->Change_Text(UnknownC0.D->Avatar->Desc.First_Name, 0);
		UnknownC0.D->NameTag->Change_Color(Vector3(0.33f, 0.33f, 0.99f));
		// (Set_Color: +0x494's colour, then +0x4A4 copied from it)
		StarbaseView->Create_Text(UnknownC0.D->GuildText, 3);
		if (Client->Get_Guild_Name()) {
			Client->Get_Avatar()->Unknown_6FFFF0(UnknownC0.D->GuildName);
			Vector3 color;
			Client->Get_Avatar()->Unknown_700670(color);
			UnknownC0.D->GuildText->Change_Color(color);
			// (Set_Color: +0x494's colour, then +0x4A4 copied from it)
			UnknownC0.D->GuildRank = Client->Get_Avatar()->Get_Guild_Rank();
		} else {
			UnknownC0.D->GuildName = "";
		}
		UnknownC0.D->GuildText->Change_Text(UnknownC0.D->GuildName.c_str(), 0);
		UnknownC0.D->GuildText->Set_Hidden(true);
		UnknownC0.D->GuildText->Unknown_6CE7D0(2);
		char name[32];
		char model[32];
		int i;	// NAME 1 neutral: the loops' slot counter
		for (i = 0; i < 14; i++) {
			if (RoomInfo->Find_NPC(i)) {
				StarbaseNPCClass *npc = RoomInfo->Find_NPC(i);	// NAME 2 builder
				if (npc->Unknown1C) {
					NPCSlots[i] = new UIStarbaseUnknownCCClass;
					NPCSlots[i]->AmbientAvatar = Create_NEW(Create_Ambient_Avatar(npc));
					NPCSlots[i]->Gadget = new UIMeshBttnClass(NPCSlots[i]->AmbientAvatar->BodyObj.Peek(), StarbaseView->Get_Room_Layer(), GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE, 0);
					NPCSlots[i]->Gadget->Unknown2C_0A = true;
					NPCSlots[i]->Gadget->Set_Last_Sort_Group(true);
					Unknown64.Unknown_6870E0(NPCSlots[i]->Gadget, i + 2, View, true, true);
				} else {
					_snprintf(name, sizeof(name), "avatar%02d", i);
					if (InterfaceMesh->Peek_Object()->Get_Bone_Index(name)) {
						NPCSlots[i] = new UIStarbaseUnknownCCClass;
						if (npc->Booth == 9) {
							robj = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(Unknown_B8AA18[npc->Get_Booth_Index()]));
							Unknown_496AE0(robj.Peek(), false);
							InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(robj.Peek(), name);
							NPCSlots[i]->Gadget = new UIMeshBttnClass(robj.Peek(), StarbaseView->Get_Room_Layer(), GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE, 0);
							NPCSlots[i]->Gadget->Unknown2C_0A = true;
							Unknown64.Unknown_6870E0(NPCSlots[i]->Gadget, i + 2, View, true, false);
						} else {
							AvatarDescriptionClass desc(npc->Desc);	// NAME 2 builder
							NPCSlots[i]->Avatar = Create_NEW(new AvatarClass(&desc, true, false, Get_Client()->As_Space_Client()->Peek_Environment_Map_Manager()));
							if (NPCSlots[i]->Avatar) {
								Matrix3D tm = InterfaceMesh->Peek_Object()->Get_Bone_Transform(name); NPCSlots[i]->Avatar->Unknown330 = tm;	// NAME 2 builder
								NPCSlots[i]->Avatar->Set_Update_Mode(1);
								NPCSlots[i]->Avatar->Enable_Shadow(true);
								NPCSlots[i]->Gadget = new UIMeshBttnClass(NPCSlots[i]->Avatar->BodyObj.Peek(), StarbaseView->Get_Room_Layer(), GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE, 0);
								NPCSlots[i]->Gadget->Unknown2C_0A = true;
								NPCSlots[i]->Gadget->Set_Last_Sort_Group(true);
								Unknown64.Unknown_6870E0(NPCSlots[i]->Gadget, i + 2, View, true, true);
								NPCSlots[i]->GuildName = npc->Get_Name();
								if (npc->Booth >= 2 && npc->Booth <= 9) {
									WW3D::Enable_Overbright_Modify_On_Load(false);
									robj = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(Unknown_B8AA18[npc->Get_Booth_Index()]));
									if (robj) {
										InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(robj.Peek(), name);
										AttachedModels.push_back(robj);
									}
									WW3D::Enable_Overbright_Modify_On_Load(true);
								}
							}
						}
					}
				}
			}
		}
		WW3D::Enable_Overbright_Modify_On_Load(false);
		bool wall = (Room == 0 && ExtraBones);
		for (i = 0; i < 4; i++) {
			int found;
			if (wall) {
				_snprintf(name, sizeof(name), "wallterm%02d", i);
				found = ExtraBones->Get_Bone_Index(name);
			} else {
				_snprintf(name, sizeof(name), "terminal%02d", i);
				found = InterfaceMesh->Peek_Object()->Get_Bone_Index(name);
			}
			if (found) {
			
			StarbaseFacilityClass *terminal = RoomInfo->Find_Facility(i);
			if (terminal) {
				if (wall) _snprintf(model, sizeof(model), "%s_wall_term", Unknown_B8A950[column]); else _snprintf(model, sizeof(model), "%s_monitor", Unknown_B8A950[column]);
				FacilityModels[i] = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(model));
			}
			if (FacilityModels[i]) {
				Unknown_496AE0(FacilityModels[i].Peek(), false);
				if (wall) ExtraBones->Add_Sub_Object_To_Bone(FacilityModels[i].Peek(), name); else InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(FacilityModels[i].Peek(), name);
				if (terminal->Type != -1) {
					RefCountPtr<RenderObjClass> icon = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(FacilityIcons[terminal->Type]));	// NAME 2 builder
					if (wall) ExtraBones->Add_Sub_Object_To_Bone(icon.Peek(), name); else InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(icon.Peek(), name);
					AttachedModels.push_back(icon);
				}
				FacilityGadgets[i] = new UIMeshBttnClass(FacilityModels[i].Peek(), Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE, 3);
				FacilityGadgets[i]->Unknown2C_0A = true;
				FacilityGadgets[i]->Set_Last_Sort_Group(true);
				Unknown64.Unknown_6870E0(FacilityGadgets[i], i + 0x11, View, true, false);
			}
		} }
		for (i = 0; i < 4; i++) {
			if (Unknown_B8AA3C[Room * 4 + i] == NULL) {
				continue;
			}
			if (Unknown_B8AABC[Room * 4 + i] >= 0 && StarbaseView->Info->Find_Room(Unknown_B8AABC[Room * 4 + i]) != NULL) {
				_snprintf(model, sizeof(model), "%sbar06", Unknown_B8A950[column]);
				DoorModels[i] = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(model));
				if (DoorModels[i]) {
					Unknown_496AE0(DoorModels[i].Peek(), false);
					InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(DoorModels[i].Peek(), Unknown_B8AA3C[Room * 4 + i]);
					DoorGadgets[i] = new UIMeshBttnClass(DoorModels[i].Peek(), Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE, 3);
					DoorGadgets[i]->Unknown2C_0A = true;
					DoorGadgets[i]->Enable(false);
					DoorGadgets[i]->Set_Last_Sort_Group(true);
					Unknown64.Unknown_6870E0(DoorGadgets[i], i + 0x16, View, true, false);
					int key = Unknown_B8AABC[Room * 4 + i];
					std::string sign("");
					if (StarbaseView->Info->Find_Room(key)->Unknown0B) {
						switch (column) {
							case 0: sign = Unknown_B8A9B8[key]; break;
							case 1: sign = Unknown_B8A9D0[key]; break;
							case 2: sign = Unknown_B8A9E8[key]; break;
							default: sign = Unknown_B8AA00[key]; break;
						}
					} else {
						sign = Unknown_B8A9A0[key];
					}
					robj = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(sign.c_str()));
					if (robj) {
						InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(robj.Peek(), Unknown_B8AA3C[Room * 4 + i]);
						AttachedModels.push_back(robj);
					}
				}
			} else {
				if (Room == 0) {
					_snprintf(model, sizeof(model), "%s%s", Unknown_B8A978[column], Unknown_B8A8A0[0]);
					DoorModels[i] = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(model));
				} else {
					_snprintf(model, sizeof(model), "%sbar%s", Unknown_B8A950[column], Unknown_B8A8A0[Room]);
					DoorModels[i] = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(model));
				}
				if (DoorModels[i]) {
					Unknown_496AE0(DoorModels[i].Peek(), false);
					InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(DoorModels[i].Peek(), Unknown_B8AA3C[Room * 4 + i]);
				}
			}
		}

		if (Room == 0) { ClientObjectClass *ship = Client->Get_Ship(); if (ship) {	// NAME 2 builder: holds Client->Get_Ship()
			ShipModel = Create_Get(ship->Get_Render_Object());
			Unknown_496AE0(ShipModel.Peek(), false);
			Unknown_496DB0(ShipModel.Peek());
			ShipModel->Set_LOD_Bias(100.0f);
			ShipModel->Set_Hidden(false);
			Play_State_Animation(ShipModel.Peek(), 1, 1.0f);
			RefCountPtr<RenderObjClass> extents;
			if (ExtraBones) { extents = Create_Get(ExtraBones->Get_Sub_Object_By_Name("ship_extents00"));
			} else { G_ASSERT(ExtraBones);
				extents = ShipModel;
			}

			extents->Scale(0.6f, 0.6f, 0.6f);
			ExitGadget = new UIMeshBttnClass(extents.Peek(), Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE, 3);
			ExitGadget->Unknown2C_0A = true;
			ExitGadget->Set_Last_Sort_Group(true);
			Unknown64.Unknown_6870E0(ExitGadget, 1, View, true, true);
		} }
		if (RoomInfo->HasBar) {
			_snprintf(model, sizeof(model), "%sbar05", Unknown_B8A950[column]);
			robj = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(model));
			if (robj) {
				InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(robj.Peek(), "bar");
				AttachedModels.push_back(robj);
			}
		}
		if (RoomInfo->HasTables) {
			int table = 0; while (true) {
				_snprintf(name, sizeof(name), "table%02d", table);
				if (!InterfaceMesh->Peek_Object()->Get_Bone_Index(name)) {
					break;
				}
				_snprintf(model, sizeof(model), "%sbar07", Unknown_B8A950[column]);
				robj = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(model));
				if (robj) {
					InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(robj.Peek(), name);
					AttachedModels.push_back(robj);
				}
				table++; }
		}

		const char *mesh_name = NULL;
		RenderObjClass *mesh = InterfaceMesh->Peek_Mesh_Object();	// NAME 2 builder: mesh queried for its name
		if (mesh) {
			mesh_name = mesh->Get_Name();
		}
		StarbaseView->Load_Room_Sounds(Room, mesh, mesh_name);
		int n = 1; while (true) {
			if (RoomInfo->Unknown0B) {
				_snprintf(model, sizeof(model), "%s3_%dmd", Unknown_B8ABBC[Room][column], n);
			} else if (RoomInfo->Unknown0A) {
				_snprintf(model, sizeof(model), "%s2_%dmd", Unknown_B8ABBC[Room][column], n);
			} else {
				_snprintf(model, sizeof(model), "%s_%dmd", Unknown_B8ABBC[Room][column], n);
			}
			robj = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj(model));
			StarbaseView->Load_Model_Sounds(Room, robj.Peek(), mesh_name);
			if (!robj) {
				break;
			}
			AnimatedModels.push_back(robj);
			if (RoomInfo->Unknown0B) {
				_snprintf(model, sizeof(model), "%s3_%dmd.%s3_%dan", Unknown_B8ABBC[Room][column], n, Unknown_B8ABBC[Room][column], n);
			} else if (RoomInfo->Unknown0A) {
				_snprintf(model, sizeof(model), "%s2_%dmd.%s2_%dan", Unknown_B8ABBC[Room][column], n, Unknown_B8ABBC[Room][column], n);
			} else {
				_snprintf(model, sizeof(model), "%s_%dmd.%s_%dan", Unknown_B8ABBC[Room][column], n, Unknown_B8ABBC[Room][column], n);
			}
			RefCountPtr<HAnimClass> anim; anim = Create_Get(WW3DAssetManager::Get_Instance()->Get_HAnim(model));
			robj->Set_Animation(anim.Peek(), 0.0f, 1);
		n++; }

		Initialize();
	}
}

// 0x6366A0 forms: the ship block as a call to 0x63C4B0 (no caller in the client: its body is inlined in 0x6366A0, 0x640360 and 0x6415B0; it replaced the file helper Unknown_Show_Ship, FX1 2026-12-11) gives the client's ??_H; the +0x138 store through a pointer local holds the StarbaseView load after it; the door table read into a local (leads_to) gives the room load in the else and the client's edi / edx (NX8B; N21: the file helper it replaced compiled the same); the column through info_list, Peek_Environment_Map_Manager(), DoorOpen as one dword and the third-person test as one condition give the client's loads, its zero register ebp and its single toggle (O4, SB2)
// 0x6366A0 (slot +0x58, the interface opened: the room's model in the view, the camera at the door the avatar came
// through (or 'camera_3rd' on arrival), the ship and its animation in the hangar, the NPC slots, the parts, the fog)
void StarbaseInterface::Activate()
{
	InterfaceSortScopeClass scope(this);
	MeshInterfaceClass::Activate();
	SymbolChatMenu->Change_View(Get_View(), false);
	StarbaseInfoClass *info_list = StarbaseView->Info;	// NAME 2 builder
	int column = info_list->Style;	// NAME 2 builder
	Client->As_Space_Client()->Peek_Environment_Map_Manager()->Unknown_760770(100000, true);	// (the client loads +0x1338 into eax first, 0x6366FC: the accessor)
	StarbaseView->Set_View_Object(1, Create_Get(InterfaceMesh->Get_Object()));
	HasLeftRoom = false;
	IsAutoForward = false;
	IsLeaving = false;
	UnknownC0.A = -1;
	UnknownC0.B = -1;
	UnknownC0.C = -1;
	int *flags = (int *)DoorOpen; *flags = 0;	// the four flags as one dword store (the client: mov [esi+0x138], ebp)	// NAME 2 builder
	int i;	// NAME 1: neutral (D10)
	if (StarbaseView->LastRoom == -1) {
		StarbaseView->Set_Camera_To_Bone("camera_3rd");
		IsSuspended = true;
		ArrivalDelay = 4;
	} else {
		for (i = 0; i < 4; i++) {
			int leads_to = Unknown_B8AB3C[Room * 4 + i];	if (leads_to == StarbaseView->LastRoom) {	// NAME 2 builder: the room door i leads to (the room the avatar came from)
				Place_Own_Avatar_At_Bone(Unknown_B8AB7C[Room * 4 + i], true, true);
				StarbaseView->Set_Camera_Transform(UnknownC0.D->Avatar->Get_Camera_Transform());
				break;
			}
		}
		IsArriving = false;
		AwaitingCamera = false;
		IsCameraReturning = false;
	}
	if (!Room) {
		RenderObjClass *ship = ShipModel.Peek();	// NAME 2 builder
		if (ship && !ArrivalDelay) {
			Add_Object_At_Bone(ship, "ship");
		}
		char anim[32];
		if (RoomInfo->Unknown0A) {
			_snprintf(anim, sizeof(anim), "%sa2.%sa2-1", Unknown_B8A978[column], Unknown_B8A978[column]);
		} else {
			_snprintf(anim, sizeof(anim), "%sa.%sa-1", Unknown_B8A978[column], Unknown_B8A978[column]);
		}
		StarbaseView->Start_Animation(Create_Peek(InterfaceMesh->Peek_Object()), anim, 1, true, false);
	}
	int view;
	switch (Room) {
		case 0:
			view = 0x1F;
			break;
		case 2:
			view = 0x23;
			break;
		case 1:
			view = 0x25;
			break;
		case 3:
			view = 0x21;
			break;
		default:
			view = 0x27;
			break;
	}
	Client->As_Space_Client()->Unknown_744560(view);
	for (i = 0; i < 14; i++) {
		if (NPCSlots[i]) {
			if (NPCSlots[i]->Avatar) {
				((SceneClass *)StarbaseView->RoomScene.Peek())->Add_Render_Object(NPCSlots[i]->Avatar.Peek());
				StarbaseView->RoomScene.Peek()->Add_Light_Environment(NPCSlots[i]->Avatar.Peek());
			} else if (NPCSlots[i]->AmbientAvatar) {
				((SceneClass *)StarbaseView->RoomScene.Peek())->Add_Render_Object(NPCSlots[i]->AmbientAvatar.Peek());
				StarbaseView->RoomScene.Peek()->Add_Light_Environment(NPCSlots[i]->AmbientAvatar.Peek());
			}
			StarbaseView->Create_Text(NPCSlots[i]->NameTag, 1);
			if (NPCSlots[i]->GuildName.length()) {
				StarbaseView->Create_Text(NPCSlots[i]->GuildText, 1);
			}
			NPCSlots[i]->Update_Name_Text();
		}
	}
	Load_Lights();
	std::list<RefCountPtr<RenderObjClass> >::iterator it;
	for (it = AttachedModels.begin(); it != AttachedModels.end(); it++) {
		RefCountPtr<RenderObjClass> robj = *it;
		robj->Set_Hidden(false);
	}
	for (it = AnimatedModels.begin(); it != AnimatedModels.end(); it++) {
		RefCountPtr<RenderObjClass> robj = *it;
		InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone(robj.Peek(), "root");
	}
	if (RoomInfo->Unknown0C) {
		StarbaseView->Set_Fog(RoomInfo->Unknown18, RoomInfo->FogStart, RoomInfo->FogEnd);
	}
	bool third = OptionManagerClass::Instance->Get_Bool("Starbase_Third_Person_Mode");
	if ((third && !UnknownC0.D->Avatar->Unknown2F5) || (!third && UnknownC0.D->Avatar->Unknown2F5)) {
		UnknownC0.D->Avatar->Unknown2F5 = !UnknownC0.D->Avatar->Unknown2F5;
	}

	Client->As_Space_Client()->Mouse->Set_Cursor(2);
	Client->As_Space_Client()->Mouse->Unknown_515400();
}

// @0x00636D50
// 0x636D50 (slot +0x5C, the interface closed: the teleport effect, the ship, the animation channels, the lights, the
// models' parts, the +0xEC entries, the NPC slots and the own avatar taken out; the client's view by room)
void StarbaseInterface::Deactivate()
{
	int i;
	if (TeleportEffectID) {
		EffectClass *effect = Client->Get_Effect(TeleportEffectID);	// NAME 2 builder: holds Client->Get_Effect(Unknown220)
		if (effect) {
			effect->Unknown_6E6E30();
		}
		TeleportEffectID = 0;
	}
	if (ShipModel) {
		ShipModel->Remove();
	}
	StarbaseView->Clear_Fog();
	for (i = 0; i < 6; i++) {
		StarbaseView->Stop_Channel(i);
	}
	StarbaseView->Release_View_Object(1);
	Remove_Lights();
	std::list<RefCountPtr<RenderObjClass> >::iterator it;
	for (it = AnimatedModels.begin(); it != AnimatedModels.end(); it++) {
		RefCountPtr<RenderObjClass> robj = *it;
		InterfaceMesh->Peek_Object()->Remove_Sub_Object(robj.Peek());
	}
	for (it = AttachedModels.begin(); it != AttachedModels.end(); it++) {
		RefCountPtr<RenderObjClass> robj = *it;
		robj->Set_Hidden(true);
	}
	std::list<UIStarbaseUnknownECStruct *>::iterator entry;
	for (entry = LeavingAvatars.begin(); entry != LeavingAvatars.end(); entry++) {
		delete *entry;
	}
	LeavingAvatars.clear();
	for (i = 0; i < 14; i++) {
		if (NPCSlots[i]) {
			if (NPCSlots[i]->Avatar) {
				NPCSlots[i]->Avatar->Remove();
			}
			if (NPCSlots[i]->AmbientAvatar) {
				NPCSlots[i]->AmbientAvatar->Remove();
			}
			if (NPCSlots[i]->NameTag) {
				NPCSlots[i]->NameTag->Remove();
				NPCSlots[i]->NameTag = NULL;
			}
		}
	}
	UnknownC0.D->Avatar->Unknown230 = true;
	UnknownC0.D->Avatar->Unknown36C = false;
	UnknownC0.D->Avatar->Enable_Shadow(false);
	UnknownC0.D->Avatar->Clear_Teleport_Effect();
	UnknownC0.D->Avatar->Remove();
	UnknownC0.D->NameTag->Set_Hidden(true);
	if (UnknownC0.D->GuildText) {
		UnknownC0.D->GuildText->Set_Hidden(true);
	}
	StarbaseView->Stop_Music();
	int view;
	switch (Room) {
		case 0:
			view = 0x20;
			break;
		case 2:
			view = 0x24;
			break;
		case 1:
			view = 0x26;
			break;
		case 3:
			view = 0x22;
			break;
		default:
			view = 0x27;
			break;
	}
	Client->As_Space_Client()->Unknown_744560(view);
	MeshInterfaceClass::Deactivate();
	Remove_All_Avatars();
}

#include "..\common\distance_calc.h"	// Unknown_831E90 0x831E90: the distance between two spheres
















































































































































// The door sounds by the starbase's column (0xB8A900 opening, 0xB8A928 closing; 0x63C590)






































// 0x637130
void StarbaseInterface::Install_Control_Keys(ControlKeysManager *manager)  // NAME 2 builder
{
	FAIL_IF(!manager) return;
	manager->Add_Keys_To_List(&KeyList, "Move Forward Toggle", (void *)0x1D, 0);
	manager->Add_Keys_To_List(&KeyList, "First Person", (void *)0x1B, 0);
	manager->Add_Keys_To_List(&KeyList, "Avatar Run", (void *)0x1C, 0);
	manager->Add_Keys_To_List(&KeyList, "Move Backward", (void *)0x1F, 0);
	manager->Add_Keys_To_List(&KeyList, "Move Backward", (void *)0x20, 0x1000);
	manager->Add_Keys_To_List(&KeyList, "Move Forward", (void *)0x21, 0);
	manager->Add_Keys_To_List(&KeyList, "Move Forward", (void *)0x22, 0x1000);
	manager->Add_Keys_To_List(&KeyList, "Tilt Down", (void *)0x27, 0);
	manager->Add_Keys_To_List(&KeyList, "Tilt Down", (void *)0x28, 0x1000);
	manager->Add_Keys_To_List(&KeyList, "Tilt Up", (void *)0x29, 0);
	manager->Add_Keys_To_List(&KeyList, "Tilt Up", (void *)0x2A, 0x1000);
	manager->Add_Keys_To_List(&KeyList, "Turn Left", (void *)0x23, 0);
	manager->Add_Keys_To_List(&KeyList, "Turn Left", (void *)0x24, 0x1000);
	manager->Add_Keys_To_List(&KeyList, "Turn Right", (void *)0x25, 0);
	manager->Add_Keys_To_List(&KeyList, "Turn Right", (void *)0x26, 0x1000);
	manager->Add_Keys_To_List(&KeyList, "Restore Camera", (void *)0x1E, 0);
}



// 0x637A90
void StarbaseInterface::Remove_Control_Keys(ControlKeysManager *manager)
{
	FAIL_IF(!manager) return;
	manager->Remove_Keys_From_List(&KeyList, "Move Forward Toggle", 0);
	manager->Remove_Keys_From_List(&KeyList, "First Person", 0);
	manager->Remove_Keys_From_List(&KeyList, "Avatar Run", 0);
	manager->Remove_Keys_From_List(&KeyList, "Move Backward", 0);
	manager->Remove_Keys_From_List(&KeyList, "Move Backward", 0x1000);
	manager->Remove_Keys_From_List(&KeyList, "Move Forward", 0);
	manager->Remove_Keys_From_List(&KeyList, "Move Forward", 0x1000);
	manager->Remove_Keys_From_List(&KeyList, "Tilt Down", 0);
	manager->Remove_Keys_From_List(&KeyList, "Tilt Down", 0x1000);
	manager->Remove_Keys_From_List(&KeyList, "Tilt Up", 0);
	manager->Remove_Keys_From_List(&KeyList, "Tilt Up", 0x1000);
	manager->Remove_Keys_From_List(&KeyList, "Turn Left", 0);
	manager->Remove_Keys_From_List(&KeyList, "Turn Left", 0x1000);
	manager->Remove_Keys_From_List(&KeyList, "Turn Right", 0);
	manager->Remove_Keys_From_List(&KeyList, "Turn Right", 0x1000);
	manager->Remove_Keys_From_List(&KeyList, "Restore Camera", 0);
}


















































































inline RefCountPtr<CharacterInfoInterface> PDAInterface::Get_Character() { return(Character); }	// 0x6384D0 (out of line after 0x638390)
// @0x00638390
// 0x638390 (slot +0x60, every frame: the arrival countdown, the room's updates, the base's frame, then the PDA's
// attributes window when it is shown)
void StarbaseInterface::Update_Render()
{
	if (!Room && ArrivalDelay > 0 && --ArrivalDelay == 0) {
		Start_Arrival();
	}
	Update_Ship_Model();
	Update_Timers();
	Update_Symbol_Chat_Choice();
	Update_Movement();
	Update_Hover();
	Update_Leaving_Avatars();
	Update_Avatars();
	Keep_Distance_From_NPCs();
	Update_Camera();
	Update_Name_Tags();
	Update_Doors();
	MeshInterfaceClass::Update_Render();
	Update_Arrival_And_Departure();
	Check_Door_Exit();
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder
	if (sclient && sclient->PDAWindow) {
		CharacterInfoInterface *cinfo = sclient->PDAWindow->Get_Character().Peek();
		if (cinfo && cinfo->AttributesTab && cinfo->AttributesTab->UnknownC0 && cinfo->AttributesTab->UnknownC0->Active) {
			cinfo->AttributesTab->UnknownC0->Unknown_5473B0();
		}
	}
}

// @0x00638500
// 0x638500 (slot +0x68, a key or button: the facilities and NPCs (2..0xF, 0x11..0x14, 100..), 1 leaving the starbase,
// the movement and camera keys of 0x637130)
bool StarbaseInterface::Process_Input(int key)
{
	if (AwaitingCamera || IsSuspended || Unknown1FE || Unknown1FF || IsArriving || IsDeparting || StarbaseView->Is_Any_Interface_Active() || SymbolChatMenu->Active) {
		return(false);
	}
	if (key >= 100) {
		Activate_Target(100, key - 100);
		return(true);
	}
	switch (key) {
		case 0x11:
		case 0x12:
		case 0x13:
		case 0x14:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			Activate_Target(0x11, key - 0x11);
			return(true);
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			Activate_Target(2, key - 2);
			return(true);
		case 1:
			if (UnknownC0.D->Avatar && UnknownC0.D->Avatar->Unknown318.empty()) {
				int column = StarbaseView->Info->Style;	// NAME 2 builder
				Clear_Mouse_Hover();
				StarbaseView->Move_Camera_To_Bone("camera_leave", 6, false, 0);
				InterfaceMesh->Unknown_5B9830();
				char anim[64];
				if (RoomInfo->Unknown0A) {
					_snprintf(anim, sizeof(anim), "%sa2.%sa2-out", Unknown_B8A978[column], Unknown_B8A978[column]);
				} else {
					_snprintf(anim, sizeof(anim), "%sa.%sa-out", Unknown_B8A978[column], Unknown_B8A978[column]);
				}
				InterfaceMesh->Queue_Animation(0, 0, anim, false, 0, 0, 0, -1);
				SoundLibrary::Play_2D_Sound(Unknown_B8A8D8[column], 2);
				UnknownC0.D->Avatar->Trigger_Teleport(3);
				StarbaseView->Is_Interface_Active();
				UnknownC0.E = 4;
				Send_Avatar_Change();
				Send_Room_Change(-1, Room);
				HasLeftRoom = true;
				AwaitingCamera = true;
				IsDeparting = true;
				IsLeaving = true;
				Stop_Movement();
				StarbaseView->Save_Movement_Keys(MoveForwardHeld, MoveBackwardHeld, TurnLeftHeld, TurnRightHeld, IsAutoForward);
			}
			return(true);
		case 0x1D:
			if (UnknownC0.D->Avatar && UnknownC0.D->Avatar->Unknown318.empty()) {
				if (IsAutoForward) {
					UnknownC0.D->Avatar->Stop_Forward_Backward();
				} else if (!(UnknownC0.D->Avatar->MoveFlags & 1)) {
					UnknownC0.D->Avatar->Move_Forward(false);
				}
				IsAutoForward = !IsAutoForward;
			}
			return(true);
		case 0x1B:
			if (UnknownC0.D->Avatar && !IsCameraReturning) {
				UnknownC0.D->Avatar->Unknown2F5 = !UnknownC0.D->Avatar->Unknown2F5;
				StarbaseView->Set_Camera_Transform(UnknownC0.D->Avatar->Get_Camera_Transform());
				LastCameraTransform = UnknownC0.D->Avatar->Get_Camera_Transform();
				OptionBoolClass *option = OptionManagerClass::Instance->Find_Bool("Starbase_Third_Person_Mode");  // NAME 2 builder
				if (option) {
					option->Value = UnknownC0.D->Avatar->Unknown2F5;
				}
			}
			return(true);
		case 0x1C:
			{
				OptionBoolClass *option = OptionManagerClass::Instance->Find_Bool("Starbase_Default_Run");  // NAME 2 builder
				if (option) {
					option->Value = !option->Value;
				}
			}
			return(true);
		case 0x1E:
			if (AvatarClass *avatar = UnknownC0.D->Avatar.Peek()) {
				avatar->Unknown310 = 0;
				avatar->Unknown30C = 0;
			}
			return(true);
		case 0x21:
			MoveForwardHeld = true;
			return(true);
		case 0x22:
			MoveForwardHeld = false;
			return(true);
		case 0x1F:
			MoveBackwardHeld = true;
			return(true);
		case 0x20:
			MoveBackwardHeld = false;
			return(true);
		case 0x25:
			TurnRightHeld = true;
			return(true);
		case 0x26:
			TurnRightHeld = false;
			return(true);
		case 0x23:
			TurnLeftHeld = true;
			return(true);
		case 0x24:
			TurnLeftHeld = false;
			return(true);
		case 0x29:
			TiltUpHeld = true;
			return(true);
		case 0x2A:
			TiltUpHeld = false;
			return(true);
		case 0x27:
			TiltDownHeld = true;
			return(true);
		case 0x28:
			TiltDownHeld = false;
			return(true);
		case 0x2B:
			IsMouseSteering = true;
			return(true);
		case 0x2C:
			IsMouseSteering = false;
			return(true);
	}
	return(false);
}

// 0x638CB0
void StarbaseInterface::Suspend()
{
	IsAutoForward = false;
	IsSuspended = true;
	int i;
	for (i = 0; i < 4; i++) {
		if (FacilityGadgets[i]) {
			FacilityGadgets[i]->Enable(false);
		}
	}
	for (i = 0; i < 14; i++) {
		if (NPCSlots[i] && NPCSlots[i]->Gadget) {
			NPCSlots[i]->Gadget->Enable(false);
		}
	}
	Clear_Mouse_Hover();











}

// 0x638DA0
void StarbaseInterface::Resume() {
	if (IsSuspended) {
		IsSuspended = false;
		AwaitingCamera = true;
		IsCameraReturning = true;
		StarbaseView->Move_Camera(UnknownC0.D->Avatar->Get_Camera_Transform(), 1, true);
		if (BlackMarketOpen && UnknownC0.B >= 0) {
			RenderObjClass *model = ((RenderObjGadgetClass *)NPCSlots[UnknownC0.B]->Gadget)->RObj;	// NAME 2 builder
			StarbaseView->Start_Animation(Create_Peek(model), "vb_blackmkt.vb_blackmkt-2", 0, false, false);
			BlackMarketOpen = false;
		}
		UnknownC0.A = -1;
		UnknownC0.B = -1;
		UnknownC0.C = -1;
		IsAutoForward = false;
		int i;
		for (i = 0; i < 4; i++) {
			if (FacilityGadgets[i]) {
				FacilityGadgets[i]->Enable(true);
			}
		}
		for (i = 0; i < 14; i++) {
			if (NPCSlots[i]) {
				if (NPCSlots[i]->Gadget) {
					NPCSlots[i]->Gadget->Enable(true);
				}
				if (NPCSlots[i]->AmbientAvatar) {
					NPCSlots[i]->AmbientAvatar->Unknown_78A200();
					NPCSlots[i]->AmbientAvatar->Set_Sequential(true);
				}
			}
		}
		if (!StarbaseView->Is_Interface_Active()) {
			UnknownC0.E = 0;
			Send_Avatar_Change();
		}
		Stop_Movement();










	}
}

// 0x638FF0
void StarbaseInterface::Change_View(UIViewClass *view, bool arg)
{
	InterfaceMemberClass::Change_View(view, arg);
	SymbolChatMenu->Change_View(view, false);
}

// 0x639030
void StarbaseInterface::Play_NPC_Chat(const char *text)
{
	if (UnknownC0.B >= 0) {
		UIStarbaseUnknownCCClass *entry = NPCSlots[UnknownC0.B];	// NAME 2 builder
		if (entry->Avatar != NULL) {
			entry->Avatar->Play_Chat_Command(text, true, false);
			return;
		}
		if (entry->AmbientAvatar != NULL) {
			entry->AmbientAvatar->Play_Chat_Command(text, true, false);
		}
	}
}












































































































// 0x6390A0 (0x638390's frame: the arrival walk to a 'Spawn%02d' bone, then the facility's or NPC's interface once the
// camera has arrived, the departure once the leaving animation ends)
void StarbaseInterface::Update_Arrival_And_Departure()
{
	if (IsSuspended) {
		return;
	}
	if (!Room && IsArriving) {
		if (InterfaceMesh->Unknown_5BA320(0, false)) {
			Send_Room_Change(Room, -1);
			char name[64];
			if (ExtraBones) {
				_snprintf(name, sizeof(name), "Spawn%02d", GlobalRandom(0, 0x11));
				Matrix3D tm = ExtraBones->Get_Bone_Transform(name);
				Place_Own_Avatar(tm);
			} else {
				_snprintf(name, sizeof(name), "Spawn%02d", GlobalRandom(0, 4));
				Place_Own_Avatar_At_Bone(name, false, false);
			}
			UnknownC0.D->Avatar->Trigger_Teleport(2);
			IsArriving = false;
			AwaitingCamera = true;
			IsCameraReturning = true;
		} else {
			Matrix3D tm = InterfaceMesh->Peek_Object()->Get_Bone_Transform("camera_3rd");
			StarbaseView->Set_Camera_Transform(tm);
		}
	}
	if (AwaitingCamera && StarbaseView->CameraMoveDuration == 0.0f) {
		AwaitingCamera = false;
		if (UnknownC0.B >= 0) {
			StarbaseNPCClass *npc = RoomInfo->Find_NPC(UnknownC0.B);
			if (npc->Booth >= StarbaseNPCClass::NO_BOOTH && npc->Booth <= StarbaseNPCClass::BOOTH_BLACKMKT) {
				StarbaseView->Open_Interface(11, npc->Unknown04);
				if (StarbaseView->TalkTree) {
					StarbaseView->TalkTree->Set_NPC_Name(&static_cast<const std::string &>(npc->Desc.Get_Full_Name())[0]);	// 0x639377 reads the buffer or _Nullstr(), with no mutable _Freeze.
				}
			}
		} else if (UnknownC0.A >= 0) {
			StarbaseFacilityClass *facility = RoomInfo->Find_Facility(UnknownC0.A); StarbaseView->Open_Interface(Unknown_B90C60[facility->Type], 0);	// NAME 2 builder
		}
	}
	if (IsDeparting && UnknownC0.D->Avatar->Unknown318.empty()) {
		if (Get_Interface_Mesh()->Unknown_5BA320(0, false)) {
			StarbaseView->LeaveRequested = true;
			IsDeparting = false;
		}
		if (!UnknownC0.D->Avatar->TeleportMode && UnknownC0.D->Avatar->Is_Avatar_Hidden()) {
			UnknownC0.D->Avatar->Remove();
			UnknownC0.D->NameTag->Set_Hidden(true);
			UnknownC0.D->Avatar->Hide_Avatar(false);
		}
	}
}
static inline bool Unknown_Is_Shown(GadgetClass *gadget) { return(gadget->Is_Mouse_Over() ? gadget->Unknown2C_04 : false); }	// the client makes the bit a bool at each site: bool(...) written in place gives the same bytes  // (Unknown_Is_Shown: inline in 0x63A100 and 0x639630, bit 2 tested, bit 4 returned as the value: and eax, 1; test al, al)  // NAME 1 neutral [gadget 2]: (D10)
// 0x639630 (0x638390's frame: the doors', exit's, terminals', NPCs' and avatars' gadgets lit and their tooltips and cursors while the own avatar stands within reach of them; all unlit while it cannot act)
void StarbaseInterface::Update_Hover()
{
	int i;
	StarbaseView->Hide_Mouse_Text();
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder
	bool busy = false;
	ChatPanelInterface *panel = sclient->ChatPanel.Peek();
	if (panel) {
		if (Settings_Accessor()->Unknown34) busy = true;
		else {
			busy = false;
			if (panel->UnknownEC) busy = true;
		}
	}
	if (!UnknownC0.D->Avatar || UnknownC0.D->Avatar->TeleportMode || AwaitingCamera || IsSuspended || Unknown1FE || Unknown1FF || IsArriving || IsDeparting || !UnknownC0.D->Avatar->Unknown318.empty() || StarbaseView->Is_Any_Interface_Active() || SymbolChatMenu->Active || !sclient->Unknown_74B5E0()) {
		if (ExitGadget) {
			ExitGadget->Enable(false);
		}
		for (i = 0; i < 4; i++) {
			if (FacilityGadgets[i]) {
				FacilityGadgets[i]->Enable(false);
			}
		}
		for (i = 0; i < 14; i++) {
			if (NPCSlots[i]) {
				NPCSlots[i]->Gadget->Enable(false);
			}
		}
		UIStarbaseUnknownD4Map::iterator it;	// NAME 2 builder
		for (it = UnknownD4.begin(); it != UnknownD4.end(); ++it) {
			UIStarbaseUnknownCCClass *savatar = (*it).second;	// NAME 2 builder
			FAIL_IF(!savatar) continue;
			if (savatar->Gadget) {
				savatar->Gadget->Enable(false);
			}
		}
		return;
	}
	if (IsMouseSteering) {
		return;
	}

	for (i = 0; i < 4; i++) {
		GadgetClass *gadget = DoorGadgets[i];	// NAME 2 builder
		if (gadget && Unknown_Is_Shown(gadget) && Is_Within_Range(UnknownC0.D->Avatar.Peek(), ((RenderObjGadgetClass *)gadget)->Peek_Render_Obj(), 10.0f)) {
			if (!busy) {
				sclient->Mouse->Set_Cursor(7);
			}
			StarbaseView->Set_Mouse_Text(Unknown_B8AAFC[Room * 4 + i]);
		}
	}
	if (!Room && ExitGadget) {
		if (Unknown_Is_Shown(ExitGadget) && Is_Within_Range(UnknownC0.D->Avatar.Peek(), ((RenderObjGadgetClass *)ExitGadget)->Peek_Render_Obj(), 100.0f)) {
			Is_Within_Range(UnknownC0.D->Avatar.Peek(), ((RenderObjGadgetClass *)ExitGadget)->Peek_Render_Obj(), 100.0f);
			ExitGadget->Enable(true);
			if (!busy) {
				sclient->Mouse->Set_Cursor(7);
			}
			StarbaseView->Set_Mouse_Text("Exit Starbase");
		} else {
			ExitGadget->Enable(false);
		}
	}
	for (i = 0; i < 4; i++) {

		if (FacilityGadgets[i]) {
			if (Unknown_Is_Shown(FacilityGadgets[i]) && Is_Within_Range(UnknownC0.D->Avatar.Peek(), ((RenderObjGadgetClass *)FacilityGadgets[i])->Peek_Render_Obj(), 5.0f)) {

				StarbaseFacilityClass *facility = RoomInfo->Find_Facility(i);
				FAIL_IF(!facility) {
					FacilityGadgets[i]->Enable(false);
					continue;
				}
				FacilityGadgets[i]->Enable(true);
				StarbaseView->Set_Mouse_Text(FacilityNames[facility->Type]);
				if (!busy) sclient->Mouse->Set_Cursor(6);
			} else {
				FacilityGadgets[i]->Enable(false);
			}
		}
	}
	for (i = 0; i < 14; i++) {

		if (NPCSlots[i] && NPCSlots[i]->Gadget) {
			GadgetClass *gadget = NPCSlots[i]->Gadget;	// NAME 2 builder
			RenderObjClass *obj = NULL;
			if (NPCSlots[i]->Avatar) {
				obj = NPCSlots[i]->Avatar.Peek();
			} else if (NPCSlots[i]->AmbientAvatar) {
				obj = NPCSlots[i]->AmbientAvatar.Peek();
			}
			if (Unknown_Is_Shown(gadget) && !((RenderObjGadgetClass *)gadget)->Peek_Render_Obj()->Is_Hidden() && Is_Within_Range(UnknownC0.D->Avatar.Peek(), obj, 6.0f)) {
				NPCSlots[i]->Gadget->Enable(true);
				if (!obj) StarbaseView->Set_Mouse_Text("Black Market");
				if (!busy) sclient->Mouse->Set_Cursor(5);
			} else {
				NPCSlots[i]->Gadget->Enable(false);
			}
		}
	}
	UIStarbaseUnknownD4Map::iterator it;	// NAME 2 builder



	for (it = UnknownD4.begin(); it != UnknownD4.end(); it++) {
		UIStarbaseUnknownCCClass *savatar = (*it).second;	// NAME 2 builder
		FAIL_IF(!savatar) continue;
		if (savatar->Gadget) {
			if (Unknown_Is_Shown(savatar->Gadget) && Is_Within_Range(UnknownC0.D->Avatar.Peek(), savatar->Avatar.Peek(), 6.0f)) {
				if (!busy) {
					sclient->Mouse->Set_Cursor(5);
				}
				if (!savatar->Is_Busy() && !Is_Avatar_Leaving(savatar->AvatarID)) {
					StarbaseView->Set_Mouse_Text("");
					savatar->Gadget->Enable(true);
				} else {
					StarbaseView->Set_Mouse_Text("Busy");
					savatar->Gadget->Enable(false);
				}
			} else {
				savatar->Gadget->Enable(false);
			}
		}
	}
}


// 0x63A100
void StarbaseInterface::Update_Movement()
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder
	FAIL_IF(!sclient) return;
	ChatPanelInterface *panel = sclient->ChatPanel.Peek();
	bool busy = false;
	if (panel) {
		busy = Settings_Accessor()->Unknown34 || panel->UnknownEC;

	}
	if (!Unknown_42EC60(2, 0)) {
		IsMouseSteering = false;
	}
	if (!UnknownC0.D->Avatar || UnknownC0.D->Avatar->TeleportMode || AwaitingCamera || IsSuspended || Unknown1FE || Unknown1FF || IsArriving || IsDeparting
		|| UnknownC0.D->Avatar->Unknown318.size() || StarbaseView->Is_Any_Interface_Active() || SymbolChatMenu->Active || !sclient->Unknown_74B5E0()) {
		if (sclient->Mouse->Get_Cursor() != 2 && sclient->Mouse->Get_Cursor() < 0x16 && !busy) {
			sclient->Mouse->Set_Cursor(2);
		}
		if (!UnknownC0.D->Avatar->Unknown318.size()) {
			if (UnknownC0.D->Avatar != NULL) {
				UnknownC0.D->Avatar->Stop_All_Movement();
			}
			MoveForwardHeld = false;
			MoveBackwardHeld = false;
			TurnLeftHeld = false;
			TurnRightHeld = false;
			TiltUpHeld = false;
			TiltDownHeld = false;
			IsMouseSteering = false;
			IsAutoForward = false;
		}
		return;
	}
	if (sclient->ChatPanel->ChatInt->Unknown_570F20()) {
		MoveForwardHeld = false;
		MoveBackwardHeld = false;
		TurnLeftHeld = false;
		TurnRightHeld = false;
		TiltUpHeld = false;
		TiltDownHeld = false;
	}
	float x;
	float y;
	Unknown_42ECF0(&x, &y);
	bool key = Unknown_42EC60(0x11, 0);
	if (OptionManagerClass::Instance->Get_Bool("Starbase_Default_Run")) {
		UnknownC0.D->Avatar->Set_Running(true);
	} else {
		UnknownC0.D->Avatar->Set_Running(false);
	}
	if (IsMouseSteering) {
		bool top = y < 0.5f;
		bool middle;
		if (x <= 0.4f || x >= 0.6f) {
			middle = false;
		} else {
			middle = true;
		}
		if (x <= 0.2f || x >= 0.8f || key) {
			if (!IsAutoForward) {
				UnknownC0.D->Avatar->Stop_Forward_Backward();
			}
		} else {
			if (middle && sclient->Mouse->Get_Cursor() != 0x12 && !busy) {
				sclient->Mouse->Set_Cursor(0x12);
			}
			if ((bool)(((unsigned int)UnknownC0.D->Avatar->MoveFlags >> 1) & 1)) {
				UnknownC0.D->Avatar->Move_Forward(false);
			} else {
				UnknownC0.D->Avatar->Move_Forward(true);
			}
		}
		if (y < 0.5f) {
			UnknownC0.D->Avatar->Tilt_Up(0.5f - y);
		} else if (y > 0.5f) {
			UnknownC0.D->Avatar->Tilt_Down(y - 0.5f);
		}
		if (x < 0.5f) {
			if (key) {
				UnknownC0.D->Avatar->Stop_Turn();
				UnknownC0.D->Avatar->Orbit_Left(0.5f - x);
			} else {
				UnknownC0.D->Avatar->Stop_Orbit();
				UnknownC0.D->Avatar->Turn_Left(0.5f - x);
			}
			if (middle) {
				return;
			}
			if (top) {
				if (sclient->Mouse->Get_Cursor() != 0x11 && !busy) {
					sclient->Mouse->Set_Cursor(0x11);
				}
				return;
			}
			if (sclient->Mouse->Get_Cursor() != 0x0F && !busy) {
				sclient->Mouse->Set_Cursor(0x0F);
			}
			return;
		}
		if (x > 0.5f) {
			if (key) {
				UnknownC0.D->Avatar->Stop_Turn();
				UnknownC0.D->Avatar->Orbit_Right(x - 0.5f);
			} else {
				UnknownC0.D->Avatar->Stop_Orbit();
				UnknownC0.D->Avatar->Turn_Right(x - 0.5f);
			}
			if (middle) {
				return;
			}
			if (top) {
				if (sclient->Mouse->Get_Cursor() != 0x13 && !busy) {
					sclient->Mouse->Set_Cursor(0x13);
				}
				return;
			}
			if (sclient->Mouse->Get_Cursor() != 0x15 && !busy) {
				sclient->Mouse->Set_Cursor(0x15);
			}
		}
		return;
	}
	if (sclient->Mouse->Get_Cursor() != 2 && (Unknown_Is_Shown(ViewButton) || sclient->Mouse->Get_Cursor() < 0x16) && !busy) {
		sclient->Mouse->Set_Cursor(2);
	}
	if (MoveForwardHeld) {
		if ((bool)(((unsigned int)UnknownC0.D->Avatar->MoveFlags >> 1) & 1)) {
			UnknownC0.D->Avatar->Move_Forward(false);
		} else {
			UnknownC0.D->Avatar->Move_Forward(true);
		}
	} else if (MoveBackwardHeld) {
		if (UnknownC0.D->Avatar->MoveFlags & 1) {
			UnknownC0.D->Avatar->Move_Backward(false);
		} else {
			UnknownC0.D->Avatar->Move_Backward(true);
		}
	} else if (!IsAutoForward) {
		UnknownC0.D->Avatar->Stop_Forward_Backward();
	}
	if (TurnRightHeld) {
		if (key) {
			UnknownC0.D->Avatar->Stop_Turn();
			UnknownC0.D->Avatar->Orbit_Right(1.0f);
		} else {
			UnknownC0.D->Avatar->Stop_Orbit();
			UnknownC0.D->Avatar->Turn_Right(1.0f);
		}
	} else if (TurnLeftHeld) {
		if (key) {
			UnknownC0.D->Avatar->Stop_Turn();
			UnknownC0.D->Avatar->Orbit_Left(1.0f);
		} else {
			UnknownC0.D->Avatar->Stop_Orbit();
			UnknownC0.D->Avatar->Turn_Left(1.0f);
		}
	} else if (x > 0.99f && key) {
		UnknownC0.D->Avatar->Stop_Turn();
		UnknownC0.D->Avatar->Orbit_Right(1.0f);
	} else if (x < 0.01f && key) {
		UnknownC0.D->Avatar->Stop_Turn();
		UnknownC0.D->Avatar->Orbit_Left(1.0f);
	} else {
		UnknownC0.D->Avatar->Stop_Orbit();
		UnknownC0.D->Avatar->Stop_Turn();
	}
	if (TiltUpHeld) {
		UnknownC0.D->Avatar->Tilt_Up(1.0f);
	} else if (TiltDownHeld) {
		UnknownC0.D->Avatar->Tilt_Down(1.0f);
	} else if (y > 0.99f && key) {
		UnknownC0.D->Avatar->Tilt_Down(1.0f);
	} else if (y < 0.01f && key) {
		UnknownC0.D->Avatar->Tilt_Up(1.0f);
	} else {
		UnknownC0.D->Avatar->Stop_Tilt();
	}
}

// 0x63AAF0
void StarbaseInterface::Update_Avatars()
{
	if (UnknownC0.D->Avatar) {
		UnknownC0.D->Avatar->Unknown_1C4();
		if (UnknownC0.D->Avatar->Unknown318.size() == 0) {
			Resolve_Collision(UnknownC0.D->Avatar);
		}
		Drop_To_Floor(UnknownC0.D->Avatar.Peek());
	}
	for (int i = 0; i < 14; i++) {
		if (NPCSlots[i]) {
			if (NPCSlots[i]->Avatar) {
				NPCSlots[i]->Avatar->Unknown_1C4();
			}
			if (NPCSlots[i]->AmbientAvatar) {
				NPCSlots[i]->AmbientAvatar->Unknown_1C4();
			}
		}
	}
	UIStarbaseUnknownD4Map::iterator it;	// NAME 2 builder
	for (it = UnknownD4.begin(); it != UnknownD4.end(); ++it) {
		UIStarbaseUnknownCCClass *savatar = (*it).second;	// NAME 5 assert: the 2002 build's '!savatar' (0x604230 l.1973)
		savatar->Avatar->Unknown_1C4();
		Drop_To_Floor(savatar->Avatar.Peek());
	}
}













































































// Forms of 0x63AC60 that hold its bytes: FontSys::Set_Color per colour with four dead Peek() reads after it (the client's stores through the tag, its first Unknown24 = "" assign out of line); FontSys::Set_Color at the guild texts (the client's zero register in the loop); ++it (its frame 0x2C) (FB18's empty slot loop before the tag loop, a device, is gone since FontSys::Change_Color copies TargetColor member by member, FC2 2026-12-12)
// 0x63AC60 (0x638390's frame: the name tags shown or hidden, their guild texts and colours kept up to date)
void StarbaseInterface::Update_Name_Tags()
{
	if (OptionManagerClass::Instance->Get_Bool("Show_Self_Name") && UnknownC0.D->Avatar && !UnknownC0.D->Avatar->Is_Avatar_Hidden()) {
		UnknownC0.D->NameTag->Set_Hidden(false);
		if (UnknownC0.D->GuildText) {
			UnknownC0.D->GuildText->Set_Hidden(false);
		}
		Position_Name_Tags(UnknownC0.D);
		if (Client->Get_Avatar()->Get_Guild_Rank() != UnknownC0.D->GuildRank) {
			if (Client->Is_Guilded()) {
				Client->Get_Avatar()->Unknown_6FFFF0(UnknownC0.D->GuildName);
				Vector3 color;
				Client->Get_Avatar()->Unknown_700670(color);
				UnknownC0.D->GuildText->Change_Color(color);
				UnknownC0.D->GuildRank = Client->Get_Avatar()->Get_Guild_Rank();
			} else {
				UnknownC0.D->GuildName = "";
				UnknownC0.D->GuildRank = -1;
			}
			UnknownC0.D->GuildText->Change_Text(UnknownC0.D->GuildName.c_str(), 0);
		}
	} else {
		UnknownC0.D->NameTag->Set_Hidden(true);
		if (UnknownC0.D->GuildText) {
			UnknownC0.D->GuildText->Set_Hidden(true);
		}
	}

	for (int i = 0; i < 14; i++) {
		if (NPCSlots[i]) {
			Position_Name_Tags(NPCSlots[i]);
		}
	}
	UIStarbaseUnknownD4Map::iterator it;	// NAME 2 builder
	for (it = UnknownD4.begin(); it != UnknownD4.end(); ++it) {
		UIStarbaseUnknownCCClass *savatar = (*it).second;	// NAME 2 builder
		FAIL_IF(!savatar) continue;
		if (StarbaseView->Is_Any_Interface_Active()) {
			if (savatar->NameTag->Unknown440 == 1) {
				savatar->NameTag->Unknown_6CE7D0(2);
			}
			continue;
		}
		Position_Name_Tags(savatar);
		savatar->Update_Chat_Bubble();
		if (savatar->ChatBubbleTime <= 0.0f) {
			if (Is_Group_Member(savatar)) {
				savatar->NameTag->Change_Color(Vector3(0.66f, 0.0f, 0.66f));
			} else {
				savatar->NameTag->Change_Color(Vector3(0.33f, 0.33f, 0.99f));
			}

		}

		ClientObjectClass *object = Get_Client()->As_Space_Client()->Find_Object(savatar->AvatarID);	// (Client through intrface.h's inline Get_Client(), and assign("") below: with them the first Unknown24 = "" assign is out of line as the client's, no dead read, DV2)  // NAME 1 neutral: restates the type
		if (object && object->Get_Guild_Rank() != savatar->GuildRank) {
			if (object->Is_Guilded()) {
				object->Unknown_6FFFF0(savatar->GuildName);
				Vector3 color;
				if (Is_Group_Member(savatar)) {
					color.Set(0.66f, 0.0f, 0.66f);
				} else {
					color.Set(0.33f, 0.33f, 0.99f);
				}
				object->Unknown_700670(color);
				savatar->GuildText->Change_Color(color);
				savatar->GuildRank = object->Get_Guild_Rank();
			} else {
				savatar->GuildName.assign("");
				savatar->GuildRank = -1;
			}
			savatar->GuildText->Change_Text(savatar->GuildName.c_str(), 0);
		}
	}
}

// 0x63B310
void StarbaseInterface::Update_Camera()
{
	if (!Unknown21B && UnknownC0.D->Avatar != NULL && !IsArriving && !IsLeaving && !IsSuspended) {
		Matrix3D tm = UnknownC0.D->Avatar->Get_Camera_Transform();	// NAME 2 builder
		if (UnknownC0.D->Avatar->Unknown2F5 && !AwaitingCamera) {
			tm = Clip_Camera_Transform(tm);
		}
		if (IsCameraReturning) {
			if (StarbaseView->CameraMoveDuration == 0.0f) {
				IsCameraReturning = false;
			}
			StarbaseView->Move_Camera(tm, 1, false);
		} else if (UnknownC0.B < 0 && UnknownC0.A < 0) {
			StarbaseView->Set_Camera_Transform(tm);
		}
	}
}

// 0x63B5A0
void StarbaseInterface::Clear_Mouse_Hover()
{
	SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder
	bool busy = false;
	ChatPanelInterface *panel = client->ChatPanel.Peek();
	if (panel) {
		if (Settings_Accessor()->Unknown34 || panel->UnknownEC) {
			busy = true;
		}
	}
	if (client->Mouse->Get_Cursor() != 2 && !busy) {
		client->Mouse->Set_Cursor(2);
	}
	StarbaseView->Hide_Mouse_Text();
}

// 0x63B630 (0x638500's keys: 2 an NPC slot, 0x11 a terminal, 100 a symbol chat option; the camera turned to it)
void StarbaseInterface::Activate_Target(int type, int index)
{
	UnknownC0.A = -1;
	UnknownC0.B = -1;
	UnknownC0.C = -1;
	switch (type) {
		case 2:
			UnknownC0.B = index;
			UnknownC0.D->Avatar->Stop_All_Movement();
			Face_NPC(UnknownC0.B);
			if (RoomInfo->Find_NPC(UnknownC0.B)->Booth == StarbaseNPCClass::BOOTH_BLACKMKT) {
				StarbaseView->Start_Animation(Create_Peek(((RenderObjGadgetClass *)NPCSlots[UnknownC0.B]->Gadget)->Peek_Render_Obj()), "vb_blackmkt.vb_blackmkt-1", 0, false, false);
				BlackMarketOpen = true;
			}
			StarbaseView->Is_Interface_Active();
			UnknownC0.E = 0x20;
			Send_Avatar_Change();
			break;
		case 0x11:
			if (RoomInfo->Find_Facility(index)->Type == StarbaseFacilityClass::BROWSER && Settings_Accessor()->Unknown34) {
				Client->As_Space_Client()->Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "Cannot activate web terminal while using the embedded browser feature", 0);
				Clear_Mouse_Hover();
				return;
			}
			UnknownC0.A = index;
			UnknownC0.D->Avatar->Stop_All_Movement();
			Face_Facility(UnknownC0.A);
			char name[32];
			if (!Room && ExtraBones) {
				_snprintf(name, sizeof(name), "cam_wterm%02d", index);
				Matrix3D tm = ExtraBones->Get_Bone_Transform(name);
				StarbaseView->Move_Camera(tm, 1, true);
			} else {
				_snprintf(name, sizeof(name), "cam_terminal%02d", index);
				StarbaseView->Move_Camera_To_Bone(name, 1, false, 0);
			}
			AwaitingCamera = true;
			StarbaseView->Is_Interface_Active();
			UnknownC0.E = 0x10;
			Send_Avatar_Change();
			break;
		case 100:
			UnknownC0.C = index;
			SymbolChatMenu->Rebuild_Options();
			SymbolChatMenu->Activate();
			break;
	}
	Clear_Mouse_Hover();
}

// 0x63BA70
bool StarbaseInterface::Is_Within_Range(RenderObjClass *a, RenderObjClass *b, float radius)
{
	Vector3 pa = a->Get_Transform().Get_Translation();
	Vector3 pb = b->Get_Transform().Get_Translation();
	if (Unknown_831E90(pa, 3.0f, pb, radius) < 3.0f) {
		return(true);
	}
	return(false);
}

// 0x63BB10
void StarbaseInterface::Set_Gadget_Sort_Distance(GadgetClass *gadget)
{
	if (gadget && ((RenderObjGadgetClass *)gadget)->RObj && UnknownC0.D->Avatar) {
		Vector3 pos = ((RenderObjGadgetClass *)gadget)->RObj->Get_Transform().Get_Translation();
		int distance = (int)Vector3::Distance(UnknownC0.D->Avatar->Get_Transform().Get_Translation(), pos);	// NAME 2 builder

		if (distance > 999) {
			distance = 999;
		} else if (distance < 1) {
			distance = 1;
		}
		gadget->Set_Sort_Order(distance);
	}
}

// 0x63BC30
void StarbaseInterface::Resolve_Collision(RefCountPtr<AvatarClass> &avatar) {
	int tries = 0;
	Matrix3D tm = avatar->Get_Previous_Transform();	// NAME 2 builder
	while (true) {
		if (tries >= 10) {
			break;
		}
		tries++;
		if (!avatar->Slide_Along_Collision(InterfaceMesh->Peek_Mesh_Object())) {
			break;
		} }
	if (tries >= 10) {
		tm.Set_Translation(LastFreePosition);
		avatar->Unknown330 = tm;
	} else {
		Vector3 pos = tm.Get_Translation();
		if ((pos - LastFreePosition).Length() > 1.0f) {
			LastFreePosition = pos;
		}
	}
}

// 0x63BDB0
// @0x0063BDB0
void StarbaseInterface::Place_Own_Avatar(const Matrix3D &transform)
{
	Matrix3D tm;
	if (!UnknownC0.D->Avatar) {
		return;
	}
	UnknownC0.D->Avatar->Remove();
	StarbaseView->RoomScene.Peek()->Add_Render_Object(UnknownC0.D->Avatar.Peek());
	StarbaseView->RoomScene.Peek()->Add_Light_Environment(UnknownC0.D->Avatar.Peek());
	StarbaseView->Place_Avatar(UnknownC0.D->Avatar, transform, false);
	StarbaseView->Move_Camera(UnknownC0.D->Avatar->Get_Camera_Transform(), 1, 1);
	UnknownC0.D->Avatar->Set_Update_Mode(1);
	UnknownC0.D->Avatar->Unknown230 = false;
	UnknownC0.D->Avatar->Unknown36C = true;
	UnknownC0.D->Avatar->Enable_Shadow(true);
	UnknownC0.D->Avatar->BodyObj->Set_LOD_Bias(100.0f);
	UnknownC0.D->Avatar->Stop_All_Movement();
	Drop_To_Floor(UnknownC0.D->Avatar.Peek());
	if (UnknownC0.D->Avatar != NULL) {
		UnknownC0.D->Avatar->Stop_All_Movement();
	}
	MoveForwardHeld = false;
	MoveBackwardHeld = false;
	TurnLeftHeld = false;
	TurnRightHeld = false;
	TiltUpHeld = false;
	TiltDownHeld = false;
	IsMouseSteering = false;
	IsAutoForward = false;
	if (Unknown_42EC60(2, 0)) {
		IsMouseSteering = true;
	}
	StarbaseView->Get_Saved_Movement_Keys(&MoveForwardHeld, &MoveBackwardHeld, &TurnLeftHeld, &TurnRightHeld, &IsAutoForward);
	if (IsAutoForward && UnknownC0.D != NULL) {
		UnknownC0.D->Avatar->Move_Forward(false);
	}
	tm = UnknownC0.D->Avatar->Unknown330;
	LastFreePosition = tm.Get_Translation();
	StarbaseView->Is_Interface_Active();
	UnknownC0.E = 0x40;
	Send_Avatar_Change();
	PositionSendTimer = 0.0f;
}

// 0x63C080
// @0x0063C080
void StarbaseInterface::Place_Own_Avatar_At_Bone(const char *name, bool snap_camera, bool offset)
{
	Matrix3D tm;
	if (!UnknownC0.D->Avatar) {
		return;
	}
	UnknownC0.D->Avatar->Remove();
	UnknownC0.D->Avatar = NULL;
	unsigned int id = Client->AvatarID;	// NAME 1 neutral: the client's AvatarID, a bare id
	UnknownC0.D->Avatar = Create_Get((AvatarClass *)Client->As_Space_Client()->Get_Avatar_Object(id));
	StarbaseView->RoomScene.Peek()->Add_Render_Object(UnknownC0.D->Avatar.Peek());
	StarbaseView->RoomScene.Peek()->Add_Light_Environment(UnknownC0.D->Avatar.Peek());
	StarbaseView->Place_Avatar_At_Bone(UnknownC0.D->Avatar, name, offset);
	if (snap_camera) {
		StarbaseView->Set_Camera_Transform(UnknownC0.D->Avatar->Get_Camera_Transform());
	} else {
		StarbaseView->Move_Camera(UnknownC0.D->Avatar->Get_Camera_Transform(), 1, 1);
	}
	UnknownC0.D->Avatar->Set_Update_Mode(1);
	UnknownC0.D->Avatar->Unknown230 = false;
	UnknownC0.D->Avatar->Unknown36C = true;
	UnknownC0.D->Avatar->Enable_Shadow(true);
	UnknownC0.D->Avatar->BodyObj->Set_LOD_Bias(100.0f);
	UnknownC0.D->Avatar->Stop_All_Movement();
	Drop_To_Floor(UnknownC0.D->Avatar.Peek());
	if (UnknownC0.D->Avatar != NULL) {
		UnknownC0.D->Avatar->Stop_All_Movement();
	}
	MoveForwardHeld = false;
	MoveBackwardHeld = false;
	TurnLeftHeld = false;
	TurnRightHeld = false;
	TiltUpHeld = false;
	TiltDownHeld = false;
	IsMouseSteering = false;
	IsAutoForward = false;
	if (Unknown_42EC60(2, 0)) {
		IsMouseSteering = true;
	}
	StarbaseView->Get_Saved_Movement_Keys(&MoveForwardHeld, &MoveBackwardHeld, &TurnLeftHeld, &TurnRightHeld, &IsAutoForward);
	if (IsAutoForward && UnknownC0.D != NULL) {
		UnknownC0.D->Avatar->Move_Forward(false);
	}
	tm = UnknownC0.D->Avatar->Unknown330;
	LastFreePosition = tm.Get_Translation();
	if (offset) {
		if (!StarbaseView->Is_Interface_Active()) {
			UnknownC0.E = 0;
			Send_Avatar_Change();
		}
	} else {
		StarbaseView->Is_Interface_Active();
		UnknownC0.E = 0x40;
		Send_Avatar_Change();
	}
	PositionSendTimer = 0.0f;
}

// 0x63C4B0
void StarbaseInterface::Add_Object_At_Bone(RenderObjClass *obj, const char *bone)
{
	Matrix3D tm = InterfaceMesh->Peek_Object()->Get_Bone_Transform(bone);
	((SceneClass *)StarbaseView->RoomScene.Peek())->Add_Render_Object(obj);
	StarbaseView->RoomScene.Peek()->Add_Light_Environment(obj);
	obj->Set_Transform(tm);
}

// 0x63C590
void StarbaseInterface::Update_Doors()
{
	for (int i = 0; i < 4; i++) {
		bool open = false;
		if (DoorGadgets[i]) {
			if (Is_Within_Range(UnknownC0.D->Avatar.Peek(), ((RenderObjGadgetClass *)DoorGadgets[i])->Peek_Render_Obj(), 10.0f)) {


				open = true;
			} else {
				UIStarbaseUnknownD4Map::iterator it;	// NAME 2 builder
				for (it = UnknownD4.begin(); it != UnknownD4.end(); ++it) {
					if (Is_Within_Range((*it).second->Avatar.Peek(), ((RenderObjGadgetClass *)DoorGadgets[i])->Peek_Render_Obj(), 10.0f)) {


						open = true;
						break;
					}
				}
			}
		}
		if ((DoorOpen[i] && !open) || (!DoorOpen[i] && open)) {
			if (StarbaseView->Is_Animation_Done(i + 2)) {
				int column = StarbaseView->Info->Style;	// NAME 2 builder
				char anim[64];
				_snprintf(anim, sizeof(anim), "%sbar06.%sbar06-1", Unknown_B8A950[column], Unknown_B8A950[column]);
				StarbaseView->Start_Animation(DoorModels[i], anim, i + 2, false, !open);
				if (open) SoundLibrary::Play_2D_Sound(Unknown_B8A900[column], 2); else SoundLibrary::Play_2D_Sound(Unknown_B8A928[column], 2);
				DoorOpen[i] = open;
			}
		}
	}
}



























































// 0x63C890
void StarbaseInterface::Remove_All_Avatars()
{
	UIStarbaseUnknownD4Map::iterator it;	// NAME 2 builder
	for (it = UnknownD4.begin(); it != UnknownD4.end(); ++it) {
		UIStarbaseUnknownCCClass *savatar = (*it).second;	// NAME 2 builder
		FAIL_IF(!savatar) continue;

		Message_Info("Sbase", "", __FILE__, __LINE__, "(%s) Clearing avatar %s from room %d", UnknownC0.D->Avatar->Desc.First_Name, savatar->Avatar->Desc.First_Name, Room);
		savatar->Avatar->Clear_Teleport_Effect();
		savatar->Avatar->Clear_Walk_Paths(false);
		savatar->Avatar->Stop_All_Movement();
		if (savatar->Gadget) {
			Unknown64.Remove_Gadget(savatar->Gadget);
		}
		delete savatar;
	}
	UnknownD4.clear();
}


































// (the view's +0x80 layer: 0x63CA50 reads it through the inline StarbaseViewClass::Get_Unknown80 for the button: read directly the view and the avatar swap ecx / edx)
// 0x63CA50 ('(%s) Adding avatar %s in room %d': a known avatar's entry made, its name tags and gadget, into +0xD4)
void StarbaseInterface::Add_Avatar(int id, const Matrix3D &transform, int flags)
{
	InterfaceSortScopeClass scope(this);
	MeshInterfaceClass::Deactivate();
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder
	UIStarbaseUnknownCCClass *savatar = new UIStarbaseUnknownCCClass;
	savatar->AvatarID = id;
	savatar->Avatar = Create_Get(sclient->Get_Avatar_Object(id));
	savatar->Avatar->Set_Transform(transform);
	savatar->Avatar->Unknown330 = transform;
	savatar->Avatar->Enable_Shadow(true);
	savatar->Avatar->Set_Update_Mode(1);
	savatar->Avatar->BodyObj->Set_LOD_Bias(1.0f);
	StarbaseView->Create_Text(savatar->GuildText, 3);
	ClientObjectClass *object = sclient->Find_Object(savatar->AvatarID);	// NAME 2 builder
	if (object && object->Get_Guild_Name()) {
		object->Unknown_6FFFF0(savatar->GuildName);
		Vector3 color(0.33f, 0.33f, 0.99f);
		object->Unknown_700670(color);
		savatar->GuildText->Change_Color(color);
		// (Set_Color: +0x494's colour, then +0x4A4 copied from it)
		savatar->GuildRank = object->Get_Guild_Rank();
	} else {
		savatar->GuildName = "";
	}
	savatar->ActionFlags = flags;
	if (flags & 1) savatar->Avatar->Set_Running(true); else savatar->Avatar->Set_Running(false);
	StarbaseView->Create_Text(savatar->NameTag, 0);
	savatar->Update_Name_Text();
	UnknownD4[id] = savatar;
	savatar->Gadget = new UIMeshBttnClass(savatar->Avatar->BodyObj.Peek(), StarbaseView->Get_Room_Layer(), GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE, 0);
	savatar->Gadget->Unknown2C_0A = true;
	savatar->Gadget->Set_Last_Sort_Group(true);
	Get_Unknown64().Unknown_6870E0(savatar->Gadget, id + 100, View, true, true);
	((SceneClass *)StarbaseView->RoomScene.Peek())->Add_Render_Object(savatar->Avatar.Peek());
	StarbaseView->RoomScene.Peek()->Add_Light_Environment(savatar->Avatar.Peek());
	MeshInterfaceClass::Activate();
	if (flags & 0x40) {
		savatar->Avatar->Trigger_Teleport(2);
	}
	Message_Info("Sbase", "", __FILE__, __LINE__, "(%s) Adding avatar %s in room %d", UnknownC0.D->Avatar->Get_Desc()->First_Name, savatar->Avatar->Get_Desc()->First_Name, Room);
}

// 0x63CF30
void StarbaseInterface::Change_Avatar_Room(int avatar_id, int new_room)
{
	for (std::list<UIStarbaseUnknownECStruct *>::iterator it = LeavingAvatars.begin(); it != LeavingAvatars.end(); ++it) {	// NAME 2 builder
		if (avatar_id == (*it)->ID) {
			return;
		}
	}
	UIStarbaseUnknownECStruct *entry = new UIStarbaseUnknownECStruct(avatar_id);
	LeavingAvatars.insert(LeavingAvatars.end(), entry);	// (inlined with its _Construct 0x644B50 called; push_back's extra layer calls insert out of line)
	if (Room == 0 && new_room == -1) {
		UIStarbaseUnknownD4Map::const_iterator found = UnknownD4.find(avatar_id);	// NAME 2 builder
		if (found != UnknownD4.end()) {
			UIStarbaseUnknownCCClass *savatar = (*found).second;	// NAME 2 builder
			if (savatar) {
				savatar->Avatar->Clear_Teleport_Effect();
				savatar->Avatar->Trigger_Teleport(3);
			}
		}
	}
}



// 0x63D060
void StarbaseInterface::Remove_Avatar(unsigned int id)
{
	MeshInterfaceClass::Deactivate();
	UIStarbaseUnknownD4Map::iterator it;	// NAME 2 builder
	it = UnknownD4.find(id);
	if (it != UnknownD4.end()) {
		UIStarbaseUnknownCCClass *savatar = (*it).second;	// NAME 2 builder
		if (savatar) {
			Message_Info("Sbase", "", __FILE__, __LINE__, "(%s) Removing avatar %s from room %d", UnknownC0.D->Avatar->Desc.First_Name, savatar->Avatar->Desc.First_Name, Room);
			savatar->Avatar->Clear_Teleport_Effect();
			if (savatar->Gadget) {
				Unknown64.Remove_Gadget(savatar->Gadget);
			}
			delete savatar;
		}
		UnknownD4.erase(id);
	}
	MeshInterfaceClass::Activate();
}

// 0x63D1F0
void StarbaseInterface::Move_Avatar(int id, Matrix3D transform, int flags)
{
	UIStarbaseUnknownD4Map::const_iterator it = UnknownD4.find(id);	// NAME 2 builder
	if (it != UnknownD4.end()) {
		UIStarbaseUnknownCCClass *savatar = (*it).second;	// NAME 2 builder
		if (savatar) {
			savatar->Avatar->Add_Walk_Goal(transform, true);
			savatar->ActionFlags = flags;
			if (flags & 1) {
				savatar->Avatar->Set_Running(true);
			} else {
				savatar->Avatar->Set_Running(false);
			}
		}
	}
}

// 0x63D280
UIStarbaseUnknownCCClass *StarbaseInterface::Find_Avatar(unsigned int id)
{
	UIStarbaseUnknownD4Map::const_iterator found = UnknownD4.find(id);	// NAME 2 builder
	if (found != UnknownD4.end()) return((*found).second); return(NULL);	// (find inlined, its buckets' size() 0x644470 called)
}

// 0x63D2F0
// @0x0063D2F0
void StarbaseInterface::Face_NPC(int index)
{
	if (NPCSlots[index]->Avatar != NULL) {
		Matrix3D tm1 = NPCSlots[index]->Avatar->Get_Transform();	// NAME 1 neutral: a working transform
		Matrix3D tm2 = UnknownC0.D->Avatar->Get_Transform();
		Vector3 diff = tm2.Get_Translation() - tm1.Get_Translation();
		diff.Normalize();
		Vector3 z = tm2.Get_Z_Vector();
		Vector3 cross = Vector3::Cross_Product(z, diff);
		tm1.Set(diff, cross, z, tm1.Get_Translation());
		NPCSlots[index]->Avatar->Set_Walk_Goal(tm1);
		tm2.Set(-diff, -cross, z, tm2.Get_Translation());
		UnknownC0.D->Avatar->Set_Walk_Goal(tm2);
		StarbaseView->Move_Camera(UnknownC0.D->Avatar->Get_Dialogue_Camera(NPCSlots[index]->Avatar.Peek()), 1, 1);
		AwaitingCamera = true;
	}
	if (NPCSlots[index]->AmbientAvatar != NULL) {
		NPCSlots[index]->AmbientAvatar->Unknown_78A080();
		NPCSlots[index]->AmbientAvatar->Set_Sequential(false);
		Matrix3D tm1 = NPCSlots[index]->AmbientAvatar->Get_Transform();	// NAME 1 neutral: a working transform
		Matrix3D tm2 = UnknownC0.D->Avatar->Get_Transform();
		Vector3 diff = tm2.Get_Translation() - tm1.Get_Translation();
		diff.Normalize();
		Vector3 z = tm2.Get_Z_Vector();
		Vector3 cross = Vector3::Cross_Product(z, diff);
		tm1.Set(diff, cross, z, tm1.Get_Translation());
		NPCSlots[index]->AmbientAvatar->Set_Walk_Goal(tm1);
		tm2.Set(-diff, -cross, z, tm2.Get_Translation());
		UnknownC0.D->Avatar->Set_Walk_Goal(tm2);
		StarbaseView->Move_Camera(UnknownC0.D->Avatar->Get_Dialogue_Camera(NPCSlots[index]->AmbientAvatar.Peek()), 1, 1);
		AwaitingCamera = true;
	}
}

enum { MAX_FACILITY = 4 };	// the facility gadgets +0xF8 / +0x108 (0x63DCD0's FAIL_IF 'facility < 0 || facility >= MAX_FACILITY')  // NAME 2 builder: the FAIL_IF's

































// 0x63DCD0
void StarbaseInterface::Face_Facility(int facility)
{
	FAIL_IF(facility < 0 || facility >= MAX_FACILITY) return;
	if (FacilityGadgets[facility] && FacilityModels[facility]) {
		Matrix3D tm1 = FacilityModels[facility]->Get_Transform();	// NAME 1 neutral: a working transform
		Matrix3D tm = UnknownC0.D->Avatar->Get_Transform();
		Vector3 diff = tm1.Get_Translation() - tm.Get_Translation();
		diff.Normalize();
		Vector3 z = tm.Get_Z_Vector();
		Vector3 cross = Vector3::Cross_Product(z, diff);
		tm.Set(diff, cross, z, tm.Get_Translation());
		UnknownC0.D->Avatar->Set_Walk_Goal(tm);
	}
}

// (0x63DFE0: the avatar through the inline layer 0x63D280 (no caller in the client): its find 0x643E60 and both const_iterator conversions 0x6439B0 out of line as the client, FO1 2026-12-11)
// 0x63DFE0 (0x638390's frame: the symbol chat menu's chosen option for the avatar UnknownC0.C: 2 a chat to it, 3 a trade
// (ACTION 20), 4 ACTION 10)
void StarbaseInterface::Update_Symbol_Chat_Choice()
{
	if (SymbolChatMenu->Is_Active()) {
		if (StarbaseView->Is_Any_Interface_Active()) {
			SymbolChatMenu->Deactivate();
		}
		SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder
		// (0x63D280, which has no caller in the client, inlined: its find and const_iterator conversions out of line)
		UIStarbaseUnknownCCClass *savatar = Find_Avatar(UnknownC0.C);	// NAME 2 builder
		if (savatar == NULL) {
			sclient->Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "The player you are interacting with has left the area.", 0);
			SymbolChatMenu->Deactivate();
			return;
		}
		if (savatar->Is_Busy()) {
			SymbolChatMenu->Deactivate();
			return;
		}
		int option = SymbolChatMenu->Take_Chosen_Option();	// NAME 2 builder
		if (option) {
			unsigned int target = savatar->AvatarID; switch (option) {	// NAME 2 builder: the avatar the chosen option acts on
				case 3:
					{
						StarbaseViewClass *view = (StarbaseViewClass *)sclient->StarbaseView;
						if (view && view->PTrade && !view->PTrade->Active) {
							sclient->Send_Packet(&ActionPacketClass(sclient->Get_Avatar_ID(), 0x14, target, 0));
						}
					}
					break;
				case 4:
					sclient->Send_Packet(&ActionPacketClass(sclient->Get_Avatar_ID(), 10, target, 0));
					break;
				case 2:
					if (savatar->Avatar) {
						sclient->ChatPanel->Unknown_5658B0(savatar->Avatar->Desc.First_Name);
						sclient->Unknown_744E70(false);
					}
					break;
			}
			SymbolChatMenu->Deactivate();
			Stop_Movement();
		}
	}
}

// (0x63E2B0: the matrix in its own block gives the flag test's own load of the avatar; the position through a Matrix3D copy gives the client's y / z int copies into its Row[1][3] / Row[2][3])
// 0x63E2B0
void StarbaseInterface::Send_Avatar_Change()	// NAME 1 neutral: sends the own avatar's Starbase_Avatar_Change packet; no thunk name to test (sbaseview.h's declaration)
{
	if (!HasLeftRoom) {
		int flags = UnknownC0.E;	// NAME 2 builder: the packet's flags
		if (UnknownC0.D->Avatar->Unknown2F4) {
			flags |= 1;
		}
		float orient; { Matrix3D tm = UnknownC0.D->Avatar->Unknown330;	// NAME 2 builder [orient 2, tm 2]: the avatar's heading and transform
		orient = tm.Get_Z_Rotation(); }
		Vector3 position = Matrix3D(UnknownC0.D->Avatar->Unknown330).Get_Translation();	// NAME 2 builder: the avatar's position
		SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder
		int room = -1;	// NAME 2 builder: the room sent (-1 outside)
		if (Room >= 0) {
			room = Room;
		}
		client->Send_Packet(&Starbase_Avatar_ChangePacketClass(Client->Get_Avatar_ID(), room, orient, &position, flags));
		Update_Gadget_Sort_Orders();
	}
}

































// 0x63E4B0
void StarbaseInterface::Send_Room_Change(int new_room, int old_room)
{
	int room = -1;
	int old = -1;
	if (new_room >= 0) {
		room = new_room;
	}
	if (old_room >= 0) {
		old = old_room;
	}
	SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder
	client->Send_Packet(&StarbaseAvatarRoomChangePacketClass(Client->Get_Avatar_ID(), room, old));
	Message_Info("Sbase", "", __FILE__, __LINE__, "(%s) Changing room from %d to %d", UnknownC0.D->Avatar->Desc.First_Name, old, room);
}

// 0x63E5C0
void StarbaseInterface::Update_Starbase_Avatar(int avatar_id, float orient, Vector3 *position, int action)
{
	for (std::list<UIStarbaseUnknownECStruct *>::iterator it = LeavingAvatars.begin(); it != LeavingAvatars.end(); ++it) {	// NAME 2 builder
		if (avatar_id == (*it)->ID) {
			return;
		}
	}
	SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder
	if (client && client->AvatarID != avatar_id) {
		UIStarbaseUnknownD4Map::const_iterator found; Matrix3D tm(true);	// (declared before the matrix: Rotate_Z's x87 order as the client's; a key tie, exact at 48 of 64 key shifts, verify's among them)  // NAME 2 builder [found, tm]
		tm.Rotate_Z(orient);
		tm.Set_Translation(*position);
		found = UnknownD4.find(avatar_id);
		UIStarbaseUnknownCCClass *savatar = found != UnknownD4.end() ? (*found).second : NULL;	// NAME 2 builder
		if (!savatar) {
			if (client->Unknown_74C960(avatar_id)) {
				Add_Avatar(avatar_id, tm, action);
			}
		} else {
			Move_Avatar(avatar_id, tm, action);
		}
	}
}

// (0x63E770: the avatar through the inline layer 0x63D280 as 0x63DFE0; the avatar read through RefCountPtr's -> at each test spends the budget that sends end()'s const_iterator conversion 0x6439B0 out of line, FO1 2026-12-11)
// (0x63E770: earlier rounds' forms (a file-static find layer, dead size() reads, inline_depth, statement shapes) in docs/attempts/63E770)
// 0x63E770
void StarbaseInterface::Update_Leaving_Avatars()	// NAME 1 neutral
{
	float time = WW3D::Get_Frame_Time();	// NAME 2 builder: the frame's seconds (scaled on its own line: the client's qword stores before push ebx)
	time /= 1000.0f;
	std::list<UIStarbaseUnknownECStruct *>::iterator it = LeavingAvatars.begin();	// NAME 1 neutral
	while (it != LeavingAvatars.end()) {
		UIStarbaseUnknownECStruct *entry = *it;	// NAME 2 builder
		entry->Time += time;
		UIStarbaseUnknownCCClass *savatar = Find_Avatar(entry->ID);	// NAME 2 builder
		if (savatar) {
			if (savatar->Avatar->Unknown318.size() && entry->Time <= 10.0f) {
				++it;
				continue;
			}
			if (savatar->Avatar->TeleportMode && entry->Time <= 10.0f) {
				++it;
				continue;
			}
		}
		Remove_Avatar(entry->ID);
		delete entry;
		it = LeavingAvatars.erase(it);
	}
}

// 0x63E8F0
bool StarbaseInterface::Is_Avatar_Leaving(int id)
{
	for (std::list<UIStarbaseUnknownECStruct *>::iterator it = LeavingAvatars.begin(); it != LeavingAvatars.end(); ++it) {	// NAME 2 builder
		if (id == (*it)->ID) {
			return(true);
		}
	}
	return(false);
}

// (move *= Fraction, out.Set_Translation(start.Get_Translation()) + out.Adjust_Translation(move), then midpoint with +0x1BC)
// 0x63E930 (0x63B310: the camera transform pulled in against the room's model: a 0.5 box swept from above the avatar's
// head to the camera; on a hit the camera halfway between the hit and the last camera position +0x1BC, kept there)
Matrix3D StarbaseInterface::Clip_Camera_Transform(const Matrix3D &tm)
{
	CastResultStruct result;
	Matrix3D start(true);
	AvatarClass *avatar = UnknownC0.D->Avatar.Peek();
	start.Set_Translation(avatar->Get_Transform().Get_Translation());
	start.Adjust_Z_Translation(UnknownC0.D->Avatar.Peek()->Get_Avatar_Height(true) + 1.0f);
	Vector3 move = tm.Get_Translation() - start.Get_Translation();
	OBBoxClass box(Vector3(0.0f, 0.0f, 0.0f), Vector3(0.5f, 0.5f, 0.5f));
	OBBoxClass world;
	OBBoxClass::Transform(start, box, &world);
	OBBoxCollisionTestClass test(world, move, &result, COLLISION_TYPE_0);
	Matrix3D model_tm = InterfaceMesh->Peek_Mesh_Object()->Get_Transform();	// NAME 2 builder: model transform inverted for the local box test
	Matrix3D inv;
	model_tm.Get_Orthogonal_Inverse(inv);
	OBBoxCollisionTestClass local_test(test, inv);
	Matrix3D out = tm;
	if (InterfaceMesh->Peek_Mesh_Object()->Cast_OBBox(local_test)) {
		move *= result.Fraction; out.Set_Translation(start.Get_Translation()); out.Adjust_Translation(move);
		out.Set_Translation((out.Get_Translation() + LastCameraTransform.Get_Translation()) * 0.5f);
	}
	LastCameraTransform = out;
	return(out);
}

// The hit returned as "? true : false": the client tests it again (test al, al; setne al) after Cast_OBBox (O7)
// 0x63F0D0 (0x63F490: the room's model between two points: a 0.1 box swept from one to the other)
bool StarbaseInterface::Is_View_Blocked(const Vector3 &from, const Vector3 &to)
{
	CastResultStruct result;
	Matrix3D start(true);
	start.Set_Translation(from);
	Vector3 move = to - from;
	OBBoxClass box(Vector3(0.0f, 0.0f, 0.0f), Vector3(0.1f, 0.1f, 0.1f));
	OBBoxClass world;
	OBBoxClass::Transform(start, box, &world);
	OBBoxCollisionTestClass test(world, move, &result, COLLISION_TYPE_0);
	Matrix3D model_tm = InterfaceMesh->Peek_Mesh_Object()->Get_Transform();	// NAME 2 builder: model transform inverted for the local box test
	Matrix3D inv;
	model_tm.Get_Orthogonal_Inverse(inv);
	OBBoxCollisionTestClass local_test(test, inv);
	return(InterfaceMesh->Peek_Mesh_Object()->Cast_OBBox(local_test) ? true : false);
}
#include "unknown_585920.h"	// Unknown_585FD0: a point to the screen (cdecl)
// (0.0f stored to [2][3] in both branches of screen.Z < 0.0f so VC6 keeps 0.0f on x87; WWMath::Min(2.0f, 25.0f/distance))
// 0x63F490 (0x63AC60: an avatar's name tags put on the screen above its 'ROOTTRANSFORM' bone, sized by its distance from
// the camera (25 / distance, at most 2), hidden when it is too far or the room's model is between them)
void StarbaseInterface::Position_Name_Tags(UIStarbaseUnknownCCClass *savatar)
{
	if (!savatar->Avatar && !savatar->AmbientAvatar) {
		return;
	}
	if (!savatar->NameTag) {
		return;
	}
	if (StarbaseView->Is_Window_Active()) {
		savatar->NameTag->Set_Hidden(true);
		return;
	}
	Matrix3D tm(true);
	if (savatar->Avatar) {
		tm = savatar->Avatar->Get_Bone_Transform("ROOTTRANSFORM");
		tm.Adjust_Z_Translation(savatar->Avatar->Get_Avatar_Height(true) + 1.5f);
	} else if (savatar->AmbientAvatar) {
		tm = savatar->AmbientAvatar->Get_Bone_Transform("ROOTTRANSFORM");
		tm.Adjust_Z_Translation(savatar->AmbientAvatar->Get_Avatar_Height(true) + 1.5f);
	}
	Vector3 screen;
	Unknown_585FD0(StarbaseView->RoomCamera.Peek(), tm.Get_Translation(), &screen);
	Matrix3D tag_tm = savatar->NameTag->Get_Transform();
	if (screen.Z < 0.0f) {
		tag_tm[0][3] = screen.X * 640.0f;
		tag_tm[1][3] = screen.Y * -480.0f;
		tag_tm[2][3] = 0.0f;
	} else {
		tag_tm[0][3] = 3000.0f;
		tag_tm[1][3] = 3000.0f;
		tag_tm[2][3] = 0.0f;
	}
	savatar->NameTag->Set_Transform(tag_tm);
	if (savatar->GuildText) {
		Matrix3D guild(true);
		if (savatar->Avatar) {
			guild = savatar->Avatar->Get_Bone_Transform("ROOTTRANSFORM");
			guild.Adjust_Z_Translation(savatar->Avatar->Get_Avatar_Height(true) + 0.5f);
		} else if (savatar->AmbientAvatar) {
			guild = savatar->AmbientAvatar->Get_Bone_Transform("ROOTTRANSFORM");
			guild.Adjust_Z_Translation(savatar->AmbientAvatar->Get_Avatar_Height(true) + 0.5f);
		}
		Vector3 guild_screen; Unknown_585FD0(StarbaseView->RoomCamera.Peek(), guild.Get_Translation(), &guild_screen);	// NAME 2 builder
		Matrix3D guild_tm; guild_tm = savatar->GuildText->Get_Transform();	// NAME 2 builder
		if (guild_screen.Z < 0.0f) {
			guild_tm[0][3] = guild_screen.X * 640.0f;
			guild_tm[1][3] = guild_screen.Y * -480.0f;
			guild_tm[2][3] = 0.0f;
		} else {
			guild_tm[0][3] = 3000.0f;
			guild_tm[1][3] = 3000.0f;
			guild_tm[2][3] = 0.0f;
		}
		savatar->GuildText->Set_Transform(guild_tm);
	}
	Matrix3D camera_tm = StarbaseView->RoomCamera->Get_Transform();	// NAME 2 builder
	float distance = (tm.Get_Translation() - camera_tm.Get_Translation()).Length();
	float scale = WWMath::Min(2.0f, 25.0f / distance);
	FontSys *tag = savatar->NameTag.Peek(); tag->ScaleRotationAlpha[0] = scale; tag->Unknown4C5 = false;	// NAME 2 builder: the avatar's name tag
	if (savatar->GuildText) {
		FontSys *text = savatar->GuildText.Peek(); text->ScaleRotationAlpha[0] = scale; text->Unknown4C5 = false;	// NAME 2 builder: the second name text (+0x10)
	}
	bool hidden = Is_View_Blocked(camera_tm.Get_Translation(), tm.Get_Translation());	// NAME 2 builder
	if (scale < 0.5f || hidden) {
		if (savatar->NameTag->Unknown440 == 1) {
			savatar->NameTag->Unknown_6CE7D0(2);
		}
		if (savatar->GuildText && savatar->GuildText->Unknown440 == 1) {
			savatar->GuildText->Unknown_6CE7D0(2);
		}
	} else {
		savatar->NameTag->Set_Hidden(false);
		if (savatar->NameTag->Unknown440 == 2) {
			savatar->NameTag->Unknown_6CE7D0(0);
		}
		if (savatar->GuildText) {
			savatar->GuildText->Set_Hidden(false);
		}
		if (savatar->GuildText && savatar->GuildText->Unknown440 == 2) {
			savatar->GuildText->Unknown_6CE7D0(0);
		}
	}
}

// 0x63FCB0 (the frame 0xBC counts two Matrix3D copies, the bone's and the avatar's, both declared before the positions;
// 0x638390's frame: the own avatar within 5 of a door's 'cam_door_*_out' bone leaves the room through it)
void StarbaseInterface::Check_Door_Exit()
{
	for (int i = 0; i < 4; i++) {
		int key = Unknown_B8AABC[Room * 4 + i];
		if (key >= 0 && StarbaseView->Info->Find_Room(key)) {
			char name[32];
			_snprintf(name, sizeof(name), "%s", Unknown_B8AA7C[Room * 4 + i]);
			if (strcmp(name, "") != 0) {
				Matrix3D door_tm = InterfaceMesh->Peek_Mesh_Object()->Get_Bone_Transform(name);	// NAME 2 builder: transform of the named door bone
				Matrix3D tm = UnknownC0.D->Avatar->Get_Transform();
				Vector3 door = door_tm.Get_Translation();
				Vector3 pos = tm.Get_Translation();
				Vector3 diff = pos - door;
				if (WWMath::Sqrt(diff.X * diff.X + diff.Y * diff.Y) < 5.0f) {
					int room = Unknown_B8AB3C[Room * 4 + i];
					StarbaseView->Is_Interface_Active();
					UnknownC0.E = 4;
					Send_Avatar_Change();
					Send_Room_Change(room, Room);
					StarbaseView->Save_Movement_Keys(MoveForwardHeld, MoveBackwardHeld, TurnLeftHeld, TurnRightHeld, IsAutoForward);
					StarbaseView->Request_Room(room);
					Stop_Movement();
					HasLeftRoom = true;
					(View->Unknown_30())->AvatarOffset = Vector3(diff.X * 0.9f, diff.Y * 0.9f, 0);
				}
			}
		}
	}
}

// 0x63FF80
void StarbaseInterface::Update_Timers()
{
	float time = WW3D::Get_Frame_Time() / 1000.0f;	// NAME 2 builder
	if (SortTimer > 0.0f && (SortTimer -= time) < 0.0f) {
		SortTimer = 0.5f;
		Update_Gadget_Sort_Orders();
	}
	if ((UnknownC0.E & 0x40) && UnknownC0.D->Avatar->TeleportMode == 0) {
		if (!StarbaseView->Is_Interface_Active()) {
			UnknownC0.E = 0;
			Send_Avatar_Change();
		}
	}
	if (!IsSuspended) {
		if (!StarbaseView->Is_Any_Interface_Active() && !SymbolChatMenu->Active) {
			if (UnknownC0.D->Avatar->MoveFlags == 0) {
				PositionSendTimer = 0.0f;
				return;
			}
			if (PositionSendTimer >= 0.0f && (PositionSendTimer -= time) < 0.0f) {
				PositionSendTimer = 0.5f;
				Send_Avatar_Change();
			}
		}
	}
}

// 0x640110
void StarbaseInterface::Set_Action_Flags(int state)
{
	if (!StarbaseView->Is_Interface_Active() || state != 0) {
		UnknownC0.E = state;
		Send_Avatar_Change();
	}
}

// 0x640150
void StarbaseInterface::Move_To_Safe_Spot()
{
	Matrix3D tm = InterfaceMesh->Peek_Object()->Get_Bone_Transform("safe_spot");
	tm.In_Place_Pre_Rotate_Z(The_Camera_Random.Get_Float() * (WWMATH_PI * 2.0f));
	UnknownC0.D->Avatar->Set_Transform(tm);
	UnknownC0.D->Avatar->Unknown330 = tm;
	Send_Avatar_Change();
}


















































































































// (0x640360: the ship block through Add_Object_At_Bone gives the client's ??_H, the out-of-line Vector4 constructor 0x468E70, at its first copy only)
// 0x640360
void StarbaseInterface::Update_Ship_Model()
{
	if (RebuildShip) {
		MeshInterfaceClass::Deactivate();
		if (ExitGadget) {
			Unknown64.Remove_Gadget(ExitGadget);
			GadgetClass::Destroy(ExitGadget);
			ExitGadget = NULL;
		}
		if (ShipModel) {
			ShipModel->Remove();
			ShipModel = NULL;
		}
		ClientObjectClass *ship_object = Client->Get_Ship();	// NAME 2 builder: holds Client->Get_Ship()
		if (ship_object) {
			ShipModel = Create_Get(ship_object->Get_Render_Object());
			Unknown_496DB0(ShipModel.Peek());
			ShipModel->Set_LOD_Bias(100.0f);
			RenderObjClass *ship = ShipModel.Peek();	// NAME 2 builder
			Add_Object_At_Bone(ship, "ship");



			Play_State_Animation(ShipModel.Peek(), 1, 1.0f);
			RefCountPtr<RenderObjClass> extents;
			if (ExtraBones) {
				extents = Create_Get(ExtraBones->Get_Sub_Object_By_Name("ship_extents00")); } else {
				G_ASSERT(ExtraBones);
				extents = ShipModel;
			}
			ExitGadget = new UIMeshBttnClass(extents.Peek(), Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE, 3);
			ExitGadget->Set_Last_Sort_Group(true);
			ExitGadget->Unknown2C_0A = true;
			Unknown64.Unknown_6870E0(ExitGadget, 1, View, true, true);
		}
		MeshInterfaceClass::Activate();
		RebuildShip = false;
	} else if (ShipModel) {
		Matrix3D tm = InterfaceMesh->Peek_Object()->Get_Bone_Transform("ship");
		ShipModel->Set_Transform(tm);
	}
}

// 0x640810
void StarbaseInterface::Load_Lights()
{
	int i = 0;
	StarbaseInfoClass *info_list = StarbaseView->Info;	// NAME 2 builder
	int style = info_list->Style;	// NAME 2 builder; was a
	int room = Room;	// NAME 2 builder
	int variant = 1;	// NAME 2 builder; was c: the room model suffix, also used by 0x640D80
	if (RoomInfo->Unknown0B) {
		variant = 3;
	} else if (RoomInfo->Unknown0A) {
		variant = 2;
	}
	Remove_Lights();
	while (true) {
		char name[64];  // NAME 1: neutral
		_snprintf(name, sizeof(name), "D_LIGHT%02d", i);
		if (!InterfaceMesh->Peek_Object()->Get_Bone_Index(name)) {
			break;
		}
		Matrix3D tm = InterfaceMesh->Peek_Object()->Get_Bone_Transform(name);
		LightClass *light = StarbaseLightsManagerClass::Get_Instance()->Create_Light(style, room, variant, i);	// NAME 2 builder
		light->Set_Transform(tm);
		((SceneClass *)StarbaseView->RoomScene.Peek())->Add_Render_Object(light);
		Lights.push_back(light);
		i++;
	}
	if (i) {
		Vector3 color = StarbaseLightsManagerClass::Get_Instance()->Get_Ambient_Color(style, room, variant);	// NAME 2 builder
		Set_Ambient_Color(color);
		float fill = StarbaseLightsManagerClass::Get_Instance()->Unknown_764EA0(style, room, variant);	// NAME 2 builder
		Set_Fill_Intensity(fill);
	} else {
		Matrix3D tm(true);
		tm.Set_Translation(Vector3(100.0f, 50.0f, 10.0f));
		LightClass *light = new LightClass;
		light->Set_Intensity(1.0f);
		light->Set_Force_Visible(true);
		light->Set_Far_Attenuation_Range(0.0, 500.0);
		light->Set_Ambient(Vector3(0.0f, 0.0f, 0.0f));
		light->Set_Specular(Vector3(0.0f, 0.0f, 0.0f));
		light->Set_Diffuse(Vector3(0.8f, 0.6f, 0.4f));
		light->Set_Transform(tm);
		((SceneClass *)StarbaseView->RoomScene.Peek())->Add_Render_Object(light);
		light->Add_Ref();
		Lights.push_back(light);
		Set_Fill_Intensity(0.7f);
	}
}

// Inlined into 0x640810 above, so before the pragma
// 0x640CC0
void StarbaseInterface::Remove_Lights()
{
	for (std::vector<LightClass *>::iterator it = Lights.begin(); it != Lights.end(); it++) {
		LightClass *light = *it;
		light->Remove();
		light->Release_Ref();
	}
	Lights.clear();
}

// 0x640D80
void StarbaseInterface::Get_Light_Set(int *style, int *room, int *variant)
{
	*style = StarbaseView->Info->Style;
	*room = Room;
	if (RoomInfo->Unknown0B) {
		*variant = 3;
	} else {
		*variant = RoomInfo->Unknown0A ? 2 : 1;
	}
}

// 0x640DF0
std::vector<LightClass *> StarbaseInterface::Get_Lights()
{
	return(Lights);
}

// 0x640E90
void StarbaseInterface::Set_Ambient_Color(const Vector3 &color)
{
	StarbaseView->RoomScene.Peek()->Set_Ambient_Color(color);
}

// 0x640EC0
void StarbaseInterface::Set_Fill_Intensity(float fill)
{
	StarbaseView->RoomScene.Peek()->Set_Fill_Intensity(fill);
}

// 0x640EF0
void StarbaseInterface::Select_Light(int index)
{
}

// 0x640F10
void StarbaseInterface::Close_Light_Editing()
{
}

// 0x640F30
void StarbaseInterface::Set_Light_Range(int index, float range)
{
}

// 0x640F50 (the avatar dropped onto the room's model: a 0.5 box swept 50 down from its position at its height)
// (move *= Fraction, then m.Set_Translation(tm.Get_Translation()) + m.Adjust_Translation(move))
// 0x640F50
void StarbaseInterface::Drop_To_Floor(AvatarClass *avatar)
{
	CastResultStruct result;
	Matrix3D tm(true);
	tm.Set_Translation(Matrix3D(avatar->Unknown330).Get_Translation());

	tm.Adjust_Z_Translation(avatar->Get_Avatar_Height(true));
	Vector3 move(0.0f, 0.0f, -50.0f);
	OBBoxClass box(Vector3(0.0f, 0.0f, 0.0f), Vector3(0.5f, 0.5f, 0.5f));
	OBBoxClass world;
	OBBoxClass::Transform(tm, box, &world);
	OBBoxCollisionTestClass test(world, move, &result, COLLISION_TYPE_1);
	Matrix3D model_tm = InterfaceMesh->Peek_Mesh_Object()->Get_Transform();	// NAME 2 builder: model transform inverted for the local box test
	Matrix3D inv;
	model_tm.Get_Orthogonal_Inverse(inv);
	OBBoxCollisionTestClass local_test(test, inv);
	if (InterfaceMesh->Peek_Mesh_Object()->Cast_OBBox(local_test)) {
		move *= result.Fraction; Matrix3D m = avatar->Unknown330;
		m.Set_Translation(tm.Get_Translation()); m.Adjust_Translation(move);
		avatar->Unknown330 = m;
	}
	avatar->Unknown23C = result.SurfaceType;
}

// 0x6415B0
void StarbaseInterface::Start_Arrival()
{
	SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder
	RenderObjClass *ship = ShipModel.Peek();	// NAME 2 builder
	int column = StarbaseView->Info->Style;	// NAME 2 builder
	if (ship) {
		Add_Object_At_Bone(ship, "ship");

	}
	char anim[64];
	if (client->Unknown13C1) {
		if (RoomInfo->Unknown0A) {
			_snprintf(anim, sizeof(anim), "%sa2.%sa2-tele", Unknown_B8A978[column], Unknown_B8A978[column]);
		} else {
			_snprintf(anim, sizeof(anim), "%sa.%sa-tele", Unknown_B8A978[column], Unknown_B8A978[column]);
		}
		Start_Teleport_Effect();
	} else {
		if (RoomInfo->Unknown0A) {
			_snprintf(anim, sizeof(anim), "%sa2.%sa2-in", Unknown_B8A978[column], Unknown_B8A978[column]);
		} else {
			_snprintf(anim, sizeof(anim), "%sa.%sa-in", Unknown_B8A978[column], Unknown_B8A978[column]);
		}
		SoundLibrary::Play_2D_Sound(Unknown_B8A8B0[column], 2);
	}
	InterfaceMesh->Queue_Animation(0, 0, anim, false, 0, 0, 0, -1);
	InterfaceMesh->Process();
	IsSuspended = false;
	IsArriving = true;
	client->Unknown13C1 = false;
}

// The file's later functions, at their asserts' lines (FAIL_IF '!savatar' l.3995)





































































































































// 0x6417D0
void StarbaseInterface::Start_Teleport_Effect()
{
	Create_Ship_Object();
	Vector3 hsv_shift(0.0f, 0.0f, 0.0f);
	EffectClass *effect = Unknown_6E9490(0x30E, Client->Next_Local_ID(), 0, Client->CurrentTime, Client, 1.0f, hsv_shift, 1.0f, -1, 0);	// NAME 2 builder: the EffectClass its initialiser returns
	FAIL_IF(!effect) return;
	UnaryEffectClass *source = effect->As_Unary_Effect();
	if (source) {
		source->Set_Source_Object_ID(ShipObject->Get_Game_ID());
	}
	StarbaseViewClass *view = (StarbaseViewClass *)Client->As_Space_Client()->StarbaseView;	// NAME 1 neutral: restates StarbaseViewClass
	Client->Add_Effect(effect, view->Unknown_5C(), view->RoomCamera.Peek());
	TeleportEffectID = effect->ID;
}

// 0x6418F0
void StarbaseInterface::Create_Ship_Object()
{
	Remove_Ship_Object();




	ShipObject = new ClientObjectClass(Client, 0x29, Client->Next_Local_ID());
	ShipObject->PositionalState = new BonePositionalStateClass(InterfaceMesh->Peek_Object(), ShipObject->PositionalState, "ship");
	ShipObject->Set_Render_Object(ShipModel.Peek(), -1, 1.0f);
	SphereClass sphere = ShipModel->Get_Bounding_Sphere();	// NAME 2 builder
	ShipObject->Set_Radius(sphere.Radius);
	Client->ClientClass::Add_Object(ShipObject);
}

// 0x641AB0
void StarbaseInterface::Remove_Ship_Object()
{
	if (ShipObject) {
		Client->Remove_Object(ShipObject->Get_Game_ID());
		delete ShipObject;
		ShipObject = NULL;
	}
}

// 0x641B00
void StarbaseInterface::Stop_Movement()
{
	if (UnknownC0.D->Avatar != NULL) {
		UnknownC0.D->Avatar->Stop_All_Movement();
	}
	MoveForwardHeld = false;
	MoveBackwardHeld = false;
	TurnLeftHeld = false;
	TurnRightHeld = false;
	TiltUpHeld = false;
	TiltDownHeld = false;
	IsMouseSteering = false;
	IsAutoForward = false;
}

// 0x641B70
void StarbaseInterface::Restore_Movement_Keys()
{
	if (Unknown_42EC60(2, 0)) {
		IsMouseSteering = true;
	}
	StarbaseView->Get_Saved_Movement_Keys(&MoveForwardHeld, &MoveBackwardHeld, &TurnLeftHeld, &TurnRightHeld, &IsAutoForward);
	if (IsAutoForward && UnknownC0.D != NULL) {
		UnknownC0.D->Avatar->Move_Forward(false);
	}
}

// 0x641C00 (the own avatar pushed 5 away from each NPC: the NPC's transform is a Matrix3D copy, the push in place:
// diff *= push, Adjust_Translation; the frame 0x98 counts the copy)
void StarbaseInterface::Keep_Distance_From_NPCs()
{
	if (UnknownC0.D->Avatar) {
		for (int i = 0; i < 14; i++) {
			if (NPCSlots[i] && NPCSlots[i]->Avatar) {
				AvatarClass *npc = NPCSlots[i]->Avatar.Peek();	// NAME 2 builder
				Matrix3D tm = UnknownC0.D->Avatar->Unknown330;
				Matrix3D npc_tm = npc->Get_Transform();
				Vector3 diff = tm.Get_Translation() - npc_tm.Get_Translation();
				float distance = diff.Length();
				if (distance < 5.0f) {
					float push = 5.0f - distance;
					diff.Normalize();
					diff *= push;
					tm.Adjust_Translation(diff);
					UnknownC0.D->Avatar->Unknown330 = tm;
				}
			}
		}
	}
}

// 0x641EB0
bool StarbaseInterface::Is_Group_Member(UIStarbaseUnknownCCClass *savatar)	// NAME 1 neutral
{
	if (savatar && Client->As_Space_Client()->Is_In_Group()) {
		AuxDataClass *aux_data = (AuxDataClass *)Client->As_Space_Client()->AuxData;	// NAME 1 neutral: restates the type
		if (aux_data) {

			const DeltaGroupContainer *group = Find_Valid<DeltaGroupContainer>(aux_data, "GroupInfo");	// NAME 2 builder: the set GroupInfo field
			if (group) {
				for (int i = 0; i < 5; i++) {	// NAME 1 neutral
					if (savatar->AvatarID == ((DeltaGroupMember *)group->Members.Items[i])->GameID.Value) {
						return(true);
					}
				}
			}
		}
	}
	return(false);
}








































// 0x641FA0
void StarbaseInterface::Update_Gadget_Sort_Orders()
{
	int i;
	if (UnknownC0.D->Avatar) {
		MeshInterfaceClass::Deactivate();
		for (i = 0; i < 4; i++) {
			if (DoorGadgets[i]) {
				Set_Gadget_Sort_Distance(DoorGadgets[i]);
			}
		}
		if (Room == 0) {
			Set_Gadget_Sort_Distance(ExitGadget);
		}
		for (i = 0; i < 4; i++) {
			if (FacilityGadgets[i]) {
				Set_Gadget_Sort_Distance(FacilityGadgets[i]);
			}
		}
		for (i = 0; i < 14; i++) {
			if (NPCSlots[i]) {
				Set_Gadget_Sort_Distance(NPCSlots[i]->Gadget);
			}
		}
		UIStarbaseUnknownD4Map::iterator it;	// NAME 2 builder
		for (it = UnknownD4.begin(); it != UnknownD4.end(); ++it) {
			UIStarbaseUnknownCCClass *savatar = (*it).second;	// NAME 2 builder
			FAIL_IF(!savatar) continue;
			Set_Gadget_Sort_Distance(savatar->Gadget);
		}
		MeshInterfaceClass::Activate();
	}
}







// 0x6425D0
void StarbaseInterface::Show_Avatar_Chat_Bubble(const char *name, const Vector3 &color)
{
	UIStarbaseUnknownD4Map::iterator it;	// NAME 2 builder
	for (it = UnknownD4.begin(); it != UnknownD4.end(); ++it) {
		UIStarbaseUnknownCCClass *savatar = (*it).second;	// NAME 2 builder
		FAIL_IF(!savatar) continue;
		if (stricmp(savatar->Avatar->Desc.First_Name, name) == 0) {
			savatar->ChatBubbleTime = 2.0f;
			((FontSys *)savatar->NameTag.Peek())->Change_Text("\".....\"", 0);
			FontSys *tag = (FontSys *)savatar->NameTag.Peek();
			tag->Change_Color(color);

			((FontSys *)savatar->NameTag.Peek())->Unknown_6D8A80(true);
			return;
		}
	}
}

// (0x642740) a lounge NPC's wandering avatar from '<race>starbase_ambient.ini', its section the NPC's first name: the walk points
// Location%02d (OffsetBoneName / DestBoneName bones of ExtraBones), the idle actions Action%02d with their Chance%02d, ExtraName%02d and ExtraAnim%02d
// 0x642740
AvatarAmbientClass *StarbaseInterface::Create_Ambient_Avatar(StarbaseNPCClass *npc)  // NAME 1 neutral
{
	if (!ExtraBones) {
		return(NULL);
	}
	char file_name[64];
	StarbaseInfoClass *info_list = StarbaseView->Info;	// NAME 2 builder
	int style = info_list->Style;	// NAME 2 builder
	_snprintf(file_name, sizeof(file_name), "%sstarbase_ambient.ini", Unknown_B8A950[style]);
	INIClass ini(file_name);
	if (!ini.Is_Loaded()) {
		return(NULL);
	}
	char section[32];
	_snprintf(section, sizeof(section), "%s", npc->Desc.First_Name);
	std::string offset_bone("");
	std::string dest_bone = "";

	StringClass str;
	ini.Get_String(str, section, "OffsetBoneName", "");
	if (!str.Is_Empty()) {
		offset_bone = str;
	}
	ini.Get_String(str, section, "DestBoneName", "");
	if (!str.Is_Empty()) {
		dest_bone = str;
	}
	AvatarAmbientClass *avatar = new AvatarAmbientClass(npc->Unknown1C, &npc->Desc, Get_Client()->As_Space_Client()->Peek_Environment_Map_Manager());	// NAME 2 builder
	bool sequential = false; if (ini.Find_Entry(section, "Sequential")) sequential = ini.Get_Bool(section, "Sequential", false); avatar->Sequential = sequential;
	int min_wait = ini.Get_Int(section, "MinWait", 5); int max_wait = ini.Get_Int(section, "MaxWait", 15); int relocate = ini.Get_Int(section, "RelocateChance", 33); int action = ini.Get_Int(section, "ActionChance", 67); avatar->Unknown_78B530(min_wait, max_wait, relocate, action);
	Matrix3D tm(true);
	Matrix3D start(true);

	char bone[32];
	int i;
	for (i = 0; true; i++) {
		char entry[32]; _snprintf(entry, sizeof(entry), "Location%02d", i);
		if (!ini.Find_Entry(section, entry)) {
			break;
		}
		int location = ini.Get_Int(section, entry, 0);
		if (offset_bone.length()) {
			_snprintf(bone, sizeof(bone), "%s%02d", offset_bone.c_str(), location);
			tm = ExtraBones->Get_Bone_Transform(bone);
			avatar->Unknown_78B010(tm);
		}
		_snprintf(bone, sizeof(bone), "%s%02d", dest_bone.c_str(), location);
		tm = ExtraBones->Get_Bone_Transform(bone);
		avatar->Unknown_78B290(tm);
		if (i == 0) {
			start = tm;
		}
	}
	int top = -1;
	int bottom = 0;
	for (i = 0; true; i++) {
		_snprintf(bone, sizeof(bone), "Action%02d", i);
		if (!ini.Find_Entry(section, bone)) {
			break;
		}
		int anim = ini.Get_Int(section, bone, 200);
		_snprintf(bone, sizeof(bone), "Chance%02d", i);
		top += ini.Get_Int(section, bone, 1);
		std::string extra_name("");
		std::string extra_anim("");
		_snprintf(bone, sizeof(bone), "ExtraName%02d", i);
		ini.Get_String(str, section, bone, "");
		if (!str.Is_Empty()) {
			extra_name = str;
		}
		_snprintf(bone, sizeof(bone), "ExtraAnim%02d", i);
		ini.Get_String(str, section, bone, "");
		if (!str.Is_Empty()) {
			extra_anim = str;
		}
		avatar->Unknown_78AD20(anim, bottom, top, extra_name.c_str(), extra_anim.c_str());
		bottom = top + 1;
	}
	avatar->Set_Transform(start);
	avatar->Unknown330 = start;
	avatar->Enable_Shadow(true);
	avatar->Set_Update_Mode(1);
	avatar->BodyObj->Set_LOD_Bias(1.0f);
	avatar->Set_Running(false);
	return(avatar);
}

// 0x6435E0
void StarbaseInterface::Reload_Own_Avatar()
{
	Matrix3D tm = UnknownC0.D->Avatar->Get_Transform();
	UnknownC0.D->Avatar->Remove();
	UnknownC0.D->Avatar = NULL;
	unsigned int id = Client->AvatarID;	// NAME 1 neutral: the client's AvatarID, a bare id
	UnknownC0.D->Avatar = Create_Get((AvatarClass *)Client->As_Space_Client()->Get_Avatar_Object(id));
	Place_Own_Avatar(tm);
}

















































// 0x6437A0
void StarbaseInterface::Recustomize_Avatar(int avatar_id, AvatarDescriptionClass *desc)
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder
	FAIL_IF(!sclient) return;
	sclient->Unknown_74C530(avatar_id);
	sclient->Unknown_74C3B0(avatar_id, *desc);
	UIStarbaseUnknownD4Map::const_iterator it = UnknownD4.find(avatar_id);	// NAME 2 builder
	if (it != UnknownD4.end()) {
		AvatarClass *avatar = (*it).second->Avatar.Peek();	// NAME 2 builder
		int flags = (*it).second->ActionFlags;	// NAME 2 builder
		Matrix3D tm = avatar->Get_Transform();
		Remove_Avatar(avatar_id);
		Add_Avatar(avatar_id, tm, flags);
	}
}
