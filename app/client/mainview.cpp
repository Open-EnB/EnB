#include "shared/auxdata/permstr.h"	// Earth & Beyond client (reconstruction): app\client\mainview.cpp (the client's __FILE__). Notes at the end of the file.

#include <string>
#include <vector>
#include "..\shared\g_assert.h"
#include "bridge_int.h"	// BridgeInterface (SClient +0x128C)
#include "gutter_radar.h"	// the +0x84 object (0x7B6BD0)
#include "sclient.h"
#include "..\shared\land.h"
#include "..\..\wwlib\ini.h"
#include "..\..\ww3d2\scene.h"
#include "..\shared\stars.h"
#include "..\..\ww3d2\light.h"
#include "..\..\ww3d2\camera.h"
#include <math.h>
#include "..\..\ww3d2\ww3d.h"
#include "..\..\ww3d2\predlod.h"
#include "..\..\ww3d2\dazzle.h"
#include "..\..\wwdebug\wwprofile.h"
#include "..\..\ww3d2\colorspace.h"
#include "ui_group.h"
#include "ui_buff.h"
#include <stdio.h>
#include "..\..\wwaudio\Sound3D.h"	// Sound3DClass::_DopplerEnabled (0xC404F8): 0x514480 copies 'Doppler_Enabled' to it
#include "enbscene.h"	// the +0x10C scene (0x75ECF0, 0xF4 bytes)
#include "ui_starmap.h"	// StarmapInterface, the PDA's +0xA8 object (0x512A00 calls its Get_Starmap_PIP)
#include "..\shared\auth_product.h"





#include "enbdazzle.h"	// MainViewDazzleHandlerClass (0x75DD00, 8 bytes): the +0x128 visibility handler







#include "ui_scan.h"








#include "mainview_orbital_callback.h"	// MainViewOrbitalCallbackClass (table 0xAED01C), the orbitals' callback: its slots
inline SimpleSceneClass *MainViewOrbitalCallbackClass::Get_Orbital_Scene() { return(View->Get_Orbital_Scene()); }	// 0x50C2B0  // NAME 2 builder; was Unknown_00
inline unsigned MainViewOrbitalCallbackClass::Get_Sector() { return(View->Sector); }			// 0x50C2D0  // NAME 2 builder; was Unknown_04







// local_interface_sort.cpp's sort object (8 bytes; ui_line_display.cpp declares it too, with its constructor 0x6E1090)
#include "local_interface_sort.h"	// InterfaceSortClass (0x6E0E80-0x6E18B0) and the windows' scope 0x541980










#include "..\..\ww3d2\render2d.h"








// what the base view's +0x1C points to (interface_scene.h's InterfaceSceneClass: 0x50D520 calls its Render_With_PIP_Scenes 0x6DA760 with the base's +0x20 camera)
#include "uiview.h"








































































#include "tasks\tsk_game.inl"

// 0x50B360
MainViewClass::MainViewClass(ClientTaskClass *ctask) :
	UIClientViewClass(ctask, 0),
	GraphicsDefault(false), GraphicsGamma(0), GraphicsLandPoly(0), GraphicsLandDetail(0), GraphicsSpacePoly(0), GraphicsTextureSize(0), GraphicsChanged(false), DefaultChanged(false),
	Gamma(0), LandPolyBudget(0), LandLOD(0), PolyBudget(0), TextureReduction(0), Radar(NULL), GutterRadar(0),
	Scene(NULL), BackdropScene(NULL), StarScene(NULL), Unknown118(NULL), OrbitalScene(NULL), BridgeScene(NULL),
	DazzleLayer(NULL), DazzleHandler(0), Camera(NULL), RenderStars(true),
	Debris(NULL), Land(NULL), Orbitals(NULL),
	OrbitalsFrozen(false), SkyColor(0.0f, 0.0f, 0.0f),
	Lighting(),

	SeaFogRange(0.0f, 0.0f), SeaColor(1.0f, 1.0f, 1.0f), Wind(0.0f, 0.0f, 0.0f), Sector(0), Unknown1CC(false),
	Cpit(NULL), Buffs(NULL), Group(NULL), BackInterface(NULL), Unknown1E0(NULL), PlayerTrade(NULL), ProfileIterator(NULL)
{
	// (the members above are the client's order: 0x50B360 stores them before the table)
	// (the base 0x65B810 clears +0x48; the view's helper is made last)
	// (the assert names the parameter)
	// (0x50B360 sets the table after the members)
	// (line 176 next)
	G_ASSERT(ctask);
	CameraEffects = new CameraEffectsClass(this, ctask->Get_Client());
}

MainViewClass::~MainViewClass()
{
}

// 0x50BA60: Init (exact: the orbitals and the stars read the client through Get_Client(), the class's own accessor, which gives the lights' and stars' assignment order)
void MainViewClass::Init()
{
	UIViewClass::Init();
	InterfaceScene->Set_Fog_Enable(false);
	BackdropScene = new SimpleSceneClass;
	StarScene = new SimpleSceneClass;
	Scene = new ENBSceneClass;
	Unknown118 = new SimpleSceneClass;
	OrbitalScene = new SimpleSceneClass;
	BridgeScene = new SimpleSceneClass;
	DazzleLayer = new DazzleLayerClass;
	DazzleHandler = new MainViewDazzleHandlerClass(Client);
	DazzleRenderObjClass::Install_Dazzle_Visibility_Handler(DazzleHandler);
	Radar = new RadarSystem(Client->As_Space_Client());
	GutterRadar = new GutterRadarClass(Client->As_Space_Client(), Create_Peek((InterfaceSceneClass *)Unknown_50()));
	BackdropScene->Set_Fog_Enable(false);
	StarScene->Set_Fog_Enable(false);
	Scene->Set_Fog_Enable(false);
	Unknown118->Set_Fog_Enable(false);
	Orbitals = new OrbitalManagerClass(Get_Client(), new MainViewOrbitalCallbackClass(this));
	for (int i = 0; i < 4; i++) {
		OrbitalLights[i] = Create_NEW(new LightClass(LightClass::DIRECTIONAL));
		OrbitalLights[i]->Set_Ambient(Vector3(0.0f, 0.0f, 0.0f));
		OrbitalLights[i]->Set_Diffuse(Vector3(0.0f, 0.0f, 0.0f));
		OrbitalLights[i]->Set_Specular(Vector3(0.0f, 0.0f, 0.0f));
		BridgeLights[i] = Create_NEW(new LightClass(LightClass::DIRECTIONAL));
		BridgeLights[i]->Set_Ambient(Vector3(0.0f, 0.0f, 0.0f));
		BridgeLights[i]->Set_Diffuse(Vector3(0.0f, 0.0f, 0.0f));
		BridgeLights[i]->Set_Specular(Vector3(0.0f, 0.0f, 0.0f));
		BridgeScene->Add_Render_Object(BridgeLights[i].Peek());
	}
	BackdropLight = Create_NEW(new LightClass(LightClass::DIRECTIONAL));
	BackdropLight->Set_Ambient(Vector3(0.0f, 0.0f, 0.0f));
	BackdropLight->Set_Diffuse(Vector3(0.0f, 0.0f, 0.0f));
	BackdropLight->Set_Specular(Vector3(0.0f, 0.0f, 0.0f));
	WWProfileManager::Reset();
	ProfileIterator = WWProfileManager::Get_Iterator();
	StarField = Create_NEW(new StarFieldClass(Get_Client()->StarBudget));
	StarScene->Add_Render_Object(StarField.Peek());
	Load_Graphics_Options();
	GraphicsChanged = true;
	DefaultChanged = true;
	Update_Settings();
}

// 0x50C2F0: Shutdown (slot +0x10), Init's counterpart: the lights off the +0x120 scene, the dazzle handler and layer, the
// interface objects, the radar, the scenes, the land, the orbitals and the profile iterator
void MainViewClass::Shutdown()
{
	UIViewClass::Shutdown();
	for (int i = 0; i < 4; i++) {
		BridgeScene->Remove_Render_Object(BridgeLights[i].Peek());
		BridgeLights[i] = NULL;
	}
	DazzleRenderObjClass::Install_Dazzle_Visibility_Handler(NULL);
	DazzleRenderObjClass::Set_Current_Dazzle_Layer(NULL);
	REF_PTR_RELEASE(Unknown1E0);
	REF_PTR_RELEASE(Cpit);
	REF_PTR_RELEASE(Buffs);
	REF_PTR_RELEASE(Group);
	REF_PTR_RELEASE(PlayerTrade);
	REF_PTR_RELEASE(BackInterface);
	REF_PTR_RELEASE(Debris);
	delete DazzleLayer;
	DazzleLayer = NULL;
	delete CameraEffects;
	CameraEffects = NULL;
	delete Radar;
	Radar = NULL;
	delete GutterRadar;
	GutterRadar = NULL;
	REF_PTR_RELEASE(Camera);
	REF_PTR_RELEASE(BackdropScene);
	REF_PTR_RELEASE(StarScene);
	REF_PTR_RELEASE(Scene);
	REF_PTR_RELEASE(Unknown118);
	REF_PTR_RELEASE(OrbitalScene);
	REF_PTR_RELEASE(BridgeScene);
	REF_PTR_RELEASE(Land);
	delete Orbitals;
	Orbitals = NULL;
	delete DazzleHandler;
	DazzleHandler = NULL;
	WWProfileManager::Release_Iterator(ProfileIterator);
}































// 0x50C690: slot +0x08: settings.ini and the interface objects (made, on through +0x54 / +0x58, given to 0x6B4940)
// (the layers take the base's +0x20 through RefCountPtr::Peek: LD4)
void MainViewClass::Init_Interface()
{
	INIClass settings_ini;
	settings_ini.Load("settings.ini");
	G_ASSERT(settings_ini.Is_Loaded());
	FrameTimerInt *object = new FrameTimerInt(this, WorldScene);	// NAME 2 builder
	object->One_Time();
	object->Activate();
	Unknown_6B4940(object);
	REF_PTR_RELEASE(object);
	Cpit = new CockpitInterface(this, LayerClass(InterfaceScene, InterfaceCamera.Peek()));
	Cpit->One_Time();
	Unknown_6B4940(Cpit);
	Buffs = new BuffInterface(this, LayerClass(InterfaceScene, InterfaceCamera.Peek()));
	Buffs->One_Time();
	Unknown_6B4940(Buffs);
	Group = new GroupInterface(Client);
	Group->One_Time();
	Group->Change_View(this, 0);
	PlayerTrade = new PlayerTradeInterface(Client);
	PlayerTrade->One_Time();
	PlayerTrade->Change_View(this, 0);
	BackInterface = new BackgroundInt(this, BackdropScene);
	BackInterface->One_Time();
	BackInterface->Activate();
	Unknown_6B4940(BackInterface);
	Debris = new DebrisInt(this, Scene, settings_ini);
	Debris->One_Time();
	Debris->Activate();
	Unknown_6B4940(Debris);
}























































int MainViewClass::Render(bool on)
{
	float znear, zfar;
	Camera->Get_Clip_Planes(znear, zfar);
	if (Client->IsInitializing) {
		return(Render_Initializing());
	}
	switch (Client->ViewMode) {
		case 0:
			return(Render_Space_Mode(znear, zfar));
		case 1:
			return(Render_Planet_Mode(znear, zfar));
		case 5:
			return(Render_Gas_Giant_Mode(znear, zfar));
	}
	G_ASSERT(0);
	Camera->Set_Clip_Planes(znear, zfar);
	Camera->Set_Depth_Range(0.0f, 1.0f);
	return(WW3D_ERROR_GENERIC);
}

static const float Unknown_AECEE8 = 1.0f, Unknown_AECEEC = 1.0f, Unknown_AECEF0 = 1.0f, Unknown_AECEF4 = 0.96f, Unknown_AECEF8 = 0.96f, Unknown_AECEFC = 0.96f, Unknown_AECF00 = 0.95f, Unknown_AECF04 = 1.0f, Unknown_AECF08 = 1.0f, Unknown_AECF0C = 1.0f, Unknown_AECF10 = 0.95f, Unknown_AECF14 = 1.0f, Unknown_AECF18 = 0.975f, Unknown_AECF1C = 0.975f, Unknown_AECF20 = 0.95f, Unknown_AECF24 = 0.95f, Unknown_AECF28 = 0.0f, Unknown_AECF2C = 0.95f, Unknown_AECF30 = 0.0f;	// NAME 1: neutral (D10): the depth ranges, by client address
static const float Unknown110Far = 100000.0f, Unknown110Near = 20.0f;	// NAME 1 neutral [Unknown110Far, Unknown110Near]: the +0x110 scene's clip planes (client 0xAECF34 / 0xAECF38), the scene's role not shown
static const float BackdropFar = 150.0f, BackdropNear = 50.0f;	// NAME 2 builder [BackdropFar, BackdropNear]; was Unknown114Far / Unknown114Near: the +0x114 backdrop scene's clip planes (0xAECF3C / 0xAECF40)
static const float BridgeFar = 150.0f, BridgeNear = 1.0f;	// NAME 2 builder [BridgeFar, BridgeNear]: the bridge scene's clip planes (0xAECF44 / 0xAECF48)
// (the client's .rdata order 0xAECEE8-0xAECF48: VC6 writes file statics in declaration order)

float MainViewClass::Check_Visibility()
{
	PredictiveLODOptimizerClass::Clear();
	float znear, zfar;
	Camera->Get_Clip_Planes(znear, zfar);
	Camera->Set_Clip_Planes(Unknown110Near, Unknown110Far);
	BackdropScene->Visibility_Check(Camera);
	Camera->Set_Clip_Planes(BackdropNear, BackdropFar);
	StarScene->Visibility_Check(Camera);
	Camera->Set_Clip_Planes(znear, zfar);
	InterfaceScene->Visibility_Check(InterfaceCamera.Peek());
	WorldScene->Visibility_Check(WorldCamera);
	return(PredictiveLODOptimizerClass::Get_Total_Cost());
}















void MainViewClass::Get_Orbital_Clip_Planes(float *znear, float *zfar)
{
	FAIL_IF(!znear) {return;}
	FAIL_IF(!zfar) {return;}
	float half_width = tan(Camera->Get_Horizontal_FOV() * 0.5f);	// NAME 2 builder: the view plane's half width at distance 1
	float half_height = tan(Camera->Get_Vertical_FOV() * 0.5f);	// NAME 2 builder: its half height
	float scale = 1.0f / WWMath::Sqrt(half_height * half_height + half_width * half_width + 1.0f); *znear = scale * Orbitals->Get_Unknown50();	// NAME 2 builder: 1 / the corner ray's length
	float far_value = Orbitals->Unknown54; *zfar = far_value;
}

void MainViewClass::Render_Orbitals(float znear, float zfar)
{
	float old_near, old_far;
	Camera->Get_Clip_Planes(old_near, old_far);
	float zmin, zmax;
	Camera->Get_Depth_Range(&zmin, &zmax);
	if (Client->ViewMode == 0) {
		Camera->Set_Depth_Range(Unknown_AECF10, Unknown_AECF0C);
	} else if (Client->ViewMode == 1) {
		Camera->Set_Depth_Range(Unknown_AECEF4, Unknown_AECEF0);
	} else if (Client->ViewMode == 5) {
		Camera->Set_Depth_Range(Unknown_AECF18, Unknown_AECF14);
	}
	Camera->Set_Clip_Planes(znear, zfar);
	WW3D::Render(OrbitalScene, Camera);
	Camera->Set_Clip_Planes(old_near, old_far);
	Camera->Set_Depth_Range(zmin, zmax);
}

void MainViewClass::Render_Tint()
{
	float old_near, old_far;
	Camera->Get_Clip_Planes(old_near, old_far);
	float zmin, zmax;
	Camera->Get_Depth_Range(&zmin, &zmax);
	Camera->Set_Depth_Range(Unknown_AECEF8, Unknown_AECEF8);
	Camera->Set_Clip_Planes(0.0f, 1.0f);
	Render_Sea_Tint(SkyColor);
	Camera->Set_Clip_Planes(old_near, old_far);
	Camera->Set_Depth_Range(zmin, zmax);
}

void MainViewClass::Render_Backdrop()
{
	float old_near, old_far;
	Camera->Get_Clip_Planes(old_near, old_far);
	float zmin, zmax;
	Camera->Get_Depth_Range(&zmin, &zmax);
	SpaceClientClass *client = Get_Client();	// NAME 2 builder: the space client whose backdrop is tested
	if (!(client->Get_Mode() == 0 || (client->Get_Mode() == 1 && client->SwapBackdrop))) {
		if (Client->ViewMode != 1) {
			if (Client->ViewMode == 5) Camera->Set_Depth_Range(Unknown_AECF20, Unknown_AECF1C);
		} else Camera->Set_Depth_Range(Unknown_AECF00, Unknown_AECEFC);
	} else {
		Camera->Set_Depth_Range(Unknown_AECF08, Unknown_AECF04);
	}
	Camera->Set_Clip_Planes(Unknown110Near, Unknown110Far);
	WW3D::Render(BackdropScene, Camera);
	Camera->Set_Clip_Planes(old_near, old_far);
	Camera->Set_Depth_Range(zmin, zmax);
}

void MainViewClass::Render_Stars()
{
	if (RenderStars) {
		float old_near, old_far;
		Camera->Get_Clip_Planes(old_near, old_far);
		float zmin, zmax;
		Camera->Get_Depth_Range(&zmin, &zmax);
		Camera->Set_Depth_Range(Unknown_AECEE8, Unknown_AECEE8);
		Camera->Set_Clip_Planes(BackdropNear, BackdropFar);
		WW3D::Render(StarScene, Camera);
		Camera->Set_Clip_Planes(old_near, old_far);
		Camera->Set_Depth_Range(zmin, zmax);
	}
}

void MainViewClass::Render_Main_Scene(float znear, float zfar)
{
	float old_near, old_far;
	Camera->Get_Clip_Planes(old_near, old_far);
	float zmin, zmax;
	Camera->Get_Depth_Range(&zmin, &zmax);
	Camera->Set_Depth_Range(Unknown_AECF28, Unknown_AECF24);
	Camera->Set_Clip_Planes(znear, zfar);
	WW3D::Render(Scene, Camera);
	Camera->Set_Clip_Planes(old_near, old_far);
	Camera->Set_Depth_Range(zmin, zmax);
}

void MainViewClass::Render_Dazzles(float znear, float zfar)
{
	float old_near, old_far;
	Camera->Get_Clip_Planes(old_near, old_far);
	float zmin, zmax;
	Camera->Get_Depth_Range(&zmin, &zmax);
	Camera->Set_Depth_Range(Unknown_AECEEC, Unknown_AECEEC);
	Camera->Set_Clip_Planes(znear, zfar);
	DazzleLayer->Render(Camera);
	Camera->Set_Clip_Planes(old_near, old_far);
	Camera->Set_Depth_Range(zmin, zmax);
}

// 0x50D520: the bridge (+0x120, in the bridge's camera space), the base view's 2-D scene, the debug texts
// (exact: depth range 0xAECF30/0xAECF2C, Matrix3D rot copy + Rotate_Vector(rot, dir, &dir), Get_Client() on +0x05 / StarBudget)
void MainViewClass::Render_Overlays()
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	BridgeInterface *bridge = sclient->Bridge;
	if (bridge && bridge->Scene.Peek()) {
		CameraClass *camera = Camera;
		float old_near, old_far; camera->Get_Clip_Planes(old_near, old_far);
		float zmin, zmax; camera->Get_Depth_Range(&zmin, &zmax);
		Matrix3D tm = camera->Get_Transform();
		camera->Set_Depth_Range(Unknown_AECF30, Unknown_AECF2C);
		camera->Set_Clip_Planes(BridgeNear, BridgeFar);
		camera->Set_Transform(bridge->CameraTransform);	Matrix3D rot = tm;
		for (int i = 0; i < 4; i++) {
			LightClass *light = BridgeLights[i].Peek();
			*light = *OrbitalLights[i].Peek();
			Vector3 dir; light->Get_Spot_Direction(dir);
			Matrix3D::Rotate_Vector(rot, dir, &dir);	light->Set_Spot_Direction(dir);
		}
		BridgeScene->Set_Ambient_Light(Scene->Get_Ambient_Light());
		WW3D::Render(BridgeScene, camera, false, true, Vector3(0.0f, 0.0f, 0.0f));
		camera->Set_Transform(tm);
		camera->Set_Clip_Planes(old_near, old_far);
		camera->Set_Depth_Range(zmin, zmax);
	}
	((InterfaceSceneClass *)InterfaceScene)->Render_With_PIP_Scenes(InterfaceCamera);
	WW3D::Render(WorldScene, WorldCamera, false, false, Vector3(0.0f, 0.0f, 0.0f));
	if (Get_Client()->Unknown05) {
		sclient->Render_Audio_Info(0);
		Draw_Profile_Results();
		if (sclient->DebugPage == 1) {
			StringClass text;
			text.Format("PB=%d SB=%d LB=%d LOD=%d\n", PolyBudget, Get_Client()->StarBudget, LandPolyBudget, LandLOD);
			sclient->Text->Draw_Text(text, 0xFFFF0000);
		}
		sclient->Text->Render();
	}
	sclient->Text->Reset();
}












WW3DErrorType MainViewClass::Render_Initializing()
{
	WWPROFILE("MainView::Render_Initializing");
	WW3DErrorType error = WW3D::Begin_Render(false, true);
	if (error != WW3D_ERROR_OK) {
		return(error);
	}
	Render_Overlays();
	WW3D::End_Render(true);
	return(WW3D_ERROR_OK);
}




WW3DErrorType MainViewClass::Render_Gas_Giant_Mode(float znear, float zfar)
{
	WWPROFILE("MainView::Render_Gas_Giant_Mode");
	Update(Camera, false);
	WW3DErrorType error = WW3D::Begin_Render(false, true);
	if (error != WW3D_ERROR_OK) {
		return(error);
	}
	DazzleRenderObjClass::Set_Current_Dazzle_Layer(DazzleLayer);
	Check_Visibility(); float cost = PredictiveLODOptimizerClass::Get_Total_Cost();	// NAME 2 builder
	PredictiveLODOptimizerClass::Clear();
	float old_near, old_far;
	Camera->Get_Clip_Planes(old_near, old_far);
	float near2, far2;
	Get_Orbital_Clip_Planes(&near2, &far2);
	Camera->Set_Clip_Planes(near2, far2);
	OrbitalScene->Visibility_Check(Camera);
	Camera->Set_Clip_Planes(znear, zfar);
	Scene->Visibility_Check(Camera);
	Camera->Set_Clip_Planes(old_near, old_far);
	float budget = (float)PolyBudget - cost;
	if (budget <= 0.0f) budget = 0.0f;
	PredictiveLODOptimizerClass::Optimize_LODs(budget);
	Render_Orbitals(near2, far2);
	Render_Backdrop();
	Render_Main_Scene(znear, zfar);
	Render_Dazzles(near2, far2);
	Render_Overlays();
	WW3D::End_Render(true);
	return(WW3D_ERROR_OK);
}


WW3DErrorType MainViewClass::Render_Space_Mode(float znear, float zfar)
{
	WWPROFILE("MainView::Render_Space_Mode");
	Update(Camera, false);
	WW3DErrorType error = WW3D::Begin_Render(Get_Client()->SwapBackdrop, true);
	if (error != WW3D_ERROR_OK) {
		return(error);
	}
	DazzleRenderObjClass::Set_Current_Dazzle_Layer(DazzleLayer);
	Check_Visibility(); float cost = PredictiveLODOptimizerClass::Get_Total_Cost();	// NAME 2 builder
	PredictiveLODOptimizerClass::Clear();
	float old_near, old_far;
	Camera->Get_Clip_Planes(old_near, old_far);
	float near2, far2;
	Get_Orbital_Clip_Planes(&near2, &far2);
	Camera->Set_Clip_Planes(near2, far2);
	OrbitalScene->Visibility_Check(Camera);
	Camera->Set_Clip_Planes(znear, zfar);
	Scene->Visibility_Check(Camera);
	Camera->Set_Clip_Planes(old_near, old_far);
	float budget = (float)PolyBudget - cost;
	if (budget <= 0.0f) budget = 0.0f;
	PredictiveLODOptimizerClass::Optimize_LODs(budget);
	if (Get_Client()->SwapBackdrop) {
		Render_Stars();
		Render_Orbitals(near2, far2);
		Render_Backdrop();
	} else {
		Render_Backdrop();
		Render_Stars();
		Render_Orbitals(near2, far2);
	}
	Render_Main_Scene(znear, zfar);
	Render_Dazzles(near2, far2);
	Render_Overlays();
	WW3D::End_Render(true);
	return(WW3D_ERROR_OK);
}


WW3DErrorType MainViewClass::Render_Planet_Mode(float znear, float zfar)
{
	WWPROFILE("MainView::Render_Planet_Mode");
	Vector3 position = Camera->Get_Position();
	bool under = false;
	if (Land) {
		under = Land->Has_Sea() && Land->Get_Sea_Level() > position.Z;
		Update(Camera, under);
	}
	WW3DErrorType error = WW3D::Begin_Render(!Get_Client()->SwapBackdrop, true);
	if (error != WW3D_ERROR_OK) {
		return(error);
	}
	DazzleRenderObjClass::Set_Current_Dazzle_Layer(DazzleLayer);
	Check_Visibility(); float cost = PredictiveLODOptimizerClass::Get_Total_Cost();	// NAME 2 builder
	PredictiveLODOptimizerClass::Clear();
	float old_near, old_far;
	Camera->Get_Clip_Planes(old_near, old_far);
	float near2, far2;
	Get_Orbital_Clip_Planes(&near2, &far2);
	Camera->Set_Clip_Planes(near2, far2);
	OrbitalScene->Visibility_Check(Camera);
	Camera->Set_Clip_Planes(znear, zfar);
	Scene->Visibility_Check(Camera);
	Camera->Set_Clip_Planes(old_near, old_far);
	float budget = (float)LandPolyBudget - cost;
	if (budget <= 0.0f) budget = 0.0f;
	PredictiveLODOptimizerClass::Optimize_LODs(budget);
	if (Get_Client()->SwapBackdrop) {
		if (!under) {
			Render_Backdrop();
			Render_Stars();
			Render_Orbitals(near2, far2);
		}
	} else {
		if (SkyColor.Length2() < 0.3f && !under) { Render_Stars(); }
		Render_Orbitals(near2, far2);
		if (!under) {
			Render_Tint();
			Render_Backdrop();
		}
	}
	Render_Main_Scene(znear, zfar);
	Render_Dazzles(near2, far2);
	Render_Overlays();
	WW3D::End_Render(true);
	return(WW3D_ERROR_OK);
}
































































// the day / night colour: the value a quarter of the source's, plus a half (0x50EE60, out of line, no caller; Update 0x50F1B0 has no floor / ftol call, so it is not inlined there)
Vector3 Unknown_50EE60(const Vector3 &source)
{
	Vector3 hsv;
	RGB_To_HSV(hsv, source);
	hsv.Z = hsv.Z * 0.25f + 0.5f;
	Vector3 rgb;
	HSV_To_RGB(rgb, hsv);
	return(rgb);
}





















































































// The clock the sky runs on: ClientClass::Get_Server_Time (client.h), whose sum calls DurationClass::operator+ out of line (0x514B00, a member template instance: see the notes)



// 0x50F1B0
void MainViewClass::Update(CameraClass *camera, bool under)
{
	WWPROFILE("MainView::Update");
	SpaceClientClass *client = Get_Client();
	FAIL_IF(!client) return;
	DurationClass time = client->Get_Server_Time();	float hours = (float)time.Get();	hours *= 2.777778e-07f;	// NAME 2 builder [time 2, hours 2]
	if (Get_Client()->DebugMode) {
		float offset = Get_Client()->DebugHourOffset;	hours += offset;	// NAME 2 builder
	}
	if (!OrbitalsFrozen) {
		Orbitals->Update(camera, hours, Get_Client()->ViewMode == 1);
	}
	Vector3 sun = Orbitals->Unknown14;
	Vector3 sky = Orbitals->Unknown34;
	switch (Get_Client()->ViewMode) {
	case 0:
		{
			WWPROFILE("AdjustDayNight");
			const Vector3 &sundir = Orbitals->Unknown20;		// (the client takes it before the camera position: Orbitals in edi across Get_Position)
			((ENBSceneClass *)Scene)->Unknown_75F690(sundir, camera->Get_Position());
			Scene->Set_Ambient_Light(Orbitals->Unknown58);
			Scene->Set_Fog_Enable(false);
			if (Get_Client()->LightBackdrop) {
				BackdropScene->Set_Ambient_Light(Orbitals->Unknown58);
			} else {
				Vector3 ambient(0.5f, 0.5f, 0.5f);	BackdropScene->Set_Ambient_Light(ambient);	// NAME 2 builder
			}
			BackdropScene->Set_Fog_Color(sky);
			float fognear = Get_Client()->FogNear;
			float fogfar = Get_Client()->FogFar;
			if (fogfar - fognear > 10.0f) {
				Scene->Set_Fog_Enable(true);
				Scene->Set_Fog_Range(fognear, fogfar);
				Scene->Set_Fog_Color(sky);
			}
		}
		break;
	case 1:
		{
			if (under) {
				sun[0] *= SeaColor.X;
				sun[1] *= SeaColor.Y;
				sun[2] *= SeaColor.Z;
				sky.X *= SeaColor.X;
				sky.Y *= SeaColor.Y;
				sky.Z *= SeaColor.Z;
			}
			Vector3 ambient = sky + Orbitals->Unknown58;
			if (ambient.X > 1.0f) ambient.X = 1.0f;
			if (ambient.Y > 1.0f) ambient.Y = 1.0f;
			if (ambient.Z > 1.0f) ambient.Z = 1.0f;
			BackdropScene->Set_Ambient_Light(ambient);
			Scene->Set_Ambient_Light(ambient);
			Land->Update_Patches(*camera, LandLOD);
			SkyColor = sky;
			Lighting.SkyColor = ambient;
			bool valid = Orbitals->Unknown4C;	Lighting.Valid = valid;
			Lighting.SunAngle = Orbitals->SunAngle;
			Lighting.LightColor = sun;
			Lighting.SunDirection = Orbitals->Unknown20;
			Lighting.ShadowBias = Orbitals->ShadowBias;
			((ENBSceneClass *)Scene)->Unknown_75F700(sun * 0.5f);
			const LandLightingStruct &lighting = Lighting;

			static bool was_under = false;		// the client's 0xBE59E4
			if (Land->Has_Sea()) {
				if (was_under != under) {
					Land->Update_Lightmap_Full(lighting);
				} else {
					Land->Update_Lightmap_ManualThreaded(lighting);
				}
				was_under = under;
			} else {
				Land->Update_Lightmap_ManualThreaded(lighting);
			}
			Scene->Set_Fog_Color(SkyColor);
			BackdropScene->Set_Fog_Color(SkyColor);
			Scene->Set_Fog_Enable(true);
			if (under) {
				Scene->Set_Fog_Range(SeaFogRange.X, SeaFogRange.Y);
			} else {
				Scene->Set_Fog_Range(Get_Client()->FogNear, Get_Client()->FogFar);
			}
		}
		break;
	case 5:
		BackdropScene->Set_Fog_Color(sky);
		Scene->Set_Ambient_Light(Orbitals->Unknown58);
		if (Get_Client()->LightBackdrop) {
			BackdropScene->Set_Ambient_Light(Orbitals->Unknown58);
		} else {
			Vector3 ambient(0.5f, 0.5f, 0.5f);	BackdropScene->Set_Ambient_Light(ambient);	// NAME 2 builder
		}
		Scene->Set_Fog_Color(sky);
		Scene->Set_Fog_Enable(true);
		Scene->Set_Fog_Range(Get_Client()->FogNear, Get_Client()->FogFar);
		Debris->Update_Wind(hours * Wind);
		break;
	default:



































		G_ASSERT(0);
		break;
	}
	BackdropScene->Set_Fog_Enable(Get_Client()->Unknown10F9);
	BackdropScene->Set_Fog_Range(Get_Client()->BackdropFogNear, Get_Client()->BackdropFogFar);
	OrbitalLights[0]->Set_Diffuse(sun);
	sun = Orbitals->Unknown20;
	for (int i = 0; i < 4; i++) {
		Scene->Remove_Render_Object(OrbitalLights[i].Peek());
	}
	BackdropScene->Remove_Render_Object(BackdropLight.Peek());
	sun.Normalize();
	if (Get_Client()->ViewMode == 0) {
		Vector3 view = camera->Get_Transform().Get_Z_Vector();	// NAME 3 agree qwen+sonnet
		Vector4 fill = Orbitals->Get_Light_Color(4);
		if (fill.Length2() > 0.0001f) {
			Vector3 ambient_fill(fill.X, fill.Y, fill.Z);	Scene->Set_Ambient_Light(ambient_fill * fill.W);
		}
		for (int k = 0; k < 4; k++) {
			Vector4 color = Orbitals->Get_Light_Color(k);
			const Vector3 &light_offset = Orbitals->Get_Light_Offset(k);  // NAME 2 builder
			Vector3 offset;  // NAME 2 builder
			offset[0] = light_offset[0];
			offset[1] = light_offset[1];
			offset[2] = light_offset[2];
			Vector3 dir;
			switch (k) {
			case 0: dir = sun; break;
			case 1: dir = -sun; break;
			case 2: dir = view; break;
			case 3: dir = -view; break;
			}
			bool add = false;
			if (color[0] * color[0] + color[1] * color[1] +
					color[2] * color[2] + color[3] * color[3] > 0.0001f) {
				OrbitalLights[k]->Set_Diffuse(Vector3(color.X, color.Y, color.Z));
				OrbitalLights[k]->Set_Intensity(color.W);
				add = (k != 0);
			}
			dir.Normalize();
			if (offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2] > 0.0001f) {
				Vector3 side;		// the offset in the frame of dir and two perpendiculars
				Vector3::Cross_Product(Vector3(0.0f, 0.0f, 1.0f), dir, &side);
				if (side.Length2() < 0.0001f) {
					Vector3::Cross_Product(Vector3(0.0f, 1.0f, 1.0f), dir, &side);
				}
				side.Normalize();
				Vector3 up;
				Vector3::Cross_Product(dir, side, &up);
				up.Normalize();
				Matrix3D frame(dir, side, up, Vector3(0.0f, 0.0f, 0.0f));  // NAME 2 builder
				dir = dir + frame * offset;
				dir.Normalize();
			}
			OrbitalLights[k]->Set_Spot_Direction(-dir);
			if (add) {
				Scene->Add_Render_Object(OrbitalLights[k].Peek());
			}
		}
	} else {
		OrbitalLights[0]->Set_Spot_Direction(-sun);
	}
	if (Orbitals->Unknown4C) {
		Scene->Add_Render_Object(OrbitalLights[0].Peek());
		Vector3 shadow_dir = -Orbitals->Unknown20;	ProjectionManagerClass *projectors = ((ENBSceneClass *)Scene)->ProjectionManager;	projectors->Set_Shadow_Light_Direction(shadow_dir);
		((ENBSceneClass *)Scene)->Apply_Projectors(*Camera);
		if (Get_Client()->LightBackdrop) {
			Vector3 dir;		// one vector for both (the client: one slot, its X kept in st(0) across Get_Diffuse's null test)
			OrbitalLights[0]->Get_Spot_Direction(dir);
			BackdropLight->Set_Spot_Direction(dir);
			OrbitalLights[0]->Get_Diffuse(&dir);
			BackdropLight->Set_Diffuse(dir);
			BackdropScene->Add_Render_Object(BackdropLight.Peek());
		}
	}
}

#include "shared/auxdata/auxdata.h"
#include "shared/auxdata/delta_string.h"
#include "shared/auxdata/aux_buff.h"			// (Type_Name(int) for DeltaTemplate<int>; the buff family: the guard 0x514C40 numbers the Elements array, 0x514C90 its base, as ui_buff.cpp's)
#include "ui_chat_panel.h"	// ChatPanelInterface (SClient +0x127C): the main view's 0x512400 calls 0x563910, reads +0x118





// SpaceClientClass +0x12A4, as far as the main view's 0x512400 uses it (its G_ASSERT calls it 'targeting')
#include "targeting.h"	// (+0x10: 0x512400 clears it when TargetGameID's +0x70 is above 1)









// 0x5103F0 / 0x510420: the profile display's child and parent commands (out of address order, after 0x510440)
void MainViewClass::Profile_Child(int index)  // NAME 5 thunk probable [index 2]
{
	if (index > -1) ProfileIterator->Enter_Child(index);
}

void MainViewClass::Profile_Enter_Parent()
{
	ProfileIterator->Enter_Parent();
}

// 0xBFAE3C is WW3D::SyncTime (WW3D::Sync 0x918200 writes it): read inline through WW3D::Get_Sync_Time (ww3d.h above)
// Renegade's console.cpp profile display (Commando, CConsoleClass's profile text), as
// the client has it: SpaceClientClass's Unknown14EC == 3 shows it, every 250 ms rebuilt from the profile iterator (+0x1E8)
void MainViewClass::Draw_Profile_Results()
{
	static StringClass profile_string(1024, true);
	static StringClass working_string(255, true);
	if (Client->As_Space_Client()->DebugPage != 3) return;
	Client->As_Space_Client()->Text->Draw_Text(profile_string, 0xFF00FF00);
	// Only update every 1/4 second
	static unsigned int last_time = 0;
	if (WW3D::Get_Sync_Time() - last_time < 250) return;
	last_time = WW3D::Get_Sync_Time();
	profile_string = "";
	working_string = "";
	/*
	** Update the profile display
	*/
	const char *parent_name = ProfileIterator->Get_Current_Parent_Name();
	float parent_time = ProfileIterator->Get_Current_Parent_Total_Time();
	profile_string.Format("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\nPROFILE DATA for %s\n\n", parent_name);
	working_string.Format("   Name                      %%parent  %%total  ms/f   ms/call   calls/f\n\n");
	profile_string += working_string;
	int index = 0;
	float total_time = WWProfileManager::Get_Time_Since_Reset();
	int total_frames = WWProfileManager::Get_Frame_Count_Since_Reset();
	float missing_parent_time = parent_time;
	if ((total_frames > 0) && (total_time > 0.0f)) {
		float percent_of_parent;
		float percent_of_total;
		float ms_per_frame;
		float ms_per_call;
		int calls_per_frame;
		/*
		** Display stats for each child node
		*/
		for (ProfileIterator->First(); !ProfileIterator->Is_Done(); ProfileIterator->Next()) {
			int calls = ProfileIterator->Get_Current_Total_Calls();
			float time = ProfileIterator->Get_Current_Total_Time();
			const char *name = ProfileIterator->Get_Current_Name();
			missing_parent_time -= time;
			working_string.Format("%-2d %-25s", index, name);
			profile_string += working_string;
			percent_of_total = 100.0f * time / total_time;
			if (parent_time != 0.0f) {
				percent_of_parent = 100.0f * time / parent_time;
				working_string.Format(" %-6.2f   %-6.2f", percent_of_parent, percent_of_total);
			} else {
				percent_of_parent = 100.0f;
				working_string.Format("   --     %-6.2f", percent_of_total);
			}
			profile_string += working_string;
			ms_per_frame = 1000.0f * time / total_frames;
			working_string.Format("  %-6.2f", ms_per_frame);
			profile_string += working_string;
			if (calls > 0) {
				ms_per_call = 1000.0f * time / (float)calls;
				calls_per_frame = calls / total_frames;
				working_string.Format(" %-6.2f    %-4d (%4d)\n", ms_per_call, calls_per_frame, calls);
			} else {
				working_string.Format("   --       -- \n");
			}
			profile_string += working_string;
			index++;
		}
		/*
		** Display stats for the un-accounted time.
		*/
		if (parent_time > 0.0f) {
			percent_of_parent = 100.0f * missing_parent_time / parent_time;
			percent_of_total = 100.0f * missing_parent_time / total_time;
			ms_per_frame = 1000.0f * missing_parent_time / total_frames;
			working_string.Format("   %-25s %-6.2f   %-6.2f  %-6.2f\n", "MISSING TIME", percent_of_parent, percent_of_total, ms_per_frame);
			profile_string += working_string;
		}
	}
}


#include "..\..\ww3d2\dx8wrapper.h"
#include "..\..\ww3d2\dx8vertexbuffer.h"
#include "..\..\ww3d2\dx8indexbuffer.h"
#include "..\..\ww3d2\dx8fvf.h"
#include "..\..\ww3d2\vertmaterial.h"
#include "..\..\ww3d2\shader.h"
// 0x510D40: one corner local set per vertex gives the client's frame (four Vector3 temporaries took slots at the top of it; C1, run 2026-11-28-night)
// 0x510D40, the sea's tint over the whole screen in the colour arg (0x50CF70 passes +0x16C), no texture
void MainViewClass::Render_Sea_Tint(Vector3 &arg)
{
	Matrix4x4 view, proj;	// NAME 2 builder [view 3 agree, proj 2]: view agreed by qwen+sonnet
	Matrix4x4 identity(true);	// NAME 2 builder
	DX8Wrapper::Get_Transform(D3DTS_VIEW, view);
	DX8Wrapper::Get_Transform(D3DTS_PROJECTION, proj);
	ShaderClass shader = ShaderClass::_PresetAdditiveSolidShader;
	shader.Set_Depth_Compare(ShaderClass::PASS_ALWAYS);
	DX8Wrapper::Set_Shader(shader);
	VertexMaterialClass *vmtl = VertexMaterialClass::Get_Preset(VertexMaterialClass::PRELIT_DIFFUSE);
	DX8Wrapper::Set_Material(vmtl);
	REF_PTR_RELEASE(vmtl);
	DX8Wrapper::Set_Transform(D3DTS_WORLD, identity);
	DX8Wrapper::Set_Transform(D3DTS_VIEW, identity);
	DX8Wrapper::Set_Transform(D3DTS_PROJECTION, identity);
	unsigned color = DX8Wrapper::Convert_Color(arg, 0.0f);

	DynamicVBAccessClass vbaccess(BUFFER_TYPE_DYNAMIC_DX8, dynamic_fvf_type, 4);
	{
		DynamicVBAccessClass::WriteLockClass lock(&vbaccess);
		unsigned char *vb = (unsigned char *)lock.Get_Formatted_Vertex_Array();
		const FVFInfoClass &fvf = vbaccess.FVF_Info();
		Vector3 corner;
		corner.Set(1.0f, 1.0f, 1.0f);
		*(Vector3 *)(vb + fvf.Get_Location_Offset()) = corner;
		*(unsigned *)(vb + fvf.Get_Diffuse_Offset()) = color;
		vb += fvf.Get_FVF_Size();
		corner.Set(1.0f, -1.0f, 1.0f);
		*(Vector3 *)(vb + fvf.Get_Location_Offset()) = corner;
		*(unsigned *)(vb + fvf.Get_Diffuse_Offset()) = color;
		vb += fvf.Get_FVF_Size();
		corner.Set(-1.0f, -1.0f, 1.0f);
		*(Vector3 *)(vb + fvf.Get_Location_Offset()) = corner;
		*(unsigned *)(vb + fvf.Get_Diffuse_Offset()) = color;
		vb += fvf.Get_FVF_Size();
		corner.Set(-1.0f, 1.0f, 1.0f);
		*(Vector3 *)(vb + fvf.Get_Location_Offset()) = corner;
		*(unsigned *)(vb + fvf.Get_Diffuse_Offset()) = color;
	}
	DynamicIBAccessClass ibaccess(BUFFER_TYPE_DYNAMIC_DX8, 2 * 3);
	{
		DynamicIBAccessClass::WriteLockClass lock(&ibaccess);
		unsigned short *indices = lock.Get_Index_Array();
		*indices++ = 0;
		*indices++ = 2;
		*indices++ = 1;
		*indices++ = 0;
		*indices++ = 3;
		*indices = 2;
	}
	DX8Wrapper::Set_Vertex_Buffer(vbaccess);
	DX8Wrapper::Set_Index_Buffer(ibaccess, 0);
	DX8Wrapper::Draw_Triangles(0, 2, 0, 4);
	DX8Wrapper::Set_Transform(D3DTS_VIEW, view);
	DX8Wrapper::Set_Transform(D3DTS_PROJECTION, proj);
}



















































































































void MainViewClass::Set_Camera(CameraClass *camera)
{
	if (Camera) Camera->Release_Ref();
	Camera = camera;
	if (Camera) Camera->Add_Ref();
}


// 0x512400 (exact: every lookup one call through auxdata.h's finds with the field's name as a literal; the TargetGameID changed test through its changed find, as the client's [+0x70] above 1; Find_Object through the client local; the found fields read through DeltaTemplate's Get_Value(); both tails through 0x513630 inlined, its scanner through a local (the client's register at the no-target tail))
void MainViewClass::Update_Target()
{
	if (!Cpit || !Cpit->Scan) return;
	ClientObjectClass *current = Cpit->Scan->Object;
	unsigned current_id = current ? current->Get_Game_ID() : 0;
	SpaceClientClass *client = Client;
	if (!client) return;
	ClientObjectClass *avatar = client->Get_Avatar();
	if (!avatar || !avatar->AuxData) return;

	const DeltaTemplate<int> *target = Find_Valid<DeltaTemplate<int> >(avatar->AuxData, "TargetGameID");  // NAME 2 builder
	if (!target) return;

	const DeltaTemplate<int> *set = Find_Changed<DeltaTemplate<int> >(avatar->AuxData, "TargetGameID");  // NAME 2 builder: the changed TargetGameID field (a local: the client keeps its slot, frame 0x108)
	if (set && Client) {
		TargetSelectClass *targeting = Client->Targeting;
		if (targeting) {
			targeting->Unknown10 = false;
		} else {
			G_ASSERT(targeting);
		}
	}
	if (current_id == (unsigned)target->Get_Value()) return;
	const DeltaString *threat_data_assessment = Find_Valid<DeltaString>(avatar->AuxData, "TargetThreat");	// NAME 2 builder
	const DeltaString *threat_data_sound = Find_Valid<DeltaString>(avatar->AuxData, "TargetThreatSound");	// NAME 2 builder
	const DeltaTemplate<int> *threat_mob_level = Find_Valid<DeltaTemplate<int> >(avatar->AuxData, "TargetThreatLevel");	// NAME 2 builder









	G_ASSERT(threat_data_assessment);
	G_ASSERT(threat_data_sound);
	G_ASSERT(threat_mob_level);
	std::string assessment("");
	std::string sound("");
	int level = -1;
	if (threat_data_assessment) assessment = threat_data_assessment->Get();
	if (threat_data_sound) sound = threat_data_sound->Get();
	if (threat_mob_level) level = threat_mob_level->Get_Value();
	ClientObjectClass *co = client->Find_Object(target->Get_Value());	// NAME 2 builder: the targeted object
	if (!co) {
		client->ChatPanel->Unknown_563910(0, false);
		Set_Target(NULL, assessment, sound, -1);

		return;
	}
	if (co != Get_Target_Object() && client->ChatPanel.Peek()) {
		if (co->Is_PC()) {
			if (co->Get_Game_ID() != client->ChatPanel->Unknown118) client->ChatPanel->Unknown_563910(co->Get_Game_ID(), true);
		} else {
			client->ChatPanel->Unknown_563910(0, false);
		}
	}
	Set_Target(co, assessment, sound, level);
	// (both tails are 0x513630, the radar's and the scanner's target, inlined: the two calls after the finds' sites that put them out of line, as the client's)
}


































































































































void MainViewClass::Process()
{
	Update_Target();
	UIViewClass::Process();
	CameraEffects->Process();
}

// 0x512A00: every frame while the main view is current (SpaceClientClass::Do_Frame): inside local_interface_sort.cpp's sort,
// the radar from the +0x84 object, the PDA's +0xA8 object and the scene (as a SceneClass *: Create_Peek<SceneClass> 0x514960 and ~RefCountPtr<SceneClass> 0x514990 hit the thunk order, slots 0x40CE64 / 0x403012)
void MainViewClass::Update_Radar()
{
	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	PDAInterface *pda = sclient->PDAWindow;
	LocalInterfaceSort sort(this, 0);
	Radar->Unknown_7BCA70(GutterRadar, pda->Starmap->Get_Starmap_PIP(true), Create_Peek((SceneClass *)Get_Scene()));
}




















































































void MainViewClass::Screen_To_Normalized(int x, int y, float *fx, float *fy)
{
	int width, height, bits;
	bool windowed;
	WW3D::Get_Device_Resolution(width, height, bits, windowed);
	if (x < 0) x = 0; else if (x > width) x = width;
	if (y < 0) y = 0; else if (y > height) y = height;
	*fx = (float)x / width;
	*fy = (float)y / height;
}




























































// the picking candidates (0xBE71E0, 64 entries of 0x20 bytes), their count (0xBE79E0; the G_ASSERT's 'InfoCount')
// and qsort's comparators 0x7196C0 (by distance) and 0x719730 (by angle): another object's (unknown_7196c0.cpp)
#include "unknown_7196c0.h"




// slot +0x60: the object under the screen point (x, y in 0..1): the avatar's model first unless skip_avatar, then the
// objects within the camera's far distance and 5 degrees of the ray (the planets and stations, types 2 / 3 / 10,
// within their apparent size), the one nearest the ray that no nearer occluder covers
ClientObjectClass *MainViewClass::Get_Object_At(float x, float y, bool skip_avatar, int arg4)
{
	if (!skip_avatar) {
		LayerClass layer(Scene, Camera, false, false, Vector3(0.0f, 0.0f, 0.0f));
		ClientObjectClass *avatar = Client->Get_Avatar();
		if (avatar) { RenderObjClass *model = avatar->RenderObject;
			if (Intersection.Intersect_Screen_Point_RenderObject(x, y, layer, model, NULL)) return(avatar);
		}
		skip_avatar = true;
	}
	Matrix3D tm = Camera->Get_Transform();
	Vector3 eye = Camera->Get_Position();
	Vector2 plane_min, plane_max;	CameraClass *camera = Camera;
	camera->Get_View_Plane(plane_min, plane_max);
	const ViewportClass &viewport = camera->Get_Viewport();
	Vector3 v;  // NAME 2 builder: screen point on the camera's view plane
	v.X = (float)(((viewport.Min.X - x) + 0.5) * (plane_max.X - plane_min.X) * -1.0);
	v.Y = (float)(((y - 0.5) - viewport.Min.Y) * (plane_max[1] - plane_min[1]) * -1.0);
	v.Z = -1.0f;
	Vector3 ray;
	Matrix3D::Rotate_Vector(tm, v, &ray);
	const float ray_length2 = ray.Length2();  // NAME 2 builder: squared length of the rotated picking ray
	if (ray_length2 != 0.0f) {
		const float inv_length = WWMath::Inv_Sqrt(ray.Length2());  // NAME 2 builder: ray normalization scale
		ray *= inv_length;
	}
	const float ray_x = ray.X;  // NAME 2 builder: the normalized ray's X component
	float far2 = Camera->Get_Depth();
	far2 = far2 * far2;
	float oolen_o = 0.0f, oolen_g = 0.0f; InfoCount = 0;
	HashNodeClass<ClientObjectClass *> *node = Client->ObjectList.First_Valid();
	while (node && node->Next()) {
		ClientObjectClass *object = node->Get_Record();
		switch (object->Type) {
		case OBJECT_TYPE_NPC:
			if (skip_avatar && object->Get_Game_ID() == Get_Client()->Get_Avatar_ID()) break;
			goto gen;
		case OBJECT_TYPE_CAPITAL: case OBJECT_TYPE_PLANET: case OBJECT_TYPE_NEBULA:
			{
				Vector3 dir = object->Get_World_Position() - eye;	// NAME 2 builder
				float dist2 = dir.X * dir.X + dir.Y * dir.Y + dir.Z * dir.Z;
				oolen_o = WWMath::Inv_Sqrt(dist2);
				dir *= oolen_o;
				float cos;
				if (dist2 <= far2 &&
						(cos = ray_x * dir.X + ray.Y * dir.Y + ray.Z * dir.Z) >= 0.7071067811865) {
					float radius = object->Get_Radius();
					double size = sqrt(dist2 - radius * radius) * oolen_o;
					if (size > 0.9999880590209) break;
					float limit = (size < 0.9961946980917) ? size : 0.9961946980917;
					if (limit > cos) break;
					PickInfoStruct &info = Info[InfoCount];
					info.CosSize = (float)size; info.Dir = dir; info.Dist2 = dist2; info.Cos = cos; info.Object = object; info.Occluder = true;
					if (++InfoCount == 64) goto sort;
				}
			}
			break;
		case OBJECT_TYPE_UNKNOWN_5: case OBJECT_TYPE_UNKNOWN_6: case OBJECT_TYPE_UNKNOWN_7: case OBJECT_TYPE_LIGHT: case OBJECT_TYPE_MISSILE:
			break;
		default: gen:
			{
				Vector3 dir = object->Get_World_Position() - eye;	// NAME 2 builder
				float dist2 = dir.X * dir.X + dir.Y * dir.Y + dir.Z * dir.Z;
				oolen_g = WWMath::Inv_Sqrt(dist2);
				dir *= oolen_g;
				float cos;
				if (dist2 <= far2 &&
						(cos = ray_x * dir.X + ray.Y * dir.Y + ray.Z * dir.Z) >= 0.9961946980917 &&
						object->Get_Radius() * oolen_g >= 0.004886902454025) {
					PickInfoStruct &info = Info[InfoCount];
					info.Dir = dir; info.Dist2 = dist2; info.Cos = cos; info.CosSize = -1.0f; info.Object = object; info.Occluder = false;
					if (++InfoCount == 64) goto sort;
				}
			}
			break;
		}


		node = node->Next();
	}
sort:
	int by_distance[64];
	int by_angle[64];
	for (int i = 0; i < InfoCount; i++) {
		by_distance[i] = i;
		by_angle[i] = i;
	}
	qsort(by_distance, InfoCount, sizeof(int), Compare_Distance);
	qsort(by_angle, InfoCount, sizeof(int), Compare_Angle);
	for (int k = 0; k < InfoCount; k++) {
		int index = by_angle[k];
		int cam_dist_idx = 0;
		while (by_distance[cam_dist_idx] != index) {
			G_ASSERT(cam_dist_idx < InfoCount);
			cam_dist_idx++;
		}
		bool occluded = false;
		for (cam_dist_idx++; cam_dist_idx < InfoCount && !occluded; cam_dist_idx++) {
			int o = by_distance[cam_dist_idx];
			if (Info[o].Occluder) {
				float cos_occluder_size = Info[o].CosSize;
				float cos_size = Info[index].CosSize;




				G_ASSERT(cos_occluder_size > 0.0f);
				if ((cos_size <= 0.0f || cos_occluder_size <= cos_size) && cos_occluder_size < Vector3::Dot_Product(Info[index].Dir, Info[o].Dir)) {
					occluded = true;
				}
			}
		}
		if (!occluded) {
			return(Info[index].Object);
		}
	}
	return(NULL);
}



// 0x513540: the backdrop model (SERVER_PARAMETERS 66's BackdropBaseAsset; below 0 the view mode's own) to +0x1DC
void MainViewClass::Set_Backdrop(int base_asset)
{
	if (base_asset < 0) {
		int mode = Client->ViewMode;
		if (mode == 1) {
			base_asset = 1020;
		} else if (mode == 0) {
			base_asset = 309;
		} else if (mode == 5) {
			base_asset = 1141;
		}
	}

	RenderObjClass *model = ClientObjectClass::Create_Base_Asset_Model(base_asset, Client, 1.0f, Vector3(0.0f, 0.0f, 0.0f));	// NAME 2 builder [model 2]: the backdrop's model
	BackInterface->Unknown_88(model);
	model->Release_Ref();
}

void MainViewClass::Set_Skybox(RenderObjClass *skybox) { BackInterface->Unknown_8C(skybox); }

void MainViewClass::Set_Target(ClientObjectClass *target, const std::string &assessment, const std::string &sound, int level)
{
	if (Radar) Radar->Set_Target(target);
	if (Cpit) { ScannerInterface *scan = Cpit->Scan; scan->Unknown_60E540(target, assessment, sound, level); }	// NAME 2 builder: the cockpit's scanner (a local: the client's register at 0x512400's no-object tail)
}

ScannerInterface *MainViewClass::Scanner()
{
	return(Cpit ? Cpit->Scan : NULL);
}

ClientObjectClass *MainViewClass::Get_Target_Object()
{
	ScannerInterface *scan = Scanner(); return(scan ? scan->Object : NULL);	// NAME 2 builder [scan 2]: the cockpit scanner
}


















// 0x513700: the sector's stars and orbital%04d.ini (cpacket.cpp: SERVER_PARAMETERS 66)
void MainViewClass::Load_Sector_Sky(unsigned sector)
{
	Sector = sector;
	StarField->Init(sector);
	Orbitals->Unknown_4F3310();
	char filename[100];
	sprintf(filename, "orbital%04d.ini", sector);
	INIClass ini(filename);
	if (ini.Is_Loaded()) {
		Orbitals->Load_Orbitals(ini);
	}
}

// 0x5137F0: the land of sector `sector` (cpacket.cpp: SERVER_PARAMETERS 66 in view mode 1): land%04d.ini through
// LandClass::Create_Land into the scene, the sea fog and colour from its [GENERAL], and the decorations from land%04d.dcb, or
// made from decoration.ini when the .dcb has none
void MainViewClass::Load_Land(unsigned sector)
{
	FAIL_IF(Land!=NULL) {return;}
	char filename[100];
	sprintf(filename, "land%04d.ini", sector);


	SpaceClientClass *sclient = Client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)

	FAIL_IF(!sclient) {return;}
	Land = LandClass::Create_Land(filename, sclient->Get_Unknown1320());	// (the flag through SpaceClientClass's inline accessor: its result takes the frame slot the client has, 0x9C)
	FAIL_IF(NULL==Land) {return;}
	Scene->Add_Render_Object(Land);
	INIClass ini(filename);
	SeaFogRange.X = ini.Get_Float("GENERAL", "SEAFOGNEAR", 100.0f);
	SeaFogRange.Y = ini.Get_Float("GENERAL", "SEAFOGFAR", 3000.0f);
	SeaColor.X = ini.Get_Float("GENERAL", "SEACOLORR", 1.0f);
	SeaColor.Y = ini.Get_Float("GENERAL", "SEACOLORG", 1.0f);
	SeaColor.Z = ini.Get_Float("GENERAL", "SEACOLORB", 1.0f);
	std::vector<std::string> names;
	std::vector<DecorationInfoStruct> decorations;  // NAME 2 builder
	sprintf(filename, "land%04d.dcb", sector);
	Land->Load_Decorations(names, decorations, filename);
	if (names.size() != 0 && decorations.size() != 0) {
		Land->Build_Decorations(names, decorations);
	} else {
		Land->Generate_Decorations(sector);
	}
}

// 0x513B90: the sector's wind from gas%04d.ini (cpacket.cpp: SERVER_PARAMETERS 66, view mode 5), per hour
void MainViewClass::Load_Wind(unsigned sector)
{
	char filename[100];
	sprintf(filename, "gas%04d.ini", sector);
	INIClass ini(filename);
	Wind.X = ini.Get_Float("GENERAL", "WINDX", 0.0f);
	Wind.Y = ini.Get_Float("GENERAL", "WINDY", 0.0f);
	Wind.Z = ini.Get_Float("GENERAL", "WINDZ", 0.0f);
	Wind *= 3600.0f;
}
void MainViewClass::Set_Debris_Mode(unsigned int mode) { Debris->Set_Mode(mode); }
unsigned int MainViewClass::Get_Debris_Mode() { return(Debris->Mode); }
void MainViewClass::Set_Debris_Density(float value) { Debris->Set_Density(value); }

float MainViewClass::Get_Debris_Density() { return(true ? Debris->Unknown_53E0B0() : 0.0f); }	// the float getters tail-jump (jmp) as the client only through a ternary; plain gives call / ret (workflow.md 3.9 ro_proxy.cpp)
float MainViewClass::Get_Debris_Spacing() { return(true ? Debris->Get_Spacing() : 0.0f); }
void MainViewClass::Set_Debris_Spacing(float arg) { Debris->Set_Spacing(arg); }
float MainViewClass::Get_Debris_Size() { return(true ? Debris->Get_Size() : 0.0f); }
void MainViewClass::Set_Debris_Size(float arg) { Debris->Set_Size(arg); }
void MainViewClass::Get_Debris_Color(Vector3 &arg) { Debris->Get_Color(arg); }
void MainViewClass::Set_Debris_Color(const Vector3 &arg) { Debris->Set_Color(arg); }
float MainViewClass::Get_Debris_Alpha() { return(true ? Debris->Get_Alpha() : 0.0f); }
void MainViewClass::Set_Debris_Alpha(float arg) { Debris->Set_Alpha(arg); }
float MainViewClass::Get_Debris_Min_Dist() { return(true ? Debris->Get_Min_Dist() : 0.0f); }
void MainViewClass::Set_Debris_Min_Dist(float arg) { Debris->Set_Min_Dist(arg); }
float MainViewClass::Get_Debris_Max_Dist() { return(true ? Debris->Get_Max_Dist() : 0.0f); }
void MainViewClass::Set_Debris_Max_Dist(float arg) { Debris->Set_Max_Dist(arg); }
void MainViewClass::Dump(FileClass *file, int indent) {}
void MainViewClass::Unknown_513F80(int arg) {}
void MainViewClass::Unknown_513FA0() {}

void MainViewClass::Remove_Land()
{
	if (Land) {
		Scene->Remove_Render_Object(Land);
		REF_PTR_RELEASE(Land);
	}
}









































































































// 0x514010: the view mode changed (SpaceClientClass 0x745F30): between the space modes 0, 1 and 5 the +0x10C scene is emptied
// (+0x138 paused around it when its +0x7C is set); then each mode's off and on (cockpit, +0x138, mode 1's camera and land)
// (0x514010 exact: separate case 0 and case 5 bodies with break, case 1 ending in return; VC6 tail-merges case 0 into case 5 before canonical EXIT 0x51410c and places case 1 after it)
void MainViewClass::On_View_Mode_Changed(int oldmode, int newmode)
{
	if ((oldmode == 5 || oldmode == 0 || oldmode == 1) && (newmode == 5 || newmode == 0 || newmode == 1)) {
		bool on = Debris->Active;
		if (on) Debris->Deactivate();
		Scene->Remove_All_Render_Objects();
		if (on) Debris->Activate();
	}
	Client->Reload_Avatars();
	if (oldmode == newmode) return;
	G_ASSERT(Get_Client()->Get_Mode() == newmode);
	switch (oldmode) {
		case 0:
		case 5:
			Cpit->Deactivate();
			Debris->Deactivate();
			break;
		case 1:
			Cpit->Deactivate();
			Camera->Set_Depth_Range(0.0f, 1.0f);
			break;
	}
	switch (newmode) {
		case 0:
			Cpit->Activate();
			Debris->Activate();
			break;
		case 5:
			Cpit->Activate();
			Debris->Activate();
			break;
		case 1:
			Cpit->Activate();
			Debris->Deactivate();
			if (Land) Scene->Add_Render_Object(Land);
			return;
	}
}



void MainViewClass::Activate_Interfaces()
{
	Cpit->Activate();
	((DialogBoxInterface *)Buffs)->Activate();
	((DialogBoxInterface *)Group)->Activate();
}

void MainViewClass::Deactivate_Interfaces()
{
	Cpit->Deactivate();
	((DialogBoxInterface *)Buffs)->Deactivate();
	((DialogBoxInterface *)Group)->Deactivate();
}

void MainViewClass::Close_Interfaces()
{
	Cpit->Deactivate();
	((DialogBoxInterface *)Buffs)->Deactivate();
	((DialogBoxInterface *)Group)->Deactivate();
	PlayerTrade->Deactivate();
}

























void MainViewClass::Add_Object(ClientObjectClass *object)
{
	if (object == NULL) {


		G_ASSERT(object);
		return;
	}
	RenderObjClass *model = object->RenderObject;
	if (model) {
		model->Set_User_Data(object);
		if (!object->Is_Attachment()) model->Add(Get_Scene());
		model->Set_Transform(Matrix3D(true));
	}
}

void MainViewClass::Remove_Object(ClientObjectClass *object)
{
	if (object == NULL) {






		G_ASSERT(object);
		return;
	}
	if (object->RenderObject && !object->Is_Attachment()) object->RenderObject->Remove();
}

int MainViewClass::Get_Shortcut_Interface()
{
	return(Cpit ? (int)Cpit->UnknownDC : 0);
}

SimpleSceneClass *MainViewClass::Get_Scene()
{
	return(Scene);
}

void MainViewClass::Set_Land_Dirty()
{
	if (Land) Land->Set_Dirty();
}

void MainViewClass::Load_Graphics_Options()
{
	bool graphics_default = OptionManagerClass::Instance->Get_Bool("Graphics_Default");
	float gamma = OptionManagerClass::Instance->Get_Float("Graphics_Gamma");
	float land_poly = OptionManagerClass::Instance->Get_Float("Graphics_Land_Poly");
	float land_detail = OptionManagerClass::Instance->Get_Float("Graphics_Land_Detail");
	float space_poly = OptionManagerClass::Instance->Get_Float("Graphics_Space_Poly");
	float texture_size = OptionManagerClass::Instance->Get_Float("Graphics_Texture_Size");
	DefaultChanged = false;
	GraphicsChanged = false;
	if (graphics_default != GraphicsDefault) {
		GraphicsDefault = graphics_default;
		DefaultChanged = true;
	}
	if (WWMath::Fabs(gamma - GraphicsGamma) > 1.0f) {
		GraphicsChanged = true;
		GraphicsGamma = gamma;
	}
	if (WWMath::Fabs(land_poly - GraphicsLandPoly) > 1.0f) {
		GraphicsChanged = true;
		GraphicsLandPoly = land_poly;
	}
	if (WWMath::Fabs(land_detail - GraphicsLandDetail) > 1.0f) {
		GraphicsChanged = true;
		GraphicsLandDetail = land_detail;
	}
	if (WWMath::Fabs(space_poly - GraphicsSpacePoly) > 1.0f) {
		GraphicsChanged = true;
		GraphicsSpacePoly = space_poly;
	}
	if (WWMath::Fabs(texture_size - GraphicsTextureSize) > 1.0f) {
		GraphicsTextureSize = texture_size;
		GraphicsChanged = true;
	}
	Sound3DClass::_DopplerEnabled = OptionManagerClass::Instance->Get_Bool("Doppler_Enabled");
}

// 0x5146A0: reloads the Graphics_* options, marks both flags dirty and applies them
void MainViewClass::Reload_Graphics_Options()
{
	Load_Graphics_Options();
	GraphicsChanged = true;
	DefaultChanged = true;
	Update_Settings();
}

// 0x5146D0
// 0x5146D0: with 'Graphics_Default' the client's own options and a gamma of 1.2, else the Graphics_* sliders (percent)
// scaled to the budgets; each clamped, then WW3D's gamma and texture reduction when either changed
void MainViewClass::Update_Settings()
{
	bool defaults = false;
	bool sliders = false;
	if (DefaultChanged) {
		if (!GraphicsDefault) goto use_sliders;
		Gamma = 1.2f;
		defaults = true;
		LandPolyBudget = Client->LandPolyBudget;
		LandLOD = Client->LandLOD;
		PolyBudget = Client->PolyBudget;
		TextureReduction = Client->TextureReduction;
	} else if (!GraphicsDefault && GraphicsChanged) {
use_sliders:
		Gamma = 1.0f + (GraphicsGamma / 100.0f) * (3.0f - 1.0f);
		sliders = true;
		LandPolyBudget = (int)(8000.0f + (GraphicsLandPoly / 100.0f) * (40000.0f - 8000.0f));
		LandLOD = (int)((GraphicsLandDetail / 100.0f) * 8.0f);
		PolyBudget = (int)(8000.0f + (GraphicsSpacePoly / 100.0f) * (40000.0f - 8000.0f));
		TextureReduction = (int)(((100.0f - GraphicsTextureSize) / 100.0f) * 3.0f);
	}
	float gamma = WWMath::Clamp(Gamma, 1.0f, 3.0f);
	Gamma = gamma;
	LandPolyBudget = WWMath::Clamp_Int(LandPolyBudget, 8000, 40000);
	LandLOD = WWMath::Clamp_Int(LandLOD, 0, 7);
	PolyBudget = WWMath::Clamp_Int(PolyBudget, 8000, 40000);
	TextureReduction = WWMath::Clamp_Int(TextureReduction, 0, 3);
	if (defaults || sliders) {
		WW3D::Set_Gamma(gamma, 0.0f, 1.0f, true);
		Set_Land_Dirty();
		WW3D::Set_Texture_Reduction(TextureReduction);
	}
}

void MainViewClass::On_Focus(bool arg)  // NAME 5 thunk confirmed [arg 1]
{
	if (Radar) Radar->Clear_Paths(arg);
}

/*
**	Notes (LD3, 2026-10-28)
**
**	mainview.cpp is the main view (MainViewClass, sclient.h; constructor 0x50B360, client 0x50B2C0-0x5146xx,
**	97 functions, appfile.py show app\client\mainview.cpp). The zone loader 0x5137F0 sits on the
**	client's FAIL_IF lines 1974 / 1981 / 1983 (the lines above are left empty for the functions not yet rebuilt), with its
**	neighbour 0x513B90 (gas%04d.ini's wind) after it, and 0x513700 (the stars, orbital%04d.ini) before it (HN2:
**	clienttest's fake main view carries a StarField and an OrbitalManagerClass for it).
**	Client->On_Focus() is ClientClass's slot +0x18 (0 in the base, 0x7268E0); SpaceClientClass's override returns the
**	SpaceClientClass ('!sclient'). Its +0x1320 byte is LandClass::Create_Land's flag.
**
**	MV1 (2026-10-28): the class's layout from the constructor 0x50B360 (its stores in member order before the
**	table, sclient.h), the destructor 0x50B950, the table 0xAECF78 (34 slots: +0x5C..+0x84 are the main view's own;
**	+0x1C..+0x54 are the base's inline slots, whose copies the linker took from this object: 0x50B680-0x50B7E0;
**	the base's own table is 0xAF9854, 0x65B810's). Add_Object 0x514270 / Remove_Object 0x514390: the model's
**	Set_User_Data, Add to the scene slot +0x64 returns (the +0x10C scene) unless the object's 0x6F5D90 says
**	otherwise, an identity transform; Remove only in the same case. The constructor is not exact (scheduling)
**	(attempts.csv 0x50B360). All the functions clienttest drives are rebuilt (HN2, MV2).
**	
**	S2 (run 2026-11-18): the CRT table ends this object with 0x514B30 (entry 148), <string>'s guard batched with
**	the Elements array's numbering 0x514C40 (149) and the base array's 0x514C90 (150), as ui_buff.cpp's
**	object: so this file includes aux_buff.h (on aux_roots.h's line). MenuViewClass (0x514CC0-
**	0x514F80, closed by the plain guard 0x514F60, entry 151) is an object of its own: unknown_514cc0.cpp.
**
**	BG7 (run 2026-11-19), Update 0x50F1B0 (0.37 -> 0.87, frame 0xCC as the client's): DurationClass::operator+
**	0x514B00 is out of line because the clock sits two inline layers deep (Unknown_Time -> Get_Server_Time; one
**	layer, a client.h accessor, an operator+ over operator+=, a member template or auto_inline all inline it);
**	duration.h declares it for every file (its __DURATION_SUM guard, once defined on this file's line 2 for
**	aux_roots.cpp's pad, is gone: H2, run 2026-12-06). The light offset is rotated by a Matrix3D(dir, side, up, 0) (the client's 48-byte
**	slot at the frame's top, row 2 spilled at -0x1C, pos dead) after crosses written through Cross_Product(a, b, &r);
**	the fill colour is a Vector4 copy (Length2, scaled as a Vector3); one vector carries the spot direction and the
**	diffuse at the end; every flag read goes through Get_Client() (eax / cl as the client, +0.05). Then 0.95: the sky
**	colour as one Vector3 copy, the sun direction bound to a reference before the camera position (Orbitals in edi
**	across Get_Position: the register choices of the whole function follow), fognear read first, the projector
**	manager in a local, the debug hour offset in a local (loaded before the stored hours).
**	N7 (run 2026-12-05): 0x514B00 sits among this object's template instances at its end (Create_Peek / Create_NEW /
**	RefCountPtr dtors before it, Find<> after, in first-use order: Init, Update, 0x512400), where our link puts the plain
**	inline operator+ right after Update (as the client does += 0x510BE0 after 0x510440): evidence that the client's
**	operator+ is a template instance (a DurationTemplateClass member or a function template). As a template member
**	(in or out of the class, over +=) VC6 still inlines it in place; with the two layers it is out of line but res 12.
**	N17 (run 2026-12-05): the two file-static clock layers (D302 devices) are gone. Depth is not the cut
**	(#pragma inline_depth(255) over them changed nothing): the nested budget is, and it cuts a sum whose
**	body holds an inline call of its own. ClientClass::Get_Time / Get_Server_Time (client.h, the value-returning
**	clock layer ui_scan.cpp's 0x60E6A0 also wants) with DurationClass's operator+ written over operator+= as a
**	member template: res 4 as before, the copy placed among the template instances at the object's end, as the
**	client's. Inlined (res 70) at one layer, flat, or with a plain sum; a plain operator+ over += or a forwarding
**	wrapper is cut too but lands after Update (a plain inline); the template base's operator+ over += gives res 7.
**	Render_Sea_Tint's shader is _PresetAdditiveSolidShader (0x511256 reads 0xC01134: its initialiser 0x93B300 writes
**	0x84433), so the sea's tint adds to the scene instead of covering it (run 2026-11-21 PRESET).
*/
