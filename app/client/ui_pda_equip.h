// Earth & Beyond client (reconstruction): app\client\ui_pda_equip.h, the PDA's equipment window (the client's
// ui_pda_equip.cpp per its asserts, 'e:\build\beta\G\app\Client\ui_pda_equip.cpp' at 0xB83B00; this header's name is
// provisional, NAME 1, D137). Laid out from the constructor 0x5D10C0, the destructor 0x5D1A00 and the set-up 0x5D1250
// (PW1, 2026-11-09).
#ifndef UI_PDA_EQUIP_H  // NAME 1 [ui_pda_equip.h]: provisional header name for ui_pda_equip.cpp
#define UI_PDA_EQUIP_H

#include <vector>
#include <string>
#include "ui_inv.h"		// InventoryInterface, ui_inv.cpp's inventory window base
#include "pip_scene.h"	// PipSceneClass, the ship's PIP's base
#include "gadget.h"
#include "gd_ship_equip_pip.h"	// GadgetShipEquipPipClass, the ship's PIP's gadget
#include "..\..\wwlib\ref_ptr.h"

class SpaceClientClass;
class RenderObjClass;
class UIMeshBttnClass;		// gd_uimesh.h's buttons

// The ship's PIP on the window: ship_equip_pip.h's (the PIP's gadget is gd_ship_equip_pip.h's)
class ShipEquipPipClass;

// The ship's statistics on the window: ship_stats_display.h's
class ShipStatsDisplayClass;

// One mount of the ship on the window (0x10 bytes; 0x5D2C50 news it from an 'Inventory.Mounts' element)
struct UnknownMountSlotStruct	// NAME 1: neutral (D10)
{
	int Type;											// +0x00 (the element's I00: 4 shield, 0x80 power, 0x40 engine, 0x1C022 a weapon's bits)  // NAME 2: what 0x5D2210 tests
	int Unknown04;										// +0x04 (the element's I08)  // NAME 1: neutral (D10)
	int Unknown08;										// +0x08 (the element's I04)  // NAME 1: neutral (D10)
	int Index;											// +0x0C (the element's index: the slot)  // NAME 2: what it holds
	UnknownMountSlotStruct() { memset(this, 0, sizeof(*this)); }	// (0x5D2C50 zeroes the four after its new: test, then four stores through a copy of the pointer, not an initialiser list's form)
};

// The equipment window (0x154 bytes, tables 0xAF4C74 / 0xAF4C68 / 0xAF4C5C; pdaint.cpp's set-up 0x693230 makes it: the key
// 'Equipment', the PDA's window 1): the 'tsi07a' mesh, six weapon, six device and three component slots, the stats panel,
// the ship's PIP and its name
class PDAEquipInterface : public InventoryInterface  // NAME 5 thunk confirmed; was UIPdaEquipClass: 9 of 12 slots land, chance 1.6e-21 over 58,690 (NS 2026-12-04)
{
public:
	enum { NUM_WEAPONS = 6, NUM_DEVICES = 6, NUM_COMPONENTS = 3, NUM_FRAMES = 15 };	// NAME 3 agree qwen+sonnet [NUM_FRAMES, NUM_WEAPONS 1 neutral, NUM_DEVICES 1 neutral, NUM_COMPONENTS 1 neutral]: the set-up's loops ('w%02d', 's%02d', 'c%02d')
	enum { LAST_WEAPON_SLOT = 5, FIRST_SYSTEM_SLOT = 6, LAST_SYSTEM_SLOT = 11, SHIELD_SLOT = 12, POWER_SLOT = 13, ENGINE_SLOT = 14 };	// NAME 2 builder: the asserts' (the last three: 0x5D2850's names)
	PDAEquipInterface(SpaceClientClass *client);					// 0x5D10C0 (the kind 11; deleting 0x5D1220)  // NAME 3 agree qwen+sonnet [client 3 agree]: what the PDA passes
	virtual ~PDAEquipInterface();							// 0x5D1A00  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5D1250 (FAIL_IF '!InterfaceMesh' l.110)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x5D1CA0 (FAIL_IF '!InterfaceMesh' l.221, G_ASSERT 'attach' l.235)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5D20E0 (FAIL_IF '!InterfaceMesh' l.260)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5D2150 (every frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x5D2180 (FAIL_IF '!InterfaceMesh' l.277: 16 the stats, 17 exit)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// +0x7C 0x5D1C60 (the base's, the ship's attach point)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	virtual void Unknown_A4(std::string &name, int index, int bttn_idx);	// +0xA4 0x5D2850 (G_ASSERT l.417: 'WEAPON_SLOT', 'SYSTEM_SLOT' and '_%d', 'ENGINE_SLOT', 'POWER_SLOT', 'SHIELD_SLOT')  // NAME 2 builder [bttn_idx]: the assert's; NAME 1 [name, index]: the base's
	virtual void Unknown_B0();							// +0xB0 0x5D2210 (FAIL_IFs l.298, 340, 344, 363, 367, 373, 386: the mounts onto the buttons, the future slots)
	void Unknown_5D2B90();								// 0x5D2B90 (the ship's model into the PIP)
	void Load_Mounts();								// 0x5D2C50 (FAIL_IF '!Get_Client()' l.451: Mounts from 'Inventory.Mounts')	// NAME 3 agree qwen+sonnet; was Unknown_5D2C50
	void Clear_Mounts();								// 0x5D2EB0 (Mounts deleted and emptied; no caller: inlined into 0x5D1A00 and 0x5D2C50)	// NAME 3 agree qwen+sonnet; was Unknown_5D2EB0
	// (Get_Client: InterfaceMemberClass's inline; the FAIL_IF '!Get_Client()')

	RefCountPtr<RenderObjClass> InterfaceMesh;			// +0xD0 ('tsi07a'; FAIL_IF '!InterfaceMesh')  // NAME 5 assert: ui_pda_equip.cpp l.110
	ShipEquipPipClass *ShipPip;						// +0xD4 (the ship's PIP)  // NAME 3 agree qwen+sonnet: what it shows
	std::vector<UnknownMountSlotStruct *> Mounts;		// +0xD8 (0x5D2C50: one per 'Inventory.Mounts' element)  // NAME 3 agree qwen+sonnet: what it holds
	RefCountPtr<RenderObjClass> SlotFrames[NUM_FRAMES];		// +0xE8 ('w%02df' 0..5, 's%02df' 6..11, 'c%02df' 12..14: shown with a mount)  // NAME 3 agree qwen+sonnet; was Frames: what they are
	int Unknown124;									// +0x124 (zeroed)  // NAME 1: neutral (D10)
	int Unknown128;									// +0x128 (zeroed)  // NAME 1: neutral (D10)
	int Unknown12C;									// +0x12C (zeroed)  // NAME 1: neutral (D10)
	int Unknown130;									// +0x130 (zeroed)  // NAME 1: neutral (D10)
	int Unknown134;									// +0x134 (zeroed)  // NAME 1: neutral (D10)
	int Unknown138;									// +0x138 (zeroed)  // NAME 1: neutral (D10)
	int Unknown13C;									// +0x13C (zeroed)  // NAME 1: neutral (D10)
	int Unknown140;									// +0x140 (zeroed)  // NAME 1: neutral (D10)
	int Unknown144;									// +0x144 (zeroed)  // NAME 1: neutral (D10)
	RefCountPtr<RenderObjClass> Unknown148;				// +0x148  // NAME 1: neutral (D10)
	ShipStatsDisplayClass *StatsDisplay;							// +0x14C (the 'STATS_PANEL')  // NAME 3 agree qwen+sonnet; was Stats: its tooltip's
	UIMeshBttnClass *Exit;							// +0x150 ('exit', gadget 17)  // NAME 2: its sub-object's name
};

#endif // UI_PDA_EQUIP_H
