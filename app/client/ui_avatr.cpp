// Earth & Beyond client (reconstruction): app\Client\ui_avatr.cpp. Notes at the end of the file.
#include "sclient.h"
#include "rendobj.h"
#include "ww3d.h"
#include "texture.h"
#include "..\..\wwlib\ref_ptr.h"
#include "refcount.h"
#include "random.h"
#include "camera.h"
#include "layer.h"
#include "dx8renderer.h"
#include "..\audio\soundlib.h"
#include "tutorial_manager.h"
#include "local_interface_sort.h"
#include <new>
#include "aabox.h"
#include "..\shared\avatar_desc.h"
#include "avatar.h"
class SignalMap;
class AABoxClass;
// gadget.cpp's gadget, gd_robj.h's model gadget (slot +0x08's answer), the buttons (gd_uimesh.h's
// ButtonGadgetClass) and the pulls' gadget (unknown_671300.h's Unknown_671300Class)
#include "gadget.h"
#include "gd_robj.h"
#include "gd_uimesh.h"
#include "unknown_671300.h"
#include "..\shared\auth_product.h"





















// (the pulls' gadget, 0x80 bytes, constructor 0x671300: unknown_671300.h's Unknown_671300Class)








#include "ui_avatr.h"	// AvatarCreationInterface; through unknown_585920.h UIAvatrPullClass (0x585920), UIAvatrUnknown2ECStruct and 0x5860B0



















// 0x5860B0 (unknown_585920.cpp): five blend weights from a point in 0 .. 1, written through its first argument
// (the client's 0x5860B0 reads the pointer from its first slot and returns nothing in eax)


#include "..\input\input.h"	// Unknown_42ECF0 (0x42ECF0: the pointer, 0..1)

#include "..\shared\ro_funcs.h"	// 0x495FD0, 0x496AE0, 0x496C00, 0x497300
#include "..\main\unknown_4441e0.h"	// TheRandom (0xBDBB84)

// The +0x8C object's +0x194 is avatar.h's AvatarClass (the view's AvatarRObj)









































#include "tasks\tsk_login.h"	// LoginTaskClass (the window's +0x90); it includes charview.h
















#include "charview.h"	// CharacterViewClass (the window's +0x8C)
#include "env_map_manager.h"	// EnvMapManagerClass (the view's +0x3A4: 0x760770)














































// The asset manager (*0xBFAEE0)
#include "assetmgr.h"	// WW3DAssetManager: 0xBFAEE0 is WW3DAssetManager::TheInstance (its constructor 0x91C2C0 stores it)




































// The window's +0x94: ship_pip.cpp's gadget (0xF4 bytes, vtable 0xB07DF4); its +0x54 is avatar.h's AvatarClass
#include "ship_pip.h"






























#include "fontmanager.h"	// FontSys, FontManagerClass (0xBE67C4) and fontdatabase.h's FontStringFilesClass (0xBE67BC)



// fontdatabase.h's FontStringFilesClass at 0xBE67BC (sclient.h declares the pointer), as ui_cpit.cpp does


// The gadget events' callbacks (SignalBaseClass's, unknown_signalbase.h: vtable 0xAEDB58) and what 0x65ECE0 returns
#include "unknown_signalbase.h"
typedef SignalBaseClass::CallbackClass UIAvatrCallbackBaseClass;	// NAME 1 [UIAvatrCallbackBaseClass]: neutral (D10)
// (FlashingGadgetEvent: gadget.h's; +0x00 the gadget, 0x55C280)



// (the signal map: unknown_signalbase.h's SignalMap, its Add / Remove)






// The window's buttons and their texts (0xB7AF84: 50 entries, the gadgets' order at +0x98)
struct UIAvatrPartStruct	// NAME 1: neutral (D10)
{
	const char *Button;		// NAME 1: neutral
	const char *Text;		// NAME 1: neutral
};
static UIAvatrPartStruct UIAvatrParts[50] = {	// NAME 1: neutral (D10)
	{ "gender_tab", "male_fe_avatar00" },
	{ "head_tab", "head_fe_avatar00" },
	{ "body_tab", "physique_fe_avatar00" },
	{ "random", "random_fe_avatar00" },
	{ "turn", NULL },
	{ "turn_left", NULL },
	{ "turn_right", NULL },
	{ "zoom_in", NULL },
	{ "zoom_out", NULL },
	{ "pan", NULL },
	{ "pan_up", NULL },
	{ "pan_down", NULL },
	{ "pan_left", NULL },
	{ "pan_right", NULL },
	{ "confirm", "confirm_fe_avatar00" },
	{ "exit", "exit_fe_avatar00" },
	{ "hair_left", "style_fe_avatar00" },			// 16: the head tab's
	{ "hair_right", "hair_title_fe_avatar00" },
	{ "beard_left", "beard_fe_avatar00" },
	{ "beard_right", "face_title_fe_avatar00" },
	{ "head_type_left", "head_type_fe_avatar00" },
	{ "head_type_right", "acc_title_fe_avatar00" },
	{ "face_left", "face_type_fe_avatar00" },
	{ "face_right", "face_type_fe_avatar00" },
	{ "tattoo_left", "details_fe_avatar00" },
	{ "tattoo_right", "details_fe_avatar00" },
	{ "eye_left", "glasses_fe_avatar00" },
	{ "eye_right", "glasses_fe_avatar00" },
	{ "ear_left", "ear_fe_avatar00" },
	{ "ear_right", "ear_fe_avatar00" },
	{ "hair_color", "hair_color_fe_avatar00" },
	{ "eye_color", "eye_color_fe_avatar00" },
	{ "skin_color", "skin_color_fe_avatar00" },
	{ "scale_in", "head_text_fe_avatar00" },
	{ "scale_out", NULL },
	{ "shirt_style_lef", "shirt_style_fe_avatar00" },	// 35: the body tab's
	{ "shirt_style_rig", "body_title_fe_avatar00" },
	{ "pant_style_left", "pant_style_fe_avatar00" },
	{ "pant_style_righ", "cloth_title_fe_avatar00" },
	{ "p_shirt_color", "p_shirt_color_fe_avatar00" },
	{ "s_shirt_color", "s_shirt_color_fe_avatar00" },
	{ "p_pant_color", "p_pant_color_fe_avatar00" },
	{ "s_pant_color", "s_pant_color_fe_avatar00" },
	{ "move_up", "height_text_fe_avatar00" },
	{ "move_down", "height_var_fe_avatar00" },
	{ "move_left", "weight_text_fe_avatar00" },
	{ "move_right", "weight_var_fe_avatar00" },
	{ "metal00", "metals_fe_avatar00" },
	{ "metal01", "body_text_fe_avatar00" },
	{ "metal02", NULL },
};
































































































// The window's FlashingGadgetEvent callback: SignalBaseClass::MemberCallback (vtable 0xAEF988 over 0xAEDB58; its
// members out of line after the window's: the destructor 0x55C4C0, 0x55C4E0, 0x55C500, 0x55C520, 0x55C5A0 and the
// deleting destructor 0x55C600)
typedef SignalBaseClass::MemberCallback<GadgetClass, AvatarCreationInterface, void (AvatarCreationInterface::*)(FlashingGadgetEvent *, GadgetClass *), FlashingGadgetEvent> UIAvatrCallbackClass;	// NAME 1 [UIAvatrCallbackClass]: neutral (D10)











#include "control_key_list.h"	// ControlKeyListClass: InterfaceMemberClass +0x4C (Add 0x721E60, Remove 0x721EF0), keyed by kernel.h's KernelEventClass









// (the parts' buttons, 0x675240: gd_uimesh.h's ButtonGadgetClass)



static const char *UIAvatrGenders[2] = { "AM", "AF" };	// 0xB7B114: the models' gender prefix  // NAME 1: neutral (D10)
static const char *UIAvatrRaces[3] = { "T", "J", "P" };		// 0xB7B11C: the models' race prefix  // NAME 1: neutral (D10)
static int UIAvatrEnvMaps[3] = { 100003, 100004, 100002 };	// 0xB7B128: the environment maps' base asset by race  // NAME 1: neutral (D10)

// The tutorial lines through Get_Instance() and Create_Peek in Set_Palette send both palette models' ~RefCountPtr out as
// 0x5543C0 / 0x554478; the +0x1BC pair's inline constructor holds the AvatarDescriptionClass this / EH state after +0x1C0 as the client
// 0x553AF0
AvatarCreationInterface::AvatarCreationInterface(UIViewClass *view, LayerClass &layer, bool keep) :
	InterfaceMemberClass(view, layer.Peek_Scene()),
	Layer(&layer),
	CurrentTab(TAB_NONE),
	CharacterView(NULL),
	LoginTask(NULL),
	ShipPip(NULL),
	BodyPull(NULL),
	BodyMorphPoint(0.5f, 0.5f),
	HeadPull(NULL),
	TattooOffset(0.5f, 0.5f, 1.0f),


	MaxZoom(1.0f),
	ColorPull(NULL),
	PartSelection(PART_HAIR, AVATAR_METAL_NONE),

	Unknown1C4(0),
	Unknown1C5(false),
	Unknown1C6(false),
	Unknown1C7(false),
	Unknown1C8(false),
	Unknown1C9(false),
	HasSavedOtherGender(false),
	HeadChooser(NULL),
	HairChooser(NULL),
	BeardChooser(NULL),
	FaceChooser(NULL),
	TattooChooser(NULL),
	GoggleChooser(NULL),
	EarChooser(NULL)
{
	int i;


	for (i = 0; i < 16; i++) Buttons[i] = NULL;
	for (i = 0; i < 19; i++) Buttons[i + 16] = NULL;
	for (i = 0; i < 15; i++) Buttons[i + 35] = NULL;
	for (i = 0; i < 7; i++) {
		ColorOffsets[i] = Vector2(0.5f, 0.5f);

	}
	CharacterView = View->Unknown_28();
	LoginTask = CharacterView->Unknown14->As_Login_Task();
	InterfaceSortScopeClass sort(this);
	CharacterView->Unknown_67A250();
	CharacterView->Unknown_67ACE0(0);
	CharacterView->Unknown_67AB20(0, "fe_avatar00");
	RefCountPtr<RenderObjClass> model = Create_Peek(CharacterView->Peek_Model());	// NAME 2 builder: the render object it peeks
	CharacterView->SceneCamera->Set_Clip_Planes(1.0f, 500.0f);
	if (CharacterView->ViewRObjs[1] == NULL) {
		CharacterView->Unknown_67AB20(1, "FE01C");
		CharacterView->Unknown_67A290(Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, -90.0f, -90.0f), 60.0f);
		CharacterView->Unknown_67A440(&CharacterView->Unknown088, false);
		CharacterView->Peek_Unknown194()->Unknown232 = true;
	}
	CharacterView->Unknown_67B4F0(false);
	Unknown_BE67BC->Load("fa_fe_avatar00.ini");
	TheFontManager->Add(model.Peek());

	for (i = 0; i < 16; i++) {
		RefCountPtr<RenderObjClass> sub = Create_Get(model->Get_Sub_Object_By_Name(UIAvatrParts[i].Button));
		Unknown_496AE0(sub.Peek(), 0);
		Buttons[i] = new ButtonGadgetClass(sub.Peek(), layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(Buttons[i], i + 1, View, 1, 0);
	}
	for (i = 0; i < 19; i++) {
		RefCountPtr<RenderObjClass> sub = Create_Get(model->Get_Sub_Object_By_Name(UIAvatrParts[i + 16].Button));
		Unknown_496AE0(sub.Peek(), 0);
		Buttons[i + 16] = new ButtonGadgetClass(sub.Peek(), layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(Buttons[i + 16], i + 18, View, 1, 0);
	}
	for (i = 0; i < 15; i++) {
		RefCountPtr<RenderObjClass> sub = Create_Get(model->Get_Sub_Object_By_Name(UIAvatrParts[i + 35].Button));
		Unknown_496AE0(sub.Peek(), 0);
		Buttons[i + 35] = new ButtonGadgetClass(sub.Peek(), layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(Buttons[i + 35], i + 38, View, 1, 0);
	}
	{
		RefCountPtr<RenderObjClass> sub = Create_Get(model->Get_Sub_Object_By_Name("turn_down"));
		if (sub) {
			sub->Set_Hidden(1);
		}
		sub = Create_Get(model->Get_Sub_Object_By_Name("turn_up"));
		if (sub) {
			sub->Set_Hidden(1);
		}
	}


		RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
		ShipPip = new ShipPIPClass(1);
		ShipPip->Unknown_74(desc->Desc.Race);
		ShipPip->Unknown_80C220(CharacterView);
		ShipPip->Unknown_65FFC0(1, NULL);
		ShipPip->Unknown_80C540(Vector2(640.0f, 480.0f), Vector3(0.0f, 0.0f, 0.0f), 0x1C);
		Unknown64.Unknown_6870E0(ShipPip, 0x36, View, 1, 0);
		ShipPip->Unknown_7C(Create_Peek(CharacterView->Peek_Unknown194()));


	Create_Choosers();
	KeyList.Add(KernelEventClass(0x1B), (void *)0x3A);
	KeyList.Add(KernelEventClass(0x0D), (void *)0xF);
	Create_Morph_Pulls();
	Create_Color_Pull();
	bool back = (LoginTask->Previous_Step == 6);	// NAME 2 builder
	if (back) {
		CharacterView->Unknown_67C200(ColorOffsets, 7, CharacterView->Peek_Unknown194()->Desc.Gender);
		CharacterView->Unknown_67C2E0(&BodyMorphPoint, CharacterView->Peek_Unknown194()->Desc.Gender);
		CharacterView->Unknown_67C340(&TattooOffset, CharacterView->Peek_Unknown194()->Desc.Gender);
	}
	if (!keep && !back) {
		Set_Palette("fa_skin_color.tga");
		Apply_Part_Color(2, 1, 0);
		Set_Palette("fa_avatar_color.tga");
		Apply_Part_Color(0, 1, 0);
		Apply_Part_Color(1, 1, 0);
		Apply_Part_Color(3, 1, 0);
		Apply_Part_Color(4, 1, 0);
		Apply_Part_Color(5, 1, 0);
		Apply_Part_Color(6, 1, 0);
	}


		CharacterView->Peek_Environment_Map_Manager()->Unknown_760770(UIAvatrEnvMaps[desc->Get_Desc()->Race], 1);
		CharacterView->Peek_Unknown194()->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager());
		CharacterView->Peek_Unknown194()->Unknown232 = true;
		ShipPip->Unknown_84(Create_Peek(CharacterView->Peek_Unknown194()));
	Show_Tab_Gadgets(0, true);
	if (ShipPip) {
		ShipPip->Enable(true);
	}
	Update_Gender_Text();
	Select_Tab(0);
	CharacterView->Stop_Speech();
	if (!TutorialManagerClass::Get_Instance()->Is_Completed("AvatarCreationIntro")) {
		CharacterView->Queue_Speech("1492_00_347se.mp3");
		TutorialManagerClass::Get_Instance()->Set_Completed("AvatarCreationIntro");
	}
	void (AvatarCreationInterface::*function)(FlashingGadgetEvent *, GadgetClass *) = &AvatarCreationInterface::On_Button_Flash;
	SignalMap *notifier = &GadgetClass::Get_Signal_Map();
	notifier->connect(NULL, new UIAvatrCallbackClass(this, function));
}

// 0x554B50
AvatarCreationInterface::~AvatarCreationInterface()
{
	Deactivate();
	if (ColorPull) {
		delete ColorPull;
		ColorPull = NULL;
	}
	if (HeadPull) {
		delete HeadPull;
		HeadPull = NULL;
	}
	if (BodyPull) {
		delete BodyPull;
		BodyPull = NULL;
	}
	ShipPip->Unknown_80();
	ShipPip->Unknown_80C180();
	Unknown64.Remove_Gadget(ShipPip);
	Destroy_Choosers();
	TheFontManager->Remove(CharacterView->Peek_Model());
	Unknown_BE67BC->Unload("fa_fe_avatar00.ini");
	CharacterView->Unknown_67A9B0(0);
	void (AvatarCreationInterface::*function)(FlashingGadgetEvent *, GadgetClass *) = &AvatarCreationInterface::On_Button_Flash;
	SignalMap *notifier = &GadgetClass::Get_Signal_Map();
	UIAvatrCallbackClass callback(this, function);
	notifier->disconnect(0, callback);
}

// 0x554D60
void AvatarCreationInterface::Update_Render()
{
	Update_Held_Buttons();
	if (CharacterView->Unknown_67B2B0()) {
		Unknown1C5 = false;
	}
	if (CharacterView->Unknown34->Active && !Unknown1C5) {
		Unknown1C5 = true;
		Show_Tab_Gadgets(0, false);
		if (ShipPip) ShipPip->Enable(false);
	} else if (!CharacterView->Unknown34->Active && Unknown1C5) {
		Unknown1C5 = false;
		Show_Tab_Gadgets(0, true);
		if (ShipPip) ShipPip->Enable(true);
	}
	if (CurrentTab == TAB_BODY) {
		Update_Morph_Pull(MORPH_PULL_BODY);
	} else if (CurrentTab == TAB_HEAD) {
		Update_Morph_Pull(MORPH_PULL_HEAD);
	}
	Update_Morph_Text();
	Update_Color();
	Rotate_Metal_Buttons();
	ShipPip->Unknown_78();
	((AvatarClass *)ShipPip->Unknown054.Peek())->Unknown_1C4();
}

// The cases in the client's body order (jump table 0x555B20 by address: 4, 1, 2, 3, 0xF, 0x10, 0x3A, 5, 0xA, ...),
// each ending in its own sound + return (the client's two cross-jumped ButtonClick02 tails 0x555A1B / 0x555AAB,
// taken by alternate cases); the choices, envmaps and the +0x1CD flag through the view's / chooser's inline
// accessors (as 0x559010 / 0x5591E0: the six tutorial names' basic_string assign goes out of line as the client's);
// 0x55A550's bool as false; the helper's model ~RefCountPtr is out of line at both palette cases as the client's
// 0x4740B0 (its palette's stays inline; the two dead Peek_Model() reads once after case 0x22 are no longer
// needed: BD1, 2026-11-30). attempts.py show 0x554E80
// 0x554E80
bool AvatarCreationInterface::Process_Input(int key)
{
	if (Unknown1C4 || Unknown1C5 || Unknown1C6 || Unknown1C7 || Unknown1C8 || Unknown1C9) {
		return(false);
	}
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	switch (key) {
		case AVATR_BTN_RANDOM:
			Randomize_Avatar();
			ShipPip->Unknown_84(desc);
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			return(true);
		case AVATR_BTN_GENDER_TAB:
			Switch_Gender();
			Select_Tab(TAB_GENDER);
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			return(true);
		case AVATR_BTN_HEAD_TAB:
			Select_Tab(TAB_HEAD);
			Update_Buttons();
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			CharacterView->Stop_Speech();
			if (!TutorialManagerClass::TheTutorialManager->Is_Completed("AvatarCreationHead")) {
				CharacterView->Queue_Speech("1492_00_351se.mp3");
				CharacterView->Queue_Speech("1492_00_352se.mp3");
				CharacterView->Queue_Speech("1492_00_353se.mp3");
				TutorialManagerClass::TheTutorialManager->Set_Completed("AvatarCreationHead");
			}
			return(true);
		case AVATR_BTN_BODY_TAB:
			Select_Tab(TAB_BODY);
			Update_Buttons();
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			CharacterView->Stop_Speech();
			if (!TutorialManagerClass::TheTutorialManager->Is_Completed("AvatarCreationBody")) {
				CharacterView->Queue_Speech("1492_00_355se.mp3");
				CharacterView->Queue_Speech("1492_00_356se.mp3");
				CharacterView->Queue_Speech("1492_00_357se.mp3");
				TutorialManagerClass::TheTutorialManager->Set_Completed("AvatarCreationBody");
			}
			return(true);
		case AVATR_BTN_CONFIRM:
			Save_Description();
			CharacterView->Unknown_67A3F0();
			CharacterView->Unknown_67ACE0(1);
			CharacterView->Set_Unknown1CD(true);
			LoginTask->Go_Next_Step();
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			CharacterView->Stop_Speech();
			return(true);
		case AVATR_BTN_EXIT:
			CharacterView->Unknown_67A3F0();
			CharacterView->Unknown_67ACE0(1);
			CharacterView->Unknown_67ACE0(4);
			CharacterView->Remove_Narrator();
			CharacterView->Set_Unknown1CD(true);
			LoginTask->Go_Back_Step();
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			CharacterView->Stop_Speech();
			return(true);
		case AVATR_BTN_OPTION:
			CharacterView->Unknown_67B270();
			Unknown1C5 = true;
			CharacterView->Stop_Speech();
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			return(true);
		case AVATR_BTN_TURN:
			ShipPip->Unknown_8C();
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_PAN:
			ShipPip->Unknown_88();
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_HAIR_LEFT:
			Cycle_Hair(CYCLE_PREV);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_HAIR_RIGHT:
			Cycle_Hair(CYCLE_NEXT);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_BEARD_LEFT:
			Cycle_Beard(CYCLE_PREV);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_BEARD_RIGHT:
			Cycle_Beard(CYCLE_NEXT);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_HEAD_LEFT:
			HeadChooser->Unknown_585CC0(); desc->Load_Head(HeadChooser->Get_Value()); desc->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager());
			ShipPip->Unknown_84(desc); SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_HEAD_RIGHT:
			HeadChooser->Unknown_585C90(); desc->Load_Head(HeadChooser->Get_Value()); desc->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager());
			ShipPip->Unknown_84(desc); SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_FACE_LEFT:
			FaceChooser->Unknown_585CC0(); desc->Set_Face_Texture(FaceChooser->Get_Value());
			ShipPip->Unknown_84(desc); SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_FACE_RIGHT:
			FaceChooser->Unknown_585C90(); desc->Set_Face_Texture(FaceChooser->Get_Value());
			ShipPip->Unknown_84(desc); SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_TATTOO_LEFT:
			TattooChooser->Unknown_585CC0(); desc->Set_Tattoo_Texture(TattooChooser->Get_Value()); Update_Facial_Feature();
			ShipPip->Unknown_84(desc); SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_TATTOO_RIGHT:
			TattooChooser->Unknown_585C90(); desc->Set_Tattoo_Texture(TattooChooser->Get_Value()); Update_Facial_Feature();
			ShipPip->Unknown_84(desc); SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_EYE_LEFT:
			GoggleChooser->Unknown_585CC0(); desc->Set_Goggles(GoggleChooser->Get_Value(), 1); TheDX8MeshRenderer.Invalidate();
			desc->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager()); ShipPip->Unknown_84(desc); SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_EYE_RIGHT:
			GoggleChooser->Unknown_585C90(); desc->Set_Goggles(GoggleChooser->Get_Value(), 1); TheDX8MeshRenderer.Invalidate();
			desc->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager()); ShipPip->Unknown_84(desc); SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_EAR_LEFT:
			EarChooser->Unknown_585CC0(); desc->Set_Ear(EarChooser->Get_Value(), 1); TheDX8MeshRenderer.Invalidate();
			desc->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager()); ShipPip->Unknown_84(desc); SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_EAR_RIGHT:
			EarChooser->Unknown_585C90(); desc->Set_Ear(EarChooser->Get_Value(), 1); TheDX8MeshRenderer.Invalidate();
			desc->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager()); ShipPip->Unknown_84(desc); SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_HAIR_COLOR:
		case AVATR_BTN_EYE_COLOR:
			Set_Palette("fa_avatar_color.tga");
			Select_Color_Part(key);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_SKIN_COLOR:
			Set_Palette("fa_skin_color.tga");
			Select_Color_Part(key);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_BODY_TYPE_LEFT:
			Cycle_Body_Type(CYCLE_PREV);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_BODY_TYPE_RIGHT:
			Cycle_Body_Type(CYCLE_NEXT);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_PANTS_TYPE_LEFT:
			Cycle_Pants_Type(CYCLE_PREV);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_PANTS_TYPE_RIGHT:
			Cycle_Pants_Type(CYCLE_NEXT);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_SHIRT_PRIMARY_COLOR:
		case AVATR_BTN_SHIRT_SECONDARY_COLOR:
		case AVATR_BTN_PANTS_PRIMARY_COLOR:
		case AVATR_BTN_PANTS_SECONDARY_COLOR:
			Select_Color_Part(key);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_MOVE_UP:
			Move_Pull(MORPH_PULL_BODY, false, 0.0f, 0.05f);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_MOVE_DOWN:
			Move_Pull(MORPH_PULL_BODY, false, 0.0f, -0.05f);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_MOVE_LEFT:
			Move_Pull(MORPH_PULL_BODY, false, -0.05f, 0.0f);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_MOVE_RIGHT:
			Move_Pull(MORPH_PULL_BODY, false, 0.05f, 0.0f);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_METAL_CHROME:
			Set_Metal(AVATAR_METAL_CHROME);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		case AVATR_BTN_METAL_BRONZE:
			Set_Metal(AVATAR_METAL_BRONZE);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			return(true);
		case AVATR_BTN_METAL_COPPER:
			Set_Metal(AVATAR_METAL_COPPER);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); return(true);
		default:
			return(false);
	}
	SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
	return(true);
}

// 0x555F60
void AvatarCreationInterface::Set_Palette_Texture(int text)
{
	const char *names[] = { "text1", "text2", "Text3", "text4", "Text5", "Text6", "text7" };
	RefCountPtr<RenderObjClass> palette = Create_Get(CharacterView->Peek_Model()->Get_Sub_Object_By_Name("COLOR_PALETTE"));	// NAME 2 builder
	if (palette) {
		RefCountPtr<TextureClass> texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture(names[text], MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
		if (texture) {
			Unknown_495FD0(palette.Peek(), texture.Peek(), 0);
		}
	}
}

// 0x5560E0
void AvatarCreationInterface::Create_Color_Pull()
{
	ColorPull = new UIAvatrPullClass;
	RenderObjClass *palette = CharacterView->Peek_Model()->Get_Sub_Object_By_Name("COLOR_PALETTE");	// NAME 2 builder
	Unknown_496AE0(palette, 0);
	ColorPull->Gadget = new Unknown_671300Class(palette, 0, *Layer, 0, 0, 0);
	ColorPull->Gadget->Unknown2C_0A = 1;
	ColorPull->Unknown_5859A0();
	palette->Release_Ref();
	ColorPull->Pull = CharacterView->Peek_Model()->Get_Sub_Object_By_Name("PULL_COLOR");
	Unknown_496AE0(ColorPull->Pull, 1);
	Unknown64.Unknown_6870E0(ColorPull->Gadget, 0x39, View, 1, 1);
	Update_Color_Pull();
}

// 0x556290
void AvatarCreationInterface::Create_Morph_Pulls()
{
	BodyPull = new UIAvatrPullClass;
	HeadPull = new UIAvatrPullClass;
	RefCountPtr<RenderObjClass> area = Create_Get(CharacterView->Peek_Model()->Get_Sub_Object_By_Name("BODY_AREA"));	// NAME 2 builder
	Unknown_496AE0(area.Peek(), 0);
	BodyPull->Gadget = new Unknown_671300Class(area.Peek(), 0, *Layer, 0, 0, 0);
	BodyPull->Gadget->Unknown2C_0A = 1;
	BodyPull->Unknown_5859A0();
	BodyPull->Pull = CharacterView->Peek_Model()->Get_Sub_Object_By_Name("BODY_PULL");
	Unknown_496AE0(BodyPull->Pull, 1);
	Unknown64.Unknown_6870E0(BodyPull->Gadget, 0x37, View, 1, 1);
	area = Create_Get(CharacterView->Peek_Model()->Get_Sub_Object_By_Name("HEAD_AREA"));
	Unknown_496AE0(area.Peek(), 0);
	HeadPull->Gadget = new Unknown_671300Class(area.Peek(), 0, *Layer, 0, 0, 0);
	HeadPull->Gadget->Unknown2C_0A = 1;
	HeadPull->Unknown_5859A0();
	HeadPull->Pull = CharacterView->Peek_Model()->Get_Sub_Object_By_Name("HEAD_PULL");
	Unknown_496AE0(HeadPull->Pull, 1);
	Unknown64.Unknown_6870E0(HeadPull->Gadget, 0x38, View, 1, 1);
}

// 0x556630
void AvatarCreationInterface::Show_Tab_Gadgets(int tab, bool on)
{
	RefCountPtr<RenderObjClass> model = Create_Peek(CharacterView->Peek_Model());	// NAME 2 builder: the render object it peeks
	int i;
	switch (tab) {
		case 0:
			if (ColorPull) {
				ColorPull->Gadget->Enable(false);
				ColorPull->Gadget->Unknown_8C(true);
				ColorPull->Pull->Set_Hidden(true);
			}
			if (BodyPull) {
				BodyPull->Gadget->Enable(false);
				BodyPull->Gadget->Unknown_8C(true);
				BodyPull->Pull->Set_Hidden(true);
			}
			if (HeadPull) {
				HeadPull->Gadget->Enable(false);
				HeadPull->Gadget->Unknown_8C(true);
				HeadPull->Pull->Set_Hidden(true);
			}
			break;
		case 1:
			{
				for (i = 16; i < 35; i++) {
					Buttons[i]->Enable(on);
					Buttons[i]->Unknown_8C(!on);
					if (UIAvatrParts[i].Text) {
						FontSys *text = TheFontManager->Get_Style(UIAvatrParts[i].Text, model.Peek());
						if (text) text->Set_Hidden(!on);
					}
				}
				if (ColorPull) {
					ColorPull->Gadget->Enable(on);
					ColorPull->Gadget->Unknown_8C(!on);
					ColorPull->Pull->Set_Hidden(!on);
				}
				if (BodyPull) {
					BodyPull->Gadget->Enable(false);
					BodyPull->Gadget->Unknown_8C(true);
					BodyPull->Pull->Set_Hidden(true);
				}
				RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
				if (desc->Desc.Gender == 1) {
					Buttons[18]->Enable(false);
					Buttons[18]->Unknown_8C(true);
					Buttons[19]->Enable(false);
					Buttons[19]->Unknown_8C(true);
					FontSys *text = TheFontManager->Get_Style("beard_fe_avatar00", model.Peek());
					if (text) text->Set_Hidden(true);
				}
			}
			break;
		case 2:
			for (i = 35; i < 50; i++) {
				Buttons[i]->Enable(on);
				Buttons[i]->Unknown_8C(!on);
				if (UIAvatrParts[i].Text) {
					FontSys *text = TheFontManager->Get_Style(UIAvatrParts[i].Text, model.Peek());
					if (text) text->Set_Hidden(!on);
				}
			}
			if (ColorPull) {
				ColorPull->Gadget->Enable(on);
				ColorPull->Gadget->Unknown_8C(!on);
				ColorPull->Pull->Set_Hidden(!on);
			}
			if (BodyPull) {
				BodyPull->Gadget->Enable(on);
				BodyPull->Gadget->Unknown_8C(!on);
				BodyPull->Pull->Set_Hidden(!on);
			}
			if (HeadPull) {
				HeadPull->Gadget->Enable(false);
				HeadPull->Gadget->Unknown_8C(true);
				HeadPull->Pull->Set_Hidden(true);
			}
			break;
	}
}

// The tab switch (as ui_avatar_cust.cpp's 0x54DFE0): the palette helper's two ~RefCountPtr out of line (0x4740B0) in both inlined copies
// 0x556B20
void AvatarCreationInterface::Select_Tab(int tab)
{
	if (CurrentTab == tab && (tab == 1 || tab == 2)) {
		return;
	}
	CurrentTab = tab;
	RefCountPtr<RenderObjClass> model = Create_Peek(CharacterView->Peek_Model());	// NAME 2 builder: the render object it peeks
	RefCountPtr<RenderObjClass> frame = Create_Get(model->Get_Sub_Object_By_Name("FRAME_COLOR"));
	switch (tab) {
		case 0:
			Show_Tab_Gadgets(1, false);
			Show_Tab_Gadgets(2, false);
			Show_Tab_Gadgets(0, true);
			if (frame) frame->Set_Hidden(true);
			Select_Color_Part(0x20);
			ShipPip->Set_Near_View(false);
			ShipPip->Unknown_88();
			ShipPip->Unknown_8C();
			{ AvatarClass *avatar = (AvatarClass *)ShipPip->Peek_Model(); avatar->Set_Head_Mode(false);	// NAME 2 builder
			}
			break;
		case 1:
			Show_Tab_Gadgets(0, false);
			Show_Tab_Gadgets(2, false);
			Show_Tab_Gadgets(1, true);
			Update_Facial_Feature();
			Move_Pull(1, 0, 0, 0);
			if (frame) frame->Set_Hidden(false);
			Select_Color_Part(0x20);
			Set_Palette("fa_avatar_color.tga");
			ShipPip->Set_Near_View(true);
			ShipPip->Unknown_88();
			ShipPip->Unknown_8C();
			{ AvatarClass *avatar = (AvatarClass *)ShipPip->Peek_Model(); avatar->Set_Head_Mode(true);	// NAME 2 builder
			}
			break;
		case 2:
			Show_Tab_Gadgets(0, false);
			Show_Tab_Gadgets(1, false);
			Show_Tab_Gadgets(2, true);
			Move_Pull(0, 0, 0, 0);
			if (frame) frame->Set_Hidden(false);
			Select_Color_Part(0x2A);
			Set_Palette("fa_avatar_color.tga");
			ShipPip->Set_Near_View(false);
			ShipPip->Unknown_88();
			ShipPip->Unknown_8C();
			{ AvatarClass *avatar = (AvatarClass *)ShipPip->Peek_Model(); avatar->Set_Head_Mode(false);	// NAME 2 builder
			}
			break;
	}
}

// The bottom buttons held (gadget.cpp's 0xBE5F24 / 0xBE5F28) into the pip's turn / pan / zoom rates; the rates are .rdata constants (0xAEF964-0xAEF96C)
// 0x556F80
void AvatarCreationInterface::Update_Held_Buttons()
{ static const float turn = 2.0f; static const float pan = 0.75f; static const float zoom = 1.0f;
	if (LeftStuckOn == Buttons[5] ? true : RightStuckOn == Buttons[5]) {
		ShipPip->Set_Turn_Speed_X(-turn);
	} else if (LeftStuckOn == Buttons[6] ? true : RightStuckOn == Buttons[6]) {
		ShipPip->Set_Turn_Speed_X(turn);
	} else {
		ShipPip->TurnSpeedX = 0.0f;
		ShipPip->TurnSpeedY = 0.0f;
	}
	if (LeftStuckOn == Buttons[13] ? true : RightStuckOn == Buttons[13]) {
		ShipPip->Set_Pan_Speed_X(-pan);
	} else if (LeftStuckOn == Buttons[12] ? true : RightStuckOn == Buttons[12]) {
		ShipPip->Set_Pan_Speed_X(pan);
	} else if (LeftStuckOn == Buttons[10] ? true : RightStuckOn == Buttons[10]) {
		ShipPip->Set_Pan_Speed_Y(-pan);
	} else if (LeftStuckOn == Buttons[11] ? true : RightStuckOn == Buttons[11]) {
		ShipPip->Set_Pan_Speed_Y(pan);
	} else {
		ShipPip->PanSpeedX = 0.0f;
		ShipPip->PanSpeedY = 0.0f;
	}
	if (LeftStuckOn == Buttons[7] ? true : RightStuckOn == Buttons[7]) {
		ShipPip->Set_Zoom_Speed(-zoom);
	} else if (LeftStuckOn == Buttons[8] ? true : RightStuckOn == Buttons[8]) {
		ShipPip->Set_Zoom_Speed(zoom);
	} else {
		ShipPip->ZoomSpeed = 0.0f;
	}
	if (CurrentTab == TAB_HEAD) {
		if (LeftStuckOn == Buttons[33] ? true : RightStuckOn == Buttons[33]) {
			Zoom_Tattoo(CYCLE_PREV);
			return;
		}
		if (LeftStuckOn == Buttons[34] ? true : RightStuckOn == Buttons[34]) {
			Zoom_Tattoo(CYCLE_NEXT);
		}
	}
}

// 0x5571D0
void AvatarCreationInterface::Update_Dialog_State()
{
	Update_Held_Buttons();
	if (CharacterView->Unknown_67B2B0()) {
		Unknown1C5 = false;
	}
	if (CharacterView->Unknown34->Active && !Unknown1C5) {
		Unknown1C5 = true;
		Show_Tab_Gadgets(0, false);
		if (ShipPip) ShipPip->Enable(false);
	} else if (!CharacterView->Unknown34->Active && Unknown1C5) {
		Unknown1C5 = false;
		Show_Tab_Gadgets(0, true);
		if (ShipPip) ShipPip->Enable(true);
	}
}

// Random Appearance (exact, B36: each count through Get_Unknown20(), the palettes through Set_Palette's layer): the head
// and face on tabs 0 / 1, the body and clothes on tabs 0 / 2, each choice from 0 to its count; a female avatar has hair and no beard
// 0x557290
void AvatarCreationInterface::Randomize_Avatar()
{
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	int gender = desc->Desc.Gender;
	if (CurrentTab == 0 || CurrentTab == 1) {
		desc->Load_Head(TheRandom(0, HeadChooser->Get_Unknown20()));
		if (gender == 1) {
			desc->Set_Hair(TheRandom(1, HairChooser->Get_Unknown20()), true);
			desc->Set_Beard(0, true);
		} else {
			desc->Set_Hair(TheRandom(0, HairChooser->Get_Unknown20()), true);
			desc->Set_Beard(TheRandom(0, BeardChooser->Get_Unknown20()), true);
		}
		desc->Set_Goggles(TheRandom(0, GoggleChooser->Get_Unknown20()), true);
		desc->Set_Ear(TheRandom(0, EarChooser->Get_Unknown20()), true);
		Set_Palette("fa_skin_color.tga");
		Apply_Part_Color(2, 0, 0);
		Set_Palette("fa_avatar_color.tga");
		Apply_Part_Color(0, 0, 0);
		Apply_Part_Color(1, 0, 0);
		desc->Set_Face_Texture(TheRandom(0, FaceChooser->Get_Unknown20()));
		Randomize_Head();
		Move_Pull(1, false, 0.0f, 0.0f);
	}
	if (CurrentTab == 0 || CurrentTab == 2) {
		int body = TheRandom(0, 2);
		int pants = TheRandom(0, 2);
		desc->Load_Body(body, pants, true);
		Set_Palette("fa_avatar_color.tga");
		Apply_Part_Color(3, 0, 0);
		Apply_Part_Color(4, 0, 0);
		Apply_Part_Color(5, 0, 0);
		Apply_Part_Color(6, 0, 0);
		Randomize_Body();
		Move_Pull(0, false, 0.0f, 0.0f);
	}
	Save_Description();
	desc->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager());
	if (PartSelection.Part == 2) {
		Set_Palette("fa_skin_color.tga");
	} else {
		Set_Palette("fa_avatar_color.tga");
	}
}

// A colour from the palette at a point (the cases in the client's jump-table order, stored or the description's per case, two 0x496C00 calls): the description's
// default (a = 1, b = 0), the one kept for the part (b = 1) or a random one (a = 0, then a random metal too))
// 0x557950
void AvatarCreationInterface::Apply_Part_Color(int which, bool keep, bool stored)
{
	RefCountPtr<RenderObjClass> model = Create_Peek(CharacterView->Peek_Model());	// NAME 2 builder: the render object it peeks
	RefCountPtr<AvatarClass> avatar = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	if (avatar.Peek() != NULL) {


	Vector2 uv;
	if (keep) {
		switch (which) {
			case 1: if (stored) uv = ColorOffsets[1]; else uv = avatar->Desc.Get_Eye_Offset(); break;
			case 0: if (stored) uv = ColorOffsets[0]; else uv = avatar->Desc.Get_Hair_Offset(); break;
			case 2: if (stored) uv = ColorOffsets[2]; else uv = avatar->Desc.Get_Skin_Offset(); break;
			case 3: if (stored) uv = ColorOffsets[3]; else uv = avatar->Desc.Get_Shirt_Primary_Offset(); break;
			case 4: if (stored) uv = ColorOffsets[4]; else uv = avatar->Desc.Get_Shirt_Secondary_Offset(); break;
			case 5: if (stored) uv = ColorOffsets[5]; else uv = avatar->Desc.Get_Pants_Primary_Offset(); break;
			case 6: if (stored) uv = ColorOffsets[6]; else uv = avatar->Desc.Get_Pants_Secondary_Offset(); break;
		}
	} else {
		uv.X = TheRandom(0, 100) * 0.01f;
		uv.Y = TheRandom(0, 100) * 0.01f;
	}


	RefCountPtr<RenderObjClass> palette = Create_Get(model->Get_Sub_Object_By_Name("COLOR_PALETTE"));
	Vector3 color;
	if (stored) Unknown_496C00(palette.Peek(), uv.X, 1.0f - uv.Y, &color); else Unknown_496C00(palette.Peek(), uv.X, uv.Y, &color);
	switch (which) {
		case 1: avatar->Set_Eye_Color(color); break;
		case 0: avatar->Set_Hair_Color(color, true); break;
		case 2: avatar->Set_Part_Color(0, color); break;
		case 3: avatar->Set_Part_Color(1, color); if (!keep) avatar->Set_Part_Metal(1, TheRandom(-1, 2)); break;
		case 4: avatar->Set_Part_Color(2, color); if (!keep) avatar->Set_Part_Metal(2, TheRandom(-1, 2)); break;
		case 5: avatar->Set_Part_Color(3, color); if (!keep) avatar->Set_Part_Metal(3, TheRandom(-1, 2)); break;
		case 6: avatar->Set_Part_Color(4, color); if (!keep) avatar->Set_Part_Metal(4, TheRandom(-1, 2)); break;
	}
	ColorOffsets[which].X = uv.X;
	ColorOffsets[which].Y = stored ? uv.Y : 1.0f - uv.Y;
	Update_Color_Pull(); }
}

// 0x558060
void AvatarCreationInterface::Randomize_Body()
{
	Vector2 uv;
	uv.X = TheRandom(0, 100) * 0.01f;
	uv.Y = TheRandom(0, 100) * 0.01f;
	float body[5]; Unknown_5860B0(body, uv);
	float face[5]; Unknown_5860B0(face, uv);
	CharacterView->Peek_Unknown194()->Set_Head_Morph(body);
	CharacterView->Peek_Unknown194()->Set_Body_Morph(face);
	BodyMorphPoint = uv;
}

// 0x558170
void AvatarCreationInterface::Randomize_Head()
{
	int count = TattooChooser->MaxChoice;	// NAME 2 builder
	int type = TheRandom(0, count);
	CharacterView->Peek_Unknown194()->Set_Tattoo_Texture(type);
	Update_Facial_Feature();
	if (type == 3) {
		TattooOffset.X = 0.5f;
		TattooOffset.Y = 0.5f;
		TattooOffset.Z = 1.0f;
		Zoom_Tattoo(0);
		return;
	}
	TattooOffset.X = TheRandom(0, 100) * 0.01f;
	TattooOffset.Y = TheRandom(0, 100) * 0.01f;
	TattooOffset.Z = TheRandom(5, (int)(MaxZoom * 10.0f)) * 0.1f;
	Zoom_Tattoo(0);
}

// 0x5582A0 (the gender button: the offsets saved for the old
// gender; the other gender's avatar kept at +0x1CC comes back (+0x2D8), or the first time a copy of this one
// in the other gender with the palettes' default colours; the old description is then kept at +0x1CC)
// (the avatars' descriptions through Get_Desc(): with the member read directly the last ~RefCountPtr<AvatarClass> is called, the client inlines it)
void AvatarCreationInterface::Switch_Gender()
{
	RefCountPtr<RenderObjClass> model = Create_Peek(CharacterView->Peek_Model());	// NAME 2 builder: the render object it peeks
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	AvatarDescriptionClass old(*desc->Get_Desc());	// NAME 2 builder: the description before the switch
	CharacterView->Unknown_67C270(ColorOffsets, 7, old.Gender);
	Vector2 *v164 = &BodyMorphPoint;	// NAME 2 builder
	CharacterView->Unknown_67C310(v164, old.Gender);
	Vector3 *v170 = &TattooOffset;	// NAME 2 builder
	CharacterView->Unknown_67C380(v170, old.Gender);
	desc->Get_Desc()->Gender = (desc->Get_Desc()->Gender == 0);
	Update_Gender_Text();
	if (HasSavedOtherGender) {
		CharacterView->Unknown_67A3F0();
		CharacterView->Unknown_67A440(&SavedOtherGenderDesc, false);
		Create_Choosers();
		CharacterView->Unknown_67C200(ColorOffsets, 7, SavedOtherGenderDesc.Gender);
		CharacterView->Unknown_67C2E0(v164, SavedOtherGenderDesc.Gender);
		CharacterView->Unknown_67C340(v170, SavedOtherGenderDesc.Gender);
	} else {
		AvatarDescriptionClass copy(*desc->Get_Desc());	// NAME 2 builder: the description in the other gender
		CharacterView->Unknown_67A3F0();
		CharacterView->Unknown_67A440(&copy, true);
		Create_Choosers();
		Set_Palette("fa_skin_color.tga");
		Apply_Part_Color(2, 1, 0);
		Set_Palette("fa_avatar_color.tga");
		Apply_Part_Color(0, 1, 0);
		Apply_Part_Color(1, 1, 0);
		Apply_Part_Color(3, 1, 0);
		Apply_Part_Color(4, 1, 0);
		Apply_Part_Color(5, 1, 0);
		Apply_Part_Color(6, 1, 0);
		v164->X = 0.5f;
		v164->Y = 0.5f;
		v170->X = 0.5f;
		v170->Y = 0.5f;
		v170->Z = 1.0f;
	}
	SavedOtherGenderDesc = old;
	HasSavedOtherGender = true;
	Save_Description();
	RefCountPtr<AvatarClass> avatar = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	avatar->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager());
	avatar->Unknown232 = true;
	ShipPip->Unknown_84(avatar);
	CharacterView->Stop_Speech();
	if (avatar->Get_Desc()->Gender == 1) {
		CharacterView->Queue_Speech("1492_00_350se.mp3");
	} else {
		CharacterView->Queue_Speech("1492_00_349se.mp3");
	}
}

// Both types read up front, the step as --x < 0; the envmaps through the inline Peek_Environment_Map_Manager() (the client's eax / edx)
// 0x558D30
void AvatarCreationInterface::Cycle_Body_Type(int dir)
{
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	int body = desc->Desc.Body_Type;
	int pants = desc->Desc.Pants_Type;
	if (dir == 2) {
		body = (body + 1) % 3;
	} else if (dir == 1) {
		if (--body < 0) {
			body = 2;
		}
	}
	desc->Load_Body(body, pants, true);
	desc->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager());
	ShipPip->Unknown_84(desc);
}

// As 0x558D30's
// 0x558EA0
void AvatarCreationInterface::Cycle_Pants_Type(int dir)
{
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	int body = desc->Desc.Body_Type;
	int pants = desc->Desc.Pants_Type;
	if (dir == 2) {
		pants = (pants + 1) % 3;
	} else if (dir == 1) {
		if (--pants < 0) {
			pants = 2;
		}
	}
	desc->Load_Body(body, pants, true);
	desc->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager());
	ShipPip->Unknown_84(desc);
}

// A female avatar skips hair 0 (the client calls itself again); the choice and the envmaps through inline getters
// 0x559010
void AvatarCreationInterface::Cycle_Hair(int dir)
{
	if (dir == 1) {
		HairChooser->Unknown_585CC0();
	} else {
		HairChooser->Unknown_585C90();
	}
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	if (desc->Desc.Gender == 1 && HairChooser->Unknown18 == 0) {
		Cycle_Hair(dir);
		return;
	}
	CharacterView->Peek_Unknown194()->Set_Hair(HairChooser->Get_Value(), true);
	desc->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager());
	ShipPip->Unknown_84(desc);
}

// The choice and the envmaps through inline getters (the client's load order)
// 0x5591E0
void AvatarCreationInterface::Cycle_Beard(int dir)
{
	if (dir == 1) {
		BeardChooser->Unknown_585CC0();
	} else {
		BeardChooser->Unknown_585C90();
	}
	CharacterView->Peek_Unknown194()->Set_Beard(BeardChooser->Get_Value(), true);
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	desc->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager());
	ShipPip->Unknown_84(desc);
}

// The avatar's Desc through avatar.h's Get_Desc, out of line in the client (0x559490, emitted here)
// 0x559350
void AvatarCreationInterface::Save_Description()
{
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	CharacterView->Set_Avatar_Description(*desc->Get_Desc());
	CharacterView->Unknown_67C270(ColorOffsets, 7, desc->Desc.Gender);
	CharacterView->Unknown_67C310(&BodyMorphPoint, desc->Desc.Gender);
	CharacterView->Unknown_67C380(&TattooOffset, desc->Desc.Gender);
}

// From the client's 0x5594B0 (AvatarDescriptionClass's assignment)
// 0x5594B0
void CharacterViewClass::Set_Avatar_Description(AvatarDescriptionClass desc)
{
	Unknown088 = desc;
}

// 0x5598A0
void AvatarCreationInterface::Show_Shared_Gadgets()
{
	Show_Tab_Gadgets(0, true);
	if (ShipPip) ShipPip->Enable(true);
}

// 0x5598D0
void AvatarCreationInterface::Hide_Shared_Gadgets()
{
	Show_Tab_Gadgets(0, false);
	if (ShipPip) ShipPip->Enable(false);
}

// The seven choosers from the model, their names from the gender and race read at each use (the client keeps no locals)
// 0x559900
void AvatarCreationInterface::Create_Choosers()
{
	char name[64];
	char texture[64];
	Destroy_Choosers();
	RefCountPtr<RenderObjClass> model = Create_Peek(CharacterView->Peek_Model());	// NAME 2 builder: the render object it peeks
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder


	_snprintf(name, sizeof(name), "%s%shead", UIAvatrGenders[desc->Desc.Gender], UIAvatrRaces[desc->Desc.Race]);
	HeadChooser = new UIAvatrUnknown2ECStruct(model.Peek(), name, NULL, "HEAD", false);
	HeadChooser->Set_Choice(desc->Desc.Head_Type);
	HeadChooser->Unknown_585D10();
	_snprintf(name, sizeof(name), "%s%shair", UIAvatrGenders[desc->Desc.Gender], UIAvatrRaces[desc->Desc.Race]);
	HairChooser = new UIAvatrUnknown2ECStruct(model.Peek(), name, NULL, "HAIR", false);
	HairChooser->Set_Choice(desc->Desc.Hair_Num);
	HairChooser->Unknown_585D10();
	_snprintf(name, sizeof(name), "%s%sbeard", UIAvatrGenders[desc->Desc.Gender], UIAvatrRaces[desc->Desc.Race]);
	BeardChooser = new UIAvatrUnknown2ECStruct(model.Peek(), name, NULL, "BEARD", false);
	BeardChooser->Set_Choice(desc->Desc.Beard_Num);
	BeardChooser->Unknown_585D10();
	_snprintf(name, sizeof(name), "%s%shead%02d", UIAvatrGenders[desc->Desc.Gender], UIAvatrRaces[desc->Desc.Race], desc->Desc.Head_Type);
	_snprintf(texture, sizeof(texture), "%s%sFACETEX", UIAvatrGenders[desc->Desc.Gender], UIAvatrRaces[desc->Desc.Race]);
	FaceChooser = new UIAvatrUnknown2ECStruct(model.Peek(), name, texture, "FACE", false);
	FaceChooser->Set_Choice(desc->Desc.Head_Texture_Num);
	FaceChooser->Unknown_585D10();
	TattooChooser = new UIAvatrUnknown2ECStruct(model.Peek(), NULL, "atattoo", "TATTOO", false);
	TattooChooser->Set_Choice(desc->Desc.Tattoo_Texture_Num);
	TattooChooser->Unknown_585D10();
	_snprintf(name, sizeof(name), "%s%sGOGGLE", UIAvatrGenders[desc->Desc.Gender], UIAvatrRaces[desc->Desc.Race]);
	GoggleChooser = new UIAvatrUnknown2ECStruct(model.Peek(), name, NULL, "EYE", false);
	GoggleChooser->Set_Choice(desc->Desc.Goggle_Num);
	GoggleChooser->Unknown_585D10();
	_snprintf(name, sizeof(name), "%s%sEAR", UIAvatrGenders[desc->Desc.Gender], UIAvatrRaces[desc->Desc.Race]);
	EarChooser = new UIAvatrUnknown2ECStruct(model.Peek(), name, NULL, "EAR", false);
	EarChooser->Set_Choice(desc->Desc.Ear_Num);
	EarChooser->Unknown_585D10();
}

// 0x559F30
void AvatarCreationInterface::Destroy_Choosers()
{
	if (HeadChooser) {
		delete HeadChooser;
		HeadChooser = NULL;
	}
	if (HairChooser) {
		delete HairChooser;
		HairChooser = NULL;
	}
	if (BeardChooser) {
		delete BeardChooser;
		BeardChooser = NULL;
	}
	if (FaceChooser) {
		delete FaceChooser;
		FaceChooser = NULL;
	}
	if (TattooChooser) {
		delete TattooChooser;
		TattooChooser = NULL;
	}
	if (GoggleChooser) {
		delete GoggleChooser;
		GoggleChooser = NULL;
	}
	if (EarChooser) {
		delete EarChooser;
		EarChooser = NULL;
	}
}

// The body's and the head's blend weights from the point (the pip's slot +0x84 through a converted temporary)
// 0x55A060
void AvatarCreationInterface::Apply_Body_Morph(Vector2 uv)
{
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	float body[5]; Unknown_5860B0(body, uv);
	desc->Set_Head_Morph(body);
	float face[5]; Unknown_5860B0(face, uv);
	desc->Set_Body_Morph(face);
	BodyMorphPoint = uv;
	if (ShipPip) {
		ShipPip->Unknown_84(desc);
	}
}

// From the client's 0x55A1F0 (a pull dragged: 0 the body's (+0x160: the blend
// weights, 0x55A060), 1 the head's (+0x16C: +0x170 / +0x174, then 0x55B540); its marker on the window model's bone)
// 0x55A1F0
void AvatarCreationInterface::Update_Morph_Pull(int which)
{
	UIAvatrPullClass *pull;
	if (which == 0) {
		pull = BodyPull;
	} else {
		pull = HeadPull;
	}

	if (pull->Gadget->Unknown64 != 0) {
		pull->Unknown08 = true;
	}
	Unknown_671300Class *gadget = pull->Gadget;	// NAME 1 neutral
	if ((gadget->Unknown64 || gadget->Unknown65) && pull->Unknown08) {
		AABoxClass box;
		gadget->Get_Bounding_Box(box);
		float x;
		float y; float top, left, width, height;
		Unknown_42ECF0(&x, &y);
		x = x * 640.0f - 320.0f;
		y = 240.0f - y * 480.0f;
		x = WWMath::Min(x, box.Center.X + box.Extent.X);
		x = WWMath::Max(x, box.Center.X - box.Extent.X);
		y = WWMath::Min(y, box.Center.Y + box.Extent.Y);
		y = WWMath::Max(y, box.Center.Y - box.Extent.Y);
		RefCountPtr<RenderObjClass> model = Create_Peek(CharacterView->Peek_Model());	// NAME 2 builder: the render object it peeks
		int bone = model->Get_Sub_Object_Bone_Index(pull->Pull);
		model->Capture_Bone(bone);
		Matrix3D tm = pull->Pull->Get_Transform();
		tm.Set_X_Translation(x - box.Center.X);
		tm.Set_Y_Translation(y - box.Center.Y);
		tm[2][3] = 0.0f; model->Control_Bone(bone, tm, false);
		Vector2 uv; top = box.Center.Y - box.Extent.Y; left = box.Center.X - box.Extent.X;
		width = box.Extent.X * 2.0f; height = box.Extent.Y * 2.0f;
		uv.Set((x - left) / width, (y - top) / height);
		if (which == 0) {
			Apply_Body_Morph(uv);
		} else {
			TattooOffset.X = uv.X;
			TattooOffset.Y = uv.Y;
			Zoom_Tattoo(0);
		}
	} else {
		pull->Unknown08 = false;
	}
	pull->Gadget->Clear_Button_Flags();
}

// A pull's point moved by (c, d), kept in 0 .. 1, or a random one (a bool: the client tests the low byte), in
// ui_avatar_cust.cpp's 0x54F6F0 form with the products parenthesised; its marker placed; 0: the blend weights (0x55A060),
// 1: the tattoo's offset (+0x170 / +0x174, the scale +0x178, avatar.cpp's 0x785C00))
// 0x55A550
void AvatarCreationInterface::Move_Pull(int which, bool random, float dx, float dy)
{
	UIAvatrPullClass *pull;
	Vector2 point;
	if (which == 0) {
		pull = BodyPull;
		point.X = BodyMorphPoint.X;
		point.Y = BodyMorphPoint.Y;
	} else {
		pull = HeadPull;
		point.X = TattooOffset.X;
		point.Y = TattooOffset.Y;
	}
	if (dx > 0.0f) {
		point.X = WWMath::Min(point.X + dx, 1.0f);
	} else {
		point.X = WWMath::Max(point.X + dx, 0.0f);
	}
	if (dy > 0.0f) {
		point.Y = WWMath::Min(point.Y + dy, 1.0f);
	} else {
		point.Y = WWMath::Max(point.Y + dy, 0.0f);
	}
	AABoxClass box;
	pull->Gadget->Get_Bounding_Box(box);
	float top, left, width, height;
	if (random) {
		point.X = TheRandom(0, 100) * 0.01f;
		point.Y = TheRandom(0, 100) * 0.01f;
	}
	top = box.Center.Y - box.Extent.Y; left = box.Center.X - box.Extent.X;
	width = box.Extent.X * 2.0f; height = box.Extent.Y * 2.0f;
	RefCountPtr<RenderObjClass> model = Create_Peek(CharacterView->Peek_Model());	// NAME 2 builder: the render object it peeks
	int bone = model->Get_Sub_Object_Bone_Index(pull->Pull);
	model->Capture_Bone(bone);
	Matrix3D tm = pull->Pull->Get_Transform();
	tm.Set_X_Translation((width * point.X) + left - box.Center.X);
	tm.Set_Y_Translation((height * point.Y) + top - box.Center.Y);
	tm[2][3] = 0.0f;	model->Control_Bone(bone, tm, false);
	if (which == 0) {
		Apply_Body_Morph(point);
	} else {
		TattooOffset.X = point.X;
		TattooOffset.Y = point.Y;
		CharacterView->Peek_Unknown194()->Set_Tattoo_Offset(Vector3(TattooOffset.X, 1.0f - TattooOffset.Y, TattooOffset.Z));
	}
}

// The colour pull (as ui_avatar_cust.cpp's 0x54FAA0: the gadget re-cast at each use, WWMath clamps, the point as a Vector2): dragged, it moves its marker on the
// window model's bone and takes the palette's colour under it into the chosen part, +0x1BC)
// 0x55A960
void AvatarCreationInterface::Update_Color()
{

	if (ColorPull->Gadget->Unknown64) {
		ColorPull->Unknown08 = true;
	}
	if ((ColorPull->Gadget->Unknown64 || ColorPull->Gadget->Unknown65) && ColorPull->Unknown08) {
		AABoxClass box;
		ColorPull->Gadget->Get_Bounding_Box(box);
		float x;
		float y;
		Unknown_42ECF0(&x, &y);
		x = x * 640.0f - 320.0f;
		y = 240.0f - y * 480.0f;
		x = WWMath::Min(x, box.Center.X + box.Extent.X);
		x = WWMath::Max(x, box.Center.X - box.Extent.X);
		y = WWMath::Min(y, box.Center.Y + box.Extent.Y);
		y = WWMath::Max(y, box.Center.Y - box.Extent.Y);
		RenderObjClass *model = CharacterView->ViewRObjs[0];	// NAME 2 builder
		int bone = model->Get_Sub_Object_Bone_Index(ColorPull->Pull);	// NAME 2 builder
		model->Capture_Bone(bone);
		Matrix3D tm = ColorPull->Pull->Get_Transform();	// NAME 2 builder
		tm.Set_X_Translation(x - box.Center.X);
		tm.Set_Y_Translation(y - box.Center.Y);
		model->Control_Bone(bone, tm, false);
		Vector2 point; point.X = (x - (box.Center.X - box.Extent.X)) / (box.Extent.X + box.Extent.X);
		point.Y = (y - (box.Center.Y - box.Extent.Y)) / (box.Extent.Y + box.Extent.Y);
		float u; if (point.X < 0.01f) { u = 0.01f; } else if (point.X > 0.99f) { u = 0.99f; } else { u = point.X; }
		float v; if (point.Y < 0.01f) { v = 0.01f; } else if (point.Y > 0.99f) { v = 0.99f; } else { v = point.Y; }
		Vector3 color;
		RenderObjGadgetClass *area = ColorPull->Gadget->As_RObjGadget(); Unknown_496C00(area->RObj, u, 1.0f - v, &color);	// NAME 2 builder
		ColorOffsets[PartSelection.Part].Set(u, v);

		AvatarClass *avatar = CharacterView->Peek_Unknown194();	// NAME 2 builder
		switch (PartSelection.Part) {
			case 0: avatar->Set_Hair_Color(color, true); break;
			case 1: avatar->Set_Eye_Color(color); break;
			case 2: avatar->Set_Part_Color(0, color); break;
			case 3: avatar->Set_Part_Color(1, color); Set_Metal(-1); break;
			case 4: avatar->Set_Part_Color(2, color); Set_Metal(-1); break;
			case 5: avatar->Set_Part_Color(3, color); Set_Metal(-1); break;
			case 6: avatar->Set_Part_Color(4, color); Set_Metal(-1); break;
		}
		avatar->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager());
	} else {
		ColorPull->Unknown08 = false;
	}
	ColorPull->Gadget->Clear_Button_Flags();
}

// The colour pull's marker onto the chosen part's point (+0x184), in ui_avatar_cust.cpp's 0x54FFC0 form
// 0x55AE50
void AvatarCreationInterface::Update_Color_Pull()
{
	AABoxClass box;
	ColorPull->Gadget->Get_Bounding_Box(box);
	float top = box.Center.Y - box.Extent.Y; float left = box.Center.X - box.Extent.X;
	float width = box.Extent.X * 2.0f; float height = box.Extent.Y * 2.0f;
	RenderObjClass *model = CharacterView->ViewRObjs[0]; int bone = model->Get_Sub_Object_Bone_Index(ColorPull->Pull);	// NAME 2 builder [model, bone]
	model->Capture_Bone(bone); Matrix3D tm = ColorPull->Pull->Get_Transform();	// NAME 2 builder
	tm.Set_X_Translation((width * ColorOffsets[PartSelection.Part].X) + left - box.Center.X);
	tm.Set_Y_Translation((height * ColorOffsets[PartSelection.Part].Y) + top - box.Center.Y);
	model->Control_Bone(bone, tm, false);
}




// 0x55AFD0
void AvatarCreationInterface::Update_Gender_Text()
{
	RefCountPtr<RenderObjClass> model = Create_Peek(CharacterView->Peek_Model());	// NAME 2 builder: the render object it peeks
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	FontSys *text = TheFontManager->Get_Style("male_fe_avatar00", model.Peek());
	if (CharacterView->Peek_Unknown194()->Desc.Gender == 1) {
		text->Change_Text("Gender: Female", 0);
	} else {
		text->Change_Text("Gender: Male", 0);
	}
}

// 0x55B110
void AvatarCreationInterface::Select_Color_Part(int id)
{
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	switch (id) {
		case AVATR_BTN_HAIR_COLOR:
			PartSelection.Part = PART_HAIR;
			break;
		case AVATR_BTN_EYE_COLOR:
			PartSelection.Part = PART_EYE;
			break;
		case AVATR_BTN_SKIN_COLOR:
			PartSelection.Part = PART_SKIN;
			break;
		case AVATR_BTN_SHIRT_PRIMARY_COLOR:
			PartSelection.Part = PART_SHIRT_PRIMARY;
			PartSelection.Metal = desc->Desc.Shirt_Primary_Metal;
			break;
		case AVATR_BTN_SHIRT_SECONDARY_COLOR:
			PartSelection.Part = PART_SHIRT_SECONDARY;
			PartSelection.Metal = desc->Desc.Shirt_Secondary_Metal;
			break;
		case AVATR_BTN_PANTS_PRIMARY_COLOR:
			PartSelection.Part = PART_PANTS_PRIMARY;
			PartSelection.Metal = desc->Desc.Pants_Primary_Metal;
			break;
		case AVATR_BTN_PANTS_SECONDARY_COLOR:
			PartSelection.Part = PART_PANTS_SECONDARY;
			PartSelection.Metal = desc->Desc.Pants_Secondary_Metal;
			break;
	}
	Update_Color_Pull();
	Update_Buttons();
}

// As ui_avatar_cust.cpp's 0x5502F0: the last test reads zoom (the client's reload of zoom's slot), not movable
// 0x55B2D0
void AvatarCreationInterface::Update_Facial_Feature()
{
	AvatarDescriptionClass desc(CharacterView->Peek_Unknown194()->Desc);	// NAME 2 builder
	bool movable;
	int scale;
	desc.Get_Facial_Feature(movable, scale);
	MaxZoom = (float)scale;
	if (CurrentTab == 1) {
		HeadPull->Gadget->Enable(movable);
		HeadPull->Gadget->Unknown_8C(!movable);
		HeadPull->Pull->Set_Hidden(!movable);
		if (!movable) {
			TattooOffset.X = 0.5f;
			TattooOffset.Y = 0.5f;
		}
		bool zoom = true;
		if (!(MaxZoom > 1.0f)) {
			zoom = false;
		}
		Buttons[33]->Enable(zoom);
		Buttons[33]->Unknown_8C(!zoom);
		Buttons[34]->Enable(zoom);
		Buttons[34]->Unknown_8C(!zoom);
		if (!zoom) {
			TattooOffset.Z = 1.0f;
		}
	}
	TattooOffset.Z = WWMath::Min(TattooOffset.Z, MaxZoom);
	TattooOffset.Z = WWMath::Max(TattooOffset.Z, 0.5f);
	Zoom_Tattoo(0);
}

// 0x55B540
void AvatarCreationInterface::Zoom_Tattoo(int zoom)
{
	float step = TattooOffset.Z * 0.033333335f;	// NAME 2 builder
	if (zoom == 1) {
		TattooOffset.Z = WWMath::Max(TattooOffset.Z - step, 0.5f);
		if (TattooOffset.Z == 0.5f) {
			Buttons[33]->Enable(false);
		}
		Buttons[34]->Enable(true);
	} else if (zoom == 2) {
		TattooOffset.Z = WWMath::Min(step + TattooOffset.Z, MaxZoom);
		if (TattooOffset.Z == MaxZoom) {
			Buttons[34]->Enable(false);
		}
		Buttons[33]->Enable(true);
	}
	Move_Pull(1, 0, 0, 0);
}

// The tab buttons, and the chosen colour part's button,
// flash; the client writes each pair out inline)
// 0x55B650
void AvatarCreationInterface::Update_Buttons()
{
	if (CurrentTab == TAB_GENDER) { Buttons[0]->IsSelected = 1; Buttons[0]->Start_Flashing(false, NULL); } else { Buttons[0]->IsSelected = 0; Buttons[0]->Stop_Flashing(); }
	if (CurrentTab == TAB_HEAD) { Buttons[1]->IsSelected = 1; Buttons[1]->Start_Flashing(false, NULL); } else { Buttons[1]->IsSelected = 0; Buttons[1]->Stop_Flashing(); }
	if (CurrentTab == TAB_BODY) { Buttons[2]->IsSelected = 1; Buttons[2]->Start_Flashing(false, NULL); } else { Buttons[2]->IsSelected = 0; Buttons[2]->Stop_Flashing(); }
	if (PartSelection.Part == PART_HAIR) { Buttons[30]->Stop_Flashing(); Buttons[30]->IsSelected = 1; Buttons[30]->Start_Flashing(false, NULL); } else { Buttons[30]->IsSelected = 0; Buttons[30]->Stop_Flashing(); }
	if (PartSelection.Part == PART_EYE) { Buttons[31]->IsSelected = 1; Buttons[31]->Start_Flashing(false, NULL); } else { Buttons[31]->IsSelected = 0; Buttons[31]->Stop_Flashing(); }
	if (PartSelection.Part == PART_SKIN) { Buttons[32]->IsSelected = 1; Buttons[32]->Start_Flashing(false, NULL); } else { Buttons[32]->IsSelected = 0; Buttons[32]->Stop_Flashing(); }
	if (PartSelection.Part == PART_SHIRT_PRIMARY) { Buttons[39]->Stop_Flashing(); Buttons[39]->IsSelected = 1; Buttons[39]->Start_Flashing(false, NULL); } else { Buttons[39]->IsSelected = 0; Buttons[39]->Stop_Flashing(); }
	if (PartSelection.Part == PART_SHIRT_SECONDARY) { Buttons[40]->IsSelected = 1; Buttons[40]->Start_Flashing(false, NULL); } else { Buttons[40]->IsSelected = 0; Buttons[40]->Stop_Flashing(); }
	if (PartSelection.Part == PART_PANTS_PRIMARY) { Buttons[41]->IsSelected = 1; Buttons[41]->Start_Flashing(false, NULL); } else { Buttons[41]->IsSelected = 0; Buttons[41]->Stop_Flashing(); }
	if (PartSelection.Part == PART_PANTS_SECONDARY) { Buttons[42]->IsSelected = 1; Buttons[42]->Start_Flashing(false, NULL); } else { Buttons[42]->IsSelected = 0; Buttons[42]->Stop_Flashing(); }
}

// The body tab's metal (-1: none) into +0x1C0 and the chosen part; the envmaps through the inline Peek_Environment_Map_Manager()
// 0x55B9A0
void AvatarCreationInterface::Set_Metal(int metal)
{
	if (CurrentTab != 2) {
		return;
	}
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	PartSelection.Metal = metal;
	switch (PartSelection.Part) {
		case 3: desc->Set_Part_Metal(1, metal); break;
		case 4: desc->Set_Part_Metal(2, metal); break;
		case 5: desc->Set_Part_Metal(3, metal); break;
		case 6: desc->Set_Part_Metal(4, metal); break;
	}
	desc->Apply_Appearance_Colors(CharacterView->Peek_Environment_Map_Manager());
}

// Rotate_Metal_Buttons: each model through gd_robj.h's Peek_Render_Obj() and ref_ptr.h's Create_Peek (0x497300); every block picks between two Rotate_Y calls with a conditional
// 0x55BAC0 (an if / else of the same two calls inlines the third temporary's ~RefCountPtr, which the client calls)
void AvatarCreationInterface::Rotate_Metal_Buttons()
{
	if (CurrentTab != 2) {
		return;
	}
	float time = WW3D::Get_Frame_Time() * 0.001f;
	float slow = time * 0.3f;
	float fast = time + time;
	RefCountPtr<RenderObjClass> model = Create_Peek(Buttons[47]->Peek_Render_Obj());	// NAME 2 builder: the metal button's render object
	if (model) {
		Matrix3D tm = model->Get_Transform();
		(PartSelection.Metal == 0) ? tm.Rotate_Y(fast) : tm.Rotate_Y(slow);




		model->Set_Transform(tm);
		Buttons[47]->Update_Flash_Transform();
	}
	model = Create_Peek(Buttons[48]->Peek_Render_Obj());
	if (model) {
		Matrix3D tm = model->Get_Transform();
		(PartSelection.Metal == 1) ? tm.Rotate_Y(fast) : tm.Rotate_Y(slow);




		model->Set_Transform(tm);
		Buttons[48]->Update_Flash_Transform();
	}
	model = Create_Peek(Buttons[49]->Peek_Render_Obj());
	if (model) {
		Matrix3D tm = model->Get_Transform();
		(PartSelection.Metal == 2) ? tm.Rotate_Y(fast) : tm.Rotate_Y(slow);




		model->Set_Transform(tm);
		Buttons[49]->Update_Flash_Transform();
	}
}















/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ui_avatr.cpp (its __FILE__, 0xB7B80C: 0x55C280's FAIL_IFs on lines 2207 / 2211)
**
**	The avatar creation window, AvatarCreationInterface (the client's RTTI: the type name of its
**	FlashingGadgetEvent callback, 0xB7B848, sits in this file's literals). The file's evidence: its
**	code runs from 0x553AF0 (after ui_avatar_dialog.cpp, whose last asserts are 0x5537A0's) past the
**	FAIL_IFs of 0x55C280; 0x553AF0 loads 'fa_fe_avatar00.ini', and the literals of the file's own
**	(the '*_fe_avatar00' names, 'BODY_PULL' 0xB7B76C, 'AvatarCreationHead' ...) lie between
**	ui_avatar_dialog.cpp's __FILE__ (0xB7AEBC) and this file's (0xB7B80C). It is ui_avatar_cust.cpp's
**	sibling: the literals both use ('COLOR_PALETTE', 'HEAD_PULL', 'FRAME_COLOR', 'fa_avatar_color.tga')
**	are merged into ui_avatar_cust.cpp's, which links first.
**
**	So far (TK6, claim #88): 0x556290 (the body and head pulls made) and 0x556630 (a tab's gadgets and
**	texts shown or hidden) exact, 0x556B20 (the
**	tab chosen; exact) and the palette helper 0x55C350 it inlines (exact; defined at the end here
**	for now, it belongs after the FAIL_IFs of line 2207). The gadgets at +0x98 follow UIAvatrParts
**	(0xB7AF84, 50 entries: 16 shared, 19 for the head tab, 15 for the body tab). The rest of the file
**	is not rebuilt; the class is declared only as far as these use it.
**	TK14 (claim #118): 0x554D60 (the per-frame update: the +0x1C5 flag follows +0x8C's +0x34's +0x7C;
**	the client re-reads +0x1C5 in the second test, so the condition is written twice), 0x555F60 (the
**	palette's texture 'text1' .. 'text7': a local array of names) and 0x5560E0 (the colour pull over
**	COLOR_PALETTE, list id 0x39) exact. The destructor 0x554B50 exact (0x554B20 its deleting one, an
**	identical copy): the FlashingGadgetEvent callback 0x55C280 taken off 0x65ECE0's notifier, its member
**	function pointer held in a local first (the client loads it before the call); the callback's base
**	needs its own empty destructor (the client resets the base vtable 0xAEDB58 after Remove).
**	TK14 (claim #122): 0x5571D0 (0x554D60's first half, written out again in 0x554D60: a call from
**	0x554D60 is not inlined, 0.29), 0x5598A0 and 0x5598D0 (the shared gadgets shown / hidden) exact.
**	The window's vtable 0xAEF9BC: +0x60 is 0x554D60 and +0x68 0x554E80 (InterfaceMemberClass's Unknown_60 /
**	Unknown_68 overridden; declared plain members here so far).
**	0x55AFD0 (the gender text: an if / else of two Change_Text calls, the ?: form loses 0.78) and
**	0x55B540 (the head's scale, WWMath::Max / Min) exact.
**	0x558060 (a random point for avatar.cpp's blend weights, 0x5860B0: the point built in a Vector2
**	member by member, the weights struct needs a constructor so the returns land in the locals) and
**	0x558170 (a random head type and scale; the type count read into a local first) exact.
**	0x559F30 (the seven +0x2DC .. +0x2F4 objects deleted, destructor 0x585BF0) exact.
**	0x55B110 (the button 0x20 .. 0x22 / 0x2A .. 0x2D into +0x1BC, +0x1C0 from the +0x194 object) exact.
**	CS1 (2026-11-04): 0x55C280 (the flash callback, padded to its FAIL_IF lines) exact; 0x55B2D0 and 0x55BAC0 (the POC's last avatar-screen gens) exact since.
*/

// The gadget's flash on (bit 11 of +0x2C set, gadget.h's 0x6603A0) or off (0x6607D0): 0x55B650 writes each one out:
//  static void UIAvatrFlash(GadgetClass *gadget, bool on, bool stop_first)
//  {
//      if (on) {
//          if (stop_first) {
//              gadget->Stop_Flashing();
//          }
//          gadget->IsSelected = 1;
//          gadget->Start_Flashing(false, NULL);
//      } else {
//          gadget->IsSelected = 0;
//          gadget->Stop_Flashing();
//      }
//  }

// The body tab's weight and height ranges by race * 2 + gender (0xB7B134 / 0xB7B14C: lbs, 0xB7B164 / 0xB7B17C: inches)
static int UIAvatrWeightBase[6] = { 150, 110, 150, 110, 200, 160 };	// NAME 1: neutral (D10)
static int UIAvatrWeightRange[6] = { 50, 35, 50, 25, 60, 30 };		// NAME 1: neutral (D10)
static int UIAvatrHeightBase[6] = { 64, 60, 68, 64, 72, 68 };		// NAME 1: neutral (D10)
static int UIAvatrHeightRange[6] = { 18, 16, 16, 14, 18, 16 };		// NAME 1: neutral (D10)

// On the body tab, the weight '%d lbs' and the height '%d ft, %d inch' from the body pull's point (+0x164), each text
// changed only when it differs (FontSys's +0xFC); the index written in each subscript (the client's lea / shl offset)
// 0x55BFB0
void AvatarCreationInterface::Update_Morph_Text()
{
	if (CurrentTab != 2) {
		return;
	}
	RefCountPtr<AvatarClass> desc = Create_Peek(CharacterView->Peek_Unknown194());	// NAME 2 builder
	RefCountPtr<RenderObjClass> model = Create_Peek(CharacterView->Peek_Model());	// NAME 2 builder: the render object it peeks
	int base = UIAvatrWeightBase[desc->Desc.Race * 2 + desc->Desc.Gender]; int range = UIAvatrWeightRange[desc->Desc.Race * 2 + desc->Desc.Gender];
	int lbs = (int)((range * BodyMorphPoint.X) + (range * BodyMorphPoint.Y) + base);	// NAME 2 builder
	int hbase = UIAvatrHeightBase[desc->Desc.Race * 2 + desc->Desc.Gender]; int hrange = UIAvatrHeightRange[desc->Desc.Race * 2 + desc->Desc.Gender]; int inches = (int)((hrange * BodyMorphPoint.Y) + hbase);	// NAME 2 builder [hbase 2, hrange 2, inches 2]
	char text[64];
	_snprintf(text, 0x40, "%d lbs", lbs);
	FontSys *weight = TheFontManager->Get_Style("weight_var_fe_avatar00", model.Peek());
	if (strcmp(text, weight->Info.Text) != 0) {
		weight->Change_Text(text, 0);
	}
	_snprintf(text, 0x40, "%d ft, %d inch", inches / 12, inches % 12);
	FontSys *height = TheFontManager->Get_Style("height_var_fe_avatar00", model.Peek());
	if (strcmp(text, height->Info.Text) != 0) {
		height->Change_Text(text, 0);
	}
}













































































































































































































































































// 0x55C280
void AvatarCreationInterface::On_Button_Flash(FlashingGadgetEvent *event, GadgetClass *sender)
{
	FAIL_IF(!event)
		return;

	GadgetClass *gadget = event->Gadget;
	FAIL_IF(!gadget)
		return;
	if (gadget->Flash && gadget->Is_Mouse_Over()) {
		if (gadget == Buttons[0] || gadget == Buttons[1] || gadget == Buttons[2] || gadget == Buttons[3] || gadget == Buttons[14] || gadget == Buttons[15]) {
			SoundLibrary::Play_2D_Sound("Login_Mouse_Over_Buttons", 2);
		}
	}
}

// 0x55C350 (after the FAIL_IFs of 0x55C280, lines 2207 / 2211, in the client; no caller: 0x556B20 inlines it)
void AvatarCreationInterface::Set_Palette(const char *name)
{
	RefCountPtr<RenderObjClass> model = Create_Peek(CharacterView->Peek_Model());	// NAME 2 builder: the render object it peeks
	RefCountPtr<RenderObjClass> palette = Create_Get(model->Get_Sub_Object_By_Name("COLOR_PALETTE"));
	TextureClass *texture = WW3DAssetManager::Get_Instance()->Get_Texture(name, MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true);
	if (texture) {
		Unknown_495FD0(palette.Peek(), texture, 0);
		texture->Release_Ref();
	}
}
