// Earth & Beyond client (reconstruction): app\client\ui_vault.h, the PDA's vault window (the client's ui_vault.cpp per
// its asserts, 'e:\build\beta\G\app\Client\ui_vault.cpp' at 0xB8C3B0; this header's name is provisional, NAME 1, D137).
// Laid out from the constructor 0x656FF0, the destructor 0x6572F0 and the set-up 0x657430 (O15, 2026-11-13).
#ifndef UI_VAULT_H  // NAME 1 [ui_vault.h]: provisional header name for ui_vault.cpp
#define UI_VAULT_H

#include <string>
#include "ui_inv.h"		// InventoryInterface, ui_inv.cpp's inventory window base
#include "..\..\wwlib\ref_ptr.h"

class SpaceClientClass;
class RenderObjClass;
class UIMeshBttnClass;		// gd_uimesh.h's buttons
class ComboboxInterface;			// ui_combobox.h's combo box (the filter)

// The vault window (0xFC bytes, tables 0xAF92F0 (53 slots) / 0xAF92E4 / 0xAF92D8; pdaint.cpp's set-up 0x693230 makes it:
// the key 'Vault', the PDA's window 3): the 'VAULT00' mesh, 36 slots 'VAULT00.C%02d', three buttons, the filter combo
// box and a slider; the sort and the filter in the options 'Inv_Sort_Vault', 'Inv_Sort_Vault_Reverse', 'Inv_Filter_Vault'
class VaultInterface : public InventoryInterface  // NAME 5 thunk C: binary.md 5.11
{
public:
	enum { NUM_BUTTONS = 3 };							// NAME 1: the set-up's loop over 0xB8C2EC (gadgets 37..39)
	VaultInterface(SpaceClientClass *client);						// 0x656FF0 (the kind 17; deleting 0x6572C0)  // NAME 3 agree qwen+sonnet [client 3 agree]: what the PDA passes
	virtual ~VaultInterface();							// 0x6572F0	// NAME 5 thunk C
	virtual void One_Time();							// +0x54 0x657430 (FAIL_IFs '!InterfaceMesh' l.115, '!first_bttn' l.126)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x657970 (FAIL_IF '!InterfaceMesh' l.176)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x6579F0 (the options saved, the combo's, the base's)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x657A30 (every frame: the combo's, the base's)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x657AA0 (the buttons 37..39, the filter 42 / 43)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x657A60 (the base's and the combo's onto a new view)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Change_Sort(bool reverse);					// 0x657DA0 (the next sort, or the order reversed: 'Inv_Sort_%d_Name', the INVENTORY_SORT packet)  // NAME 3 agree qwen+sonnet [reverse 3 agree]; was Unknown_657DA0: what it toggles

	RefCountPtr<RenderObjClass> InterfaceMesh;			// +0xD0 ('VAULT00'; FAIL_IF '!InterfaceMesh')  // NAME 5 assert: ui_vault.cpp l.115
	UIMeshBttnClass *Buttons3[NUM_BUTTONS];			// +0xD4 ('EXIT', 'BUTTON01' sort, 'BUTTON01' reverse)  // NAME 1: neutral (the base has Buttons)
	RefCountPtr<ComboboxInterface> Filter;				// +0xE0 ('filter', 'Combo01'; the items 0xB8C2F8)  // NAME 2: its sub-object's name
	int SortIndex;										// +0xE4 (0..2: 'Inv_Sort_%d_Name'; the option 'Inv_Sort_Vault')  // NAME 2: what it holds
	bool SortReverse;									// +0xE8 (the option 'Inv_Sort_Vault_Reverse')  // NAME 3 agree qwen+sonnet: the option's
	std::string FilterName;								// +0xEC (the option 'Inv_Filter_Vault')  // NAME 2: the option's
};

#endif // UI_VAULT_H
