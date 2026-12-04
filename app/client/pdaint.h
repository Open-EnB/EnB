// Earth & Beyond client (reconstruction): app\client\pdaint.h, the PDA (the client's pdaint.cpp per its asserts,
// 'e:\build\beta\G\app\Client\pdaint.cpp'; this header's name is provisional, NAME 1). Laid out from the constructor
// 0x693140, the destructor 0x693950 and the set-up 0x693230 (PD1, 2026-11-08).
//
// The one declaration of the class (run 2026-11-29, I8): sclient.h includes this header at its end, in place of the
// stand-in view it held for the files that only call the PDA.
#ifndef PDAINT_H  // NAME 1 [pdaint.h]: provisional header name for pdaint.cpp
#define PDAINT_H

#include "intrface.h"
#include "ui_inv.h"			// InventoryInterface, the base of the cargo, equipment and vault windows
#include "ui_pda_cargo.h"	// PDACargoInterface, the cargo window (window 0)
#include "ui_pda_equip.h"	// PDAEquipInterface, the equipment window (window 1)
#include "ui_vault.h"		// VaultInterface, the vault window (window 3)
#include "..\..\wwlib\ref_ptr.h"

class SpaceClientClass;
class RenderObjClass;		// ww3d2's
class ButtonGadgetClass;	// gd_uimesh.h's
class ControlKeysManager;	// control_keys_manager.h's
class CharacterInfoInterface;			// ui_cinfo.h's character window (0x5734D0)
class StarmapInterface;		// ui_starmap.h's star map window (0x7C63D0)
class PingInterface;			// ui_ping.h's ping window (0x5D7630)

class ExperienceBarsClass;	// ui_experience.h's experience bars (0x58C450)

















// pdaint.cpp's PDA (SpaceClientClass +0x1284; Init news it, 0xC0 bytes; tables 0xAFD148 / 0xAFD13C / 0xAFD130): the 'TSI14A'
// mesh with four buttons, and its windows 0 cargo, 1 equipment, 2 character, 3 vault, 4 star map (0x6956C0), the ping
// window and the experience display
class PDAInterface : public InterfaceMemberClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	enum { NUM_BUTTONS = 4 };							// NAME 3 agree qwen+sonnet: the set-up's loop over 0xB90A38
	PDAInterface(SpaceClientClass *client);					// 0x693140  // NAME 3 agree qwen+sonnet [client]: neutral
	virtual ~PDAInterface();						// 0x693950 (deleting 0x693200)
	virtual void One_Time();							// +0x54 0x693230 (the mesh, the windows, the buttons)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x694AD0 (the base's)	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x694AF0 (the base's when Active)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x693CA0 (every frame: the experience, the window asked for)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x693E70 (buttons 1..4, keys 6..13)  // NAME 5 thunk [key 3 agree]: InterfaceMemberClass's / thunk order probable, binary.md 5.11
	virtual void Add_Keys(ControlKeysManager *manager);	// +0x70 0x694BE0 (FAIL_IF '!manager')  // NAME 3 agree qwen+sonnet [manager 2 builder]; was Unknown_70: the FAIL_IF's
	virtual void Remove_Control_Keys(ControlKeysManager *manager);	// +0x74 0x695110 (FAIL_IF '!manager')	// NAME 5 thunk confirmed [manager 2]; was Set_Control_Keys: override of the slot the rows name (0x405862, 0x40816B, 0x40B0F5); thunk order probable, binary.md 5.11
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x694B10 (the windows onto the view)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	RefCountPtr<InventoryInterface> Unknown_695630();	// 0x695630 (the cargo window when Active; the base type: ui_trade.cpp destroys it with RefCountPtr<InventoryInterface>'s 0x653C00, not the cargo type's 0x6960D0)  // provisional (F1)  // NAME 1 neutral
	RefCountPtr<InventoryInterface> Unknown_695680();	// 0x695680 (the cargo window)  // NAME 1 neutral
	RefCountPtr<InterfaceMemberClass> Unknown_6956C0(int index);	// 0x6956C0 (G_ASSERT 'false' past 4)  // NAME 1 neutral [index 1]: neutral
	bool Open_Window(int index);						// 0x695780 (asks for window 'index', the others closed)  // NAME 3 agree qwen+sonnet [index 1 neutral]; was Unknown_695780: neutral
	bool Unknown_695A00(int index, bool arg);			// 0x695A00 (closes window 'index')  // NAME 1 [index, arg]: neutral
	bool Unknown_695C50(int index);						// 0x695C50 (window 'index' is Active)  // NAME 1 [index]: neutral
	bool Unknown_695CE0();								// 0x695CE0 (any window Active or asked for)
	bool Unknown_695D70(int index);						// 0x695D70 (toggles window 'index')  // NAME 1 [index]: neutral
	void Unknown_695DC0(bool on);						// 0x695DC0 (the cargo window's 0x5D0A20, then open or close it)  // NAME 3 agree qwen+sonnet [on]: neutral
	void Unknown_695E10(int type, int *num_items, int *num_slots);	// 0x695E10 (the three inventories' sums)  // NAME 2 builder [num_items, num_slots]: the FAIL_IFs'; NAME 1 [type]: neutral
	void Unknown_695F40();								// 0x695F40 (SpaceClientClass 0x742530, ui_chat_panel.cpp, on every change of view: all closed)
	void Unknown_695FE0(bool on);						// 0x695FE0 (+0xBC; the starbase view's 0x69CDE0 passes true)  // NAME 3 agree qwen+sonnet [on]: neutral
	RefCountPtr<CharacterInfoInterface> Get_Character();	// 0x6384D0 (inline in ui_starbase.cpp, out of line after StarbaseInterface::Update_Render)  // NAME 3 agree qwen+sonnet: its member's
	// (Get_Client: InterfaceMemberClass's inline; the FAIL_IFs '!Get_Client()')

	ButtonGadgetClass *Buttons[NUM_BUTTONS];			// +0x84 ('MAP_BUT', 'CHARACTER_BUT', 'SHIP_BUT', 'OPTIONS_BUT': gadgets 1..4)  // NAME 3 agree qwen+sonnet: neutral
	RefCountPtr<RenderObjClass> InterfaceMesh;			// +0x94 ('TSI14A')  // NAME 3 agree qwen+sonnet: as ui_starmap.h's
	RefCountPtr<PDAEquipInterface> Equipment;			// +0x98 (window 1)  // NAME 3 agree qwen+sonnet: its key's
	RefCountPtr<PDACargoInterface> Cargo;				// +0x9C (window 0)  // NAME 3 agree qwen+sonnet: its key's
	RefCountPtr<VaultInterface> Vault;				// +0xA0 (window 3)  // NAME 3 agree qwen+sonnet: its key's
	RefCountPtr<CharacterInfoInterface> Character;				// +0xA4 (window 2)  // NAME 3 agree qwen+sonnet: its key's
	RefCountPtr<StarmapInterface> Starmap;				// +0xA8 (window 4; the main view's 0x512A00 calls its 0x7C8DB0)  // NAME 3 agree qwen+sonnet: its class's
	RefCountPtr<InterfaceMemberClass> OpenedCargoInterface;	// +0xAC (the equipment or vault window opened with the cargo window)  // NAME 2 builder: the assert's
	RefCountPtr<InterfaceMemberClass> PendingWindow;				// +0xB0 (the window asked for: Active on the next frame without a bridge request)	// NAME 3 agree qwen+sonnet; was UnknownB0
	ExperienceBarsClass *Experience;						// +0xB4 (0x58C450)  // NAME 3 agree qwen+sonnet: its file's
	RefCountPtr<PingInterface> Ping;						// +0xB8 (the key 'Toggle Ping')  // NAME 2: its key's
	bool UnknownBC;										// +0xBC (the keys taken; the constructor: true)
};

#endif // PDAINT_H
