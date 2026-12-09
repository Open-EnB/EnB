// Earth & Beyond client (reconstruction): app\client\pdaint.cpp, the PDA at the lower left of the space view (the
// client's __FILE__ 'e:\build\beta\G\app\Client\pdaint.cpp', 0x693140-0x69602F by its asserts and its table 0xAFD148).
// Notes at the end.

#include "pdaint.h"
#include <string>
#include "sclient.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "gd_uiback.h"		// UIBackGadget (0x674260)
#include "rendobj.h"
#include "assetmgr.h"
#include "control_keys_manager.h"
#include "ui_chat_panel.h"
#include "ui_cinfo.h"
#include "ui_starmap.h"
#include "ui_ping.h"
#include "..\audio\soundlib.h"
#include "..\..\wwaudio\AudibleSound.h"
#include "..\shared\g_assert.h"
#include "ui_experience.h"	// ExperienceBarsClass (+0xB4)
#include "..\shared\ro_funcs.h"	// Unknown_496AE0 (ro_funcs.cpp)
#include "..\shared\auth_product.h"












#include "bridge_int.h"	// BridgeInterface (SClient +0x128C)










// 0xB90A38: the mesh's buttons, gadgets 1..4 (tooltips from section 'UI_CPIT')
static const char *PDAButtonNames[PDAInterface::NUM_BUTTONS] = {	// NAME 3 agree qwen+sonnet: neutral (D10)
	"MAP_BUT",
	"CHARACTER_BUT",
	"SHIP_BUT",
	"OPTIONS_BUT"
};

// 0x693140
PDAInterface::PDAInterface(SpaceClientClass *client) :
	InterfaceMemberClass(client),
	Experience(NULL),
	UnknownBC(true)
{
	for (int i = 0; i < NUM_BUTTONS; i++) {
		Buttons[i] = NULL;
	}
}

// 0x693230
void PDAInterface::One_Time()
{
	InterfaceMesh = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("TSI14A"));
	Unknown58.Add_Render_Object(InterfaceMesh.Peek(), NULL);

	SpaceClientClass *client = Get_Client()->As_Space_Client();	// NAME 3 agree qwen+sonnet
	Equipment = Create_NEW(new PDAEquipInterface(client));
	Equipment->One_Time();
	Cargo = Create_NEW(new PDACargoInterface(client, this));
	Cargo->One_Time();
	Vault = Create_NEW(new VaultInterface(Get_Client()->As_Space_Client()));
	Vault->One_Time();
	Character = Create_NEW(new CharacterInfoInterface(client));
	Character->One_Time();
	Ping = Create_NEW(new PingInterface(Get_Client()->As_Space_Client()));
	Ping->One_Time();
	Starmap = Create_NEW(new StarmapInterface(client));
	Starmap->One_Time();

	for (int i = 0; i < NUM_BUTTONS; i++) {
		RenderObjClass *robj = InterfaceMesh->Get_Sub_Object_By_Name(PDAButtonNames[i]);
		Unknown_496AE0(robj, 0);
		Buttons[i] = new UIMeshBttnClass(robj, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		robj->Release_Ref();
		Unknown64.Unknown_6870E0(Buttons[i], i + 1, NULL, 1, 0);
		GadgetClass::Set_Tooltip(Buttons[i], "UI_CPIT", PDAButtonNames[i]);
	}

	Unknown64.Unknown_6870E0(new UIBackGadget(InterfaceMesh), 0xE, View, 1, 0);
	Experience = new ExperienceDisplayClass(InterfaceMesh.Peek(), this);
	Initialize();
}




// 0x693950
PDAInterface::~PDAInterface()
{
	if (InterfaceMesh) {
		Unknown58.Unknown_686DD0(InterfaceMesh.Peek());
	}
	if (Experience) {
		Experience->Remove_Bars();
		delete Experience;
		Experience = NULL;
	}
	Equipment = NULL;
	Cargo = NULL;
	Vault = NULL;
	Character = NULL;
	Starmap = NULL;
	Ping = NULL;
}





















// 0x693CA0
void PDAInterface::Update_Render()
{
	if (Active) {
		FAIL_IF(!Get_Client()) return;
		SpaceClientClass *client = Get_Client()->As_Space_Client();	// NAME 3 agree qwen+sonnet
		if (Experience) {
			if (Experience->Get_Object() != Get_Client()->Get_Avatar()) {
				Experience->Unknown_08(Get_Client()->Get_Avatar());
			}
			Experience->Unknown_10();
		}
		if (PendingWindow && !client->Bridge->Is_Busy()) {
			PendingWindow->Activate();
			if (PendingWindow.Peek() == Cargo.Peek()) {
				PendingWindow = NULL;
				if (OpenedCargoInterface.Peek() == Equipment.Peek()) {
					Open_Window(1);
					return;
				}
				if (OpenedCargoInterface.Peek() == Vault.Peek()) {
					Open_Window(3);
					return;
				}























				G_ASSERT(!OpenedCargoInterface);
				OpenedCargoInterface = NULL;
				return;
			}
			PendingWindow = NULL;
		}
	}
}
// the chat panel's window (0x694AA0) put away when a PDA window opens (inlined in each of 0x693E70's cases)
static inline bool PDA_Window_Active(PDAInterface *pda, int index) { RefCountPtr<InterfaceMemberClass> window = pda->Unknown_6956C0(index); if (window) { return(window->Is_Active()); } return(false); }	// 0x695C50's body inline (cases 7 / 9: the release inline on the found path, out of line on the other)  // device (D302): inline-helper, holds 0x693E70 (N27: 0x695C50 calls there instead: 18 -> 414, ~RefCountPtr<ChatPanelUIBase> 0x56CCE0 lost)  // NAME 1 neutral [pda 2, index 2, window 2]: neutral (D10)
// the window closed through the raw pointer of a temporary: the client keeps it in esi and the temporary alive until
// the close returns (EH state set around Unknown_5C), each expansion in its own stack slots

// a macro, not a function: as an inline function the client's budget for the 25 releases runs out (ours called
// 18 of them out of line, __forceinline 4); a named RefCountPtr local in a macro shared one slot across the cases
#define PDA_Close_Chat_Window(chat) { if (chat->Get_Options_Window()) { chat->Get_Options_Window().Peek()->Close(); } }	// NAME 1: neutral (D10)



// 0x693E70 (NOT EXACT: two early return(true) exits (the top test, case 9) jump to the play block's epilogue where the client keeps their own copies. One play block, right after case 10's inner else as the client's, from the default as a bool local tested after the switch (N27: 44 -> 18). The 40 name is one label in case 1: the client's cases 2 and 3/8 jump to its block)
bool PDAInterface::Process_Input(int key)
{
	if (!UnknownBC) {
		return(true);
	}
	SpaceClientClass *sc = Get_Client()->As_Space_Client(); ChatPanelInterface *chat = sc->ChatPanel.Peek();	// through a local: the Peek straight off the call left an add eax, 0x127C the client lacks
	SpaceClientClass *client = Get_Client()->As_Space_Client();	// NAME 3 agree qwen+sonnet
	const char *sound; bool handled = true;	// NAME 2 builder [sound, handled]: the wav played; false only for a key the PDA does not take
	switch (key) {
	case 1:
		if (Unknown_695C50(4)) {
			Unknown_695A00(4, true);
			break;
		}
		Open_Window(4);
		PDA_Close_Chat_Window(chat);
play40:
		sound = "SR_scifielectronic40.wav";
		goto play;
	case 2:
		if (Unknown_695C50(2)) {
			Unknown_695A00(2, true);
			break;
		}
		Open_Window(2);
		PDA_Close_Chat_Window(chat);
		goto play40;
	case 10:
		if (Character->Is_Active()) {
			if (Character->Unknown_574220(0)) Unknown_695A00(2, true);
			else {
				Character->Unknown_5742B0(0);








			}
		} else {
			Character->Unknown_5742B0(0);
			Open_Window(2);
			PDA_Close_Chat_Window(chat);
		}
		break;
	case 11:
		if (Character->Is_Active()) {
			if (Character->Unknown_574220(1)) Unknown_695A00(2, true);
			else Character->Unknown_5742B0(1);
		} else {
			Character->Unknown_5742B0(1);
			Open_Window(2);
			PDA_Close_Chat_Window(chat);
		}

		break;
	case 12:
		if (Starmap->Is_Active()) {
			if (Starmap->Unknown_7C8BA0(0)) {
				Unknown_695A00(4, true);
				break;
			}
			Starmap->Unknown_7C8C20(0);
		} else {
			Starmap->Unknown_7C8C20(0); Open_Window(4);
		}
		PDA_Close_Chat_Window(chat);
		break;
	case 13:
		if (Starmap->Is_Active()) {
			if (Starmap->Unknown_7C8BA0(1)) {
				Unknown_695A00(4, true);
				break;
			}
			Starmap->Unknown_7C8C20(1);
		} else {
			Starmap->Unknown_7C8C20(1); Open_Window(4);
		}
		PDA_Close_Chat_Window(chat);
		break;
	case 7:
			if (PDA_Window_Active(this, 1)) {
				Unknown_695A00(0, true);
				Unknown_695A00(1, true);
				break;
			}
		if (Open_Window(0)) {
			OpenedCargoInterface = Equipment;
		} else {
			Open_Window(1);
		}
		PDA_Close_Chat_Window(chat);
		break;
	case 9:
		if (!client->Is_In_Space()) {
			return(true);
		}
			if (PDA_Window_Active(this, 3)) {
				Unknown_695A00(0, true);
				Unknown_695A00(3, true);
				break;
			}
		if (Open_Window(0)) {
			OpenedCargoInterface = Vault;
		} else {
			Open_Window(3);
		}
		PDA_Close_Chat_Window(chat);
		break;
	case 3:
	case 8:
		if (Unknown_695C50(0)) {
			Unknown_695A00(0, true);
			Unknown_695A00(1, true);
			Unknown_695A00(3, true);
			break;
		}
		Open_Window(0);
		PDA_Close_Chat_Window(chat);
		goto play40;
	case 4:
		if (chat) {
			if (chat->Get_Options_Window()) {
				chat->Get_Options_Window().Peek()->Close();


			} else {
				chat->Unknown_565F30(1);
			}
		}
		break;
	case 6:
		if (Ping->Is_Active()) {
			Ping->Deactivate();
		} else {
			Ping->Activate();
		}
		break;
	default:
		handled = false;
	}
	if (!handled) return(false); sound = "SR_scifielectronic42.wav";
play:
	AudibleSoundClass *audible = SoundLibrary::Play_2D_Sound(sound, 0);
	if (audible) {
		audible->Set_Pan(0.5f);
		audible->Play(true);
		audible->Release_Ref();
	}
	return(true);
}

// 0x694AD0
void PDAInterface::Activate()
{
	InterfaceMemberClass::Activate();
}

// 0x694AF0
void PDAInterface::Deactivate()
{
	if (Active) {
		InterfaceMemberClass::Deactivate();
	}
}

// 0x694B10
void PDAInterface::Change_View(UIViewClass *view, bool arg)
{
	if (View != view) {
		Equipment->Change_View(view, false);
		Cargo->Change_View(view, false);
		Vault->Change_View(view, false);
		Character->Change_View(view, false);
		Ping->Change_View(view, false);
		Starmap->Change_View(view, false);
		OpenedCargoInterface = NULL;
		InterfaceMemberClass::Change_View(view, arg);
	}
}
































































// 0x694BE0
void PDAInterface::Install_Control_Keys(ControlKeysManager *manager)
{
	FAIL_IF(!manager) return;
	manager->Add_Keys_To_List(&KeyList, std::string("Toggle Ping"), (void *)6, 0);
	manager->Add_Keys_To_List(&KeyList, std::string("Equipment"), (void *)7, 0);
	manager->Add_Keys_To_List(&KeyList, std::string("Cargo"), (void *)8, 0);
	manager->Add_Keys_To_List(&KeyList, std::string("Vault"), (void *)9, 0);
	manager->Add_Keys_To_List(&KeyList, std::string("Character"), (void *)10, 0);
	manager->Add_Keys_To_List(&KeyList, std::string("Missions"), (void *)11, 0);
	manager->Add_Keys_To_List(&KeyList, std::string("Nav Map"), (void *)12, 0);
	manager->Add_Keys_To_List(&KeyList, std::string("Galaxy Map"), (void *)13, 0);
}

// 0x695110
void PDAInterface::Remove_Control_Keys(ControlKeysManager *manager)
{

	FAIL_IF(!manager) return;
	manager->Remove_Keys_From_List(&KeyList, std::string("Toggle Ping"), 0);
	manager->Remove_Keys_From_List(&KeyList, std::string("Equipment"), 0);
	manager->Remove_Keys_From_List(&KeyList, std::string("Cargo"), 0);
	manager->Remove_Keys_From_List(&KeyList, std::string("Vault"), 0);
	manager->Remove_Keys_From_List(&KeyList, std::string("Character"), 0);
	manager->Remove_Keys_From_List(&KeyList, std::string("Missions"), 0);
	manager->Remove_Keys_From_List(&KeyList, std::string("Nav Map"), 0);
	manager->Remove_Keys_From_List(&KeyList, std::string("Galaxy Map"), 0);
}

// 0x695630
RefCountPtr<InventoryInterface> PDAInterface::Unknown_695630()
{
	if (Cargo->Is_Active()) {
		return(Cargo);
	}
	return(NULL);
}

// 0x695680
RefCountPtr<InventoryInterface> PDAInterface::Unknown_695680()
{
	if (Cargo) {
		return(Cargo);
	}
	return(NULL);
}














// 0x6956C0
RefCountPtr<InterfaceMemberClass> PDAInterface::Unknown_6956C0(int index)  // NAME 1 neutral
{
	switch (index) {
	case 0: return(Cargo);
	case 1: return(Equipment);
	case 3: return(Vault);
	case 2: return(Character);
	case 4: return(Starmap);
	}
	G_ASSERT(false);
	return(NULL);
}


// 0x695780
bool PDAInterface::Open_Window(int index)
{
	FAIL_IF(!Get_Client()) return(false);
	SpaceClientClass *sc = Get_Client()->As_Space_Client();
	FAIL_IF(!sc) return(false);
	if (sc->Bridge == NULL || !sc->Bridge->Is_Busy()) {
		PendingWindow = Unknown_6956C0(index);
		if (PendingWindow) {
			if (PendingWindow->Is_Active()) {
				PendingWindow = NULL;
			} else {
				for (int i = 0; i < 5; i++) {
					if (i != index && (index != 1 || i != 0) && (index != 3 || i != 0)) {
						Unknown_695A00(i, false);
					}
				}

				int view = BridgeInterface::VIEW_MAIN;
				switch (index) {
				case 0:
					sc->Unknown_744560(0);
					view = BridgeInterface::VIEW_CARGO;
					break;
				case 1: sc->Unknown_744560(0xF); break;
				case 3: sc->Unknown_744560(0x11); break;
				case 2:
					sc->Unknown_744560(2);
					view = BridgeInterface::VIEW_CHARACTER;
					break;
				case 4:
					sc->Unknown_744560(0x13);
					view = BridgeInterface::VIEW_STAR_MAP;
					break;
				}
				if (view != BridgeInterface::VIEW_MAIN) {
					sc->Bridge->Set_View(view);
				}
				return(true);
			}
		}
	}
	return(false);
}





























// 0x695A00: cases 1 and 3 clear arg (the client jumps from them straight to the return-true tail), case 3 before case 2 as the client lays them out
bool PDAInterface::Unknown_695A00(int index, bool arg)
{
	RefCountPtr<InterfaceMemberClass> window = Unknown_6956C0(index);  // NAME 2 builder
	if (!window || !window->Is_Active()) {
		return(false);
	}
	window->Deactivate();
	switch (index) {
	case 0:
		OpenedCargoInterface = NULL;
		Get_Client()->As_Space_Client()->Unknown_744560(1);
		Unknown_695A00(1, false);
		Unknown_695A00(3, false);
		break;
	case 1:
		Get_Client()->As_Space_Client()->Unknown_744560(0x10);
		arg = false; break;
	case 3:
		Get_Client()->As_Space_Client()->Unknown_744560(0x12);
		arg = false; break;
	case 2:
		Get_Client()->As_Space_Client()->Unknown_744560(3);
		break;
	case 4:
		Get_Client()->As_Space_Client()->Unknown_744560(0x14);
		break;
	}
	if (arg) {
		FAIL_IF(!Get_Client()) return(false);
		SpaceClientClass *sc = Get_Client()->As_Space_Client(); if (sc->Bridge) {
			sc->Bridge->Set_View(BridgeInterface::VIEW_MAIN);
		}
	}
	return(true);
}

#pragma auto_inline(off)	// 0x695C50 (0x693E70 and 0x695D70 call it out of line)  // device (D302): auto-inline, holds 0x693E70 0x56CCE0 (N27, 2026-12-05: without it 0x693E70 18 -> 187, ~RefCountPtr<ChatPanelUIBase> lost; 0x695D70 stays exact; no body form of 0x695C50 (reference-bound, condition-declared, ternary, Peek-and) nor the chat close as an inline / __forceinline / static function replaces it)
bool PDAInterface::Unknown_695C50(int index)
{
	RefCountPtr<InterfaceMemberClass> window = Unknown_6956C0(index);  // NAME 2 builder
	if (window) {
		return(window->Is_Active());
	}
	return(false);
}
#pragma auto_inline(on)
// 0x695CE0
bool PDAInterface::Unknown_695CE0()
{
	if (Cargo && Cargo->Is_Active()) {
		return(true);
	}
	if (Equipment && Equipment->Is_Active()) {
		return(true);
	}
	if (Vault && Vault->Is_Active()) {
		return(true);
	}
	if (Character && Character->Is_Active()) {
		return(true);
	}
	if (Starmap && Starmap->Is_Active()) {
		return(true);
	}
	return(PendingWindow.Peek() ? true : false);
}

// 0x695D70
bool PDAInterface::Unknown_695D70(int index)
{
	if (Unknown_695C50(index)) {
		Unknown_695A00(index, true);
		return(false);
	}
	Open_Window(index);
	return(true);
}

// 0x695DC0
void PDAInterface::Unknown_695DC0(bool on)
{
	Cargo->Unknown_5D0A20(on);
	if (on) {
		Open_Window(0);
	} else {
		Unknown_695A00(0, true);
	}
}















// 0x695E10
void PDAInterface::Unknown_695E10(int type, int *num_items, int *num_slots)
{
	FAIL_IF(!num_items) return;
	FAIL_IF(!num_slots) return;
	*num_items = 0;
	*num_slots = 0;
	int items = 0;
	int slots = 0;
	Equipment->Unknown_5A0450(type, &items, &slots);
	*num_items += items;
	*num_slots += slots;
	Cargo->Unknown_5A0450(type, &items, &slots);
	*num_items += items;
	*num_slots += slots;
	Vault->Unknown_5A0450(type, &items, &slots);
	*num_items += items;
	*num_slots += slots;
}

// 0x695F40
void PDAInterface::Unknown_695F40()
{
	if (Starmap->Is_Active()) {
		Unknown_695A00(4, true);
	}
	if (Character->Is_Active()) {
		Unknown_695A00(2, true);
	}
	if (Vault->Is_Active()) {
		Unknown_695A00(3, true);
	}
	if (Cargo->Is_Active()) {
		Unknown_695A00(0, true);
	}
	if (Equipment->Is_Active()) {
		Unknown_695A00(1, true);
	}
}

// 0x695FE0 (NOT EXACT: block order (the client puts the off branch's own return first: 0.59))
void PDAInterface::Unknown_695FE0(bool on)
{
	if (UnknownBC != on) {
		UnknownBC = on;
		if (!on) {
			Unknown_695F40();
			Deactivate();
			return;
		}
		Activate();
	}
}

/*
**	Reconstruction notes (PD1, 2026-11-08).
**
**	The object: the client's __FILE__ 'e:\build\beta\G\app\Client\pdaint.cpp' (0xB90AA8) in the asserts of
**	0x693CA0 (lines 146, 189), 0x694BE0 / 0x695110 (458, 473), 0x6956C0 (525), 0x695780 (533, 535), 0x695A00 (632)
**	and 0x695E10 (710, 711); the constructor 0x693140 sets the table 0xAFD148 whose slots are this file's functions.
**	SpaceClientClass::Init news it (0xC0 bytes, +0x1284).
**
**	Output in the range besides these: the deleting destructor 0x693200, ChatPanelInterface's inline 0x694AA0 and
**	the Create_NEW instantiations 0x696030 / 0x6960A0 / 0x696110 / 0x696180 / 0x6961F0 / 0x696260.
**
**	The windows' slots called here are InterfaceMemberClass's (+0x54 set-up, +0x58 on, +0x5C off, +0x7C onto a view);
**	the equipment, cargo and vault windows and the experience display are not in the tree (pdaint.h's views).
*/
