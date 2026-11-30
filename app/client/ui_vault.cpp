// Earth & Beyond client (reconstruction): app\client\ui_vault.cpp, the PDA's vault window (the client's __FILE__
// 'e:\build\beta\G\app\Client\ui_vault.cpp', 0x656FF0-0x6580B0 by its asserts and its table 0xAF92F0). Notes at the end.
#define __INTRFACE_MEMBERS	// intrface.h's members (+0x58's list, +0x64's gadgets)
#include <stdio.h>
#include <string>
#include "ui_vault.h"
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
#include "..\packets\pkinventorymove.h"
#include "..\audio\soundlib.h"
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

// 0xB8C2EC: the buttons, gadgets 37..39 (tooltips from section 'UI_VAULT'; 'BUTTON01' twice: sort and reverse)
static const char *VaultButtonNames[UIVaultClass::NUM_BUTTONS] = {	// NAME 3 agree qwen+sonnet: neutral (D10)
	"EXIT",
	"BUTTON01",
	"BUTTON01"
};

// 0xB8C2F8: the filter's items (the cargo window's list)
static const char *VaultFilterNames[] = {	// NAME 3 agree qwen+sonnet: neutral (D10)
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

// the dead FilterName.size() (D272, no bytes) sends FilterName("")'s _Eos out of line and inlines the Get_String assignment's, as the client
// 0x656FF0
UIVaultClass::UIVaultClass(SpaceClientClass *client) :
	UIInvClass(client, 17),
	SortIndex(0),
	SortReverse(false), FilterName("")
{
	FilterName.size();
	for (int i = 0; i < NUM_BUTTONS; i++) {
		Buttons3[i] = NULL;
	}
	OptionManagerClass *options = OptionManagerClass::Instance; if (options) {
		SortIndex = options->Get_Bool("Inv_Sort_Vault");
		SortReverse = options->Get_Bool("Inv_Sort_Vault_Reverse");
		FilterName = options->Get_String("Inv_Filter_Vault");
	}
	Unknown_BE67BC->Load("fa_vault00a.ini");
}

// 0x6572F0
UIVaultClass::~UIVaultClass()
{
	TheFontManager->Remove(InterfaceMesh.Peek());
	Unknown_BE67BC->Unload("fa_vault00a.ini");
}
























// the button id written i + N at each use (no id local): the client's induction order (slot, name, id)
// 0x657430
void UIVaultClass::Unknown_54()
{
	UIInvClass::Unknown_54();
	InterfaceMesh = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("VAULT00"));
	FAIL_IF(!InterfaceMesh) return;
	TheFontManager->Add(InterfaceMesh.Peek());
	Unknown58.Add_Render_Object(InterfaceMesh.Peek(), NULL);
	bool made = Create_Slots(InterfaceMesh.Peek(), "VAULT00.C%02d", 36);
	SlotDataGadget *first_bttn = made ? Buttons[0] : NULL;






	FAIL_IF(!first_bttn) {
		InterfaceMesh = NULL;
		return;
	}
	int first = ((GadgetClass *)first_bttn)->Unknown0C;
	for (int i = 0; i < NUM_BUTTONS; i++) {

		RenderObjClass *robj = InterfaceMesh->Get_Sub_Object_By_Name(VaultButtonNames[i]);
		Unknown_496AE0(robj, 0);
		if (i + 37 == 38) {
			Buttons3[i] = new ButtonGadgetClass(robj, 5, 3);
		} else if (i + 37 == 39) {
			Buttons3[i] = new ButtonGadgetClass(robj, 0x50, 3);
		} else {
			Buttons3[i] = new ButtonGadgetClass(robj, 0x55, 3);
		}
		GadgetClass::Set_Tooltip(Buttons3[i], "UI_VAULT", VaultButtonNames[i]);
		Buttons3[i]->Set_Sort_Order(first);
		robj->Release_Ref();
		Unknown64.Unknown_6870E0(Buttons3[i], i + 37, View, 1, 0);
	}
	Filter = Create_NEW(new UIComboBoxClass(this, Client->As_Space_Client(), InterfaceMesh.Peek(), "filter", 0x2B, 0x2A, 0x19, 0xC, "Combo01"));
	Filter->Set_Parent(this);
	Filter->Unknown_54();
	Filter->Add_Items(VaultFilterNames);
	Filter->Select_By_Text(FilterName.c_str());
	Filter->Hide_Arrow(true);
	Filter->Set_Label("Filter");
	Unknown_62F620(FilterName.c_str());
	GadgetInvSlider *slider = new GadgetInvSlider(this, NULL);
	slider->Set_Sort_Order(first);
	slider->Attach(InterfaceMesh, false, 0);
	slider->Unknown_66A300(6, 6);
	Unknown64.Unknown_6870E0(slider, 0x29, View, 1, 0);
	Unknown_62F4D0(InterfaceMesh, 0xFFF);
}











// 0x657970
void UIVaultClass::Activate()
{
	FAIL_IF(!InterfaceMesh) return;
	if (!Active) {
		UIInvClass::Activate();
		Filter->Activate();
		((GadgetListManagerClass *)Client->As_Space_Client()->Unknown1278)->Has_Gadgets(this);
	}
}

// 0x6579F0
void UIVaultClass::Deactivate()
{
	if (Active) {
		if (OptionManagerClass::Instance) {
			OptionManagerClass::Instance->Save();
		}
		Filter->Deactivate();
		UIInvClass::Deactivate();
	}
}

// 0x657A30
void UIVaultClass::Unknown_60()
{
	Filter->Unknown_60();
	UIInvClass::Unknown_60();
}

// 0x657A60
void UIVaultClass::Unknown_7C(UIViewClass *view, bool arg)
{
	if (View != view) {
		UIInvClass::Unknown_7C(view, arg);
		if (Filter) {
			Filter->Unknown_7C(view, arg);
		}
	}
}

// the filter's tail nested in the non-empty test: one shared exit, the client's late ebx / ebp / edi pushes
// 0x657AA0
bool UIVaultClass::Process_Input(int key)
{
	switch (key) {
		case 37:
			Deactivate();
			return(true);
		case 38:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Change_Sort(false);
			Buttons3[1]->Stop_Flashing();
			return(true);
		case 39:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			Change_Sort(true);
			Buttons3[2]->Stop_Flashing();
			return(true);
		case 42:
			SoundLibrary::Play_2D_Sound("TextClick03.wav", 2);
			return(true);
		case 43:
			break;
		default:
			return(UIInvClass::Process_Input(key));
	}
	SoundLibrary::Play_2D_Sound("TextClick03.wav", 2);
	FilterName = Filter->Get_Selected_Text();
	if (FilterName.size() != 0) {
		StringOptionStruct *option = OptionManagerClass::Instance->Find_String("Inv_Filter_Vault");
		if (option) {
			option->Value = FilterName.c_str();
		}
		Unknown_62F620(FilterName.c_str());
		Unknown_B0();
	}
	return(true);
}


// the client's format strings 'Inv_Sort%d_Name' / _primary / _secondary / _tertiary (0xB83A7C, 0xB83A64, 0xB83A48, 0xB83A30)
// 0x657DA0
void UIVaultClass::Change_Sort(bool reverse)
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
			_snprintf(buffer, sizeof(buffer), "Reverse Sorting Vault by %s", sort_name.c_str());
		} else {
			_snprintf(buffer, sizeof(buffer), "Sorting Vault by %s", sort_name.c_str());
		}
		Client->As_Space_Client()->Unknown_74D990(0, buffer, 0);
		((ClientClass *)Client)->Send_Packet(&InvSortPacketClass(((ClientClass *)Client)->Get_Avatar_ID(), (InventoryEnum)3, sort1, sort2, sort3, SortReverse));
		if (reverse) {
			BoolOptionStruct *option = options->Find_Bool("Inv_Sort_Vault_Reverse");
			if (option) {
				option->Value = SortReverse;
			}
		} else {
			IntOptionStruct *option = options->Find_Int("Inv_Sort_Vault");
			if (option) {
				option->Value = SortIndex;
			}
		}
	}
}

/*
**	Reconstruction notes (O15, 2026-11-13)
**
**	The window: ui_treem.cpp's statics end at 0x656F30 (its atexit), the this-adjusting thunks 0x656FD0 / 0x656FE0
**	go to ui_treem.cpp's 0x654D80; this file runs from the constructor 0x656FF0 to the thunks 0x658090 / 0x6580A0 of
**	its own deleting destructor 0x6572C0 (the second and third tables), and ui_verb.cpp's constructor 0x6580B0 opens
**	the next object. The cargo window's sibling (ui_pda_cargo.cpp): the same members from +0xD0 without the PDA, three
**	buttons, a slider made and handed to the gadget list without a member.
**	The constructor: a dead FilterName.size() at the body's top swaps which string site calls _Eos (D272; 22 -> 0 masked,
**	2026-11-24; the cargo window's 0x5CF9B0 has the same swap). Not exact (attempts.csv): Unknown_54's
**	button loop bumps its two pointers in the other order (as 0x5CFE40). Unknown_68's late pushes (shrink-wrapping) came
**	with the filter's tail nested in `if (FilterName.size() != 0)` (an early return there pushed them at entry);
**	0x657DA0 loads the packet's arguments in another order (Client first in the client's).
*/
