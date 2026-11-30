// Earth & Beyond client (reconstruction): app\client\ui_cpit.h, the cockpit interface (the client's ui_cpit.cpp per its
// asserts; this header's name is provisional, NAME 1). Moved out of sclient.h and laid out from the constructor
// 0x57D830 and the destructor 0x57EB80 (CP1, 2026-10-31). sclient.h includes it where the class was declared.
#ifndef UI_CPIT_H  // NAME 1 [ui_cpit.h]: provisional header name for ui_cpit.cpp
#define UI_CPIT_H

#include <list>
#include "sclient.h"

class SpaceClientClass;
class ClientObjectClass;
class RenderObjClass;
class GadgetClass;
class WarpButtonClass;	// acticon.h's
class ThrustButtonClass;
class Unknown_671300Class;
class IncapacitanceDetailsPacket;
class AvatarDescriptionClass;
class FontSys;
class CockpitInterface;

// UnknownAF0DD0Class, the object watcher's base: client.h (through sclient.h) or eff_o.h declares it

// A watched object pointer over UnknownAF0DD0Class (0x18 bytes before a subclass's own members; slots +0x04 / +0x08
// 0x57DC20 / 0x57DBF0 first emitted in ui_cpit.cpp, shared by the cockpit's two watchers and the 0x28-byte object
// 0x5DBFC0 at its +0xD0): slot +0x0C is the subclass's notice that the object goes (interim placement: D137)
class ObjectWatchClass : public UnknownAF0DD0Class	// NAME 3 agree qwen+sonnet; was UnknownObjectWatchClass: neutral (D10)
{
public:
	ObjectWatchClass() : Object(NULL) {}
	virtual void Unknown_04(int arg) { Unknown_Watch_0C(); Unknown_08(NULL); }	// +0x04 0x57DC20 (the object's node goes)  // NAME 1 [arg]: eff_o.h's
	virtual void Unknown_08(ClientObjectClass *object) { Object = object; Unknown_73FDB0(&Node, object); }	// +0x08 0x57DBF0  // NAME 1 [object]: what it holds
	virtual void Unknown_Watch_0C() = 0;						// +0x0C
	operator ClientObjectClass * () { return(Object); }	// (the asserts' 'CurrentHarvestable == 0' / '!= 0' read +0x04)
	void operator = (ClientObjectClass *object) { Unknown_08(object); }	// (a virtual call to slot +0x08 where the member is set)

	ClientObjectClass *Object;							// +0x04  // NAME 3 agree qwen+sonnet: what it holds
	DataNode<UnknownAF0DD0Class *> Node;				// +0x08 (vtable 0xAF0DDC; constructor 0x584C50)  // NAME 2: eff_o.h's watch nodes'
};

// The cockpit's watcher of the hulk being looted (+0xF4; vtable 0xAF0DBC, constructor 0x584A80)
class UICpitHulkWatchClass : public ObjectWatchClass	// NAME 1: neutral (D10)
{
public:
	UICpitHulkWatchClass(CockpitInterface *owner);			// 0x584A80  // NAME 2 [owner]: what it holds
	virtual void Unknown_Watch_0C();							// +0x0C 0x584AF0 (FAIL_IF '!co' l.2082; the cockpit's 0x582070)
	void operator = (ClientObjectClass *object) { Unknown_08(object); }	// (the base's: the implicit copy assignment hides it)

	CockpitInterface *Owner;									// +0x18  // NAME 2: what it holds
};

// The cockpit's watcher of the object being harvested (+0x110; vtable 0xAF0DA8, constructor 0x584B70)
class UICpitHarvestWatchClass : public ObjectWatchClass	// NAME 1: neutral (D10)
{
public:
	UICpitHarvestWatchClass(CockpitInterface *owner);		// 0x584B70  // NAME 2 [owner]: what it holds
	virtual void Unknown_Watch_0C();							// +0x0C 0x584BE0 (FAIL_IF '!co' l.2097; the cockpit's 0x5820C0(false))
	void operator = (ClientObjectClass *object) { Unknown_08(object); }	// (the base's: the implicit copy assignment hides it)

	CockpitInterface *Owner;									// +0x18  // NAME 2: what it holds
};

class UIPowerClass;	// ui_power.h's power gauges (+0xD0, constructor 0x5DBFC0)
#ifdef EFF_O_H		// (sclient.cpp's path: its padded constructor 0x702240 needs the class here; skill_data.cpp's 0x6A4F40 needs it absent; interim, D137)
#include "ui_power.h"
#endif









// The hulk (+0xC8) and harvest (+0xCC) windows (0xE4 bytes, constructor 0x5850E0 with 2 / 4): ui_cpit_inv.h's (O15)
class UICpitInvClass;






#include "ui_avatar_dialog.h"	// AvatarDialogClass: what +0xE0 holds (0x1B4 bytes, constructor 0x551FB0; the incapacitance question)












class ShortcutInterface;
#include "ui_scut.h"		// ui_scut.cpp's shortcut bars (the cockpit's +0xDC; moved to ui_scut.h, SC2)

void Get_Lock_States(SpaceClientClass *sclient, bool *lock_speed, bool *lock_orient);	// 0x57D6C0 (cdecl; the cockpit's 0x5806E0, the view's 0x6B58A0): the avatar's LockSpeed / LockOrient (G_ASSERT 'sclient' l.132)  // NAME 3 agree qwen+sonnet [sclient 1 neutral, lock_speed 1 neutral, lock_orient 1 neutral]; was Unknown_57D6C0: what they hold

// ui_cpit.cpp's cockpit interface (the main view's +0x1D0; 0x178 bytes, tables 0xAF0CFC / 0xAF0CF0 / 0xAF0CE4)
class CockpitInterface : public Unknown5BB320Class  // NAME 5: thunk order A, binary.md 5.11
{
public:
	CockpitInterface(MainViewClass *view, const LayerClass &layer);	// 0x57D830 (0x178 bytes; the main view's 0x50C690)  // NAME 1 [view, layer]: what 0x50C690 passes
	virtual ~CockpitInterface();								// 0x57EB80 (slot 0x57DC50)
	virtual void Unknown_54();							// 0x57DD20 (G_ASSERT 'View->As_Main_View()' l.289; the main view calls it after construction)
	virtual void Activate();							// 0x57F080 (the main view's 0x5141A0)  // NAME 5: thunk order probable, binary.md 5.11
	virtual void Deactivate();							// 0x57F1B0 (the main view's 0x5141E0 / 0x514220)	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Unknown_60();							// 0x581670
	virtual bool Process_Input(int key);					// 0x5806E0  // NAME 2 d24 [key 3 agree]: the base's / override of the NAME 5 virtual
	virtual void Add_Keys(ControlKeysManager *manager);	// 0x57F240 (FAIL_IF '!manager' l.623)  // NAME 3 agree qwen+sonnet [manager 2 builder]; was Unknown_70: the FAIL_IF's
	virtual void Remove_Control_Keys(ControlKeysManager *manager);	// 0x57FCC0 (FAIL_IF '!manager' l.647)	// NAME 5 thunk confirmed [manager 2]; was Set_Control_Keys: override of the NAME 5 virtual
	virtual void Unknown_7C(UIViewClass *view, bool arg);	// 0x57F010  // NAME 1 [view, arg]: the base's
	void Unknown_581CE0(InterfaceClass *ui);			// 0x581CE0 (FAIL_IF '!current_harvestable' l.1169, G_ASSERT 'false' l.1177)  // NAME 3 agree qwen+sonnet [ui]: what it compares
	void Unknown_581E60();								// 0x581E60 (FAIL_IF '!current_target' l.1188)
	void Unknown_581F90(ClientObjectClass *hulk);		// 0x581F90 (cpacket.cpp: LOOT_HULK_PERMISSION 140; FAIL_IFs l.1194 / 1197, G_ASSERT 'HulkUI' l.1208)  // NAME 2 builder [hulk]: the FAIL_IF's
	void Unknown_582070();								// 0x582070: the hulk let go
	void Unknown_5820C0(bool on);						// 0x5820C0 (cpacket.cpp: OPEN_INTERFACE 102 passes UIChange == 0; G_ASSERTs l.1227 / 1229)  // NAME 3 agree qwen+sonnet [on]: what the handler passes
	void Update_Avatar_State(ClientObjectClass *avatar);		// 0x5821C0 (slot +0x60 passes the avatar)  // NAME 3 agree qwen+sonnet [avatar 3 agree]; was Unknown_5821C0: what it gets
	void Unknown_582190(ClientObjectClass *object, int arg);	// 0x582190: +0xD0's object (no caller; slot +0x58 expands it)  // NAME 1 [object, arg]: neutral
	void Unknown_583250();								// 0x583250: the warp button (+0xB4): a WarpPacketClass from the radar's path (FAIL_IF '!radar' l.1615), the distress request, or the 3-D movie view's camera
	void Unknown_583510();								// 0x583510: the turn buttons (+0xC0 / +0xC4): a TurnPacketClass and SpaceClientClass 0x745B90
	void Update_Throttle_Buttons();								// 0x583790: the throttle (+0xB8) and reverse (+0xBC) buttons: MovementPacketClass and SpaceClientClass 0x745E40 (nothing while IsAutoFollowing)	// NAME 3 agree qwen+sonnet; was Unknown_583790
	void Unknown_583DA0(int arg);						// 0x583DA0 (empty)  // NAME 1 [arg]: neutral
	void Unknown_583F70();								// 0x583F70: the finished effects of Unknown158 removed
	bool Unknown_584000(bool report);					// 0x584000: the avatar's MaxSpeed is set, else (report) 'Engine unavailable. Please wait.'  // NAME 3 agree qwen+sonnet [report]: neutral
	void Unknown_584110();								// 0x584110 (FAIL_IFs '!warpfont' / '!distressfont' / '!spacefont' l.1986-1988)
	void Unknown_5845A0();								// 0x5845A0: the WARP_CPIT text dimmed while the warp button (+0xB4) is off
	void Unknown_584A20();								// 0x584A20
	void Unknown_584A60();								// 0x584A60 (SpaceClientClass 0x745160)
	void On_Incapacitance_Details(IncapacitanceDetailsPacket *packet);	// 0x584690 (cpacket.cpp: INCAPACITANCE_DETAILS 144)  // NAME 3 agree qwen+sonnet [packet 1 neutral]; was Unknown_584690: the handler's packet
	void Unknown_583DC0(FontSys *text, FontSys *header, int inflicted, bool emp);	// 0x583DC0 (cpacket.cpp: CLIENT_DAMAGE 100 for the player's own damage)  // NAME 1 [text, header, inflicted, emp]: what the handler passes

	GadgetClass *ViewButton;							// +0xAC (0x57DD20 news it, 0x5C bytes, 0x6B56A0; the destructor deletes it through 0x65EED0)	// NAME 3 agree qwen+sonnet; was Unknown0AC
	RefCountPtr<RenderObjClass> Unknown0B0;				// +0xB0 'tsi01_gutter' (the constructor)
	WarpButtonClass *WarpButton;							// +0xB4 'WARP' (0x57DD20)	// NAME 3 agree qwen+sonnet; was Unknown0B4
	ThrustButtonClass *ThrottleButton;							// +0xB8 'THROTTLE'	// NAME 3 agree qwen+sonnet; was Unknown0B8
	ThrustButtonClass *ReverseButton;							// +0xBC 'REVERSE'	// NAME 3 agree qwen+sonnet; was Unknown0BC
	Unknown_671300Class *Unknown0C0;							// +0xC0 'LEFT'
	Unknown_671300Class *Unknown0C4;							// +0xC4 'RIGHT'
	InterfaceClass *HulkUI;								// +0xC8 (0xE4 bytes, 0x5850E0; G_ASSERT 'HulkUI' l.1208)  // NAME 2 builder: the assert's
	InterfaceClass *HarvestUI;							// +0xCC (0xE4 bytes, 0x5850E0: the harvesting window)	// NAME 3 agree qwen+sonnet; was Unknown0CC
	UIPowerClass *Unknown0D0;						// +0xD0 (0x28 bytes, 0x5DBFC0: ui_power.h)
	ScannerInterface *Scan;									// +0xD4 (0x1B0 bytes, 0x60D800; the main view's 0x5136A0 returns it, 0x513630 calls 0x60E540 on it)  // NAME 2 d24: its file's (ui_scan.cpp)
	int Unknown0D8;										// +0xD8
	ShortcutInterface *UnknownDC;								// +0xDC (0xB8 bytes, 0x610570; the main view's 0x514400 returns it)
	RefCountPtr<AvatarDialogClass> IncapacitanceDialog;				// +0xE0 (0x1B4 bytes, 0x551FB0)	// NAME 3 agree qwen+sonnet; was Unknown0E0
	bool IncapacitanceDialogPending;									// +0xE4 (0x584A20 clears it)	// NAME 3 agree qwen+sonnet; was Unknown0E4
	int Unknown0E8;										// +0xE8
	char Unknown0EC[0xF4 - 0xEC];						// +0xEC
	UICpitHulkWatchClass HulkWatch;						// +0xF4 (0x581F90 sets it to the hulk)  // NAME 3 agree qwen+sonnet: what it holds
	UICpitHarvestWatchClass CurrentHarvestable;			// +0x110 (G_ASSERTs 'CurrentHarvestable == 0' / '!= 0', l.1227 / 1229)  // NAME 2 builder: the asserts'
	int Unknown12C;										// +0x12C
	int Unknown130;										// +0x130 (0xFFFFFF)
	int TurnState;										// +0x134	// NAME 3 agree qwen+sonnet; was Unknown134
	int TiltState;										// +0x138	// NAME 3 agree qwen+sonnet; was Unknown138
	bool Unknown13C;									// +0x13C option 'Cpit_ThrottleClickLocks' (0x57DD20 reads it, the destructor saves it)
	bool Unknown13D;									// +0x13D
	bool Unknown13E;									// +0x13E
	bool Unknown13F;									// +0x13F
	bool Unknown140;									// +0x140
	int Unknown144;										// +0x144 (0x584A60 clears it)
	int IsActive;										// +0x148: 1 while active (slots +0x58 / +0x5C)	// NAME 3 agree qwen+sonnet; was Unknown148
	int Unknown14C;										// +0x14C
	bool WarpAvailable;									// +0x150	// NAME 3 agree qwen+sonnet; was Unknown150
	void *SpeedDisplay;									// +0x154 ('SpeedDisplay': the font manager's 0x6D25D0)	// NAME 3 agree qwen+sonnet; was Unknown154
	std::list<RenderObjClass *> DamageEffects;				// +0x158 (constructed with a count of 0)	// NAME 3 agree qwen+sonnet; was Unknown158
	char Unknown164[0x16C - 0x164];						// +0x164
	RefCountPtr<RenderObjClass> Unknown16C;				// +0x16C 'throttle_on'
	RefCountPtr<RenderObjClass> Unknown170;				// +0x170 'reverse_on'
	RefCountPtr<RenderObjClass> Unknown174;				// +0x174 'warp_on'
};

#endif // UI_CPIT_H
