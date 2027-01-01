// Earth & Beyond client (reconstruction): app\Client\ui_avatar_cust.cpp. Notes at the end of the file.
#include "packets/pk.h"	// first, by this spelling: the client's `..\packets/pk.h` 0xB7AA54 (through /I "..")
#include "sclient.h"
#include "sbaseview.h"
#include "shared/auxdata/auxdata.h"
#include "shared/auxdata/delta_template.h"
#include "shared/auxdata/delta_money.h"	// Money and its field (auxdata.h does not include it)
#include "..\packets\pkrecustomize.h"
#include "..\packets\pksbase.h"
#include "ww3d.h"
#include "rendobj.h"
#include "matrix3d.h"
#include "texture.h"
#include "dx8renderer.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\shared\g_assert.h"
#include "..\audio\soundlib.h"
#include "..\shared\auth_product.h"
#include "avatar.h"	// CharacterViewAvatarClass (the window's +0xBC)
#include "aabox.h"
#include "random.h"
#include "..\main\unknown_4441e0.h"
#include "local_interface_sort.h"	// InterfaceSortScopeClass (0x54BD30)
#include "gd_uimesh.h"	// ButtonGadgetClass (0x54BD30's buttons)
#include "control_key_list.h"	// ControlKeyListClass (0x54BD30: Escape_Text)



















// gadget.cpp's gadget, gd_robj.h's model gadget (slot +0x08's answer) and the pulls' gadget (unknown_671300.h's
// Unknown_671300Class)
#include "gadget.h"
#include "gd_robj.h"
#include "unknown_671300.h"































// The window's +0xB8: ship_pip.cpp's gadget (ui_avatr.cpp's +0x94); its +0x54 is avatar.h's AvatarClass
#include "ship_pip.h"
























// (the pulls' gadget, 0x80 bytes, constructor 0x671300: unknown_671300.h's Unknown_671300Class)











// (FlashingGadgetEvent: gadget.h's)






#include "..\shared\ro_funcs.h"
#include "..\input\input.h"










#include "unknown_585920.h"



















// The asset manager (*0xBFAEE0)
#include "assetmgr.h"	// WW3DAssetManager: 0xBFAEE0 is WW3DAssetManager::TheInstance (its constructor 0x91C2C0 stores it)











#include "fontmanager.h"	// FontSys, FontManager (0xBE67C4) and fontdatabase.h's FontStringFilesClass (0xBE67BC)



// fontdatabase.h's FontStringFilesClass at 0xBE67BC (sclient.h declares the pointer), as ui_avatr.cpp does

// 0xBB9654 is WW3D::ThumbnailEnabled (ww3d.cpp, initial true): WW3D::Set_Thumbnail_Enabled (the constructor clears it, the destructor sets it)

// The gadget events' callbacks (SignalBaseClass's, unknown_signalbase.h: vtable 0xAEDB58)
#include "..\shared\unknown_signalbase.h"

// (money.cpp's free operators: money.h)	// money.cpp's comparisons: == 0x4F0600, >= 0x4F0740



// The window's buttons and their texts (0xB7A324: 40 entries, the gadgets' order at +0x1CC / +0x204 / +0x240; the
// metal models' buttons are their bones, 0x550A10)
// (IMB) An array of pointers, not of structs: VC6 aligns a struct array to 8, and the client has no pad between
// the object's AUTH_PRODUCT pointer and the table (0xB7A320 / 0xB7A324).
//   [n][0] the button: the gadget's name (in ui_avatar_cust.cpp also the metal models' bone, 0x550A10)
//   [n][1] its text's name, or NULL
//
static const char *UIAvatarCustParts[40][2] = {	// NAME 3 agree qwen+sonnet: neutral (D10)
	{ "head_tab", "head_buy_avatar00" },
	{ "body_tab", "physique_buy_avatar00" },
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
	{ "review_change", "accept_buy_avatar00" },
	{ "cancel", "cancel_buy_avatar00" },
	{ "hair_left", "style_buy_avatar00" },
	{ "hair_right", "hair_title_buy_avatar00" },
	{ "beard_left", "beard_buy_avatar00" },
	{ "beard_right", NULL },
	{ "tattoo_left", "details_buy_avatar00" },
	{ "tattoo_right", "details_buy_avatar00" },
	{ "eye_left", "glasses_buy_avatar00" },
	{ "eye_right", "glasses_buy_avatar00" },
	{ "ear_left", "ear_buy_avatar00" },
	{ "ear_right", "ear_buy_avatar00" },
	{ "hair_color", "hair_color_buy_avatar00" },
	{ "p_eye_color", "eye_color_buy_avatar00" },
	{ "p_skin_color", "skin_color_buy_avatar00" },
	{ "scale_in", NULL },
	{ "scale_out", "acc_title_buy_avatar00" },
	{ "shirt_style_lef", "shirt_style_buy_avatar00" },
	{ "shirt_style_rig", NULL },
	{ "pant_style_left", "pant_style_buy_avatar00" },
	{ "pant_style_righ", "cloth_title_buy_avatar00" },
	{ "p_shirt_color", "p_shirt_color_buy_avatar00" },
	{ "s_shirt_color", "s_shirt_color_buy_avatar00" },
	{ "p_pant_color", "p_pant_color_buy_avatar00" },
	{ "s_pant_color", "s_pant_color_buy_avatar00" },
	{ "metal00", "metals_buy_avatar00" },
	{ "metal01", NULL },
	{ "metal02", NULL },
};
static const char *UIAvatarCustGenders[2] = { "AM", "AF" };	// 0xB7A464: the models' gender prefix (as ui_avatr.cpp's)  // NAME 3 agree qwen+sonnet: neutral (D10)
static const char *UIAvatarCustRaces[3] = { "T", "J", "P" };	// 0xB7A46C: the models' race prefix  // NAME 3 agree qwen+sonnet: neutral (D10)
static int UIAvatarCustEnvMaps[3] = { 100003, 100004, 100002 };	// 0xB7A478: as ui_avatr.cpp's UIAvatrEnvMaps  // NAME 2 builder: as ui_avatr.cpp's table of the same values; not read in this file
static int UIAvatarCustWeightBase[6] = { 150, 110, 150, 110, 200, 160 };	// 0xB7A484  // NAME 2 builder: as ui_avatr.cpp's table of the same values; not read in this file
static int UIAvatarCustWeightRange[6] = { 50, 35, 50, 25, 60, 30 };	// 0xB7A49C  // NAME 2 builder: as ui_avatr.cpp's table of the same values; not read in this file
static int UIAvatarCustHeightBase[6] = { 64, 60, 68, 64, 72, 68 };	// 0xB7A4B4  // NAME 2 builder: as ui_avatr.cpp's table of the same values; not read in this file
static int UIAvatarCustHeightRange[6] = { 18, 16, 16, 14, 18, 16 };	// 0xB7A4CC  // NAME 2 builder: as ui_avatr.cpp's table of the same values; not read in this file






















// (the set-field find: auxdata.h's Find_Valid through an AuxDataName temporary; BD3, was this file's char * copy Unknown_Find_Valid)


















#include "ui_avatar_cust.h"	// StarbaseAvatarCreationInterface and its UIAvatarCustPairStruct (moved there; the blank lines keep the asserts' lines)































































































static const float UIAvatarCustTurn = 2.0f;				// 0xAEF670 (0x54E3C0: the model's turn, +0xB8)  // NAME 1: neutral (D10)
static const float UIAvatarCustTilt = 0.75f;			// 0xAEF674 (+0xC0 / +0xC4)  // NAME 1: neutral (D10)
static const float UIAvatarCustRise = 1.0f;				// 0xAEF678 (+0xC8)  // NAME 1: neutral (D10)

// The window's FlashingGadgetEvent callback: SignalBaseClass::MemberCallback (vtable 0xAEF758 over 0xAEDB58), as ui_avatr.cpp's
// (SignalMap's template connect builds it in One_Time)

// 0x54B7B0
StarbaseAvatarCreationInterface::StarbaseAvatarCreationInterface(UIViewClass *view, LayerClass &layer) :	// a reference: retail's ...@PAVUIViewClass@@AAVLayerClass@@@Z (thunk order, IM3 / N1)
	MeshInterfaceClass(new UIMeshClass("buy_avatar00", -1), view, layer),
	Layer(&layer),
	CurrentMode(CUST_MODE_NONE),
	StarbaseView(view->Unknown_30()),
	ShipPip(NULL),
	Unknown2FC(NULL),
	Unknown300(0.5f, 0.5f),
	HeadPull(NULL),
	TattooOffset(0.5f, 0.5f, 1.0f),
	MaxZoom(1.0f),

	ColorPull(NULL),
	CurrentPart(0),
	MetalIndex(-1),
	Unknown360(false),
	GadgetsHidden(false),
	Unknown362(false),
	Unknown363(false),
	Unknown364(false),
	Unknown365(false),
	HairChooser(NULL),
	BeardChooser(NULL),
	TattooChooser(NULL),
	GoggleChooser(NULL),
	EarChooser(NULL),
	CostsLoaded(false)
{
	int i;
	for (i = 0; i < 14; i++) {
		Buttons[i] = NULL;
	}
	for (i = 0; i < 15; i++) {
		Buttons[i + 14] = NULL;
	}
	for (i = 0; i < 11; i++) {
		Buttons[i + 29] = NULL;
	}
	for (i = 0; i < 7; i++) {
		ColorOffsets[i].Set(0.5f, 0.5f);
	}
	for (int j = 0; j < 3; j++) {
		MetalTransforms[j].Make_Identity();
	}
	WW3D::Set_Thumbnail_Enabled(false);
}

// 0x54BAB0
StarbaseAvatarCreationInterface::~StarbaseAvatarCreationInterface()
{
	WW3D::Set_Thumbnail_Enabled(true);
	Deactivate();
	StarbaseView->Hide_Backdrop();
	if (ColorPull) {
		delete ColorPull;
		ColorPull = NULL;
	}
	if (HeadPull) {
		delete HeadPull;
		HeadPull = NULL;
	}
	if (Unknown2FC) {
		delete Unknown2FC;
		Unknown2FC = NULL;
	}
	ShipPip->Unknown_80();
	ShipPip->Unknown_80C180();
	if (Avatar) {
		Avatar = NULL;
	}
	Unknown64.Remove_Gadget(ShipPip);
	Destroy_Choosers();
	TheFontManager->Remove(InterfaceMesh->Peek_Object());
	Unknown_BE67BC->Unload("fa_buy_avatar00.ini");
	GadgetClass::Get_Gadget_Signals().Remove((GadgetClass *)NULL, this, &StarbaseAvatarCreationInterface::On_Button_Flash, FlashingGadgetEvent(NULL));
}

// The window made (slot +0x54, as ui_avatr.cpp's constructor 0x553AF0): the player's avatar, its look kept at +0xC0,
// the tattoo offset (the client copies one Vector3 into +0x30C..+0x314: u, v and the zoom, one member since),
// the buttons, the turn arrows hidden, the ShipPip, both palettes (their ~RefCountPtr out of line as the client's
// 0x4740B0: the uncalled 0x54EE40 called, the callback through SignalMap's template connect), the callback, the title and STARBASE_REQUEST (0x551C80 inline)
// 0x54BD30
void StarbaseAvatarCreationInterface::One_Time()
{
	int i;
	StarbaseView->Show_Backdrop();
	InterfaceSortScopeClass sort(this);
	SpaceClientClass *client = StarbaseView->Client;
	AvatarDescriptionClass *avatar = (AvatarDescriptionClass *)client->Get_Avatar_Desc_Data(client->Get_Avatar_ID());	// NAME 2 builder
	Avatar = Create_NEW(new AvatarClass(avatar, 1, 1, client->Peek_Environment_Map_Manager()));
	Avatar->Set_Update_Mode(1);
	Avatar->Set_Head_Mode(false);
	Avatar->IsFidgetDisabled = true;
	OriginalDesc = *avatar;
	TattooOffset = Avatar->Desc.Tattoo_Offset;
	TattooOffset.Y = 1.0f - TattooOffset.Y;
	Unknown_BE67BC->Load("fa_buy_avatar00.ini");
	TheFontManager->Add(InterfaceMesh->Peek_Object());
	for (i = 0; i < 14; i++) {
		RefCountPtr<RenderObjClass> sub = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(UIAvatarCustParts[i][0]));	// NAME 2 builder
		Unknown_496AE0(sub.Peek(), 0);
		Buttons[i] = new UIMeshBttnClass(sub.Peek(), *Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(Buttons[i], i + 1, View, 1, 0);
	}
	for (i = 0; i < 15; i++) {
		RefCountPtr<RenderObjClass> sub = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(UIAvatarCustParts[i + 14][0]));	// NAME 2 builder
		Unknown_496AE0(sub.Peek(), 0);
		Buttons[i + 14] = new UIMeshBttnClass(sub.Peek(), *Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(Buttons[i + 14], i + 0x10, View, 1, 0);
	}
	for (i = 0; i < 11; i++) {
		RefCountPtr<RenderObjClass> sub = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(UIAvatarCustParts[i + 29][0]));	// NAME 2 builder
		Unknown_496AE0(sub.Peek(), 0);
		Buttons[i + 29] = new UIMeshBttnClass(sub.Peek(), *Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(Buttons[i + 29], i + 0x20, View, 1, 0);
	}
	{
		RefCountPtr<RenderObjClass> sub = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("turn_down"));
		if (sub) {
			sub->Set_Hidden(1);
		}
		sub = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("turn_up"));
		if (sub) {
			sub->Set_Hidden(1);
		}
	}
	ShipPip = new ShipPIPClass(1);
	ShipPip->Unknown_74(Avatar->Desc.Race);
	ShipPip->Unknown_80C220(StarbaseView);
	ShipPip->Set_Last_Sort_Group(true);
	ShipPip->Unknown_80C540(Vector2(640.0f, 480.0f), Vector3(0.0f, 0.0f, 0.0f), 0x1C);
	Unknown64.Unknown_6870E0(ShipPip, 0x2C, View, 1, 0);
	ShipPip->Unknown_7C(Avatar);
	Create_Choosers();
	KeyList.Add(KernelEventClass(0x1B), (void *)0xE);
	Create_Head_Pull();
	Create_Color_Pull();
	Set_Palette("fa_skin_color.tga");
	Set_Palette("fa_avatar_color.tga");
	Avatar->Apply_Appearance_Colors(client->Peek_Environment_Map_Manager());
	Avatar->IsFidgetDisabled = true;
	ShipPip->Unknown_84(Avatar);
	Show_Active_Mode();



	Initialize();
	Change_View(Get_View(), true);
	Select_Mode(CUST_MODE_BODY);
	GadgetClass::Get_Gadget_Signals().connect((GadgetClass *)NULL, this, &StarbaseAvatarCreationInterface::On_Button_Flash);


	FontSys *title = TheFontManager->Get_Style("title_buy_avatar00", InterfaceMesh->Peek_Object());
	if (title) {
		title->Change_Text(Avatar->Get_Desc()->Get_Full_Name().c_str(), 0);
	}
	Update_Cost_Text(true);
	Request_Recustomization_Cost();
}

// 0x54CAE0
void StarbaseAvatarCreationInterface::Update_Render()
{
	Update_Dialog_State();
	Update_Confirmation();
	if (CurrentMode == CUST_MODE_HEAD) {
		Update_Head_Pull(1);
	}
	Update_Cost_Text(false);
	Update_Color();
	Rotate_Metal_Buttons();
	ShipPip->Unknown_78();
	((AvatarClass *)ShipPip->Peek_Model())->Update_Avatar();
	MeshInterfaceClass::Update_Render();
}

// The cases in the client's body order (jump table 0x54D430 by address: 1, 2, 0xD, 0xE, 3, 8, 0x10 .. 0x1B,
// 0x24-0x27, 0x1C, 0x20 ..), 0x54EAD0 inlined for 0x12 / 0x13, the palette helper 0x5513E0 for 0x1A-0x1C, the
// view's Client read once at the top (edi), the env maps through SpaceClientClass's inline Peek_Environment_Map_Manager()
// in 0x16-0x19 (the six 0x551BF0 tails cross-jump into 0x19's; their goto done sends the inlined if's je to the
// end's return, je 0x54D401), and case 1 reaching the Login_Mouse_Click tail at the end by goto login (VC6 places
// it after case 1; 2, 0xD and 0xE then cross-jump back into it: jmp 0x54CC69 / 0x54CC77)
// 0x54CBC0
bool StarbaseAvatarCreationInterface::Process_Input(int key)
{
	SpaceClientClass *client = StarbaseView->Client;
	if (!CostsLoaded) {
		goto done;
	}
	if (Unknown360 || GadgetsHidden || Unknown362 || Unknown363 || Unknown364 || Unknown365) {
		return(false);
	}
	switch (key) {
		case AVCUST_BTN_HEAD_MODE:
			Select_Mode(CUST_MODE_HEAD);
			Update_Buttons();
			goto login;
		case AVCUST_BTN_BODY_MODE:
			Select_Mode(CUST_MODE_BODY);
			Update_Buttons();
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			return(true);
		case AVCUST_BTN_CONFIRM:
			Display_Confirmation();
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			return(true);
		case AVCUST_BTN_CANCEL:
			StarbaseView->Request_Close();
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			return(true);
		case AVCUST_BTN_TURN:
			ShipPip->Unknown_8C();
			break;
		case AVCUST_BTN_PAN:
			ShipPip->Unknown_88();
			break;
		case AVCUST_BTN_HAIR_LEFT:
			Cycle_Hair(1);
			break;
		case AVCUST_BTN_HAIR_RIGHT:
			Cycle_Hair(2);
			break;
		case AVCUST_BTN_BEARD_LEFT:
			Cycle_Beard(1);
			break;
		case AVCUST_BTN_BEARD_RIGHT:
			Cycle_Beard(2);
			break;
		case AVCUST_BTN_TATTOO_LEFT:
			TattooChooser->Unknown_585CC0(); Avatar->Set_Tattoo_Texture(TattooChooser->Get_Value()); Update_Facial_Feature();
			ShipPip->Unknown_84(Avatar);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); Update_Recustomization_Cost(); goto done;
		case AVCUST_BTN_TATTOO_RIGHT:
			TattooChooser->Unknown_585C90(); Avatar->Set_Tattoo_Texture(TattooChooser->Get_Value()); Update_Facial_Feature();
			ShipPip->Unknown_84(Avatar);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); Update_Recustomization_Cost(); goto done;
		case AVCUST_BTN_EYE_LEFT:
			GoggleChooser->Unknown_585CC0(); Avatar->Set_Goggles(GoggleChooser->Get_Value(), true); TheDX8MeshRenderer.Invalidate();
			Avatar->Apply_Appearance_Colors(client->Peek_Environment_Map_Manager()); ShipPip->Unknown_84(Avatar);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); Update_Recustomization_Cost(); goto done;
		case AVCUST_BTN_EYE_RIGHT:
			GoggleChooser->Unknown_585C90(); Avatar->Set_Goggles(GoggleChooser->Get_Value(), true); TheDX8MeshRenderer.Invalidate();
			Avatar->Apply_Appearance_Colors(client->Peek_Environment_Map_Manager()); ShipPip->Unknown_84(Avatar);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); Update_Recustomization_Cost(); goto done;
		case AVCUST_BTN_EAR_LEFT:
			EarChooser->Unknown_585CC0(); Avatar->Set_Ear(EarChooser->Get_Value(), true); TheDX8MeshRenderer.Invalidate();
			Avatar->Apply_Appearance_Colors(client->Peek_Environment_Map_Manager()); ShipPip->Unknown_84(Avatar);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); Update_Recustomization_Cost(); goto done;
		case AVCUST_BTN_EAR_RIGHT:
			EarChooser->Unknown_585C90(); Avatar->Set_Ear(EarChooser->Get_Value(), true); TheDX8MeshRenderer.Invalidate();
			Avatar->Apply_Appearance_Colors(client->Peek_Environment_Map_Manager()); ShipPip->Unknown_84(Avatar);
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2); Update_Recustomization_Cost(); goto done;
		case AVCUST_BTN_HAIR_COLOR:
		case AVCUST_BTN_EYE_COLOR:
			Set_Palette("fa_avatar_color.tga");
			Select_Color_Part(key);
			break;
		case AVCUST_BTN_SHIRT_PRIMARY_COLOR:
		case AVCUST_BTN_SHIRT_SECONDARY_COLOR:
		case AVCUST_BTN_PANTS_PRIMARY_COLOR:
		case AVCUST_BTN_PANTS_SECONDARY_COLOR:
			Select_Color_Part(key);
			break;
		case AVCUST_BTN_SKIN_COLOR:
			Set_Palette("fa_skin_color.tga");
			Select_Color_Part(key);
			break;
		case AVCUST_BTN_BODY_TYPE_LEFT:
			Cycle_Body_Type(1);
			break;
		case AVCUST_BTN_BODY_TYPE_RIGHT:
			Cycle_Body_Type(2);
			break;
		case AVCUST_BTN_PANTS_TYPE_LEFT:
			Cycle_Pants_Type(1);
			break;
		case AVCUST_BTN_PANTS_TYPE_RIGHT:
			Cycle_Pants_Type(2);
			break;
		case AVCUST_BTN_METAL_CHROME:
			Set_Metal(AVATAR_METAL_CHROME);
			break;
		case AVCUST_BTN_METAL_BRONZE:
			Set_Metal(AVATAR_METAL_BRONZE);
			break;
		case AVCUST_BTN_METAL_COPPER:
			Set_Metal(AVATAR_METAL_COPPER);
			break;
		default:
			return(false);
	}
	SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
done:	return(true);
login:	SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2); return(true);
}

// 0x54D720
void StarbaseAvatarCreationInterface::Set_Palette_Texture(int text)
{
	const char *names[] = { "text1", "text2", "Text3", "text4", "Text5", "Text6", "text7" };
	RefCountPtr<RenderObjClass> palette = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("COLOR_PALETTE"));
	if (palette) {
		RefCountPtr<TextureClass> texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture(names[text], MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
		if (texture) {
			Unknown_495FD0(palette.Peek(), texture.Peek(), 0);
		}
	}
}

// 0x54D8A0
void StarbaseAvatarCreationInterface::Create_Color_Pull()
{
	ColorPull = new UIAvatrPullClass;
	RenderObjClass *palette = InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("COLOR_PALETTE");
	Unknown_496AE0(palette, 0);
	ColorPull->Gadget = new Unknown_671300Class(palette, 0, *Layer, 0, 0, 0);
	ColorPull->Gadget->HighlightDisabled = true;
	ColorPull->Unknown_5859A0();
	palette->Release_Ref();
	ColorPull->Pull = InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("PULL_COLOR");
	Unknown_496AE0(ColorPull->Pull, 1);
	Unknown64.Unknown_6870E0(ColorPull->Gadget, 0x2F, View, 1, 1);
	Update_Color_Pull();
}

// 0x54DA50
void StarbaseAvatarCreationInterface::Create_Head_Pull()
{
	HeadPull = new UIAvatrPullClass;
	RefCountPtr<RenderObjClass> area = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("HEAD_AREA"));
	Unknown_496AE0(area.Peek(), 0);
	HeadPull->Gadget = new Unknown_671300Class(area.Peek(), 0, *Layer, 0, 0, 0);
	HeadPull->Gadget->HighlightDisabled = true;
	HeadPull->Unknown_5859A0();
	HeadPull->Pull = InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("HEAD_PULL");
	Unknown_496AE0(HeadPull->Pull, 1);
	Unknown64.Unknown_6870E0(HeadPull->Gadget, 0x2E, View, 1, 1);
}

// 0x54DC20
void StarbaseAvatarCreationInterface::Show_Mode_Gadgets(int mode, bool on)
{
	RefCountPtr<RenderObjClass> model = Create_Peek(InterfaceMesh->Peek_Object());	// NAME 2 builder: the render object it peeks
	int i;
	switch (mode) {
		case 1:
			for (i = 14; i < 29; i++) {
				Buttons[i]->Enable(on);
				Buttons[i]->Unknown_8C(!on);
				if (UIAvatarCustParts[i][1]) {
					FontSys *text = TheFontManager->Get_Style(UIAvatarCustParts[i][1], model.Peek());	// NAME 2 builder
					if (text) text->Set_Hidden(!on);
				}
			}
			if (ColorPull) {
				ColorPull->Gadget->Enable(on);
				ColorPull->Gadget->Unknown_8C(!on);
				ColorPull->Pull->Set_Hidden(!on);
			}
			if (Unknown2FC) {
				Unknown2FC->Gadget->Enable(false);
				Unknown2FC->Gadget->Unknown_8C(true);
				Unknown2FC->Pull->Set_Hidden(true);
			}
			if (Avatar->Get_Desc()->Gender == 1) {
				Buttons[16]->Enable(false);
				Buttons[16]->Unknown_8C(true);
				Buttons[17]->Enable(false);
				Buttons[17]->Unknown_8C(true);
				FontSys *text = TheFontManager->Get_Style("beard_buy_avatar00", model.Peek());
				if (text) text->Set_Hidden(true);
			}
			break;
		case 2:
			for (i = 29; i < 40; i++) {
				Buttons[i]->Enable(on);
				Buttons[i]->Unknown_8C(!on);
				if (UIAvatarCustParts[i][1]) {
					FontSys *text = TheFontManager->Get_Style(UIAvatarCustParts[i][1], model.Peek());	// NAME 2 builder
					if (text) text->Set_Hidden(!on);
				}
			}
			if (ColorPull) {
				ColorPull->Gadget->Enable(on);
				ColorPull->Gadget->Unknown_8C(!on);
				ColorPull->Pull->Set_Hidden(!on);
			}
			if (Unknown2FC) {
				Unknown2FC->Gadget->Enable(false);
				Unknown2FC->Gadget->Unknown_8C(true);
				Unknown2FC->Pull->Set_Hidden(true);
			}
			if (HeadPull) {
				HeadPull->Gadget->Enable(false);
				HeadPull->Gadget->Unknown_8C(true);
				HeadPull->Pull->Set_Hidden(true);
			}
			break;
	}
}

// The tab switch: the palette helper 0x5513E0 inlined twice, its two ~RefCountPtr out of line (0x4740B0) in both
// copies; the pip's +0xDC through an inline setter and the avatar through one pointer per tab (the client's single
// load of +0xBC), the head mode through Set_Head_Mode(flag)
// 0x54DFE0
void StarbaseAvatarCreationInterface::Select_Mode(int mode)
{
	if (CurrentMode == mode && (mode == 1 || mode == 2)) {
		return;
	}
	CurrentMode = mode;
	RefCountPtr<RenderObjClass> model = Create_Peek(InterfaceMesh->Peek_Object());	// NAME 2 builder: the render object it peeks
	RefCountPtr<RenderObjClass> frame = Create_Get(model->Get_Sub_Object_By_Name("FRAME_COLOR"));
	switch (mode) {
		case 1:
			Show_Mode_Gadgets(2, false);
			Show_Mode_Gadgets(1, true);
			Update_Facial_Feature();
			Move_Head_Pull(1, false, 0, 0);
			if (frame) frame->Set_Hidden(false);
			Select_Color_Part(0x1A);
			Set_Palette("fa_avatar_color.tga");
			ShipPip->Set_Near_View(true);
			ShipPip->Unknown_88();
			ShipPip->Unknown_8C();
			{ AvatarClass *avatar = Avatar.Peek(); avatar->Set_Head_Mode(true);	// NAME 2 builder
			}
			break;
		case 2:
			Show_Mode_Gadgets(1, false);
			Show_Mode_Gadgets(2, true);
			if (frame) frame->Set_Hidden(false);
			Select_Color_Part(0x24);
			Set_Palette("fa_avatar_color.tga");
			ShipPip->Set_Near_View(false);
			ShipPip->Unknown_88();
			ShipPip->Unknown_8C();
			{ AvatarClass *avatar = Avatar.Peek(); avatar->Set_Head_Mode(false);	// NAME 2 builder
			}
			break;
	}
}

// 0x54E3C0
void StarbaseAvatarCreationInterface::Update_Held_Buttons()
{
	if (Buttons[3]->Is_Held()) {
		ShipPip->Set_Turn_Speed_X(-UIAvatarCustTurn);
	} else if (Buttons[4]->Is_Held()) {
		ShipPip->Set_Turn_Speed_X(UIAvatarCustTurn);
	} else {
		ShipPip->TurnSpeedX = 0;
		ShipPip->TurnSpeedY = 0;
	}
	if (Buttons[11]->Is_Held()) {
		ShipPip->Set_Pan_Speed_X(-UIAvatarCustTilt);
	} else if (Buttons[10]->Is_Held()) {
		ShipPip->Set_Pan_Speed_X(UIAvatarCustTilt);
	} else if (Buttons[8]->Is_Held()) {
		ShipPip->Set_Pan_Speed_Y(-UIAvatarCustTilt);
	} else if (Buttons[9]->Is_Held()) {
		ShipPip->Set_Pan_Speed_Y(UIAvatarCustTilt);
	} else {
		ShipPip->PanSpeedX = 0;
		ShipPip->PanSpeedY = 0;
	}
	if (Buttons[5]->Is_Held()) {
		ShipPip->Set_Zoom_Speed(-UIAvatarCustRise);
	} else if (Buttons[6]->Is_Held()) {
		ShipPip->Set_Zoom_Speed(UIAvatarCustRise);
	} else {
		ShipPip->ZoomSpeed = 0;
	}
	if (CurrentMode == CUST_MODE_HEAD) {
		if (Buttons[27]->Is_Held()) {
			Zoom_Tattoo(1);
			return;
		}
		if (Buttons[28]->Is_Held()) {
			Zoom_Tattoo(2);
		}
	}
}

// 0x54E610
void StarbaseAvatarCreationInterface::Update_Dialog_State()
{
	Update_Held_Buttons();
	if (StarbaseView->Get_Unknown34()->Is_Active()) {
		if (!GadgetsHidden) {
			GadgetsHidden = true;
			Show_All_Gadgets(false);
			return;
		}
	}
	if (!StarbaseView->Get_Unknown34()->Is_Active() && GadgetsHidden) {
		GadgetsHidden = false;
		Show_All_Gadgets(true);
		Update_Buttons();
	}
}

// The view's client through Get_Client() and its envmaps through sclient.h's inline Peek_Environment_Map_Manager() (the client's eax)
// 0x54E690
void StarbaseAvatarCreationInterface::Cycle_Body_Type(int dir)
{
	int body = Avatar->Get_Desc()->Body_Type;
	int pants = Avatar->Get_Desc()->Pants_Type;
	if (dir == 2) {
		body = (body + 1) % 3;
	} else if (dir == 1) {
		if (--body < 0) {
			body = 2;
		}
	}
	Avatar->Load_Body(body, pants, true);
	Avatar->Apply_Appearance_Colors(StarbaseView->Get_Client()->Peek_Environment_Map_Manager());
	ShipPip->Unknown_84(Avatar);
	Update_Recustomization_Cost();
}

// As 0x54E690's, its twin for Pants_Type
// 0x54E7F0
void StarbaseAvatarCreationInterface::Cycle_Pants_Type(int dir)
{
	int body = Avatar->Get_Desc()->Body_Type;
	int pants = Avatar->Get_Desc()->Pants_Type;
	if (dir == 2) {
		pants = (pants + 1) % 3;
	} else if (dir == 1) {
		if (--pants < 0) {
			pants = 2;
		}
	}
	Avatar->Load_Body(body, pants, true);
	Avatar->Apply_Appearance_Colors(StarbaseView->Get_Client()->Peek_Environment_Map_Manager());
	ShipPip->Unknown_84(Avatar);
	Update_Recustomization_Cost();
}


// 0x54E950
void StarbaseAvatarCreationInterface::Cycle_Hair(int dir) {
	for (;;) { if (dir == 1) {
			HairChooser->Unknown_585CC0();
		} else {
			HairChooser->Unknown_585C90();
		}
		int gender = Avatar->Get_Desc()->Gender;
		if (gender != 1 || HairChooser->Get_Value()) {
			break; } }
	Avatar->Set_Hair(HairChooser->Get_Value(), true);
	Avatar->Apply_Appearance_Colors(StarbaseView->Get_Client()->Peek_Environment_Map_Manager());
	ShipPip->Unknown_84(Avatar);
	Update_Recustomization_Cost();
}

// As 0x54E690's, the chooser's value through Get_Value() (the client's eax)
// 0x54EAD0
void StarbaseAvatarCreationInterface::Cycle_Beard(int dir)
{
	if (dir == 1) {
		BeardChooser->Unknown_585CC0();
	} else {
		BeardChooser->Unknown_585C90();
	}
	Avatar->Set_Beard(BeardChooser->Get_Value(), true);
	Avatar->Apply_Appearance_Colors(StarbaseView->Get_Client()->Peek_Environment_Map_Manager());
	ShipPip->Unknown_84(Avatar);
	Update_Recustomization_Cost();
}

// (both avatar ids go through InterfaceMemberClass::Get_Client and Get_Avatar_ID(): read plainly the ids take ecx / edx where the client reuses eax and ecx)
// 0x54EC30
void StarbaseAvatarCreationInterface::Apply_Recustomization()
{
	SpaceClientClass *client = Client->As_Space_Client();
	client->Remove_Avatar(Get_Client()->Get_Avatar_ID());
	client->Add_Avatar(Get_Client()->Get_Avatar_ID(), *Avatar->Get_Desc());
	StarbaseInterface *starbase = (StarbaseInterface *)client->StarbaseView->Get_Starbase().Peek();	// NAME 2 builder: what it holds
	if (starbase) {
		starbase->Reload_Own_Avatar();
	}
	client->Send_Packet(&RecustomizeAvatarDonePacketClass(client->Get_Player_ID(), *Avatar->Get_Desc()));
}

// 0x54EE40
void StarbaseAvatarCreationInterface::Show_Active_Mode()
{
	Show_Mode_Gadgets(CurrentMode, true);
	if (ShipPip) {
		ShipPip->Enable(true);
	}
}

// 0x54EE80
void StarbaseAvatarCreationInterface::Hide_Active_Mode()
{
	Show_Mode_Gadgets(CurrentMode, false);
	if (ShipPip) {
		ShipPip->Enable(false);
	}
}

// 0x54EEC0
void StarbaseAvatarCreationInterface::Create_Choosers()
{
	char name[64];
	Destroy_Choosers();
	RefCountPtr<RenderObjClass> model = Create_Peek(InterfaceMesh->Peek_Object());	// NAME 2 builder: the render object it peeks
	_snprintf(name, sizeof(name), "%s%shair", UIAvatarCustGenders[Avatar->Get_Desc()->Gender], UIAvatarCustRaces[Avatar->Get_Desc()->Race]);
	HairChooser = new UIAvatrUnknown2ECStruct(model.Peek(), name, NULL, "HAIR", false);
	HairChooser->Set_Choice(Avatar->Get_Desc()->Hair_Num);
	HairChooser->Unknown_585D10();
	_snprintf(name, sizeof(name), "%s%sbeard", UIAvatarCustGenders[Avatar->Get_Desc()->Gender], UIAvatarCustRaces[Avatar->Get_Desc()->Race]);
	BeardChooser = new UIAvatrUnknown2ECStruct(model.Peek(), name, NULL, "BEARD", false);
	BeardChooser->Set_Choice(Avatar->Get_Desc()->Beard_Num);
	BeardChooser->Unknown_585D10();
	TattooChooser = new UIAvatrUnknown2ECStruct(model.Peek(), NULL, "atattoo", "TATTOO", false);
	TattooChooser->Set_Choice(Avatar->Get_Desc()->Tattoo_Texture_Num);
	TattooChooser->Unknown_585D10();
	_snprintf(name, sizeof(name), "%s%sGOGGLE", UIAvatarCustGenders[Avatar->Get_Desc()->Gender], UIAvatarCustRaces[Avatar->Get_Desc()->Race]);
	GoggleChooser = new UIAvatrUnknown2ECStruct(model.Peek(), name, NULL, "EYE", false);
	GoggleChooser->Set_Choice(Avatar->Get_Desc()->Goggle_Num);
	GoggleChooser->Unknown_585D10();
	_snprintf(name, sizeof(name), "%s%sEAR", UIAvatarCustGenders[Avatar->Get_Desc()->Gender], UIAvatarCustRaces[Avatar->Get_Desc()->Race]);
	EarChooser = new UIAvatrUnknown2ECStruct(model.Peek(), name, NULL, "EAR", false);
	EarChooser->Set_Choice(Avatar->Get_Desc()->Ear_Num);
	EarChooser->Unknown_585D10();
}

// 0x54F2B0
void StarbaseAvatarCreationInterface::Destroy_Choosers()
{
	if (HairChooser) {
		delete HairChooser;
		HairChooser = NULL;
	}
	if (BeardChooser) {
		delete BeardChooser;
		BeardChooser = NULL;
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

// The first +0x64 test goes through Unknown_671300Class::Is_Left_Held(), matching the client's inline
// layer so VC6 does not thread the first je past the client's subsequent re-test of +0x64 (B24, run 2026-11-27)

// 0x54F390
void StarbaseAvatarCreationInterface::Update_Head_Pull(int arg)
{
	UIAvatrPullClass *pull = HeadPull;
	if (pull->Gadget->Is_Left_Held()) {
		pull->Unknown08 = true;
	}
	if ((pull->Gadget->Unknown64 || pull->Gadget->Unknown65) && pull->Unknown08) {
		AABoxClass box;
		pull->Gadget->Get_Bounding_Box(box);
		float x;
		float y;
		float top, left, width, height;
		Get_Pointer_Position(&x, &y);
		x = x * 640.0f - 320.0f;
		y = 240.0f - y * 480.0f;
		x = WWMath::Min(x, box.Center.X + box.Extent.X);
		x = WWMath::Max(x, box.Center.X - box.Extent.X);
		y = WWMath::Min(y, box.Center.Y + box.Extent.Y);
		y = WWMath::Max(y, box.Center.Y - box.Extent.Y);
		RefCountPtr<RenderObjClass> model = Create_Peek(InterfaceMesh->Peek_Object());	// NAME 2 builder: the render object it peeks
		int bone = model->Get_Sub_Object_Bone_Index(pull->Pull);	// NAME 2 builder: the pull's bone in the model
		model->Capture_Bone(bone);
		Matrix3D tm = pull->Pull->Get_Transform();	// NAME 2 builder: the pull's transform
		tm.Set_X_Translation(x - box.Center.X);
		tm.Set_Y_Translation(y - box.Center.Y);
		tm[2][3] = 0.0f;
		model->Control_Bone(bone, tm, false);
		top = box.Center.Y - box.Extent.Y;
		left = box.Center.X - box.Extent.X;
		width = box.Extent.X * 2.0f;
		height = box.Extent.Y * 2.0f;
		Set_Tattoo_Point((x - left) / width, (y - top) / height);
		Zoom_Tattoo(0);
		Update_Recustomization_Cost();
	} else {
		pull->Unknown08 = false;
	}
	pull->Gadget->Clear_Button_Flags();
}

// A Vector2 point set member by member, tm[2][3] = 0, the edges declared up front, the tattoo offset built from the
// members, and each translation's product parenthesised ((width * point.X) + left: without the parentheses VC6
// schedules the adds otherwise)
// 0x54F6F0
void StarbaseAvatarCreationInterface::Move_Head_Pull(int unused, bool random, float du, float dv)
{
	UIAvatrPullClass *pull = HeadPull;
	Vector2 point;
	point.X = TattooOffset.X;
	point.Y = TattooOffset.Y;
	if (du > 0.0f) {
		point.X = WWMath::Min(point.X + du, 1.0f);
	} else {
		point.X = WWMath::Max(point.X + du, 0.0f);
	}
	if (dv > 0.0f) {
		point.Y = WWMath::Min(point.Y + dv, 1.0f);
	} else {
		point.Y = WWMath::Max(point.Y + dv, 0.0f);
	}
	AABoxClass box;
	pull->Gadget->Get_Bounding_Box(box);
	float top, left, width, height;
	if (random) {
		point.X = GlobalRandom(0, 100) / 100.0f;
		point.Y = GlobalRandom(0, 100) / 100.0f;
	}
	top = box.Center.Y - box.Extent.Y;
	left = box.Center.X - box.Extent.X;
	width = box.Extent.X * 2.0f;
	height = box.Extent.Y * 2.0f;
	RefCountPtr<RenderObjClass> model = Create_Peek(InterfaceMesh->Peek_Object());	// NAME 2 builder: the render object it peeks
	int bone = model->Get_Sub_Object_Bone_Index(pull->Pull);	// NAME 2 builder: the pull's bone in the model
	model->Capture_Bone(bone);
	Matrix3D tm = pull->Pull->Get_Transform();	// NAME 2 builder: the pull's transform
	tm.Set_X_Translation((width * point.X) + left - box.Center.X);
	tm.Set_Y_Translation((height * point.Y) + top - box.Center.Y);
	tm[2][3] = 0.0f;
	model->Control_Bone(bone, tm, false);
	TattooOffset.X = point.X;
	TattooOffset.Y = point.Y;
	Avatar->Set_Tattoo_Offset(Vector3(TattooOffset.X, 1.0f - TattooOffset.Y, TattooOffset.Z));
}

// 0x54FAA0
void StarbaseAvatarCreationInterface::Update_Color()
{
	if (ColorPull->Gadget->Is_Left_Held()) {
		ColorPull->Unknown08 = true;
	}
	if ((ColorPull->Gadget->Unknown64 || ColorPull->Gadget->Unknown65) && ColorPull->Unknown08) {
		AABoxClass box;
		ColorPull->Gadget->Get_Bounding_Box(box);
		float x;
		float y;
		Get_Pointer_Position(&x, &y);
		x = x * 640.0f - 320.0f;
		y = 240.0f - y * 480.0f;
		x = WWMath::Min(x, box.Center.X + box.Extent.X);
		x = WWMath::Max(x, box.Center.X - box.Extent.X);
		y = WWMath::Min(y, box.Center.Y + box.Extent.Y);
		y = WWMath::Max(y, box.Center.Y - box.Extent.Y);
		RenderObjClass *model = InterfaceMesh->Peek_Object();
		int bone = model->Get_Sub_Object_Bone_Index(ColorPull->Pull);	// NAME 2 builder: the pull's bone in the model
		model->Capture_Bone(bone);
		Matrix3D tm = ColorPull->Pull->Get_Transform();	// NAME 2 builder: the pull's transform
		tm.Set_X_Translation(x - box.Center.X);
		tm.Set_Y_Translation(y - box.Center.Y);
		model->Control_Bone(bone, tm, false);
		Vector2 point;
		point.X = (x - (box.Center.X - box.Extent.X)) / (box.Extent.X + box.Extent.X);
		point.Y = (y - (box.Center.Y - box.Extent.Y)) / (box.Extent.Y + box.Extent.Y);
		float cu;
		if (point.X < 0.01f) {
			cu = 0.01f;
		} else if (point.X > 0.99f) {
			cu = 0.99f;
		} else {
			cu = point.X;
		}
		float cv;
		if (point.Y < 0.01f) {
			cv = 0.01f;
		} else if (point.Y > 0.99f) {
			cv = 0.99f;
		} else {
			cv = point.Y;
		}
		Vector3 color;
		RenderObjGadgetClass *area = ColorPull->Gadget->As_RObjGadget();	// NAME 2 builder: the colour pull's gadget as a render object gadget
		Unknown_496C00(area->RObj, cu, 1.0f - cv, &color);
		ColorOffsets[CurrentPart].Set(cu, cv);
		switch (CurrentPart) {
			case 0:
				Avatar->Set_Hair_Color(color, true);
				break;
			case 1:
				Avatar->Set_Eye_Color(color);
				break;
			case 2:
				Avatar->Set_Part_Color(0, color);
				break;
			case 3:
				Avatar->Set_Part_Color(1, color);
				Set_Metal(-1);
				break;
			case 4:
				Avatar->Set_Part_Color(2, color);
				Set_Metal(-1);
				break;
			case 5:
				Avatar->Set_Part_Color(3, color);
				Set_Metal(-1);
				break;
			case 6:
				Avatar->Set_Part_Color(4, color);
				Set_Metal(-1);
				break;
		}
		Avatar->Apply_Appearance_Colors(StarbaseView->Get_Client()->Peek_Environment_Map_Manager());
		Update_Recustomization_Cost();
	} else {
		ColorPull->Unknown08 = false;
	}
	ColorPull->Gadget->Clear_Button_Flags();
}

// The translations through Set_X / Set_Y_Translation with the products parenthesised (either alone leaves
// Control_Bone's `push 0` hoisted above the matrix copy)
// 0x54FFC0
void StarbaseAvatarCreationInterface::Update_Color_Pull()
{
	AABoxClass box;
	ColorPull->Gadget->Get_Bounding_Box(box);
	float top = box.Center.Y - box.Extent.Y;
	float left = box.Center.X - box.Extent.X;
	float width = box.Extent.X * 2.0f;
	float height = box.Extent.Y * 2.0f;
	RenderObjClass *model = InterfaceMesh->Peek_Object();
	int bone = model->Get_Sub_Object_Bone_Index(ColorPull->Pull);	// NAME 2 builder: the pull's bone in the model
	model->Capture_Bone(bone);
	Matrix3D tm = ColorPull->Pull->Get_Transform();	// NAME 2 builder: the pull's transform
	tm.Set_X_Translation((width * ColorOffsets[CurrentPart].X) + left - box.Center.X);
	tm.Set_Y_Translation((height * ColorOffsets[CurrentPart].Y) + top - box.Center.Y);
	model->Control_Bone(bone, tm, false);
}

// 0x550140
void StarbaseAvatarCreationInterface::Select_Color_Part(int id)
{
	switch (id) {
		case AVCUST_BTN_HAIR_COLOR:
			CurrentPart = PART_HAIR;
			break;
		case AVCUST_BTN_EYE_COLOR:
			CurrentPart = PART_EYE;
			break;
		case AVCUST_BTN_SKIN_COLOR:
			CurrentPart = PART_SKIN;
			break;
		case AVCUST_BTN_SHIRT_PRIMARY_COLOR:
			CurrentPart = PART_SHIRT_PRIMARY;
			MetalIndex = Avatar->Get_Desc()->Shirt_Primary_Metal;
			break;
		case AVCUST_BTN_SHIRT_SECONDARY_COLOR:
			CurrentPart = PART_SHIRT_SECONDARY;
			MetalIndex = Avatar->Get_Desc()->Shirt_Secondary_Metal;
			break;
		case AVCUST_BTN_PANTS_PRIMARY_COLOR:
			CurrentPart = PART_PANTS_PRIMARY;
			MetalIndex = Avatar->Get_Desc()->Pants_Primary_Metal;
			break;
		case AVCUST_BTN_PANTS_SECONDARY_COLOR:
			CurrentPart = PART_PANTS_SECONDARY;
			MetalIndex = Avatar->Get_Desc()->Pants_Secondary_Metal;
			break;
	}
	Update_Color_Pull();
	Update_Buttons();
}

// The step's last test reads zoom, not movable (the client's reload of zoom's slot before pop edi): with it the
// two bools take the client's slots (zoom set then cleared in memory, zoom's 1 from the ebx kept for the
// CurrentMode == 1 compare)
// 0x5502F0
void StarbaseAvatarCreationInterface::Update_Facial_Feature()
{
	AvatarDescriptionClass desc(*Avatar->Get_Desc());
	bool movable;
	int scale;
	desc.Get_Facial_Feature(movable, scale);
	MaxZoom = (float)scale;
	if (CurrentMode == 1) {
		HeadPull->Gadget->Enable(movable);
		HeadPull->Gadget->Unknown_8C(!movable);
		HeadPull->Pull->Set_Hidden(!movable);
		if (!movable) {
			TattooOffset.X = 0.5f;
			TattooOffset.Y = 0.5f;
		}
		bool zoom = MaxZoom > 1.0f;
		Buttons[27]->Enable(zoom);
		Buttons[27]->Unknown_8C(!zoom);
		Buttons[28]->Enable(zoom);
		Buttons[28]->Unknown_8C(!zoom);
		if (!zoom) {
			TattooOffset.Z = 1.0f;
		}
	}
	TattooOffset.Z = WWMath::Min(TattooOffset.Z, MaxZoom);
	TattooOffset.Z = WWMath::Max(TattooOffset.Z, 0.5f);
	Zoom_Tattoo(0);
}

// 0x550550
void StarbaseAvatarCreationInterface::Zoom_Tattoo(int dir)
{
	float step = TattooOffset.Z * 0.033333335f;	// NAME 2 builder
	if (dir == 1) {
		TattooOffset.Z = WWMath::Max(TattooOffset.Z - step, 0.5f);
		if (TattooOffset.Z == 0.5f) {
			Buttons[27]->Enable(false);
		}
		Buttons[28]->Enable(true);
	} else if (dir == 2) {
		TattooOffset.Z = WWMath::Min(step + TattooOffset.Z, MaxZoom);
		if (TattooOffset.Z == MaxZoom) {
			Buttons[28]->Enable(false);
		}
		Buttons[27]->Enable(true);
	}
	Move_Head_Pull(1, false, 0, 0);
	Update_Recustomization_Cost();
}

// 0x550670
void StarbaseAvatarCreationInterface::Update_Buttons()
{
	if (CurrentMode == CUST_MODE_HEAD) {
		Buttons[0]->IsSelected = true;
		Buttons[0]->Start_Flashing(0, NULL);
	} else {
		Buttons[0]->IsSelected = false;
		Buttons[0]->Stop_Flashing();
	}
	if (CurrentMode == CUST_MODE_BODY) {
		Buttons[1]->IsSelected = true;
		Buttons[1]->Start_Flashing(0, NULL);
	} else {
		Buttons[1]->IsSelected = false;
		Buttons[1]->Stop_Flashing();
	}
	if (CurrentPart == 0) {
		Buttons[24]->Stop_Flashing();
		Buttons[24]->IsSelected = true;
		Buttons[24]->Start_Flashing(0, NULL);
	} else {
		Buttons[24]->IsSelected = false;
		Buttons[24]->Stop_Flashing();
	}
	if (CurrentPart == 1) {
		Buttons[25]->IsSelected = true;
		Buttons[25]->Start_Flashing(0, NULL);
	} else {
		Buttons[25]->IsSelected = false;
		Buttons[25]->Stop_Flashing();
	}
	if (CurrentPart == 2) {
		Buttons[26]->IsSelected = true;
		Buttons[26]->Start_Flashing(0, NULL);
	} else {
		Buttons[26]->IsSelected = false;
		Buttons[26]->Stop_Flashing();
	}
	if (CurrentPart == 3) {
		Buttons[33]->Stop_Flashing();
		Buttons[33]->IsSelected = true;
		Buttons[33]->Start_Flashing(0, NULL);
	} else {
		Buttons[33]->IsSelected = false;
		Buttons[33]->Stop_Flashing();
	}
	if (CurrentPart == 4) {
		Buttons[34]->IsSelected = true;
		Buttons[34]->Start_Flashing(0, NULL);
	} else {
		Buttons[34]->IsSelected = false;
		Buttons[34]->Stop_Flashing();
	}
	if (CurrentPart == 5) {
		Buttons[35]->IsSelected = true;
		Buttons[35]->Start_Flashing(0, NULL);
	} else {
		Buttons[35]->IsSelected = false;
		Buttons[35]->Stop_Flashing();
	}
	if (CurrentPart == 6) {
		Buttons[36]->IsSelected = true;
		Buttons[36]->Start_Flashing(0, NULL);
	} else {
		Buttons[36]->IsSelected = false;
		Buttons[36]->Stop_Flashing();
	}
}

// 0x550970
void StarbaseAvatarCreationInterface::Set_Metal(int value)
{
	if (CurrentMode != 2) {
		return;
	}
	MetalIndex = value;
	switch (CurrentPart) {
		case 3: Avatar->Set_Part_Metal(1, value); break;
		case 4: Avatar->Set_Part_Metal(2, value); break;
		case 5: Avatar->Set_Part_Metal(3, value); break;
		case 6: Avatar->Set_Part_Metal(4, value); break;
	}
	Avatar->Apply_Appearance_Colors(StarbaseView->Get_Client()->Peek_Environment_Map_Manager());
	Update_Recustomization_Cost();
}

// (each model through Peek_Render_Obj(): the argument gets its own register and the frame time's second global stays out of ebp; block 3 is the same if / else as blocks 1 and 2: with ref_ptr.h's Create_Peek called directly its two Rotate_Y sites stay out of line as the client's, matrix3d.h's copy 0x551270)
// 0x550A10
void StarbaseAvatarCreationInterface::Rotate_Metal_Buttons()
{

	if (CurrentMode != 2) {
		return;
	}
	float time = WW3D::Get_Frame_Time() / 1000.0f;	// NAME 2 builder
	float slow = time * 0.3f;
	float fast = time + time;
	RefCountPtr<RenderObjClass> model = Create_Peek(Buttons[37]->Peek_Render_Obj());	// NAME 2 builder: the render object it peeks
	if (model) {
		Matrix3D tm = model->Get_Transform();
		if (MetalIndex == 0) {
			MetalTransforms[0].Rotate_Y(fast);
		} else {
			MetalTransforms[0].Rotate_Y(slow);
		}
		int bone = InterfaceMesh->Peek_Object()->Get_Bone_Index(UIAvatarCustParts[37][0]);	// NAME 2 builder
		InterfaceMesh->Peek_Object()->Capture_Bone(bone);
		InterfaceMesh->Peek_Object()->Control_Bone(bone, MetalTransforms[0]);
		Matrix3D newtm(MetalTransforms[0]);	// NAME 2 builder
		Vector3 pos;
		tm.Get_Translation(&pos);
		newtm.Set_Translation(pos);
		model->Set_Transform(newtm);
		Buttons[37]->Update_Flash_Transform();
	}
	model = Create_Peek(Buttons[38]->Peek_Render_Obj());
	if (model) {
		Matrix3D tm = model->Get_Transform();
		if (MetalIndex == 1) {
			MetalTransforms[1].Rotate_Y(fast);
		} else {
			MetalTransforms[1].Rotate_Y(slow);
		}
		int bone = InterfaceMesh->Peek_Object()->Get_Bone_Index(UIAvatarCustParts[38][0]);	// NAME 2 builder
		InterfaceMesh->Peek_Object()->Capture_Bone(bone);
		InterfaceMesh->Peek_Object()->Control_Bone(bone, MetalTransforms[1]);
		Matrix3D newtm(MetalTransforms[1]);	// NAME 2 builder
		Vector3 pos;
		tm.Get_Translation(&pos);
		newtm.Set_Translation(pos);
		model->Set_Transform(newtm);
		Buttons[38]->Update_Flash_Transform();
	}
	model = Create_Peek(Buttons[39]->Peek_Render_Obj());
	if (model) {
		Matrix3D tm = model->Get_Transform();
		if (MetalIndex == 2) {
			MetalTransforms[2].Rotate_Y(fast);
		} else {
			MetalTransforms[2].Rotate_Y(slow);
		}
		int bone = InterfaceMesh->Peek_Object()->Get_Bone_Index(UIAvatarCustParts[39][0]);	// NAME 2 builder
		InterfaceMesh->Peek_Object()->Capture_Bone(bone);
		InterfaceMesh->Peek_Object()->Control_Bone(bone, MetalTransforms[2]);
		Matrix3D newtm(MetalTransforms[2]);	// NAME 2 builder
		Vector3 pos;
		tm.Get_Translation(&pos);
		newtm.Set_Translation(pos);
		model->Set_Transform(newtm);
		Buttons[39]->Update_Flash_Transform();
	}
}


























































































































































































































































































































































































































































































































































































































































































































































// 0x551300
void StarbaseAvatarCreationInterface::Unknown_551300() {}
// 0x551320
void StarbaseAvatarCreationInterface::On_Button_Flash(FlashingGadgetEvent *event, GadgetClass *sender)	// NAME 2 builder [event 2, sender 2]
{
	FAIL_IF(!event)
		return;

	GadgetClass *gadget = event->Gadget;
	FAIL_IF(!gadget)
		return;
	if (gadget->Flash && gadget->Is_Mouse_Over()) {
		if (gadget == Buttons[0] || gadget == Buttons[1] || gadget == Buttons[12] || gadget == Buttons[13]) {
			SoundLibrary::Play_2D_Sound("Login_Mouse_Over_Buttons", 2);
		}
	}
}

// 0x5513E0
void StarbaseAvatarCreationInterface::Set_Palette(const char *name)
{
	RefCountPtr<RenderObjClass> mesh = Create_Peek(InterfaceMesh->Peek_Object());	// NAME 2 builder: the interface mesh's object
	RefCountPtr<RenderObjClass> palette = Create_Get(mesh->Get_Sub_Object_By_Name("COLOR_PALETTE"));
	TextureClass *texture = WW3DAssetManager::Get_Instance()->Get_Texture(name, MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true);
	if (texture) {
		Unknown_495FD0(palette.Peek(), texture, 0);
		texture->Release_Ref();
	}
}

// 0x551520
void StarbaseAvatarCreationInterface::Update_Cost_Text(bool any)
{
	AuxDataClass *aux = (AuxDataClass *)Client->As_Space_Client()->AuxData;	// NAME 2 builder
	const DeltaMoney *money;	// NAME 2 builder
	if (any) {
		money = Find_Valid<DeltaMoney>(aux, "Money");
	} else {
		money = Find_Changed<DeltaMoney>(aux, "Money");
	}
	if (money) {
		Credits = money->Value;
		FontSys *text = TheFontManager->Get_Style("credits_buy_avatar00", InterfaceMesh->Peek_Object());
		if (text) {
			std::string line("Credits: ");
			line += Credits.Amount_As_Text(true);
			text->Change_Text(line.c_str(), 0);
		}
	}
	FontSys *text = TheFontManager->Get_Style("cost_buy_avatar00", InterfaceMesh->Peek_Object());
	if (text) {
		std::string line("Cost: ");
		line += TotalCost.Amount_As_Text(true);
		text->Change_Text(line.c_str(), 0);
	}
}

// 0x551900
void StarbaseAvatarCreationInterface::Display_Confirmation()
{
	if (TotalCost == MoneyType()) {
		View->Get_Unknown34()->Unknown_588A70("NO_CHANGES", 0, NULL, 0x140, 0, 0);
	} else if (Credits >= TotalCost) {
		char text[128];
		_snprintf(text, sizeof(text), "Total changes cost %s credits. Proceed with update?", TotalCost.Amount_As_Text(false).c_str());
		View->Get_Unknown34()->Unknown_588A70("AVATAR_CONFIRMATION", 0, text, 0x140, 0, 0);
	} else {
		View->Get_Unknown34()->Unknown_588A70("NEED_FUNDS", 0, NULL, 0x140, 0, 0);
	}
}

// 0x551A80
void StarbaseAvatarCreationInterface::Update_Confirmation()
{
	if (View->Get_Unknown34()->Is_Active()) {
		int button = View->Get_Unknown34()->Unknown_5890B0("AVATAR_CONFIRMATION");
		if (button) {
			if (button == 1) {
				Apply_Recustomization();
				StarbaseView->Request_Close();
			}
			View->Get_Unknown34()->Deactivate();
		}
		if (View->Get_Unknown34()->Unknown_5890B0("NEED_FUNDS")) {
			View->Get_Unknown34()->Deactivate();
		}
		if (View->Get_Unknown34()->Unknown_5890B0("NO_CHANGES")) {
			View->Get_Unknown34()->Deactivate();
		}
	}
}

// 0x551B20
void StarbaseAvatarCreationInterface::Show_All_Gadgets(bool on)
{
	int i;
	for (i = 0; i < 14; i++) {
		if (Buttons[i]) Buttons[i]->Enable(on);
	}
	for (i = 0; i < 15; i++) {
		if (Buttons[i + 14]) Buttons[i + 14]->Enable(on);
	}
	for (i = 0; i < 11; i++) {
		if (Buttons[i + 29]) Buttons[i + 29]->Enable(on);
	}
	if (ShipPip) ShipPip->Enable(on);
	if (ColorPull) ColorPull->Gadget->Enable(on);
	if (HeadPull) HeadPull->Gadget->Enable(on);
}

// 0x551BF0
void StarbaseAvatarCreationInterface::Update_Recustomization_Cost()
{
	if (CostsLoaded) {
		AvatarDescriptionClass *newavatar = &Avatar->Desc;
		TotalCost = CostTable.Unknown_8493F0(&OriginalDesc, newavatar);
	}
}

// 0x551C40
void StarbaseAvatarCreationInterface::Set_Recustomization_Cost(const RecustomizationCostClass &cost)
{
	CostTable.Costs = cost.Costs;
	CostsLoaded = true;
}

// 0x551C80
void StarbaseAvatarCreationInterface::Request_Recustomization_Cost()
{
	SpaceClientClass *client = Client->As_Space_Client();
	int id = client->Get_Player_ID();	// NAME 1: neutral (D10)
	client->Send_Packet(&StarbaseReqPacketClass(id, 10, 0));
}

/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ui_avatar_cust.cpp (its __FILE__, 0x551320's FAIL_IFs on lines 2210 / 2214)
**
**	The avatar customisation window, StarbaseAvatarCreationInterface (the client's RTTI: the type
**	descriptor of its FlashingGadgetEvent callback, 0xB7AC88, sits in this file's literals): so far
**	0x550670, 0x550970 and 0x550A10 (exact; matrix3d.h's out-of-line Rotate_Y 0x551270 comes with
**	it) (TG4, claim #63), and 0x5513E0-0x551C80 after the FAIL_IFs of 0x551320 (TK6, claim #87): the
**	palette texture, the credits and cost texts, the confirmation box and its answers, the gadgets
**	shown, the cost of the changes, the costs kept, the STARBASE_REQUEST. The file's evidence: they sit
**	between ui_attrb_skills.cpp's last functions (0x54B370) and ui_avatar_dialog.cpp's first (0x551FB0,
**	its asserts from line 85); the literals of 0x5513E0-0x551C80 ('COLOR_PALETTE' 0xB7AA2C, 'Cost: '
**	0xB7ABC0 to 'NO_CHANGES' 0xB7AC70) lie in this file's block of literals, around its __FILE__
**	(0xB7AB88), before the callback's type name and ui_avatar_dialog.cpp's first literal (0xB7AD0C).
**	Before 0x550670 (TK15, claims #119 / #120): 0x54E610 (the gadgets hidden while the view's +0x34 is
**	active), 0x54EC30 (the new look sent, RECUSTOMIZE_AVATAR_DONE: exact, FX3; it brings StarbaseViewClass's
**	Get_Starbase 0x54EDA0 and the packet's implicit destructor 0x54EDD0 out of line), 0x54F2B0 (+0x368..+0x378
**	deleted), 0x550140 (the part buttons) and 0x550550 (the zoom); exact since (once register) 0x54E690 / 0x54E7F0 (the
**	body and pants types), 0x54E950 (+0x368's value) and 0x54EAD0 (+0x36C's value); 0x54E3C0 (the model's
**	turn while a turn button is held: 0x54E610 calls it), 0x54EE40 / 0x54EE80 (reached only through a table)
**	exact. +0xBC is a RefCountPtr (0x54E690 hands it to +0xB8's
**	slot +0x84 through a converted temporary). The file starts at 0x54B760, its PermStringInit static (0xBE5B34,
**	atexit 0x54B790): 0x54B370 is ui_attrb_skills.cpp's (its FAIL_IF, line 577), and 0x54B740 / 0x54B750 are
**	adjustor thunks to 0x549800 (ui_attrb_skills.cpp's class); the constructor 0x54B7B0 ('buy_avatar00') and
**	the destructor 0x54BAB0 follow.
**	2026-11-04 (UAC): the window's base is MeshInterfaceClass (the mesh at +0x84, the layer at +0xAC); exact
**	since: the constructor 0x54B7B0, the deleting destructor 0x54BA80 and its thunks 0x551F90 / 0x551FA0, the
**	per-frame 0x54CAE0 (0x54E610 inlined), 0x54D720 (the palette texture), 0x54D8A0 / 0x54DA50 (the colour and
**	head pulls made), 0x54DC20 (a mode's gadgets shown), 0x54EEC0 (the choosers made), 0x54FAA0 (the colour pull
**	dragged), 0x551320 (the FlashingGadgetEvent handler) and the destructor 0x54BAB0 (the callback taken off
**	through SignalMap::Remove, its base SignalBaseClass::CallbackImpl<FlashingGadgetEvent>'s constructor
**	0x551EE0 out of line as the client's; 0x551EE0-0x551F70 exact with it). Exact since: 0x54DFE0 (the tab
**	switch, once inline budget as ui_avatr.cpp's 0x556B20), 0x54F6F0 (the tattoo pull), 0x54FFC0 and 0x5502F0.
**	Also exact: 0x54F390 (the head pull dragged; once one byte, the client re-tests +0x64). Init 0x54BD30
**	(slot +0x54) exact (SA, 2026-11-20). The key handler 0x54CBC0 (slot +0x68) exact (once masked 31, SA 2026-11-20).
**	+0xC0 is the old look (an AvatarDescriptionClass, 0x10C bytes, up to the gadgets at +0x1CC), the avatar's +0xF8
**	the new one; the +0xB8 gadget is ship_pip.cpp's (ship_pip.h's ShipPIPClass).
*/
