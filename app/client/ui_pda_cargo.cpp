// Earth & Beyond client (reconstruction): app\client\ui_pda_cargo.cpp, the PDA's cargo window (the client's __FILE__
// 'e:\build\beta\G\app\Client\ui_pda_cargo.cpp', 0x5CF9B0-0x5D1040 by its asserts and its table 0xAF4AD4). Notes at the end.
#define __INTRFACE_MEMBERS	// intrface.h's members (+0x58's list, +0x64's gadgets)
#include <stdio.h>
#include <string>
#include "pdaint.h"			// (before sclient.h: its PDAInterfaceClass)
#include "ui_pda_cargo.h"
#include "sclient.h"
#include "client.h"
#include "option.h"
#include "rendobj.h"
#include "assetmgr.h"
#include "gadget.h"
#include "gadget_list_manager.h"
#include "gd_uimesh.h"
#include "gd_slot_data.h"
#include "gd_inv_slider.h"
#include "ui_combobox.h"
#include "fontdatabase.h"
#include "fontmanager.h"
#include "local_interface_sort.h"
#include "..\packets\pkinventorymove.h"
#include "..\audio\soundlib.h"
#include "..\shared\money.h"
#include "..\shared\auxdata\auxdata.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
void Unknown_496AE0(RenderObjClass *robj, bool make_geometry_unique);	// 0x496AE0 (ro_funcs.cpp, cdecl)  // NAME 3 agree qwen+sonnet [robj, make_geometry_unique 1 neutral]: as eff_o.cpp's
extern FontManagerClass *TheFontManager;	// NAME 3 agree qwen+sonnet; was Unknown_BE67C4: neutral (D10)

// What InterfaceClass's +0x40 points to, as far as this file calls it (as pdaint.cpp declares it)
class LineDisplayClientClass  // NAME 1: neutral (D10)
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();					// +0x18 (as ui_manu.cpp's)  // NAME 2 builder: the FAIL_IF's in ui_manu.cpp
};

// 0xB83820: the buttons, gadgets 13..17 (tooltips from section 'UI_PDA_CARGO'; 'BUTTON03' twice: sort and reverse)
static const char *CargoButtonNames[UIPdaCargoClass::NUM_BUTTONS] = {	// NAME 3 agree qwen+sonnet: neutral (D10)
	"BUTTON01",
	"BUTTON02",
	"BUTTON03",
	"BUTTON03",
	"EXIT"
};

// 0xB83834: the filter's items
static const char *CargoFilterNames[] = {	// NAME 3 agree qwen+sonnet: neutral (D10)
	"All",
	"Beams",
	"Missile Launchers",
	"Projectile Launchers",
	"Ammo",
	"Shields",
	"Reactors",
	"Engines",
	"Devices",
	"Components",
	"Resources",
	"Trade Goods",
	NULL
};

// the dead FilterName.size() (D272, no bytes) sends FilterName("")'s _Eos out of line and inlines the Get_String assignment's, as the client (the vault's 0x656FF0)
// 0x5CF9B0
UIPdaCargoClass::UIPdaCargoClass(SpaceClientClass *client, PDAInterface *pda) :
	UIInvClass(client, 10),
	PDA(pda),
	Slider(NULL),
	SortIndex(0),
	SortReverse(false), FilterName("")
{
	FilterName.size();
	for (int i = 0; i < NUM_BUTTONS; i++) {
		Buttons5[i] = NULL;
	}
	OptionManagerClass *options = OptionManagerClass::Instance; if (options) {
		SortIndex = options->Get_Bool("Inv_Sort_Cargo");
		SortReverse = options->Get_Bool("Inv_Sort_Cargo_Reverse");
		FilterName = options->Get_String("Inv_Filter_Cargo");
	}
	Unknown_BE67BC->Load("fa_pdainv.ini");
}

// 0x5CFCE0
UIPdaCargoClass::~UIPdaCargoClass()
{
	TheFontManager->Remove(InterfaceMesh.Peek());
	Unknown_BE67BC->Unload("fa_pdainv.ini");
	Slider = NULL;
}


















// the button id written i + N at each use (no id local): the client's induction order (slot, name, id)
// 0x5CFE40
void UIPdaCargoClass::Unknown_54()
{
	UIInvClass::Unknown_54();
	InterfaceMesh = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("TSI04A"));
	FAIL_IF(!InterfaceMesh) return;
	TheFontManager->Add(InterfaceMesh.Peek());
	Unknown58.Add_Render_Object(InterfaceMesh.Peek(), NULL);
	bool made = Create_Slots(InterfaceMesh.Peek(), "TSI04A.C%02d", 12);
	SlotDataGadget *first_bttn = made ? Buttons[0] : NULL;






	FAIL_IF(!first_bttn) {
		InterfaceMesh = NULL;
		return;
	}
	int first = ((GadgetClass *)first_bttn)->Unknown0C;
	for (int i = 0; i < NUM_BUTTONS; i++) {

		RenderObjClass *robj = InterfaceMesh->Get_Sub_Object_By_Name(CargoButtonNames[i]);
		Unknown_496AE0(robj, 0);
		if (i + 13 == 15) {
			Buttons5[i] = new ButtonGadgetClass(robj, 5, 3);
		} else if (i + 13 == 16) {
			Buttons5[i] = new ButtonGadgetClass(robj, 0x50, 3);
		} else {
			Buttons5[i] = new ButtonGadgetClass(robj, 0x55, 3);
		}
		GadgetClass::Set_Tooltip(Buttons5[i], "UI_PDA_CARGO", CargoButtonNames[i]);
		Buttons5[i]->Set_Sort_Order(first);
		robj->Release_Ref();
		Unknown64.Unknown_6870E0(Buttons5[i], i + 13, View, 1, 0);
	}

	Filter = Create_NEW(new UIComboBoxClass(this, Client->As_Space_Client(), InterfaceMesh.Peek(), "filter", 0x15, 0x14, 0x19, 0xC, "Combo01"));
	Filter->Set_Parent(this);
	Filter->Unknown_54();
	Filter->Add_Items(CargoFilterNames);
	Filter->Select_By_Text(FilterName.c_str());
	Filter->Hide_Arrow(true);
	Filter->Set_Label("Filter");
	Unknown_62F620(FilterName.c_str());

	FontSys *font = TheFontManager->Get_Style("Vault_inv", InterfaceMesh.Peek());






	G_ASSERT(font);
	Buttons5[0]->Set_Font_Style(font);

	Slider = new GadgetInvSlider(this, NULL);
	Slider->Set_Sort_Order(first);
	Slider->Attach(InterfaceMesh, true, 0);
	Slider->Unknown_66A300(4, 3);
	Unknown64.Unknown_6870E0(Slider, 0x13, View, 1, 0);
	Unknown_62F4D0(InterfaceMesh, 0xFFF);
}




// 0x5D03E0
void UIPdaCargoClass::Activate()
{
	FAIL_IF(!InterfaceMesh) return;
	FAIL_IF(!Get_Client()) return;
	SpaceClientClass *sc = Client->As_Space_Client();
	FAIL_IF(!sc) return;
	if (!Active) {
		InterfaceSortScopeClass scope(this);
		float value = Slider->Get_Value();
		SlotDataInterface::Activate();
		Slider->Set_Value(value, false);
		bool here = View == sc->StarbaseView;
		Buttons5[0]->Enable(here);
		Buttons5[0]->Unknown_8C(!here);
		Buttons5[4]->Enable(true);
		Update_Credits(true);
		Filter->Activate();
		((GadgetListManagerClass *)Client->As_Space_Client()->Unknown1278)->Has_Gadgets(this);
	}
}


// 0x5D05E0
void UIPdaCargoClass::Deactivate()
{
	if (Active) {
		if (OptionManagerClass::Instance) {
			OptionManagerClass::Instance->Save();
		}
		Filter->Deactivate();
		UIInvClass::Deactivate();
	}
}


// 0x5D0620
bool UIPdaCargoClass::Process_Input(int key)
{
	switch (key) {
		case 14:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			PDA->Unknown_695D70(1);
			return(true);
		case 13:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			PDA->Unknown_695D70(3);
			return(true);
		case 15:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Unknown_5D0D20(false);
			Buttons5[2]->Stop_Flashing();
			return(true);
		case 16:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Unknown_5D0D20(true);
			Buttons5[3]->Stop_Flashing();
			return(true);
		case 17:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			PDA->Unknown_695A00(0, true);
			return(true);
		case 20:
			SoundLibrary::Play_2D_Sound("TextClick03.wav", 2);
			return(true);
		case 21:
			break;
		default:
			return(UIInvClass::Process_Input(key));
	}
	SoundLibrary::Play_2D_Sound("TextClick03.wav", 2);
	FilterName = Filter->Get_Selected_Text();
	if (FilterName.size() != 0) {
		StringOptionStruct *option = OptionManagerClass::Instance->Find_String("Inv_Filter_Cargo");
		if (option) {
			option->Value = FilterName.c_str();
		}
		Unknown_62F620(FilterName.c_str());
		Unknown_B0();
	}
	return(true);
}



// 0x5D09B0
void UIPdaCargoClass::Unknown_60()
{
	Update_Credits(false);
	Filter->Unknown_60();
	UIInvClass::Unknown_60();
}


// 0x5D09E0
void UIPdaCargoClass::Unknown_7C(UIViewClass *view, bool arg)
{
	if (View != view) {
		UIInvClass::Unknown_7C(view, arg);
		if (Filter) {
			Filter->Unknown_7C(view, arg);
		}
	}
}


// 0x5D0A20
void UIPdaCargoClass::Unknown_5D0A20(bool on)
{
	ClickSelects = on;
}

template<class C> inline C *Cargo_Find_Valid(DeltaContainer *root, const char *str) { AuxDataName n(str); C *t = Unknown_Find_Field<C>(root, n); return (t && t->Unknown70) ? t : NULL; } template<class C> inline C *Cargo_Find_Valid_Outer(DeltaContainer *root, const char *str) { return Cargo_Find_Valid<C>(root, str); } template<class C> inline C *Cargo_Find_Changed(DeltaContainer *root, const char *str) { AuxDataName n(str); C *t = Unknown_Find_Field<C>(root, n); return (t && t->Unknown70 > 1) ? t : NULL; } // NAME 1: neutral; two lookup layers as ui_attrb_skills.cpp 0x54A640
// 0x5D0A50
void UIPdaCargoClass::Update_Credits(bool all)
{
	DeltaContainer *aux = (DeltaContainer *)Client->As_Space_Client()->AuxData;
	MoneyClass money;
	DeltaTemplateClass<MoneyClass> *field;
	if (all) {
		field = Cargo_Find_Valid_Outer<DeltaTemplateClass<MoneyClass> >(aux, "Money");
	} else {
		field = Cargo_Find_Changed<DeltaTemplateClass<MoneyClass> >(aux, "Money");
	}
	if (!all && !field) return;
	if (field) money = field->Value;
	FontSys *font = TheFontManager->Get_Style("Credits", InterfaceMesh.Peek());
	if (font) {
		std::string text = "Credits: ";
		text += money.Amount_As_Text(true);
		font->Change_Text(text.c_str(), 0);
	}
}

// the client's format strings 'Inv_Sort%d_Name' / _primary / _secondary / _tertiary (0xB83A7C, 0xB83A64, 0xB83A48, 0xB83A30)
// 0x5D0D20
void UIPdaCargoClass::Unknown_5D0D20(bool reverse)
{
	OptionManagerClass *options = OptionManagerClass::Instance;
	if (options) {
		if (reverse) {
			SortReverse = !SortReverse;
		} else {
			SortIndex = (SortIndex + 1) % 3;
		}
		char buffer[0x40];
		_snprintf(buffer, sizeof(buffer), "Inv_Sort%d_Name", SortIndex);
		std::string sort_name = options->Get_String(buffer);
		_snprintf(buffer, sizeof(buffer), "Inv_Sort%d_primary", SortIndex);
		int sort1 = options->Get_Int(buffer);
		_snprintf(buffer, sizeof(buffer), "Inv_Sort%d_secondary", SortIndex);
		int sort2 = options->Get_Int(buffer);
		_snprintf(buffer, sizeof(buffer), "Inv_Sort%d_tertiary", SortIndex);
		int sort3 = options->Get_Int(buffer);
		if (SortReverse) {
			_snprintf(buffer, sizeof(buffer), "Reverse Sorting Cargo by %s", sort_name.c_str());
		} else {
			_snprintf(buffer, sizeof(buffer), "Sorting Cargo by %s", sort_name.c_str());
		}
		Client->As_Space_Client()->Unknown_74D990(0, buffer, 0);
		((ClientClass *)Client)->Send_Packet(&InvSortPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), (InventoryEnum)1, sort1, sort2, sort3, SortReverse));
		if (reverse) {
			BoolOptionStruct *option = options->Find_Bool("Inv_Sort_Cargo_Reverse");
			if (option) {
				option->Value = SortReverse;
			}
		} else {
			IntOptionStruct *option = options->Find_Int("Inv_Sort_Cargo");
			if (option) {
				option->Value = SortIndex;
			}
		}
	}
}

/*
**	Reconstruction notes (PW1, 2026-11-09)
**
**	Every function here is functional from Ghidra's pseudocode (D64), none matched yet but 0x5D0D20 (BS3 2026-11-16: ui_vault.cpp 0x657DA0's form, the client's format strings); the asserts' lines (118, 129,
**	167, 184, 185, 187) are not laid out. The constructor reads 'Inv_Sort_Cargo' through Get_Bool (0x414FB0, its result
**	masked to a byte) though 0x5D0D20 keeps it as an index 0..2 and writes it back through Find_Int: the client's.
**	The filter is the combo box's second constructor 0x5789E0 (ui_combobox.cpp, not rebuilt: the POC's stand-in) and
**	the slider gd_inv_slider.cpp's 0x669FB0 (not rebuilt: the POC's stand-in).
*/
