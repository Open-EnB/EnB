// Earth & Beyond client (reconstruction): app\Client\ui_manu.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include "ui_manu.h"
#include "client.h"
#include "..\packets\pkmanufactureitemcatagorypacket.h"
#include "rendobj.h"
#include "sbaseview.h"
#include "..\shared\g_assert.h"
#include "..\shared\auxdata\auxdata.h"
#include "..\audio\soundlib.h"
#include "assetmgr.h"
#include "texture.h"
#include "textureloader.h"
#include "..\shared\auth_product.h"
#include "fontmanager.h"	// FontSys, FontManagerClass (0xBE67C4) and fontdatabase.h's FontStringFilesClass (0xBE67BC)


















#include "..\..\ww3d2\ww3d.h"	// WW3D::Get_Frame_Time / Get_Sync_Time (0xBFAE3C / 0xBFAE40: WW3D::SyncTime / PreviousSyncTime, written by WW3D::Sync 0x918200, read inline)

// gadget.cpp's gadget, gd_slider.cpp's slider, the buttons (gd_uimesh.h's UIMeshBttnClass) and the
// check buttons (unknown_7e7e00.h's CheckGadgetClass)
#include "gadget.h"
#include "gd_slider.h"
#include "unknown_7e7e00.h"
#include "local_interface_sort.h"	// InterfaceSortScopeClass: the window's sort scope (0x541980, InterfaceSortClass's destructor 0x6E18B0)












































// The names of the window's texts (0xB81868)
static const char *Unknown_B81868[] = { "Go_tsm01a", "Cost_tsm01a", "Quality_Range_tsm01a", "Expected_Quality_tsm01a", "Result_tsm01a", "" };	// NAME 1: neutral (D10)
static inline __int64 Unknown_Filter_Seconds() { return 5; } static __int64 Unknown_BE5C20 = Unknown_Filter_Seconds();	// device (D302): interim-forwarder, holds 0x5AF9D0 0x5AF980 0x5AF9B0 0x5B5FF0 0x5B6FD0 0x5B71A0 (= 5.0f, (__int64)5.0 and 5i64 fold to static data: the $E and the five initialisers after it move, DV1)	// NAME 1 neutral [Unknown_BE5C20]: the seconds before a filter request is given back (initialised at run time, 0x5AF9D0: a constant initialiser is static data, an inline call gives the $E; the helper is interim)	// NAME 1 neutral [Unknown_Filter_Seconds]: the initialiser's interim forwarder
static unsigned int MaxFilterRequests = 9;					// NAME 3 agree qwen+sonnet; was Unknown_B8183C: neutral (D10): the filter requests allowed
static const float Unknown_AF2D18 = 1.0f;				// NAME 1: neutral (D10): what 0x5B3A70 stores (read from .rdata)


ManufacturingInterface::ManufacturingInterface(StarbaseViewClass *view, LayerClass &layer) :  // NAME 5 thunk confirmed
	MeshInterfaceClass(new UIMeshClass("TSM01A", true), (UIViewClass *)view, layer),
	StarbaseView(view),
	ListSlider(NULL),
	FirstRow(0),
	ListCount(0),
	CurrentLevel(-1),
	State(UI_CLOSED),
	TargetAuxData(0),
	Unknown0BA4(0),
	Unknown0BA8(0),
	PDAWasOpen(false),
	Unknown0BAD(false),
	Unknown0BAE(false),
	PendingItemId(-1),
	Unknown0BB4(false),
	NextFilterTime(0),
	FilterRequestCount(0)
{
	memset(Unknown0B80, -1, sizeof(Unknown0B80));
	memset(CategoryColumns, 0, sizeof(CategoryColumns));
	memset(Unknown0CC, 0, sizeof(Unknown0CC));
	memset(RowButtons, 0, sizeof(RowButtons));
	memset(ColumnIcons, 0, sizeof(ColumnIcons));
	memset(RowNameTexts, 0, sizeof(RowNameTexts));
	memset(RowValueTexts, 0, sizeof(RowValueTexts));
	memset(ListNames, 0, sizeof(ListNames));
	memset(Unknown98C, 1, sizeof(Unknown98C));
	memset(TechLevelFilters, 0, sizeof(TechLevelFilters));
	Unknown_BE67BC->Load("FA_TSM01A.INI");
}










// NOT EXACT 0x5AFCD0: register (the loop's two pointers in edi / ebp the other way round)
ManufacturingInterface::~ManufacturingInterface()
{
	G_ASSERT(State == UI_CLOSED);
	for (int i = 0; i < 3; i++) {
		delete CategoryColumns[i];
		ColumnIcons[i] = NULL;
	}
	if (ListSlider) {
		ListSlider->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
	InterfaceMesh->Unknown_5B9930(-1);
	Unknown0B4 = NULL;
	ResultStrip = NULL;
	OverStrip = NULL;
	Unknown_BE67BC->Unload("FA_TSM01A.INI");
}

// The control keys event slot +0x54 registers (0x10 bytes) and what InterfaceMemberClass +0x4C is, as far as this file calls it
#include "control_key_list.h"	// ControlKeyListClass: InterfaceMemberClass +0x4C (Add 0x721E60, Remove 0x721EF0), keyed by kernel.h's KernelEventClass










// (the button gadgets slot +0x54 makes, 0x675240 / 0x675170: gd_uimesh.h's UIMeshBttnClass)









// The window's buttons, the category columns' names and their ids (0xB81850, 0xB81840, 0xB818A8)
static const char *Unknown_B81850[] = { "exit", "item00", "cat00", "sub00", "recent00", "go" };	// NAME 1: neutral (D10)
static const char *Unknown_B81840[] = { "item", "cat", "sub", "not used" };	// NAME 1: neutral (D10)
static int Unknown_B818A8[] = { 18, 23, 28 };			// NAME 1: neutral (D10): the columns' first ids (slot +0x68's cases)


















// (the check button, 0x7E7E70: unknown_7e7e00.h's CheckGadgetClass)












// The tech level filter buttons: one per level (0x70 bytes, table 0xAF2DF8) and the "all levels" one (0x6C bytes,
// table 0xAF2EBC), made by 0x5B6410; a toggle calls the window back
class UIManuTechLevelButtonClass : public CheckGadgetClass	// NAME 1: neutral (D10)
{
public:
	UIManuTechLevelButtonClass(RenderObjClass *robj, LayerClass *layer, ManufacturingInterface *owner, int tech_level) : CheckGadgetClass(robj, *layer, 0x55), Owner(owner), TechLevel(tech_level) {}  // NAME 1 neutral [robj 1, layer 1, owner 1, tech_level 2]: neutral
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask)	// +0x2C 0x5B6680: 0x5B67C0 when it toggled (inline: emitted after 0x5B6410)	// NAME 2 builder [event 2, x 2, y 2, mask 2]; was Unknown_2C
	{
		bool result = CheckGadgetClass::Action(event, x, y, mask);  // NAME 2 builder
		if (result) {
			Owner->Set_Tech_Level_Filter(TechLevel, Checked, USER_INPUT);
		}
		return(result);
	}

	ManufacturingInterface *Owner;									// +0x68  // NAME 3 agree qwen+sonnet: what it holds
	int TechLevel;										// +0x6C (1..9)  // NAME 3 agree qwen+sonnet: the FAIL_IF's
};
class UIManuAllLevelsButtonClass : public CheckGadgetClass	// NAME 1: neutral (D10)
{
public:
	UIManuAllLevelsButtonClass(RenderObjClass *robj, LayerClass *layer, ManufacturingInterface *owner) : CheckGadgetClass(robj, *layer, 0x55), Owner(owner) {}  // NAME 1 neutral [robj 1, layer 1, owner 1]: neutral
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask)	// +0x2C 0x5B6720: 0x5B6A80 when it toggled (inline: emitted after 0x5B6410)	// NAME 2 builder [event 2, x 2, y 2, mask 2]; was Unknown_2C
	{
		bool result = CheckGadgetClass::Action(event, x, y, mask);  // NAME 2 builder
		if (result) {
			Owner->Unknown_5B6A80(Checked, USER_INPUT);
		}
		return(result);
	}

	ManufacturingInterface *Owner;									// +0x68  // NAME 3 agree qwen+sonnet: what it holds
};

#include "..\shared\ro_funcs.h"

// 0x65EFB0 is GadgetClass::Set_Tooltip (the static above, variadic as gadget.h declares it: the client pops each call's arguments on its own)

#include "..\shared\auxdata\formula_entry.h"	// FormulaEntryClass, UIManuListClass, UIManuComponentsClass, UIManuTechLevelFilterClass (after auxdata.h; it includes aux_manu.h)
















class UIManuCategoriesClass : public DeltaItemArrayClass<DeltaPrimaryCategoryClass>	// NAME 1: neutral (D10): 'PrimaryCategories' (the tree UIManuNodeClass reads)
{
public:
	// UnknownGlobal: the base's (0xC4162C)
};







class UIManuCurrentCategoryClass : public DeltaTemplate<UnknownB0122CEnum>	// NAME 1: neutral (D10): 'CurrentItemCategory' (an item id)
{
public:
	// UnknownGlobal: the base's (0xC41630, numbered by 0x5B6FD0, stored by 0x6FA6F0); Value: the base's (+0x84)

};








static const char *Unknown_B81880[] = { "Manufacturing Target", "Attempt Succeeded", "N/A", " " };	// NAME 1: neutral (D10)
// (the set-field find by an AuxDataName: auxdata.h's Find_Valid; BD3, was this file's copy Unknown_Find_Valid)
template<class C> inline const C *Find_Set_Target_Field(AuxDataClass *root, const AuxDataName &name) { return(Find_Valid<C>(root, name)); }	// one template level over auxdata.h's set find, for 0x5B4B10's ExpectedQuality find alone: the client calls that find (0x4138E0) out of line although the MinimumQuality / MaximumQuality finds right before it are inline, which this file compiles only with the fourth find one level deeper (direct: res 56; one diagnostic read more after it: res 16). What the level is in the client is not attested  // device (D302): inline-helper, holds 0x5B4B10  // NAME 2 builder [root 2, name 2]; was Unknown_Find_Valid over Unknown_Find_Valid_Field (two levels, the name built inside)
// 0x5AFFC0
void ManufacturingInterface::One_Time()
{
	for (int id = 1; id < 7; id++) { UIMeshBttnClass *&button = Unknown0CC[id];  // NAME 1 neutral [id 1, button 2]
		RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(Unknown_B81850[id - 1]));
		if (robj) {
			Unknown_496AE0(robj.Peek(), 0);
			button = new UIMeshBttnClass(robj.Peek(), Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
			Unknown64.Unknown_6870E0(button, id, View, 1, 0);
			Unknown_5BB4F0(button);
		}
	}
	RefCountPtr<TextureClass> recent = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture("IM_recent.tga", MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
	if (recent) { RenderObjClass *mesh = Unknown0CC[5]->RObj;	// NAME 3 agree qwen+sonnet
		Unknown_495FD0(mesh, recent.Peek(), 0);
		Unknown0CC[5]->Unknown2C_06 = 0;
		GadgetClass::Set_Tooltip(Unknown0CC[5], "UI_MANUFACTURE", "ICON_RECENT");
	}
	GadgetClass::Set_Tooltip(Unknown0CC[6], "UI_MANUFACTURE", "ICON_GO");


	for (int row = 0; row < 10; row++) {
		char name[64]; sprintf(name, "desc%02d", row);
		RowButtons[row] = new UIMeshBttnClass(InterfaceMesh, name, Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(RowButtons[row], row + 8, View, 1, 0);
		Unknown_5BB4F0(RowButtons[row]);
	}
	for (int level = 1; level <= NUM_TECH_LEVEL_FILTER_CHECK_BUTTONS; level++) {
		UIManuRowStruct &row = TechLevelFilters[level - 1]; char name[32]; _snprintf(name, 32, "T_LEV_ON_%02d", level);
		row.OnButton = Create_Tech_Level_Button(level + 0x20, name, level, false);
		row.OnButton->Enable(true);
		row.OnButton->Unknown_8C(false);
		row.OnButton->Set_Checked(false);
		_snprintf(name, 32, "T_LEV_OFF_%02d", level);
		row.OffGadget = Create_Tech_Level_Button(level + 0x2A, name, level, true);
		row.OffGadget->Enable(false);
		row.OffGadget->Unknown_8C(true);
		row.OffGadget->Set_Checked(false);
	}

	KeyList.Add(KernelEventClass(0x1B), (void *)1);
	ListSlider = new GadgetSlider(false, &Layer);
	ListSlider->Attach(Create_Peek(InterfaceMesh->Peek_Object()), 0, 1);
	Unknown64.Unknown_6870E0(ListSlider, 0x35, View, 1, 0);
	SpaceClientClass *sclient = Client->As_Space_Client();
	Unknown0B4 = Create_NEW(new RObjInventoryInterface(sclient, InterfaceMesh->Peek_Object(), 6, "TSM01A.E%02d", 12));
	Unknown0B4->One_Time();
	Unknown0B4->Change_View(View, 0);
	ResultStrip = Create_NEW(new RObjInventoryInterface(sclient, InterfaceMesh->Peek_Object(), 1, "TSM01A.RESULT", 13));
	char buffer[64];
	for (int k = 0; k < 3; k++) {
		CategoryColumns[k] = new CategoryColumnClass(k);
		for (int i = 0; i < 5; i++) {
			sprintf(buffer, "%s%02d", Unknown_B81840[k], i + 1);
			RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(buffer));
			if (robj) {
				Unknown_496AE0(robj.Peek(), 0);
				CategoryColumns[k]->Buttons[i] = new UIMeshBttnClass(robj.Peek(), Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
				CategoryColumns[k]->Buttons[i]->Set_Sort_Order(-1);
				Unknown64.Unknown_6870E0(CategoryColumns[k]->Buttons[i], Unknown_B818A8[k] + i, View, 1, 1);
				Unknown_5BB4F0(CategoryColumns[k]->Buttons[i]);
			}
			sprintf(buffer, "%s%02df", Unknown_B81840[k], i + 1);
			CategoryColumns[k]->SubObjects[i] = InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(buffer);
			Unknown_496AE0(CategoryColumns[k]->SubObjects[i], 0);
		}
		CategoryColumns[k]->Set_Visible(true);
		sprintf(buffer, "%sf", Unknown_B81850[k + 1]);
		ColumnIcons[k] = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(buffer));
		ColumnIcons[k]->Set_Hidden(true);
	}
	ResultStrip->One_Time();
	ResultStrip->Change_View(View, 0);
	OverStrip = Create_NEW(new RObjInventoryInterface(sclient, InterfaceMesh->Peek_Object(), 1, "TSM01A.OVER", 14));
	OverStrip->One_Time();
	OverStrip->Change_View(View, 0);
	RefCountPtr<RenderObjClass> tutorial = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("tutorial"));
	if (tutorial) {
		tutorial->Set_Hidden(true);
	}
	Initialize();
}

// 0x5B0B40
void ManufacturingInterface::Change_View(UIViewClass *view, bool arg)  // NAME 1 neutral
{
	InterfaceMemberClass::Change_View(view, arg);
	if (Unknown0B4) {
		Unknown0B4->Change_View(view, arg);
	}
	if (ResultStrip) {
		ResultStrip->Change_View(view, arg);
	}
	if (OverStrip) {
		OverStrip->Change_View(view, arg);
	}
}

// (lines kept: the asserts below carry the client's line numbers)









void ManufacturingInterface::Activate()
{
	SpaceClientClass *sclient = Client->As_Space_Client();
	int player_id = sclient->PlayerID; ((ClientClass *)Client)->Send_Packet(&ManufactureSetModePacketClass(player_id, 1));	// NAME 3 agree qwen+sonnet: neutral (D10)
	if (State == UI_CLOSED) {
		InterfaceSortScopeClass scope(this);
		State = UI_OPEN;
		PDAWasOpen = sclient->PDAWindow->Open_Window(false);
		Unknown_5B2820();






		RenderObjClass *mesh = InterfaceMesh->Peek_Mesh_Object(); TheFontManager->Add(mesh);	// NAME 3 agree qwen+sonnet: neutral (D10)
		RefCountPtr<FontSys> name_text = Create_Peek(TheFontManager->Get_Style("Name_tsm01a", InterfaceMesh->Peek_Mesh_Object()));
		RefCountPtr<RenderObjClass> name_obj = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("name"));
		int name_sort_level = name_obj->Get_Sort_Level() - 1; name_text->Set_Sort_Level(name_sort_level);	// NAME 3 agree qwen+sonnet: neutral (D10)
		char buffer[256];
		for (int i = 0; i < 10; i++) {
			sprintf(buffer, "desc%02d_tsm01a", i);
			RowNameTexts[i] = Create_Peek(TheFontManager->Get_Style(buffer, InterfaceMesh->Peek_Mesh_Object()));
			int row_sort_level = RowButtons[i]->RObj->Get_Sort_Level() + 1; RowNameTexts[i]->Set_Sort_Level(row_sort_level);	// NAME 3 agree qwen+sonnet: neutral (D10)
			RowNameTexts[i]->Change_Text("", 0);
			sprintf(buffer, "var%02d_tsm01a", i);
			RowValueTexts[i] = Create_Peek(TheFontManager->Get_Style(buffer, InterfaceMesh->Peek_Mesh_Object()));
			RowValueTexts[i]->Change_Text("", 0);
		}
		StarbaseView->Unknown_69DC40();
		Unknown0B4->Activate();
		ResultStrip->Activate();
		OverStrip->Activate();
		MeshInterfaceClass::Activate();
		ClientObjectClass *target = Client->As_Space_Client()->Unknown_74BF80();
		if (target) {
			TargetAuxData = target->AuxData;
		}
		Unknown_5B4B10();
		Unknown_5B3E00();
		Update_Buttons();
		Unknown_5B2BD0(true);
		Update_Slots();
		sclient->Unknown_744560(0x17);
	}
}

// (the player id through client.h's Get_Player_ID(), the accessor 0x74EDB0 reads; BD3, was an inline helper of this file)
void ManufacturingInterface::Deactivate()
{
	State = UI_CLOSED;
	StarbaseView->Unknown_69DC60();
	Unknown0BAE = false;
	SpaceClientClass *sclient = Client->As_Space_Client();
	((ClientClass *)Client)->Send_Packet(&ManufactureActionPacketClass(sclient->Get_Player_ID(), 0));
	((ClientClass *)Client)->Send_Packet(&ManufactureSetModePacketClass(sclient->Get_Player_ID(), 0));
	Unknown0B4->Deactivate();
	ResultStrip->Deactivate();
	OverStrip->Deactivate();
	if (PDAWasOpen) {
		sclient->PDAWindow->Unknown_695A00(0, 1);
	}
	TargetAuxData = 0;
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	MeshInterfaceClass::Deactivate();
	sclient->Unknown_744560(0x18);
	for (int i = 0; i < 10; i++) {
		if (RowNameTexts[i]) {
			RowNameTexts[i]->Change_Text("", 0);
		}
		if (RowValueTexts[i]) {
			RowValueTexts[i]->Change_Text("", 0);
		}
	}
}

// NOT EXACT: inline budget (in its inlined 0x5B3640 the client calls the first 'PreviousAttempts' set find 0x5B6DB0 out of line, ours that find's 0x5B70C0 with the set test inline; two register pairs before it) (0x5B1230)
void ManufacturingInterface::Update_Render()
{
	Unknown_5B5320();
	if (Unknown0BA8 != 0.0f) {
		Unknown0BA8 -= (float)(__int64)(WW3D::Get_Frame_Time()) * 0.001f;
		if (Unknown0BA8 >= 0.0f) {
			goto slider;
		}
		Unknown0BA8 = 0;
		Unknown_5B1AF0(4, true, Unknown_B81868[5]);
	} else if (Unknown0BA4 != 0) {
		bool done = false;
		if (Unknown0BA4 == 1) {

			const UIManuComponentsClass *components = Find_Changed<UIManuComponentsClass>(TargetAuxData, "ManufactureComponents");	// NAME 2 builder: the changed ManufactureComponents field
			if (components) {
				Unknown0BA4 = 0;
				done = true;
				if (Unknown0BAD) {
					Unknown_5B4680();
				}
				if (!Unknown0BAE) {
					InterfaceMesh->Unknown_5B8DF0(0, "tsm01a.tsm01a-1", false, 0, 0, 0, -1);
					Unknown0BAE = true;
				}
				if (OverStrip) {
					OverStrip->Set_Drag_Enabled(true);
				}
			}
		}
		if (Unknown0BA4 == 2) {
			const DeltaTemplate<UnknownB01394Enum> *validity = Find_Valid<DeltaTemplate<UnknownB01394Enum> >(TargetAuxData, "Validity");	// NAME 2 builder

			if (Is_Validity_Attempt(validity->Get_Value())) {
				Unknown0BA4 = 0;
				Unknown_5B1AF0(4, true, Unknown_B81880[1]);
				SoundLibrary::Play_2D_Sound("success_1.wav", 2);
				if (Unknown0BAD) {
					Show_Previous_Attempts(false);
				}
				Unknown_5B39B0(PendingItemId);
				Update_Slots();
				goto refresh;
			}
		}
		if (!done) {
			goto slider;
		}
	}
refresh:
	Update_Buttons();
slider:
	Update_List_Slider();
	MeshInterfaceClass::Update_Render();
	for (int i = 0; i < 3; i++) {
		CategoryColumns[i]->Unknown_5B7880();
	}
	DurationClass now; now = DurationClass((unsigned int)((ClientClass *)Client)->CurrentTime);
	if (now.Time > NextFilterTime.Time && FilterRequestCount > 0) {
		NextFilterTime = DurationClass(Unknown_BE5C20 * 1000 + now.Time);
		if (--FilterRequestCount < MaxFilterRequests) {
			Enable_Filter_Buttons();
		}
	}
}

// NOT EXACT: inline budget (in its inlined 0x5B3640 the client calls the first 'PreviousAttempts' set find 0x5B6DB0 and the second site's 0x5B3580 out of line, ours inlines one level more at each; the inlined 0x5B1ED0 before it is the client's) (0x5B16C0)
bool ManufacturingInterface::Process_Input(int key)
{
	if (Unknown0BA8 != 0.0f) {
		return(true);
	}
	Unknown0BB4 = false;
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			StarbaseView->Unknown_69F440();
			return(true);
		case 2:
		case 3:
		case 4:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Unknown_5B1C20(key - 2);
			return(true);
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
		case 17:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Unknown_5B1ED0(key - 8);
			return(true);
		case 18:
		case 19:
		case 20:
		case 21:
		case 22:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Unknown_5B2060(key - 18);
			return(true);
		case 23:
		case 24:
		case 25:
		case 26:
		case 27:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Unknown_5B2060(key - 23);
			return(true);
		case 28:
		case 29:
		case 30:
		case 31:
		case 32:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Unknown_5B2060(key - 28);
			return(true);
		case 5:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			if (!Unknown0BAD) {
				Show_Previous_Attempts(true);
			}
			return(true);
		case 6:
			SoundLibrary::Play_2D_Sound("manufacture_1.wav", 2);
			Unknown0BB4 = true;
			Start_Manufacture();
			return(true);
	}
	return(false);
}

































// 0x5B1AF0
void ManufacturingInterface::Unknown_5B1AF0(int index, bool show, const char *text)  // NAME 1 neutral
{
	int i = index; const char *name = Unknown_B81868[i]; RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));	// the index local: the same code out of line, but its inline copies in 0x5B5320 / 0x5B4850 load the name first as the client's
	FAIL_IF(!font) return;
	font->Change_Text(text, 0);
	font->Set_Hidden(!show);
}

// 0x5B1C20
void ManufacturingInterface::Unknown_5B1C20(int level)  // NAME 1 neutral
{
	Unknown0BAD = false;
	Clear_List();
	if (!TargetAuxData) {
		return;
	}
	if (CurrentLevel != level) {
		CurrentLevel = level;
		Enable_Filter_Buttons();
		Unknown_5B2BD0(true);
		Update_Slots();
	} else {
		CurrentLevel = 3;
		Enable_Filter_Buttons();
		CategoryColumns[level]->Set_Visible(false);
		for (int i = 0; i < 10; i++) {
			RowNameTexts[i]->Unknown4E4 = true;
		}

		const UIManuListClass *list = Find_Valid<UIManuListClass>(TargetAuxData, "KnownFormula");	// NAME 2 builder: the target's 'KnownFormula' list, when set







		G_ASSERT(list);
		Unknown_5B3260(list);
	}
	Update_Buttons();
	Unknown_5B4850();
}













// 0x5B1ED0
void ManufacturingInterface::Unknown_5B1ED0(int row)  // NAME 1 neutral
{
	if (ListCount != 0 && row < ListCount && CurrentLevel == 3) {
		Unknown0B80[CurrentLevel] = FirstRow + row;
		Unknown_5B3850();




		Update_Slots();
		Update_Buttons();
	}
}

// 0x5B2060
void ManufacturingInterface::Unknown_5B2060(int index)  // NAME 1 neutral
{
	if (CurrentLevel < 3) {
		if (CategoryColumns[CurrentLevel]->Buttons[index]->Is_Enabled()) {
			Unknown0B80[CurrentLevel] = CategoryColumns[CurrentLevel]->IDs[index];
			for (int i = CurrentLevel + 1; i <= 3; i++) {
				Unknown0B80[i] = -1;
			}
			CurrentLevel++;
			Enable_Filter_Buttons();
			if (CurrentLevel == 3) {
				Unknown_5B2FE0();
			}
		}
	}
	Unknown_5B2BD0(true);
	Update_Slots();
	Update_Buttons();
}

// 0x5B21A0
void ManufacturingInterface::Highlight_Row(int row)
{
	if (Unknown0B80[CurrentLevel] == FirstRow + row) {
		RowNameTexts[row]->Set_Has_Focus(true);
		RowValueTexts[row]->Set_Has_Focus(true);
	} else {
		RowNameTexts[row]->Set_Has_Focus(false);
		RowValueTexts[row]->Set_Has_Focus(false);
	}
}

// 0x5B2230
void ManufacturingInterface::Update_Slots()	// NAME 5 thunk confirmed; was Unknown_5B2230
{
	if (TargetAuxData) {
		if (CurrentLevel == 3) {
			for (int row = 0; row < 10; row++) {
				char name[64];
				char text[64];
				Unknown_5B2A80(name, text, FirstRow + row);
				RowNameTexts[row]->Change_Text(name, 0);
				RowNameTexts[row]->Unknown4E4 = true;
				RowValueTexts[row]->Change_Text(text, 0);
				Highlight_Row(row);
			}
			for (int i = 0; i < 3; i++) {
				CategoryColumns[i]->Set_Visible(false);
			}
			return;
		}
		for (int row = 0; row < 10; row++) {
			RowNameTexts[row]->Unknown4E4 = false;
			RowNameTexts[row]->Change_Text("", 0);
		}
		for (int i = 0; i < 3; i++) {
			if (i == CurrentLevel) {
				CategoryColumns[i]->Unknown_5B7570(Unknown98C, Unknown0B80[0], Unknown0B80[1]);
			} else {
				CategoryColumns[i]->Set_Visible(false);
			}
		}
	}
}

// The 'Validity' set find (auxdata.h's), its find out of line as the client (0x5465C0); both branches end in Unknown0CC[1]'s slot +0x40 (0x5B271A)
void ManufacturingInterface::Update_Buttons()
{
	RefCountPtr<FontSys> go;
	for (int i = 0; i < 3; i++) {
		Update_Category_Icon(i);
		if (CurrentLevel == i) {
			Unknown0CC[i + 2]->Start_Flashing(0, 0);
			Unknown0CC[i + 2]->IsSelected = 1;
		} else {
			Unknown0CC[i + 2]->Stop_Flashing();
			Unknown0CC[i + 2]->IsSelected = 0;
		}
	}
	go = Create_Peek(TheFontManager->Get_Style(Unknown_B81868[0], InterfaceMesh->Peek_Mesh_Object()));

	const DeltaTemplate<UnknownB01394Enum> *validity = Find_Valid<DeltaTemplate<UnknownB01394Enum> >(TargetAuxData, "Validity");	// NAME 2 builder: the 'Validity' field, when set
	bool valid = (validity && validity->Get_Value() == MANUFACTURING_VALIDITY_VALID) ? true : false;	// NAME 2 builder [valid 2]
	if (Unknown0BA4 == 0 && valid) {
		Unknown0CC[6]->Enable(true);
		go->Set_Alpha(1.0f);
	} else {
		Unknown0CC[6]->Enable(false);
		go->Set_Alpha(0.33f);
		Unknown_5B1AF0(2, true, "");
		Unknown_5B1AF0(3, true, "");
	}
	Unknown0CC[1]->Enable(true);
}

// 0x5B2820
void ManufacturingInterface::Unknown_5B2820()
{
	CurrentLevel = -1;
	Enable_Filter_Buttons();


	Clear_All_Picks();


	ListSlider->Set_Range(0, 10.0f, true);
	Update_List_Slider();
}

// 0x5B28E0
void ManufacturingInterface::Setup_List_Slider(int top)	// NAME 5 thunk confirmed; was Set_Slider_Top
{
	ListSlider->Set_Range((float)top, 10.0f, true);
	Update_List_Slider();
}

// 0x5B2950
void ManufacturingInterface::Update_List_Slider()	// NAME 5 thunk confirmed; was Update_Scroll_Position
{
	int top = (int)ListSlider->Value;
	if (FirstRow != top) {
		FirstRow = top;
		Update_Slots();
	}
}

// 0x5B2990
void ManufacturingInterface::Scroll_To_Pick()
{
	GadgetSlider *slider = ListSlider;
	int top = (int)slider->Value;
	int bottom = top + 9;
	int pick = Unknown0B80[3];
	if (pick >= 0) {
		if (pick < top) {
			slider->Set_Value((float)pick, 0);
			Update_List_Slider();
		} else if (pick > bottom) {
			slider->Set_Value((float)(pick - bottom + top), 0);
			Update_List_Slider();
		}
	}
}

// 0x5B2A80
void ManufacturingInterface::Unknown_5B2A80(char *name, char *text, int index)  // NAME 1 neutral
{
	const char *entry;
	if (index >= ListCount || (entry = ListNames[index]) == NULL) {
		sprintf(name, "");
		sprintf(text, "");
		return;
	}
	strcpy(name, entry);
	strcpy(text, "");
}

// 0x5B2B40
void ManufacturingInterface::Clear_List()
{
	for (unsigned int i = 0; i < 500; i++) {
		ListNames[i] = "";
		Unknown98C[i] = true;
	}
	ListCount = 0;
	ListSlider->Set_Range(0, 10.0f, true);
	Update_List_Slider();
}

// The set find out of line as the client (0x5467F0); the B98 test a switch (sub / dec); the dead size reads (D302 devices) send 0x5B2950 and the inlined checks' sizes out of line (five: one at case 0's end, four at case 1's; with Is_Valid / Is_Changed in the test none after Clear_List, KD: no other count or place of the 20 swept is exact)
void ManufacturingInterface::Unknown_5B2BD0(bool force)  // NAME 1 neutral [force 2]
{
	if (!Unknown0BAD && CurrentLevel != 3) {
		const UIManuCategoriesClass *categories = Find_Valid<UIManuCategoriesClass>(TargetAuxData, "PrimaryCategories");	// NAME 2 builder: the 'PrimaryCategories' field, when set
		unsigned int i;
		if (categories && (force || categories->Is_Changed())) {
			UIManuNodeClass *tree = (UIManuNodeClass *)categories;
			Clear_List();
			unsigned int count;
			switch (CurrentLevel) {
				case 0:
					count = tree->Unknown084.size();
					for (i = 0; i < count; i++) {
						Unknown98C[i] = Is_Category_Empty(tree, i);
					}
					tree->Unknown084[0]->Unknown1A8.size(); break;	// device (D302): dead-read, holds 0x5B2BD0 (case 1's four were free)
				case 1: { int a = Unknown0B80[0];
					count = tree->Unknown084[a]->Unknown1A8.size();
					for (i = 0; i < count; i++) {
						Unknown98C[i] = Is_Subcategory_Empty(tree, a, i);
					}
					break; }
				case 2: { int a = Unknown0B80[0]; int b = Unknown0B80[1];
					count = tree->Unknown084[a]->Unknown1A8[b]->Unknown230.size();
					for (i = 0; i < count; i++) {
						Unknown98C[i] = !tree->Unknown084[a]->Unknown1A8[b]->Unknown230[i]->Unknown230;
					}
					break; }
			}
			if (count < 500) {
				memset(&Unknown98C[count], 1, 500 - count);
			}
			Update_Slots();
		}
	}
}

// 0x5B2F20: the 'KnownFormula' list through auxdata.h's changed find (inlined into 0x5B5320, whose only call the client makes out of line)
void ManufacturingInterface::Unknown_5B2F20()
{
	if (!Unknown0BAD && CurrentLevel == 3) {

		const UIManuListClass *list = Find_Changed<UIManuListClass>(TargetAuxData, "KnownFormula");	// NAME 2 builder
		if (list) {
			Unknown_5B3260(list);
		}
	}
}

// 0x5B2FE0: send the selected manufacturing subcategory ID to the server.
void ManufacturingInterface::Unknown_5B2FE0()
{
	if (CurrentLevel == 3) {
		int a = Unknown0B80[0];
		int b = Unknown0B80[1];
		int c = Unknown0B80[2];

		const UIManuCategoriesClass *categories = Find_Valid<UIManuCategoriesClass>(TargetAuxData, "PrimaryCategories");	// NAME 2 builder
		if (categories) {
			int id = categories->Get_Item(a)->Categories.Get_Item(b)->Subcategories.Get_Item(c)->ID.Get_Value();	// NAME 2 builder: selected manufacturing subcategory identifier
			int player = Client->As_Space_Client()->PlayerID; ((ClientClass *)Client)->Send_Packet(&ManufactureSetItemCategoryPacketClass(player, id));
			Clear_List();
			Unknown0BAD = false;
			Enable_Filter_Buttons();
		}
	}
}

// 0x5B3260
void ManufacturingInterface::Unknown_5B3260(const UIManuListClass *list)
{
	int i = 0;
	int pick = -1;
	if (list) {
		ListCount = list->Items.size();
		for (i = 0; i < ListCount; i++) {
			FormulaEntryClass *entry = (FormulaEntryClass *)list->Items[i];	// NAME 2 builder
			const char *name = entry->Unknown120;
			if (strcmp(name, "") == 0) {
				ListCount = i;
				break;
			}
			ListNames[i] = name;
			Unknown98C[i] = false;
			if (PendingItemId != -1 && PendingItemId == entry->Unknown1A8) {
				pick = i;
			}
		}
	} else {
		ListCount = i;
	}
	for (i = ListCount; i < 500; i++) {
		ListNames[i] = NULL;
		Unknown98C[i] = true;
	}
	Unknown0B80[3] = pick;
	Setup_List_Slider(ListCount);
	Scroll_To_Pick();
	CurrentLevel = 3;
	Update_Slots();
	Enable_Filter_Buttons();
}

// 0x5B3580
void ManufacturingInterface::Redraw_Previous_Attempts(bool force)
{
	if (Unknown0BAD) {
		const UIManuListClass *list = Find_Valid<UIManuListClass>(TargetAuxData, "PreviousAttempts");	// NAME 2 builder: the 'PreviousAttempts' list, when set

		if (list && (force || list->Is_Changed())) {
			Unknown_5B3260(list);
		}
	}
}

// 0x5B3640 the first 'PreviousAttempts' find written out (no force nor Unknown0BAD test in the client's code either way), the second 0x5B3580(true) inlined; both Casts out of line as the client's 0x5B7260 with one inline call between the finds (Clear_All_Picks, 0x5B2820's loop) and one after the second (Update_Buttons_And_Go_Button, a marked device): F3 b3-b6, no other count is exact. In its copies in 0x5B1230 / 0x5B16C0 the client cuts one level more (the set find 0x5B6DB0 called)
void ManufacturingInterface::Show_Previous_Attempts(bool all)
{
	if (!Unknown0BAD) {
		PendingItemId = -1;
	}
	Unknown0BAD = true;
	const UIManuListClass *list = Find_Valid<UIManuListClass>(TargetAuxData, "PreviousAttempts");	// NAME 2 builder: the 'PreviousAttempts' list, when set
	if (list) {
		Unknown_5B3260(list);
	}
	Enable_Filter_Buttons();
	if (all) {
		Clear_All_Picks();


	} else {
		Unknown0B80[3] = -1;
	}
	Redraw_Previous_Attempts(true);
	Update_Buttons_And_Go_Button();

}

// 0x5B3850
void ManufacturingInterface::Unknown_5B3850()
{
	int pick = Unknown0B80[3];
	if (pick >= 0) {
		const UIManuListClass *list; if (Unknown0BAD) { list = Find_Valid<UIManuListClass>(TargetAuxData, "PreviousAttempts"); } else { list = Find_Valid<UIManuListClass>(Get_Target_Aux_Data(), "KnownFormula"); }	// NAME 2 builder: the list shown, when set
		if (list) {
			Unknown_5B39B0(((KnownFormulaData *)list->Items[pick])->ItemID.Get_Value());
		}
	}
}

// 0x5B39B0
void ManufacturingInterface::Unknown_5B39B0(int item_id)  // NAME 1 neutral
{
	if (item_id != -1) {
		int player = Client->As_Space_Client()->PlayerID;
		((ClientClass *)Client)->Send_Packet(&ManufactureSetItemIDPacketClass(player, item_id));
		Unknown0BA4 = 1;
		PendingItemId = item_id;
	}
}

// 0x5B3A70
void ManufacturingInterface::Start_Manufacture()
{
	if (Unknown0B80[3] >= 0) {
		int player = Client->As_Space_Client()->PlayerID;
		((ClientClass *)Client)->Send_Packet(&ManufactureActionPacketClass(player, 2));
		Unknown0BA4 = 2;
		Unknown0BA8 = Unknown_AF2D18;
		if (OverStrip) {
			OverStrip->Set_Drag_Enabled(false);
		}
		Unknown0CC[6]->Enable(false);
		FontSys *style = TheFontManager->Get_Style(Unknown_B81868[0], InterfaceMesh->Peek_Mesh_Object());
		style->Unknown2F4[2] = 0.33f;
		style->Unknown4C5 = false;
	}
}

// 0x5B3B90
bool ManufacturingInterface::Is_Category_Empty(UIManuNodeClass *tree, int a)
{
	if (tree) {
		DeltaPrimaryCategoryClass *level1 = ((const UIManuCategoriesClass *)tree)->Get_Item(a);	// NAME 2 builder: selected primary category
		int count = level1->Categories.Get_Size();	// NAME 2 builder: child category count
		for (int i = 0; i < count; i++) {
			if (!Is_Subcategory_Empty(tree, a, i)) {
				return(false);
			}
		}
	}
	return(true);
}

// 0x5B3CA0
bool ManufacturingInterface::Is_Subcategory_Empty(UIManuNodeClass *tree, int a, int b)
{
	if (tree) {
		ItemCategoryData *level2 = ((const UIManuCategoriesClass *)tree)->Get_Item(a)->Categories.Get_Item(b);	// NAME 2 builder: selected category
		int count = level2->Subcategories.Get_Size();	// NAME 2 builder: child subcategory count
		for (int i = 0; i < count; i++) {
			if (!Unknown_5B3D70(tree, a, b, i)) {
				return(false);
			}
		}
	}
	return(true);
}

// 0x5B3D70
bool ManufacturingInterface::Unknown_5B3D70(UIManuNodeClass *tree, int a, int b, int c)  // NAME 1 neutral
{
	if (tree) {
		int count3 = ((const UIManuCategoriesClass *)tree)->Get_Item(a)->Categories.Get_Item(b)	// NAME 2 builder: selected subcategory child count
			->Subcategories.Get_Item(c)->Get_Size();
		for (int k = 0; k < count3; k++) {
			if (((const UIManuCategoriesClass *)tree)->Get_Item(a)->Categories.Get_Item(b)
				->Subcategories.Get_Item(c)->Visible.Get_Value()) {
				return(false);
			}
		}
	}
	return(true);
}

// 0x5B3E00: advance through the manufacturing category levels while each has a single visible choice.
void ManufacturingInterface::Unknown_5B3E00()
{
	const DeltaItemArrayClass<DeltaPrimaryCategoryClass> *categories =	// NAME 2 builder: the 'PrimaryCategories' field, when set
		Find_Valid<DeltaItemArrayClass<DeltaPrimaryCategoryClass> >(TargetAuxData, "PrimaryCategories");
	if (!categories) {
		return;
	}
	UIManuNodeClass *tree = (UIManuNodeClass *)categories;
	int found = 0;
	int count;	// NAME 2 builder: number of entries at the current category level
	{
		int pick = -1;	// NAME 2 builder: the selected index at this level
		count = categories->Get_Size();
		for (int a = 0; a < count; a++) {	// NAME 1 neutral [a]: existing primary-category scan index
			if (!Is_Category_Empty(tree, a)) {
				found++;
				pick = a;
			}
		}

		if (found == 0) {
			Unknown0B80[0] = -2;
			return;
		}
		if (found != 1) {
			return;
		}
		CurrentLevel = 0;
		Unknown_5B2BD0(true);
		Unknown0B80[0] = pick;
		Update_Category_Icon(0);
	}
	CurrentLevel = 1;
	Enable_Filter_Buttons();
	{
		int pick = -1;	// NAME 2 builder: the selected index at this level
		found = 0;
		count = categories->Get_Item(Unknown0B80[0])->Categories.Get_Size();

		for (int b = 0; b < count; b++) {	// NAME 1 neutral [b]: existing category scan index
			if (!Is_Subcategory_Empty(tree, Unknown0B80[0], b)) {
				found++;
				pick = b;
			}
		}


		if (found != 1) {
			return;
		}
		Unknown_5B2BD0(true);
		Unknown0B80[1] = pick;
		Update_Category_Icon(1);
	}
	CurrentLevel = 2;
	Enable_Filter_Buttons();
	{
		int pick = -1;	// NAME 2 builder: the selected index at this level
		found = 0;
		count = categories->Get_Item(Unknown0B80[0])->Categories.Get_Item(Unknown0B80[1])
			->Subcategories.Get_Size();


		for (int c = 0; c < count; c++) {	// NAME 1 neutral [c]: existing subcategory scan index
			if (!Unknown_5B3D70(tree, Unknown0B80[0], Unknown0B80[1], c)) {
				pick = c;
				found++;
			}
		}
		if (found != 1) {
			return;
		}
		Unknown_5B2BD0(true);
		Unknown0B80[2] = pick;
		Update_Category_Icon(2);
	}
	CurrentLevel = 3;
	Enable_Filter_Buttons();
	Unknown_5B2FE0();
}

// 0x5B42F0
void ManufacturingInterface::Update_Category_Icon(int level)
{
	char name[64];
	char file[64];
	switch (level) {
		case 2:
			if (Unknown0B80[0] >= 0 && Unknown0B80[1] >= 0 && Unknown0B80[2] < 0) {
				sprintf(name, "ICON_DEFAULT");
				sprintf(file, "IM_default.tga");
			} else {
				sprintf(name, "ICON_%d%d%d", Unknown0B80[0], Unknown0B80[1], Unknown0B80[2]);
				sprintf(file, "IM_%d%d%d.tga", Unknown0B80[0], Unknown0B80[1], Unknown0B80[2]);
			}
			break;
		case 1:
			if (Unknown0B80[0] >= 0 && Unknown0B80[1] < 0) {
				sprintf(name, "ICON_DEFAULT");
				sprintf(file, "IM_default.tga");
			} else {
				sprintf(name, "ICON_%d%d", Unknown0B80[0], Unknown0B80[1]);
				sprintf(file, "IM_%d%d.tga", Unknown0B80[0], Unknown0B80[1]);
			}
			break;
		case 0:
			if (Unknown0B80[0] < 0 && Unknown0B80[0] != -2) {
				sprintf(name, "ICON_DEFAULT");
				sprintf(file, "IM_default.tga");
			} else {
				sprintf(name, "ICON_%d", Unknown0B80[0]);
				sprintf(file, "IM_%d.tga", Unknown0B80[0]);
			}
			break;
	}
	Unknown0CC[level + 2]->Unknown2C_06 = 0;
	GadgetClass::Set_Tooltip(Unknown0CC[level + 2], "UI_MANUFACTURE", name);
	RefCountPtr<TextureClass> texture = Create_Get(WW3DAssetManager::Get_Instance()->Get_Texture(file, MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));
	if (texture) {
		if (!texture->Is_Initialized()) {
			TextureLoader::Request_Foreground_Loading(texture.Peek());
		}
	}
	if (texture && !texture->Is_Missing_Texture()) {
		RenderObjClass *robj = Unknown0CC[level + 2]->RObj; Unknown_495FD0(robj, texture.Peek(), 0);
		Unknown0CC[level + 2]->Enable(true);
		Unknown0CC[level + 2]->Unknown_8C(false);
		ColumnIcons[level]->Set_Hidden(false);
	} else {
		Unknown0CC[level + 2]->Enable(false);
		Unknown0CC[level + 2]->Unknown_8C(true);
		ColumnIcons[level]->Set_Hidden(true);
	}
}

// The set finds (auxdata.h's), out of line as the client's; the picks and the three icons through ManufacturingInterface's inline Set_Selection and Update_Category_Icons, as ui_analyze's sister screen 0x545E40 (0x5B4680)
void ManufacturingInterface::Unknown_5B4680()
{
	const UIManuCurrentCategoryClass *current = Find_Valid<UIManuCurrentCategoryClass>(TargetAuxData, "CurrentItemCategory");	// NAME 2 builder: the 'CurrentItemCategory' field, when set
	if (current) {
		const UIManuCategoriesClass *categories = Find_Valid<UIManuCategoriesClass>(TargetAuxData, "PrimaryCategories");	// NAME 2 builder: the 'PrimaryCategories' field, when set
		if (categories) {
			UIManuNodeClass *tree = (UIManuNodeClass *)categories;
			for (unsigned int a = 0; a < tree->Unknown084.size(); a++) {
				UIManuLevel1Class *level1 = tree->Unknown084[a];
				for (unsigned int b = 0; b < level1->Unknown1A8.size(); b++) {
					UIManuLevel2Class *level2 = level1->Unknown1A8[b];
					for (unsigned int c = 0; c < level2->Unknown230.size(); c++) {
						if (current->Get_Value() == level2->Unknown230[c]->Unknown1A8) {
							Set_Selection(a, b, c);
							Update_Category_Icons();




							return;
						}
					}
				}
			}
		}
	}
}



// 0x5B4850
void ManufacturingInterface::Unknown_5B4850()
{
	int player = Client->As_Space_Client()->PlayerID;
	((ClientClass *)Client)->Send_Packet(&ManufactureActionPacketClass(player, 0));
	Unknown0CC[6]->Enable(false);
	RefCountPtr<FontSys> go = Create_Peek(TheFontManager->Get_Style(Unknown_B81868[0], InterfaceMesh->Peek_Mesh_Object()));
	go->Set_Alpha(0.33f);
	Unknown_5B1AF0(2, true, "");
	Unknown_5B1AF0(3, true, "");
}

















































































































































// The money and float fields 0x5B4B10 / 0x5B5320 read (here, not at the top: the asserts sit on the client's lines)











// 0x5B4B10 the five fields on auxdata.h's set find with the literal (the client's three name slots {NegotiatedCost, MinimumQuality} {MaximumQuality} {ExpectedQuality, TechLevelFilterBitfield} are those of five function-level temporaries), the values through Get_Value(); the client calls the first and the fourth find out of line (0x4138E0): the first by its place, the fourth through Find_Set_Target_Field (a marked device). F3 c1-c4
void ManufacturingInterface::Unknown_5B4B10()  // NAME 1 neutral
{
	MoneyType cost;	// NAME 2 builder
	const DeltaMoney *negotiated = Find_Valid<DeltaMoney>(TargetAuxData, "NegotiatedCost");	// NAME 2 builder
	if (negotiated) {
		cost = negotiated->Get_Value();
	}
	Unknown_5B1AF0(1, true, cost.Amount_As_Text(false).c_str());

	const DeltaTemplate<float> *min = Find_Valid<DeltaTemplate<float> >(TargetAuxData, "MinimumQuality");	// NAME 2 builder
	const DeltaTemplate<float> *max = Find_Valid<DeltaTemplate<float> >(TargetAuxData, "MaximumQuality");	// NAME 2 builder
	const DeltaTemplate<float> *expected = Find_Set_Target_Field<DeltaTemplate<float> >(TargetAuxData, "ExpectedQuality");	// NAME 2 builder





	char text[64];
	if (min && max) {
		float min_quality = min->Get_Value(); float max_quality = max->Get_Value();	// NAME 2 builder [min_quality, max_quality]
		if (min_quality != -1.0f && max_quality != -1.0f) {
		FAIL_IF(min_quality < 0.0f) min_quality = 0.0f;
		FAIL_IF(max_quality > 3.0f) max_quality = 3.0f;
		FAIL_IF(min_quality > max_quality) min_quality = max_quality;
		if (min_quality == max_quality) {
			sprintf(text, "%2.0f", min_quality * 100.0f);
		} else {
			sprintf(text, "%2.0f%%-%2.0f%%", min_quality * 100.0f, max_quality * 100.0f);
		}
	} else strcpy(text, Unknown_B81880[2]); } else {
		strcpy(text, Unknown_B81880[2]);
	}
	Unknown_5B1AF0(2, true, text);

	if (expected) {
		float expected_quality = expected->Get_Value();	// NAME 2 builder
		if (expected_quality == -1.0f) {
			sprintf(text, Unknown_B81880[2]);
		} else {



			FAIL_IF(expected_quality < 0.0f) expected_quality = 0.0f;
			FAIL_IF(expected_quality > 3.0f) expected_quality = 3.0f;
			sprintf(text, "%2.0f", expected_quality * 100.0f);
		}
	} else {
		strcpy(text, Unknown_B81880[2]);
	}
	Unknown_5B1AF0(3, true, text);

	const UIManuTechLevelFilterClass *filter = Find_Valid<UIManuTechLevelFilterClass>(TargetAuxData, "TechLevelFilterBitfield");	// NAME 2 builder
	if (filter) { unsigned int bits = filter->Get_Value();	// NAME 2 builder
		for (int i = 1; i < 10; i++) {
			Set_Tech_Level_Filter(i, (bits & (1 << (i - 1))) != 0, 1);
		}
	}

}

#include "..\common\item_template.h"
// 0x5B5CD0
static std::string Get_Manufacture_Target_Name(AuxDataClass *auxdata, ClientClass *client)	// NAME 3 agree qwen+sonnet [auxdata 2 builder, client 2 builder]; was Unknown_5B5CD0: neutral (D10) / the FAIL_IFs'
{
	static std::string unknown_item("Unknown Item");
	FAIL_IF(!auxdata) return(unknown_item);
	FAIL_IF(!client) return(unknown_item);

	const UIManuComponentsClass *target_item_auxdata_set = Find_Valid<UIManuComponentsClass>(auxdata, "ManufactureTarget");	// NAME 2 builder
	FAIL_IF(!target_item_auxdata_set) return(unknown_item);



	int item_template_id = ((DeltaItemContainer *)target_item_auxdata_set->Items[0])->ItemTemplateID.Get_Value();  // NAME 2 builder
	FAIL_IF(item_template_id == -1) return(unknown_item);

	ItemTemplateClass *item_template = Find_Item_Template(item_template_id, (ClientClass *)client);
	FAIL_IF(!item_template) return(unknown_item);
	return(item_template->Get_Name());
}

// 0x5B6060
static std::string Get_Validity_Message(int validity)	// NAME 3 agree qwen+sonnet [validity 1 neutral]; was Unknown_5B6060: neutral (D10) / the 'Validity' value
{
	switch (validity) {
		case MANUFACTURING_VALIDITY_INSUFFICIENT_CREDITS:
			return("Missing sufficient credits");
		case MANUFACTURING_VALIDITY_INSUFFICIENT_CARGO:
			return("Missing sufficient cargo room");
		case MANUFACTURING_VALIDITY_DUPLICATE_UNIQUE_ITEM:
			return("Unique item already owned");
		case MANUFACTURING_VALIDITY_MISSING_COMPONENTS:
			return("Missing required component(s)");
		case MANUFACTURING_VALIDITY_TOO_DIFFICULT:
			return("Too difficult");
		case MANUFACTURING_VALIDITY_NOT_QUALIFIED:
			return("Missing required skill level");
		case MANUFACTURING_VALIDITY_NO_TARGET:
		case MANUFACTURING_VALIDITY_VALID:
		case MANUFACTURING_VALIDITY_ATTEMPT_TOTAL_FAILURE:
		case MANUFACTURING_VALIDITY_ATTEMPT_NEAR_SUCCESS:
		case MANUFACTURING_VALIDITY_ATTEMPT_NORMAL_SUCCESS:
		case MANUFACTURING_VALIDITY_ATTEMPT_CRITICAL_SUCCESS:
			return("");
		default:
			return("Unexpected error.");
	}
	return("");	// (unreachable; with it the first case calls _Eos out of line as the client's; BD3, as ui_refinery.cpp's 0x5EE7F0)
}

// @0x5B5320
void ManufacturingInterface::Unknown_5B5320()
{	const DeltaTemplate<UnknownB01394Enum> *validity = Find_Changed<DeltaTemplate<UnknownB01394Enum> >(TargetAuxData, "Validity");	// NAME 2 builder: the 'Validity' field, when changed
	if (validity) {
		int value = validity->Get_Value(); std::string reason = Get_Validity_Message(value);	// NAME 2 builder [value, reason]
		if (reason.length() && !Unknown0BB4) {
			ClientClass *client = Client; std::string item = Get_Manufacture_Target_Name((AuxDataClass *)TargetAuxData, client);	// NAME 2 builder [client, item]
			std::string message = "Unable to create " + item + std::string(". ") + reason + ".";
			((ClientClass *)Client)->As_Space_Client()->Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, (char *)message.c_str(), 0);
		}
	}

	MoneyType cost;	const DeltaMoney *negotiated = Find_Changed<DeltaMoney>(TargetAuxData, "NegotiatedCost");	// NAME 2 builder [negotiated 2]
	if (negotiated) {
		cost = negotiated->Get_Value();
		Unknown_5B1AF0(1, true, cost.Amount_As_Text(false).c_str());
	}
	const DeltaTemplate<float> *min = Find_Changed<DeltaTemplate<float> >(TargetAuxData, "MinimumQuality");	// NAME 2 builder [min 2]


	const DeltaTemplate<float> *max = Find_Changed<DeltaTemplate<float> >(TargetAuxData, "MaximumQuality");	// NAME 2 builder [max 2]


	const DeltaTemplate<float> *expected = Find_Changed<DeltaTemplate<float> >(TargetAuxData, "ExpectedQuality");	// NAME 2 builder [expected 2]




	char text[32];
	if (min && max) {
		float min_quality = min->Get_Value();	// NAME 5 assert ('min_quality < 0.0f', 0x5B4B10's FAIL_IF text)
		float max_quality = max->Get_Value();	// NAME 5 assert ('max_quality > 3.0f', 0x5B4B10's FAIL_IF text)
		if (min_quality != -1.0f && max_quality != -1.0f) {






























			FAIL_IF(min_quality < 0.0f) min_quality = 0.0f;
			FAIL_IF(max_quality > 3.0f) max_quality = 3.0f;
			FAIL_IF(min_quality > max_quality) min_quality = max_quality;
			if (min_quality == max_quality) {
				sprintf(text, "%2.0f%%", min_quality * 100.0f);
			} else {
				sprintf(text, "%2.0f%% to %2.0f%%", min_quality * 100.0f, max_quality * 100.0f);
			}
		} else {
			strcpy(text, Unknown_B81880[2]);
		}
		Unknown_5B1AF0(2, true, text);
	}

	if (expected) {
		float expected_quality = expected->Get_Value();	// NAME 5 assert ('expected_quality < 0.0f', the FAIL_IF below)
		if (expected_quality == -1.0f) {
			strcpy(text, Unknown_B81880[2]);
		} else {

			FAIL_IF(expected_quality < 0.0f) expected_quality = 0.0f;
			FAIL_IF(expected_quality > 3.0f) expected_quality = 3.0f;
			sprintf(text, "%2.0f%%", expected_quality * 100.0f);
		}
		Unknown_5B1AF0(3, true, text);
	}
	const UIManuTechLevelFilterClass *filter = Find_Changed<UIManuTechLevelFilterClass>(TargetAuxData, "TechLevelFilterBitfield");	// NAME 2 builder: the 'TechLevelFilterBitfield' field, when changed
	if (filter) {
		int bits = filter->Get_Value(); for (int i = 1; i < 10; i++) {	// NAME 2 builder [bits, i]
			Set_Tech_Level_Filter(i, (bits & (1 << (i - 1))) != 0, 1);
		}
	}

	if (Unknown0BAD) {				Redraw_Previous_Attempts(false);



	} else if (CurrentLevel == 3) {
		Unknown_5B2F20();
	} else {
		Unknown_5B2BD0(false);
	}
}



















































// 0x5B6410
CheckGadgetClass *ManufacturingInterface::Create_Tech_Level_Button(int id, const char *bttn_name, int tech_level, bool plain)
{
	FAIL_IF(!bttn_name || !*bttn_name) return(NULL);

	RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(bttn_name));
	FAIL_IF(!robj) return(NULL);
	Unknown_496AE0(robj.Peek(), 0);
	CheckGadgetClass *button;  // NAME 2 builder
	if (plain) {
		button = new CheckGadgetClass(robj.Peek(), Layer, 0);
	} else if (tech_level == NUM_TECH_LEVEL_FILTER_CHECK_BUTTONS) {
		button = new UIManuAllLevelsButtonClass(robj.Peek(), &Layer, this);
	} else {
		button = new UIManuTechLevelButtonClass(robj.Peek(), &Layer, this, tech_level);
	}
	Unknown64.Unknown_6870E0(button, id, View, 1, 0);
	button->Set_Sort_Order(-1);
	return(button);
}





void ManufacturingInterface::Set_Tech_Level_Filter(int tech_level, bool on, int source)
{
	FAIL_IF(tech_level < 1 || tech_level >= NUM_TECH_LEVEL_FILTER_CHECK_BUTTONS) return;
	bool checked = TechLevelFilters[tech_level - 1].OnButton->Checked;
	bool changed = checked != on;
	if (changed) {





		G_ASSERT(source != USER_INPUT);
		TechLevelFilters[tech_level - 1].OnButton->Set_Checked(on);
	} if (source == USER_INPUT) {
		unsigned int bit = 1 << (tech_level - 1);
		ClientClass *client = (ClientClass *)Client;
		ManufactureSetTechLevelFilterPacketClass packet(client->PlayerID, on, bit);
		((ClientClass *)Client)->Send_Packet(&packet);
		FilterRequestCount++; if (FilterRequestCount > MaxFilterRequests) {
			Unknown_5B6D30();
			Enable_Filter_Buttons(); } } if (!on) {
		TechLevelFilters[NUM_TECH_LEVEL_FILTER_CHECK_BUTTONS - 1].OnButton->Set_Checked(false);
	} else {
		int i; for (i = 1; i < NUM_TECH_LEVEL_FILTER_CHECK_BUTTONS; i++) { if (!TechLevelFilters[i - 1].OnButton->Checked) { break; } } TechLevelFilters[NUM_TECH_LEVEL_FILTER_CHECK_BUTTONS - 1].OnButton->Set_Checked(i == NUM_TECH_LEVEL_FILTER_CHECK_BUTTONS);	// NAME 2 builder [i]: the first tech level filter not checked
	}
}






















// 0x5B6A80
void ManufacturingInterface::Unknown_5B6A80(bool on, int source)  // NAME 1 neutral
{
	if (source == USER_INPUT) {
		int player = ((ClientClass *)Client)->PlayerID;
		ManufactureSetTechLevelFilterPacketClass packet(player, on, 0x1FF);
		((ClientClass *)Client)->Send_Packet(&packet);
		FilterRequestCount++;
		if (FilterRequestCount > MaxFilterRequests) {
			Unknown_5B6D30();
			Enable_Filter_Buttons();
		}
	}
	if (TechLevelFilters[NUM_TECH_LEVEL_FILTER_CHECK_BUTTONS - 1].OnButton->Checked != on) {


		G_ASSERT(source != USER_INPUT);
		TechLevelFilters[NUM_TECH_LEVEL_FILTER_CHECK_BUTTONS - 1].OnButton->Set_Checked(on);
	}
	for (int i = 0; i < NUM_TECH_LEVEL_FILTER_CHECK_BUTTONS - 1; i++) {
		TechLevelFilters[i].OnButton->Set_Checked(on);
	}
}

// 0x5B6CA0
void ManufacturingInterface::Enable_Filter_Buttons()
{
	bool on = (!Unknown0BAD && CurrentLevel == 3 && FilterRequestCount <= MaxFilterRequests) ? true : false;
	for (int i = 0; i < 10; i++) {
		TechLevelFilters[i].OnButton->Enable(on);
		TechLevelFilters[i].OnButton->Unknown_8C(!on);
	}
}






// 0x5B6D30
void ManufacturingInterface::Unknown_5B6D30()
{
	FAIL_IF(!Client) return;
	FAIL_IF(!Client->As_Space_Client()) return;
	Client->As_Space_Client()->Unknown_74D990(CHAT_TYPE_ERROR_CONTEXT, (char *)"Warning: Exceeded filter request count.  Please wait.", 0);
}

/*
**	Reconstruction notes (MU1, 2026-10-31)
**
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4). Original location:
**	e:\build\beta\G\app\Client\ui_manu.cpp (its __FILE__). Client 0x5AFA00-0x5B6D8E: the manufacturing window
**	ManufacturingInterface (ui_manu.h), over sclient.h's interface base MeshInterfaceClass through its second constructor
**	0x5BB250 (a view and a layer). The constructor's three tables 0xAF2D4C / 0xAF2D40 / 0xAF2D34 are InterfaceMemberClass's
**	three (slots +0x54 0x5AFFC0, +0x58 0x5B0BB0, +0x5C 0x5B10A0, +0x60 0x5B1230, +0x68 0x5B16C0, +0x7C 0x5B0B40).
**
**	The asserts sit on the client's lines (D25): 'State == UI_CLOSED' 138, '!font' 651 (0x5B1AF0, inlined in five
**	callers), the button maker's 1722 / 1725 (0x5B6410), the tech level filters' 1746 / 1755 (0x5B67C0) and 1808
**	(0x5B6A80), '!Client' 1834 and '!Client->As_Space_Client()' 1835 (0x5B6D30, inlined in 0x5B67C0 / 0x5B6A80).
**	The filter buttons' slot +0x2C overrides (0x5B6680, 0x5B6720) are inline in their classes: VC6 emits them, with
**	the implicit destructors (bare jumps to 0x7E7FA0), after 0x5B6410, which makes the buttons.
**	0x5B1C20's G_ASSERT 'list' is line 685. The functions without asserts between them are placed in the client's
**	address order; their lines are free.
**
**	Forms: the four picks at +0xB80 are reset by a loop (VC6 unrolls it into four stores of one register; separate
**	statements or a chained assignment keep -1 in a register across the rows' loop, memset goes through a pointer),
**	while the constructor's are a memset. The tree checks 0x5B3B90 / 0x5B3CA0 call the next level's check (inlined: the
**	level pointer hoisted, the vector indexed again on every pass). 0x5B1AF0 reads the name into a local before the
**	mesh. The formula lists are found through auxdata.h's set find (its UIManuListClass copy out of line is
**	0x5B6DB0); 0x5B3640's first find is written out, its second is 0x5B3580(true) inlined; 0x5B3850 picks the
**	list in an if / else of its own. The player id the packets carry is the space client's
**	+0x1138 (ClientClass::PlayerID).
**
**	The target's texts 0x5B4B10 (lines 1473-1495) and 0x5B5320 (1625-1646) read the money and float fields through
**	aux_roots.h, included on a blank line before them; 0x5B5320's static helpers 0x5B5CD0 (the target's item name,
**	FAIL_IFs 1517-1529, its static 'Unknown Item' string destroyed by 0x5B5FF0) and 0x5B6060 (the Validity's message)
**	are defined before it, and the client emits them after it.
**	The constructor, destructor, slots +0x54 / +0x58 / +0x5C / +0x60 / +0x68, 0x5B2480, 0x5B2BD0,
**	0x5B4680, 0x5B4850, 0x5B4B10, 0x5B5320 and 0x5B67C0 compile but are not exact (see their NOT
**	EXACT notes; most are the client's inline budget: it calls finds, casts or the tree checks out of line where this
**	compile inlines them). The static __int64 0x5AF9D0 initialises is the filter request interval.
*/
template UIManuListClass *Find<UIManuListClass>(DeltaContainer *root, const AuxDataName &name);	// D164: not the client's form; emits auxdata.h's find for the lists out of line (0x5B70C0, which the client's 0x5B16C0 calls) now that 0x5B5320's 'PreviousAttempts' find is 0x5B3580's set find (0x5B6DB0)
template UIManuComponentsClass *Find<UIManuComponentsClass>(DeltaContainer *root, const AuxDataName &name);	// D164: not the client's form; emits auxdata.h's 'ManufactureTarget' find out of line (0x5B7050, which the client's 0x5B5CD0 calls)
template UIManuTechLevelFilterClass *safe_cast<UIManuTechLevelFilterClass>(DeltaItem *);	// D164: emits the filter Cast out of line (0x5B7300, which the client's 0x5B4B10 calls)

// 0x5B0BB0 is exact: retain a 256-byte label buffer, assign the player ID at its packet argument,
// name the font-manager mesh input and copy sort values before their setters. All original callbacks
// and reference-counted temporary lifetimes are preserved.

// 0x5B1230: the current tick is a zero-extended unsigned input carried by DurationClass. Its existing
// assignment layer recovers the retail Validity Cast boundary and this unit's exact 0x5468D0 holder;
// the enclosing handler remains partial. Signed timestamp operations and read timing are preserved.

// 0x5AFA00 is exact with the request timestamp represented by DurationClass. The eight-byte member
// retains its original offset, and the class size, alignment and every own-member offset are unchanged.
// All four ui_manu.h consumers preserve their complete native pair sets.

// 0x5B1230: reuse ui_refinery.cpp's changed-field predicate for ManufactureComponents, preserving
// the sole >1 state test and explicit name/root read order. This recovers the exact 0x5B7210 Cast holder.
// The timestamp store uses the existing DurationClass assignment; the enclosing handler remains partial.
