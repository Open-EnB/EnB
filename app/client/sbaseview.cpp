#include "shared/auxdata/permstr.h"	// Earth & Beyond client (reconstruction)
#include "shared/auxdata/aux_manu.h"		// first: the manufacturing lab's and the buff's trees, numbered at start-up (0x6A2C30, 0x6A2CB0, 0x6A2D20)
#include "shared/auxdata/aux_roots_buff.h"
#include "fastallocator.h"	// the allocator's totals (0x6A1180)
#include "wwmath.h"
#include "..\shared\g_assert.h"
#include "..\..\ww3d2\rendobj.h"
#include "..\..\ww3d2\scene.h"
#include "..\..\ww3d2\hanim.h"
#include "..\..\ww3d2\assetmgr.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\..\wwaudio\AudibleSound.h"
#include "..\audio\soundlib.h"
#include "dx8vertexbuffer.h"	// the VB totals (0x6A1180; both before fontmanager.h: its dx8wrapper.h would put them 68,000 symbols behind texture.h, see 0x6A1180)
#include "dx8indexbuffer.h"	// the IB totals (0x6A1180)
#include "..\..\ww3d2\camera.h"
#include "fontdatabase.h"
#include "sbaseview.h"
#include "ui_group.h"
#include "fontmanager.h"	// (after sclient.h: the client emits RefCountPtr<CameraClass>'s release 0x6A2530 before RefCountPtr<FontSys>'s 0x6A2570)
#include "local_interface_sort.h"
#include "..\..\ww3d2\light.h"
#include <string>
#include "option.h"
#include "interface_scene.h"
#include "tasks\tsk_login.h"
#include "..\input\input.h"
#include "..\..\ww3d2\predlod.h"
#include "..\packets\pkaction.h"
#include "..\..\ww3d2\layer.h"
#include "ui_buff.h"
#include "ui_ship_cust.h"	// ShipUI (+0x1A0)
#include "avatar.h"	// CharacterViewAvatarClass (0x69DC80 / 0x69DFC0)
#include "ui_manu.h"	// ManufacturingInterface (+0x18C, 0x69F8F0)
#include "ui_chat_panel.h"	// SClient's ChatPanel (0x69F8F0)
#include "..\packets\pksbase.h"	// StarbaseRequestPacketClass (0x69F8F0)
#include "ini.h"	// INIClass (the lights loader 0x6A0590)
// the +0x70 scene (0xC8 bytes, constructor 0x761C80; 0x69B5E0 sets its ambient light)
#include "unknown_761c80.h"	// LightSceneClass
#include "ui_refinery.h"	// RefineryInterface (+0x184, 0x69F8F0)
#include "ui_analyze.h"	// UIAnalyzeClass (+0x188, 0x69F8F0: the dismantling window)
#include "sbase_info.h"	// StarbaseInfoClass (+0x1B4; LOUNGE_NPC 0x6A0FD0, 0x6A2120)
#include "ui_avatar_cust.h"	// AvatarUI (+0x19C, 0x69F8F0)
#include "render2d.h"	// SClient's Text (0x6A1180)
#include "sclient.h"
#include "wwstring.h"
#include "wwmemlog.h"	// the categories (0x6A1180)
#include "texture.h"	// the texture totals (0x6A1180)
// 0x94B910 (the textures' 'Frame: %d') is texture.h's TextureBaseClass::Unknown_Get_Textures_Applied_Last_Frame
#include "ui_talkt_space.h"	// SpaceTalkTreeInterface (ui_talkt_space.cpp's, 0x184 bytes): 0x69CDE0 resets SpaceClientClass's to it





// 0x69AC20
SBaseViewChannelStruct::SBaseViewChannelStruct() :
	Mode(0),
	Frame(0),
	Backward(false)
{
}
#include "..\shared\auth_product.h"
// 0x69AC50
SBaseViewChannelStruct::~SBaseViewChannelStruct()
{
	Anim = NULL;
	Model = NULL;
}
inline SimpleSceneClass *StarbaseViewClass::Unknown_5C() { return(RoomScene.Peek()); }	// 0x69B070 (inline: the client emits it with the vtable's inline slots, after 0x69B050)
// 0x69AD30
StarbaseViewClass::StarbaseViewClass(ClientTaskClass *task, int arg) :
	UIClientViewClass(task, 4),
	CurrentRoom(-1),
	NextRoom(-1),
	LastRoom(-1),
	CurrentInterfaceType(-1),
	LightSettings(NULL),
	InterfaceLayer(0),
	RoomLayer(0),
	CameraStart(true),
	CameraGoal(true),
	CameraMoveDuration(0),
	CameraMoveTime(0),
	LeaveRequested(false),
	IsCloseRequested(false),
	Info(NULL),
	CameraPitch(0),
	CameraMoveDelay(0),
	FrameRate(0),
	CameraLightOffset(0.0f, 0.0f, 0.0f),
	AvatarOffset(0.0f, 0.0f, 0.0f),
	SavedMoveForward(false),
	SavedMoveBackward(false),
	SavedTurnLeft(false),
	SavedTurnRight(false),
	SavedAutoForward(false),
	StarbaseSound(arg)
{
	for (int i = 0; i < 3; i++) {
		ViewRObjs[i] = NULL;
	}
	Unknown_BE67BC->Load("fa_sbase.ini");
}







// 0x69B0C0
StarbaseViewClass::~StarbaseViewClass()
{
	if (Info) {
		delete Info;
		Info = NULL;
	}
	Unknown_BE67BC->Unload("fa_sbase.ini");
	RKey = NULL;
	RCamera = NULL;
}

// 0x69B5E0: Init (the base's first): the scenes and cameras, the layers, the pointer's text object, the trade, group
// and chat interfaces and the two lights
// (exact: trade / group get Get_Client(), whose inline layer gives the client's push-before-lea order and store
// before the temporary's release; one black Vector3 for both lights puts the second light's temporary in the first slot)
void StarbaseViewClass::Init()
{
	UIViewClass::Init();
	LocalInterfaceSort sort(this, true);
	LightSettings = new ScriptedMovieViewerSettingsStruct;
	RoomScene = Create_NEW(new LightSceneClass);
	RoomScene->Set_Ambient_Light(Vector3(0.5f, 0.5f, 0.5f));
	RoomCamera = Create_NEW(new CameraClass);
	RoomCamera->Set_Position(Vector3(0.0f, 0.0f, 100.0f));
	RoomCamera->Set_View_Plane(DEG_TO_RADF(65.0f), -1.0f);
	RoomCamera->Set_Clip_Planes(1.0f, 2000.0f);
	BackdropScene = Create_NEW(new SimpleSceneClass);
	BackdropScene->Set_Ambient_Light(Vector3(1.0f, 1.0f, 1.0f));
	BackdropCamera = Create_NEW(new CameraClass);
	BackdropCamera->Set_Position(Vector3(0.0f, 0.0f, 640.0f));
	BackdropCamera->Set_View_Plane(DEG_TO_RADF(45.0f), -1.0f);
	BackdropCamera->Set_Clip_Planes(1.0f, 10000.0f);
	InterfaceLayer = new LayerClass(InterfaceScene, InterfaceCamera.Peek());
	RoomLayer = new LayerClass(RoomScene.Peek(), RoomCamera.Peek());
	MouseText = Create_NEW(new FontSys("MouseText_SBASE", 0, ""));
	MouseText->Add(InterfaceScene);
	PTrade = Create_NEW(new PlayerTradeInterface(Get_Client()));
	PTrade->One_Time();
	PTrade->Change_View(this, 0);
	GroupUI = Create_NEW(new GroupInterface(Get_Client()));
	GroupUI->IsStarbaseView = true;
	GroupUI->One_Time();
	GroupUI->Change_View(this, 0);
	BuffUI = Create_NEW(new BuffInterface(this, LayerClass(InterfaceScene, InterfaceCamera.Peek())));
	BuffUI->One_Time();
	Unknown_6B4940(BuffUI.Peek());
	Vector3 black(0.0f, 0.0f, 0.0f);
	RKey = Create_NEW(new LightClass(LightClass::DIRECTIONAL));
	RKey->Set_Ambient(black);
	RKey->Set_Diffuse(black);
	RKey->Set_Specular(black);
	RCamera = Create_NEW(new LightClass(LightClass::DIRECTIONAL));
	RCamera->Set_Ambient(black);
	RCamera->Set_Diffuse(black);
	RCamera->Set_Specular(black);
	if (GroupUI) {
		GroupUI->Activate();
	}
	if (BuffUI) {
		BuffUI->Activate();
	}
}

// 0x69C0D0: the interfaces, the render objects, the channels and the scenes released (UIViewClass's 0x65B4A0
// first, not the base's 0x65B8B0)
void StarbaseViewClass::Shutdown()
{
	UIViewClass::Shutdown();
	Starbase = NULL;
	CurrentInterface = NULL;
	HangarUI = NULL;
	MainDeckUI = NULL;
	LoungeUI = NULL;
	BazaarUI = NULL;
	Refinery = NULL;
	Analyze = NULL;
	Manufacturing = NULL;
	TalkTree = NULL;
	Jobs = NULL;
	WebUI = NULL;
	AvatarUI = NULL;
	ShipUI = NULL;
	Stop_Music();
	Remove_Scene_Lights();
	if (LightSettings) {
		LightSettings->Unknown00->Remove();
		delete LightSettings;
		LightSettings = NULL;
	}
	if (RKey) {
		RKey->Remove();
		RKey = NULL;
	}
	if (RCamera) {
		RCamera->Remove();
		RCamera = NULL;
	}
	for (int i = 0; i < 3; i++) {
		Remove_View_Object(i);
	}
	for (i = 0; i < 6; i++) {
		Stop_Channel(i);
	}
	if (PTrade) {
		PTrade->Deactivate();
		PTrade = NULL;
	}
	if (GroupUI) {
		GroupUI->Deactivate();
		GroupUI = NULL;
	}
	if (BuffUI) {
		BuffUI->Deactivate();
		BuffUI = NULL;
	}
	Remove_Mouse_Text();
	RoomScene = NULL;
	RoomCamera = NULL;
	BackdropScene = NULL;
	BackdropCamera = NULL;
	if (RoomLayer) {
		delete RoomLayer;
		RoomLayer = NULL;
	}
	if (InterfaceLayer) {
		delete InterfaceLayer;
		InterfaceLayer = NULL;
	}
}

// 0x69C5A0
void StarbaseViewClass::On_Focus(bool arg)  // NAME 5 thunk confirmed [arg 1]
{
	if (arg) {
		NextRoom = 0;
		LastRoom = CurrentRoom;
	} else {
		Set_Room(-1);
	}
}

// 0x69C5E0: the render (the text object follows the pointer, 0.02 up a frame with cursor 5, else 0.01 down)
int StarbaseViewClass::Render(bool on)
{
	if (CameraMoveDelay > 0) {
		CameraMoveDelay--;
	}
	if (CameraMoveDelay == 0) {
		Update_Camera_Move();
	}
	Update_Animations();
	Update_Mouse_Text();
	WW3D::Begin_Render(on, true, Vector3(0.0f, 0.0f, 0.0f));
	PredictiveLODOptimizerClass::Clear();
	RoomScene->Visibility_Check(RoomCamera.Peek());
	InterfaceScene->Visibility_Check(InterfaceCamera.Peek());
	WorldScene->Visibility_Check(WorldCamera);
	int budget;
	if (OptionManagerClass::Instance->Get_Bool("Graphics_Default")) {
		budget = Client->PolyBudget;
	} else {
		budget = (int)(8000.0f + (OptionManagerClass::Instance->Get_Float("Graphics_Space_Poly") / 100.0f) * (40000.0f - 8000.0f));
	}
	PredictiveLODOptimizerClass::Optimize_LODs(budget * 0.67f);
	if (ViewRObjs[2]) {
		WW3D::Render(BackdropScene.Peek(), BackdropCamera.Peek(), false, false, Vector3(0.0f, 0.0f, 0.0f));
	} else {
		WW3D::Render(RoomScene.Peek(), RoomCamera.Peek(), false, false, Vector3(0.0f, 0.0f, 0.0f));
	}
	((InterfaceSceneClass *)InterfaceScene)->Render_With_PIP_Scenes(InterfaceCamera);
	WW3D::Render(WorldScene, WorldCamera, false, false, Vector3(0.0f, 0.0f, 0.0f));
	Render_Debug_Text();
	WW3D::End_Render(true);
	return(0);
}

// the client reads these through inline functions (ClientClass::Get_Avatar_ID / Get_Trade_Partner_ID, MeshInterfaceClass::Get_Interface_Mesh): as plain member reads 0x69C8F0 loads them in another order




// 0x69C8F0: the base's frame, then the talk interface's choice, the pending view change, the sounds, the trade
// and the group window
void StarbaseViewClass::Process()
{
	UIViewClass::Process();
	if (CurrentInterfaceType == 11) {
		if (TalkTree->Unknown_64CF90()) {
			switch (CurrentRoom) {
				case 0:
					if (HangarUI) HangarUI->Play_NPC_Chat(TalkTree->Unknown_64CF90());
					break;
				case 1:
					if (MainDeckUI) MainDeckUI->Play_NPC_Chat(TalkTree->Unknown_64CF90());
					break;
				case 3:
					if (LoungeUI) LoungeUI->Play_NPC_Chat(TalkTree->Unknown_64CF90());
					break;
				case 2:
					if (BazaarUI) BazaarUI->Play_NPC_Chat(TalkTree->Unknown_64CF90());
					break;
			}
			TalkTree->Unknown_64CFF0();
		}
		if (TalkTree->Unknown_64D3E0()) {
			Close_Interfaces();
		}
	}
	if (IsCloseRequested) {
		Close_Interfaces();
	}
	if (NextRoom != CurrentRoom) {
		Set_Room(NextRoom);
	}
	if (LeaveRequested) {
		Set_Room(-1);
		Client->As_Space_Client()->Leave_Starbase(1, 0, 0);
		LeaveRequested = false;
	}
	Check_Group_Invite();
	if (Client && Starbase) {
		StarbaseSound.Update(Client->CurrentTime, Starbase.Peek()->Get_Interface_Mesh());
	}
	if (CurrentInterface && CurrentInterface->Is_Active() && PTrade && PTrade->Is_Active()) {
		((ClientClass *)Client->As_Space_Client())->Send_Packet(&ActionPacketClass(((ClientClass *)Client->As_Space_Client())->Get_Avatar_ID(), 22, Client->Get_Trade_Partner_ID(), 0));
		PTrade->Deactivate();
	}
	if ((CurrentInterface && CurrentInterface->Is_Active()) || (TalkTree && (TalkTree->Is_Active() || TalkTree->Unknown_64EEA0())) || (PTrade && PTrade->Is_Active())) {
		if (GroupUI && GroupUI->Is_Active()) {
			GroupUI->Deactivate();
		}
	} else {
		if (GroupUI && !GroupUI->Is_Active()) {
			GroupUI->Activate();
			GroupUI->Sync_Group_Info(true);
		}
	}
}

// 0x69CBE0
bool StarbaseViewClass::Is_Interface_Active()
{
	if (IsCloseRequested) return(false);
	if (!CurrentInterface) return(false);
	return(CurrentInterface->Is_Active());
}

// 0x69CC10: as 0x69CCD0 without PTrade and +0x190
bool StarbaseViewClass::Is_Window_Active()
{
	if (Refinery && Refinery->Is_Active()) return(true);
	if (Analyze && Analyze->Is_Active()) return(true);
	if (Manufacturing && Manufacturing->Is_Active()) return(true);
	if (Jobs && Jobs->Is_Active()) return(true);
	if (WebUI && WebUI->Is_Active()) return(true);
	if (AvatarUI != NULL && AvatarUI->Is_Active()) return(true);
	if (ShipUI != NULL && ShipUI->Is_Active()) return(true);
	return(false);
}

// 0x69CCD0: any of the view's interfaces active
bool StarbaseViewClass::Is_Any_Interface_Active()
{
	if (PTrade != NULL && PTrade->Is_Active()) return(true);
	if (Refinery && Refinery->Is_Active()) return(true);
	if (Analyze && Analyze->Is_Active()) return(true);
	if (Manufacturing && Manufacturing->Is_Active()) return(true);
	if (TalkTree && (TalkTree->Is_Active() || TalkTree->ActiveUI != 0)) return(true);
	if (Jobs && Jobs->Is_Active()) return(true);
	if (WebUI && WebUI->Is_Active()) return(true);
	if (AvatarUI != NULL && AvatarUI->Is_Active()) return(true);
	if (ShipUI != NULL && ShipUI->Is_Active()) return(true);
	return(false);
}

// 0x69CDE0: the interfaces released (AvatarUI and ShipUI too: RefCountPtrs, released and cleared as the others are)
void StarbaseViewClass::Close_Interfaces()
{
	IsCloseRequested = false;
	if (CurrentInterface) {
		CurrentInterface->Change_View(NULL, 0);
		CurrentInterface = NULL;
		CurrentInterfaceType = -1;
		Refinery = NULL;
		Analyze = NULL;
		Manufacturing = NULL;
		TalkTree = NULL;
		Jobs = NULL;
		WebUI = NULL;
		AvatarUI = NULL;
		ShipUI = NULL;
		Client->As_Space_Client()->Set_Current_Talk_Tree(RefCountPtr<TalkTreeInterface>());
		if (Starbase) {
			Starbase->Resume();
			SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
			client->PDAWindow->Unknown_695FE0(true);
		}
	}
}

// 0x69D030: starbase interface index made (once, with 0x6A2120's name) and activated as Starbase, the listener
// turned to the +0x6C camera; -1 (allowed without +0x1B4) leaves none. The cases in the client's order (3 before 2)
// Rotate_Z's first row multiplies c * x before s * y, as the client's
void StarbaseViewClass::Set_Room(int index)
{
	if (!Info && index != -1) return;
	if (index == CurrentRoom) return;
	if (Starbase) {
		Starbase->Deactivate();
	}
	CurrentRoom = index;
	switch (index) {
		case 0:
			if (!HangarUI) {
				std::string name = Get_Room_Model_Name(0);	// NAME 2 builder
				HangarUI = Create_NEW(new StarbaseInterface(this, RoomLayer, 0, name.c_str()));
				HangarUI->One_Time();
				Unknown_6B4940(HangarUI.Peek());
				Client->As_Space_Client()->Suppress_Drawing();
			}
			HangarUI->Activate();
			Starbase = HangarUI;
			break;
		case 1:
			if (!MainDeckUI) {
				std::string name = Get_Room_Model_Name(1);	// NAME 2 builder
				MainDeckUI = Create_NEW(new StarbaseInterface(this, RoomLayer, 1, name.c_str()));
				MainDeckUI->One_Time();
				Unknown_6B4940(MainDeckUI.Peek());
				Client->As_Space_Client()->Suppress_Drawing();
			}
			MainDeckUI->Activate();
			Starbase = MainDeckUI;
			break;
		case 3:
			if (!LoungeUI) {
				std::string name = Get_Room_Model_Name(3);	// NAME 2 builder
				LoungeUI = Create_NEW(new StarbaseInterface(this, RoomLayer, 3, name.c_str()));
				LoungeUI->One_Time();
				Unknown_6B4940(LoungeUI.Peek());
				Client->As_Space_Client()->Suppress_Drawing();
			}
			LoungeUI->Activate();
			Starbase = LoungeUI;
			break;
		case 2:
			if (!BazaarUI) {
				std::string name = Get_Room_Model_Name(2);	// NAME 2 builder
				BazaarUI = Create_NEW(new StarbaseInterface(this, RoomLayer, 2, name.c_str()));
				BazaarUI->One_Time();
				Unknown_6B4940(BazaarUI.Peek());
				Client->As_Space_Client()->Suppress_Drawing();
			}
			BazaarUI->Activate();
			Starbase = BazaarUI;
			break;
		default:
			Starbase = NULL;
			if (index == -1) goto done;
	}
	if (RoomCamera) {
		Matrix3D tm = RoomCamera->Get_Transform();	// NAME 2 builder
		tm.Rotate_X(-WWMATH_PI / 2.0f);
		tm.Rotate_Z(WWMATH_PI / 2.0f);
		SoundLibrary::Set_Listener_Transform(tm);
	}
	StarbaseSound.Set_Room(index);
done:
	NextRoom = CurrentRoom;
}

// 0x69D930: ViewRObjs[type] out of its scene (0 the view's +0x1C, 1 +0x70, 2 +0x78), then released (the client
// calls it from 0x69D9D0 and 0x69DC60, never inlined: auto-inlining off for it)

void StarbaseViewClass::Remove_View_Object(int type)
{
	if (ViewRObjs[type]) {
		RenderObjClass *model = ViewRObjs[type].Peek();	// NAME 2 builder: the model taken out of its scene
		switch (type) {
			case 0:
				InterfaceScene->Remove_Render_Object(ViewRObjs[0].Peek());
				break;
			case 1:
				RoomScene->Remove_Render_Object(ViewRObjs[1].Peek());
				break;
			case 2:
				BackdropScene->Remove_Render_Object(model);
				break;
		}
		ViewRObjs[type] = NULL;
	}
}



































































































































































































































// 0x69D9D0: the asset manager's name as ViewRObjs[type], into its scene
void StarbaseViewClass::Load_View_Object(int type, const char *name)
{
	Remove_View_Object(type);
	if (!ViewRObjs[type]) {
		ViewRObjs[type] = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(name));
		G_ASSERT(ViewRObjs[type]);
		if (!ViewRObjs[type]) {
			return;
		}
		switch (type) {
			case 0:
				InterfaceScene->Add_Render_Object(ViewRObjs[0].Peek());
				break;
			case 1:
				RoomScene->Add_Render_Object(ViewRObjs[1].Peek());
				break;
			case 2:
				BackdropScene->Add_Render_Object(ViewRObjs[2].Peek());
				break;
		}
	}
}

// 0x69DB50: ViewRObjs[type] released
void StarbaseViewClass::Release_View_Object(int type)
{
	if (ViewRObjs[type]) {
		ViewRObjs[type] = NULL;
	}
}

// 0x69DBA0: obj as ViewRObjs[type]
void StarbaseViewClass::Set_View_Object(int type, const RefCountPtr<RenderObjClass> &obj)
{
	Release_View_Object(type);
	if (!ViewRObjs[type]) {
		ViewRObjs[type] = obj;
	}
}

// 0x69DC40
void StarbaseViewClass::Show_Backdrop()
{
	Load_View_Object(2, "FE_COMP1");
}

// 0x69DC60
void StarbaseViewClass::Hide_Backdrop()
{
	Remove_View_Object(2);
}
// 0x69DC80: the avatar at ViewRObjs[1]'s bone (offset: only at its position plus +0x1E0), kept in its +0x330
void StarbaseViewClass::Place_Avatar_At_Bone(RefCountPtr<AvatarClass> avatar, const char *bone, bool offset)
{
	if (ViewRObjs[1] && avatar) {
		Matrix3D tm = ViewRObjs[1]->Get_Bone_Transform(bone);
		if (offset) {
			Vector3 pos = tm.Get_Translation() + AvatarOffset;	// NAME 2 builder
			Matrix3D m = avatar->Get_Transform();
			m.Set_Translation(pos);
			avatar->Set_Transform(m);
			avatar->MoveTransform = m;
		} else {
			avatar->Set_Transform(tm);
			avatar->MoveTransform = tm;
		}
	}
}

// 0x69DFC0: the avatar at tm (offset: only at tm's position plus +0x1E0), kept in its +0x330
void StarbaseViewClass::Place_Avatar(RefCountPtr<AvatarClass> avatar, const Matrix3D &tm, bool offset)
{
	if (avatar) {
		if (offset) {
			Vector3 pos = tm.Get_Translation() + AvatarOffset;	// NAME 2 builder
			Matrix3D m = avatar->Get_Transform();
			m.Set_Translation(pos);
			avatar->Set_Transform(m);
			avatar->MoveTransform = m;
		} else {
			avatar->Set_Transform(tm);
			avatar->MoveTransform = tm;
		}
	}
}

// 0x69E260: the +0x6C camera at ViewRObjs[1]'s bone, turned -90 degrees about y and z (+0x84 keeps it)
void StarbaseViewClass::Set_Camera_To_Bone(const char *bone)
{
	if (ViewRObjs[1]) {
		Matrix3D tm = ViewRObjs[1]->Get_Bone_Transform(bone);
		tm.Rotate_Y(-WWMATH_PI / 2.0f);
		tm.Rotate_Z(-WWMATH_PI / 2.0f);
		CameraStart = tm;
		RoomCamera->Set_Transform(tm);
		CameraPitch = 0;
	}
}

// 0x69E510: the +0x6C camera at tm turned -90 degrees about y and z (with ViewRObjs[1] only)
void StarbaseViewClass::Set_Camera_Transform(Matrix3D tm)
{
	if (ViewRObjs[1]) {
		CameraStart = tm;
		CameraStart.Rotate_Y(-WWMATH_PI / 2.0f);
		CameraStart.Rotate_Z(-WWMATH_PI / 2.0f);
		RoomCamera->Set_Transform(CameraStart);
		CameraMoveTime = 0;
		CameraPitch = 0;
	}
}

// 0x69E6E0: the camera move's target +0xB4 at ViewRObjs[1]'s bone, turned as 0x69E260 (keep: +0x84's turn at the
// bone's position), lift added to its z; the move starts now over seconds
void StarbaseViewClass::Move_Camera_To_Bone(const char *bone, int seconds, bool keep, float lift)
{
	if (ViewRObjs[1]) {
		Matrix3D tm = ViewRObjs[1]->Get_Bone_Transform(bone);
		tm.Rotate_Y(-WWMATH_PI / 2.0f);
		tm.Rotate_Z(-WWMATH_PI / 2.0f);
		if (keep) {
			Matrix3D m = CameraStart;	// NAME 1 neutral: a working transform
			m.Set_Translation(tm.Get_Translation());
			CameraGoal = m;
		} else {
			CameraGoal = tm;
		}
		if (lift != 0.0f) {
			CameraGoal[2][3] += lift;
		}
		CameraMoveTime = 0;
		CameraPitch = 0;
		CameraMoveDelay = 3;
		CameraMoveDuration = (float)seconds;
	}
}

// 0x69EB20: the camera move's target +0xB4 (tm turned as 0x69E510) over seconds; restart starts it now
void StarbaseViewClass::Move_Camera(Matrix3D tm, int seconds, bool restart)
{
	if (ViewRObjs[1]) {
		CameraGoal = tm;
		CameraGoal.Rotate_Y(-WWMATH_PI / 2.0f);
		CameraGoal.Rotate_Z(-WWMATH_PI / 2.0f);
		CameraPitch = 0;
		CameraMoveDuration = (float)seconds;
		if (restart) {
			CameraMoveTime = 0;
			CameraMoveDelay = 3;
		}
	}
}

// 0x69ED80: the +0x6C camera between +0x84 and +0xB4 (0x77B7D0 eases the fraction); at the end it is +0xB4
void StarbaseViewClass::Update_Camera_Move()
{
	if (CameraMoveDuration != 0.0f) {
		CameraMoveTime += WW3D::Get_Frame_Time() / 1000.0f;
		if (CameraMoveTime > CameraMoveDuration) {
			CameraStart = CameraGoal;
			CameraMoveDuration = 0;
			RoomCamera->Set_Transform(CameraStart);
		} else {
			float factor = Unknown_77B7D0(CameraMoveTime / CameraMoveDuration);	// NAME 2 builder
			Matrix3D tm = Lerp(CameraStart, CameraGoal, factor);	// NAME 2 builder
			RoomCamera->Set_Transform(tm);
		}
	} else {
		return;
	}
}
// 0x69EF00: the +0x6C camera turned by the frame time (mode 0 / 1 about y, 2 / 3 its pitch +0x1BC up / down to
// 0.25), kept as +0x84 (the time's product in the client's order: parenthesised)
void StarbaseViewClass::Rotate_Camera(int mode, float speed)
{
	float angle = (((float)WW3D::Get_Frame_Time() / 1000.0f) * speed) * 3.0f;	// NAME 2 builder
	Matrix3D tm = RoomCamera->Get_Transform();	// NAME 2 builder
	switch (mode) {
		case 0:
			tm.Rotate_X(-CameraPitch);
			tm.Rotate_Y(angle);
			tm.Rotate_X(CameraPitch);
			break;
		case 1:
			tm.Rotate_X(-CameraPitch);
			tm.Rotate_Y(-angle);
			tm.Rotate_X(CameraPitch);
			break;
		case 2:
			speed = WWMath::Min(angle + CameraPitch, 0.25f);
			tm.Rotate_X(speed - CameraPitch);
			CameraPitch = speed;
			break;
		case 3:
			speed = WWMath::Max(CameraPitch - angle, -0.25f);
			tm.Rotate_X(speed - CameraPitch);
			CameraPitch = speed;
			break;
	}
	RoomCamera->Set_Transform(tm);
	CameraStart = tm;
}

// 0x69F440
void StarbaseViewClass::Request_Close()
{
	IsCloseRequested = true;
}

// 0x69F460
void StarbaseViewClass::Request_Room(int room)
{
	NextRoom = room;
	LastRoom = CurrentRoom;
}

// 0x69F480: channel index stopped and released (never inlined: 0x69C0D0 and 0x69F540 call it)
void StarbaseViewClass::Stop_Channel(int index)
{
	if (Channels[index].Model != NULL && Channels[index].Anim != NULL) {
		Channels[index].Model->Set_Animation(Channels[index].Anim.Peek(), 0.0f, 0);
	}
	Channels[index].Model = NULL;
	Channels[index].Anim = NULL;
	Channels[index].Mode = 0;
	Channels[index].Frame = 0.0f;
}

// 0x69F540: channel index started (stopped first): name's animation on model, mode 1 when once else 2; backward
// it starts at the last frame
void StarbaseViewClass::Start_Animation(const RefCountPtr<RenderObjClass> &model, const char *name, int index, bool once, bool backward)
{
	if (model) {
		Stop_Channel(index);
		Channels[index].Anim = Create_NEW(WW3DAssetManager::Get_Instance()->Get_HAnim(name));
		if (Channels[index].Anim) {
			Channels[index].Model = model;
			if (once) {
				Channels[index].Mode = 1;
			} else {
				Channels[index].Mode = 2;
			}
			Channels[index].Backward = backward;
			if (backward) {
				int frames = Channels[index].Anim->Get_Num_Frames();
				Channels[index].Model->Set_Animation(Channels[index].Anim.Peek(), frames - 1.0f, Channels[index].Mode);
			}
		}
	}
}

// 0x69F710: every channel one frame on (a new one starts at its first or last frame)
// (exact: Channels[i] written out in each access, no reference local; through a reference VC6 scheduled the
// Frame stores after the Mode store / push)
void StarbaseViewClass::Update_Animations()
{
	float time = WW3D::Get_Frame_Time() / 1000.0f;	// NAME 2 builder
	for (int i = 0; i < 6; i++) {
		if (Channels[i].Mode && Channels[i].Anim && Channels[i].Model) {
			float frames = Channels[i].Anim->Get_Num_Frames();
			if (Channels[i].Backward) {
				Channels[i].Model->Set_Animation(Channels[i].Anim.Peek(), frames - 1.0f, Channels[i].Mode);
				Channels[i].Frame = frames;
			} else {
				Channels[i].Model->Set_Animation(Channels[i].Anim.Peek(), 0.0f, Channels[i].Mode);
				Channels[i].Frame = 0.0f;
			}
			Channels[i].Mode = 0;
		} else if (Channels[i].Anim) {
			float step = Channels[i].Anim->Get_Frame_Rate() * time;
			if (Channels[i].Backward) {
				Channels[i].Frame -= step;
				Channels[i].Model->Set_Animation(Channels[i].Anim.Peek(), Channels[i].Frame, Channels[i].Mode);
			} else {
				Channels[i].Frame += step;
			}
		}
	}
}

// 0x69F850: channel index at its end (no animation counts as ended)
bool StarbaseViewClass::Is_Animation_Done(int index)
{
	HAnimClass *anim = Channels[index].Anim.Peek();
	if (!anim) {
		return(true);
	}
	if (Channels[index].Backward && Channels[index].Frame <= 0.0f) {
		return(true);
	}
	if (Channels[index].Backward) {
		return(false);
	}
	if (Channels[index].Frame >= (float)anim->Get_Num_Frames()) {
		return(true);
	}
	return(false);
}

// 0x69F8F0: interface type made once (5 +0x184, 6 +0x188, 7 the manufacturing window +0x18C, 11 the talk tree
// +0x190, 8 Jobs, 9 +0x198, 14 AvatarUI, 13 ShipUI; the cases in the client's order) and shown as +0x64; 11 also
// hands the talk tree to the client and sends STARBASE_REQUEST action 4 with arg
// (exact: case 11 reads PlayerID into a local before the packet's construction, which also settles case 8's registers)
void StarbaseViewClass::Open_Interface(int type, int arg)
{
	Close_Interfaces();
	switch (type) {
		case 5:
			if (!Refinery) {
				Refinery = Create_NEW(new RefineryInterface(this, *InterfaceLayer));	// (ui_refinery.h)
				Refinery->One_Time();
				Unknown_6B4940(Refinery.Peek());
				Refinery->Activate();
				Client->As_Space_Client()->Suppress_Drawing();
			}
			CurrentInterface = Refinery;
			CurrentInterfaceType = type;
			break;
		case 6:
			if (!Analyze) {
				Analyze = Create_NEW(new AnalyzeDismantleInterface(this, *InterfaceLayer));	// (ui_analyze.h)
				Analyze->One_Time();
				Unknown_6B4940(Analyze.Peek());
				Analyze->Activate();
				Client->As_Space_Client()->Suppress_Drawing();
			}
			CurrentInterface = Analyze;
			CurrentInterfaceType = type;
			break;
		case 7:
			if (!Manufacturing) {
				Manufacturing = Create_NEW(new ManufacturingInterface(this, *InterfaceLayer));
				Manufacturing->One_Time();
				Unknown_6B4940(Manufacturing.Peek());
				Manufacturing->Activate();
				Client->As_Space_Client()->Suppress_Drawing();
			}
			CurrentInterface = Manufacturing;
			CurrentInterfaceType = type;
			break;
		case 11:
		{
			SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
			if (!TalkTree) {
				TalkTree = Create_NEW(new TalkTreeInterface(client, 1));
				TalkTree->One_Time();
				TalkTree->Change_View(this, false);
				Client->As_Space_Client()->Suppress_Drawing();
			}
			client->Set_Current_Talk_Tree(TalkTree);
			CurrentInterface = TalkTree;
			CurrentInterfaceType = type;
			int id = client->Get_Player_ID();	// NAME 1: neutral (D10)
			client->Send_Packet(&StarbaseReqPacketClass(id, 4, arg));
			break;
		}
		case 8:
			if (!Jobs) {
				Jobs = Create_NEW(new JobsInterface(Client->As_Space_Client()));
				Jobs->One_Time();
				Jobs->Change_View(this, true);
				Client->As_Space_Client()->Suppress_Drawing();
			}
			CurrentInterface = Jobs;
			CurrentInterfaceType = type;
			break;
		case 9:
			{
				SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
				client->ChatPanel->Unknown_5685C0();
			}
			{
				SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
				client->ChatPanel->Unknown_568690();
			}
			if (!WebUI) {
				WebUI = Create_NEW(new WebInterface(Client->As_Space_Client()));
				WebUI->One_Time();
				WebUI->Change_View(this, true);
				Client->As_Space_Client()->Suppress_Drawing();
			}
			CurrentInterface = WebUI;
			CurrentInterfaceType = type;
			break;
		case 14:
			{
				SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
				client->ChatPanel->Unknown_5685C0();
			}
			{
				SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
				client->ChatPanel->Unknown_568690();
			}
			if (!AvatarUI) {
				AvatarUI = Create_NEW(new StarbaseAvatarCreationInterface(this, *InterfaceLayer));
				AvatarUI->One_Time();
				Unknown_6B4940(AvatarUI.Peek());
				AvatarUI->Change_View(this, true);
				Client->As_Space_Client()->Suppress_Drawing();
			}
			CurrentInterface = AvatarUI;
			CurrentInterfaceType = type;
			{
				SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
				client->PDAWindow->Unknown_695FE0(false);
			}
			break;
		case 13:
			{
				SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
				client->ChatPanel->Unknown_5685C0();
			}
			{
				SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
				client->ChatPanel->Unknown_568690();
			}
			if (!ShipUI) {
				ShipUI = Create_NEW(new StarbaseShipCustomizeInterface(this, *InterfaceLayer));
				Unknown_6B4940(ShipUI.Peek());
				ShipUI->One_Time();
				ShipUI->Change_View(this, true);
				Client->As_Space_Client()->Suppress_Drawing();
			}
			CurrentInterface = ShipUI;
			CurrentInterfaceType = type;
			{
				SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
				client->PDAWindow->Unknown_695FE0(false);
			}
			break;
	}
	if (Starbase) {
		Starbase->Suspend();
	}
	LastRoom = CurrentInterfaceType;
}

// 0x6A0540: the render objects out of their scenes
void StarbaseViewClass::Remove_Scene_Lights()
{
	if (LightSettings) {
		LightSettings->Unknown00->Remove();
	}
	if (RKey) {
		RKey->Remove();
	}
	if (RCamera) {
		RCamera->Remove();
	}
}

























































// 0x6A0590: the lights loader: +0x68's scene light and the two lights back into the +0x70 scene, the ambient light
// and the RKEY / RCAMERA lights from the INI name ('LIGHTS'); RKey turned to the scene light's position plus its offset
// (the offset through a Matrix3D of dir, right, up with a zero position, mainview.cpp 0x50F1B0's form: operator * computes Z, Y, X and VC6 folds the + 0)
void StarbaseViewClass::Load_Scene_Lights(const char *name)
{
	Remove_Scene_Lights();








	{Vector3 color(0.0f, 0.0f, 0.0f);
	LightSettings->Load_Settings(name, color);
	color.X = LightSettings->Unknown10.X; color.Y = LightSettings->Unknown10.Y; color.Z = LightSettings->Unknown10.Z;
	RoomScene->Set_Ambient_Light(color);}
	LightSettings->Unknown00->Set_Force_Visible(true);
	LightSettings->Unknown00->Set_Far_Attenuation_Range(1000000, 1000000);
	LightSettings->Unknown00->Add(RoomScene.Peek());
	FAIL_IF(!RKey.Peek()) {return;}
	FAIL_IF(!RCamera.Peek()) {return;}
	RKey->Add(RoomScene.Peek());
	RCamera->Add(RoomScene.Peek());
	INIClass ini;
	ini.Load(name);
	if (ini.Is_Loaded()) {
		Vector4 color;
		color.X = ini.Get_Float("LIGHTS", "RKEYR", 0);
		color.Y = ini.Get_Float("LIGHTS", "RKEYG", 0);
		color.Z = ini.Get_Float("LIGHTS", "RKEYB", 0);
		color.W = ini.Get_Float("LIGHTS", "RKEYI", 0);
		Vector3 offset;
		offset.X = ini.Get_Float("LIGHTS", "RKEYX", 0);
		offset.Y = ini.Get_Float("LIGHTS", "RKEYY", 0);
		offset.Z = ini.Get_Float("LIGHTS", "RKEYZ", 0);
		if (RKey) {
			RKey->Set_Diffuse(Vector3(color.X, color.Y, color.Z));
			RKey->Set_Intensity(color.W);
			LightClass *light = LightSettings->Unknown00; Vector3 dir = light->Get_Position();	// NAME 2 builder [light 2, dir 2]
			dir.Normalize();
			dir = -dir;
			Vector3 right;
			Vector3::Cross_Product(Vector3(0.0f, 0.0f, 1.0f), dir, &right);
			if (right.Length2() < 0.0001f) {
				Vector3::Cross_Product(Vector3(0.0f, 1.0f, 1.0f), dir, &right);
			}
			right.Normalize();
			Vector3 up;
			Vector3::Cross_Product(dir, right, &up);
			up.Normalize();
			Vector3 zero(0.0f, 0.0f, 0.0f);
			Matrix3D tm(dir, right, up, zero);
			dir = dir + tm * offset;

			dir.Normalize();
			RKey->Set_Spot_Direction(-dir);
		}
		color.X = ini.Get_Float("LIGHTS", "RCAMERAR", 0);
		color.Y = ini.Get_Float("LIGHTS", "RCAMERAG", 0);
		color.Z = ini.Get_Float("LIGHTS", "RCAMERAB", 0);
		color.W = ini.Get_Float("LIGHTS", "RCAMERAI", 0);
		CameraLightOffset.X = ini.Get_Float("LIGHTS", "RCAMERAX", 0);
		CameraLightOffset.Y = ini.Get_Float("LIGHTS", "RCAMERAY", 0);
		CameraLightOffset.Z = ini.Get_Float("LIGHTS", "RCAMERAZ", 0);
		if (RCamera) {
			RCamera->Set_Diffuse(Vector3(color.X, color.Y, color.Z));
			RCamera->Set_Intensity(color.W);
		}
	}
}

// 0x6A0E00: the text object away
void StarbaseViewClass::Remove_Mouse_Text()
{
	if (MouseText) {
		MouseText->Remove();
		MouseText = NULL;
	}
}

// 0x6A0E50: the text object hidden
void StarbaseViewClass::Hide_Mouse_Text()
{
	if (MouseText) {
		MouseText->Set_Hidden(1);
	}
}

// 0x6A0E80: the text object's text, shown
void StarbaseViewClass::Set_Mouse_Text(const char *text)
{
	if (MouseText) {
		MouseText->Change_Text(text, 0);
		MouseText->Set_Hidden(0);
	}
}

// 0x6A0EC0: the text object follows the pointer (0.02 up a frame with cursor 5, else 0.01 down; 0x69C5E0 inlines it)
void StarbaseViewClass::Update_Mouse_Text()
{
	if (MouseText) {
		float x;
		float y;
		Get_Pointer_Position(&x, &y);
		if (Client->As_Space_Client()->Mouse->Get_Cursor() == 5) {
			y = WWMath::Min(1.0f, y + 0.02f);
		} else {
			y = WWMath::Max(0.0f, y - 0.01f);
		}
		MouseText->Set_Position(Vector3(x * 640.0f - 320.0f, 240.0f - y * 480.0f, 0.0f));
	}
}

// 0x6A0FD0: LOUNGE_NPC 82
void StarbaseViewClass::Load_Starbase_Info(LoungeNPCPacketClass *packet)
{
	Info = StarbaseInfoClass::Create_From_Packet(packet);
}

// 0x6A1000: the 2-D sound name as +0x1C0, looped
void StarbaseViewClass::Play_Music(const char *name)
{
	if (Music) {
		Music->Stop();
		Music = NULL;
	}
	Music = Create_NEW(SoundLibrary::Play_2D_Sound(name, 1));
	if (Music) {
		Music->Set_Loop_Count(0);
	}
}

// 0x6A1130: the sound stopped
void StarbaseViewClass::Stop_Music()
{
	if (Music) {
		Music->Stop();
		Music = NULL;
	}
}

// 0x6A1180's two bucket sums, inlined there (frameint.cpp has them out of line, 0x53F200 / 0x53F250)
inline unsigned StarbaseViewClass::Fast_Allocated_Size(FastAllocatorGeneral *allocator) { int size=0; for (int i=0;i<FastAllocatorGeneral::MAX_ALLOC_SIZE/FastAllocatorGeneral::ALLOC_STEP;++i) { FastCriticalSectionClass::LockClass lock(allocator->CriticalSections[i]); size+=allocator->allocators[i].Get_Allocated_Size(); } return size; }
inline unsigned StarbaseViewClass::Fast_Allocation_Count(FastAllocatorGeneral *allocator) { int count=0; for (int i=0;i<FastAllocatorGeneral::MAX_ALLOC_SIZE/FastAllocatorGeneral::ALLOC_STEP;++i) { FastCriticalSectionClass::LockClass lock(allocator->CriticalSections[i]); count+=allocator->allocators[i].Get_Allocation_Count(); } return count; }

// 0x6A1180's sum and differences: C2.DLL (0x10708835) calls the operand with the larger symbol number n first, n folded to (n >> 16) ^ (n & 0xFFFF), whatever the source order: the client's order gives the headers' places
// 0x6A1180: the frame rate kept; the client's debug pages (Unknown14EC 4: memory, as frameint.cpp's; 1: the frame
// rate), its audio page, and its text rendered and reset (0x69C5E0 calls it before End_Render)
void StarbaseViewClass::Render_Debug_Text()
{
	float fps = 1.0f / ((float)WW3D::Get_Frame_Time() * 0.001f);
	FrameRate = FrameRate * 0.9f + fps * 0.1f;
	SpaceClientClass *client = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	if (client) {
		if (((SpaceClientClass *)Client)->DebugPage == 4) {
			StringClass text;
			unsigned frame_allocs = FastAllocatorGeneral::Get_Allocator()->UnknownE20[2];
			unsigned frame_count = FastAllocatorGeneral::Get_Allocator()->UnknownE20[0];
			unsigned fast_size = Fast_Allocated_Size(FastAllocatorGeneral::Get_Allocator());
			int fast_count = Fast_Allocation_Count(FastAllocatorGeneral::Get_Allocator());
			unsigned malloc_size = FastAllocatorGeneral::Get_Allocator()->AllocatedWithMalloc;
			unsigned malloc_count = FastAllocatorGeneral::Get_Allocator()->AllocatedWithMallocCount;
			text.Format(
				"Total: %3.3fMb\n\n"
				"Count: %d\n"
				"Size: %3.3fMb\n"
				"Heap: %3.3fMb\n\n"
				"Mallocs: %d (%3.3fMb)\n"
				"FastAllocs: %d (%3.3fMb)\n\n"
				"Frame: %d (%d)\n"
				"Bal. %d\n\n"
				"Textures: %d (%3.3fMb)\n"
				"Thumbs: %d (%3.3fMb)\n"
				"Frame: %d\n\n"
				"VBs: %d (%3.3fMb)\n"
				"IBs: %d (%3.3fMb)\n",
				(float)(FastAllocatorGeneral::Get_Allocator()->Get_Total_Allocated_Size() + TextureClass::_Get_Total_Texture_Size() + IndexBufferClass::Get_Total_Allocated_Memory() + VertexBufferClass::Get_Total_Allocated_Memory()) / (1024.0f * 1024.0f),
				FastAllocatorGeneral::Get_Allocator()->Get_Total_Allocation_Count(),
				(float)FastAllocatorGeneral::Get_Allocator()->Get_Total_Allocated_Size() / (1024.0f * 1024.0f),
				(float)FastAllocatorGeneral::Get_Allocator()->Get_Total_Heap_Size() / (1024.0f * 1024.0f),
				malloc_count,
				(float)malloc_size / (1024.0f * 1024.0f),
				fast_count,
				(float)fast_size / (1024.0f * 1024.0f),
				frame_count,
				frame_allocs,
				WWMemoryLogClass::Get_Allocate_Count() - WWMemoryLogClass::Get_Free_Count(),
				TextureClass::_Get_Total_Texture_Count() - TextureClass::_Get_Total_Locked_Surface_Count(),
				(float)(int)(TextureClass::_Get_Total_Texture_Size() - TextureClass::_Get_Total_Locked_Surface_Size()) / (1024.0f * 1024.0f),
				TextureClass::_Get_Total_Locked_Surface_Count(),
				(float)(int)TextureClass::_Get_Total_Locked_Surface_Size() / (1024.0f * 1024.0f),
				TextureBaseClass::Unknown_Get_Textures_Applied_Last_Frame(),
				VertexBufferClass::Get_Total_Buffer_Count(),
				(float)VertexBufferClass::Get_Total_Allocated_Memory() / (1024.0f * 1024.0f),
				IndexBufferClass::Get_Total_Buffer_Count(),
				(float)IndexBufferClass::Get_Total_Allocated_Memory() / (1024.0f * 1024.0f));
			int count = WWMemoryLogClass::Get_Category_Count();
			for (int k = 0; k < count; k++) {
				unsigned memory = WWMemoryLogClass::Get_Current_Allocated_Memory(k);
				if (memory != 0) {
					StringClass line;
					line.Format("%s : %2.2fMb\n", WWMemoryLogClass::Get_Category_Name(k), (float)memory / (1024.0f * 1024.0f));
					text += line;
				}
			}
			((SpaceClientClass *)Client)->Text->Draw_Text(text);
			WWMemoryLogClass::Reset_Counters();
			FastAllocatorGeneral::Get_Allocator()->Unknown_Reset_Statistics();
		}
		if (client->DebugPage == 1) {
			StringClass line(255, true);
			StringClass text(1024, true);
			line.Format("Frame Rate = %4.0f\n", FrameRate);
			text += line;
			client->Text->Draw_Text(text);
		}
		client->Render_Audio_Info(false);
		client->Text->Render();
		client->Text->Reset();
	}
}

// 0x6A1880: a text object of kind (0 name, 1 / 2 NPC, 3 guild) into text, added to the +0x1C scene
void StarbaseViewClass::Create_Text(RefCountPtr<FontSys> &text, int kind)
{
	switch (kind) {
		case 0:
			text = Create_NEW(new FontSys("NameText_SBASE", 0, ""));
			break;
		case 1:
		case 2:
			text = Create_NEW(new FontSys("NPCText_SBASE", 0, ""));
			break;
		case 3:
			text = Create_NEW(new FontSys("GuildText_SBASE", 0, ""));
			break;
	}
	text->Add(InterfaceScene);
}

// 0x6A1B80: the GROUP_INVITE box's answer (1 accept, 2 decline) sent, the box closed
void StarbaseViewClass::Check_Group_Invite()
{
	if (!Get_Dialog()->Is_Active()) return;
	int button = Get_Dialog()->Get_Button("GROUP_INVITE");	// NAME 2 builder
	if (button) {
		if (button == 1) {
			Client->Send_Packet(&ActionPacketClass(Client->AvatarID, 11, Client->AvatarID, 0));
		} else if (button == 2) {
			Client->Send_Packet(&ActionPacketClass(Client->AvatarID, 12, Client->AvatarID, 0));
		}
		Unknown34->Deactivate();
	}
}

// 0x6A1C90: RCamera turned along the +0x6C camera's view plus the offset +0x1D4 (the lights loader's RKey math)
void StarbaseViewClass::Update_Camera_Light()
{
	Vector3 dir = -RoomCamera->Get_Transform().Get_Z_Vector();	// NAME 2 builder
	Vector3 right;
	Vector3::Cross_Product(Vector3(0.0f, 0.0f, 1.0f), dir, &right);
	if (right.Length2() < 0.0001f) {
		Vector3::Cross_Product(Vector3(0.0f, 1.0f, 1.0f), dir, &right);
	}
	right.Normalize();
	Vector3 up;
	Vector3::Cross_Product(dir, right, &up);
	up.Normalize();
	Vector3 zero(0.0f, 0.0f, 0.0f);
	Matrix3D tm(dir, right, up, zero);
	dir = dir + tm * CameraLightOffset;

	dir.Normalize();
	RCamera->Set_Spot_Direction(-dir);
}

// 0x6A20C0: the +0x70 scene's fog on
void StarbaseViewClass::Set_Fog(const Vector3 &color, float start, float end)
{
	RoomScene->Set_Fog_Enable(true);
	RoomScene->Set_Fog_Color(color);
	RoomScene->Set_Fog_Range(start, end);
}

// 0x6A2100: the +0x70 scene's fog off
void StarbaseViewClass::Clear_Fog()
{
	RoomScene->Set_Fog_Enable(false);
}

// 0x6A2120's tables: the key 0x698730 looks up per index, the model names by index and +0x1B4's column
static const char *Unknown_B90F30[3] = { "t", "j", "p" }; static int Unknown_B90F3C[4] = {0, 1, 3, 2};	// NAME 1 [Unknown_B90F30, Unknown_B90F3C]: neutral (D10); B90F30: three one-letter texts the client's .data holds between AUTH_PRODUCT (0xB90F2C) and 0xB90F3C, no reader found
static const char *Unknown_B90F4C[4][10] = {	// NAME 1: neutral (D10)
	{"tsd01a", "jsd01a", "psd01a", "tsd07a", "tsd07a", "tsd07a", "tsd07a", "tsd07a", "tsd07a", "tsd07a"},
	{"tbar01_h", "jbar01_h", "pbar01_h", "nbar01_h", "nbar01_h", "nbar01_h", "nbar01_h", "nbar01_h", "nbar01_h", "nbar01_h"},
	{"tbar01_v", "jbar01_v", "pbar01_v", "nbar01_v", "nbar01_v", "nbar01_v", "nbar01_v", "nbar01_v", "nbar01_v", "nbar01_v"},
	{"tbar01", "jbar01", "pbar01", "nbar01", "nbar01", "nbar01", "nbar01", "nbar01", "nbar01", "nbar01"},
};

// 0x6A2120: the starbase interface's model name: the index's name in +0x1B4's column, '3' or '2' added by the
// entry 0x698730 finds; the plain name when no such model exists (_Tidy out of line and _Eos inline in the last
// string constructor, as the client's)
std::string StarbaseViewClass::Get_Room_Model_Name(int index)
{
	std::string name;
	StarbaseInfoClass *info_list = Info;
	StarbaseRoomClass *info = info_list->Find_Room(Unknown_B90F3C[index]);
	int column = info_list->Style;
	name = Unknown_B90F4C[index][column];
	if (info->Unknown0B) {
		name += "3";
	} else if (info->Unknown0A) {
		name += "2";
	}
	RefCountPtr<RenderObjClass> obj = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(name.c_str()));
	if (obj) {
		return(name);
	} else {
		return(std::string(Unknown_B90F4C[index][column]));
	}
}
// 0x6A23E0
void StarbaseViewClass::Save_Movement_Keys(bool forward, bool backward, bool left, bool right, bool auto_forward)
{
	SavedMoveForward = forward;
	SavedMoveBackward = backward;
	SavedTurnLeft = left;
	SavedTurnRight = right;
	SavedAutoForward = auto_forward;
}

// 0x6A2430
void StarbaseViewClass::Get_Saved_Movement_Keys(bool *forward, bool *backward, bool *left, bool *right, bool *auto_forward)
{
	*forward = SavedMoveForward;
	*backward = SavedMoveBackward;
	*left = SavedTurnLeft;
	*right = SavedTurnRight;
	*auto_forward = SavedAutoForward;
}


















































































// 0x6A2480
void StarbaseViewClass::Reset_Sounds()
{
	FAIL_IF(Client == NULL) {return;}
	StarbaseSound.Reset(CurrentRoom);
}

// 0x6A24C0: the room's 2-D sounds of section name, then its sounds at model's bones
void StarbaseViewClass::Load_Room_Sounds(int room, RenderObjClass *model, const char *name)
{
	StarbaseSound.Load_Room_Sounds(room, name);
	StarbaseSound.Load_Room_Sounds(room, model, name);
}

// 0x6A2500: the room's sounds at robj's bones
void StarbaseViewClass::Load_Model_Sounds(int room, RenderObjClass *robj, const char *name)
{
	StarbaseSound.Load_Room_Sounds(room, robj, name);
}

/*
**	Notes (UI1, 2026-10-29)
**
**	sbaseview.cpp is the starbase view (StarbaseViewClass, sbaseview.h; SpaceClientClass +0x135C; over uiview.cpp's second view,
**	its Client at +0x4C), client 0x69CDE0-0x6A2530 (appfile.py show app\client\sbaseview.cpp; __FILE__
**	e:\build\beta\G\app\Client\sbaseview.cpp). The asserts sit on the client's lines (D25): 738 ('ViewRObjs[type]',
**	0x69D9D0) and 1667 ('Client == NULL', 0x6A2480); 1261 / 1262 ('!RKey.Peek()', '!RCamera.Peek()', the lights
**	loader 0x6A0590, not written) are left free. Not rebuilt
**	either: 0x69B5E0, 0x69C0D0, 0x69C5E0, 0x69C8F0, 0x69D030, 0x69F540, 0x69F8F0, 0x6A0590, 0x6A0EC0, 0x6A1880-0x6A1C90.
**
**	The object starts before the window (TG3, 2026-10-31): StarbaseViewClass's constructor 0x69AD30 and destructor
**	0x69B0C0 store its table 0xAFD2FC (slots 0x69B090, 0x69B5E0, UIViewClass's 0x08, 0x69C5E0, 0x69C0D0, 0x69C8F0,
**	0x69C5A0, ...), and 0x69C8F0 calls 0x69CDE0 / 0x69D030: the view's code runs from 0x69AD30 at the latest
**	(sbase_info.cpp's last assert function is 0x6987A0). 0x69CBE0-0x69CDE0 are written above 0x69D930, in the
**	client's order (their lines taken from the blank stretch).
**
**	SBV (2026-11-04): the constructor, the destructor and the channels' constructor / destructor 0x69AC20 /
**	0x69AC50 (the view's vector iterators) give the layout: the destructor's release order and EH states name
**	every RefCountPtr (+0x60..+0x78 but +0x68, +0xEC, the channels' +0x00 / +0x04, +0x174..+0x1AC, +0x1B8,
**	+0x1C0, +0x1CC, +0x1D0) and +0x1B4 as a deleted pointer; 0x69C5A0 is slot +0x18. Their lines come from
**	the blank stretch above 0x69D9D0 (its assert stays on line 738).
*/
