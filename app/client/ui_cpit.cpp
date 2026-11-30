// Earth & Beyond client (reconstruction): app\Client\ui_cpit.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include "ui_cpit.h"
#include "ui_scan.h"	// ScannerInterface (0x60D800): +0x88 is UIMFDClass's watched Object (ObjectWatchClass at +0x84)
#include "client.h"
#include "..\packets\pkaction.h"
#include "..\packets\pkskillstringrq.h"
#include "..\packets\pkturn.h"
#include "..\packets\pktilt.h"
#include "..\packets\pkmove.h"
#include "..\packets\pkwarpindex.h"
#include "..\packets\pkincapacitancerequest.h"
#include "..\audio\soundlib.h"
#include "rendobj.h"
#include "matinfo.h"
#include "option.h"
#include "..\shared\auxdata\auxdata.h"
#include "aux_roots.h"				// (after auxdata.h: its Type_Name(int *) for kv_pair.h, C2665 without)
#include "..\shared\g_assert.h"
#include "control_keys_manager.h"
#include "fontmanager.h"	// FontSys, FontManagerClass (0xBE67C4) and fontdatabase.h's FontStringFilesClass (0xBE67BC)
#include "ui_power.h"		// UIPowerClass (+0xD0)
#include "ui_cpit_inv.h"	// UICpitInvClass (+0xC8 / +0xCC)
#include "..\shared\auxdata\delta_numbering.h"
#include "..\shared\auth_product.h"









extern FontManagerClass *TheFontManager;	// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: neutral (D10)

// The asset manager (*0xBFAEE0)
#include "assetmgr.h"	// WW3DAssetManager: 0xBFAEE0 is WW3DAssetManager::TheInstance (its constructor 0x91C2C0 stores it)






void Unknown_496730(RenderObjClass *robj, int a, bool b);	// 0x496730 (ro_funcs.cpp, cdecl; the constructor passes the gutter, 0x20, 0)  // NAME 3 agree qwen+sonnet [robj, a 1 neutral, b 1 neutral]: what the constructor passes
#include "gadget.h"	// GadgetClass::Destroy 0x65EED0 (the destructor)
// 0x65EFB0 is GadgetClass::Set_Tooltip (variadic as gadget.h declares it)

// local_interface_sort.cpp's sort object (8 bytes; view.cpp, mainview.cpp and ui_line_display.cpp declare it too)
#include "local_interface_sort.h"	// InterfaceSortClass (0x6E0E80-0x6E18B0) and the windows' scope 0x541980




































































// 0x57D6C0 (also the view's 0x6B58A0): the avatar's LockSpeed / LockOrient, where it has them
// (the five dead Children.size() reads after the LockSpeed find spend the inline budget: its Cast 0x584FF0 called out of line, LockOrient's inlined, as the client's; D272)
void Get_Lock_States(SpaceClientClass *sclient, bool *lock_speed, bool *lock_orient)
{
	if (!sclient) {
		// (no client, no avatar to ask)






		G_ASSERT(sclient);
		return;
	}
	ClientObjectClass *avatar = sclient->Get_Avatar();	// NAME 3 agree qwen+sonnet
	if (avatar && avatar->AuxData) {
		{
			AuxDataName name("LockSpeed");
			DeltaTemplateClass<bool> *t = Unknown_Find_Set_Field<DeltaTemplateClass<bool> >((DeltaContainer *)avatar->AuxData, name);
			if (t) *lock_speed = t->Value; ((DeltaContainer *)avatar->AuxData)->Children.size(); ((DeltaContainer *)avatar->AuxData)->Children.size(); ((DeltaContainer *)avatar->AuxData)->Children.size(); ((DeltaContainer *)avatar->AuxData)->Children.size(); ((DeltaContainer *)avatar->AuxData)->Children.size();
		}
		{
			AuxDataName name("LockOrient");
			DeltaTemplateClass<bool> *t = Unknown_Find_Set_Field<DeltaTemplateClass<bool> >((DeltaContainer *)avatar->AuxData, name);
			if (t) *lock_orient = t->Value;
		}
	}
}

// The cockpit's five buttons: gd_text_editor.cpp's object (the turn buttons), gd_uiback.cpp's (the thrust buttons), and acticon.cpp's warp button
#include "unknown_671300.h"
#include "gd_uiback.h"
#include "acticon.h"	// WarpButtonClass: the warp button (0x676000; 'WARP', 'WARP_BAR'; Set_State 0x676190: 5, 0 when incapacitated, else 0, 0)


















































// gadget.cpp's and view.cpp's gadgets the set-up makes, as far as it makes them
#include "viewbttn.h"	// ViewButtonClass, 0x6B56A0: viewbttn.cpp's gadget (+0xAC)
class CockpitCameraGadgetClass : public GadgetClass { public: CockpitCameraGadgetClass(int x, int y, int width, int height, LineDisplayClientClass *client); virtual bool Is_Over(float x, float y); char Unknown30[0x50 - 0x30]; };	// 0x50A850 (0x50 bytes): ctrngadg.h's, as far as the set-up makes it (that header's gadget.h clashes with this file's GadgetClass)  // NAME 3 agree qwen+sonnet [CockpitCameraGadgetClass, Is_Over 2 d24, Unknown30 2 d24]; was CtrnGadgetClass: ctrngadg.h's (D24 class-from-file)

RefCountPtr<RenderObjClass> Unknown_497300(RenderObjClass *robj);	// 0x497300 (cdecl, ro_funcs.cpp's neighbourhood)  // NAME 3 agree qwen+sonnet [robj]: neutral

// 0x57D830
CockpitInterface::CockpitInterface(MainViewClass *view, const LayerClass &layer) :
	Unknown5BB320Class(new UIMeshClass("TSI01A", true), view, layer),
	ViewButton(NULL),
	WarpButton(NULL),
	ThrottleButton(NULL),
	ReverseButton(NULL),
	Unknown0C0(NULL),
	Unknown0C4(NULL),
	HulkUI(NULL),
	HarvestUI(NULL),
	Unknown0D0(NULL),
	Scan(NULL),
	Unknown0D8(0),
	UnknownDC(NULL),
	IncapacitanceDialogPending(false),
	Unknown0E8(0),
	HulkWatch(this),
	CurrentHarvestable(this),
	Unknown12C(0),
	Unknown130(0xFFFFFF),
	TurnState(0),
	TiltState(0),
	Unknown13C(true),
	Unknown13D(false),
	Unknown13E(false),
	Unknown13F(false),
	Unknown140(false),
	Unknown144(0),
	IsActive(0),
	Unknown14C(0),
	WarpAvailable(false),
	SpeedDisplay(NULL),
	DamageEffects(0)
{
	Unknown0B0 = Create_NEW(WW3DAssetManager::Get_Instance()->Create_Render_Obj("tsi01_gutter"));
	Unknown_496730(Unknown0B0.Peek(), 0x20, 0);
	InterfaceMesh->Unknown_5BA460(1);
	Unknown_BE67BC->Load("fc_cpit.ini");
	TheFontManager->Add(InterfaceMesh->Peek_Object());
}














// 0x57DD20: the cockpit's gutter opacity, gadgets, windows and lights
// (the dead Unknown0B0.Peek() after the gutter loop spends the inline budget so the name's _Tidy(true) is called out of line, as the client's; D272)
void CockpitInterface::Unknown_54()
{
	Unknown13C = OptionManagerClass::Instance->Get_Bool("Cpit_ThrottleClickLocks");
	float opacity = OptionManagerClass::Instance->Get_Float("Radar_Gutter_Opacity");
	char sides[4] = { 'l', 'r', 't', 'b' };
	for (int i = 0; i < 4; i++) {
		std::string name("tsi01_gutter.gutter_");
		name += sides[i];
		RefCountPtr<RenderObjClass> gutter = Create_Get(Unknown0B0->Get_Sub_Object_By_Name(name.c_str()));
		if (gutter) {
			RefCountPtr<MaterialInfoClass> info = Create_Get(gutter->Get_Material_Info());
			if (info) {
				RefCountPtr<VertexMaterialClass> material = Create_Peek(info->Peek_Vertex_Material(0));
				if (material) material->Set_Opacity(opacity);
			}
		}
	}
	UIViewClass *view = View->As_Main_View(); Unknown0B0.Peek();




	G_ASSERT(View->As_Main_View());
	SpeedDisplay = TheFontManager->Get_Style("SpeedDisplay", InterfaceMesh->Peek_Object());
	ViewButton = new ViewButtonClass(0, 0, 640, 480, (MainViewClass *)View->As_Main_View());
	Unknown64.Unknown_6870E0(ViewButton, 0x48, View, 1, 1);
	ViewButton->Set_Last_Sort_Group(true);
	ViewButton->Set_Sort_Order(1000);
	Unknown_5BB4F0(ViewButton);
	GadgetClass *gadget = new CockpitCameraGadgetClass(0, 0, 640, 480, Client);
	gadget->Set_Last_Sort_Group(true);
	gadget->Unknown_65FFC0(-1, ViewButton);
	Unknown64.Unknown_6870E0(gadget, 0x4D, View, 1, 0);
	SpaceClientClass *sclient = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();
	HulkUI = new UICpitInvClass(this, sclient, 2);
	HulkUI->Unknown_54();
	HulkUI->Unknown_7C(View, 0);
	HarvestUI = new UICpitInvClass(this, sclient, 4);
	HarvestUI->Unknown_54();
	HarvestUI->Unknown_7C(View, 0);
	Scan = new ScannerInterface(View->As_Main_View(), &Layer);
	Scan->Unknown_54();
	View->Unknown_6B4940(Scan);
	Unknown0D0 = new UIPowerClass(InterfaceMesh->Peek_Object(), &Layer, this, -1);
	UnknownDC = new ShortcutInterface(view, &Layer);
	UnknownDC->Set_Parent(this);
	UnknownDC->Unknown_54();
	View->Unknown_6B4940(UnknownDC);
	IncapacitanceDialog = Create_NEW(new AvatarDialogClass(sclient));
	IncapacitanceDialog->Unknown_54();
	IncapacitanceDialog->Unknown_7C(View, 0);

	RenderObjClass *object = InterfaceMesh->Get_Sub_Object_By_Name("WARP");
	RenderObjClass *uv = InterfaceMesh->Get_Sub_Object_By_Name("WARP_BAR");
	WarpButton = new WarpButtonClass(object, uv, Layer);
	Unknown64.Unknown_6870E0(WarpButton, 1, View, 1, 0);
	GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "WARP");
	Unknown_5BB4F0(WarpButton);
	uv->Release_Ref();
	object->Release_Ref();

	object = InterfaceMesh->Get_Sub_Object_By_Name("LEFT");
	uv = InterfaceMesh->Get_Sub_Object_By_Name("LEFT_UV");
	Unknown0C0 = new Unknown_671300Class(object, (int)uv, Layer, -1, 0, 3);
	Unknown64.Unknown_6870E0(Unknown0C0, 6, View, 1, 0);
	GadgetClass::Set_Tooltip(Unknown0C0, "UI_CPIT", "LEFT");
	Unknown_5BB4F0(Unknown0C0);
	uv->Release_Ref();
	object->Release_Ref();

	object = InterfaceMesh->Get_Sub_Object_By_Name("RIGHT");
	uv = InterfaceMesh->Get_Sub_Object_By_Name("RIGHT_UV");
	Unknown0C4 = new Unknown_671300Class(object, (int)uv, Layer, -1, 0, 3);
	Unknown64.Unknown_6870E0(Unknown0C4, 7, View, 1, 0);
	GadgetClass::Set_Tooltip(Unknown0C4, "UI_CPIT", "RIGHT");
	Unknown_5BB4F0(Unknown0C4);
	uv->Release_Ref();
	object->Release_Ref();

	object = InterfaceMesh->Get_Sub_Object_By_Name("THROTTLE");
	uv = InterfaceMesh->Get_Sub_Object_By_Name("THROTTLE_UV");
	ThrottleButton = new ThrustButtonClass(object, (int)uv, Layer, -1, 0);
	Unknown64.Unknown_6870E0(ThrottleButton, 4, View, 1, 0);
	GadgetClass::Set_Tooltip(ThrottleButton, "UI_CPIT", "THROTTLE");
	Unknown_5BB4F0(ThrottleButton);
	uv->Release_Ref();
	object->Release_Ref();

	object = InterfaceMesh->Get_Sub_Object_By_Name("REVERSE");
	uv = InterfaceMesh->Get_Sub_Object_By_Name("REVERSE_UV");
	ReverseButton = new ThrustButtonClass(object, (int)uv, Layer, -1, 0);
	Unknown64.Unknown_6870E0(ReverseButton, 4, View, 1, 0);
	GadgetClass::Set_Tooltip(ReverseButton, "UI_CPIT", "REVERSE");
	Unknown_5BB4F0(ReverseButton);
	uv->Release_Ref();
	object->Release_Ref();

	Unknown16C = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("throttle_on"));
	Unknown170 = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("reverse_on"));
	Unknown174 = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("warp_on"));
	Unknown16C->Set_Hidden(true);
	Unknown170->Set_Hidden(true);
	Unknown174->Set_Hidden(true);
	gadget = new UIBackGadget(Unknown_497300(InterfaceMesh->Peek_Object()));
	gadget->Unknown_28(&Layer);
	Unknown64.Unknown_6870E0(gadget, 0x4F, View, 1, 0);
	Initialize();
}

#include "camera_manager.h"







// (inline: the client reads these before the other arguments of the packets' constructors)
inline unsigned Unknown_Avatar_ID(LineDisplayClientClass *client) { return(((ClientClass *)client)->AvatarID); }	// NAME 1 neutral [client 3 agree]: neutral (D10)
inline int Unknown_Player_ID(LineDisplayClientClass *client) { return(((ClientClass *)client)->Unknown1138); }	// NAME 1: neutral (D10)

// sound_manager.cpp's sound manager (the global 0xBE82A4), as far as the damage texts call it (cpacket.cpp declares it too)
class SoundManagerClass	// NAME 2 d24: class-from-file (D24) for app\client\sound_manager.cpp
{
public:
	void Unknown_75B0D0(const char *name, int channel);	// 0x75B0D0  // NAME 3 agree qwen+sonnet [channel, name 1 neutral]: cpacket.cpp's
};
extern SoundManagerClass *TheSoundManager;	// 0xBE82A4  // NAME 3 agree qwen+sonnet; was SoundManager: what it holds
static std::string Unknown_BE5BD0("critical_hit_1.wav");	// 0xBE5BD0: the sound of an EMP hit (0x583DC0 plays it when inflicted is 3; initialiser 0x57D590)  // NAME 1: neutral (D10)




// 0x57EB80
CockpitInterface::~CockpitInterface()
{
	REF_PTR_RELEASE(HulkUI);
	REF_PTR_RELEASE(HarvestUI);
	REF_PTR_RELEASE(Scan);
	REF_PTR_RELEASE(UnknownDC);
	IncapacitanceDialog = NULL;
	for (std::list<RenderObjClass *>::iterator it = DamageEffects.begin(); it != DamageEffects.end(); it++) {
		(*it)->Remove();
		(*it)->Release_Ref();
	}
	DamageEffects.clear();
	SpeedDisplay = NULL;
	TheFontManager->Remove(InterfaceMesh->Peek_Object());
	Unknown_BE67BC->Unload("fc_cpit.ini");
	Deactivate();
	delete Unknown0D0;
	Unknown0D0 = NULL;
	GadgetClass::Destroy(ViewButton);
	ViewButton = NULL;
	BoolOptionStruct *option = OptionManagerClass::Instance->Find_Bool("Cpit_ThrottleClickLocks");
	if (option) option->Set_Value(Unknown13C);
	OptionManagerClass::Instance->Save();
	Unknown16C = NULL;
	Unknown170 = NULL;
	Unknown174 = NULL;
}

// 0x57F010
void CockpitInterface::Unknown_7C(UIViewClass *view, bool arg)
{
	Unknown5BB320Class::Unknown_7C(view, arg);
	HulkUI->Unknown_7C(view, 0);
	HarvestUI->Unknown_7C(view, 0);
	UnknownDC->Unknown_7C(view, arg);
	Scan->Unknown_7C(view, arg);
}

// 0x57F080
void CockpitInterface::Activate()
{
	if (IsActive == 0) {
		InterfaceSortScopeClass sort(this);
		IsActive = 1;
		ClientObjectClass *avatar = ((ClientClass *)Client)->Get_Avatar();	// NAME 3 agree qwen+sonnet
		if (avatar) Unknown_582190(avatar, 0);
		UnknownDC->Activate();
		Scan->Activate();
		Unknown_584110();
		Unknown5BB320Class::Activate();
		LocalInterfaceSort view_sort(View, 0);
		Unknown0B0->Add(Layer.Peek_Scene());
	}
}

// 0x57F1B0
void CockpitInterface::Deactivate()
{
	if (IsActive == 1) {
		Unknown0B0->Remove();
		InterfaceMesh->Unknown_5B9830();
		InterfaceMesh->Unknown_5B9930(-1);
		HulkUI->Deactivate();
		HarvestUI->Deactivate();
		UnknownDC->Deactivate();
		Scan->Deactivate();
		Unknown5BB320Class::Deactivate();
		IsActive = 0;
	}
}

// 0x57F240
void CockpitInterface::Add_Keys(ControlKeysManager *manager)
{




















































































































































	FAIL_IF(!manager) return;
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, "Stop", (void *)13, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, "Move Backward", (void *)9, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, "Move Backward", (void *)13, 0x1000);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, "Move Forward", (void *)8, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, "Move Forward", (void *)13, 0x1000);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, "Move Forward Toggle", (void *)10, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, "Move Forward Lock", (void *)11, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, "Move Backward Lock", (void *)12, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, "Tilt Down", (void *)20, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, "Tilt Down", (void *)21, 0x1000);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, std::string("Tilt Up"), (void *)19, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, std::string("Tilt Up"), (void *)21, 0x1000);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, std::string("Turn Left"), (void *)16, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, std::string("Turn Left"), (void *)18, 0x1000);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, std::string("Turn Right"), (void *)17, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, std::string("Turn Right"), (void *)18, 0x1000);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, std::string("Warp"), (void *)2, 0);
	manager->Add_Keys_To_List((ControlKeyListClass *)Unknown4C, std::string("Warp"), (void *)3, 0x1000);
}
// 0x57FCC0
void CockpitInterface::Remove_Control_Keys(ControlKeysManager *manager)
{

	FAIL_IF(!manager) return;
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, "Stop", 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, "Move Backward", 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, "Move Backward", 0x1000);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, "Move Forward", 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, "Move Forward", 0x1000);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, "Move Forward Toggle", 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, "Move Forward Lock", 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, "Move Backward Lock", 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, "Tilt Down", 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, std::string("Tilt Down"), 0x1000);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, std::string("Tilt Up"), 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, std::string("Tilt Up"), 0x1000);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, std::string("Turn Left"), 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, std::string("Turn Left"), 0x1000);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, std::string("Turn Right"), 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, std::string("Turn Right"), 0x1000);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, std::string("Warp"), 0);
	manager->Remove_Keys_From_List((ControlKeyListClass *)Unknown4C, std::string("Warp"), 0x1000);
}































template<class C> inline C *Unknown_Cpit_Find_Set_Field2(DeltaContainer *root, const AuxDataName &name) { C *t = Unknown_Find_Field<C>(root, name); if (t && t->Unknown70) return(t); return(NULL); } template<class C> inline C *Unknown_Cpit_Find_Set_Field(DeltaContainer *root, const AuxDataName &name) { return(Unknown_Cpit_Find_Set_Field2<C>(root, name)); }	// NAME 1: neutral (D10), ui_cpit.cpp's if/return form through one more layer (auxdata.h's ternary Unknown_Find_Set_Field in 0x584000: 0x5806E0's copies inline the find); 0x584000: its expansions call the find (0x5806E0) or the set-field layer (0x5821C0) out of line

// 0x5806E0: the steering keys (the client's key ids 2 .. 21; 0x48, 0x4B .. 0x4E taken, others not)
// (the cases break to one return(true), the client's single 0x58123F; the inner switches list case 3 first, the client's EH state order; the dead Peeks after the case 10 / 11 and case 12 engine tests spend the inline budget so their 0x584000 copies call the find out of line, 0x546710, as the client's: D272)
bool CockpitInterface::Process_Input(int key)
{
	SpaceClientClass *sclient = (SpaceClientClass *)Client;
	bool lock_speed;
	bool lock_orient;
	Get_Lock_States(sclient, &lock_speed, &lock_orient);
	switch (key) {
		case 2:
			if (WarpButton->Is_Enabled()) {
				WarpButton->Unknown_2C(&KernelEventClass(), 0, 0, 1);
				break;
			}
			break;
		case 3:
			if (WarpButton->Is_Enabled()) {
				WarpButton->Unknown_2C(&KernelEventClass(), 0, 0, 4);
				break;
			}
			break;
		case 8:
			if (lock_speed) break;
			if (!Unknown_584000(true)) break;
			((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 0));
			sclient->Unknown_745E40(1, false);
			Unknown144 = 1;
			ThrottleButton->Unknown_674160(0);
			ReverseButton->Unknown_674160(0);
			ThrottleButton->Unknown_671740(true, 1.0f);
			ReverseButton->Unknown_671740(false, 0);
			break;
		case 9:
			if (lock_speed) break;
			if (!Unknown_584000(true)) break;
			((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 1));
			sclient->Unknown_745E40(-1, false);
			Unknown144 = 2;
			ThrottleButton->Unknown_674160(0);
			ReverseButton->Unknown_674160(0);
			ThrottleButton->Unknown_671740(false, 0);
			ReverseButton->Unknown_671740(true, 1.0f);
			break;
		case 13:
			if (lock_speed) break;
			((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 4));
			sclient->Unknown_745E40(0, false);
			Unknown144 = 0;
			ThrottleButton->Unknown_674160(0);
			ReverseButton->Unknown_674160(0);
			ThrottleButton->Unknown_671740(false, 0);
			ReverseButton->Unknown_671740(false, 0);
			break;
		case 10:
		case 11:
			if (lock_speed) break;
			if (!Unknown_584000(true)) break; Unknown16C.Peek();
			switch (Unknown144) {
				case 3:
					if (key == 11) break;
				case 4:
					((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 4));
					sclient->Unknown_745E40(0, false);
					ThrottleButton->Unknown_674160(0);
					ThrottleButton->Unknown_671740(false, 0);
					ReverseButton->Unknown_674160(0);
					ReverseButton->Unknown_671740(false, 0);
					Unknown144 = 0;
					break;
				default:
					((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 2));
					sclient->Unknown_745E40(1, false);
					ThrottleButton->Unknown_674160(1);
					ThrottleButton->Set_Alpha(2.0f);
					ThrottleButton->Unknown_66C360();
					ReverseButton->Unknown_674160(0);
					ReverseButton->Unknown_671740(false, 0);
					Unknown144 = 3;
					break;
				case 1:
					ThrottleButton->Unknown_674160(1);
					ThrottleButton->Set_Alpha(2.0f);
					ThrottleButton->Unknown_66C360();
					Unknown144 = 3;
					break;
			} break;
		case 12:
			if (lock_speed) break;
			if (!Unknown_584000(true)) break; Unknown16C.Peek(); Unknown16C.Peek(); Unknown16C.Peek(); Unknown16C.Peek(); Unknown16C.Peek(); Unknown16C.Peek(); Unknown16C.Peek();
			switch (Unknown144) {
				case 3:
					((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 4));
					sclient->Unknown_745E40(0, false);
					ThrottleButton->Unknown_674160(0);
					ThrottleButton->Unknown_671740(false, 0);
					ReverseButton->Unknown_674160(0);
					ReverseButton->Unknown_671740(false, 0);
					Unknown144 = 0;
					break;
				default:
					((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 3));
					sclient->Unknown_745E40(-1, false);
					ReverseButton->Unknown_674160(1);
					ReverseButton->Set_Alpha(2.0f);
					ReverseButton->Unknown_66C360();
					ThrottleButton->Unknown_674160(0);
					ThrottleButton->Unknown_671740(false, 0);
					Unknown144 = 4;
					break;
				case 2:
					ReverseButton->Unknown_674160(1);
					ReverseButton->Set_Alpha(2.0f);
					ReverseButton->Unknown_66C360();
					Unknown144 = 4;
					break;
				case 4:
					break;
			} break;
		case 14:
			if (!((ClientClass *)Client)->DebugMode) break;
			if (lock_speed) break;
			((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 5));
			sclient->Unknown_745E40(1, true);
			Unknown144 = 5;
			break;
		case 15:
			if (!((ClientClass *)Client)->DebugMode) break;
			if (lock_speed) break;
			((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 6));
			sclient->Unknown_745E40(-1, true);
			Unknown144 = 6;
			break;
		case 16:
			if (lock_orient) break;
			if (TurnState == -1) break;
			TurnState = -1;
			((ClientClass *)Client)->Send_Packet(&TurnPacketClass(Unknown_Avatar_ID(Client), -1.0f));
			sclient->Unknown_745B90(-1.0f);
			Unknown0C0->Unknown_671740(true, 1.0f);
			Unknown0C4->Unknown_671740(false, 0);
			break;
		case 17:
			if (lock_orient) break;
			if (TurnState == 1) break;
			TurnState = 1;
			((ClientClass *)Client)->Send_Packet(&TurnPacketClass(Unknown_Avatar_ID(Client), 1.0f));
			sclient->Unknown_745B90(1.0f);
			Unknown0C4->Unknown_671740(true, 1.0f);
			Unknown0C0->Unknown_671740(false, 0);
			break;
		case 18:
			if (lock_orient) break;
			if (TurnState == 0) break;
			TurnState = 0;
			((ClientClass *)Client)->Send_Packet(&TurnPacketClass(Unknown_Avatar_ID(Client), 0));
			sclient->Unknown_745B90(0);
			Unknown0C0->Unknown_671740(false, 0);
			Unknown0C4->Unknown_671740(false, 0);
			break;
		case 19:
			if (lock_orient) break;
			if (TiltState == 1) break;
			TiltState = 1;
			((ClientClass *)Client)->Send_Packet(&TiltPacketClass(Unknown_Avatar_ID(Client), 1.0f));
			sclient->Unknown_745C70(1.0f);
			break;
		case 20:
			if (lock_orient) break;
			if (TiltState == -1) break;
			TiltState = -1;
			((ClientClass *)Client)->Send_Packet(&TiltPacketClass(Unknown_Avatar_ID(Client), -1.0f));
			sclient->Unknown_745C70(-1.0f);
			break;
		case 21:
			if (lock_orient) break;
			if (TiltState == 0) break;
			TiltState = 0;
			((ClientClass *)Client)->Send_Packet(&TiltPacketClass(Unknown_Avatar_ID(Client), 0));
			sclient->Unknown_745C70(0);
			break;
		case 0x48:
		case 0x4B:
		case 0x4C:
		case 0x4D:
		case 0x4E: break;
		default: return(false);
	}
	return(true);
}

































































































































































// 0x581670: every frame (the base's slot +0x60 last)
void CockpitInterface::Unknown_60()
{
	if (HulkWatch && HulkWatch != Scan->Object) Unknown_582070();
	ClientObjectClass *current_harvestable = CurrentHarvestable;
	if (current_harvestable && current_harvestable != Scan->Object) {
		((ClientClass *)Client)->Send_Packet(&ActionPacketClass(Unknown_Avatar_ID(Client), 17, current_harvestable->Get_Game_ID(), 0));
		CurrentHarvestable = NULL;
	}
	ClientObjectClass *avatar = ((ClientClass *)Client)->Get_Avatar();	// NAME 3 agree qwen+sonnet
	if (avatar) {
		Unknown_582190(avatar, 0);
		Update_Avatar_State(avatar);
	}
	Unknown_583250();
	Update_Throttle_Buttons();
	Unknown_583510();
	Unknown_583F70();
	Unknown0D0->Unknown_10();
	if (((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->Unknown_750B60()) {
		if (!Unknown13D) {
			LoadingViewClass *loading = ((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->LoadingView;
			if (loading && loading->Unknown68) loading->Stop_Loading();
			((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 4));
			((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->Unknown_745E40(0, false);
			Unknown144 = 0;
			ThrottleButton->Unknown_671740(false, 0);
			ReverseButton->Unknown_671740(false, 0);
			((ClientClass *)Client)->Send_Packet(&TurnPacketClass(Unknown_Avatar_ID(Client), 0));
			((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->Unknown_745B90(0);
			((ClientClass *)Client)->Send_Packet(&TiltPacketClass(Unknown_Avatar_ID(Client), 0));
			((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->Unknown_745C70(0);
			avatar->Stop_Warp_Effects();
			WarpButton->Set_State(5, 0);
			WarpButton->Set_Alpha(2.0f);
			Unknown13D = true;
			Unknown140 = false;
			Unknown13F = false;
		}
		if (!Unknown13F) {
			WarpButton->Enable(1);
			GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "RESCUE");
			Unknown_5845A0();
		}
	} else if (Unknown13D) {
		WarpButton->Set_State(0, 0);
		WarpButton->Set_Alpha(0);
		Unknown13D = false;
		Unknown140 = false;
		Unknown13F = false;
	}
	if (IncapacitanceDialogPending && !IncapacitanceDialog->Is_Active()) {
		int choice = IncapacitanceDialog->Get_Answer();
		IncapacitanceDialogPending = false;
		if (choice != -1) {
			switch (choice) {
				case 0:
					Unknown13F = true;
					((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->Unknown13C1 = true;
					((ClientClass *)Client)->Send_Packet(&Packet_008FClass(Unknown_Avatar_ID(Client)));
					break;
				case 1:
					Unknown140 = !Unknown140;
					((ClientClass *)Client)->Send_Packet(&IncapacitanceDistressBeaconPacket(Unknown_Avatar_ID(Client), Unknown140));
					if (Unknown140) {
						((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->Unknown_74D990(0, "Distress beacon activated.", 0);
					} else {
						((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->Unknown_74D990(0, "Distress beacon deactivated.", 0);
					}
					break;
			}
		}
	}
	Unknown_584110();
	Unknown5BB320Class::Unknown_60();
}
































// 0x581CE0: a window of the cockpit's closed
void CockpitInterface::Unknown_581CE0(InterfaceClass *ui)
{
	if (ui == HulkUI) {
		Unknown_582070();
	} else if (ui == HarvestUI) {
		ClientObjectClass *current_harvestable = CurrentHarvestable;
		// (the harvest stopped: the server is told)



		FAIL_IF(!current_harvestable) return;
		((ClientClass *)Client)->Send_Packet(&ActionPacketClass(Unknown_Avatar_ID(Client), 17, current_harvestable->Get_Game_ID(), 0));
		CurrentHarvestable = NULL;
	} else {
		//



		G_ASSERT(false);
	}
}

// 0x581E60
void CockpitInterface::Unknown_581E60()
{
	if (HulkWatch) { Unknown_582070(); return; }
	ClientObjectClass *current_target = Scan->Object;


	FAIL_IF(!current_target) return;
	((ClientClass *)Client)->Send_Packet(&SkillStringRqPacketClass(((ClientClass *)Client)->Unknown1138, 0));
}
// 0x581F90
void CockpitInterface::Unknown_581F90(ClientObjectClass *hulk)
{
	FAIL_IF(!hulk) return;
	ClientObjectClass *current_target = Scan->Object;

	FAIL_IF(!current_target) return;
	if (hulk == current_target) {
		HulkWatch = current_target;
		//







		if (HulkUI) HulkUI->Activate(); else G_ASSERT(HulkUI);
		((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->Unknown_744560(11);
	}
}

// 0x582070
void CockpitInterface::Unknown_582070()
{
	if (HulkWatch) {
		((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->Unknown_744560(12);
		HulkUI->Deactivate();
		HulkWatch = NULL;
	}
}

// 0x5820C0
void CockpitInterface::Unknown_5820C0(bool on)
{
	if (on) {
		G_ASSERT(CurrentHarvestable == 0);
		CurrentHarvestable = Scan->Object;
		G_ASSERT(CurrentHarvestable != 0);
		HarvestUI->Activate();
	} else {
		CurrentHarvestable = NULL;
		HarvestUI->Deactivate();
	}
}

// 0x582190
void CockpitInterface::Unknown_582190(ClientObjectClass *object, int arg)
{
	if (Unknown0D0->Object != object) *Unknown0D0 = object;
}


#include "bridge_int.h"	// BridgeInterface (SClient +0x128C)





// 0x5821C0's inline copy of 0x584000 with one dead Unknown16C.Peek() after the set-field find so 0x546710 stays out of line (+0x70 test inline) and 0x5806E0 keeps Unknown_584000
inline bool Unknown_Cpit_Engine(CockpitInterface *cpit) { SpaceClientClass *sclient = (SpaceClientClass *)cpit->Client; ClientObjectClass *avatar = sclient->Get_Avatar(); if (!avatar) return(false); if (!avatar->AuxData) return(false); AuxDataName name("MaxSpeed"); DeltaTemplateClass<float> *t = Unknown_Cpit_Find_Set_Field<DeltaTemplateClass<float> >((DeltaContainer *)avatar->AuxData, name); cpit->Unknown16C.Peek(); bool ok = (t && t->Value != 0.0f); if (!ok) { sclient->Unknown_74D990(17, "Engine unavailable. Please wait.", 0); return(false); } return(true); }	// NAME 3 agree qwen+sonnet [avatar, Unknown_Cpit_Engine 1 neutral, sclient 1 neutral, name 1 neutral, t 1 neutral, ok 1 neutral]: neutral (D10)
// auxdata.h's find through two inline layers, the AuxDataName built in the inner one: set (+0x70), or changed since (+0x70
// above 1), else NULL. 0x5821C0's copies call the Casts out of line as the client's (0x546970, 0x584FF0, 0x531590, 0x585040)
template<class C> inline C *Unknown_Find_Valid_Field(DeltaContainer *root, const char *name)	// NAME 1: neutral (D10)
{
	AuxDataName n(name);
	C *t = Unknown_Find_Field<C>(root, n);
	return((t && t->Unknown70) ? t : NULL);

}
template<class C> inline C *Unknown_Find_Valid(DeltaContainer *root, const char *name)	// NAME 1: neutral (D10), as ui_attrb.cpp's
{
	return(Unknown_Find_Valid_Field<C>(root, name));
}
template<class C> inline C *Unknown_Find_Changed_Field(DeltaContainer *root, const char *name)	// NAME 1: neutral (D10)
{
	AuxDataName n(name);
	C *t = Unknown_Find_Field<C>(root, n);
	return((t && t->Unknown70 > 1) ? t : NULL);

}
template<class C> inline C *Unknown_Find_Changed(DeltaContainer *root, const char *name)	// NAME 1: neutral (D10), as ui_attrb.cpp's
{
	return(Unknown_Find_Changed_Field<C>(root, name));
}

// 0x5821C0: the warp button's state from the avatar's aux data, the throttle lights and the speed display (slot +0x60)
// (cases 3 / 1 pass "WarpTriggerTime" implicitly to Unknown_Cpit_Find_Set_Field's const AuxDataName & so VC6 allocates temporary slots -0xB8 / -0x84 with lea ecx; the dead Unknown16C.Peek() in Unknown_Cpit_Engine and dead Children.size() reads keep 0x546710 and every Cast but the last two out of line: D272)
void CockpitInterface::Update_Avatar_State(ClientObjectClass *avatar)
{
	DeltaContainer *aux = (DeltaContainer *)avatar->AuxData;
	{
		DeltaTemplateClass<float> *max_speed = Unknown_Find_Changed_Field<DeltaTemplateClass<float> >(aux, "MaxSpeed");	// one layer: 0x585090 numbers T<float> before T<int> (Cast<float> instantiated a layer above int's)
		DeltaTemplateClass<bool> *lock_speed = Unknown_Find_Changed<DeltaTemplateClass<bool> >(aux, "LockSpeed");
		if (max_speed || lock_speed) {
			if (max_speed && !lock_speed) {
				lock_speed = Unknown_Find_Valid<DeltaTemplateClass<bool> >(aux, "LockSpeed");
			}
			bool engine = Unknown_Cpit_Engine(this);
			bool locked = lock_speed ? lock_speed->Value : false;
			bool on = engine && !locked;	// NAME 3 agree qwen+sonnet
			ThrottleButton->Enable(on);
			ReverseButton->Enable(on);
			WarpButton->Enable(on);
			if (engine) Unknown13E = true;
			Unknown_5845A0();
		}
	}
	{
		DeltaTemplateClass<bool> *lock_orient = Unknown_Find_Changed<DeltaTemplateClass<bool> >(aux, "LockOrient");
		if (lock_orient) {
			if (lock_orient->Value) {
				Unknown0C0->Enable(0);
				Unknown0C4->Enable(0);
			} else {
				Unknown0C0->Enable(1);
				Unknown0C4->Enable(1);
			}
		}
	}
	CameraManagerClass *camera = ((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->CameraManager;
	if (camera && camera->Unknown_79B600()) {
		if (WarpButton->Is_Enabled()) {
			WarpButton->Enable(0);
			GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "CANNOT_WARP");
			Unknown13E = true;
			Unknown_5845A0();
		}
	} else if (Unknown13D) {
		if (!Unknown13E) {
			WarpButton->Enable(1);
			GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "RESCUE");
			Unknown13E = true;
		} else if (Unknown13F) {
			WarpButton->Enable(0);
		}
	} else if (((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->ViewMode == 1) {
		GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "ON_PLANET");
		WarpButton->Enable(0);
		Unknown_5845A0();
	} else if (((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->ViewMode == 5) {
		GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "GAS_GIANT");
		WarpButton->Enable(0);
		Unknown_5845A0();
	} else {
		{
			DeltaTemplateClass<int> *warp = Unknown13E ? Unknown_Find_Valid<DeltaTemplateClass<int> >(aux, "WarpAvailable") : Unknown_Find_Changed<DeltaTemplateClass<int> >(aux, "WarpAvailable");
			if (warp) {
				if (warp->Value == 2) {
					WarpAvailable = true;
					WarpButton->Enable(1);
					GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "WARP");
				} else {
					WarpAvailable = false;
					WarpButton->Enable(0);
					if (warp->Value == 1) GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "NO_WARP");
					else GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "CANNOT_WARP");
				}

				Unknown_5845A0();
			}
		}
		{
			DeltaTemplateClass<int> *state = Unknown13E ? Unknown_Find_Valid<DeltaTemplateClass<int> >(aux, "PrivateWarpState") : Unknown_Find_Changed<DeltaTemplateClass<int> >(aux, "PrivateWarpState");
			if (state) {
				switch (state->Value) {
					case 0:
						if (WarpAvailable) {
							WarpButton->Enable(1);
							Unknown_5845A0();
							GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "WARP");
						} else {
							WarpButton->Enable(0);
							Unknown_5845A0();
							DeltaTemplateClass<int> *warp = Unknown_Find_Valid_Field<DeltaTemplateClass<int> >(aux, "WarpAvailable"); aux->Children.size(); aux->Children.size();
							if (warp && warp->Value == 1) {
								GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "NO_WARP");
							} else {
								GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "CANNOT_WARP");
							}
						}
						break;
					case 10:
						WarpButton->Enable(0);
						Unknown_5845A0();
						GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "WARP_LOW");
						break;
					case 4:
						WarpButton->Enable(0);
						Unknown_5845A0();
						GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "WARP_LOCKED");
						break;
					case 5:
						WarpButton->Enable(0);
						Unknown_5845A0();
						GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "WARP_ENGINE_NOT_INSTALLED");
						break;
					case 3: case 6: case 7: case 8: case 9: case 11:
					{
						WarpButton->Enable(0);
						Unknown_5845A0();
						GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "WARP_WAIT");
						DeltaTemplateClass<DurationClass> *time = Unknown_Cpit_Find_Set_Field<DeltaTemplateClass<DurationClass> >(aux, "WarpTriggerTime");
						if (time) WarpButton->Set_State(4, time->Value.Get());
						WarpButton->Set_Alpha(0);
						SpaceClientClass *client = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();
						if (client && client->Bridge) client->Bridge->On_Warp_Wait();
						Unknown174->Set_Hidden(true);
						break;
					}
					case 1:
					{
						GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "WARP_DONE");
						DeltaTemplateClass<DurationClass> *time = Unknown_Cpit_Find_Set_Field<DeltaTemplateClass<DurationClass> >(aux, "WarpTriggerTime");
						aux->Children.size(); aux->Children.size(); aux->Children.size(); if (time) WarpButton->Set_State(1, time->Value.Get());
						WarpButton->Set_Alpha(0);
						break;
					}
					case 2:
					{
						GadgetClass::Set_Tooltip(WarpButton, "UI_CPIT", "WARP_DONE");
						Unknown174->Set_Hidden(false);
						WarpButton->Set_State(2, 0);
						WarpButton->Set_Alpha(1.0f);
						MainViewClass *view = (MainViewClass *)View->As_Main_View(); view->CameraEffects->Unknown_6E32E0(2, 1.0f, 0);
						SpaceClientClass *client = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();
						if (client && client->Bridge) client->Bridge->On_Warp_Done();
						break;
					}
				}
			}
		}
		if (Unknown13E) Unknown13E = false;
	}
	Vector3 velocity = avatar->Unknown_2C(); char text[8];
	float speed = velocity.Length() * 1000.0f;
	if (Vector3::Dot_Product(velocity, avatar->Unknown_28(true).Get_X_Vector()) < 0.0f) speed = -speed;
	if (Unknown144 == 1 || Unknown144 == 3 || ((ViewButtonClass *)ViewButton)->IsMovingForward) {
		Unknown16C->Set_Hidden(false);
	} else {
		Unknown16C->Set_Hidden(true);
	}
	if (Unknown144 == 2 || Unknown144 == 4) {
		Unknown170->Set_Hidden(false);
	} else {
		Unknown170->Set_Hidden(true);
	}
	if (camera && camera->Unknown_79B600()) {
		((FontSys *)SpeedDisplay)->Change_Text("100", 0);
		Unknown130 = 100;
	} else {
		int shown = (int)speed;
		if (Unknown130 != shown) {
			Unknown130 = shown;

			sprintf(text, "%03d", shown);
			((FontSys *)SpeedDisplay)->Change_Text(text, 0);
		}
	}
	if (Unknown144 == 1 || Unknown144 == 3) {
		DeltaTemplateClass<float> *t = Unknown_Find_Valid_Field<DeltaTemplateClass<float> >(aux, "MaxSpeed");
		if (!t) return;
		if (t->Value * 0.99f < speed) {
			if (ThrottleButton->Unknown80 == 0) ThrottleButton->Unknown_674120(1);
			((FontSys *)SpeedDisplay)->Set_Has_Focus(1);
			return;
		}
	} else if (Unknown144 == 2 || Unknown144 == 4) {
		DeltaTemplateClass<float> *t = Unknown_Find_Valid_Field<DeltaTemplateClass<float> >(aux, "MinSpeed");
		if (!t) return;
		if (t->Value * 0.99f > speed) {
			if (ReverseButton->Unknown80 == 0) ReverseButton->Unknown_674120(1);
			((FontSys *)SpeedDisplay)->Set_Has_Focus(1);
			return;
		}
	}
	((FontSys *)SpeedDisplay)->Set_Has_Focus(0);





}






























































































































// 0x583250: the warp button (+0xB4)
void CockpitInterface::Unknown_583250()
{
	if (WarpButton->Is_Enabled()) {
		if (!Client) return;
		if (WarpButton->Unknown64) {
			SoundLibrary::Play_2D_Sound("ButtonClick01.wav", 2);
			SpaceClientClass *sclient = (SpaceClientClass *)Client;
			if (Unknown13D) {
				if (!Unknown13F && !IncapacitanceDialogPending) {
					((ClientClass *)Client)->Send_Packet(&IncapacitanceDetailsRequestPacket(Unknown_Avatar_ID(Client)));
				}
			} else if (sclient->ViewMode == 0) {
				RadarSystemClass *radar = sclient->MainView->Radar;

				FAIL_IF(!radar) return;
				if (radar->Unknown_7BD980()) {
					((ClientClass *)Client)->Send_Packet(&WarpPacketClass(Unknown_Player_ID(Client), radar->Unknown_7BD960()));
					sclient->Unknown_745C70(0);
					sclient->Unknown_745B90(0);
					sclient->Unknown_745E40(0, false);
					Unknown144 = 0;
					ThrottleButton->Unknown_674160(0);
					ThrottleButton->Unknown_671740(false, 0);
					ReverseButton->Unknown_674160(0);
				} else {
					sclient->Unknown_74D990(17, "Warp path has not finished building!  Press warp again.", 0);
				}
				ReverseButton->Unknown_671740(false, 0);
			} else if (sclient->ViewMode == 1) {
				((SpaceClientClass *)sclient->As_Space_Client())->CameraManager->Unknown_79B2B0(17);
			}
		}
	}
	WarpButton->On_Frame_Update();
	WarpButton->Clear_Button_Flags();
}































































// 0x583510: the turn buttons (LEFT +0xC0, RIGHT +0xC4)
void CockpitInterface::Unknown_583510()
{
	if (!Unknown0C0->Is_Enabled() && !Unknown0C4->Is_Enabled()) return;
	SpaceClientClass *sclient = (SpaceClientClass *)Client;
	if (!sclient) return;
	if (Unknown0C0->MiddleButtonHeld || Unknown0C4->MiddleButtonHeld) {
		SoundLibrary::Play_2D_Sound("ButtonClick01.wav", 2);
		TurnState = 0;
		((ClientClass *)Client)->Send_Packet(&TurnPacketClass(Unknown_Avatar_ID(Client), 0.0f));
		sclient->Unknown_745B90(0.0f);
		Unknown0C0->Unknown_671740(false, 0.0f);
		Unknown0C4->Unknown_671740(false, 0.0f);
	} else if (Unknown0C0->Unknown64) {
		SoundLibrary::Play_2D_Sound("ButtonClick01.wav", 2);
		TurnState = -1;
		((ClientClass *)Client)->Send_Packet(&TurnPacketClass(Unknown_Avatar_ID(Client), -1.0f));
		sclient->Unknown_745B90(-1.0f);
		Unknown0C0->Unknown_671740(true, 1.0f);
	} else if (Unknown0C4->Unknown64) {
		SoundLibrary::Play_2D_Sound("ButtonClick01.wav", 2);
		TurnState = 1;
		((ClientClass *)Client)->Send_Packet(&TurnPacketClass(Unknown_Avatar_ID(Client), 1.0f));
		sclient->Unknown_745B90(1.0f);
		Unknown0C4->Unknown_671740(true, 1.0f);
	}
	Unknown0C0->On_Frame_Update();
	Unknown0C4->On_Frame_Update();
	Unknown0C0->Clear_Button_Flags();
	Unknown0C4->Clear_Button_Flags();
}
template<class C> inline C *Unknown_Find_Changed_Field(char *const &root, const char *name) { AuxDataName n(name); C *t = Unknown_Find_Field<C>((DeltaContainer *)root, n); if (t && t->Unknown70 > 1) return(t); return(NULL); }	// NAME 1: neutral (D10); the root by reference: 0x583790 reads it after the AuxDataName
template<class C> inline C *Unknown_Find_Changed(char *const &root, const char *name) { return(Unknown_Find_Changed_Field<C>(root, name)); }	// NAME 1: neutral (D10)
// 0x583790: the throttle (+0xB8) and reverse (+0xBC) buttons
// The IsAutoFollowing find through two inline layers, the root by reference: its Cast out of line as the client's (0x584FF0)
void CockpitInterface::Update_Throttle_Buttons()
{
	if (!ThrottleButton->Is_Enabled() && !ReverseButton->Is_Enabled()) return;
	SpaceClientClass *sclient = (SpaceClientClass *)Client;
	if (!sclient) return;
	ClientObjectClass *avatar = sclient->Get_Avatar();	// NAME 3 agree qwen+sonnet
	if (!avatar) return;
	if (!avatar->AuxData) return;
	DeltaTemplateClass<bool> *t = Unknown_Find_Changed<DeltaTemplateClass<bool> >(avatar->AuxData, "IsAutoFollowing");
	if (t) {
		ThrottleButton->Unknown_671740(false, 0);
		ReverseButton->Unknown_671740(false, 0);
		Unknown144 = 0;
		ThrottleButton->Unknown_674160(0);
		ReverseButton->Unknown_674160(0);
		return;
	}
	if (ThrottleButton->MiddleButtonHeld || ReverseButton->MiddleButtonHeld
		|| (ThrottleButton->Unknown64 && (ThrottleButton->Unknown80 == 2 || ReverseButton->Unknown80 == 2))
		|| (ReverseButton->Unknown64 && (ThrottleButton->Unknown80 == 2 || ReverseButton->Unknown80 == 2))) {
		SoundLibrary::Play_2D_Sound("ButtonClick01.wav", 2);
		((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 4));
		sclient->Unknown_745E40(0, false);
		Unknown144 = 0;
		ThrottleButton->Unknown_671740(false, 0);
		ReverseButton->Unknown_671740(false, 0);
		ThrottleButton->Unknown_674160(0);
		ReverseButton->Unknown_674160(0);
	} else if (ThrottleButton->Unknown64) {
		SoundLibrary::Play_2D_Sound("ButtonClick01.wav", 2);
		if (Unknown13C) {
			((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 2));
			sclient->Unknown_745E40(1, false);
			Unknown144 = 3;
			ThrottleButton->Unknown_671740(true, 2.0f);
			ThrottleButton->Unknown_674160(1);
			ReverseButton->Unknown_674160(0);
		} else {
			((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 0));
			sclient->Unknown_745E40(1, false);
			Unknown144 = 1;
			ThrottleButton->Unknown_671740(true, 1.0f);
		}
	} else if (ReverseButton->Unknown64) {
		SoundLibrary::Play_2D_Sound("ButtonClick01.wav", 2);
		if (Unknown13C) {
			((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 3));
			sclient->Unknown_745E40(-1, false);
			Unknown144 = 4;
			ReverseButton->Unknown_671740(true, 2.0f);
			ReverseButton->Unknown_674160(1);
			ThrottleButton->Unknown_674160(0);
		} else {
			((ClientClass *)Client)->Send_Packet(&MovementPacketClass(Unknown_Avatar_ID(Client), 1));
			sclient->Unknown_745E40(-1, false);
			Unknown144 = 2;
			ReverseButton->Unknown_671740(true, 1.0f);
		}
	} else if (ThrottleButton->Unknown_6740E0(1.0f)) {
		if (!Unknown13C) SoundLibrary::Play_2D_Sound("talk_auto_thrust_engaged.wav", 2);
		ThrottleButton->Unknown_674160(1);
		ReverseButton->Unknown_674160(0);
		ThrottleButton->Unknown_671740(true, 2.0f);
		Unknown144 = 3;
	} else if (ReverseButton->Unknown_6740E0(1.0f)) {
		if (Unknown13C) SoundLibrary::Play_2D_Sound("talk_auto_thrust_engaged.wav", 2);
		ThrottleButton->Unknown_674160(0);
		ReverseButton->Unknown_674160(1);
		ReverseButton->Unknown_671740(true, 2.0f);
	}
	ThrottleButton->On_Frame_Update();
	ReverseButton->On_Frame_Update();
	ThrottleButton->Clear_Button_Flags();
	ReverseButton->Clear_Button_Flags();
}


















































// 0x583DA0
void CockpitInterface::Unknown_583DA0(int arg)
{
}

// 0x583DC0: the player's damage texts onto the cockpit (CLIENT_DAMAGE 100), kept in Unknown158 until they finish
// (the dead size() after the header's push_back spends its nested budget: the client calls the list's _Construct 0x584F90 out of line at both pushes)
void CockpitInterface::Unknown_583DC0(FontSys *text, FontSys *header, int inflicted, bool emp)
{
	if (text) {
		if (emp) {
			InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone((RenderObjClass *)text, "reactor_bar0");
		} else {
			InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone((RenderObjClass *)text, "shield_bar0");
		}
		DamageEffects.push_back(*(RenderObjClass **)&text);	// (the text is fontmanager.h's FontSys, a render object: pushed from its argument slot)
	}
	if (header) {
		if (emp) {
			InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone((RenderObjClass *)header, "reactor_bar0");
		} else {
			InterfaceMesh->Peek_Object()->Add_Sub_Object_To_Bone((RenderObjClass *)header, "shield_bar0");
		}
		DamageEffects.push_back(*(RenderObjClass **)&header); DamageEffects.size();
		if (inflicted == 3) {
			TheSoundManager->Unknown_75B0D0(Unknown_BE5BD0.c_str(), 1);
		}
	}
}











// 0x583F70: the effects that have finished, removed
void CockpitInterface::Unknown_583F70()
{
	std::list<RenderObjClass *>::iterator it = DamageEffects.begin();
	while (it != DamageEffects.end()) {
		RenderObjClass *effect = *it;
		if (effect->Is_Complete()) {
			effect->Remove();
			effect->Release_Ref();
			it = DamageEffects.erase(it);
		} else {
			it++;
		}
	}
}

// 0x584000: whether the avatar's engine runs (its MaxSpeed is set), else the message when report is set
// 0x584000
bool CockpitInterface::Unknown_584000(bool report)
{
	SpaceClientClass *sclient = (SpaceClientClass *)Client;
	ClientObjectClass *avatar = sclient->Get_Avatar();	// NAME 3 agree qwen+sonnet
	if (!avatar) return(false);
	if (!avatar->AuxData) return(false);
	AuxDataName name("MaxSpeed");
	DeltaTemplateClass<float> *t = Unknown_Cpit_Find_Set_Field<DeltaTemplateClass<float> >((DeltaContainer *)avatar->AuxData, name);
	bool ok = (t && t->Value != 0.0f);
	if (!ok) {
		if (report) sclient->Unknown_74D990(17, "Engine unavailable. Please wait.", 0);
		return(false);
	}
	return(true);
}

// 0x584110: the WARP_CPIT / DISTRESS_CPIT / SPACE_CPIT texts shown by the state
void CockpitInterface::Unknown_584110()
{
	RefCountPtr<FontSys> warpfont = Create_Peek(TheFontManager->Get_Style("WARP_CPIT", InterfaceMesh->Peek_Object()));
	RefCountPtr<FontSys> distressfont = Create_Peek(TheFontManager->Get_Style("DISTRESS_CPIT", InterfaceMesh->Peek_Object()));
	RefCountPtr<FontSys> spacefont = Create_Peek(TheFontManager->Get_Style("SPACE_CPIT", InterfaceMesh->Peek_Object()));














































	FAIL_IF(!warpfont) return;
	FAIL_IF(!distressfont) return;
	FAIL_IF(!spacefont) return;
	if (Unknown13D) {
		warpfont->Set_Hidden(true);
		distressfont->Set_Hidden(false);
		spacefont->Set_Hidden(true);
	} else if (((SpaceClientClass *)((ClientClass *)Client)->As_Space_Client())->ViewMode == 1) {
		warpfont->Set_Hidden(false);
		distressfont->Set_Hidden(true);
		spacefont->Set_Hidden(true);
	} else {
		warpfont->Set_Hidden(false);
		distressfont->Set_Hidden(true);
		spacefont->Set_Hidden(true);
	}
}

// 0x5845A0: the WARP_CPIT text dimmed while the warp button is off
void CockpitInterface::Unknown_5845A0()
{
	RefCountPtr<FontSys> style = Create_Peek(TheFontManager->Get_Style("WARP_CPIT", InterfaceMesh->Peek_Object()));
	if (style) {
		FontSys *font;
		if (WarpButton->Is_Enabled()) {
			(font = style.Peek())->Unknown2F4[2] = 1.0f;
		} else {
			(font = style.Peek())->Unknown2F4[2] = 0.5f;
		}
		font->Unknown4C5 = false;
	}
}

// 0x584690: the incapacitance details (INCAPACITANCE_DETAILS 144) onto the +0xE0 question, shown
// clear() and push_back: the client's erase 0x4FC7C0 and insert(it, x) sit one layer down, out of line (the last
// two push_backs' insert inlined to insert(it, 1, x))
void CockpitInterface::On_Incapacitance_Details(IncapacitanceDetailsPacket *packet)
{
	SpaceClientClass *sclient = (SpaceClientClass *)((ClientClass *)Client)->As_Space_Client();
	if (sclient && sclient->Bridge) sclient->Bridge->Lose_Control();
	std::vector<std::string> first;
	std::vector<std::string> second;
	first.clear();
	second.clear();
	first.push_back(packet->Unknown138);
	first.push_back(packet->Unknown148);
	first.push_back(packet->Unknown158);
	second.push_back(packet->Unknown168);
	second.push_back(packet->Unknown178);
	second.push_back(packet->Unknown188);
	IncapacitanceDialog->Unknown_552FC0(&packet->Desc);
	IncapacitanceDialog->Set_Text(packet->Unknown128);
	IncapacitanceDialog->Set_Answers(first);
	IncapacitanceDialog->Set_Replies(second);
	IncapacitanceDialog->Activate();
	IncapacitanceDialogPending = true;
}













// 0x584A20
void CockpitInterface::Unknown_584A20()
{
	if (IncapacitanceDialog && IncapacitanceDialog->Is_Active()) {
		IncapacitanceDialog->Deactivate();
		IncapacitanceDialogPending = false;
	}
}

// 0x584A60
void CockpitInterface::Unknown_584A60()
{
	Unknown144 = 0;
}

// 0x584A80
UICpitHulkWatchClass::UICpitHulkWatchClass(CockpitInterface *owner) : Owner(owner)
{
}

// 0x584AF0
void UICpitHulkWatchClass::Unknown_Watch_0C()
{
	ClientObjectClass *co = Object;


	FAIL_IF(!co) return;
	Owner->Unknown_582070();
}

// 0x584B70
UICpitHarvestWatchClass::UICpitHarvestWatchClass(CockpitInterface *owner) : Owner(owner)
{
}

// 0x584BE0
void UICpitHarvestWatchClass::Unknown_Watch_0C()
{
	ClientObjectClass *co = Object;


	FAIL_IF(!co) return;
	Owner->Unknown_5820C0(false);
}











/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ui_cpit.cpp (its __FILE__)
**
**	The cockpit interface (ui_cpit.h's CockpitInterface, the main view's +0x1D0; 0x178 bytes over Unknown5BB320Class,
**	the TSI01A mesh and fc_cpit.ini's texts): the warp, throttle, reverse and turn buttons, the hulk and harvest
**	windows (+0xC8 / +0xCC), the scanner (+0xD4), ui_scut.cpp's window (+0xDC), the incapacitance question
**	(+0xE0), two watchers of the looted hulk and the harvested object (+0xF4 / +0x110), the damage texts
**	(Unknown158) and the speed display. The client's window runs 0x57D6C0-0x584BE1 (claims #29 / #30), followed by
**	its template instances to 0x585100.
**
**	Rebuilt (CP1, 2026-10-31), the asserts on the client's lines (D25), the functions without asserts between their
**	neighbours' lines in the client's order:
**	  exact: the constructor 0x57D830, destructor 0x57EB80, slots +0x58 / +0x5C / +0x60 / +0x7C, the control keys
**	  0x57F240 / 0x57FCC0 (the first ten / nine keys' names converted implicitly, the rest as std::string temporaries: the client's
**	  inline budget; 0x57F240 took nine before D165's cheaper FAIL_IF, FI1), the window close
**	  0x581CE0, 0x581E60 / 0x581F90 / 0x582070 / 0x5820C0 / 0x582190, the warp and turn buttons 0x583250 / 0x583510,
**	  0x583DA0, 0x583F70, the font state 0x584110 / 0x5845A0, 0x584A20 / 0x584A60 and both watchers 0x584A80-0x584BE0;
**	  0x57D6C0, the set-up 0x57DD20 and the steering keys 0x5806E0 (dead spenders after their sites, D272); still differing
**	  (the inline budget unless noted): the warp state 0x5821C0, the throttle buttons 0x583790, the damage texts 0x583DC0,
**	  0x584000 (order) and the incapacitance details 0x584690.
**	The packets' player ids go through two inline accessors (Unknown_Avatar_ID / Unknown_Player_ID): the client
**	reads them before the constructors' other arguments, which a member read does not reproduce. The UnknownPacketBaseClass
**	destructor copies 0x581610-0x581CC0, 0x581F70 and 0x5834F0 are too short to count.
*/
