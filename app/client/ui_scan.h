// Earth & Beyond client (reconstruction): the scanner of the client's ui_scan.cpp (per its asserts,
// 'e:\build\beta\G\app\Client\ui_scan.cpp'; this header's name is provisional, NAME 1)
#ifndef UI_SCAN_H  // NAME 1 [ui_scan.h]: provisional header name for ui_scan.cpp
#define UI_SCAN_H

#include <string>
#include "ui_mfd.h"
#include "..\shared\duration.h"

class ScannerInterface;
class ClientClass;

#include "ui_interrupt.h"	// the threat's +0x2C: ui_interrupt.cpp's progress display (Unknown59E2C0Class, moved there: O15)
class VerbInterface;
class UIMeshClass;
class GadgetClass;
class ClientObjectClass;
class TargetSelectClass;
class SpaceClientClass;
class PlayerObjectRelationshipChangeEvent;

// What the scanner holds at +0x1A0 (0x38 bytes, made inline in 0x60D8D0, deleted inline in 0x60DF90): the target's threat
// (the main view's 0x513630 passes TargetThreat, TargetThreatSound, TargetThreatLevel through 0x60E540)
class UIScanThreatClass	// NAME 1: neutral (D10)
{
public:
	UIScanThreatClass(ScannerInterface *owner);				// 0x60FBA0 (out of line, no caller; inline in 0x60D8D0)  // NAME 2 [owner]: what it holds
	~UIScanThreatClass();
	ScannerInterface *Get_Interface() { return(Owner); }		// (inline: 0x60FEE0's G_ASSERT 'Get_Interface()->Is_Active()', as GroupInterface's members')  // NAME 3 agree qwen+sonnet: the assert's
	void Unknown_60FEE0();								// 0x60FEE0 (the scanner's 0x60E580 when the target goes; the destructor between hide and show)
	void Update();								// 0x60FD90 (out of line, no caller; inline in 0x60F1A0: the progress display's state and redraw)  // NAME 3 agree qwen+sonnet; was Unknown_Update: neutral (D10)
	void Clear();								// 0x60FDC0 (out of line, no caller; inline in 0x60E6A0, and 0x60FEE0's after its assert: the progress display deleted, the state and name cleared)  // NAME 3 agree qwen+sonnet; was Unknown_Clear: neutral (D10)
	void Set_Sort_Level(int sort_level);		// 0x610010 (out of line, no caller; inline in 0x60E6A0: ro_funcs' 0x496730 on +0x30, dec_if_match 1)  // NAME 3 agree qwen+sonnet [sort_level 1 neutral]; was Unknown_Set_Sort_Level: 0x496730's
	void Unknown_Refresh();								// 0x60FD50 (out of line, no caller; inline in 0x60DF90 and 0x60F1A0: 0x60FEE0 between the owner's hide and show)  // NAME 1: neutral (D10)
	RefCountPtr<FontSys> &Get_Interrupt_Font() { return(InterruptFont); }	// (inline: ScannerInterface 0x60E6A0 reads the font through it at its three reads after the name find: with them that find is called out of line, 0x514BD0, as the client)  // NAME 2 builder: the interrupt line's font
	ScannerInterface *Owner;									// +0x00  // NAME 2: what it holds
	std::string AbilityName;							// +0x04 (the constructor's ''; 0x60E6A0: the target's InterruptibleAbilityName or 'Unknown Skill', shown on +0x14)  // NAME 3 agree qwen+sonnet: what it holds
	RefCountPtr<FontSys> InterruptFont;						// +0x14 (the destructor's 0x51C630; 0x60F1A0's 'Interrupted!' and the rest, 0x60FEE0's hide)	// NAME 3 agree qwen+sonnet; was Unknown14
	bool Unknown18;										// +0x18 (0x60F1A0: set with the time +0x20, cleared when the delay has passed)
	DurationClass Unknown20;							// +0x20 (0x60F1A0: the client clock +0x10BC when the state changed)
	int InterruptState;										// +0x28 (0x60F1A0: the interrupt state shown, 1 to 5)	// NAME 3 agree qwen+sonnet; was Unknown28
	InterruptDisplayClass *ProgressDisplay;						// +0x2C (0x60E6A0's)	// NAME 3 agree qwen+sonnet; was Unknown2C
	RefCountPtr<RenderObjClass> Unknown30;				// +0x30 (the destructor's 0x4740B0)
	int Unknown34;										// +0x34
};

// The scanner (0x1B0 bytes, tables 0xAF724C / 0xAF7240 / 0xAF7234 / 0xAF7220; constructor 0x60D800, destructor 0x60DF90,
// deleting 0x60D8A0): the cockpit's +0xD4, the display TargetMFDInterface over the 'TSI08A' mesh, its two target buttons,
// the verb window and the con / faction labels
class ScannerInterface : public TargetMFDInterface	// NAME 5: the client's RTTI (the receiver of the callback 0xAF7300: MemberCallback<ClientObjectClass, ScannerInterface, ...>)
{
public:
	ScannerInterface(UIViewClass *view, LayerClass *layer);	// 0x60D800 (the cockpit's set-up passes the main view and its layer)  // NAME 1 [view, layer]: what 0x57DD20 passes
	virtual ~ScannerInterface();								// 0x60DF90 (deleting 0x60D8A0)
	virtual void One_Time();							// 0x60D8D0  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x60E1E0	// NAME 5 thunk probable: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x60E2C0	// NAME 5 thunk confirmed; was Unknown_5C
	virtual void Update_Render();							// 0x60E480  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x60E300 (ids 6 / 7: the previous / next target)  // NAME 2 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Unknown_88(ClientObjectClass *object);	// +0x88 0x60E580  // NAME 2 [object]: MFDInterface's
	virtual void Unknown_Watch_0C() { Unknown_88(0); }	// second base's +0x0C

	void Unknown_60E540(ClientObjectClass *target, const std::string &assessment, const std::string &sound, int level);	// 0x60E540 (the main view's 0x513630)  // NAME 1 [target, assessment, sound, level]: what the main view's 0x512400 passes (TargetThreat, TargetThreatSound, TargetThreatLevel)
	void Unknown_60ED60(ClientObjectClass *target, const std::string &assessment, const std::string &sound, int level);	// 0x60ED60 (the threat onto +0x1A0)  // NAME 1 [target, assessment, sound, level]: 0x60E540's
	void Unknown_60E6A0(ClientObjectClass *object);		// 0x60E6A0 (0x60F1A0 when the target's InterruptState turns 1: the threat's +0x2C made)  // NAME 2 [object]: what 0x60F1A0 passes
	private: void On_Relationship_Change(PlayerObjectRelationshipChangeEvent *event, ClientObjectClass *object); public:	// 0x60ED10: the target's relationship changed	// NAME 5 thunk probable [event 2, object 2]; was Unknown_60ED10
	void Unknown_60EFE0(ClientObjectClass *object);		// 0x60EFE0 (0x60E580's new target)  // NAME 2 [object]: what 0x60E580 passes
	void Unknown_60F1A0(bool arg);						// 0x60F1A0 (0x60E480 passes 0, 0x60E580 1)  // NAME 1 [arg]: neutral
	void Create_Mesh();									// (inline in 0x60D8D0: G_ASSERT '!UIMesh' l.270)  // NAME 2: what it does
	ClientObjectClass *Peek_Object() { return(Object); }	// (inline: 0x60ED10's FAIL_IF 'object != Peek_Object()')  // NAME 2 builder: the FAIL_IF's
	// (Get_Client: InterfaceMemberClass's inline; 0x60F1A0's FAIL_IF '!Get_Client()', as FactionInterface's)
	TargetSelectClass *Get_Targeting();					// 0x60F110 (out of line, no caller; inline in 0x60E300: FAIL_IFs '!Client', '!sclient', '!ts' l.733-739)  // NAME 3 agree qwen+sonnet: what it returns
	SpaceClientClass *Get_Space_Client();						// 0x60ECF0 (no caller: Client's As_Space_Client)  // NAME 3 agree qwen+sonnet: what it returns

	UIMeshClass *UIMesh;								// +0x188  // NAME 5: the client's asserts 'UIMesh', '!UIMesh'
	GadgetClass *Buttons[3];							// +0x18C (the constructor's memset; [1] 'PREV_TARGET' id 6, [2] 'NEXT_TARGET' id 7)  // NAME 2: what it holds
	int Unknown198;										// +0x198 (the constructor: -1)
	VerbInterface *Verb;									// +0x19C (0xE0 bytes, 0x6580B0)  // NAME 2: what it holds
	UIScanThreatClass *InterruptInfo;					// +0x1A0 (0x38 bytes)  // NAME 5: 0x60E6A0's G_ASSERT 'InterruptInfo' (l.571)
	int Unknown1A4;										// +0x1A4
	RefCountPtr<FontSys> ConFont;						// +0x1A8 ('MFD_CON')  // NAME 3 agree qwen+sonnet: what it holds
	RefCountPtr<FontSys> FactionFont;					// +0x1AC ('MFD_FACTION')  // NAME 3 agree qwen+sonnet: what it holds
};

#endif
