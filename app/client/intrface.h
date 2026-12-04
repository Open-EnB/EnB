// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\intrface.h (name assumed from intrface.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\client\intrface.cpp'; the client holds no string of this header)
**
**	The UI kit's interface base (kernel-map-step9.md section 3.2): gclass.h's GClass (two bases with tables at
**	+0x00 and +0x04; e:\build\beta\G\app\shared\gclass.cpp, constructor 0x4A1880), and
**	intrface.cpp's InterfaceMemberClass (constructors 0x540A90 / 0x540D30, tables 0xAEEF98 / 0xAEEF8C, a
**	RefCountClass at +0x38 with table 0xAEEF80). Every screen and window of the client derives from it:
**	the views (view.cpp) keep them in a list, reference counted. Declared as far as the rebuilt files use
**	it (D10); one class for what sclient.h (UIUnknownBaseClass, UIInterfaceBaseClass) and
**	ui_line_display.h (GClassUnknownClass, InterfaceMemberClass: now GClass) declared apart until UI1 (P-LD4-1).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __INTRFACE_H  // NAME 2 d24 [intrface.h]: header name assumed from the client's intrface.cpp
#define __INTRFACE_H

#include "..\..\wwlib\refcount.h"
#include "..\shared\gclass.h"
#include "slist.h"

class UIViewClass;
class INIClass;
class ControlKeysManager;  // control_keys_manager.h's (the client's RTTI)
class ClientClass;  // what +0x40 points to (slot +0x18 gives the sclient)
class GadgetClass;  // gadget.cpp's
class InputDispatcherClass;  // sclient.h's: the views' +0x04 (the input dispatcher)
class InterfaceStaticSortListClass;  // interface_static_sort_list.cpp's: the views' scene's +0x9C ('ssl')
class InterfaceMemberClass;
class SignalMap; class GlobalErrorPacketClass;  // pkglobalerror.h's: slot +0x78's argument
struct InterfaceGadgetEntryStruct;  // intrlist.cpp's list entry

// What InterfaceMemberClass holds at +0x64 (0x0C bytes, constructor 0x686FA0; intrlist.cpp's functions), as far as ui_group.cpp calls it
class InterfaceUnknown64Class  // NAME 1: neutral (D10)
{
public:
	InterfaceUnknown64Class();																// 0x686FA0
	~InterfaceUnknown64Class();																// 0x686FD0
	void Activate(InputDispatcherClass *dispatcher, RefCountClass *handler, InterfaceMemberClass *parent);	// 0x6871D0 (activated: the view's dispatcher, +0x70, +0x78)  // NAME 3 agree qwen+sonnet [dispatcher 1 neutral, handler 1 neutral, parent 1 neutral]; was Unknown_6871D0: what intrface.cpp passes
	void Unknown_6872A0(InputDispatcherClass *dispatcher, InterfaceMemberClass *parent);			// 0x6872A0 (deactivated)  // NAME 1 neutral [dispatcher 1, parent 1]: what intrface.cpp passes
	void Unknown_687360(UIViewClass *view);													// 0x687360 (onto a new view)  // NAME 1 [view]: what intrface.cpp passes
	void Unknown_6870E0(GadgetClass *gadget, int id, UIViewClass *view, bool active, bool unknown);	// 0x6870E0: the gadget put in (ui_group.cpp: an id, the view, 1, 1)  // NAME 1 [gadget, id, view, active, unknown]: the entry's members (stored as bytes)
	void Remove_Gadget(GadgetClass *gadget);												// 0x687150: the gadget taken out (before its delete)  // NAME 3 agree qwen+sonnet [gadget 1 neutral]; was Unknown_687150: what ui_group.cpp passes
	SList<InterfaceGadgetEntryStruct> List;								// +0x00 (table 0xAFC8DC: 0x6870E0 Add_Head, 0x687150 Remove)  // NAME 1: its type
};

class KeysSavedEvent;
class ControlKeysManager;
class GadgetGroupToFrontEvent;
struct InterfaceKeyEntryStruct;

struct InterfaceRenderObjEntryStruct;
class RenderObjClass;
class SceneClass;

#include "control_key_list.h"	// ControlKeyListClass / InterfaceKeyListClass (+0x4C)

#include "intrlist.h"	// InterfaceUnknown58Class (+0x58)

class InterfaceKeyHandlerClass;

// intrface.cpp's class (0x84 bytes; 34 slots in 0xAEEF98): +0x00..+0x50 the gclass run 0x4A1800-0x4A2010
// (+0x44 / +0x48 gclass.cpp's two asserted functions), +0x64..+0x78 the one-line defaults 0x515690-0x515750
// emitted next to smouse.cpp, +0x58 / +0x5C / +0x60 / +0x7C / +0x80 / +0x84 intrface.cpp's (activate /
// deactivate). The views release them through the RefCountClass at +0x38 (dec [p+0x3C], then [[p+0x38]]'s slot 0)
class SceneClass;
class InterfaceMemberClass : public GClass, public RefCountClass  // NAME 5 thunk confirmed; was InterfaceClass: 11 of 18 slots land, chance 6.2e-20 (FS 2026-12-04)
{
public:
	InterfaceMemberClass(UIViewClass *view, SceneClass *scene);										// 0x540A90 (+0x48 the view, +0x44 the scene, referenced)  // NAME 3 agree qwen+sonnet [view 2 builder, scene 2 builder]: the member's; scene was int unknown, 14 callers pass a layer's Peek_Scene() assert '!View' / neutral
	virtual ~InterfaceMemberClass();																// 0x540E90 (slot 0x540D00; G_ASSERT '!View')  // NAME 5 thunk confirmed
	static SignalMap &Get_Signal_Map();													// 0x540A20: the function-local static 0xBE5AF0 (the chat panel's, chat window's and font option's events)  // NAME 2: as GadgetClass's and ControlKeysManager's
	virtual void One_Time() { Initialize(); }												// 0x515690 (the slot +0x10; inline: emitted next to smouse.cpp); Init calls it after construction  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();																// 0x541010 (activates: G_ASSERT '!PartialDeactivatedGadget')  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();																// 0x541210 (deactivates when Active)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();																// 0x540C70 (the views' slot +0x14 under a sort object when Active)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Unknown_64() {}															// 0x5156B0 (the views' slot +0x14 otherwise)
	virtual bool Process_Input(int key) { return(false); }										// 0x5156D0  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Unknown_6C(INIClass &ini) {}												// 0x5156F0 (the views' 0x6B4900: SpaceClientClass 0x745080 saves settings.ini through it)  // NAME 3 agree qwen+sonnet [ini]: what 0x745080 passes
	virtual void Add_Keys(ControlKeysManager *manager) {}							// 0x515710	// NAME 3 agree qwen+sonnet; was Unknown_70
	virtual void Remove_Control_Keys(ControlKeysManager *manager) {}							// 0x515730	// NAME 5 thunk confirmed; was Set_Control_Keys: override of the slot the rows name (0x405862, 0x40816B, 0x40B0F5); override of the NAME 5 virtual
	virtual bool Unknown_78(GlobalErrorPacketClass *packet) { return(false); }									// 0x515750 ( tsk_login.h's screens: the global error packet)  // NAME 1 [packet 2]: LoginTaskClass::Handle_Global_Error 0x76B000, the only caller, passes its packet
	virtual void Change_View(UIViewClass *view, bool arg);									// 0x5412F0 (onto the view, off the old one; the views' slot +0x10 passes NULL, 0)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	virtual void Partial_Deactivate();																// 0x541550 (FAIL_IF 'PartialDeactivatedGadget', '!Active')	// NAME 3 agree qwen+sonnet; was Unknown_80
	virtual void Unknown_84();																// 0x541690 (FAIL_IF '!PartialDeactivatedGadget', '!Active')  // NAME 1 neutral
	InterfaceStaticSortListClass *Get_Static_Sort_List();											// 0x541800 (the view's scene's +0x9C, the asserts' 'ssl'; local_interface_sort.cpp's 0x6E0E80 calls it)	// NAME 3 agree qwen+sonnet; was Unknown_541800
	void Set_Parent(InterfaceMemberClass *parent);											// 0x5417D0 (+0x78: the parent's, or this)  // NAME 3 agree qwen+sonnet [parent 1 neutral]; was Unknown_5417D0: neutral
	InterfaceMemberClass(ClientClass *client);											// 0x540D30 (+0x40 the client; no view)  // NAME 3 agree qwen+sonnet [client]: the member's
	void On_Keys_Saved(KeysSavedEvent *event, ControlKeysManager *key_manager);	// (not a slot: ControlKeysManager's KeysSavedEvent callback, FAIL_IF '!key_manager')  // NAME 3 agree qwen+sonnet [key_manager 2 builder, event 1 neutral]; was Unknown_541830: the FAIL_IF's / neutral
	void On_Gadget_Group_To_Front(GadgetGroupToFrontEvent *event, void *sender);						// 0x5418C0 (the gadgets' GadgetGroupToFrontEvent callback, FAIL_IF '!ssl')  // NAME 3 agree qwen+sonnet [event 1 neutral, sender 1 neutral]; was Unknown_5418C0: neutral
	void Bring_To_Front();																	// 0x541930 (FAIL_IF '!ssl': the static sort list's 0x6DB950)	// NAME 3 agree qwen+sonnet; was Unknown_541930
	UIViewClass *Get_View() { return(View); }												// (map_pip.cpp's 0x692E00: the register after the load matches only so)  // NAME 3 agree qwen+sonnet: what it returns
	SceneClass *Peek_Scene() { return(Scene); }							// (map_pip.cpp's 0x692E00; +0x44 is what the render objects are added to)  // NAME 2 builder: what 0x692E00 does with it
	bool Is_Active() { return(Active); }													// (ui_group.cpp's asserts 'Get_Interface()->Is_Active()')  // NAME 3 agree qwen+sonnet: the asserts'
	ClientClass *Get_Client() { return(Client); }	// (inline: ui_avatar_cust.cpp's 0x54EC30 and ui_skills.cpp's 0x62D730 read Client through it; the windows' FAIL_IFs '!Get_Client()')  // NAME 2 builder: the FAIL_IFs'
	bool Is_Partially_Deactivated() { return(PartialDeactivatedGadget != NULL); }			// (ui_group.cpp's G_ASSERT line 403)  // NAME 2 builder: the assert's
	InterfaceUnknown64Class &Get_Unknown64() { return(Unknown64); }						// (inline: the watchers of ui_experience.cpp / ui_power.cpp reach the parent's gadgets through it; 0x58C450 / 0x5DBFC0 are exact without inline_depth so)  // NAME 1 neutral: the member's placeholder name
	ClientClass *Client;															// +0x40 (ui_line_display.cpp's assert's name; the constructor: the view's slot +0x20's +0x4C)  // NAME 2 builder: the client the window works for
	SceneClass *Scene;																			// +0x44: nothing is shown while it is 0 (the view's scene, slot +0x50: referenced)  // NAME 2 builder: the scene the windows add their render objects to (Peek_Scene returns it; the constructor's callers pass a layer's Peek_Scene())
	UIViewClass *View;																		// +0x48 (the destructor's G_ASSERT '!View')  // NAME 2 builder: the assert's
	ControlKeyListClass KeyList;															// +0x4C (0x721D50 / 0x721D80; the windows' Add 0x721E60 calls through it): what the control keys are registered with  // NAME 2 builder: ControlKeysManager's FAIL_IF '!keylist' (Add_Keys_To_List gets it)
	InterfaceUnknown58Class Unknown58;														// +0x58 (0x686B50 / 0x686B80; intrlist.cpp)
	InterfaceUnknown64Class Unknown64;														// +0x64 (constructor 0x686FA0; ui_group.cpp takes its gadgets out of it, 0x687150)
	InterfaceKeyHandlerClass *Unknown70;													// +0x70 (0x0C bytes, table 0xAEEF70: the keys go to slot +0x68)
	int SortMode;																			// +0x74	// NAME 3 agree qwen+sonnet; was Unknown74
	InterfaceMemberClass *Unknown78;																// +0x78 (this, or the parent's: 0x5417D0)  // NAME 2 builder
	bool Active;																			// +0x7C (FAIL_IF '!Active'; the views' slot +0x14 tests it)  // NAME 2 builder: the FAIL_IF's
	GadgetClass *PartialDeactivatedGadget;															// +0x80 (0x541550 news it, 0x40 bytes, 0x660D30)  // NAME 2 builder: the assert's
};

// What InterfaceMemberClass holds at +0x70 (0x0C bytes, table 0xAEEF70: Delete_This, the deleting destructor 0x540CB0, 0x540C90):
// the interface's key handler, registered with the key list and +0x64
class InterfaceKeyHandlerClass : public RefCountClass  // NAME 1: neutral (D10)
{
public:
	InterfaceKeyHandlerClass(InterfaceMemberClass *owner) { Owner = owner; }  // NAME 3 agree qwen+sonnet [owner 2]: neutral
	virtual bool Unknown_08(int key) { return(Owner->Process_Input(key)); }					// +0x08 0x540C90  // NAME 1 neutral [key 1]: InterfaceMemberClass's

	InterfaceMemberClass *Owner;																	// +0x08  // NAME 1: neutral (D10)
};

#endif // __INTRFACE_H
