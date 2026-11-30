// Earth & Beyond client (reconstruction): app\Client\ui_shipcust.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include <vector>
#include <map>
#include <string>
#include "sclient.h"
#include "tasks\tsk_login.h"
#include "rendobj.h"
#include "layer.h"
#include "assetmgr.h"
#include "texture.h"
#include "matrix3d.h"
#include "aabox.h"
#include "random.h"
#include "dx8renderer.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\shared\g_assert.h"
#include "..\audio\soundlib.h"
#include "tutorial_manager.h"
#include "ui_shipcust.h"
#include "ship_pip.h"
#include "shiputils.h"
#include "charview.h"
#include "env_map_manager.h"
#include "gadget.h"
#include "gd_robj.h"
#include "textgadg.h"
#include "gd_uimesh.h"
#include "local_interface_sort.h"
#include "fontmanager.h"
#include "fontdatabase.h"
#include "unknown_signalbase.h"
extern FontManagerClass *TheFontManager;			// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: 0xBE67C4
extern RandomClass Unknown_BDBB84;					// NAME 1 [Unknown_BDBB84]: neutral (D10), as eff_o.cpp's
void Unknown_Debug_Print(const char *text);			// NAME 1 [Unknown_Debug_Print]: 0x509E30 (dbgmgr.cpp), as tsk_login.cpp's
void Unknown_496AE0(RenderObjClass *robj, bool make_geometry_unique);	// 0x496AE0 (ro_funcs.cpp)
bool Unknown_495FD0(RenderObjClass *robj, TextureClass *tex, int stage);	// 0x495FD0 (ro_funcs.cpp): the texture onto the model
void Unknown_496C00(RenderObjClass *robj, float u, float v, Vector3 *color);	// 0x496C00 (ro_funcs.cpp, cdecl): the model's texture colour at (u, v)  // NAME 1 [all]: what the callers pass
void Unknown_42ECF0(float *x, float *y);			// 0x42ECF0 (cdecl): the pointer's position, 0..1, as scriptedmovie.cpp's
#include "..\shared\auth_product.h"
// The control keys (0x10 bytes) and InterfaceClass +0x4C's list, as ui_login.cpp declares them
#include "control_key_list.h"	// ControlKeyListClass: InterfaceClass +0x4C (Add 0x721E60, Remove 0x721EF0), keyed by kernel.h's KernelEventClass










// The gadget events' callback and the signal map, as ui_login.cpp declares them
// (the signal map: unknown_signalbase.h's SignalMap, its Add / Remove)





typedef SignalBaseClass::MemberCallback<GadgetClass, ShipCustomizeInterface, void (ShipCustomizeInterface::*)(FlashingGadgetEvent *, GadgetClass *), FlashingGadgetEvent> ShipCustCallbackClass;	// NAME 1 [ShipCustCallbackClass]: neutral (D10); vtable 0xAF7970

// The decal library (decal.h): its header inlines that this file calls out of line are emitted here too (COMDATs; the
// client's copies 0x618A50, 0x618C10, 0x619280, 0x61DF40 sit in ui_ship_cust.cpp's object, which emits them as well)
#include "decal.h"


















// The colour palette's pull gadget (0x80 bytes, constructor 0x671300) and the palette with its pull (0x10 bytes,
// constructor 0x585920), as unknown_585920.cpp declares them (ui_avatr.cpp's names)
class UIMeshClass;
#include "unknown_671300.h"





















class UIAvatrPullClass	// NAME 1: neutral (D10), as ui_avatr.cpp's
{
public:
	UIAvatrPullClass();									// 0x585920
	~UIAvatrPullClass();								// 0x585950
	void Unknown_5859A0();								// 0x5859A0 (the pull model onto the gadget's box centre)

	Unknown_671300Class *Gadget;					// +0x00  // NAME 1: neutral (D10)
	RenderObjClass *Pull;								// +0x04 ('PULL_COLOR')  // NAME 2: what ui_avatr.cpp's 0x556290 puts there
	bool Unknown08;										// +0x08 (dragging)
	float Unknown0C;									// +0x0C (0.5)
};


static char Unknown_BE5E2C[0xF];					// 0xBE5E2C (0x621530's name)  // NAME 1: neutral (D10)
static const char *Page_Files[][2] = { { "FA_SHIP01", "fa_ship01.ini" }, { "FA_SHIP02", "fa_ship02.ini" }, { "FA_SHIP03", "fa_ship03.ini" }, { "FA_SHIP04", "fa_ship04.ini" } };	// NAME 3 agree qwen+sonnet; was Unknown_B89C60: neutral (D10)
static const char *Hull_Style_Names[] = { "HULL00_fa_ship01", "HULL01_fa_ship01", "HULL02_fa_ship01" };	// NAME 3 agree qwen+sonnet; was Unknown_B89C80: neutral (D10)
static const char *Wing_Style_Names[] = { "WING00_fa_ship01", "WING01_fa_ship01", "WING02_fa_ship01" };	// NAME 3 agree qwen+sonnet; was Unknown_B89C8C: neutral (D10)


// @0x620D20
Unknown620D20Class::Unknown620D20Class() :
	HullVariant(0),
	WingVariant(0),
	ProfessionVariant(0),
	EngineVariant(0)
{
}
// @0x620E40
Unknown620D20Class::Unknown620D20Class(const ShipCustDescClass &desc, EnvironmentMapManagerClass *environmentmapmanager, SClientUnknown1334Class *decalmaterialmanager) :
	Desc(desc),
	HullVariant(0),
	WingVariant(0),
	ProfessionVariant(0),
	EngineVariant(0)
{
	Unknown_621790(environmentmapmanager, Desc.Selected_Decal == 0x7FFFFFF ? 0 : Desc.Selected_Decal + 1, decalmaterialmanager);
}



// @0x6210A0
Unknown620D20Class::~Unknown620D20Class()
{
	Release_Models();
}














// @0x6211D0
void Unknown620D20Class::Unknown_6211D0(EnvironmentMapManagerClass *environmentmapmanager)
{
	std::vector<ColorizationRegionStruct> regions;
	G_ASSERT(environmentmapmanager != NULL);/*@L174*/
	for (int i = 0; i < 4; i++) {
		ColorizationRegionStruct region;
		ShipCustSettingsClass &first = Desc.Parts[i].Settings[0];
		ColorizationHalfStruct half0;
		if (first.Metal != METAL_NONE) {
			half0.Unknown00 = first.Metal; half0.Unknown04.Set(1.0f, 1.0f, 1.0f);
		} else {
			half0.Unknown00 = first.Is_Matte ? -2 : -1; half0.Unknown04 = first.Color;
		}
		ShipCustSettingsClass &second = Desc.Parts[i].Settings[1];
		ColorizationHalfStruct half1;
		if (second.Metal != METAL_NONE) {
			half1.Unknown00 = second.Metal; half1.Unknown04.Set(1.0f, 1.0f, 1.0f);
		} else {
			half1.Unknown00 = second.Is_Matte ? -2 : -1; half1.Unknown04 = second.Color;
		}
		region.first = half0;
		region.second = half1;
		regions.push_back(region);
	}
	Unknown_80EFF0(HullModel.Peek(), regions, environmentmapmanager);
}



































// NOT EXACT: functional (D64)
// @0x621390
void Unknown620D20Class::Unknown_621390(int decal, SClientUnknown1334Class *decalmaterialmanager)
{
	std::vector<DecalStruct> decals;
	G_ASSERT(decalmaterialmanager != NULL);/*@L237*/
	if (decal > 0) {
		decal--;
	} else if (decal >= 0) {
		decal = 0x7FFFFFF;
	}
	DecalStruct one;
	one.Unknown00 = 1;
	one.Unknown04 = decal;
	one.Unknown08.Set(1.0f, 1.0f, 1.0f, 1.0f);
	decals.push_back(one);
	one.Unknown00 = 2;
	one.Unknown04 = decal;
	one.Unknown08.Set(1.0f, 1.0f, 1.0f, 1.0f);
	decals.push_back(one);
	Unknown_80E8C0(HullModel.Peek(), decals, decalmaterialmanager);
}



// @0x621500
void Unknown620D20Class::Update_Name_Color()
{
	Unknown_80FF20(HullModel.Peek(), Desc.Ship_Name, (float *)&Desc.Ship_Name_Color);
}



// @0x621530
char *Unknown620D20Class::Get_Part_Model_Name(int race, int part, int style, int variant)
{
	style++; variant++;
	char race_char = 'T';
	char part_char = 'H';
	switch (race) {
		case 0: race_char = 'T'; break;
		case 1: race_char = 'J'; break;
		case 2: race_char = 'P'; break;
	}


	switch (part) {
		case 0:
			part_char = 'H';
			break;
		case 1:
			part_char = 'P';
			switch (style - 1) {
				case 0: style = 2; break;
				case 1: style = 1; break;
				case 2: style = 3; break;
			}


			break;
		case 2:
			part_char = 'W';
			break;
		case 3:
			part_char = 'E';
			style = 0;
			break;
	}
	_snprintf(Unknown_BE5E2C, sizeof(Unknown_BE5E2C), "S%c%c%d%d", race_char, part_char, style, variant);
	return(Unknown_BE5E2C);
}



// @0x621610
bool Unknown620D20Class::Unknown_621610(RenderObjClass *model, RenderObjClass *part, const char *format)
{
	char name[0x32];
	bool any = false; bool more = true;
	for (int i = 1; more; i++) {
		_snprintf(name, sizeof(name), format, i);
		if (model->Get_Bone_Index(name) != 0) {
			RenderObjClass *copy = part->Clone();
			model->Add_Sub_Object_To_Bone(copy, name);
			copy->Release_Ref();
			any = true;
		} else more = false;
	}

	return(any);
}



// @0x6216D0
void Unknown620D20Class::Unknown_6216D0(RenderObjClass *model, const char *format)
{
	if (model == NULL) {
		return;
	}
	char name[0x32];
	bool more = true;
	for (int i = 1; more; i++) {
		_snprintf(name, sizeof(name), format, i);
		int bone = model->Get_Bone_Index(name);
		if (bone != 0) {
			RenderObjClass *sub = model->Get_Sub_Object_On_Bone(0, bone);
			model->Remove_Sub_Objects_From_Bone(name);
			if (sub) {
				sub->Release_Ref();
			}
		} else more = false;
	}
}











































































































































// @0x621790
void Unknown620D20Class::Unknown_621790(EnvironmentMapManagerClass *environmentmapmanager, int decal, SClientUnknown1334Class *decalmaterialmanager)
{
	Release_Models();
	int race = Desc.Race; char *name = Get_Part_Model_Name(race, 0, Desc.Hull_Style, HullVariant); HullModel = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(name));
	name = Get_Part_Model_Name(race, 3, 0, EngineVariant); EngineModel = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(name));
	Unknown_621610(HullModel.Peek(), EngineModel.Peek(), "~03_%02d");
	name = Get_Part_Model_Name(race, 2, Desc.Wing_Style, WingVariant); WingModel = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(name));
	Unknown_621610(WingModel.Peek(), EngineModel.Peek(), "~03_%02d");
	int profession = Desc.Profession; name = Get_Part_Model_Name(race, 1, profession, ProfessionVariant); Unknown16C = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(name));
	Unknown_621610(Unknown16C.Peek(), EngineModel.Peek(), "~03_%02d");
	if (race == 2 && Desc.Profession == 0) {
		WeaponModel = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("PU43"));
		Unknown_621610(Unknown16C.Peek(), WeaponModel.Peek(), "~weap_%02d");
	}
	int result = HullModel->Add_Sub_Object_To_Bone(Unknown16C.Peek(), "~01");
	G_ASSERT(result);/*@L501*/


	result = HullModel->Add_Sub_Object_To_Bone(WingModel.Peek(), "~02");
	G_ASSERT(result);/*@L505*/
	Unknown_6211D0(environmentmapmanager);
	Unknown_621390(decal, decalmaterialmanager);
	Unknown_80FF20(HullModel.Peek(), Desc.Ship_Name, (float *)&Desc.Ship_Name_Color);
	Set_Engine_Glow(HullModel.Peek(), 0);
}

	// the client calls 0x621E20 from the dtor 0x6210A0 and 0x621790

// @0x621E20
void Unknown620D20Class::Release_Models()
{
	Unknown_6216D0(HullModel.Peek(), "~03_%02d");
	Unknown_6216D0(WingModel.Peek(), "~03_%02d");
	Unknown_6216D0(Unknown16C.Peek(), "~03_%02d");
	if (WeaponModel) {
		Unknown_6216D0(Unknown16C.Peek(), "~weap_%02d");
	}
	WingModel = NULL;
	Unknown16C = NULL;
	EngineModel = NULL;
	HullModel = NULL;
	WeaponModel = NULL;
}

static EnvironmentMapManagerClass *Get_Environment_Maps(CharacterViewClass *view) { return(view->EnvironmentMapManager); }	// NAME 3 agree qwen+sonnet; was Unknown_Env_Maps: neutral (D10); a file-static accessor layer (ui_avsel.cpp reads +0x3A4 through CharacterViewClass::Get_Unknown3A4)
// the three models' init-list stores, Selected_Decal through a ShipCustDescClass pointer (ui_ship_cust.cpp's form), the +0x3A4 accessor and View read directly at the calls: the client's registers
// @0x622180
ShipCustomizeInterface::ShipCustomizeInterface(UIViewClass *view, LayerClass *layer, int unknown, bool unknown2) :
	InterfaceClass(view, (int)layer->Peek_Scene()),
	CharacterView(NULL),
	LoginTask(NULL),
	Unknown210(false),
	QuitBoxUp(false),
	Unknown212(false),
	Unknown213(false),
	Unknown214(false),
	Unknown215(false),
	Unknown218(0),
	MetalChromeModel(NULL), MetalBronzeModel(NULL), MetalCopperModel(NULL), ShipPreview(NULL),
	Layer(layer),
	Page(0),
	FontsLoaded(false),
	Unknown24C(NULL),
	NameGadget(NULL),
	SelectedPart(0),
	SelectedSetting(0),
	Unknown260(0),
	Unknown264(0),
	DecalLibrary(NULL)
{



	CharacterView = (CharacterViewClass *)Get_View()->Unknown_28();
	LoginTask = (LoginTaskClass *)CharacterView->Unknown14->Unknown_08();
	InterfaceSortScopeClass sort(this);
	Desc = CharacterView->ShipDesc; ShipCustDescClass *d = &Desc;
	if (unknown == 0) {
		if (!unknown2) {
			Desc.Set_Race(CharacterView->Unknown088.Race);
			Desc.Reset_Parts();
			Desc.Set_Profession(CharacterView->Unknown088.Profession);
		}
		CharacterView->Stop_Speech();
		if (!TutorialManagerClass::Get_Instance()->Is_Completed("ShipCreationGeometry")) {
			CharacterView->Queue_Speech(std::string("1492_00_300se.mp3"));
			CharacterView->Queue_Speech(std::string("1492_00_301se.mp3"));
			CharacterView->Queue_Speech(std::string("1492_00_302se.mp3")); CharacterView->Queue_Speech(std::string("1492_00_303se.mp3"));
			TutorialManagerClass::Get_Instance()->Set_Completed("ShipCreationGeometry"); Gadgets.max_size(); Gadgets.max_size(); Gadgets.max_size(); Gadgets.max_size();
		}
	}
	CharacterView->EnvironmentMapManager->Unknown_760770(100005, true);
	Unknown264 = (d->Selected_Decal == 0x7FFFFFF) ? 0 : d->Selected_Decal + 1;
	ShipPreview = new ShipPIPClass(0);
	ShipPreview->Unknown_80C220((ViewClass *)CharacterView);
	ShipPreview->Unknown_74(0);
	ShipPreview->Unknown_65FFC0(1, NULL);


	ShipPreview->Unknown_80C540(Vector2(640.0f, 480.0f), Vector3(0.0f, 0.0f, 0.0f), 0x1C);
	Unknown64.Unknown_6870E0(ShipPreview, 0x34, View, 1, 0);
	CharacterView->Unknown_67A8D0(true);
	DecalLibrary = new SClientUnknown1334Class; Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size();	// dead reads (D272): they spend VC6's inline budget so the decal library's inlined constructor calls SwatchArray's vector constructor 0x61FB60 out of line and, with the four after the tutorial block, the Desc copy calls ShipCustPartClass::operator= 0x619320 out of line, as the client's
	DecalLibrary->Load("decal_textures.ini", "decal_swatches.ini", "secret_decal_textures.ini");
	((ControlKeyListClass *)&Unknown4C)->Add(KernelEventClass(0x1B), (void *)0x1C);
	Unknown_621790(Get_Environment_Maps(CharacterView), Unknown264, DecalLibrary);
	if (ShipPreview->Unknown054.Peek() == NULL) {
		ShipPreview->Unknown_7C(HullModel);
	} else {
		ShipPreview->Unknown_84(HullModel);
	}
	Set_Page(Page);
	Unknown_6211D0(Get_Environment_Maps(CharacterView));
	Unknown_621390(Unknown264, DecalLibrary);
	Update_Name_Color();
	TheDX8MeshRenderer.Invalidate();
	void (ShipCustomizeInterface::*function)(FlashingGadgetEvent *, GadgetClass *) = &ShipCustomizeInterface::Unknown_628900;
	SignalMap *notifier = &GadgetClass::Get_Signal_Map();
	notifier->Add(0, new ShipCustCallbackClass(this, function));
}



// @0x622B90
ShipCustomizeInterface::~ShipCustomizeInterface()
{
	Deactivate();
	InterfaceClass::Deactivate();
	ShipPreview->Unknown_80();
	ShipPreview->Unknown_80C180();
	Unknown64.Remove_Gadget(ShipPreview);
	if (NameGadget) {
		Unknown64.Remove_Gadget(NameGadget);
	}
	NameGadget = NULL;
	Unknown_624D00();



	if (FontsLoaded) {
		TheFontManager->Remove(CharacterView->Peek_Model());
		Unknown_BE67BC->Unload(Page_Files[Page][1]);
		FontsLoaded = false;
	}
	ColorSliderTexture = NULL;
	if (Unknown24C) {
		delete Unknown24C;
	}
	Unknown24C = NULL;
	Unknown21C = NULL;
	if (DecalLibrary) {
		delete DecalLibrary;
	}
	DecalLibrary = NULL;
	CharacterView->Unknown_67A9B0(0);
	GadgetClass::Get_Signal_Map().disconnect((GadgetClass *)NULL, this, &ShipCustomizeInterface::Unknown_628900, FlashingGadgetEvent(NULL));



}



// @0x622FC0
void ShipCustomizeInterface::Unknown_60()
{
	if (NameGadget) {
		bool changed = NameGadget->Dirty;
		NameGadget->Dirty = false;
		if (changed) {
			_snprintf(Desc.Ship_Name, 0x1A, "%s", NameGadget->Get_Text());
			Update_Name_Color();
			NameGadget->Dirty = true;
		}
		NameGadget->Update();
	}
	Unknown_624270();
	ShipPreview->Unknown_78();
	Unknown_628420();
	Update_Color_Pull();
}



// @0x623080
bool ShipCustomizeInterface::Process_Input(int key)
{
	if (QuitBoxUp) { return(false); }
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			Unknown_6257A0(key);
			Unknown218 = 5;
			Unknown213 = true;
			CharacterView->Stop_Speech();
			return(false);
		case 2:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			Unknown_6257A0(key);
			Unknown218 = 5;
			Unknown213 = true;
			CharacterView->Stop_Speech();
			return(false);
		case 3:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			Unknown_6257A0(key);
			Unknown218 = 5;
			Unknown213 = true;
			CharacterView->Stop_Speech();
			return(false);
		case 4:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			Unknown_6257A0(key);
			Unknown218 = 5;
			Unknown213 = true;
			CharacterView->Stop_Speech();
			return(false);
		case 5:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			Unknown218 = 5;
			Unknown215 = true;
			if (NameGadget) { NameGadget->Unknown_74(false); }
			CharacterView->Stop_Speech();
			return(true);
		case 6:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			Unknown218 = 0;
			Unknown215 = true;
			if (NameGadget) { NameGadget->Unknown_74(false); }
			CharacterView->Stop_Speech();
			return(true);
		case 0x1C:
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			QuitBoxUp = false;
			CharacterView->Unknown_67B270();
			CharacterView->Stop_Speech();
			return(true);
		case 8:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			if (++Desc.Hull_Style >= 3) { Desc.Hull_Style = 0; }
			Unknown_6277A0();
			Unknown_621790(CharacterView->EnvironmentMapManager, Unknown264, DecalLibrary);
			if (ShipPreview->Unknown054.Peek() == NULL) { ShipPreview->Unknown_7C(HullModel); } else { ShipPreview->Unknown_84(HullModel); }
			return(false);
		case 7:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			if (--Desc.Hull_Style < 0) { Desc.Hull_Style = 2; }
			Unknown_6277A0();
			Unknown_621790(CharacterView->EnvironmentMapManager, Unknown264, DecalLibrary);
			if (ShipPreview->Unknown054.Peek() == NULL) { ShipPreview->Unknown_7C(HullModel); } else { ShipPreview->Unknown_84(HullModel); }
			return(false);
		case 10:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			if (++Desc.Wing_Style >= 3) { Desc.Wing_Style = 0; }
			Unknown_6277A0();
			Unknown_621790(CharacterView->EnvironmentMapManager, Unknown264, DecalLibrary);
			if (ShipPreview->Unknown054.Peek() == NULL) { ShipPreview->Unknown_7C(HullModel); } else { ShipPreview->Unknown_84(HullModel); }
			return(false);
		case 9:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			if (--Desc.Wing_Style < 0) { Desc.Wing_Style = 2; }
			Unknown_6277A0();
			Unknown_621790(CharacterView->EnvironmentMapManager, Unknown264, DecalLibrary);
			if (ShipPreview->Unknown054.Peek() == NULL) { ShipPreview->Unknown_7C(HullModel); } else { ShipPreview->Unknown_84(HullModel); }
			return(false);
		case 0x11:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			*Unknown_6271A0() = false;
			Unknown_6257A0(key);
			Unknown_6211D0(CharacterView->EnvironmentMapManager);
			Unknown_621390(Unknown264, DecalLibrary);
			Unknown_6277A0();
			return(false);
		case 0x10:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			*Unknown_6271A0() = true;
			Unknown_6257A0(key); Gadgets.size(); 
			Unknown_6211D0(CharacterView->EnvironmentMapManager);
			Unknown_621390(Unknown264, DecalLibrary);
			Unknown_6277A0();
			return(false);
		case 0x12: case 0x13: case 0x14:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			*Unknown_6271D0() = (ShipCustomizationMetal)(key - 0x12);
			Unknown_6211D0(CharacterView->EnvironmentMapManager);
			Unknown_6277A0();
			return(false);
		case 0x17:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			SelectedPart = 0;
			Unknown_6257A0(key);
			Unknown_625260();
			Unknown_6277A0();
			return(false);
		case 0x18:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			SelectedPart = 2;
			Unknown_6257A0(key);
			Unknown_625260();
			Unknown_6277A0();
			return(false);
		case 0x19:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			SelectedPart = 1;
			Unknown_6257A0(key);
			Unknown_625260();
			Unknown_6277A0();
			return(false);
		case 0x1A:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			SelectedPart = 3;
			Unknown_6257A0(key);
			Unknown_625260();
			Unknown_6277A0();
			return(false);
		case 0x15:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			SelectedSetting = 0;
			Unknown_6257A0(key);
			Unknown_625260();
			Unknown_6277A0();
			return(false);
		case 0x16:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			SelectedSetting = 1;
			Unknown_6257A0(key);
			Unknown_625260();
			Unknown_6277A0();
			return(false);
		case 0x0B:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			Randomize();
			return(false);
		case 0x1D: case 0x1E: case 0x1F: case 0x20: case 0x21: case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			Unknown264 = Unknown260 - 0x1D + key;
			Update_Decal_Textures();
			Unknown_621390(Unknown264, DecalLibrary); return(false);
		case 0x29:
			if (Unknown260 != 0) { Unknown260--; }
			Update_Decal_Textures();
			Unknown_6277A0(); return(false);
		case 0x2A:
			if ((unsigned int)Unknown260 < DecalLibrary->TextureArray.size() - 9) { Unknown260++; }
			Update_Decal_Textures();
			Unknown_6277A0(); return(false);
		case 0x33:
			if (Page != 1) { return(false); }
			*Unknown_6271D0() = METAL_NONE;
			Unknown_6277A0(); return(false);
		case 0x1B:
		{
			SoundLibrary::Play_2D_Sound("Login_Mouse_Click", 2);
			FontSys *style = TheFontManager->Get_Style("NAME_fa_ship04", CharacterView->Peek_Model());
			if (style != NULL && style->Unknown300) { style->Set_Hidden(1); }
			char *text = NameGadget->Get_Text();
			if (text != NULL && strlen(text) != 0) { NameGadget->Set_Text(text, 0); } else { NameGadget->Set_Text(NULL, 0); }
			NameGadget->Unknown_74(true);
			delete text; return(false);
		}
		case 0x31:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			ShipPreview->Unknown_88(); return(false);
		case 0x32:
			SoundLibrary::Play_2D_Sound("ButtonClick02.wav", 2);
			ShipPreview->Unknown_8C(); return(false);
	}
	return(false); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size();	// dead reads (D130; not the client's): 18 here and one after case 0x10's 0x6257A0 spend VC6's inline budget so the inlined 0x6257A0 copies keep the client's mix (the second Gadgets[] inline only at 0x17 / 0x18)
}






























































































































































































































































































static const float Unknown_AF794C = 1.0f;	// NAME 1 [Unknown_AF794C]: neutral (D10); three .rdata 1.0f 0xAF794C / 0xAF7950 / 0xAF7954 read only by 0x624270 (fld, fchs for the negatives): named statics, one per axis, as ui_ship_cust.cpp's 0x61A4D0
static const float Unknown_AF7950 = 1.0f;	// NAME 1 [Unknown_AF7950]: neutral (D10)
static const float Unknown_AF7954 = 1.0f;	// NAME 1 [Unknown_AF7954]: neutral (D10)
static void Set_Float(float &dst, float value) { dst = value; }	// NAME 1 [Set_Float]: neutral (D10)
static bool Is_Pressed(GadgetClass *gadget) { return Unknown_BE5F24 == gadget || Unknown_BE5F28 == gadget; }	// NAME 3 agree qwen+sonnet: neutral (D10)
static void Copy_Desc(ShipCustDescClass &dst, const ShipCustDescClass &src) { dst = src; } static void Set_Decal(ShipCustDescClass &d, int index) { d.Selected_Decal = (index == 0) ? 0x7FFFFFF : index - 1; }	// NAME 1 [Copy_Desc, Set_Decal]: neutral (D10); Set_Decal is a layer of its own (0x624270 stores Selected_Decal before it loads CharacterView)

// @0x624270
void ShipCustomizeInterface::Unknown_624270()
{
	GadgetClass *gadget;
	gadget = Gadgets[0x0F].Gadget;
	if (Is_Pressed(gadget)) {
		Set_Float(ShipPreview->TurnSpeedX, Unknown_AF794C);
	} else {
		gadget = Gadgets[0x0E].Gadget;
		if (Is_Pressed(gadget)) {
			Set_Float(ShipPreview->TurnSpeedX, -Unknown_AF794C);
		} else {
			gadget = Gadgets[0x0C].Gadget;
			if (Is_Pressed(gadget)) {
				Set_Float(ShipPreview->TurnSpeedY, Unknown_AF794C);
			} else {
				gadget = Gadgets[0x0D].Gadget;
				if (Is_Pressed(gadget)) {
					Set_Float(ShipPreview->TurnSpeedY, -Unknown_AF794C);
				} else {
					ShipPreview->TurnSpeedX = 0.0f;
					ShipPreview->TurnSpeedY = 0.0f;
				}
			}
		}
	}
	gadget = Gadgets[0x2C].Gadget;
	if (Is_Pressed(gadget)) {
		Set_Float(ShipPreview->PanSpeedX, -Unknown_AF7950);
	} else {
		gadget = Gadgets[0x2B].Gadget;
		if (Is_Pressed(gadget)) {
			Set_Float(ShipPreview->PanSpeedX, Unknown_AF7950);
		} else {
			gadget = Gadgets[0x2D].Gadget;
			if (Is_Pressed(gadget)) {
				Set_Float(ShipPreview->PanSpeedY, -Unknown_AF7950);
			} else {
				gadget = Gadgets[0x2E].Gadget;
				if (Is_Pressed(gadget)) {
					Set_Float(ShipPreview->PanSpeedY, Unknown_AF7950);
				} else {
					ShipPreview->PanSpeedX = 0.0f;
					ShipPreview->PanSpeedY = 0.0f;
				}
			}
		}
	}
	gadget = Gadgets[0x2F].Gadget;
	if (Is_Pressed(gadget)) {
		Set_Float(ShipPreview->ZoomSpeed, -Unknown_AF7954);
	} else {
		gadget = Gadgets[0x30].Gadget;
		if (Is_Pressed(gadget)) {
			Set_Float(ShipPreview->ZoomSpeed, Unknown_AF7954);
		} else {
			ShipPreview->ZoomSpeed = 0.0f;
		}
	}
	if (Unknown213) {
		Unknown213 = false;
		switch (Unknown_625930(0)) {
			case 1:
				Set_Page(0);
				return;
			case 2:
				Set_Page(2);
				return;
			case 3:
				Set_Page(3);
				return;
			case 4:
				Set_Page(1);
				return;
			default:
				G_ASSERT(0);/*@L1223*/
				break;
		}
	}
	if (Unknown215) {
		if (Unknown218 == 5) {
			Set_Decal(Desc, Unknown264);
			Copy_Desc(CharacterView->ShipDesc, Desc);
			LoginTask->Go_Next_Step();
		} else {
			LoginTask->Go_Back_Step();
		}
	}
	if (CharacterView->Unknown_67B2B0()) {
		Unknown_6249D0(true);
		Unknown_6277A0();
	}
	if (CharacterView->Unknown34->Active && !QuitBoxUp) {
		QuitBoxUp = true;
		Unknown_6249D0(false);
		return;
	}
	if (!CharacterView->Unknown34->Active && QuitBoxUp) {
		QuitBoxUp = false;
		Unknown_6249D0(true);
		Unknown_6277A0();
	}


	Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size(); }	// dead reads (D130; not the client's): with the while loop and the file-static inlines they spend VC6's inline budget as the client does: map::insert out of line at the first four lookups, the step's _Inc 0x6296C0 out of line with the group-0 lookup through the inlined 0x625930 (its extra inline layer puts _Tree::begin 0x628F00 out of line too); 13-15 reads, 10-12 leave three lookups deep


// @0x6249D0
void ShipCustomizeInterface::Unknown_6249D0(bool on)
{
	std::map<int, ShipCustGadgetStruct>::iterator it = Gadgets.begin();
	while (it != Gadgets.end()) {
		it->second.Gadget->Enable(on);
		if (it->second.Style != NULL) {
			FontSys *font = TheFontManager->Get_Style(it->second.Style, CharacterView->Peek_Model()); font->Set_Alpha(on ? 1.0f : 0.33f);
		}
		it++;
	}
	if (Unknown24C != NULL) {
		Unknown24C->Gadget->Enable(on);
	}
	if (ShipPreview != NULL) {
		ShipPreview->Enable(on);
	}
}


// @0x624AE0
void ShipCustomizeInterface::Unknown_624AE0(const char *style, bool on)
{
	RenderObjClass *model = CharacterView->ViewRObjs[0]; FontSys *font = TheFontManager->Get_Style(style, model);
	if (font != NULL) { int hidden = !on; bool now = !font->Unknown300; if (now != hidden) {
		font->Set_Hidden(hidden); }
	}
}



// @0x624B50
void ShipCustomizeInterface::Unknown_624B50(int id, const char *name, const char *style, short key, short group)
{
	RenderObjClass *sub = CharacterView->ViewRObjs[0]->Get_Sub_Object_By_Name(name);
	Unknown_496AE0(sub, 0);
	GadgetClass *button = new ButtonGadgetClass(sub, *Layer, 5, 3);
	ShipCustGadgetStruct entry;
	entry.Gadget = button;
	entry.Name = name;
	entry.Style = style;
	entry.Id = id;
	entry.Key = key;
	entry.Group = group;
	entry.Selected = false;
	Gadgets.insert(std::map<int, ShipCustGadgetStruct>::value_type(id, entry));
	Unknown64.Unknown_6870E0(button, id, View, 1, 0);
	if (key != 0) {
		((ControlKeyListClass *)&Unknown4C)->Add(KernelEventClass(key), (void *)id);
	}
	sub->Release_Ref();
}



// @0x624D00
void ShipCustomizeInterface::Unknown_624D00()
{
	while (Gadgets.begin() != Gadgets.end()) {
		Unknown64.Remove_Gadget(Gadgets.begin()->second.Gadget);
		Gadgets.erase(Gadgets.begin());
	}
}



// @0x624D70
void ShipCustomizeInterface::Unknown_624D70()
{
	Unknown_621790(CharacterView->EnvironmentMapManager, Unknown264, DecalLibrary);
	if (ShipPreview->Unknown054.Peek() == NULL) {
		ShipPreview->Unknown_7C(HullModel);
		return;
	}
	ShipPreview->Unknown_84(HullModel);
}



// @0x624DF0
void ShipCustomizeInterface::Unknown_624DF0()
{
	Unknown_6211D0(CharacterView->EnvironmentMapManager);
}



// @0x624E20
void ShipCustomizeInterface::Unknown_624E20()
{
	Unknown_621390(Unknown264, DecalLibrary);
}


// The bone offset through Matrix3D's translation setters (the tm[1][3] store after Control_Bone's pushes) and u / v as one Vector2 built by its constructor (Page compared after the v store): exact (N2)
// @0x624E50
void ShipCustomizeInterface::Update_Color_Pull()
{
	if (Page != 1 && Page != 3) {
		return;
	}
	if (Unknown24C->Gadget->Unknown64) {
		Unknown24C->Unknown08 = true;
	}
	if ((Unknown24C->Gadget->Unknown64 || Unknown24C->Gadget->Unknown65) && Unknown24C->Unknown08) {


		AABoxClass box;
		Unknown24C->Gadget->Get_Bounding_Box(box);
		float x;
		float y;
		Unknown_42ECF0(&x, &y);
		float px = x * 640.0f - 320.0f;
		y = 240.0f - y * 480.0f;
		px = WWMath::Min(px, box.Center.X + box.Extent.X);
		px = WWMath::Max(px, box.Center.X - box.Extent.X);
		x = px;
		y = WWMath::Min(y, box.Center.Y + box.Extent.Y);
		y = WWMath::Max(y, box.Center.Y - box.Extent.Y);







		RenderObjClass *model = CharacterView->ViewRObjs[0];
		int bone = model->Get_Sub_Object_Bone_Index(Unknown24C->Pull);
		model->Capture_Bone(bone);
		Matrix3D tm = Unknown24C->Pull->Get_Transform();
		tm.Set_X_Translation(x - box.Center.X);
		tm.Set_Y_Translation(y - box.Center.Y);
		model->Control_Bone(bone, tm, false);
		Vector2 uv((x - (box.Center.X - box.Extent.X)) / (box.Extent.X + box.Extent.X),	// NAME 3 agree qwen+sonnet
			(y - (box.Center.Y - box.Extent.Y)) / (box.Extent.Y + box.Extent.Y));
		Vector3 *color = (Page == 1) ? &Desc.Parts[SelectedPart].Settings[SelectedSetting].Color : &Desc.Ship_Name_Color;	// NAME 3 agree qwen+sonnet
		RenderObjGadgetClass *gadget = (RenderObjGadgetClass *)Unknown24C->Gadget->As_RObjGadget(); Unknown_496C00(gadget->RObj, uv.X, 1.0f - uv.Y, color);
		Unknown_6251F0(uv);
		if (Page == 1) {
			Unknown_6211D0(CharacterView->EnvironmentMapManager);
		} else {
			Update_Name_Color();
		}
	} else { Unknown24C->Unknown08 = false; }
	Unknown24C->Gadget->Unknown_671630();
}


	// every client caller calls 0x6251F0 out of line
// @0x6251F0
void ShipCustomizeInterface::Unknown_6251F0(Vector2 uv)
{
	float *position = Unknown_627110();
	position[0] = uv.X;
	position[1] = uv.Y;
}



// @0x625260
void ShipCustomizeInterface::Unknown_625260()
{
	AABoxClass box;
	Unknown24C->Gadget->Get_Bounding_Box(box);
	float y = box.Center.Y - box.Extent.Y; float x = box.Center.X - box.Extent.X;
	float width = box.Extent.X * 2.0f; float height = box.Extent.Y * 2.0f;
	RenderObjClass *model = CharacterView->ViewRObjs[0];
	int bone = model->Get_Sub_Object_Bone_Index(Unknown24C->Pull);
	model->Capture_Bone(bone);
	Matrix3D tm = Unknown24C->Pull->Get_Transform();
	tm[0][3] = width * Unknown_627110()[0] + x - box.Center.X; tm[1][3] = height * Unknown_627110()[1] + y - box.Center.Y;
	model->Control_Bone(bone, tm, false);
}

































































































































































// @0x625440
void ShipCustomizeInterface::Unknown_625440()
{
	Unknown24C = new UIAvatrPullClass;
	RenderObjClass *palette = CharacterView->ViewRObjs[0]->Get_Sub_Object_By_Name("COLOR_PALETTE");
	Unknown_496AE0(palette, 0);
	if (Page == 1) {
		ColorSliderTexture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("fa_ship_color.tga", MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
	} else {
		ColorSliderTexture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("fa_name_color.tga", MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
	}
	G_ASSERT(ColorSliderTexture);/*@L1600*/
	Unknown_495FD0(palette, ColorSliderTexture.Peek(), 0);
	Unknown24C->Gadget = new Unknown_671300Class(palette, 0, *Layer, 0, 0, 0);
	Unknown24C->Gadget->Unknown2C_0A = 1;
	Unknown24C->Unknown_5859A0();
	palette->Release_Ref();
	Unknown24C->Pull = CharacterView->ViewRObjs[0]->Get_Sub_Object_By_Name("PULL_COLOR");
	Unknown_496AE0(Unknown24C->Pull, 1);
	Unknown64.Unknown_6870E0(Unknown24C->Gadget, 0x33, View, 1, 1);
	Unknown_625260();
}



// @0x625760
void ShipCustomizeInterface::Unknown_625760(bool on)
{
	Unknown24C->Pull->Set_Hidden(!on);
}



// @0x6257A0
void ShipCustomizeInterface::Unknown_6257A0(int id)
{

	Unknown_6259C0(Gadgets[id].Group);




	Gadgets[id].Gadget->IsSelected = 1;
	Gadgets[id].Gadget->Start_Flashing(false, NULL);
	Gadgets[id].Selected = true;
}



// @0x625930
int ShipCustomizeInterface::Unknown_625930(short group)
{
	std::map<int, ShipCustGadgetStruct>::iterator it = Gadgets.begin();
	while (it != Gadgets.end()) {
		if (it->second.Group == group && it->second.Selected) {
			return(it->second.Id);
		}
		it++;
	}
	return(0);
}


// @0x6259C0
void ShipCustomizeInterface::Unknown_6259C0(short group)
{
	bool found = false;	// set, never read (D130): its weight keeps 0x6257A0, which inlines this loop, calling _Inc out of line as the client does
	std::map<int, ShipCustGadgetStruct>::iterator it = Gadgets.begin();
	while (it != Gadgets.end()) {
		if (it->second.Group == group) {
			it->second.Gadget->IsSelected = 0;
			it->second.Gadget->Stop_Flashing();
			it->second.Selected = false;
			found = true;
		}
		it++;
	}
}


// @0x625A60
void ShipCustomizeInterface::Set_Page(int page)
{
	InterfaceSortScopeClass sort(this);
	Deactivate();
	InterfaceClass::Deactivate();
	Unknown_624D00();
	if (FontsLoaded) {
		TheFontManager->Remove(CharacterView->Peek_Model());
		Unknown_BE67BC->Unload(Page_Files[Page][1]);
		FontsLoaded = false;
	}
	switch (Page) {
		case 1:
			(&MetalChromeModel)[0] = NULL; (&MetalChromeModel)[1] = NULL; (&MetalChromeModel)[2] = NULL;	// (&Unknown220)[k] here and on page 3: a register lever (the array form's element expressions keep a later _Eos's ecx), not known to be the client's source
			Unknown64.Remove_Gadget(Unknown24C->Gadget);
			if (Unknown24C) { delete Unknown24C; }
			Unknown24C = NULL;
			break;
		case 2:
			Unknown21C = NULL;
			break;
		case 3:
			Unknown64.Remove_Gadget(NameGadget);
			NameGadget = NULL;
			Unknown64.Remove_Gadget(Unknown24C->Gadget);
			if (Unknown24C) { delete Unknown24C; }
			Unknown24C = NULL;
			break;
	}


	CharacterView->Unknown_67A9B0(0);
	CharacterView->Unknown_67AB20(0, Page_Files[page][0]);
	RenderObjClass *model = CharacterView->Peek_Model();
	Unknown_BE67BC->Load(Page_Files[page][1]);
	TheFontManager->Add(model);
	Page = page;
	FontsLoaded = true;
	Unknown_624B50(1, "HULL_TAB", "hull_tab_fa_ship", 0, 0);
	Unknown_624B50(2, "INSIGNIA_TAB", "insignia_tab_fa_ship", 0, 0);
	Unknown_624B50(3, "NAME_TAB", "name_tab_fa_ship", 0, 0);
	Unknown_624B50(4, "PAINT_TAB", "paint_tab_fa_ship", 0, 0);

	switch (Page) {
		case 0:
			Unknown_624B50(5, "CONFIRM", "confirm_fa_ship01", 0x0D, 0);
			Unknown_624B50(6, "EXIT", "exit_fa_ship01", 0, 0);
			Unknown_624B50(7, "HULL_LEFT", NULL, 0, 0);
			Unknown_624B50(8, "HULL_RIGHT", NULL, 0, 0);
			Unknown_624B50(9, "WING_LEFT", NULL, 0, 0);
			Unknown_624B50(10, "WING_RIGHT", NULL, 0, 0);
			Unknown_624B50(0x0B, "RANDOM", "RANDOM_fa_ship01", 0, 0);
			Unknown_624B50(0x0C, "TURN_UP", NULL, 0, 0);
			Unknown_624B50(0x0D, "TURN_DOWN", NULL, 0, 0);
			Unknown_624B50(0x0E, "TURN_LEFT", NULL, 0, 0);
			Unknown_624B50(0x0F, "TURN_RIGHT", NULL, 0, 0);
			Unknown_624B50(0x2B, "PAN_LEFT", NULL, 0, 0);
			Unknown_624B50(0x2C, "PAN_RIGHT", NULL, 0, 0);
			Unknown_624B50(0x2D, "PAN_UP", NULL, 0, 0);
			Unknown_624B50(0x2E, "PAN_DOWN", NULL, 0, 0);
			Unknown_624B50(0x2F, "ZOOM_IN", NULL, 0, 0);
			Unknown_624B50(0x30, "ZOOM_OUT", NULL, 0, 0);
			Unknown_624B50(0x31, "PAN", NULL, 0, 0);
			Unknown_624B50(0x32, "TURN", NULL, 0, 0);
			Unknown_6257A0(1);

			Unknown_6277A0();
			break;

		case 1:
			Unknown_624B50(5, "CONFIRM", "confirm_fa_ship02", 0x0D, 0);
			Unknown_624B50(6, "EXIT", "exit_fa_ship02", 0, 0);
			Unknown_624B50(0x11, "GLOSSY", "glossy_fa_ship02", 0, 4);
			Unknown_624B50(0x10, "FLAT", "flat_fa_ship02", 0, 4);
			Unknown_624B50(0x0B, "RANDOM", "RANDOM_fa_ship02", 0, 0);
			Unknown_624B50(0x12, "METAL00", NULL, 0, 0);
			Unknown_624B50(0x13, "METAL01", NULL, 0, 0);
			Unknown_624B50(0x14, "METAL02", NULL, 0, 0);
			(&MetalChromeModel)[0] = ((RenderObjGadgetClass *)Gadgets[0x12].Gadget)->Peek_Render_Obj();
			(&MetalChromeModel)[1] = ((RenderObjGadgetClass *)Gadgets[0x13].Gadget)->Peek_Render_Obj();
			(&MetalChromeModel)[2] = ((RenderObjGadgetClass *)Gadgets[0x14].Gadget)->Peek_Render_Obj();
			Unknown_624B50(0x15, "PRIMARY", "primary_fa_ship02", 0, 3);
			Unknown_624B50(0x16, "SECONDARY", "secondary_fa_ship02", 0, 3);
			Unknown_624B50(0x17, "HULL", "hull_fa_ship02", 0, 1);
			Unknown_624B50(0x18, "WING", "wing_fa_ship02", 0, 1);
			Unknown_624B50(0x19, "PROFESSION", "profession_fa_ship02", 0, 1);
			Unknown_624B50(0x1A, "ENGINE", "engine_fa_ship02", 0, 1);
			Unknown_624B50(0x0C, "TURN_UP", NULL, 0, 0);
			Unknown_624B50(0x0D, "TURN_DOWN", NULL, 0, 0);
			Unknown_624B50(0x0E, "TURN_LEFT", NULL, 0, 0);
			Unknown_624B50(0x0F, "TURN_RIGHT", NULL, 0, 0);
			Unknown_624B50(0x2B, "PAN_LEFT", NULL, 0, 0);
			Unknown_624B50(0x2C, "PAN_RIGHT", NULL, 0, 0);
			Unknown_624B50(0x2D, "PAN_UP", NULL, 0, 0);
			Unknown_624B50(0x2E, "PAN_DOWN", NULL, 0, 0);
			Unknown_624B50(0x2F, "ZOOM_IN", NULL, 0, 0);
			Unknown_624B50(0x30, "ZOOM_OUT", NULL, 0, 0);
			Unknown_624B50(0x31, "PAN", NULL, 0, 0);
			Unknown_624B50(0x32, "TURN", NULL, 0, 0);
			Unknown_6257A0(4);
			Unknown_625440();
			Unknown_625260();
			Unknown_6277A0();
			CharacterView->Stop_Speech();
			if (TutorialManagerClass::Get_Instance()->Is_Completed("ShipCreationColor")) {
				break;
			}
			CharacterView->Queue_Speech(std::string("1492_00_306se.mp3"));
			CharacterView->Queue_Speech(std::string("1492_00_307se.mp3"));
			CharacterView->Queue_Speech(std::string("1492_00_308se.mp3"));
			TutorialManagerClass::Get_Instance()->Set_Completed("ShipCreationColor");
			break;

		case 2:
			Unknown_624B50(5, "CONFIRM", "confirm_fa_ship03", 0x0D, 0);
			Unknown_624B50(6, "EXIT", "exit_fa_ship03", 0, 0);
			Unknown_624B50(0x0B, "RANDOM", "RANDOM_fa_ship03", 0, 0);
			Unknown_624B50(0x0C, "TURN_UP", NULL, 0, 0);
			Unknown_624B50(0x0D, "TURN_DOWN", NULL, 0, 0);
			Unknown_624B50(0x0E, "TURN_LEFT", NULL, 0, 0);
			Unknown_624B50(0x0F, "TURN_RIGHT", NULL, 0, 0);
			Unknown_624B50(0x29, "LEFT", NULL, 0, 0);
			Unknown_624B50(0x2A, "RIGHT", NULL, 0, 0);
			Unknown_624B50(0x2B, "PAN_LEFT", NULL, 0, 0);
			Unknown_624B50(0x2C, "PAN_RIGHT", NULL, 0, 0);
			Unknown_624B50(0x2D, "PAN_UP", NULL, 0, 0);
			Unknown_624B50(0x2E, "PAN_DOWN", NULL, 0, 0);
			Unknown_624B50(0x2F, "ZOOM_IN", NULL, 0, 0);
			Unknown_624B50(0x30, "ZOOM_OUT", NULL, 0, 0);
			Unknown_624B50(0x31, "PAN", NULL, 0, 0);
			Unknown_624B50(0x32, "TURN", NULL, 0, 0);
			Unknown_6257A0(2); Gadgets.size(); Gadgets.size(); Gadgets.size(); Gadgets.size();	// dead reads (D272): with case 3's three and the one at the end
			Unknown_627FA0();
			{
				int last = DecalLibrary->TextureArray.size() - 9;
				int first = Unknown264;
				if (first < 0) {
					first = 0;
				} else if (first > last) {
					first = last;
				}
				Unknown260 = first;
			}
			Update_Decal_Textures();
			Unknown_6277A0();
			CharacterView->Stop_Speech();
			if (TutorialManagerClass::TheTutorialManager->Is_Completed("ShipCreationDecal")) {
				break;
			}
			CharacterView->Queue_Speech(std::string("1492_00_311se.mp3"));
			TutorialManagerClass::TheTutorialManager->Set_Completed("ShipCreationDecal");
			break;

		case 3:
			Unknown_624B50(5, "CONFIRM", "confirm_fa_ship04", 0x0D, 0);
			Unknown_624B50(6, "EXIT", "exit_fa_ship04", 0, 0);
			Unknown_624B50(0x0B, "RANDOM", "RANDOM_fa_ship04", 0, 0);
			Unknown_624B50(0x1B, "NAME", "NAME_fa_ship04", 0, 0);
			Unknown_624B50(0x0C, "TURN_UP", NULL, 0, 0);
			Unknown_624B50(0x0D, "TURN_DOWN", NULL, 0, 0);
			Unknown_624B50(0x0E, "TURN_LEFT", NULL, 0, 0);
			Unknown_624B50(0x0F, "TURN_RIGHT", NULL, 0, 0);
			Unknown_624B50(0x2B, "PAN_LEFT", NULL, 0, 0);
			Unknown_624B50(0x2C, "PAN_RIGHT", NULL, 0, 0);
			Unknown_624B50(0x2D, "PAN_UP", NULL, 0, 0);
			Unknown_624B50(0x2E, "PAN_DOWN", NULL, 0, 0);
			Unknown_624B50(0x2F, "ZOOM_IN", NULL, 0, 0);
			Unknown_624B50(0x30, "ZOOM_OUT", NULL, 0, 0);
			Unknown_624B50(0x31, "PAN", NULL, 0, 0);
			Unknown_624B50(0x32, "TURN", NULL, 0, 0);
			Unknown_6257A0(3); Gadgets.size(); Gadgets.size(); Gadgets.size();	// dead reads (D272): with case 2's four and the one at the end, the client's mix (case 0's 0x6259C0 out of line, case 3's _Grow inline)
			NameGadget = new UnknownTextGadgetClass(this, 0x19, "NAME_fa_ship04", CharacterView->Peek_Model(), TEXT_GADGET_FLAGS | Unknown_B08CB8, 0);
			NameGadget->Unknown78 = 10.0f;
			NameGadget->Unknown_28(Layer);
			if (strlen(Desc.Ship_Name) != 0) {
				FontSys *style = TheFontManager->Get_Style("NAME_fa_ship04", CharacterView->Peek_Model());
				if (style != NULL && style->Unknown300) {
					style->Set_Hidden(1);
				}
				NameGadget->Set_Text(Desc.Ship_Name, 0);
			}
			Unknown64.Unknown_6870E0(NameGadget, 0x36, View, 1, 0);
			Unknown_625440();
			CharacterView->Stop_Speech();
			if (TutorialManagerClass::TheTutorialManager->Is_Completed("ShipCreationName")) {
				break;
			}
			CharacterView->Queue_Speech(std::string("1492_00_312se.mp3"));
			TutorialManagerClass::TheTutorialManager->Set_Completed("ShipCreationName");
			break;
	}



	InterfaceClass::Activate();
	Activate();
	TheDX8MeshRenderer.Invalidate(); Gadgets.size();	// dead read (D272): with case 2's four and case 3's three (0x624D00's loop-test begin() out of line as the client's)
}



// @0x627110
float *ShipCustomizeInterface::Unknown_627110()
{
	if (Page == 1) {
		return(&Desc.Parts[SelectedPart].Settings[SelectedSetting].Unknown10);
	}
	return(&Desc.Unknown3C.X);
}



// @0x627160
Vector3 *ShipCustomizeInterface::Unknown_627160()
{
	if (Page == 1) {
		return(&Desc.Parts[SelectedPart].Settings[SelectedSetting].Color);
	}
	return(&Desc.Ship_Name_Color);
}



// @0x6271A0
bool *ShipCustomizeInterface::Unknown_6271A0()
{
	return(&Desc.Parts[SelectedPart].Settings[SelectedSetting].Is_Matte);
}



// @0x6271D0
ShipCustomizationMetal *ShipCustomizeInterface::Unknown_6271D0()
{
	return(&Desc.Parts[SelectedPart].Settings[SelectedSetting].Metal);
}


// NOT EXACT: functional (D64)
// @0x627200
void ShipCustomizeInterface::Randomize()
{
	switch (Page) {
		case 0:
			Desc.Hull_Style = Unknown_BDBB84(0, 2);
			Desc.Wing_Style = Unknown_BDBB84(0, 2);
			Unknown_621790(CharacterView->EnvironmentMapManager, Unknown264, DecalLibrary);
			if (ShipPreview->Unknown054.Peek() == NULL) {
				ShipPreview->Unknown_7C(HullModel);
			} else {
				ShipPreview->Unknown_84(HullModel);
			}
			Unknown_6277A0();
			return;

		case 1:
		{
			int part = SelectedPart;
			int setting = SelectedSetting;
			for (int s = 0; s < 2; s++) {
				SelectedSetting = s;
				int metal_or_paint = Unknown_BDBB84(0, 1);
				int matte = Unknown_BDBB84(0, 1);
				int metal = Unknown_BDBB84(0, 2);
				Vector2 uv;	// NAME 3 agree qwen+sonnet

				Vector3 color;	// NAME 3 agree qwen+sonnet
				if (metal_or_paint == 0) {
					uv.X = (float)Unknown_BDBB84(0, 100) * 0.01f;
					uv.Y = (float)Unknown_BDBB84(0, 100) * 0.01f;
					RenderObjClass *robj = ((RenderObjGadgetClass *)Unknown24C->Gadget->As_RObjGadget())->RObj; Unknown_496C00(robj, uv.X, 1.0f - uv.Y, &color);
				}
				for (int p = 0; p < 4; p++) {
					SelectedPart = p;
					if (metal_or_paint != 0) {
						*Unknown_6271D0() = (ShipCustomizationMetal)metal;
					} else {
						Set_Current_Color(color);
						Unknown_6251F0(uv);
						*Unknown_6271D0() = METAL_NONE;
						*Unknown_6271A0() = (matte != 0);
					}
				}
			}
			SelectedPart = part;
			SelectedSetting = setting;
			Unknown_6211D0(CharacterView->EnvironmentMapManager);
			Unknown_625260();
			Unknown_6277A0();
			return;
		}

		case 2:
		{
			int count = DecalLibrary->TextureArray.size();
			Unknown264 = Unknown_BDBB84(1, count);
			count = DecalLibrary->TextureArray.size();
			if (Unknown264 < count - 10) {
				Unknown260 = Unknown264;
			} else {
				Unknown260 = count - 10;
			}
			Update_Decal_Textures();
			Unknown_621390(Unknown264, DecalLibrary);
			Unknown_6277A0();
			return;
		}

		case 3:
		{
			Vector2 *position = &Desc.Unknown3C;
			position->X = (float)Unknown_BDBB84(0, 100) * 0.01f; position->Y = (float)Unknown_BDBB84(0, 100) * 0.01f;
			Vector3 color;	// NAME 3 agree qwen+sonnet
			RenderObjClass *robj = ((RenderObjGadgetClass *)Unknown24C->Gadget->As_RObjGadget())->RObj; Unknown_496C00(robj, Desc.Unknown3C.X, 1.0f - Desc.Unknown3C.Y, &color);
			Set_Current_Color(color);
			Unknown_6251F0(Desc.Unknown3C);
			Unknown_625260();
			Update_Name_Color();
			Unknown_6277A0();
			return;
		}
	}
	Unknown_6277A0();
}


	// every client caller calls 0x627730 out of line
// @0x627730
void ShipCustomizeInterface::Set_Current_Color(Vector3 color)
{
	Vector3 *setting = Unknown_627160();
	setting->X = color.X;
	setting->Y = color.Y;
	setting->Z = color.Z;
}



// @0x6277A0
void ShipCustomizeInterface::Unknown_6277A0()
{
	int i;
	switch (Page) {
		case 2:
		{
			unsigned int count = DecalLibrary->TextureArray.size();
			bool right = (unsigned int)Unknown260 < count - 9;
			bool left = (unsigned int)Unknown260 > 0;
			if (Gadgets[0x2A].Gadget->Is_Enabled() != right) {
				Gadgets[0x2A].Gadget->Enable(right);
			}
			if (Gadgets[0x29].Gadget->Is_Enabled() != left) {
				Gadgets[0x29].Gadget->Enable(left);
			}
			Unknown_6257A0(2);
			return;
		}

		case 0:
			for (i = 0; i < 3; i++) {
				Unknown_624AE0(Hull_Style_Names[i], i == Desc.Hull_Style);
			}
			for (i = 0; i < 3; i++) {
				Unknown_624AE0(Wing_Style_Names[i], i == Desc.Wing_Style);
			}
			Unknown_6257A0(1);
			return;

		case 1:
			if (SelectedSetting == 0) {
				Unknown_6257A0(0x15);
			} else {
				Unknown_6257A0(0x16);
			}
			if (*Unknown_6271A0()) {
				Unknown_6257A0(0x10);
			} else {
				Unknown_6257A0(0x11);
			}
			switch (SelectedPart) {
				case 0:
					Unknown_6257A0(0x17);
					break;
				case 2:
					Unknown_6257A0(0x18);
					break;
				case 1:
					Unknown_6257A0(0x19);
					break;
				case 3:
					Unknown_6257A0(0x1A);
					break;
			}
			Unknown_625760(*Unknown_6271D0() == METAL_NONE);
			if (*Unknown_6271D0() != METAL_NONE) {
				Gadgets[0x11].Gadget->Enable(false);
				Gadgets[0x10].Gadget->Enable(false);
			} else {
				Gadgets[0x11].Gadget->Enable(true);
				Gadgets[0x10].Gadget->Enable(true);
			}
			Unknown_6257A0(4);
			return;

		case 3:
			Unknown_6257A0(3);
			return;
	}
}



// @0x627FA0
void ShipCustomizeInterface::Unknown_627FA0()
{
	char name[0x14];
	Unknown_624B50(0x1D, "D00", "NONE_fa_ship03", 0, 2);
	for (int i = 1; i < 10; i++) {
		_snprintf(name, sizeof(name), "D%02d", i);
		Unknown_624B50(i + 0x1D, name, NULL, 0, 2);
	}
	Unknown21C = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("BLACK.TGA", MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
}


// @0x6280E0
void ShipCustomizeInterface::Update_Decal_Textures()
{
	Unknown_6259C0(2);

	FontSys *none = TheFontManager->Get_Style("NONE_fa_ship03", CharacterView->Peek_Model());
	if (none != NULL && none->Unknown300) {
		none->Set_Hidden(1);
	}
	char name[0x14];
	for (int i = 0; i < 10; i++) {
		_snprintf(name, sizeof(name), "D%02d", i);
		RenderObjClass *sub = CharacterView->Peek_Model()->Get_Sub_Object_By_Name(name);
		if (sub == NULL) {
			continue;
		}
		if (Unknown260 + i == 0) {

			none = TheFontManager->Get_Style("NONE_fa_ship03", CharacterView->Peek_Model());
			if (none != NULL && !none->Unknown300) {
				none->Set_Hidden(0);
			}
			Unknown_495FD0(sub, Unknown21C.Peek(), 0);
		} else {
			RefCountPtr<TextureClass> texture = DecalLibrary->Get_Texture(Unknown260 + i - 1);
			Unknown_495FD0(sub, texture.Peek(), 0);
			if (Unknown260 + i == Unknown264) {
				Unknown_6257A0(i + 0x1D);
			}
		}
		sub->Release_Ref();
	} Gadgets.size();	// a dead read (D272; one is enough, 2026-11-19): it spends VC6's inline budget, so the inlined 0x6257A0 keeps its second Gadgets[] inline and calls the rest out of line as the client's (with one, not exact)
}



// @0x628420
void ShipCustomizeInterface::Unknown_628420()
{
	float time = WW3D::Get_Frame_Time() * 0.001f;
	float slow = time * 0.3f;
	float fast = time + time;
	if (MetalChromeModel != NULL) {
		Matrix3D tm = MetalChromeModel->Get_Transform(); if (*Unknown_6271D0() == METAL_CHROME) { tm.Rotate_Y(fast); } else { tm.Rotate_Y(slow); }
		MetalChromeModel->Set_Transform(tm); Gadgets[0x12].Gadget->Update_Flash_Transform();
	}
	if (MetalBronzeModel != NULL) {
		Matrix3D tm = MetalBronzeModel->Get_Transform(); if (*Unknown_6271D0() == METAL_BRONZE) { tm.Rotate_Y(fast); } else { tm.Rotate_Y(slow); }
		MetalBronzeModel->Set_Transform(tm); Gadgets[0x13].Gadget->Update_Flash_Transform();
	}
	if (MetalCopperModel != NULL) {
		Matrix3D tm = MetalCopperModel->Get_Transform(); if (*Unknown_6271D0() == METAL_COPPER) { tm.Rotate_Y(fast); } else { tm.Rotate_Y(slow); }
		MetalCopperModel->Set_Transform(tm); Gadgets[0x14].Gadget->Update_Flash_Transform();
	}
}


// @0x6288C0
bool ShipCustomizeInterface::Unknown_78(void *arg)
{
	if (((int *)arg)[3] == 6 && ((int *)arg)[4] == 0x11) {
		Unknown_Debug_Print("BAD SHIP NAME");
	}
	return(true);
}
















































































































































































































































































































































































// @0x628900
void ShipCustomizeInterface::Unknown_628900(FlashingGadgetEvent *event, GadgetClass *sender)
{
	FAIL_IF(!event) return;/*@L2531*/
	GadgetClass *gadget = event->Gadget;

	FAIL_IF(!gadget) return;/*@L2534*/
	if (gadget->Flash && gadget->Is_Mouse_Over()) {
		for (std::map<int, ShipCustGadgetStruct>::iterator it = Gadgets.begin(); it != Gadgets.end(); it++) {
			if (it->second.Gadget == gadget) {
				int id = it->second.Id;	// NAME 3 agree qwen+sonnet
				if (id == 5 || id == 6 || id == 0x1C || id == 0x1B || id == 0x29 || id == 0x2A || id == 0x0B) {
					SoundLibrary::Play_2D_Sound("Login_Mouse_Over_Buttons", 2);
				}
				return;
			}
		}
	}
}


/*
**	Notes
**
**	The ship customisation window of character creation (the character view's mode 6, LoginTaskClass step 6),
**	client 0x620D20-0x62A7C0 (the std::map<int, ShipCustGadgetStruct> members it instantiates from 0x628A70).
**	__FILE__ 'e:\build\beta\G\app\Client\ui_shipcust.cpp' (0xB89DEC) from the asserts of 0x6211D0 (l.174),
**	0x621390 (l.237), 0x621790 (l.501, 505), 0x624270 (l.1223), 0x625440 (l.1600) and 0x628900 (l.2531, 2534).
**	Functional (D64) for the POC client: written from the saved pseudocode and the disassembly.
**
**	Pages (0x625A60): 0 FA_SHIP01 hull and wing styles, 1 FA_SHIP02 paint (parts, primary / secondary, glossy /
**	flat, metals, the colour palette), 2 FA_SHIP03 insignia (the decal library's textures, ten at a time), 3
**	FA_SHIP04 the ship's name and its colour. Tabs (group 0): 1 hull, 2 insignia, 3 name, 4 paint. CONFIRM (5,
**	enter) copies the description to the character view's +0x244 and calls LoginTaskClass::Go_Next_Step (step 6
**	to 5, ui_shard.cpp's galaxy select); EXIT (6) Go_Back_Step.
**
**	The ship preview gadget (0x80B2E0, ship_pip.cpp) and shiputils.cpp's 0x80EFF0 / 0x80E8C0 / 0x80FF20 /
**	0x810750 are declared in the block near the top until those files land.
*/
