#include "..\shared\auxdata\permstr.h"	// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\Client\sclient.cpp (client 0x7405E0-0x7429B0, the skeleton); SpaceClientClass (sclient.h). Notes at the end.
*/
#include <windows.h>
#include "eff_o.h"
#include "sclient.h"
#include "..\common\connect.h"
#include "..\packets\pk.h"
#include "ini.h"
#include "wwfile.h"
#include "..\packets\pkaction.h"
#include "..\packets\pklogoff.h"
#include "point.h"
#include "refcount.h"
#include "wwprofile.h"
#include "font3d.h"
#include "camera.h"
#include "scene.h"
#include "render2d.h"
#include "ww3d.h"
#include "rect.h"
#include "tasks\tsk_login.h"
#include <string>
#include <vector>
#include "verbmanager.h"
#include "fontdatabase.h"		// FontStringFilesClass at 0xBE67BC: Init loads the default string files (P-H12-3)
// Callees in files that aren't rebuilt (cdecl, declared here as far as SpaceClientClass calls them)
#include "control_keys_manager.h"						// ControlKeysRegistry::Create / Destroy (0x719D50 / 0x719E10): Init's and the destructor's
#include "mousetbl.h"									// Unknown_7228C0 / Unknown_723150 (0x7228C0 / 0x723150): the cursor table's loader / unloader
														// (as tsk_login.cpp)
#include "acticon.h"							// Load_Actions 0x6766E0, Unload_Actions 0x676A00
#include "sbaseview.h"	// StarbaseViewClass: SpaceClientClass::StarbaseView's type (the view tests before l.4147's include)
#include "skillnam.h"							// SkillNamesDatabase: 0x817070, Unload 0x816E60
#include "scriptedmovie.h"						// ScriptedMovieViewClass: view mode 6
#include "skill_ability_names.h"				// SkillAbilityNamesDatabase: 0x814620, Unload 0x814430

void Unknown_74CA90(const char *ini);					// 0x74CA90 (sclient.cpp's attributed run): 'testeffects.ini'
#include "inisup.h"								// INISection, before co_player_relationship.h's "class INISection;" (VC6 takes the first key: Section private)
#include "co_player_relationship.h"				// Unknown_70A7E0 (gutter_color.ini), Unknown_70AD70, Unknown_70BAC0
#include "client_lego_impl.h"							// the bone maps of cbasset.ini: Init_Bone_Maps 0x729BF0, Shutdown_Bone_Maps 0x729D60
#include "mv3dview.h"									// Movie3DViewClass: view mode 3
#include "..\input\input.h"						// Main_Window 0xBDAA7C, Unknown_42EDB0 / 42EA80 / 42E8A0
#include "..\shared\auth_product.h"
// The object at 0xC404D8 is WWAudioClass::_theInstance (WWAudioClass's ctor and dtor set it): the constructor
// sets its +0x19A5, which queues sounds started during the load
#include "WWAudio.h"
#include "avatar.h"
#include "vertmaterial.h"
// The members' classes the constructor and destructor build and free
#include "decal.h"									// Unknown619280Class, DecalLibraryClass
























#include "env_map_manager.h"						// Unknown67D360Class, EnvironmentMapManagerClass
















#include "..\shared\auxdata\auxdata.h"			// Find: 0x74BFB0 (l.4183), 0x744560
#include "..\shared\auxdata\aux_ship_player.h"			// (after auxdata.h: its Type_Name(int) for kv_pair.h, C2665 without); above proj_decal_manager.h: the client emits DeltaTemplate<HullPreviewStatusEnum> 0x755C60 before ~vector<ProjectedDecalAssetClass> 0x755CE0

#include "proj_decal_manager.h"						// ProjectedDecalAssetClass, ProjDecalManagerClass















// The interface objects Init creates (each file's constructor before its first assert; kernel-map-step9.md
// 9f's interface base not rebuilt). The reference-counted ones keep their count in a second base at +0x38
// (RefCountPtr's release reads +0x3C and calls +0x38's slot 0; Shutdown releases the raw pointers so)
// (InterfaceMemberClass, their base, is in intrface.h; pdaint.cpp's PDAInterface in sclient.h: the main view reads the PDA)

#include "camera_manager.h"
#include "..\packets\pktriggeremote.h"			// TriggerEmotePacketClass (TRIGGER_EMOTE 161): the emotes (0x747C70)








// the view at +0x135C, as far as 0x742530 reads it (its class unknown)
// (the stand-in SClientUnknown135CViewClass went, 2026-12-02: 0x742530 reads StarbaseViewClass::PTrade; a line keeps the asserts' __LINE__)	// NAME 1: neutral (D10)

#include "ui_guild.h"	// GuildInterface, the guild window (the chat panel's +0xE0): 0x750210's callers call 0x81BF40
#include "..\packets\pkguildranknamesrequestclient.h"








#include "ui_chat_panel.h"	// ChatPanelInterface, the chat panel (SClient +0x127C)













#include "fontmanager.h"	// FontSys: ui_line_display.h's text objects
#include "ui_line_display.h"						// UILineDisplayClass (0x5A5410, 0x100 bytes; Init passes the SClient as its client)


#include "ui_hot_keys.h"







#include "ui_talkt_space.h"







#include "bridge_int.h"	// BridgeInterface (SClient +0x128C)











#include "galaxy_map_client.h"








#include "targeting.h"


























#include "..\audio\musicmanager.h"	// SClient's +0x132C (made at Init, 0x1FC bytes)










#include "..\audio\sectorsound.h"	// SClient's +0x1330 (made at 0x750A70, 0x58 bytes)








#include "unknown_723210.h"






// The 0x50-byte view at SpaceClientClass +0x1358 (constructor 0x514CC0): sclient.h








// The camera manager's callback: SignalBaseClass::MemberCallback (unknown_signalbase.h; vtable 0xB032D8 over the base's
// 0xAEDB58, RTTI 0xB9AC18 names the object's class SpaceClientClass): its members out of line, the destructor 0x758EF0,
// 0x7593E0, 0x759400, 0x759420 (Event_Type), 0x759830 (Is_Equal), 0x7598B0 (Execute), 0x7599B0 (deleting destructor)
#include "unknown_signalbase.h"
typedef SignalBaseClass::CallbackClass SClientCallbackBaseClass;	// NAME 1 [SClientCallbackBaseClass]: neutral (D10)
typedef SignalBaseClass::MemberCallback<CameraModuleClass, SpaceClientClass, void (SpaceClientClass::*)(CameraModuleSignal *, CameraModuleClass *), CameraModuleSignal> SClientCallbackClass;	// NAME 1 [SClientCallbackClass]: neutral (D10)
#include "cammod.h"

// 0x73FEF0 (0x749590, 0x749A70, 0x749ED0): the text without its leading and trailing white space (not static: the client emits it first, before 0x740400)
std::string Unknown_73FEF0(const char *text) {	// NAME 1 neutral [text 2]: a placeholder kept (the text trimmed of white space; moved only)
	const char *end = text + strlen(text) - 1;
	while (isspace(*text)) text++;
	while (end > text && isspace(*end)) end--;
	return(std::string(text, end + 1)); }
// 0x740050 (0x749590, 0x749ED0): the text cut at the delimiters into at most max words, the last one the rest of it (not static, as 0x73FEF0)
void Unknown_740050(const char *text, const char *delimiters, unsigned max, std::vector<std::string> &words) {	// NAME 1 neutral [text 2, delimiters 2, max 2, words 2]: a placeholder kept (D10)
	if (max == 0) return;
	if (max == 1) { words.push_back(text); return; }
	char *copy = nstrdup(text);
	char *token = strtok(copy, delimiters);
	while (token != NULL && max > 2) { words.push_back(token); token = strtok(NULL, delimiters); max--; }
	if (token != NULL) {
		words.push_back(token);
		token = strtok(NULL, "");
		if (token != NULL) words.push_back(token); }
	delete [] copy; }
// The font database Init asks: sclient.h's SClientFontDatabaseClass (fontdatabase.cpp's at 0xBE67BC; the options
// at 0xBE8B38 are option.h's OptionManagerClass::Instance)






#include "mesh.h"										// 0xBBB084 is MeshClass::Legacy_Meshes_Fogged (mesh.cpp's .data, true): Init clears it
// 0xC07550 is Render2DClass::ScreenResolution (render2d.h, included above): the text's coordinate range
// (Init, Shutdown and Do_Frame push PxProcess on px_process.h's PxProcessList::Push 0x455D10 and pop it with
// PxProcessList::Pop 0x455F60)


static std::string Unknown_BE81B0("megan_wlc.wav");	// 0xBE81B0: not used (its initialiser 0x740400 and atexit destructor 0x7404C0 sit between 0x740050 and the constructor)  // NAME 1 [Unknown_BE81B0]: neutral (D10)
static int INIUsers;									// 0xBE81C0: Load_INIs / Unload_INIs  // NAME 2: what it counts
struct TestEffectStruct; static std::vector<TestEffectStruct> Unknown_BE7D80;	// 0xBE7D80: testeffects.ini's records (0x74CA90; initialiser 0x740530, atexit 0x740570)  // NAME 1: neutral (D10)
// 0x7405E0
SpaceClientClass::SpaceClientClass(ClientTaskClass *task) :
	IsInitializing(true),
	Unknown126C(-1),
	Unknown1270(NULL),
	Mouse(NULL),
	GadgetList(0),
	LineDisplay(NULL),
	PDAWindow(NULL),
	Unknown1288(0),
	Bridge(NULL),
	HotKeys(NULL),
	VerbManager(NULL),
	GalaxyMap(NULL),
	Targeting(NULL),
	CameraManager(NULL),
	Unknown12B0(0),

	Unknown12B8(0),
	Unknown12BC(0),
	AuxData(0),
	PlayerVarAuxData(1),
	Unknown12D4(0),
	Ticket(0),
	Unknown1320(true),
	Unknown1324(0),
	MusicManager(NULL),
	SectorSound(0),
	Unknown1334(NULL),
	EnvironmentMapManager(NULL),
	ProjDecalManager(NULL),
	CurrentView(0),
	MainView(NULL),
	Unknown1358(NULL),
	StarbaseView(NULL),
	Movie3DView(NULL),
	ScriptedMovieView(NULL),
	LoadingView(NULL),
	ViewMode(2),
	Unknown1370(3),
	Unknown1374(3),
	Unknown1378(0),
	Unknown137C(false),
	Unknown1380(0),
	Task(task),
	Unknown1388(false),
	Unknown138C(0),
	Unknown1390(0),
	DockTargetID(0),
	Unknown13B0(0),
	TractorTargetID(0),
	LandTargetID(0),
	Unknown13BC(0),
	Unknown13C0(false),
	Unknown13C1(false),
	Text(NULL),
	Unknown14EC(0),
	Unknown14F0(false),
	Unknown14F4(0)
{
	PlayerVarAuxData[0] = NULL;
	Unknown1334 = new DecalLibraryClass;
	EnvironmentMapManager = new EnvironmentMapManagerClass;
	ProjDecalManager = new ProjDecalManagerClass;
	WWAudioClass::Get_Instance()->m_Unknown19A5 = true;

}


// 0x740BB0
SpaceClientClass::~SpaceClientClass()
{
	ControlKeysRegistry::Destroy(this);
	if (Unknown1334) delete Unknown1334;
	Unknown1334 = NULL;
	if (EnvironmentMapManager) delete EnvironmentMapManager;
	EnvironmentMapManager = NULL;
	if (ProjDecalManager) delete ProjDecalManager;
	ProjDecalManager = NULL;
	std::hash_map<unsigned, AvatarClass *>::iterator it;
	for (it = Unknown1394.begin(); it != Unknown1394.end(); it++) {
		AvatarClass *object = (*it).second;
		if (object) {
			object->Remove();
			object->Release_Ref();
		}
	}
	Unknown1394.clear();
}

// 0x740F60
void SpaceClientClass::Load_INIs()
{
	if (INIUsers == 0) {
		Unknown_7228C0();
		Load_Actions("action.ini");
		SkillNamesDatabase::Init("cskill_t.ini", "cskill_ex_t.ini");
		SkillAbilityNamesDatabase::Unknown_814620("cskill_ability_t.ini", "cskill_ability_ex_t.ini");
		Unknown_74CA90("testeffects.ini");
		Unknown_70A7E0(std::string("gutter_color.ini"));
		ClientLegoImplClass::Initialize(std::string("cbasset.ini"));
	}
	INIUsers++;
}

// (the process list: client.h's inline ClientClass::Get_Px_Process, 0x741180 0x741BB0)
// 0x741180
void SpaceClientClass::Init()
{
	Unknown_BE67BC->Load(0);
	VerbManager = new VerbManagerClass(this);
	PxProcessList::Push(Get_Px_Process());
	MeshClass::Legacy_Meshes_Fogged = false;
	Unknown_745350();
	Unknown13CC.Load_From_Options();
	INIClass metals;
	metals.Load("metals.ini");
	RSLRegistry->Unknown_763E70("rs.ini");
	Unknown1334->Load("decal_textures.ini", "decal_swatches.ini", "secret_decal_textures.ini");
	ProjDecalManager->Load("proj_dec.ini");
	Unknown1270 = new InputDispatcherClass;
	Unknown_7451D0();
	Load_INIs();
	ControlKeysRegistry::Create(this);
	Mouse = new LoginUnknown18Class(this);
	Mouse->Set_Cursor(2);
	ChatPanel = Create_NEW(new ChatPanelInterface(this));
	ChatPanel->One_Time();
	LineDisplay = new LineDisplayInterface(this);
	LineDisplay->One_Time();
	GalaxyMap = new GalaxyMapClient;
	Targeting = new TargetSelectClass(this);
	PDAWindow = new PDAInterface(this);
	PDAWindow->One_Time();
	Bridge = new BridgeInterface(this);
	HotKeys = new HotKeysInterface(this);
	MainView = new MainViewClass(Task);
	MainView->Init();
	MainView->Init_Interface();
	LoadingView = new LoadingViewClass(Task);
	LoadingView->Init();
	Peek_Environment_Map_Manager()->Init("envmaps.ini");
	Unknown1358 = new MenuViewClass(Task);
	Unknown1358->Init();
	Unknown1358->Init_Interface();
	Unknown129C = Create_NEW(new SpaceTalkTreeInterface(this));
	Unknown129C->One_Time();
	Unknown129C->Change_View(MainView, 0);
	Set_Current_Talk_Tree(Unknown129C); Unknown129C.Peek(); Unknown129C.Peek(); Unknown129C.Peek(); Unknown129C.Peek();	// device (D302): dead-read x4, holds 0x741180 (the site's nested budget, so the converting operator= 0x758970 stays out of line in 0x74C9D0's else branch as the client's call at 0x74165B; the getters Peek_Environment_Map_Manager() and Get_Player_Chase_Camera_Module() above spend the rest, was nine reads)






	CameraClass *camera = new CameraClass;
	camera->Set_Clip_Planes(6.0f, 600000.0f);
	MainView->Set_Camera(camera);
	camera->Release_Ref();

	CameraManager = new CameraManagerClass(this);
	CameraModuleClass::Get_Signal_Map().connect((CameraModuleClass *)CameraManager->Get_Player_Chase_Camera_Module(), this, &SpaceClientClass::Unknown_744E50);	// the typed connect: the client takes the sender (ebx) and the member pointer (edi:ebp) before calling Get_Signal_Map


	if (OptionManagerClass::Instance->Get_Bool("Bridge_Mode")) {
		Set_Camera_Mode(0);
	} else {
		Unknown_75A5D0();
	}
	Unknown12B0 = CurrentTime;

	CameraModeStruct &mode = Get_Current_Camera_Mode();
	CameraManager->Set_Heading(mode.Heading);
	CameraManager->Set_Distance(mode.Distance);
	CameraManager->Set_Tilt(mode.Tilt);
	CameraManager->Set_Elevation_Offset(mode.ElevationOffset);
	CameraManager->Unknown_79B4B0(CurrentCameraMode == 0);
	CameraManager->Set_FOV(mode.FOV);	// fld / fstp in the client (inline setter)
	Unknown_744C10();

	MusicManager = new MusicManagerClass;
	Unknown_7518A0();
	PxProcessList::Pop();
	Unknown1380 = 0;
	if (Unknown137C) {
		MainView->Unknown_514220();
	} else {
		MainView->Unknown_5141A0();
	}
	Unknown1374 = 3;

	Font = Create_NEW(new Font3DInstanceClass("font_med10.tga"));
	Text = new Render2DTextClass(Font.Peek());
	Text->Set_Coordinate_Range(Render2DClass::Get_Screen_Resolution());
	Text->Enable_Alpha(true);
	Text->Reset();
}

// 0x741B70
void SpaceClientClass::Unload_INIs()
{
	if (--INIUsers == 0) {
		Unknown_723150();
		Unload_Actions();
		SkillNamesDatabase::Unload();
		SkillAbilityNamesDatabase::Unload();
		Unknown_70AD70();
		ClientLegoImplClass::Shutdown_Bone_Maps();
	}
}

// the twelve dead member sums at the end grow the pool (D272, the 0x522860 lever): with them the +0x133C vector loop inlines its element destructor as the client
// 0x741BB0
void SpaceClientClass::Shutdown()
{
	Unknown129C = NULL;
	Set_Current_Talk_Tree(NULL);
	// (0x74C9D0 inlined: the talk tree back to the space one)

	Unknown_742530(0);
	PxProcessList::Push(Get_Px_Process());

	// two empty frames
	SimpleSceneClass *scene = new SimpleSceneClass;
	CameraClass *camera = new CameraClass;
	WW3D::Begin_Render(true, true, Vector3(0, 0, 0));
	WW3D::Render(scene, camera, true, true, Vector3(0, 0, 0));
	WW3D::End_Render(true);
	WW3D::Begin_Render(true, true, Vector3(0, 0, 0));
	WW3D::Render(scene, camera, true, true, Vector3(0, 0, 0));
	WW3D::End_Render(true);
	scene->Release_Ref();
	camera->Release_Ref();

	MusicManager->Stop();
	delete MusicManager;
	MusicManager = NULL;
	delete SectorSound;
	SectorSound = NULL;

	CameraModuleClass::Get_Signal_Map().Remove((CameraModuleClass *)CameraManager->ChaseModule, this, &SpaceClientClass::Unknown_744E50, CameraModuleSignal(false));



	delete CameraManager;
	CameraManager = NULL;

	if (MainView) {
		MainView->Shutdown();
	}
	if (Unknown1358) {
		Unknown1358->Shutdown();
	}
	if (StarbaseView) {
		StarbaseView->Shutdown();
	}
	if (Movie3DView) {
		Movie3DView->Shutdown();
	}
	if (ScriptedMovieView) {
		ScriptedMovieView->Shutdown();
	}
	if (LoadingView) {
		LoadingView->Shutdown();
	}
	REF_PTR_RELEASE(LineDisplay);
	REF_PTR_RELEASE(PDAWindow);
	delete GalaxyMap;
	GalaxyMap = NULL;
	delete Targeting;
	Targeting = NULL;
	delete Bridge;
	Bridge = NULL;
	REF_PTR_RELEASE(HotKeys);
	ChatPanel = NULL;
	delete MainView;
	MainView = NULL;
	delete Unknown1358;
	Unknown1358 = NULL;
	delete StarbaseView;
	StarbaseView = NULL;
	delete Movie3DView;
	Movie3DView = NULL;
	delete ScriptedMovieView;
	ScriptedMovieView = NULL;
	delete Mouse;
	Mouse = NULL;
	delete LoadingView;
	LoadingView = NULL;
	if (RSLRegistry) {
		RSLRegistry->Shutdown();
		delete RSLRegistry;
		RSLRegistry = NULL;
	}
	if (Unknown1334) { delete Unknown1334; Unknown1334 = NULL; }
	if (EnvironmentMapManager) { delete EnvironmentMapManager; EnvironmentMapManager = NULL; }
	if (ProjDecalManager) { delete ProjDecalManager; ProjDecalManager = NULL; }



	Unload_INIs();
	delete Unknown1270;
	Unknown1270 = NULL;
	delete Unknown12BC;
	Unknown12BC = NULL;
	Unknown_7555B0();

	// the effects left: out of the list, then eff_o.cpp's 0x6E6A90 for each
	HashNodeClass<EffectClass *> *node = EffectList.First_Valid();
	while (node) {
		HashNodeClass<EffectClass *> *next = node->Next_Valid();
		EffectList.Remove(node);
		Unknown_6E6A90(node->Get_Record());

		node = next;
	}

	delete VerbManager;
	VerbManager = NULL;
	WW3D::Stop_Movie_Capture();
	Font = NULL;
	delete Text;
	Text = NULL;
	PxProcessList::Pop(); (void)(Unknown1374 + 100); (void)(Unknown1374 + 101); (void)(Unknown1374 + 102); (void)(Unknown1374 + 103); (void)(Unknown1374 + 104); (void)(Unknown1374 + 105); (void)(Unknown1374 + 106); (void)(Unknown1374 + 107); (void)(Unknown1374 + 108); (void)(Unknown1374 + 109); (void)(Unknown1374 + 110); (void)(Unknown1374 + 111);	// device (D302): dead-read x12, holds 0x741BB0 (dead sums: they grow the pool so the +0x133C loop inlines its element destructor; the getters Get_Galaxy_Map / Get_Player_Chase_Camera_Module change nothing, Peek_Environment_Map_Manager costs rows)
}

// 0x742530
UIViewClass *SpaceClientClass::Unknown_742530(UIViewClass *view)
{
	UIViewClass *old = CurrentView;
	if (old) old->On_Focus(false);
	CurrentView = view;
	PDAWindow->Unknown_695F40();
	ChatPanel->Unknown_5685C0();
	UIViewClass *inner = NULL;
	if (view) {
		inner = view->Unknown_1C();
		if (inner) GadgetList = inner->Unknown2C; else GadgetList = 0;
		Mouse->Set_Scene(view->Unknown_3C());
		CurrentView->On_Focus(true);
		if (CurrentView == MainView || CurrentView == StarbaseView) {
			PDAWindow->Change_View(inner, 1);
			ChatPanel->Change_View(inner, 1);
			if (MainView) MainView->Unknown34->Deactivate();
			if (StarbaseView) StarbaseView->Unknown34->Deactivate();
			Unknown1388 = false; Unknown1298->Unknown_64EED0();
			if (MainView && MainView->Unknown1E4 && MainView->Unknown1E4->Active) MainView->Unknown1E4->Deactivate();
			if (StarbaseView && StarbaseView->PTrade.Peek() && StarbaseView->PTrade.Peek()->Active) StarbaseView->PTrade.Peek()->Deactivate();
			if (MainView && MainView->Cpit) MainView->Cpit->Unknown_584A20();
		} else {
			PDAWindow->Change_View(NULL, 0); ChatPanel->Change_View(NULL, 0);
		}
		HotKeys->Change_View(CurrentView->Unknown_1C(), 1);
	} else {
		Mouse->Set_Scene(NULL);
		PDAWindow->Change_View(NULL, 0); ChatPanel->Change_View(NULL, 0); HotKeys->Change_View(NULL, 0);
	}
	LineDisplay->Change_View(inner, 1);
	Unknown14F0 = true;
	return(old);
}

// 0x7427A0
void SpaceClientClass::Unknown_08()
{
}

// 0x7427C0
void SpaceClientClass::Process_Packets()
{
	WWPROFILE("SClient::Process_Packets");

	VirtualPacketClass *packet;  // NAME 2 builder
	while ((packet = ((BufferedConnectionClass *)Connection)->Peek_Packet()) != NULL) {
		if (Task->Has_Focus() && LoadingView->IsLoading) {
			LoadingView->Render(true);
		}
		if (!packet->Process_Packet(this)) {
			return;
		}
		delete Connection->Receive_Packet();
	}
}

// 0x7428F0
void SpaceClientClass::Process_Messages()
{
	MSG msg;
	while (PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE)) {
		if (GetMessage(&msg, NULL, 0, 0)) {
			TranslateMessage(&msg);
			if (msg.message == WM_PAINT) {
				RedrawWindow(Main_Window, NULL, NULL, RDW_INVALIDATE | RDW_ERASE);
			}
			DispatchMessage(&msg);
		}
	}
}






























#include "..\packets\pkclientchat.h"











// The packet is a temporary (a named local cost 6 rows); the avatar id through Get_Avatar_ID() gives the client's eax for the button > 1 call's table
// 0x7429B0 (Do_Frame, after the lost-connection check: the reset-ship question; out of line as the client has it)

void SpaceClientClass::Unknown_7429B0()
{
	if (Unknown1378 == 1) {


		FAIL_IF(!CurrentView) return;
		UIViewClass *ui_view = CurrentView->Unknown_1C();

		FAIL_IF(!ui_view) return;
		DialogBoxInterface *dialog = ui_view->Get_Unknown34();  // NAME 2 builder [dialog 2]

		FAIL_IF(!dialog) return;
		int button = dialog->Unknown_5890B0("YES_NO");
		if (button == 1) {
			dialog->Deactivate();
			Unknown1378 = 0;
			Send_Packet(&ClientChatPacketClass(Get_Avatar_ID(), "/resetship", CLIENT_CHAT_TO_ENTIRE_SECTOR, NULL));

			return;
		} else if (button > 1) {

			dialog->Deactivate();
			Unknown1378 = 0;
		}
	}
}




#include "sound_manager.h"							// SoundManagerClass, TheSoundManager 0xBE82A4





#include "..\shared\observer.h"					// Frame_Toggle

#include "..\shared\auxdata\unknown_root_time.h"	// Get_Milliseconds 0x4A3B40




#include "gadget.h"										// 0x65F780: GadgetClass::Process_Input over the view's gadgets, as tsk_login.cpp

#include "..\audio\soundlib.h"
#include "..\shared\auxdata\delta.h"

// 0x742B60 (in the client's order, after 0x7429B0; no assert line moves)
int SpaceClientClass::Do_Frame(bool focused)
{
	if (Connection->Is_Dead()) {
		if (IsInitializing) {
			return(1);
		}
		SoundLibrary::Play_2D_Sound("Lost_Connection", 2);
		if (CurrentView && CurrentView == StarbaseView) {
			StarbaseView->Get_Unknown34()->Unknown_588A70("OK", 0, "Lost connection to server.", 0x140, 0, 0);
		} else {
			MainView->Get_Unknown34()->Unknown_588A70("OK", 0, "Lost connection to server.", 0x140, 0, 0);
		}
		Unknown1388 = true;
		Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "Lost connection to server.", 0);
		delete Connection;
		Connection = new BufferedConnectionClass(new NullConnectionClass);
	} else {
		float a, b, c, d, e, f;
		int g = 0;
		Connection->Get_Stats(&a, &b, &c, &d, &e, &f, &g);
		bool lagging = false; if (g > 15) lagging = true;
		if (lagging != ChatPanel->Unknown_56BA80()) {
			ChatPanel->Set_Lag_Flag(lagging);
		}
	}

	// the age step: the player's aux data, then every object's (co.cpp's slot +0x1C 0x6F5120)
	if (!IsInitializing) {
		((DeltaItem *)AuxData)->Clear_Changed();
		HashNodeClass<ClientObjectClass *> *node = ObjectList.First_Valid();
		while (node && node->Next()) {
			node->Get_Record()->Unknown_1C();
			node = node->Next();
		}
	}
	PxProcessList::Push(PxProcess);
	int saved = Frame_Toggle;
	Frame_Toggle = Unknown1128 ^ 1; Unknown1128 = Frame_Toggle;
	Unknown12D4 = 0;
	CurrentTime = Get_Milliseconds();

	// input
	if (focused) {
		WW3D::Sync(CurrentTime);
		if (!LoadingView || !LoadingView->IsLoading) {
			KernelEventClass event;
			Unknown_42EDB0();
			if (GadgetList) {
				int i = 0;
				do {
					event = GadgetClass::Process_Input(GadgetList);
					if (!Unknown1270->Process_Event(&event) && (!CurrentView || !CurrentView->Get_Unknown04()->Process_Event(&event))) {
						if (ScriptedMovieView) {
							ScriptedMovieView->Unknown_802960(event);
						} else if (!Unknown_7436A0(event)) {
							Unknown_744240(event);
						}
					}
				} while ((Unknown_BE5F34 & (GadgetClass::KEYBOARD | GadgetClass::WHEEL)) && i++ < 20);
			} else {
				if (Unknown_42EA80(&event)) {
					Unknown_42E8A0(&event);
				}
				Unknown_743380(&event);
			}
		}
	}

	Process_Packets();
	TheSoundManager->Unknown_75B320();
	if (!IsInitializing) {
		Process_AI();
		CurrentView->Process();
		if (Bridge->Scene.Peek()) {
			Bridge->Do_Frame(MainView->Unknown_7C());
		}
		if (CurrentView == MainView) {
			MainView->Update_Radar();
		}
		if (Unknown12BC && Unknown12BC->Unknown_04()) {
			delete Unknown12BC;
			Unknown12BC = NULL;
		}
		Unknown_7429B0();
		Unknown_74EDB0();
		Unknown_751660();
		Unknown_74F5C0();
	}

	// the movie views that are done (0x74BD10 and 0x74BF00 inline)
	if (ViewMode == 3 && Movie3DView->Is_Done()) {
		End_3D_Movie();
	}
	if (ViewMode == 6 && ScriptedMovieView->Unknown_802930()) {
		Unknown_74BF00(Unknown1370);
	}

	// the lost-connection box answered
	if (Unknown1388) {
		UIViewClass *view = (CurrentView && CurrentView == StarbaseView) ? (UIViewClass *)StarbaseView : MainView;	// NAME 2 builder: what it holds
		if (view->Get_Unknown34()->Unknown_5890B0(NULL) > 0) {
			Unknown12D4 = 1;
			MainView->Get_Unknown34()->Deactivate();
			Unknown1388 = false;
		}
	}
	Frame_Toggle = saved;
	PxProcessList::Pop();
	return(Unknown12D4);
}



























// 0x743290 (cpacket.cpp: LOGOFF_CONFIRMATION 186; 0x74ABC0 after a quitting logoff): Do_Frame's answer by
// the logoff Unknown138C asked (0x74BB50: 1 desktop, 2 login screen, 3 character selection)
void SpaceClientClass::Unknown_743290()
{
	switch (Unknown138C) {
		case 0:




			G_ASSERT(0);
			break;
		case 1:
			Unknown12D4 = 3;
			break;
		case 2:
			Unknown12D4 = 1;
			break;
		case 3:
			Unknown12D4 = 2;
			break;



		default:

			G_ASSERT(0);
			break;
	}
}

// 0x743330
void SpaceClientClass::Set_Debug_Mode(bool on)	// NAME 2 builder [on 2]: ClientClass's slot +0x3C
{
	ClientClass::Set_Debug_Mode(on);
	Print(0x17, "Debug mode turned %s.", on ? "ON" : "OFF");
}


















































































#pragma auto_inline(off)	// device (D302): auto-inline, holds 0x742B60 (the client calls 0x743380 from Do_Frame)
// 0x743380 (Do_Frame without the +0x1278 gadget source: the input queue's event to the dispatchers, then the
// scripted movie view or the key handler 0x7436A0)
void SpaceClientClass::Unknown_743380(KernelEventClass *event)
{
	if (!Unknown1270->Process_Event(event) && (!CurrentView || !CurrentView->Get_Unknown04()->Process_Event(event))) {
		if (ScriptedMovieView) {
			ScriptedMovieView->Unknown_802960(*event);
		} else {
			Unknown_7436A0(*event);
		}
	}
}
#pragma auto_inline(on)
// 0x743440 (no caller in the client: dead code kept): Do_Frame's input block as a function; 0x7436A0's answer unused
void SpaceClientClass::Unknown_743440() {
	if (LoadingView && LoadingView->IsLoading) return;
	KernelEventClass event; Unknown_42EDB0();
	if (GadgetList) { int i = 0;	// NAME 1 neutral: the loop's counter
		do { event = GadgetClass::Process_Input(GadgetList);
			if (!Unknown1270->Process_Event(&event) && (!CurrentView || !CurrentView->Get_Unknown04()->Process_Event(&event))) {
				if (ScriptedMovieView) ScriptedMovieView->Unknown_802960(event); else Unknown_7436A0(event); }
		} while ((Unknown_BE5F34 & (GadgetClass::KEYBOARD | GadgetClass::WHEEL)) && i++ < 20);
	} else { if (Unknown_42EA80(&event)) Unknown_42E8A0(&event);
		if (!Unknown1270->Process_Event(&event) && (!CurrentView || !CurrentView->Get_Unknown04()->Process_Event(&event))) {
			if (ScriptedMovieView) ScriptedMovieView->Unknown_802960(event); else Unknown_7436A0(event); } } }

#include "option.h"
#include "..\packets\pkmove.h"
static std::string &Unknown_Module() { static std::string module("sclient"); return module; } static void Unknown_Register_Key(const std::string &module, const char *name, int id) { ControlKeysRegistry::Register_Key(module, name, id); }	// device (D302): inline-helper x2, holds 0x7436A0 (Unknown_Module, Unknown_Register_Key: each written at its site loses it; the FOV read is camera_manager.h's Get_FOV)	// 0x7436A0's module static, FOV FPU read, and first-four-key layer  // NAME 1 [Unknown_Module, Unknown_Register_Key, module, name, id]: neutral (D10)
// 0x7436A0: exact via Unknown_Module, Unknown_Get_FOV, Get_Avatar_ID, Get_Current_Camera_Mode, named m in case 3, wrapped if/else in case 5/6
// 0x7436A0 (Do_Frame: an event no dispatcher took; the module 'sclient' keys, registered on the first call)
bool SpaceClientClass::Unknown_7436A0(KernelEventClass event)
{
	if (!(event.Flags & 0x1000) && event.Key != 0) {
		if (event.Key == 0x1B) {
			ChatPanel->Unknown_565F30(2);
			return(true);
		}
		std::string &module = Unknown_Module();
		static bool first = true;
		if (first) {
			first = false;
			Unknown_Register_Key(module, "Screenshot", 0);
			Unknown_Register_Key(module, "Toggle Auto Level", 1);
			Unknown_Register_Key(module, "Restore Camera", 2);
			Unknown_Register_Key(module, "First Person", 3);
			ControlKeysRegistry::Register_Key(module, "Save Camera", 4);
			ControlKeysRegistry::Register_Key(module, "Next Camera", 5);
			ControlKeysRegistry::Register_Key(module, "Prev Camera", 6);
		}
		int key = ControlKeysRegistry::Get_Key_Id(this, module, *(ControlKeyValueStruct *)&event);  // NAME 2 builder
		switch (key) {
			case -1:
				break;
			case 0:
				Unknown_74D990(CHAT_TYPE_DEBUG, "Taking Screenshot...", 0);
				WW3D::Make_Screen_Shot("ScreenShot", 1.3f, 2);
				Unknown_74D990(CHAT_TYPE_DEBUG, "*SNAP* Done!", 0);
				return(true);
			case 1:
				Connection->Send_Packet(&MovementPacketClass(Get_Avatar_ID(), MOVE_TYPE_AUTOLEVEL_TOGGLE));
				return(true);
			case 2:
				Select_Self();
				return(true);
			case 3:
				if (!Is_In_Space()) {
					OptionBoolClass *option = OptionManagerClass::Instance->Find_Bool("Bridge_Mode");  // NAME 2 builder
					if (CurrentCameraMode == 0) {
						unsigned m = Unknown_75A5D0(); Print(0x17, "Camera set to 3rd person mode %i,", m);
						if (option) option->Set_Value(false);
					} else {
						Set_Camera_Mode(0);
						Unknown_74D990(CHAT_TYPE_DEBUG, "Camera set to 1st person mode.", 0);
						if (option) option->Set_Value(true);
					}
					Select_Self();
				}
				return(true);
			case 4:
				if (Is_In_Space()) {
					Unknown_74D990(CHAT_TYPE_DEBUG, "Cannot save camera in starbase.", 0);
				} else if (CurrentCameraMode == 0) {
					Unknown_74D990(CHAT_TYPE_DEBUG, "Cannot save camera in first person mode.", 0);
				} else {
					CameraModeStruct &mode = Get_Current_Camera_Mode();
					mode.Tilt = CameraManager->Get_Tilt();
					mode.Distance = CameraManager->Get_Distance();
					mode.Heading = CameraManager->Get_Heading();
					mode.ElevationOffset = CameraManager->Get_Elevation_Offset();
					mode.FOV = CameraManager->Get_FOV();
					if (Unknown_745490()) {
						Print(0x17, "Camera Slot %i Saved: H%.2f, T:%.2f, D:%.2f FOV:%.2f EO:%.2f", CurrentCameraMode, mode.Heading, mode.Tilt, mode.Distance, mode.FOV, mode.ElevationOffset);
						return(true);
					}
					Print(0x17, "Failed to save Camera Slot %i!", CurrentCameraMode);
					return(true);
				}
				break;
			case 5:
			case 6:
				if (!Is_In_Space()) {
					if (CurrentCameraMode == 0) {
						Unknown28 = !Unknown28;
						if (*(volatile unsigned *)&CurrentCameraMode == 0 && *(volatile bool *)&Unknown28) {	// device (D302): volatile-read x2, holds 0x7436A0 (provisional register pin, workflow.md 3.1.2)
							Unknown_74D990(CHAT_TYPE_DEBUG, "Camera set to 1st person mode with bridge.", 0);
						} else {
							Unknown_74D990(CHAT_TYPE_DEBUG, "Camera set to 1st person mode without bridge.", 0);
						}
						Select_Self();
					} else {
						switch (key) {
							case 5: Unknown_75A570(); break;
							case 6: Unknown_75A5A0(); break;
						}
						Select_Self();
						Print(0x17, "Camera set to 3rd person mode %i", CurrentCameraMode);
					} return(true); }
				break;
			default:
				G_ASSERT(false);
				break;
		}
	}
	return(false);
}

// @0x744240 (ret 0x10: the event by value, nothing done; after 0x7436A0, the client's order). Do_Frame calls it:
// auto_inline(off), as the client keeps the call (defined in this file it is inlined away, Do_Frame loses its match)
#pragma auto_inline(off)	// device (D302): auto-inline, holds 0x742B60
void SpaceClientClass::Unknown_744240(KernelEventClass event)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
}
#pragma auto_inline(on)

// (F7: exact with every walk as while (node && node->Next()), 0x7456B0's RenderStars set through MainViewClass's inline Set_Render_Stars (inlined at depth two it gives the client's eax / edx and this in edi) and the starbase test as the client's own Is_In_Space 0x744B60 inlined: that expansion spends the inline budget the dead InfluenceList.First_Valid() stood for, so the third list's Remove 0x7572E0 is called out of line with no device)
// 0x744260 (after 0x744240, the client's order: no assert line moves; no asserts of its own)
void SpaceClientClass::Process_AI()	// NAME 5 string: WWPROFILE "SClient::Process_AI"
{
	WWPROFILE("SClient::Process_AI");

	// every object's per-frame update (co.cpp's slot +0x20 0x6F3C60)
	HashNodeClass<ClientObjectClass *> *node = ObjectList.First_Valid();	// NAME 2 builder
	while (node && node->Next()) {
		node->Get_Record()->Unknown_20();
		node = node->Next();
	}
	if (!Is_In_Space()) {
		CameraManager->Unknown_799E40();
	}

	// the effects that are done: out of the list, then eff_o.cpp's 0x6E6A90
	HashNodeClass<EffectClass *> *enode = EffectList.First_Valid();	// NAME 2 builder
	while (enode && enode->Next()) {
		HashNodeClass<EffectClass *> *next = enode->Next();	// NAME 2 builder
		EffectClass *effect = enode->Get_Record();	// NAME 2 builder
		if (!effect->Unknown_6E6AD0()) {
			EffectList.Remove(enode);
			Unknown_6E6A90(effect);
		}
		enode = next;
	}


	Unknown_7456B0();

	// the third list's records against the main view's camera position: those that refuse go
	Vector3 position = (MainView->Unknown_7C())->Get_Position();	// NAME 2 builder: the main view camera's position
	HashNodeClass<Unknown86CRecordClass *> *rnode = InfluenceList.First_Valid();	// NAME 2 builder
	while (rnode && rnode->Next()) {
		HashNodeClass<Unknown86CRecordClass *> *next = rnode->Next();	// NAME 2 builder
		Unknown86CRecordClass *record = rnode->Get_Record();	// NAME 2 builder
		if (!record->Unknown_08(position)) {
			InfluenceList.Remove(rnode);
			delete record;
		}
		rnode = next;
	}
}





#include "..\packets\pkuitrigger.h"						// UiTriggerPacketClass (UI_TRIGGER 101): 0x744560 (defined here, after auxdata.h: Find)
// 0x744560: the client calls safe_cast<DeltaTemplate<int> > out of line in auxdata.h's Find, reached through its set find Find_Valid: one to three inline calls after the find hold it there, and nothing in the bytes says which the client's is (the packet's constructor 0x8AB800 has this one caller; a by-reference Send_Packet does it too but loses seven functions as the tree's send form: attempts.py show 0x744560)
// 0x744560 (ui_cpit.cpp: 11 when the hulk is let in, 12 when it goes): a UI_TRIGGER packet with the avatar's id
// when the player's ClientSendUITriggers field is set and positive
void SpaceClientClass::Unknown_744560(int arg)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{

	const DeltaTemplate<int> *t = Find_Valid<DeltaTemplate<int> >(AuxData, "ClientSendUITriggers");	// NAME 1 neutral: the ClientSendUITriggers field (a filler name)
	if (t && t->Is_Valid() && t->Get_Value() > 0) {	// device (D302): dead-read (the doubled Is_Valid() test: the set find has made it), holds 0x744560 (without it Cast is inline: residue 7; N36 2026-12-06: Find + Is_Valid() written out, flat or nested, also 7)
		Send_Packet(&UITriggerPacketClass(Get_Avatar_ID(), arg));
	}
}

// 0xBB9C40: DX8Wrapper::_EnableTriangleDraw (DX8Wrapper::Draw 0x9252A0 reads it): both off while 0x744690 renders the first frames
// (N25: exact once the listener sits in an if (camera != NULL) block; the early-return form copied tm row by row)
// 0x744690: ClientTaskClass::Render's frame: the loading view's while loading, else the current view's, then the listener
void SpaceClientClass::Render()
{
	ThreadClass::Switch_Thread();
	if (Task->Has_Focus() && LoadingView->IsLoading) {
		ChatPanelInterface *panel = ChatPanel.Peek();	// NAME 2 builder
		if (panel) {
			panel->Unknown_5685C0();
			panel->Unknown_568690(); }
		LoadingView->Render(true);
		if (MusicManager) {
			MusicManager->Update(MusicManagerClass::MUSIC_TYPE_WANDER, 0, 0, 8);
			SoundLibrary::On_Frame_Update();
		}
		if (SectorSound) {
			delete SectorSound;
			SectorSound = NULL;
		}
		return;
	}
	if (Unknown14F0) {
		Send_Packet(&ClientChatRequestPacketClass(0x1E, PlayerID));
		Unknown14F0 = false;
	}
	if (IsInitializing && !Unknown1388) {
		return;
	}
	Mouse->Update();
	bool dx8_draw = DX8Wrapper::_Is_Triangle_Draw_Enabled();	// NAME 2 builder
	bool sorting_draw = SortingRendererClass::_Is_Triangle_Draw_Enabled();	// NAME 2 builder
	bool on = true;	// NAME 2 builder
	if (Unknown1374) {
		on = false;
		WWAudioClass::Get_Instance()->m_Unknown19A5 = true;
		DX8Wrapper::_Enable_Triangle_Draw(false);
		SortingRendererClass::_Enable_Triangle_Draw(false);
	}
	if (CurrentView) {
		CurrentView->Render(on);
	}
	if (Unknown1374) {
		Unknown1374--;
		DX8Wrapper::_Enable_Triangle_Draw(dx8_draw);
		SortingRendererClass::_Enable_Triangle_Draw(sorting_draw);
		TextureLoader::Flush_Pending_Load_Tasks();
		if (Unknown1374 == 0 && WWAudioClass::Get_Instance()) {
			WWAudioClass::Get_Instance()->Unknown_Resume_All();
		}
	}
	RenderObjClass *camera;	// NAME 2 builder
	if (Is_In_Space()) {
		camera = (RenderObjClass *)Unknown12B8;
		if (camera == NULL) camera = StarbaseView->Unknown6C.Peek();
	} else {
		camera = (RenderObjClass *)Unknown12B8;
		if (camera == NULL) camera = MainView->Unknown_7C();
	}
	// the listener in a block (as mclient 0x7ECDC0): an early return on a NULL camera keeps VC6 from interleaving tm's copy
	if (camera != NULL) {
		Matrix3D tm = camera->Get_Transform();	// NAME 2 builder
		if (camera->Class_ID() == RenderObjClass::CLASSID_CAMERA) {
			tm.Rotate_X(-1.5707964f);
			tm.Rotate_Z(1.5707964f);
		}
		SoundLibrary::Set_Listener_Transform(tm);
		Unknown_74BFB0();
		if (SectorSound) {
			float z = tm[2][3];	// NAME 2 builder
			SectorSound->Update(CurrentTime, z);
		}
		SoundLibrary::On_Frame_Update();
	}
}






















































































































#include "dx8renderer.h"




















































#include "postate.h"






























































































































































































































































































































































































































































































































































// 0x744B60 (cpacket.cpp: REMOVE 7, GROUP 30): the current view is the +0x135C one
bool SpaceClientClass::Is_In_Space()
{
	if (CurrentView != NULL && CurrentView == StarbaseView) return(true); return(false);
}

// 0x744B90
void SpaceClientClass::Add_Object(ClientObjectClass *object)	// NAME 2 builder [object 2]: ClientClass's slot
{
	ClientClass::Add_Object(object);
	MainView->Add_Object(object);
}

// 0x744BD0
ClientObjectClass *SpaceClientClass::Remove_Object(unsigned id)	// NAME 2 builder [id 2]: ClientClass's slot
{
	ClientObjectClass *object = ClientClass::Remove_Object(id);	// NAME 2 builder
	if (object) {
		MainView->Remove_Object(object);
	}
	return(object);
}



static inline bool Unknown_Chase_Flag(ChaseCameraModuleClass *chase) { return(chase->Unknown34); }	// device (D302): inline-helper, holds 0x744C10	// (inlined: 0x744C10 reads the flag with the chase module kept in ecx, the main view moved from edx)  // NAME 1 neutral [chase 2]: (D10)

// 0x744C10
void SpaceClientClass::Unknown_744C10()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	if (!Bridge) return;
	SimpleSceneClass *scene = NULL;	// NAME 2 builder
	FAIL_IF(!CameraManager) return;
	FAIL_IF(!CameraManager->Get_Player_Chase_Camera_Module()) return;
	if (CurrentView == MainView && CurrentCameraMode == 0 && Unknown28 && Unknown_Chase_Flag(CameraManager->Get_Player_Chase_Camera_Module())) {
		scene = MainView->Unknown_78();
	}
	Bridge->Set_Scene(Create_Peek((RefCountClass *)scene));
}

// 0x744D80 (out of line for 0x6B58A0, auto-inlined into 0x7436A0's camera keys; Init has the block written out). Unknown12B0 (one DurationClass) set through its Time: the conversion (the constructor and the template's user operator=) makes this too heavy to inline four times into 0x7436A0 as the client does; Init and ctrngadg assign through it (their high half from xor reg, reg, as the client's). The mode through SpaceClientOptionsClass::Get_Current_Camera_Mode(): 0x7436A0's case-3 copy reads it through this+0x1150
void SpaceClientClass::Select_Self() {
	Unknown12B0.Time = CurrentTime;
	CameraModeStruct &mode = Get_Current_Camera_Mode();	// NAME 2 builder
	CameraManager->Set_Heading(mode.Heading);
	CameraManager->Set_Distance(mode.Distance);
	CameraManager->Set_Tilt(mode.Tilt);
	CameraManager->Set_Elevation_Offset(mode.ElevationOffset);
	CameraManager->Unknown_79B4B0(CurrentCameraMode == 0);
	{ float fov = mode.FOV; CameraManager->FOV = fov; }	// the client copies it through the FPU (fld / fstp), as in Init  // NAME 2 builder
	Unknown_744C10(); }
// 0x744E50: the camera manager's callback (Init registers it, Shutdown removes it)
void SpaceClientClass::Unknown_744E50(CameraModuleSignal *signal, CameraModuleClass *camera)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	Unknown_744C10();
}




// 0x744E70
void SpaceClientClass::Unknown_744E70(bool arg)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	if (!Is_In_Space() && !arg) {
		ClientObjectClass *target = MainView->Get_Target_Object();	// NAME 2 builder









		FAIL_IF(!target) return;
		if (target->Type == OBJECT_TYPE_PC) {
			if (ChatPanel && ChatPanel->ChatInt) {
				ChatPanel->ChatInt->Unknown_AC(true);
			} return; } int id = target->Get_Game_ID();	// NAME 2 builder
		int avatar = AvatarID;	// NAME 2 builder
		Send_Packet(&ActionPacketClass(avatar, 2, id, 0));
		return; } if (ChatPanel && ChatPanel->ChatInt) {
		ChatPanel->ChatInt->Unknown_AC(false); }
}






ClientObjectClass *SpaceClientClass::Get_Target() { return(MainView->Get_Target_Object()); }	// 0x744FE0 (called only from other files)

// 0x745000
void SpaceClientClass::Unknown_745000(int base_asset)	// NAME 1 neutral [base_asset 2]: a placeholder kept (sclient.h's; moved to the client's order only)
{
	Unknown126C = base_asset;
	MainView->Unknown_513540(base_asset);
	EnvironmentMapManager->Unknown_760770(base_asset, Unknown1320);
}

// 0x745050
void SpaceClientClass::Unknown_745050()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	EnvironmentMapManager->Unknown_760770(Unknown126C, Unknown1320);
}

// 0x745080 (no caller in the client: dead code kept): settings.ini's 'Lights' 'GlobalZ' from SpaceClientOptionsClass +0x1C, then
// the main view's and +0x1358's interface objects (0x6B4900), saved
void SpaceClientClass::Unknown_745080()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	INIClass ini;	// NAME 2 builder
	ini.Load("settings.ini");
	ini.Put_Float("Lights", "GlobalZ", GlobalZ);
	MainView->Unknown_6B4900(ini);
	Unknown1358->Unknown_6B4900(ini);
	ini.Save("settings.ini");
}

// 0x745160
void SpaceClientClass::Unknown_745160()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	IsInitializing = false;
	FAIL_IF(!MainView) return;
	CockpitInterface *cockpit = MainView->Cpit;	// NAME 2 builder
	FAIL_IF(!cockpit) return;
	cockpit->Unknown_584A60();
}
































// 0x7451D0
void SpaceClientClass::Unknown_7451D0()
{
	TPoint3D<float> white(1.0f, 1.0f, 1.0f);
	INIClass ini;
	ini.Load("colors.ini");
	char section[256];
	TPoint3D<float> color;
	int i = 0; while (true) {
		_snprintf(section, 255, "Color%02d", i);
		if (!ini.Find_Section(section)) break;
		if (i >= Unknown1340.Length()) {
			((VectorClass<Vector3> &)Unknown1340).Resize(i + 10);
		}
		color = ini.Get_Point(section, "RGB", white);
		Unknown1340[i].Set(color.X, color.Y, color.Z);
		i++; }
}







































// 0x745350
void SpaceClientClass::Unknown_745350()
{
	INIClass ini;
	char filename[256];
	_snprintf(filename, 255, "cam%d.ini", Ticket.Character_ID);
	ini.Load(filename);
	if (!ini.Is_Loaded()) {
		ini.Load("spacecam.ini");
		ini.Save(filename);
	}
	char section[256];
	int i = 0; while (true) {
		sprintf(section, "Mode%02d", i);
		if (!ini.Find_Section(section)) break;
		Add_Camera_Mode(ini, section);
		i++; }
}




// 0x745490
bool SpaceClientClass::Unknown_745490()
{
	INIClass ini;
	char section[256];
	char filename[256];
	_snprintf(filename, 255, "cam%d.ini", Ticket.Character_ID);
	ini.Load(filename);
	int index = CurrentCameraMode;
	sprintf(section, "Mode%02d", index);
	if (!ini.Find_Section(section)) {
		return(false);
	}
	CameraModeStruct *mode = &CameraModes[CurrentCameraMode];
	ini.Put_Float(section, "Heading", RAD_TO_DEG(mode->Heading));
	ini.Put_Float(section, "Distance", mode->Distance);
	ini.Put_Float(section, "Tilt", RAD_TO_DEG(mode->Tilt));
	ini.Put_Float(section, "FOV", RAD_TO_DEG(mode->FOV));
	ini.Put_Float(section, "ElevationOffset", RAD_TO_DEG(mode->ElevationOffset));
	return(ini.Save(filename) > 0);
}

// 0x7456B0
void SpaceClientClass::Unknown_7456B0()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	MainView->Set_Debris_Mode(DebrisMode);
	MainView->Set_Debris_Density(1.0f);
	MainView->Unknown_513600(0);
	MainView->Set_Render_Stars(true);
	MainView->Unknown_64()->Set_Fog_Enable(false);
}

// 0x745730
unsigned SpaceClientClass::Set_Avatar_ID(unsigned id)	// NAME 2 builder [id 2]: ClientClass's slot
{
	return(ClientClass::Set_Avatar_ID(id));
}

// NOT EXACT: inline budget (masked residue 42, was 132): the third list through the Unknown_Delete_Records layer and the hash_map loop's postfix it++ (prefix ++ 0x757680 out of line) give the client's calls (hashtable::clear 0x757700 out of line as the client's, no dead read needed); left: the objects' Next_Valid, inline in the client, is called here (the effects' 0x7559E0 is called on both sides); attempts.py show 0x745750
// 0x745750 (SERVER_HANDOFF 58: the sector's objects, effects and third-list records go, then the +0x1394 values)
// 0x745750's third list (the client calls its Remove 0x7572E0 and GenericList::First_Valid 0x71BCC0 out of line there, as in Process_AI 0x744260: a layer)
template<class T, class U, int N> inline void Unknown_Delete_Records(HashListClass<T, U, N> &list)	// NAME 1 neutral [list 2]: (D10)
{
	HashNodeClass<T, U> *node = list.First_Valid();	// NAME 2 builder
	while (node && node->Next()) {
		HashNodeClass<T, U> *next = node->Next();	// NAME 2 builder
		T record = node->Get_Record();	// NAME 2 builder
		list.Remove(node);
		delete record;
		node = next;
	}
}

void SpaceClientClass::Unknown_745750()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	TheDX8MeshRenderer.Invalidate();
	HashNodeClass<ClientObjectClass *> *node = ObjectList.First_Valid();	// NAME 2 builder
	CameraManager->Unknown_79B2B0(true);
	while (node && node->Next()) {
		HashNodeClass<ClientObjectClass *> *next = node->Next();	// NAME 2 builder
		ClientObjectClass *object = node->Get_Record();	// NAME 2 builder
		ObjectList.Remove(node);
		delete object;
		node = next;
	}
	HashNodeClass<EffectClass *> *enode = EffectList.First_Valid();	// NAME 2 builder
	while (enode && enode->Next()) {
		HashNodeClass<EffectClass *> *next = enode->Next();	// NAME 2 builder
		EffectClass *effect = enode->Get_Record();	// NAME 2 builder
		EffectList.Remove(enode);
		Unknown_6E6A90(effect);
		enode = next;
	}
	Unknown_Delete_Records(InfluenceList);
	Unknown_755600();
	std::hash_map<unsigned, AvatarClass *>::iterator it;	// NAME 2 builder
	for (it = Unknown1394.begin(); it != Unknown1394.end(); it++) {
		AvatarClass *object = (*it).second;	// NAME 2 builder
		if (object) {
			object->Remove();
			object->Release_Ref();
		}
	}
	Unknown1394.clear();

}

// The player's steering (ui_cpit.cpp 0x5806E0, 0x6B58A0): each hands the avatar's type-4 state (postate.cpp) the client's
// +0x10D4 limits, the avatar's aux data and the clock +0x10BC
// 0x745AA0
void SpaceClientClass::Unknown_745AA0(float *turn, float *tilt, int *move_direction, bool fixed_speed)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	ClientObjectClass *avatar = Get_Avatar();	// NAME 2 builder
	if (avatar && avatar->PositionalState->Get_Type() == PositionalStateClass::AVATAR) {
		AvatarPositionalStateClass *state = (AvatarPositionalStateClass *)avatar->PositionalState; state->Unknown_717430(&ZBand, avatar->AuxData, CurrentTime, turn, tilt, move_direction, fixed_speed);	// NAME 2 builder [state]
	}
}

// 0x745B20
void SpaceClientClass::Unknown_745B20(bool level, bool auto_level)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	ClientObjectClass *avatar = Get_Avatar();	// NAME 2 builder
	if (avatar && avatar->PositionalState->Get_Type() == PositionalStateClass::AVATAR) {
		AvatarPositionalStateClass *state = (AvatarPositionalStateClass *)avatar->PositionalState; state->Unknown_7179A0(&ZBand, avatar->AuxData, CurrentTime, level, auto_level);	// NAME 2 builder [state]
	}
}

// 0x745B90
void SpaceClientClass::Unknown_745B90(float turn)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	if (fabs(turn) < 0.0001f) {
		Unknown_745B20(true, false);
	} else {
		Unknown_745AA0(&turn, NULL, NULL, false);
	}
}

// 0x745C70
void SpaceClientClass::Unknown_745C70(float tilt)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	if (fabs(tilt) < 0.0001f) {
		Unknown_745B20(false, true);
	} else {
		Unknown_745AA0(NULL, &tilt, NULL, false);
	}
}

// 0x745D50
void SpaceClientClass::Unknown_745D50(float turn, float tilt)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	ClientObjectClass *avatar = Get_Avatar();	// NAME 2 builder
	if (avatar && avatar->PositionalState->Get_Type() == PositionalStateClass::AVATAR) {
		((AvatarPositionalStateClass *)avatar->PositionalState)->Unknown_717430(&ZBand, avatar->AuxData, CurrentTime, &turn, &tilt, NULL, false);
	}
}

// 0x745DD0
void SpaceClientClass::Unknown_745DD0()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	ClientObjectClass *avatar = Get_Avatar();	// NAME 2 builder
	if (avatar && avatar->PositionalState->Get_Type() == PositionalStateClass::AVATAR) {
		((AvatarPositionalStateClass *)avatar->PositionalState)->Unknown_7179A0(&ZBand, avatar->AuxData, CurrentTime, true, true);
	}
}

// 0x745E40
void SpaceClientClass::Unknown_745E40(int move_direction, bool fixed_speed)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	Unknown_745AA0(NULL, NULL, &move_direction, fixed_speed);
}





// 0x745EC0
void SpaceClientClass::Unknown_745EC0(FileClass *file, int indent)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	file->Printf_Indented(indent, "Client %x\n", this);
	file->Printf_Indented(indent, "--------------------\n");
	if (MainView) {
		MainView->Unknown_513F60(file, indent + 2);
	}
}





















// 0x745F30
void SpaceClientClass::Unknown_745F30(int type)
{
	int old_mode = ViewMode; for (int i = 0; i < 0; i++) {}
	ViewMode = type;
	switch (type) {
		case 0:
		case 1:
		case 5:
			Unknown_742530(MainView);
			break;

		case 2:
			Unknown_742530(Unknown1358);
			break;

		case 4:
			Unknown_742530(StarbaseView);
			break;

		case 3:
			Unknown_742530(Movie3DView);
			break;

		case 6:
			Unknown_742530(ScriptedMovieView);
			break;
	}
	MainView->On_View_Mode_Changed(old_mode, type);
	Unknown1374 = 3;
}


// The chat commands' tables (0xB98088, 0xB980F8, 0xB98138) and the client that shows the names under the mouse
// (0xBE5F20, '/art name')
static const char *ChatCommandHelp[] = {	// NAME 2: 0x745FF0's '/chat' help lines
	"/chat", "/chat tell PERSON TEXT...", "/chat all TEXT", "/chat ignore PERSON", "/chat unignore PERSON", "/chat friend PERSON", "/chat unfriend PERSON",
	"/chat list channels", "/chat list all_channels", "/chat list ignores", "/chat list friends", "/chat channel CHANNEL create ", "/chat channel CHANNEL remove ",
	"/chat channel CHANNEL enter [PASSWORD]", "/chat channel CHANNEL exit ", "/chat channel CHANNEL say TEXT", "/chat channel CHANNEL invite PERSON",
	"/chat channel CHANNEL uninvite PERSON", "/chat channel CHANNEL ban\tPERSON", "/chat channel CHANNEL unban PERSON", "/chat channel CHANNEL gag PERSON",
	"/chat channel CHANNEL ungag PERSON", "/chat channel CHANNEL owner PERSON", "/chat channel CHANNEL unowner PERSON", "/chat channel CHANNEL access TYPE",
	"/chat channel CHANNEL password PASSWORD", "/chat channel CHANNEL members", NULL };
struct LogoffCommandStruct { const char *Name; bool Quit; };	// NAME 2: what 0x74ABC0 does with an entry
static LogoffCommandStruct LogoffCommands[] = { { "/logoff", false }, { "/log", false }, { "/quit", true }, { "", false } };	// NAME 2: what 0x74ABC0 sends for them
static const char *CampCommands[] = { "/camp", NULL };	// NAME 2: the command 0x74ABC0 refuses


// 0x745FF0 (0x74ABC0: '/chat ...'): the chat panel's own commands first, else one CLIENT_CHAT_REQUEST 163 (the
// request type, the person, the channel and the text), or the help lines
bool SpaceClientClass::Unknown_745FF0(const char *text)
{
	if (ChatPanel && ChatPanel->Unknown_5638E0(text)) {
		return(true);
	}
	bool ok = false;
	char *copy = nstrdup(text);
	char *token = strtok(copy, " ");
	if (strcmp(token, ChatCommandHelp[0]) == 0) {
		char *person = NULL;
		char *channel = NULL;
		char *message = NULL;
		int type;
		bool help = false;
		token = strtok(NULL, " ");
		if (token != NULL) {
			if (strcmp(token, "channel") == 0) {
				channel = strtok(NULL, " ");
				if (channel != NULL && (token = strtok(NULL, " ")) != NULL) {
					if (strcmp(token, "create") == 0) {
						type = 4;
						ok = true;
					} else if (strcmp(token, "remove") == 0) {
						type = 5;
						ok = true;
					} else if (strcmp(token, "enter") == 0) {
						type = 6;
						message = strtok(NULL, " ");
						ok = true;
					} else if (strcmp(token, "exit") == 0) {
						type = 7;
						ok = true;
					} else if (strcmp(token, "say") == 0) {
						type = 0;
						message = strtok(NULL, "");
						ok = message != NULL;
					} else if (strcmp(token, "ban") == 0) {
						type = 14;
						person = strtok(NULL, " ");
						ok = person != NULL;
					} else if (strcmp(token, "unban") == 0) {
						type = 15;
						person = strtok(NULL, " ");
						ok = person != NULL;
					} else if (strcmp(token, "gag") == 0) {
						type = 16;
						person = strtok(NULL, " ");
						ok = person != NULL;
					} else if (strcmp(token, "ungag") == 0) {
						type = 17;
						person = strtok(NULL, " ");
						ok = person != NULL;
					} else if (strcmp(token, "invite") == 0) {
						type = 12;
						person = strtok(NULL, " ");
						ok = person != NULL;
					} else if (strcmp(token, "uninvite") == 0) {
						type = 13;
						person = strtok(NULL, " ");
						ok = person != NULL;
					} else if (strcmp(token, "kick") == 0) {
						type = 20;
						person = strtok(NULL, " ");
						ok = person != NULL;
					} else if (strcmp(token, "members") == 0) {
						type = 27;
						ok = true;
					} else if (strcmp(token, "access") == 0) {
						type = 21;
						message = strtok(NULL, " ");
						ok = message != NULL;
					} else if (strcmp(token, "owner") == 0) {
						type = 18;
						person = strtok(NULL, " ");
						ok = person != NULL;
					} else if (strcmp(token, "unowner") == 0) {
						type = 19;
						person = strtok(NULL, " ");
						ok = person != NULL;
					} else if (strcmp(token, "password") == 0) {
						type = 22;
						message = strtok(NULL, " ");
						ok = message != NULL;
					}
				}
			} else if (strcmp(token, "tell") == 0) {
				type = 1;
				person = strtok(NULL, " ");
				message = strtok(NULL, "");
				if (person == NULL || message == NULL) {
					ok = false;
				} else {
					ok = true;
				}
			} else if (strcmp(token, "all") == 0) {
				type = 3;
				message = strtok(NULL, "");
				ok = message != NULL;
			} else if (strcmp(token, "ignore") == 0) {
				type = 10;
				person = strtok(NULL, "");
				ok = person != NULL;
			} else if (strcmp(token, "unignore") == 0) {
				type = 11;
				person = strtok(NULL, "");
				ok = person != NULL;
			} else if (strcmp(token, "friend") == 0) {
				type = 8;
				person = strtok(NULL, "");
				ok = person != NULL;
			} else if (strcmp(token, "unfriend") == 0) {
				type = 9;
				person = strtok(NULL, "");
				ok = person != NULL;
			} else if (strcmp(token, "gmgag") == 0) {
				type = 31;
				person = strtok(NULL, "");
				ok = person != NULL;
			} else if (strcmp(token, "gmungag") == 0) {
				type = 32;
				person = strtok(NULL, "");
				ok = person != NULL;
			} else if (strcmp(token, "list") == 0) {
				token = strtok(NULL, " ");
				if (token != NULL) {
					if (strcmp(token, "ignores") == 0) {
						type = 23;
						ok = true;
					} else if (strcmp(token, "friends") == 0) {
						type = 24;
						ok = true;
					} else if (strcmp(token, "channels") == 0) {
						type = 25;
						ok = true;
					} else if (strcmp(token, "all_channels") == 0) {
						type = 26;
						ok = true;
					}
				}
			} else if (strcmp(token, "help") == 0) {
				help = true;
			} else {
				help = false;
			}
			if (ok) {
				int id = PlayerID; ClientChatRequestPacketClass packet(type, id);
				if (person != NULL) {
					packet.Unknown14 = std::string(person);
				}
				if (channel != NULL) {
					packet.Unknown24 = std::string(channel);
				}
				if (message != NULL) {
					packet.Unknown34 = std::string(message);
				}
				Connection->Send_Packet(&packet);
			} else if (help) {
				for (int i = 1; i < sizeof(ChatCommandHelp) / sizeof(ChatCommandHelp[0]) - 1; i++) {
					Unknown_74D990(CHAT_TYPE_DEBUG, (char *)ChatCommandHelp[i], 0);
				}
				ok = true;
			}
		}
	}
	delete [] copy;
	return(ok);
}









// 0x7472A0 (no caller: dead code kept): '/latency get send|recv' and '/latency set send|recv|waggle = N' on the
// connection's option slot +0x30 (0, 1 read; 2, 3 set), the waggle into the state blend time 0xBE71D4
bool SpaceClientClass::Unknown_7472A0(const char *text)
{
	G_ASSERT(Connection);
	if (Connection) {
		unsigned value;
		if (strcmp(text, "/latency get send") == 0) {
			if (!Connection->Unknown_30(0, (int *)&value)) return(false);
			char buffer[256];
			sprintf(buffer, "Send latency = %u", value);
			Unknown_74D990(CHAT_TYPE_DEBUG, buffer, 0);
			return(true);
		}
		if (strcmp(text, "/latency get recv") == 0) {
			if (!Connection->Unknown_30(1, (int *)&value)) return(false);
			char buffer[256];
			sprintf(buffer, "Receive latency = %u", value);
			Unknown_74D990(CHAT_TYPE_DEBUG, buffer, 0);
			return(true);
		}
		if (sscanf(text, "/latency set send = %u", &value) == 1) {
			if (Connection->Unknown_30(2, (int *)&value)) {
				Unknown_74D990(CHAT_TYPE_DEBUG, "ok", 0);
				return(true);
			}
			return(false);
		}
		if (sscanf(text, "/latency set recv = %u", &value) == 1) {
			if (Connection->Unknown_30(3, (int *)&value)) {
				Unknown_74D990(CHAT_TYPE_DEBUG, "ok", 0);
				return(true);
			}
			return(false);
		}
		if (sscanf(text, "/latency set waggle = %u", &value) == 1) {
			State_Blend_Time = value;
			Unknown_74D990(CHAT_TYPE_DEBUG, "ok", 0);
			return(true);
		}
	}
	return(false);
}






















// 0x747510 (0x74ABC0: '/group ...'): one ACTION each (10 invite, 11 accept, 12 refuse, 15 kick, 13 disband,
// 14 remove), the invite and the kick on the main view's target
bool SpaceClientClass::Unknown_747510(const char *text)
{
	G_ASSERT(Connection);
	if (Connection) {
		if (strcmp(text, "/group invite") == 0) {
			ClientObjectClass *target = MainView->Get_Target_Object();
			if (target) {
				Connection->Send_Packet(&ActionPacketClass(AvatarID, 10, target->Get_Game_ID(), 0));
				return(true);
			}
			Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Cannot invite - no target.", 0);
			return(true);
		}
		if (strcmp(text, "/group accept") == 0) {
			Connection->Send_Packet(&ActionPacketClass(AvatarID, 11, AvatarID, 0));
			return(true);
		}
		if (strcmp(text, "/group refuse") == 0) {
			Connection->Send_Packet(&ActionPacketClass(AvatarID, 12, AvatarID, 0));
			return(true);
		}
		if (strcmp(text, "/group kick") == 0) {
			ClientObjectClass *target = MainView->Get_Target_Object();
			if (target) {
				Connection->Send_Packet(&ActionPacketClass(AvatarID, 15, target->Get_Game_ID(), 0));
				return(true);
			}
			Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Target required.", 0);
			return(true);
		}
		if (strcmp(text, "/group disband") == 0) {
			Connection->Send_Packet(&ActionPacketClass(AvatarID, 13, AvatarID, 0));
			return(true);
		}
		if (strcmp(text, "/group remove") == 0) {
			Connection->Send_Packet(&ActionPacketClass(AvatarID, 14, AvatarID, 0));
			return(true);
		}
		if (strcmp(text, "/group help") == 0) {
			Unknown_74D990(CHAT_TYPE_TIP, "Usage: /group [invite | accept | refuse | disband | kick | help]", 0);
			Unknown_74D990(CHAT_TYPE_TIP, "For commands that need an object to act on, the target is used.", 0);
			return(true);
		}
	}
	return(false);
}



// 0x747990 (0x74ABC0 inlines it: no call left): a logoff command at the line's start, the rest of the line the
// reason, and whether it quits
bool Unknown_747990(const char *text, std::string &reason, bool *quit)	// NAME 1 [Unknown_747990, reason, quit]: neutral (D10); what 0x74ABC0 does with them
{
	int len;
	for (const LogoffCommandStruct *command = LogoffCommands; (len = strlen(command->Name)) != 0; command++) {
		if (strnicmp(command->Name, text, len) == 0) {
			const char *p = text + len;
			while (*p == ' ') {
				p++;
			}
			reason = p;
			*quit = command->Quit;
			return(true);
		}
	}
	return(false);
}

// 0x747AF0 (0x74ABC0 inlines it: no call left): LOGOFF_REQUEST sent with Unknown138C = 1, then 0x743290's answer
// when the command quits
bool SpaceClientClass::Unknown_747AF0(const std::string &reason, bool quit)
{
	int id = PlayerID;
	Unknown138C = 1;
	LogoffRequestPacketClass packet(id); Send_Packet(&packet);
	if (quit) {
		Unknown_743290();
	}
	return(true);
}











// 0x747C70 (0x74ABC0): the emote commands, one TRIGGER_EMOTE each
bool SpaceClientClass::Unknown_747C70(const char *text)
{
	if (strncmp(text, "/wave", strlen("/wave")) == 0) {
		Connection->Send_Packet(&TriggerEmotePacketClass(Get_Avatar_ID(), 0));
		return(true);
	}
	if (strncmp(text, "/loop", strlen("/loop")) == 0) {
		Connection->Send_Packet(&TriggerEmotePacketClass(Get_Avatar_ID(), 1));
		return(true);
	}
	if (strncmp(text, "/dive", strlen("/dive")) == 0) {
		Connection->Send_Packet(&TriggerEmotePacketClass(Get_Avatar_ID(), 2));
		return(true);
	}
	if (strncmp(text, "/roll", strlen("/roll")) == 0 || strncmp(text, "/rightroll", strlen("/rightroll")) == 0) {
		Connection->Send_Packet(&TriggerEmotePacketClass(Get_Avatar_ID(), 3));
		return(true);
	}
	if (strncmp(text, "/leftroll", strlen("/leftroll")) == 0) {
		Connection->Send_Packet(&TriggerEmotePacketClass(Get_Avatar_ID(), 4));
		return(true);
	}
	if (strncmp(text, "/spin", strlen("/spin")) == 0 || strncmp(text, "/rightspin", strlen("/rightspin")) == 0) {
		Connection->Send_Packet(&TriggerEmotePacketClass(Get_Avatar_ID(), 5));
		return(true);
	}
	if (strncmp(text, "/leftspin", strlen("/leftspin")) == 0) {
		Connection->Send_Packet(&TriggerEmotePacketClass(Get_Avatar_ID(), 6));
		return(true);
	}
	return(false);
}






#include "..\shared\unknown_4a1590.h"			// Safe_Strncpy (0x4A1590): the chat commands' copies (0x747FA0, 0x749020)

// 0x747FA0 (0x74ABC0): '/resetcolor', '/setcolor <type> <red> <green> <blue>', '/seecolor <type>' over the chat
// line colours (+0x13CC)
bool SpaceClientClass::Unknown_747FA0(const char *text)
{
	char buffer[256];

	if (strncmp(text, "/resetcolor", 11) == 0) {
		Unknown13CC.Unknown_765BE0();
		Unknown13CC.Unknown_765540();
		Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "All text colors have been reset to default values.", 0);
		return(true);
	}
	if (strncmp(text, "/setcolor", 9) == 0) {
		Safe_Strncpy(buffer, 256, text);
		strtok(buffer, " \t");
		char *type = strtok(NULL, " \t");
		char *red_text = strtok(NULL, " \t");
		char *green_text = strtok(NULL, " \t");
		char *blue_text = strtok(NULL, " \t");
		if (type != NULL && red_text != NULL && green_text != NULL && blue_text != NULL) {
			float red = atof(red_text);	// floats, not Vector3: the client copies the three into a new temporary for each Set_Color (0x747FA0)  // NAME 2 builder
			float green = atof(green_text);
			float blue = atof(blue_text);
			if (stricmp(type, "context") == 0) {
				Unknown13CC.Set_Color(0, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_CONTEXT, "This is the new (In Context) color.", 1);
			} else if (stricmp(type, "ooc") == 0) {
				Unknown13CC.Set_Color(1, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_OOC, "This is the new (Out of Context) color.", 1);
			} else if (stricmp(type, "broadcast") == 0) {
				Unknown13CC.Set_Color(2, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_BROADCAST, "This is the new Broadcast message color.", 1);
			} else if (stricmp(type, "tell") == 0 || stricmp(type, "reply") == 0) {
				Unknown13CC.Set_Color(3, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_TELL, "This is the new tell & reply color.", 1);
			} else if (stricmp(type, "group") == 0) {
				Unknown13CC.Set_Color(4, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_GROUP, "This is the new group messaging color.", 1);
			} else if (stricmp(type, "npc") == 0) {
				Unknown13CC.Set_Color(5, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_NPC, "This is the new (NPC) color.", 1);
			} else if (stricmp(type, "tip") == 0) {
				Unknown13CC.Set_Color(6, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_TIP, "This is the new (Tip) color.", 1);
			} else if (stricmp(type, "local") == 0) {
				Unknown13CC.Set_Color(7, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_LOCAL, "This is the new local messaging color.", 1);
			} else if (stricmp(type, "guild") == 0) {
				Unknown13CC.Set_Color(8, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_GUILD, "This is the new guild messaging color.", 1);
			} else if (stricmp(type, "general") == 0) {
				Unknown13CC.Set_Color(9, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_GENERAL_CHANNEL, "This is the new general channel messaging color.", 1);
			} else if (stricmp(type, "ooc_channel") == 0) {
				Unknown13CC.Set_Color(10, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_OOC_CHANNEL, "This is the new ooc channel messaging color.", 1);
			} else if (stricmp(type, "new_player") == 0) {
				Unknown13CC.Set_Color(11, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_NEWBIE_CHANNEL, "This is the new player channel messaging color.", 1);
			} else if (stricmp(type, "market") == 0) {
				Unknown13CC.Set_Color(12, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_MARKET_CHANNEL, "This is the new market channel messaging color.", 1);
			} else if (stricmp(type, "private") == 0) {
				Unknown13CC.Set_Color(13, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_PRIVATE_CHANNEL, "This is the new private channel messaging color.", 1);
			} else if (stricmp(type, "race") == 0) {
				Unknown13CC.Set_Color(14, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_RACE_CHANNEL, "This is the new race channel messaging color.", 1);
			} else if (stricmp(type, "class") == 0) {
				Unknown13CC.Set_Color(15, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_CLASS_CHANNEL, "This is the new class channel messaging color.", 1);
			} else if (stricmp(type, "echo") == 0) {
				Unknown13CC.Set_Color(16, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_ECHO, "This is the new (Echo) color.", 1);
			} else if (stricmp(type, "error_context") == 0) {
				Unknown13CC.Set_Color(17, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "This is the new (In Context Error) color.", 1);
			} else if (stricmp(type, "error_ooc") == 0) {
				Unknown13CC.Set_Color(18, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_ERROR_OOC, "This is the new (Out of Context Error) color.", 1);
			} else if (stricmp(type, "error_system") == 0) {
				Unknown13CC.Set_Color(19, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "This is the new (System Error) color.", 1);
			} else if (stricmp(type, "combat") == 0) {
				Unknown13CC.Set_Color(20, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_COMBAT, "This is the new combat messaging color.", 1);
			} else if (stricmp(type, "warning") == 0) {
				Unknown13CC.Set_Color(21, Vector3(red, green, blue));
				Unknown_74D990(CHAT_TYPE_WARNING, "This is the new warning color.", 1);
			} else {
				Unknown_74D990(CHAT_TYPE_TIP, "Invalid type specified. No text colors have changed.", 1);
				Unknown_74D990(CHAT_TYPE_TIP, "Usage: /setcolor <type> <red> <green> <blue>", 0);
				Unknown_74D990(CHAT_TYPE_TIP, "type = context, ooc, broadcast, tell, group, npc, tip, local, guild, general, ooc_channel, new_player, market, private, race, class, echo, error_context, error_ooc, error_system, combat, warning.", 0);
				Unknown_74D990(CHAT_TYPE_TIP, "red, green & blue = numbers between 0.0 and 1.0.", 0);
			}
			Unknown13CC.Unknown_765540();
			return(true);
		}
		Unknown_74D990(CHAT_TYPE_TIP, "Usage: /setcolor <type> <red> <green> <blue>", 0);
		Unknown_74D990(CHAT_TYPE_TIP, "type = context, ooc, broadcast, tell, group, npc, tip, local, guild, general, ooc_channel, new_player, market, private, race, class, echo, error_context, error_ooc, error_system, combat, warning.", 0);
		Unknown_74D990(CHAT_TYPE_TIP, "red, green & blue = numbers between 0.0 to 1.0.", 0);
		return(true);
	}
	if (strncmp(text, "/seecolor", 9) == 0) {
		Safe_Strncpy(buffer, 256, text);
		strtok(buffer, " \t");
		char *type = strtok(NULL, " \t");
		if (type == NULL) {
			Unknown_74D990(CHAT_TYPE_TIP, "Usage: /seecolor <type>", 0);
			Unknown_74D990(CHAT_TYPE_TIP, "type = context, ooc, broadcast, tell, group, npc, tip, local, guild, general, ooc_channel, new_player, market, private, race, class, echo, error_context, error_ooc, error_system, combat, warning.", 0);
			return(true);
		}
		if (stricmp(type, "context") == 0) {
			Unknown_74D990(CHAT_TYPE_CONTEXT, "This is the current (In Context) color.", 1);
		} else if (stricmp(type, "ooc") == 0) {
			Unknown_74D990(CHAT_TYPE_OOC, "This is the current (Out of Context) color.", 1);
		} else if (stricmp(type, "broadcast") == 0) {
			Unknown_74D990(CHAT_TYPE_BROADCAST, "This is the current Broadcast message color.", 1);
		} else if (stricmp(type, "tell") == 0 || stricmp(type, "reply") == 0) {
			Unknown_74D990(CHAT_TYPE_TELL, "This is the current tell & reply color.", 1);
		} else if (stricmp(type, "group") == 0) {
			Unknown_74D990(CHAT_TYPE_GROUP, "This is the current group messaging color.", 1);
		} else if (stricmp(type, "npc") == 0) {
			Unknown_74D990(CHAT_TYPE_NPC, "This is the current (NPC) color.", 1);
		} else if (stricmp(type, "tip") == 0) {
			Unknown_74D990(CHAT_TYPE_TIP, "This is the current (Tip) color.", 1);
		} else if (stricmp(type, "local") == 0) {
			Unknown_74D990(CHAT_TYPE_LOCAL, "This is the current local messaging color.", 1);
		} else if (stricmp(type, "guild") == 0) {
			Unknown_74D990(CHAT_TYPE_GUILD, "This is the current guild messaging color.", 1);
		} else if (stricmp(type, "general") == 0) {
			Unknown_74D990(CHAT_TYPE_GENERAL_CHANNEL, "This is the current general channel messaging color.", 1);
		} else if (stricmp(type, "ooc_channel") == 0) {
			Unknown_74D990(CHAT_TYPE_OOC_CHANNEL, "This is the current ooc channel messaging color.", 1);
		} else if (stricmp(type, "new_player") == 0) {
			Unknown_74D990(CHAT_TYPE_NEWBIE_CHANNEL, "This is the current new player channel messaging color.", 1);
		} else if (stricmp(type, "market") == 0) {
			Unknown_74D990(CHAT_TYPE_MARKET_CHANNEL, "This is the current market channel messaging color.", 1);
		} else if (stricmp(type, "private") == 0) {
			Unknown_74D990(CHAT_TYPE_PRIVATE_CHANNEL, "This is the current private channel messaging color.", 1);
		} else if (stricmp(type, "race") == 0) {
			Unknown_74D990(CHAT_TYPE_RACE_CHANNEL, "This is the current race channelmessaging color.", 1);
		} else if (stricmp(type, "class") == 0) {
			Unknown_74D990(CHAT_TYPE_CLASS_CHANNEL, "This is the current class channel messaging color.", 1);
		} else if (stricmp(type, "echo") == 0) {
			Unknown_74D990(CHAT_TYPE_ECHO, "This is the current (Echo) color.", 1);
		} else if (stricmp(type, "error_context") == 0) {
			Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "This is the current (In Context Error) color.", 1);
		} else if (stricmp(type, "error_ooc") == 0) {
			Unknown_74D990(CHAT_TYPE_ERROR_OOC, "This is the current (Out of Context Error) color.", 1);
		} else if (stricmp(type, "error_system") == 0) {
			Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "This is the current (System Error) color.", 1);
		} else if (stricmp(type, "combat") == 0) {
			Unknown_74D990(CHAT_TYPE_COMBAT, "This is the current combat messaging color.", 1);
		} else if (stricmp(type, "warning") == 0) {
			Unknown_74D990(CHAT_TYPE_WARNING, "This is the current warning color.", 1);
		} else {
			Unknown_74D990(CHAT_TYPE_TIP, "Invalid type specified.", 1);
			Unknown_74D990(CHAT_TYPE_TIP, "Usage: /seecolor <type>", 0);
			Unknown_74D990(CHAT_TYPE_TIP, "type = context, ooc, broadcast, tell, group, npc, tip, local, guild, general, ooc_channel, new_player, market, private, race, class, echo, error_context, error_ooc, error_system, combat, warning.", 0);
		}
		return(true);
	}
	return(false);
}

// 0x749020 (0x74ABC0): '/resethud', '/sethud <type> <value>' over the gutter icons' options
bool SpaceClientClass::Unknown_749020(const char *text)
{
	if (strncmp(text, "/resethud", 9) == 0) {
		Unknown_74D990(CHAT_TYPE_OOC, "Hud option values have been reset.", 0);
		OptionManagerClass::Instance->Find_Float("Gutter_Icon_Min_Distance")->Value = 1000.0f;
		OptionManagerClass::Instance->Find_Float("Gutter_Icon_Max_Distance")->Value = 6000.0f;
		OptionManagerClass::Instance->Find_Float("Gutter_Icon_Min_Scale")->Value = 0.5f;
		return(true);
	}
	if (strncmp(text, "/sethud", 7) == 0) {
		char buffer[256];
		Safe_Strncpy(buffer, 256, text);
		strtok(buffer, " \t");
		char *type = strtok(NULL, " \t");
		char *value_text = strtok(NULL, " \t");
		float close_dist = OptionManagerClass::Instance->Get_Float("Gutter_Icon_Min_Distance");
		float far_dist = OptionManagerClass::Instance->Get_Float("Gutter_Icon_Max_Distance");
		float min_scale = OptionManagerClass::Instance->Get_Float("Gutter_Icon_Min_Scale");
		if (type != NULL) {
			if (value_text == NULL) {
				if (stricmp(type, "closedist") == 0) {
					Print(0x13, "Current HUD closedist value is %d.", (int)close_dist);
					return(true);
				}
				if (stricmp(type, "fardist") == 0) {
					Print(0x13, "Current HUD fardist value is %d.", (int)far_dist);
					return(true);
				}
				if (stricmp(type, "minscale") == 0) {
					Print(0x13, "Current HUD minscale value is %0.2f.", min_scale);
					return(true);
				}
				Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "Invalid type specified.", 1);
			} else {
				float value = atof(value_text);
				if (stricmp(type, "closedist") == 0) {
					if (value >= 100.0f && value <= 20000.0f) {
						if (value >= far_dist) {
							Print(0x13, "closedist must be less than fardist. Current fardist is %d.", (int)far_dist);
							return(true);
						}
						Print(0x13, "HUD closedist value is now set at %d.", (int)value);
						OptionManagerClass::Instance->Find_Float("Gutter_Icon_Min_Distance")->Value = value;
						return(true);
					}
					Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "closedist value out of range.", 1);
				} else if (stricmp(type, "fardist") == 0) {
					if (value >= 100.0f && value <= 20000.0f) {
						if (value <= close_dist) {
							Print(0x13, "fardist must be more than closedist. Current closedist is %d", (int)close_dist);
							return(true);
						}
						Print(0x13, "HUD fardist value is now set at %d.", (int)value);
						OptionManagerClass::Instance->Find_Float("Gutter_Icon_Max_Distance")->Value = value;
						return(true);
					}
					Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "fardist value out of range.", 1);
				} else if (stricmp(type, "minscale") == 0) {
					if (value >= 0.25f && value <= 1.0f) {
						Print(0x13, "HUD minscale value is now set at %0.2f", value);
						OptionManagerClass::Instance->Find_Float("Gutter_Icon_Min_Scale")->Value = value;
						return(true);
					}
					Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "minscale value out of range.", 1);
				} else {
					Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "Invalid type specified.", 1);
				}
			}
		}
		Unknown_74D990(CHAT_TYPE_TIP, "Usage: /sethud <type> <value>", 0);
		Unknown_74D990(CHAT_TYPE_TIP, "type = closedist, fardist, minscale", 0);
		Unknown_74D990(CHAT_TYPE_TIP, "value = between 100 & 20000 for closedist, fardist", 0);
		Unknown_74D990(CHAT_TYPE_TIP, "value = between 0.25 & 1.0 for minscale", 0);
		return(true);
	}
	return(false);
}









































































// The player's avatar object, as 0x74C7B0 for Get_Avatar_ID() through a const_iterator: inlined (0x749590, 0x749A70)
static inline AvatarClass *Unknown_Player_Avatar(SpaceClientClass *client, unsigned id) {	// NAME 2: what it does (the callers pass Get_Avatar_ID())
	std::hash_map<unsigned, AvatarClass *>::const_iterator it = client->Unknown1394.find(id);
	if (it != client->Unknown1394.end() && (*it).second) {
		AvatarClass *object = (*it).second->Ensure_Loaded_Add_Ref();	// NAME 1 neutral
		EnvironmentMapManagerClass *env = client->EnvironmentMapManager; object->Apply_Appearance_Colors(env);	// NAME 1 neutral
		return(object); }
	return(NULL); }





































// NOT EXACT: order-only (explain.py): 296 instructions as the client's; `buffer + skip` and the EH state are scheduled after the vector's members (the client computes buffer + skip first); a rest local before the vector gives the client's order but swaps text / skip between ebp / ebx
// 0x749590 (0x74ABC0): '/tell <player> <message>' ('/t'): the avatar's chat stream and the line to the server
bool SpaceClientClass::Unknown_749590(const char *text)
{
	int skip = 0;
	if (strncmp(text, "/tell", 5) == 0) {
		skip = 6;
	} else if (strncmp(text, "/t", 2) == 0 && (strlen(text) == 2 || text[2] == ' ')) {
		skip = 3;
	}
	if (skip == 0) return(false);
	ChatPanelInterface *chat_panel = ChatPanel.Peek();
	G_ASSERT(chat_panel);
	char buffer[512];
	Safe_Strncpy(buffer, 512, text);
	if ((int)strlen(buffer) <= skip) {
		if (skip == 6) {
			Unknown_74D990(CHAT_TYPE_TIP, "Usage: /tell <player> <message>.", 0);
		} else {
			Unknown_74D990(CHAT_TYPE_TIP, "Usage: /t <player> <message>.", 0);
		}
		return(true);
	}
	std::vector<std::string> words;
	Unknown_740050(buffer + skip, " ", 2, words);
	if (words.size() != 2) {
		if (skip == 6) Unknown_74D990(CHAT_TYPE_TIP, "Usage: /tell <player> <message>.", 0);
		else Unknown_74D990(CHAT_TYPE_TIP, "Usage: /t <player> <message>.", 0);
		return(true);
	}
	std::string name = Unknown_73FEF0(words[0].c_str());
	std::string message = Unknown_73FEF0(words[1].c_str());
	AvatarClass *avatar = Unknown_Player_Avatar(this, Get_Avatar_ID());
	if (avatar) {
		avatar->Say_Text(message.c_str());
		int id = PlayerID; ClientChatRequestPacketClass packet(1, id);
		packet.Unknown14 = name;
		packet.Unknown_878D90(avatar->Get_Chat_Stream());
		packet.Unknown34 = message;
		Send_Packet(&packet);
		Print(0x10, "To %s: %s", name.c_str(), message.c_str());
	}
	chat_panel->Unknown_5658B0(name.c_str());
	return(true);
}







// 0x749A70 (0x74ABC0): '/reply <message>' ('/r'): as '/tell', to the chat panel's last sender (its Unknown1D8)
bool SpaceClientClass::Unknown_749A70(const char *text)
{
	int skip = 0;
	if (strncmp(text, "/reply", 6) == 0) {
		skip = 7;
	} else if (strncmp(text, "/r", 2) == 0 && (strlen(text) == 2 || text[2] == ' ')) {
		skip = 3;
	}
	if (skip == 0) return(false);
	char buffer[512];
	Safe_Strncpy(buffer, 512, text);
	if ((int)strlen(buffer) > skip) {
		if (strcmp(ChatPanel->Unknown1D8.c_str(), "") == 0) {
			Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Unable to reply - nothing to reply to.", 0);
			return(true);
		}
		AvatarClass *avatar = Unknown_Player_Avatar(this, Get_Avatar_ID());
		if (avatar) {
			char *message = buffer + skip;
			avatar->Say_Text(message);
			int id = PlayerID; ClientChatRequestPacketClass packet(1, id);
			packet.Unknown14 = std::string(ChatPanel->Unknown1D8.c_str());
			packet.Unknown_878D90(avatar->Get_Chat_Stream());
			packet.Unknown34 = std::string(message);
			Send_Packet(&packet);
			Print(0x10, "To %s: %s", ChatPanel->Unknown1D8.c_str(), message);
		}
	} else {
		ChatPanel->Unknown_567540(1);
	}
	return(true);
}





// NOT EXACT: shape (explain.py): 822 against 818 instructions, one region: the words-fail return(true) keeps its own ~channel (4 rows) where the client jumps back into the /rad message's (0x74A68C jmp 0x74A5A4); with plain return(true) in both messages VC6 joins it but keeps the shared tail in the join message, not the /rad one (818 rows, order-only). valid / monitoring leave no code (VC6 threads constant flags): they stand for whatever control flow put the join check before the /rad test in the source (the client's literal order: 'Not monitoring that channel.' 0xB99E90 lies between 'Enforcers' 0xB99EB4 and '/rad' 0xB99E88) and the return(false) between the /rad message and the send part (0x74A5BF)
// 0x749ED0 (0x74ABC0): the channel lines '/gen /ooc /mkt /new /jen /ter /pro /exp /tra /war /sen /def /enf <message>'
// (each when its 'Channel_*' option is on) and '/rad' (the chat panel's private channel); the channel goes in the packet's +0x24 string (0x74A789)
bool SpaceClientClass::Unknown_749ED0(const char *text)
{
	OptionManagerClass *options = OptionManagerClass::Instance;
	std::string channel = "";
	bool valid = true;
	bool monitoring = true;
	if (strncmp(text, "/gen", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_General")) channel = "General";
	} else if (strncmp(text, "/ooc", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_OOC")) channel = "OOC";
	} else if (strncmp(text, "/mkt", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_Market")) channel = "Market";
	} else if (strncmp(text, "/new", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_Newbie")) channel = "New Players";
	} else if (strncmp(text, "/jen", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_Jenquai")) channel = "Jenquai";
	} else if (strncmp(text, "/ter", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_Terran")) channel = "Terran";
	} else if (strncmp(text, "/pro", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_Progen")) channel = "Progen";
	} else if (strncmp(text, "/exp", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_Explorers")) channel = "Explorers";
	} else if (strncmp(text, "/tra", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_Traders")) channel = "Tradesmen";
	} else if (strncmp(text, "/war", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_Warriors")) channel = "Warriors";
	} else if (strncmp(text, "/sen", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_Sentinels")) channel = "Sentinels";
	} else if (strncmp(text, "/def", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_Defenders")) channel = "Defenders";
	} else if (strncmp(text, "/enf", 4) == 0) {
		if (text[4] != '\0' && text[4] != ' ') goto invalid;
		if (options->Get_Bool("Channel_Enforcers")) channel = "Enforcers";
	} else {
		valid = false;
	}
	if (valid) {
		if (channel.length() == 0) {
			Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Not monitoring that channel.", 0);
			monitoring = false;
		}
	} else if (strncmp(text, "/rad", 4) == 0 && (text[4] == '\0' || text[4] == ' ')) {
		channel = ChatPanel->Unknown_5682C0();
		if (channel.length() == 0) {
			Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "Not monitoring a private channel.", 0);
			monitoring = false;
		}
		valid = true;
	}
	if (!monitoring) return(true);
	if (!valid) {
invalid:
		return(false);
	}
	char buffer[512];
	Safe_Strncpy(buffer, 512, text);
	std::vector<std::string> words;
	Unknown_740050(buffer, " ", 2, words);
	if (words.size() != 2) {
		Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "No message to send.", 0);
		return(true);
	}
	std::string message = Unknown_73FEF0(words[1].c_str());
	if (message.length() == 0) {
		Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "No message to send.", 0);
		return(true);
	}
	ClientChatRequestPacketClass packet(0, Get_Player_ID());	// NAME 2 builder
	packet.Unknown24 = channel;
	packet.Unknown34 = message;
	Send_Packet(&packet);
	return(true);
}

#include "..\packets\pkmessagestring.h"

#include "..\packets\pkincapacitancerequest.h"

SpaceClientClass *Unknown_BE5F20;	// NAME 1: neutral (D10)

// 0x74ABC0 (slot +0x34: the chat line's '/' commands; true when the line was a command)
bool SpaceClientClass::Handle_Command(const char *text)
{
	if (strncmp(text, "/group", strlen("/group")) == 0) {
		return(Unknown_747510(text));
	}
	if (strncmp(text, ChatCommandHelp[0], strlen(ChatCommandHelp[0])) == 0) {
		return(Unknown_745FF0(text));
	}
	if (Unknown_747C70(text)) {
		return(true);
	}
	std::string reason;	// NAME 2 builder
	bool quit;	// NAME 2 builder
	if (Unknown_747990(text, reason, &quit)) {
		Unknown_747AF0(reason, quit);
		return(true);
	}













	if (strnicmp(text, CampCommands[0], 4) == 0) {
		MessageStringPacketClass message(0x11, "Unable to camp - insufficient marshmallows.");	// NAME 2 builder
		message.Process_Packet(this);
		return(true);
	}
	if (strncmp(text, "/fps", 4) == 0) {
		if (Unknown14EC != 1) {
			Unknown14EC = 1;
			Unknown05 = true;
			Unknown_74D990(CHAT_TYPE_DEBUG, "FPS reporting enabled.", 0);
		} else {
			Unknown14EC = 0;
			Unknown05 = false;
			Unknown_74D990(CHAT_TYPE_DEBUG, "FPS reporting disabled.", 0);
		}
		return(true);
	}
	if (Unknown14EC == 3) {
		if (!WWProfileManager::Is_Profile_Enabled()) {
			WWProfileManager::Enable_Profile(true);
			WWProfileManager::Reset();
		}
	} else if (WWProfileManager::Is_Profile_Enabled()) {
		WWProfileManager::Enable_Profile(false);
	}
	if (stricmp(text, "/resetship") == 0) {
		if (CurrentView && Unknown1378 == 0) {
			UIViewClass *ui_view = CurrentView->Unknown_1C();	// NAME 2 builder
			DialogBoxInterface *dialog;	// NAME 2 builder
			if (ui_view && (dialog = ui_view->Get_Unknown34()) != NULL) {
				Unknown1378 = 1;
				dialog->Unknown_588A70("YES_NO", 0, "This will reset all ship systems, leaving you vulnerable to attack.  Are you sure you want to continue?", 0x140, 0, 0);
			}
		}
		return(true);
	}
	if (stricmp(text, "/beacon") == 0) {
		IncapacitanceDistressBeaconPacket packet(Get_Avatar_ID(), true); Connection->Send_Packet(&packet);	// NAME 2 builder: the packet it sends
		return(true);
	}
	if (stricmp(text, "/beacon off") == 0) {
		IncapacitanceDistressBeaconPacket packet(Get_Avatar_ID(), false); Connection->Send_Packet(&packet);	// NAME 2 builder: the packet it sends
		return(true);
	}
	if (stricmp(text, "/rescue") == 0) {
		IncapacitanceRequestRescuePacket packet(Get_Avatar_ID()); Connection->Send_Packet(&packet);	// NAME 2 builder: the packet it sends
		return(true);
	}
	if (stricmp(text, "/starbase reset") == 0 && Is_In_Space()) {
		StarbaseInterface *starbase = (StarbaseInterface *)StarbaseView->Get_Starbase().Peek();	// NAME 2 builder: what it holds
		starbase->Unknown_640150();
		return(true);
	}
	if (stricmp(text, "/deco") == 0) {
		LandClass *land = MainView->Land;	// NAME 2 builder
		if (land) {
			bool &decorations = ((bool *)land)[0x192];	// LandClass's DecorationsEnabled (protected)  // NAME 2 builder
			decorations = !decorations;
			if (decorations) {
				Unknown_74D990(CHAT_TYPE_DEBUG, "Decoration rendering is on.", 0);
			} else {
				Unknown_74D990(CHAT_TYPE_DEBUG, "Decoration rendering is off.", 0);
			}
		}
		return(true);
	}
	if (stricmp(text, "/self tag on") == 0) {
		OptionBoolClass *option = OptionManagerClass::Instance->Find_Bool("Show_Self_Name");	// NAME 2 builder
		if (option) {
			option->Set_Value(true);
			Unknown_74D990(CHAT_TYPE_DEBUG, "Your own avatar name tag will now be displayed.", 0);
		}
		return(true);
	}
	if (stricmp(text, "/self tag off") == 0) {
		OptionBoolClass *option = OptionManagerClass::Instance->Find_Bool("Show_Self_Name");	// NAME 2 builder
		if (option) {
			option->Set_Value(false);
			Unknown_74D990(CHAT_TYPE_DEBUG, "Your own avatar name tag will now be hidden.", 0);
		}
		return(true);
	}
	if (Unknown_747FA0(text)) return(true);
	if (Unknown_749020(text)) return(true);
	if (Unknown_749590(text)) return(true); if (Unknown_749A70(text)) return(true); if (Unknown_749ED0(text)) return(true);
	if (text[0] == '/' && text[1] == 'g' && text[2] == ' ') {
		Connection->Send_Packet(&ClientChatPacketClass(Get_Avatar_ID(), (char *)text + 3, CLIENT_CHAT_TO_GROUP, NULL));
		return(true);
	}
	if (strnicmp(text, "/gu ", 4) == 0) {
		Connection->Send_Packet(&ClientChatPacketClass(Get_Avatar_ID(), (char *)text + 4, CLIENT_CHAT_TO_GUILD, NULL));
		return(true);
	}
	ClientObjectClass *ship;	// NAME 2 builder
	if (stricmp(text, "/art name") == 0 && (ship = Get_Ship()) != NULL) {
		std::string name;	// NAME 2 builder
		ship->Get_Display_Name(name);
		RadarSystemClass *radar;	// NAME 2 builder
		if (strstr(name.c_str(), "[DEV]") && MainView && (radar = MainView->Radar) != NULL) {
			radar->ShowObjectNames = !radar->ShowObjectNames;
			if (radar->ShowObjectNames) {
				Unknown_BE5F20 = this;
				Unknown_74D990(CHAT_TYPE_DEBUG, "Showing of objects under mouse.", 0);
			} else {
				Unknown_BE5F20 = NULL;
				Unknown_74D990(CHAT_TYPE_DEBUG, "No longer showing name of objects under mouse.", 0);
			}
			return(true);
		}
	}
	if (strcmp(text, "/texture_flush") == 0) {
		WW3D::_Invalidate_Textures();
		Unknown_74D990(CHAT_TYPE_CONTEXT, "TEXTURES FLUSHED", 0);
		return(true);
	}
	return(ClientClass::Handle_Command(text));
}

// 0x74B5E0 (0x639630, 0x63A100)
bool SpaceClientClass::Unknown_74B5E0()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	return(Task->Has_Focus());
}

// 0x74B600 (cpacket.cpp: mode change 76, mode 0)
void SpaceClientClass::Unknown_74B600()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	Unknown1380 = 0;
	if (Unknown137C) {
		MainView->Unknown_514220();
	} else {
		MainView->Unknown_5141A0();
	}
}

// 0x74B640 (cpacket.cpp: mode change 76, mode 1)
void SpaceClientClass::Unknown_74B640()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	Unknown1380 = 1;
	if (Unknown137C) {
		MainView->Unknown_514220();
	} else {
		MainView->Unknown_5141E0();
	}
}

#include "..\packets\pkstarbasetow.h"	// StarbaseRequestPacketClass (0x8A2D70): 0x74B680, 0x74BA30

// 0x74B680 (cpacket.cpp: starbase tow 80 and STARBASE_SET 79's entry, request false): the avatar stopped (0x745E40,
// 0x745B90, 0x745C70 inline), the starbase's sector (0x750A70 inline) and its view made current; request: the
// STARBASE_REQUEST for it (action 0) unless one is up
void SpaceClientClass::Unknown_74B680(bool request, int starbase_id)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	if (request) {
		if (!Unknown1324) {
			int id = PlayerID;	// NAME 2 builder
			Send_Packet(&StarbaseReqPacketClass(id, 0, starbase_id));
		}
	} else if (!StarbaseView) {
		Unknown_745E40(0, false);
		Unknown_745B90(0.0f);
		Unknown_745C70(0.0f);
		Unknown1324 = starbase_id;
		Unknown_750A70(starbase_id);
		StarbaseView = new StarbaseViewClass(Task, Unknown1324);
		StarbaseView->Init();
		StarbaseView->Init_Interface();
		Unknown_745F30(4);
	}
}

// 0x74BA30 (cpacket.cpp: STARBASE_SET 79's exit; sbaseview.cpp's leave button, request true): the starbase view shut
// and deleted, the view mode to mode; request: the loading view up and STARBASE_REQUEST action 1 for the starbase
void SpaceClientClass::Unknown_74BA30(bool request, int starbase_id, int mode)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	if (request) {
		if (Unknown1324) {
			if (LoadingView) {
				LoadingView->Start_Loading();
			}
			int id = PlayerID;	// NAME 2 builder
			Send_Packet(&StarbaseReqPacketClass(id, 1, Unknown1324));
		}
	} else if (StarbaseView && starbase_id == Unknown1324) {
		Unknown_745F30(mode);
		StarbaseView->Shutdown();
		delete StarbaseView;
		StarbaseView = NULL;
		Unknown1324 = 0;
	}
}






















































































































































































































































































































































































































// 0x74BB50
void SpaceClientClass::Unknown_74BB50(int type)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	if (Unknown138C) {
		switch (type) {
			case 1:
				Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "Logging off to desktop.", 0);
				break;

			case 2:
				Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "Logging off to login screen.", 0);
				break;

			case 3:
				Unknown_74D990(CHAT_TYPE_ERROR_SYSTEM, "Logging off to character selection.", 0);
				break;
		}
	}
	if (Connection) {
		;
		Connection->Send_Packet(&LogoffRequestPacketClass(PlayerID));
	}
	Unknown138C = type;
}




// 0x74BC20
void SpaceClientClass::Unknown_74BC20(int arg)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{

	G_ASSERT(!Movie3DView);
	Movie3DView = new Movie3DViewClass(Task, arg);
	Movie3DView->Init();
	Movie3DView->Init_Interface();
	Unknown1370 = ViewMode;
	Unknown_745F30(3);
}

// 0x74BD10
void SpaceClientClass::End_3D_Movie()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{



	G_ASSERT(Movie3DView);
	Unknown_745F30(Unknown1370);
	Movie3DView->Shutdown();
	delete Movie3DView;
	Movie3DView = NULL;
}

// 0x74BD90
void SpaceClientClass::Unknown_74BD90(const char *filename)
{



	G_ASSERT(!ScriptedMovieView);
	ScriptedMovieView = new ScriptedMovieViewClass(Task, filename, new SClientMovieCallbackClass(this));
	Unknown1370 = ViewMode;
	Unknown_745F30(6);
}

// 0x74BF00
void SpaceClientClass::Unknown_74BF00(int mode)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{

	G_ASSERT(ScriptedMovieView);
	Unknown_745F30(mode);
	ScriptedMovieView->Shutdown();
	delete ScriptedMovieView;
	ScriptedMovieView = NULL;
}



// 0x74BF80
ClientObjectClass *SpaceClientClass::Unknown_74BF80()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	if (Unknown1328) {
		return(Find_Object(Unknown1328));
	}
	return(NULL);
}



#include "sbaseview.h"	// UIStarbaseClass, SBaseViewClass (0x74BFB0's Info, '/starbase reset', 0x74D950, the chat-event colour)
#include "sbase_info.h"	// StarbaseInfoClass: the starbase view's Info (0x74BFB0)
// (the set find: auxdata.h's Find_Valid; was this file's Unknown_Find_Valid, the same code, under 0x74BFB0's level layer)
// (the changed find: auxdata.h's Find_Changed; was this file's Unknown_Find_Changed, the same code)
// 0x74BFB0: the music type written out in the body, the three levels through auxdata.h's set find with the literal and Get_Value() (the first find out of line, 0x514B60, as the client's), the avatar's description through the inline Get_Avatar_Description(): the one inline level that puts the table's two const_iterator conversions 0x409D4F out of line, as the client's (the lookup written in the body inlines them, res 67)
// 0x74BFB0 (0x744690, after the listener: every frame): MusicManagerClass::Update's type, level, race and theme race, then the aux data's MusicID
inline AvatarDescriptionClass *SpaceClientClass::Get_Avatar_Description()	// NAME 2 builder: what it returns (provisional)
{
	unsigned id = Get_Avatar_ID(); std::hash_map<unsigned, AvatarClass *>::const_iterator it = Unknown1394.find(id);	// NAME 2 builder [id, it]: the avatar's game id, its table entry
	if (it == Unknown1394.end() || !(*it).second) return(NULL);
	return(&(*it).second->Desc);
}









void SpaceClientClass::Unknown_74BFB0()
{
	int theme_race = 8;
	int type = 0;	// NAME 2 builder: MusicManagerClass::Update's type
	if (ViewMode == 6) { type = -1;
	} else if (CameraManager && CameraManager->Unknown_79B630()) { type = -1;
	} else if (CameraManager && CameraManager->Unknown_79B650()) { type = 4;
	} else if (Is_In_Space()) {
		type = 3; StarbaseViewClass *view = StarbaseView;	// NAME 2 builder: what it holds
		if (view && view->Info) { theme_race = view->Info->Style; if (theme_race > 2) theme_race = 8; }
	} else if (ViewMode == 1 || ViewMode == 5) { type = 2; }
	if (Unknown_74D730()) type = 1;
	AvatarDescriptionClass *desc = Get_Avatar_Description();	// NAME 2 builder: what it holds
	if (!desc) return;
	int race = desc->Race;
	G_ASSERT(AuxData);
	int level = Find_Valid<DeltaTemplate<int> >(AuxData, "RPGInfo.CombatLevel")->Get_Value();	// NAME 2 builder: the three levels summed
	level += Find_Valid<DeltaTemplate<int> >(AuxData, "RPGInfo.TradeLevel")->Get_Value();
	level += Find_Valid<DeltaTemplate<int> >(AuxData, "RPGInfo.ExploreLevel")->Get_Value();
	MusicManager->Update(type, level, race, theme_race);
	const DeltaTemplate<int> *music = Find_Changed<DeltaTemplate<int> >(AuxData, "MusicID");	// NAME 2 builder
	if (music) {
		MusicManager->Play_Music(music->Get_Value());
	}
}



















































// 0x74C370
void SpaceClientClass::Unknown_74C370(RefCountClass *object)
{
	if (Unknown12B8) {
		Unknown12B8->Release_Ref();
	}
	Unknown12B8 = object;
	if (object) {
		object->Add_Ref();
	}
}
// The avatar's description through AvatarClass::Get_Desc() (avatar.h's getter): with it resize 0x759660, the node allocator 0x759030 and the second bucket count go out of line as the client's
// 0x74C3B0 (out of line in 0x7511A0, as the client has it)
void SpaceClientClass::Unknown_74C3B0(int game_id, AvatarDescriptionClass &desc)
{
	if (Unknown1394.find(game_id) != Unknown1394.end()) return;
	AvatarClass *object = new AvatarClass(&desc, false, false, NULL);
	Unknown1394[game_id] = object;
	if (Get_Avatar_ID() == (unsigned)game_id) Bridge->Set_Avatar(object->Get_Desc());
}

// 0x74C530 (cpacket.cpp: REMOVE 7 passes the GameID; ui_starbase): the id's avatar object removed, released and
// taken out of +0x1394
void SpaceClientClass::Unknown_74C530(unsigned id)
{
	std::hash_map<unsigned, AvatarClass *>::iterator it = Unknown1394.find(id);
	if (it != Unknown1394.end() && (*it).second) {
		AvatarClass *object = (*it).second;
		object->Remove();
		object->Release_Ref();
		Unknown1394.erase(id);
	}
}
// 0x74C690
void SpaceClientClass::Unknown_74C690()
{
	std::hash_map<unsigned, AvatarClass *>::iterator it;
	for (it = Unknown1394.begin(); it != Unknown1394.end(); ++it) {
		AvatarClass *object = (*it).second;
		if (object) {
			object->Remove();
			object->Release_Ref();
		}
	}
	Unknown1394.clear();
}
// 0x74C7B0
AvatarClass *SpaceClientClass::Get_Avatar_Object(unsigned id)
{
	std::hash_map<unsigned, AvatarClass *>::iterator it = Unknown1394.find(id);
	if (it != Unknown1394.end() && (*it).second) {
		AvatarClass *object = (*it).second->Ensure_Loaded_Add_Ref();	// NAME 1 neutral
		object->Apply_Appearance_Colors(EnvironmentMapManager);
		return(object);
	}
	return(NULL);
}

// 0x74C840
AvatarClass *SpaceClientClass::Unknown_74C840(unsigned id)
{
	std::hash_map<unsigned, AvatarClass *>::iterator it = Unknown1394.find(id);
	if (it != Unknown1394.end() && (*it).second) {
		AvatarClass *object = (*it).second->Ensure_Loaded();	// NAME 1 neutral
		object->Apply_Appearance_Colors(EnvironmentMapManager);
		return(object);
	}
	return(NULL);
}

// Exact with one dead read after the last return (D130, not the client's): it spends the budget that sends 0x74C840's nested hash_map::find out of line (0x756820, the key in the argument slot) as the client has it
// 0x74C8D0 (0x74C840 for the named object's GameID)
AvatarClass *SpaceClientClass::Unknown_74C8D0(const char *name) {
	ClientObjectClass *object = Find_Object(name);
	if (object) return(Unknown_74C840(object->GameID));
	return(NULL); Unknown1394.size(); }	// device (D302): dead-read, holds 0x74C8D0 (Get_Game_ID() and 0x74C840's maps through Peek_Environment_Map_Manager() do not stand for it)

// 0x74C960
int *SpaceClientClass::Unknown_74C960(unsigned id)
{
	std::hash_map<unsigned, AvatarClass *>::iterator it = Unknown1394.find(id);
	if (it != Unknown1394.end() && (*it).second) {
		return((int *)&(*it).second->Desc);
	}
	return(NULL);
}

// 0x74C9D0
void SpaceClientClass::Set_Current_Talk_Tree(const RefCountPtr<TalkTreeInterface> &tree)
{
	if (!(tree == Unknown1298)) {
		if (tree) {
			Unknown1298 = tree;
		} else {
			Unknown1298 = Unknown129C;
		}
	}
}

// 0x74CA70 (0x69F8F0)
void SpaceClientClass::Unknown_74CA70()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	Unknown1374 = 3;
}












#include "inisup.h"
#include "..\common\lego_identifier.h"
// One record of testeffects.ini (0x64 bytes; 0x74CA90 loads them, the destructor 0x74D550 is the implicit one)
struct TestEffectStruct	// NAME 2: testeffects.ini's record
{
	int Duration; int DescID; float Distance;	// +0x00 the factory's duration, +0x04 its descriptor, +0x08 how far ahead of the avatar  // NAME 1 [Duration, DescID, Distance]: what 0x750C20 does with them
	LegoBoneNameClass Lego;	// +0x0C the source's lego (0x6E8170)  // NAME 1: what it is
	unsigned Count; int Interval; bool Target; float Scale; Vector3 HSVShift; float Speedup; int Delay;	// +0x20 the volley, +0x24 its spacing, +0x28 the avatar is the target, +0x2C .. +0x3C the factory's, +0x40 subtracted from the start  // NAME 1 [Count, Interval, Target, Scale, HSVShift, Speedup, Delay]: what 0x750C20 does with them
	char Name[0x20];	// +0x44 the message's %s  // NAME 1: what 0x750C20 prints
};
// Unknown_BE7D80 (0xBE7D80) holds them: defined above with INIUsers, where the client's CRT table puts its initialiser
#include "..\shared\unknown_4a1590.h"

// (each lookup is an if / else of two whole braced statements: the client's FAIL_IF lines 4391 / 4426 / 4469 leave about eight source lines a lookup, and VC6 weighs both statements before it merges their calls, which is the inline budget that takes push_back's insert in (its four size() called) and both _Tidy of the knob's string, assign(ptr, n) called; the knob reads lego_name's buffer twice, no local)
// 0x74CA90 (Load_INIs: testeffects.ini): one record per section but [Defaults], each entry from the section or [Defaults];
// a zero duration is the distance over effect.ini's AmmoSpeed of its EFFECT-<descid>\Weapon Usage section
void Unknown_74CA90(const char *filename)
{
	INIClass ini;
	ini.Load(filename);
	INIClass *effects = Unknown_6EA550();
	for (INISection *section = ini.Get_Section_List().First_Valid(); section != NULL; section = section->Next_Valid()) {
		TestEffectStruct record;
		if (strncmp(section->Section, "Defaults", 8) == 0) {
			continue;
		}
		if (ini.Is_Present(section->Section, "descid")) { record.DescID = ini.Get_Int(section->Section, "descid", 0); } else { record.DescID = ini.Get_Int("Defaults", "descid", 0); }
		char usage[256];
		sprintf(usage, "EFFECT-%d\\Weapon Usage", record.DescID);
		if (ini.Is_Present(section->Section, "distance")) { record.Distance = ini.Get_Float(section->Section, "distance", 1000.0f); } else { record.Distance = ini.Get_Float("Defaults", "distance", 1000.0f); }
		float f_duration; if (ini.Is_Present(section->Section, "duration")) { f_duration = ini.Get_Float(section->Section, "duration", 0.0f); } else { f_duration = ini.Get_Float("Defaults", "duration", 0.0f); }
		FAIL_IF(f_duration < 0.0f) f_duration = 0.0f;
		if (f_duration == 0.0f && effects->Is_Present(usage, "AmmoSpeed")) {
			float speed = effects->Get_Float(usage, "AmmoSpeed", 1.0f);
			if (speed < 1.0f) {
				speed = 1.0f;
			}
			f_duration = record.Distance / speed;
		}
		record.Duration = (int)(f_duration * 1000.0f);
		StringClass lego_name;
		if (ini.Is_Present(section->Section, "knob")) ini.Get_String(lego_name, section->Section, "knob", ""); else ini.Get_String(lego_name, "Defaults", "knob", "");

		if (lego_name) {
			record.Lego = std::string(lego_name);
		}
		if (ini.Is_Present(section->Section, "volley")) { record.Count = ini.Get_Int(section->Section, "volley", 1); } else { record.Count = ini.Get_Int("Defaults", "volley", 1); }
		float f_intra_volley_delay = effects->Get_Float(usage, "IntravolleyDelay", 0.0f);


















		FAIL_IF(f_intra_volley_delay < 0.0f) f_intra_volley_delay = 0.0f;
		record.Interval = (int)(f_intra_volley_delay * 1000.0f);
		if (ini.Is_Present(section->Section, "playertarget")) { record.Target = ini.Get_Bool(section->Section, "playertarget", false); } else { record.Target = ini.Get_Bool("Defaults", "playertarget", false); }
		if (ini.Is_Present(section->Section, "scale")) { record.Scale = ini.Get_Float(section->Section, "scale", 1.0f); } else { record.Scale = ini.Get_Float("Defaults", "scale", 1.0f); }
		TPoint3D<float> zero(0.0f, 0.0f, 0.0f); TPoint3D<float> hsv; if (ini.Is_Present(section->Section, "hsv_shift")) hsv = ini.Get_Point(section->Section, "hsv_shift", zero); else hsv = ini.Get_Point("Defaults", "hsv_shift", zero);
		record.HSVShift = Vector3(hsv.X, hsv.Y, hsv.Z);
		if (ini.Is_Present(section->Section, "speedup")) { record.Speedup = ini.Get_Float(section->Section, "speedup", 1.0f); } else { record.Speedup = ini.Get_Float("Defaults", "speedup", 1.0f); }
		float f_advance; if (ini.Is_Present(section->Section, "advance")) { f_advance = ini.Get_Float(section->Section, "advance", 0.0f); } else { f_advance = ini.Get_Float("Defaults", "advance", 0.0f); }



































		FAIL_IF(f_advance < 0.0f) f_advance = 0.0f;
		record.Delay = (int)(f_advance * 1000.0f);
		Safe_Strncpy(record.Name, sizeof(record.Name), section->Section);
		Unknown_BE7D80.push_back(record);
	}
}
#include "..\shared\auxdata\aux_roots_send.h"			// HullPreviewAuxDataClass (0x7518A0)
// 0x74D570 (the player is in a group: one of GroupInfo.Members' first five has a name)
bool SpaceClientClass::Is_In_Group()
{
	const DeltaGroupContainer *group = Find_Valid<DeltaGroupContainer>(AuxData, "GroupInfo");	// NAME 2 builder: the set GroupInfo field
	if (group) {
		for (int i = 0; i < 5; i++) {
			const char *name = ((DeltaGroupMember *)group->Members.Items[i])->Name.String;	// NAME 2 builder
			if (name && strcmp(name, "") != 0) return(true);
		}
	}
	return(false);
}

// 0x74D690 (the player leads its group: GroupInfo.IsGroupLeader)
bool SpaceClientClass::Is_Group_Leader()
{
	const DeltaGroupContainer *group = Find_Valid<DeltaGroupContainer>(AuxData, "GroupInfo");	// NAME 2 builder: the set GroupInfo field
	return(group && group->IsGroupLeader.Value);
}

// 0x74D730 (camera_manager.cpp 0x799E40: some object is attacking, from RELATIONSHIP 137's IsAttacking)
bool SpaceClientClass::Unknown_74D730()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	for (HashNodeClass<ClientObjectClass *> *node = ObjectList.First_Valid(); node; node = node->Next_Valid()) {	// NAME 2 builder
		if (node->Get_Record()->Relationship.IsAttacking) return(true);
	}
	return(false);
}













// 0x74D780
bool SpaceClientClass::Is_PVP_Attackable(ClientObjectClass *co)
{

	FAIL_IF(!co) return(false);

	ClientObjectClass *avatar = Get_Avatar();
	FAIL_IF(!avatar) return(false);
	if (co == avatar) {
		return(false);
	}
	if (Unknown_70BAC0(this, co)) {
		return(false);
	}
	return(Is_In_PVP() && co->Is_In_PVP());
}








// 0x74D870
bool SpaceClientClass::Is_In_PVP() const
{
	ClientObjectClass *co = const_cast<SpaceClientClass *>(this)->Get_Avatar();
	FAIL_IF(!co) return(false);
	return(co->Is_In_PVP());
}

bool SpaceClientClass::Unknown_74D8B0(ClientObjectClass *co)	// 0x74D8B0
{
	ClientObjectClass *player_co = Get_Avatar();
	FAIL_IF(!player_co) return(false);
	FAIL_IF(!co) return(false);
	return(player_co->Unknown_6F5F60() || co->Unknown_6F5F60());
}

// 0x74D950 (cpacket.cpp: CHANGE_BASE_ASSET 38, after 0x744B60, for the objects 0x6F5A40 picks): in the starbase view,
// its +0x174 object's +0x18C is set
void SpaceClientClass::Unknown_74D950()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	if (Is_In_Space() && StarbaseView->Unknown174) {
		StarbaseView->Unknown174->Unknown18C = true;
	}
}

















// 0x74D990: a message on the chat (the chat panel's 0x563760) with its type's prefix unless 'a' (6, 21: also on
// the line display; 22: the line display only); errors and warnings sound when their option says so
void SpaceClientClass::Unknown_74D990(int chat_type, char *text, int a)
{
	if (!text || !*text) return;
	switch (chat_type) {
		case CHAT_TYPE_ERROR_CONTEXT: if (OptionManagerClass::Instance->Get_Bool("Chat_Errors_IC")) SoundLibrary::Play_2D_Sound("Text_Error", 2); break;
		case CHAT_TYPE_ERROR_SYSTEM: if (OptionManagerClass::Instance->Get_Bool("Chat_Errors_System")) SoundLibrary::Play_2D_Sound("Text_Error", 2); break;
		case CHAT_TYPE_WARNING: if (!OptionManagerClass::Instance->Get_Bool("Chat_Warnings")) SoundLibrary::Play_2D_Sound("Text_Warning", 2); break;
	}
	ChatPanelInterface *chatpanel = ChatPanel.Peek();
	FAIL_IF(!chatpanel) return;
	std::string line("");
	if (chat_type == CHAT_TYPE_CONTEXT || chat_type == CHAT_TYPE_ERROR_CONTEXT) {
		if (!(char)a) line = "COMPUTER: ";
	} else if (chat_type == CHAT_TYPE_TIP) {
		if (!(char)a) line = "TIP: ";
		if (LineDisplay) LineDisplay->Add_Line_3(text, 3000, "MessageLine");
	} else if (chat_type == CHAT_TYPE_WARNING) {
		if (!(char)a) line = "WARNING: ";
		if (LineDisplay) LineDisplay->Add_Line_3(text, 3000, "MessageLine");
	} else if (chat_type == CHAT_TYPE_ERROR_SYSTEM) {
		if (!(char)a) line = "SYSTEM: ";
	} else if (chat_type == CHAT_TYPE_COMBAT) {
		if (!(char)a) line = "OUTDATED MESSAGE TYPE: ";
	} else if (chat_type == CHAT_TYPE_OOC) {
		if (!(char)a) line = "OUTDATED MESSAGE TYPE: ";
	} else if (chat_type == CHAT_TYPE_ERROR_OOC) {
		if (!(char)a) line = "OUTDATED MESSAGE TYPE: ";
	} else if (chat_type == CHAT_TYPE_TELL) {
	} else if (chat_type == CHAT_TYPE_ATTENTION) {
		if (LineDisplay) LineDisplay->Add_Line_3(text, 0, "QuickLine");
		return;
	}
	line += text;
	chatpanel->Unknown_563760(chat_type, line);
}

// 0x74DF70 (cdecl): printf into a line of the chat panel (0x74D990)
void SpaceClientClass::Print(int channel, const char *format, ...)	// NAME 2 builder [channel 2, format 2]: printf into a chat line
{
	char buffer[512];	// NAME 2 builder
	va_list va;	// NAME 2 builder
	va_start(va, format);
	_vsnprintf(buffer, sizeof(buffer), format, va);
	va_end(va);
	buffer[sizeof(buffer) - 1] = 0;
	Unknown_74D990(channel, buffer, 0);
}


// 0x74DFF0 (cpacket.cpp: GUILD_MESSAGE 208): the text's lines to the chat (0x74D990), or, with the guild window
// active, type 3's to the window's members (0x81C380) and type 2's to its list window (0x81C060 while that is
// active, else 0x81C1F0); type 4 is dropped while the window is active, type 3 while it is not; a type of
// 0xB03208's table asks for the members again ('/gc list all', 0x81BF40)
static const int Unknown_B03208[] = { 69, 72, 76, 97, 119, 120 };	// NAME 1: neutral (D10): the guild messages that change the member list

void SpaceClientClass::Unknown_74DFF0(int color, const char *text, int message_type, int arg)
{
	bool to_guild = false;
	std::vector<std::string> lines;
	lines.clear();	// (the windows' Is_Active() tests below spend what an inline layer here did: the client's erase call out of line)
	GuildInterface *guild = NULL;  // NAME 2 builder
	if (ChatPanel && (guild = ChatPanel->UnknownE0) != NULL && guild->Is_Active()) {
		if (message_type == 3 || message_type == 2) to_guild = true;
		if (message_type == 4) return;
	} else if (message_type == 3) {
		return;
	}
	char *copy = nstrdup(text);
	char *line = copy;
	while (line != NULL) {
		char *end;
		if (*line != '\0' && (end = strchr(line, '\n')) != NULL) {
			*end = '\0';
			if (to_guild) lines.push_back(line);
			else Unknown_74D990(color, line, arg);
			line = end + 1;
		} else {
			if (line != NULL && *line != '\0') {
				if (to_guild) lines.push_back(line);
				else Unknown_74D990(color, line, arg);
			}
			break;
		}
	}
	delete [] copy;
	if (to_guild) {
		if (message_type == 3) {
			guild->Unknown_81C380(lines);
		} else if (message_type == 2) {
			if (((InterfaceMemberClass *)guild->GuildListWindow.Peek())->Is_Active()) guild->Add_List_Lines(lines);	// (ui_guild_list.h not included: it brings ui_chat_panel.h)
			else guild->Set_List_Lines(lines);
		}
	} else if (ChatPanel) {
		for (const int *type = Unknown_B03208; type < Unknown_B03208 + sizeof(Unknown_B03208) / sizeof(Unknown_B03208[0]); type++) {	// NAME 2 builder [type 2]: the guild message type tested
			if (*type == message_type) {
				GuildInterface *panel = ChatPanel->UnknownE0;  // NAME 2 builder
				if (panel && panel->Active && Is_Guilded()) panel->Request_Member_List();
				break;
			}
		}
	}
}


















































// 0x74E580 (GuildRecruitConfirmSectorPacket 0x73E720, GuildGMRenameConfirmSectorPacket 0x73EEF0): the current view's
// dialog asks text with the type's buttons; value is kept in +0x119C for the answer
void SpaceClientClass::Unknown_74E580(const char *text, const char *type, const char *value)
{

	FAIL_IF(!CurrentView) return;
	UIViewClass *ui_view = CurrentView->Unknown_1C();

	FAIL_IF(!ui_view) return;
	DialogBoxInterface *dialog = ui_view->Get_Unknown34();  // NAME 2 builder [dialog 2]

	FAIL_IF(!dialog) return;
	dialog->Unknown_588A70(type, 0, text, 0x140, 0, 0);
	Unknown119C = value;
}

enum { ACTIONTYPE_MAX = 2 };							// NAME 2 builder: the assert's (Unknown120C's two queues)
// 0x74E710 (cpacket.cpp: CONFIRMED_ACTION_OFFER 190): type 0 asks in the current view's dialog, type 1 in the
// chat panel; the id joins its type's offer queue
void SpaceClientClass::Unknown_74E710(const std::string &message, unsigned int id, int type)  // NAME 1 neutral [message 2, id 2, type 2]: the packet's fields
{

	FAIL_IF(!CurrentView) return;
	UIViewClass *ui_view = CurrentView->Unknown_1C();

	FAIL_IF(!ui_view) return;
	switch (type) {
		case 0:
		{
			DialogBoxInterface *dialog = ui_view->Get_Unknown34();  // NAME 2 builder [dialog 2]


			FAIL_IF(!dialog) return;
			Unknown11AC[0].push_back(id);
			dialog->Unknown_588A70("CONFIRMED_ACTION_DIALOG", 0, message.c_str(), 0x140, 0, 0);
			break;
		}
		case 1:
			if (ChatPanel) {
				ChatPanel->Show_Message_Button(1, message.c_str());
				Unknown11AC[1].push_back(id);
			}
			break;
		default:









			G_ASSERT(false);
	}
}
// 0x74EB00 (cpacket.cpp: the confirmed action's timeout 191): the id joins its type's queue, then 0x750210's work
void SpaceClientClass::Unknown_74EB00(int type, unsigned int id)  // NAME 1 neutral [type 2, id 2]: the packet's fields
{

	G_ASSERT(type < ACTIONTYPE_MAX);
	Unknown120C[type].push_back(id);
	Unknown_750210();
}

// 0x74EDB0 (Do_Frame, after 0x7429B0): the guild confirmations' answers to the server
void SpaceClientClass::Unknown_74EDB0()
{
	FAIL_IF(!CurrentView) return;
	UIViewClass *ui_view = CurrentView->Unknown_1C();

	FAIL_IF(!ui_view) return;
	DialogBoxInterface *dialog = ui_view->Get_Unknown34();  // NAME 2 builder [dialog 2]

	FAIL_IF(!dialog) return;
	bool changed = false;
	int button;
	button = dialog->Unknown_5890B0("GUILD_LEADER_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildLeaderAcceptClientPacket(Get_Player_ID(), Unknown119C.c_str(), true));
		changed = true;
	} else if (button > 1) {
		dialog->Deactivate();
		Send_Packet(&GuildLeaderAcceptClientPacket(Get_Player_ID(), Unknown119C.c_str(), false));
	}
	button = dialog->Unknown_5890B0("GUILD_PROMOTE_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildSimpleClientSectorPacket(2, Get_Player_ID(), Unknown119C.c_str()));
		changed = true;
	} else if (button > 0) {
		dialog->Deactivate();
	}
	button = dialog->Unknown_5890B0("GUILD_NEWLEADER_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildSimpleClientSectorPacket(4, Get_Player_ID(), Unknown119C.c_str()));
		changed = true;
	} else if (button > 0) {
		dialog->Deactivate();
	}
	button = dialog->Unknown_5890B0("GUILD_DEMOTE_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildSimpleClientSectorPacket(6, Get_Player_ID(), Unknown119C.c_str()));
		changed = true;
	} else if (button > 0) {
		dialog->Deactivate();
	}
	button = dialog->Unknown_5890B0("GUILD_REMOVE_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildSimpleClientSectorPacket(8, Get_Player_ID(), Unknown119C.c_str()));
		changed = true;
	} else if (button > 1) {
		dialog->Deactivate();
	}
	button = dialog->Unknown_5890B0("GUILD_LEAVE_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildSimpleClientSectorPacket(10, Get_Player_ID(), Unknown119C.c_str()));
	} else if (button > 1) {
		dialog->Deactivate();
	}
	button = dialog->Unknown_5890B0("GUILD_DISBAND_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildSimpleClientSectorPacket(12, Get_Player_ID(), Unknown119C.c_str()));
	} else if (button > 1) {
		dialog->Deactivate();
	}
	button = dialog->Unknown_5890B0("GUILD_RECRUIT_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildRecruitAcceptClientPacket(Get_Player_ID(), true));
		changed = true;
	} else if (button > 1) {
		dialog->Deactivate();
		Send_Packet(&GuildRecruitAcceptClientPacket(Get_Player_ID(), false));
	}
	button = dialog->Unknown_5890B0("GUILD_GM_DISBAND_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildSimpleClientSectorPacket(14, Get_Player_ID(), Unknown119C.c_str()));
	} else if (button > 1) {
		dialog->Deactivate();
	}
	button = dialog->Unknown_5890B0("GUILD_GM_REMOVE_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildSimpleClientSectorPacket(17, Get_Player_ID(), Unknown119C.c_str()));
	} else if (button > 1) {
		dialog->Deactivate();
	}
	button = dialog->Unknown_5890B0("GUILD_GM_PROMOTE_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildSimpleClientSectorPacket(19, Get_Player_ID(), Unknown119C.c_str()));
	} else if (button > 1) {
		dialog->Deactivate();
	}
	button = dialog->Unknown_5890B0("GUILD_GM_DEMOTE_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildSimpleClientSectorPacket(21, Get_Player_ID(), Unknown119C.c_str()));
	} else if (button > 1) {
		dialog->Deactivate();
	}
	button = dialog->Unknown_5890B0("GUILD_GM_RENAME_CONFIRM");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&GuildSimpleClientSectorPacket(15, Get_Player_ID(), ""));
		changed = true;
	} else if (button > 1) {
		dialog->Deactivate();
	}
	if (changed && ChatPanel) {
		GuildInterface *panel = ChatPanel->UnknownE0;  // NAME 2 builder
		if (panel && panel->Active && Is_Guilded()) {
			panel->Request_Member_List();
		}
	}
}



















































#include "..\packets\pkconfirmedaction.h"
#include <algorithm>

// 0x74F5C0 (Do_Frame, after 0x751660): the answer to the confirmed-action dialog (0x74E710's type 0) goes to the
// server and the offer leaves both queues
void SpaceClientClass::Unknown_74F5C0()
{
	FAIL_IF(!CurrentView) return;
	UIViewClass *ui_view = CurrentView->Unknown_1C();

	FAIL_IF(!ui_view) return;
	DialogBoxInterface *dialog = ui_view->Get_Unknown34();  // NAME 2 builder [dialog 2]

	FAIL_IF(!dialog) return;
	if (strcmp(dialog->Type, "CONFIRMED_ACTION_DIALOG") == 0) {
		int button = dialog->Unknown_5890B0("CONFIRMED_ACTION_DIALOG");
		if (button <= 0) {
			Unknown_750210();
		} else {
			dialog->Deactivate();
			std::deque<unsigned int> &confirmedlist = Unknown11AC[0]; std::deque<unsigned int> &timedlist = Unknown120C[0];	// NAME 1 [timedlist]: 0x74EB00's queue  // NAME 2 builder [confirmedlist]: 0x74E710's queue









			G_ASSERT(!confirmedlist.empty());
			if (!confirmedlist.empty()) {
				int id = confirmedlist.front();
				confirmedlist.pop_front();
				std::deque<unsigned int>::iterator it = std::find(timedlist.begin(), timedlist.end(), id);  // NAME 2 builder [it]: the id's place in the timed queue
				if (it != timedlist.end()) {
					timedlist.erase(it);
				}
				if (button == 1) {
					unsigned avatar_id = AvatarID; Send_Packet(&ConfirmedActionResponsePacket(avatar_id, id, true));
				} else {
					unsigned avatar_id = AvatarID; Send_Packet(&ConfirmedActionResponsePacket(avatar_id, id, false));
				}
			}
			Unknown_750210();
		}
	}
}




// 0x74FA30 (0x750210): while the dialog shows a confirmed action, the oldest offer leaves both type 0 queues once
// its timeout has come (it is in +0x120C[0]) and the dialog closes
void SpaceClientClass::Unknown_74FA30()
{

	FAIL_IF(!CurrentView) return;
	UIViewClass *ui_view = CurrentView->Unknown_1C();

	FAIL_IF(!ui_view) return;
	DialogBoxInterface *dialog = ui_view->Get_Unknown34();  // NAME 2 builder [dialog 2]

	FAIL_IF(!dialog) return;
	std::deque<unsigned int> &confirmedlist = Unknown11AC[0]; std::deque<unsigned int> &timedlist = Unknown120C[0];	// NAME 2 builder [confirmedlist]: the FAIL_IF's  // NAME 1 [timedlist]: 0x74EB00's queue
	if (!timedlist.empty()) {
		while (strcmp(dialog->Type, "CONFIRMED_ACTION_DIALOG") == 0) {








			FAIL_IF(confirmedlist.empty()) {
				timedlist.clear();
				return;
			}
			int id = confirmedlist.front(); std::deque<unsigned int>::iterator it = std::find(timedlist.begin(), timedlist.end(), id);  // NAME 2 builder [id, it]: the first confirmed id and its place in the timed queue
			if (it == timedlist.end()) {
				return;
			}
			timedlist.erase(it);
			confirmedlist.pop_front();
			dialog->Deactivate();
		}
	}
}






// 0x74FEC0 (0x750210): the chat panel's offers (type 1) as 0x74FA30, while its message button shows; the button goes
// with the last one
void SpaceClientClass::Unknown_74FEC0()
{
	std::deque<unsigned int> &timedlist = Unknown120C[1]; std::deque<unsigned int> &confirmedlist = Unknown11AC[1]; ChatPanelInterface *chat_panel = ChatPanel.Peek();	// NAME 2 builder [confirmedlist, chat_panel]: the FAIL_IFs'  // NAME 1 [timedlist]: 0x74EB00's queue
	FAIL_IF(!chat_panel) return;

	FAIL_IF(chat_panel->Is_Message_Button_Showing() && confirmedlist.empty()) {
		timedlist.clear();
		return;
	}
	if (chat_panel->Is_Message_Button_Showing()) {
		int id = confirmedlist.front(); std::deque<unsigned int>::iterator it = std::find(timedlist.begin(), timedlist.end(), id);  // NAME 2 builder [id, it]: the first confirmed id and its place in the timed queue
		if (it != timedlist.end()) {
			timedlist.erase(it);
			confirmedlist.pop_front();
			if (confirmedlist.empty()) {
				chat_panel->Show_Message_Button(0, NULL);
			}
		}
	}
}

// 0x750210 (defined before 0x74EB00, which inlines it as the client does)
void SpaceClientClass::Unknown_750210()	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	Unknown_74FA30();
	Unknown_74FEC0();
	if (ChatPanel) {
		GuildInterface *panel = ChatPanel->UnknownE0;	// NAME 2 builder
		if (panel && panel->Active && Is_Guilded()) {
			panel->Request_Member_List();
		}
	}
}










#include "..\..\wwaudio\WWAudio.h"
#include "..\..\wwaudio\AudibleSound.h"

// 0x750260 (the main view's 0x50D520 and 0x6A1180 pass false while the debug display is on): the audio page (+0x14EC 2):
// each 2D and 3D sample's file, a '*' before the last name seen in a slot that is free now; true resets the names
static char Sample2DNames[16][32];	// 0xBE7D94  // NAME 2: what it holds
static char Sample3DNames[16][32];	// 0xBE7F94  // NAME 2: what it holds
void SpaceClientClass::Unknown_750260(bool reset)
{
	if (reset) {
		for (int i = 0; i < 16; i++) {
			strcpy(Sample2DNames[i], "NONE");
			strcpy(Sample3DNames[i], "NONE");
		}
	}
	if (Unknown14EC == 2 && Text && WWAudioClass::Get_Instance()) {
		WWAudioClass::Get_Instance();


		FAIL_IF(WWAudioClass::Get_Instance()->Get_2D_Sample_Count() != WWAudioClass::Get_Instance()->Get_3D_Sample_Count()) return;
		FAIL_IF(WWAudioClass::Get_Instance()->Get_2D_Sample_Count() != 16) return;
		StringClass line(255, true);
		StringClass text(2048, true);
		line.Format("\n\n\n\n\n\n\n\n\n\n\n\n------------------------------------------------------\n");
		text += line;
		for (int i = 0; i < 16; i++) {
			AudibleSoundClass *sample = WWAudioClass::Get_Instance()->Peek_2D_Sample(i);
			if (sample) {
				strncpy(Sample2DNames[i], sample->Get_Filename(), 31);
				line.Format("2D Sample %d: %s\n", i, Sample2DNames[i]);
			} else {
				line.Format("2D Sample %d: *%s\n", i, Sample2DNames[i]);
			}
			text += line;
		}
		line.Format("--------------------------------------------------------\n");
		text += line;
		for (i = 0; i < 16; i++) {
			AudibleSoundClass *sample = WWAudioClass::Get_Instance()->Peek_3D_Sample(i);
			if (sample) {
				strncpy(Sample3DNames[i], sample->Get_Filename(), 31);
				line.Format("3D Sample %d: %s\n", i, Sample3DNames[i]);
			} else {
				line.Format("3D Sample %d: *%s\n", i, Sample3DNames[i]);
			}
			text += line;
		}
		line.Format("--------------------------------------------------------\n");
		text += line;
		Text->Draw_Text(text);
	}
}















// The chat panel in a named local tested before the queues are taken (the client's [esp+0x18]); Get_Avatar_ID() gives the client's eax / slots
// 0x750800 (the chat panel's 0x563280, its message button): yes to the oldest type 1 offer, then the button goes
void SpaceClientClass::Unknown_750800()
{
	ChatPanelInterface *panel = ChatPanel.Peek();
	if (panel && panel->Is_Message_Button_Showing()) { std::deque<unsigned int> &confirmedlist = Unknown11AC[1]; std::deque<unsigned int> &timedlist = Unknown120C[1];	// NAME 2 builder [confirmedlist]: the G_ASSERT's  // NAME 1 [timedlist]: 0x74EB00's queue
		G_ASSERT(!confirmedlist.empty());
		if (!confirmedlist.empty()) {
			int id = confirmedlist.front();
			confirmedlist.pop_front();
			std::deque<unsigned int>::iterator it = std::find(timedlist.begin(), timedlist.end(), id);  // NAME 2 builder [it]: the id's place in the timed queue
			if (it != timedlist.end()) {
				timedlist.erase(it);
			}
			Send_Packet(&ConfirmedActionResponsePacket(Get_Avatar_ID(), id, true));
		}
		panel->Show_Message_Button(0, NULL);
	}
}


// 0x750A70
void SpaceClientClass::Unknown_750A70(unsigned sector)
{
	if (MusicManager) {
		MusicManager->Set_Sector(sector);
	}
	delete SectorSound;
	SectorSound = new SectorSoundClass(sector);
}















// 0x750B30
void SpaceClientClass::Unknown_750B30(float elevation)
{
	if (SectorSound) {
		SectorSound->Update(CurrentTime, elevation);
	}
}

// 0x750B60 (camera_manager.cpp 0x7992F0 / 0x7993E0: the avatar's aux data IsIncapacitated)
bool SpaceClientClass::Is_Incapacitated()
{
	ClientObjectClass *avatar = Get_Avatar();
	if (avatar && avatar->AuxData) {
		const DeltaTemplate<bool> *t = Find_Valid<DeltaTemplate<bool> >(avatar->AuxData, "IsIncapacitated");	// NAME 2 builder: the set IsIncapacitated field
		if (t) return(t->Value);
	}
	return(false);
}












// The avatar id through Get_Avatar_ID() at every use (the lego branch's id read after Is_Empty) gives the client's registers and slots; AvatarID read directly cost 64 rows
// 0x750C20 (no caller references it; debug): testeffects.ini's record INDEX played Count times, Interval apart, from or to the avatar and the point Distance ahead of it, and said in the chat panel
void SpaceClientClass::Unknown_750C20(int index)
{
	int duration = Unknown_BE7D80[index].Duration; int desc_id = Unknown_BE7D80[index].DescID; float distance = Unknown_BE7D80[index].Distance;
	LegoBoneNameClass lego(Unknown_BE7D80[index].Lego);  // NAME 2 builder
	unsigned count = Unknown_BE7D80[index].Count; int interval = Unknown_BE7D80[index].Interval; bool target = Unknown_BE7D80[index].Target;
	float scale = Unknown_BE7D80[index].Scale; Vector3 hsv_shift = Unknown_BE7D80[index].HSVShift; float speedup = Unknown_BE7D80[index].Speedup;
	int delay = Unknown_BE7D80[index].Delay; const char *name = Unknown_BE7D80[index].Name;
	Matrix3D tm = Get_Avatar()->Unknown_28(true);
	Vector3 position = tm.Get_Translation() + tm.Get_X_Vector() * distance;
	for (unsigned i = 0; i < count; i++) {
		EffectClass *effect = Unknown_6E9490(desc_id, 0, duration, i * interval - delay + CurrentTime, this, scale, hsv_shift, speedup, -1, 0);
		if (effect) {
			UnaryEffectClass *unary = effect->As_Unary_Effect();
			if (unary) {
				unary->Set_Source_Object_ID(Get_Avatar_ID());
			} else {
				BinaryEffectClass *binary = effect->As_Binary_Effect();
				if (binary) {
					if (target) {
						binary->Set_Target_Object_ID(Get_Avatar_ID());
						binary->Unknown_30(position);
					} else {

						if (!lego.Is_Empty()) {
							binary->Unknown_2C(Get_Avatar_ID(), lego);
						} else {
							binary->Set_Source_Object_ID(Get_Avatar_ID());
						}
						binary->Unknown_38(position);
					}
				}
			}
			Add_Effect(effect, MainView->Unknown_64(), MainView->Unknown_7C());
		}
	}
	if (count > 1) {
		Print(0x17, "Playing effect #%i: %s (volley of %i).", desc_id, name, count);
	} else {
		Print(0x17, "Playing effect #%i: %s.", desc_id, name);
	}
}

// NOT EXACT: branch (masked residue 0, was 36): every exit an early return gives the client's code but one jump: VC6 joins the starbase call's exit to the object-NULL return block, the client to the end (0x751092 -> 0x7510E5); if / else forms join the end but lose the client's zero register in edi (35 rows); attempts.py show 0x750F70
// 0x750F70 (cpacket.cpp: CLIENT_CHAT_EVENT 165, the sender and 2..15 by the channel): the channel's colour (+0x13CC)
// goes to the sender's object, or in the starbase view to its interface
void SpaceClientClass::Unknown_750F70(const char *name, int channel)	// NAME 1 neutral: a placeholder kept (sclient.h's; moved to the client's order only)
{
	if (name == NULL) {
		return;
	}
	std::string sender(name);	// NAME 2 builder
	if (sender.empty()) {
		return;
	}
	Vector3 color = Unknown13CC.Unknown_765DF0(channel);	// NAME 2 builder
	if (Is_In_Space()) {
		if (!StarbaseView) return;
		StarbaseInterface *starbase = (StarbaseInterface *)StarbaseView->Get_Starbase().Peek();	// NAME 2 builder: what it holds
		if (!starbase) return;
		starbase->Unknown_6425D0(sender.c_str(), color);
		return;
	}
	ClientObjectClass *object = Find_Object(sender.c_str());	// NAME 2 builder
	if (!object) {
		return;
	}
	object->Unknown_700820(color);
}

#include "..\shared\avatar_desc.h"
#include "assetmgr.h"
#include "..\..\wwaudio\WWAudio.h"
// 0x7511A0
// 0x7511A0 (the main view's 0x514010, on every view-mode change): each +0x1394 value is made again from a copy of its avatar description (+0xF8)
// through 0x74C3B0 once the table is cleared (0x74C690 inline), then the mesh renderer, the DX8 resources, the unused assets and the audio cache are flushed
void SpaceClientClass::Unknown_7511A0()
{
	int count = 0;
	std::vector<unsigned> ids;
	std::vector<AvatarDescriptionClass *> descs;
	std::hash_map<unsigned, AvatarClass *>::iterator it;
	for (it = Unknown1394.begin(); it != Unknown1394.end(); ++it) {
		AvatarClass *object = (*it).second;
		if (object) {
			ids.push_back((*it).first);
			descs.insert(descs.end(), new AvatarDescriptionClass(object->Desc));
			count++;
		}
	}
	Unknown_74C690();
	for (int i = 0; i < count; i++) {
		AvatarDescriptionClass *desc = descs[i];
		Unknown_74C3B0(ids[i], *desc);
		delete desc;
		descs[i] = NULL;
	}
	TheDX8MeshRenderer.Invalidate();
	DX8Wrapper::Flush_DX8_Resource_Manager();
	WW3DAssetManager::Get_Instance()->Release_Unused_Assets();
	WWAudioClass::Get_Instance()->Flush_Cache();
}

// 0x751460 (cpacket.cpp: the referral points 233): the points left to spend (+0x14F4) and what they earn, asked in
// the current view's dialog (0x751660 sends the answer)
void SpaceClientClass::Unknown_751460(int points_total, int points_spent)
{


	FAIL_IF(!CurrentView) return;
	UIViewClass *ui_view = CurrentView->Unknown_1C();

	FAIL_IF(!ui_view) return;
	DialogBoxInterface *dialog = ui_view->Get_Unknown34();  // NAME 2 builder [dialog 2]

	FAIL_IF(!dialog) return;
	Unknown14F4 = points_total - points_spent;
	RewardManager *table = Unknown_49F200(); std::vector<BuddyRewardStruct> rewards = table->Unknown_49F300(points_spent, Unknown14F4);	// NAME 1 [table, rewards 2]: neutral
	int skill_points = 0;
	int credits = 0;
	for (std::vector<BuddyRewardStruct>::iterator it = rewards.begin(); it != rewards.end(); it++) {
		skill_points += (*it).SkillBoost;
		credits += (*it).CreditBoost;
	}
	char text[1024];
	_snprintf(text, sizeof(text), "You have %d Bonus %s to spend!\nSpending %s now will earn you:\n\n+%d Skill Points & +%d Credits\n\nDo you wish to spend %s now?",
		Unknown14F4, (Unknown14F4 > 1) ? "Points" : "Point", (Unknown14F4 > 1) ? "them" : "it", skill_points, credits, (Unknown14F4 > 1) ? "them" : "it");
	dialog->Unknown_588A70("SPEND_BUDDY_POINTS", 0, text, 0x140, 0, 0);
}
















#include "..\packets\pkspendreferralpoint.h"

// 0x751660 (Do_Frame, every frame: the SPEND_BUDDY_POINTS question; yes sends opcode 0xE8 with +0x14F4)
void SpaceClientClass::Unknown_751660()
{



	FAIL_IF(!CurrentView) return;
	UIViewClass *ui_view = CurrentView->Unknown_1C();

	FAIL_IF(!ui_view) return;
	DialogBoxInterface *dialog = ui_view->Get_Unknown34();  // NAME 2 builder [dialog 2]

	FAIL_IF(!dialog) return;
	int button = dialog->Unknown_5890B0("SPEND_BUDDY_POINTS");
	if (button == 1) {
		dialog->Deactivate();
		Send_Packet(&SpendReferralPointPacketClass(Unknown14F4));
		Unknown14F4 = 0;
	} else if (button > 1) {
		dialog->Deactivate();
	}
}


// 0x7517E0 (cpacket.cpp: GUILD_PLAYER_PERMISSIONS 210): the guild window's rank rights, when it is up and the
// player is in space
void SpaceClientClass::Unknown_7517E0(int a, int b, int c, int d)
{
	if (ChatPanel) {
		GuildInterface *panel = ChatPanel->UnknownE0;  // NAME 2 builder
		if (panel && panel->Active && Is_Guilded()) {
			panel->Set_Rank_Rights(a, b, c, d);
		}
	}
}

// 0x751850 (cpacket.cpp: GUILD_RANK_NAMES_SECTOR 211): the guild window's rank names, as 0x7517E0
void SpaceClientClass::Unknown_751850(std::vector<GuildRankNameStruct> &ranks)
{
	if (ChatPanel) {
		GuildInterface *panel = ChatPanel->UnknownE0;  // NAME 2 builder
		if (panel && panel->Active && Is_Guilded()) {
			panel->Set_Rank_Names(ranks);
		}
	}
}









// 0x7518A0 (Init): the player's aux data (AUX_DATA 27) and its player-variable roots (PLAYER_VAR_AUX_DATA 28)
void SpaceClientClass::Unknown_7518A0()
{
	G_ASSERT(!AuxData);
	AuxData = new PlayerAuxDataClass;
	for (int lp = 0; lp < 1; lp++) {
		switch (lp) {
			case 0:
				// the element type is cpacket.cpp's stand-in for the root (SClientUnknown12C4Class, an
				// UnknownSendRootClass); the client's is the Hull root (aux_roots.h)
				G_ASSERT(!PlayerVarAuxData[lp]);
				PlayerVarAuxData[lp] = (SClientUnknown12C4Class *)new HullPreviewAuxDataClass(AvatarID);
				break;
			default:
				G_ASSERT(false);
				break;
		}
	}
}
#pragma auto_inline(off)	// device (D302): auto-inline, holds 0x741BB0 (the client calls 0x7555B0 from Shutdown)
// 0x7555B0 (Shutdown): deletes the roots 0x7518A0 made
void SpaceClientClass::Unknown_7555B0()
{
	delete AuxData;
	AuxData = NULL;
	if (PlayerVarAuxData[0]) {
		delete (HullPreviewAuxDataClass *)PlayerVarAuxData[0];
		PlayerVarAuxData[0] = NULL;
	}
}
#pragma auto_inline(on)
// the root to's state set from from's encoding (0x755600's two roots)
template<class T> inline void Unknown_Copy_Root(T *to, T *from)	// NAME 1: neutral (D10)
{
	LinearBuffer buf(0x400, 0x400);
	DurationClass base(0);
	from->Unknown_0C(buf);
	buf.Set_Position(0);
	to->Peek_Inv_Data(buf, base);
	to->Invalidate();
}

// 0x755600 (0x745750: SERVER_HANDOFF 58): the roots back to their defaults: a new root's encoding decoded into each
void SpaceClientClass::Unknown_755600()
{
	PlayerAuxDataClass *player = new PlayerAuxDataClass;  // NAME 2 builder
	Unknown_Copy_Root(AuxData, player);
	delete player;
	HullPreviewAuxDataClass *hull = new HullPreviewAuxDataClass(AvatarID);  // NAME 2 builder
	Unknown_Copy_Root((HullPreviewAuxDataClass *)PlayerVarAuxData[0], hull);
	delete hull;
}












































































































































































































































#include "thread.h"
#include "textureloader.h"
#include "sortingrenderer.h"	// 0xBBB5D0: SortingRendererClass::_EnableTriangleDraw (0x983410 reads it)

























































































































/*
**	Reconstruction notes
**
**	The skeleton (D90 9d): the layout (sclient.h) and the functions in the window before the first
**	assert (0x7429B0, l.749), plus the base slots' overrides the brief names. Init 0x741180 and Shutdown
**	0x741BB0 are functional rewrites (marked); Render 0x744690 is declared only (clienttest stands in for
**	it); the chat commands 0x74ABC0 (SC2) sit after 0x749ED0, with the packets' includes they need.
**	The frame Do_Frame 0x742B60 (DF1, byte-exact) sits after 0x7429B0; it inlines the movie
**	views' ends 0x74BD10 / 0x74BF00 (their G_ASSERTs on ll.4104 / 4127) and writes the 'current view is +0x135C'
**	test (0x744B60, not rebuilt) out: once as an if / else of two whole calls (the lost-connection box), once as
**	a choice of view (its answer). The frame toggle is two statements (+0x1128 ^ 1 into the global, then back).
**	The body (T18): the definitions in the client's address order (its emission order; 0x744560 still after auxdata.h) between the client's assert lines (the file keeps the
**	client's __LINE__s through blank padding, as cpacket.cpp: 0x745160's FAIL_IFs on lines 2158 / 2160).
**	0x745F30's empty loop compiles to nothing; it spends the inline budget so that VC6 calls the view-mode
**	setter out of line from the movie views (0x74BC20-0x74BF00), as the client does (workflow.md 3.1: the
**	budget counts loops in an inlined callee). The movie callback stores its vtable before Client: a body
**	assignment, not an initialiser.
**	cpacket.cpp's handlers are VirtualPacketClass's slot +0x08 (Process_Packet(SpaceClientClass *)): Process_Packets
**	peeks the connection (BufferedConnectionClass +0x34), hands the packet to its handler and, when that
**	returns true, takes it off the connection (+0x0C) and deletes it; false leaves it for the next frame.
**	0x750260 under D165's FAIL_IF (the && form, cheaper for the inline budget): a dead
**	'WWAudioClass::Get_Instance();' before the two FAIL_IFs keeps StringClass::Store_Length out of line and
**	the zero in ebp, as the client (FI1, 2026-10-31; two or three such calls, or one dead
**	Get_2D_Sample_Count(), work too).
*/








