// Earth & Beyond client (reconstruction): app\client\ui_group.h, the group window (the client's ui_group.cpp per its
// asserts; this header's name is provisional, NAME 1). Moved out of cpacket.cpp (HN2, 2026-10-28); laid out from the
// constructor 0x593BD0 and the destructor 0x593D70 (UG1, 2026-10-30).
#ifndef UI_GROUP_H  // NAME 1 [ui_group.h]: provisional header name for ui_group.cpp
#define UI_GROUP_H

#include <vector>
#include "sclient.h"


class UIMeshBttnClass;	// gd_uimesh.h's (the formation buttons at +0xC0, the members' buttons; deleted through gadget.h's 0x65EED0)
class GroupInterface; class DeltaGroupContainer;

// (The interface base, MeshInterfaceClass, is in ui_mesh_interface.h, which sclient.h includes: D137)
class PowerDisplayClass;
// What a member's +0x2C points to: ui_power.h's PowerDisplayClass (constructor 0x5DBFC0)

// One member of the group (0x54 bytes, in Members; destructor 0x5932E0): the asserts' Get_Interface() is its +0x00
class GroupMemberInfoClass  // NAME 5 thunk A: binary.md 5.11
{
public:
	GroupMemberInfoClass(GroupInterface *owner);			// 0x593200 (Add_Member 0x596130)  // NAME 1 [owner]: what it holds
	~GroupMemberInfoClass();								// 0x5932E0  // NAME 5 thunk A: binary.md 5.11
	GroupInterface *Get_Interface() { return(Owner); }	// (the asserts' 'Get_Interface()')  // NAME 2 builder: the asserts'
	void Release_Frame();								// 0x5934A0: the four buttons and +0x34 released (G_ASSERT line 403)  // NAME 2 builder; was Unknown_5934A0: the four buttons and the frame model are released
	void Update_Timers();								// 0x5935C0: the timers +0x24 / +0x20 run down (G_ASSERT line 456)  // NAME 2 builder; was Unknown_5935C0: runs the two countdowns and the power display
	bool Has_Presence_Changed();								// 0x593750: the object's presence differs from +0x1C  // NAME 2 builder; was Unknown_593750: the object appeared or went
	void Release_Displays();								// 0x593790: +0x3C, +0x38, +0x2C and +0x30 released  // NAME 2 builder; was Unknown_593790: symbol, power display and anchor released
	void Show_Symbol(const char *text, float time, int index);	// 0x5938A0 (G_ASSERT line 563; 0x597080 passes the symbol text, 5.0f and the member's index)  // NAME 3 agree qwen+sonnet [text 1 neutral, time 1 neutral, index 1 neutral]; was Unknown_5938A0: what 0x597080 passes
	void Set_Symbol_Anchor(const RefCountPtr<RenderObjClass> &object);	// 0x593830: +0x30 set  // NAME 2 builder [object 2]; was Unknown_593830: the frame the symbol hangs on
	void Clear_Symbol();								// 0x593B50: +0x3C and +0x38 released	// NAME 3 agree qwen+sonnet; was Unknown_593B50

	GroupInterface *Owner;								// +0x00 (the asserts' 'Get_Interface()->Is_Active()': the group window's +0x7C)  // NAME 3 agree qwen+sonnet: what it holds
	std::string Name;									// +0x04 (0x596090 compares it; the assert's 'Get_Member(name)')  // NAME 2 [Name]: the assert's name
	int ID;												// +0x14 (0x596040 / 0x5982A0 look members up by it; ClientClass::Find_Object)  // NAME 2: what it holds
	int FormationPosition;										// +0x18 (the constructor's -1; Add_Member's third argument)  // NAME 2 builder; was Unknown18: the formation slot Add_Member gets
	bool IsObjectPresent;										// +0x1C (0x593750)  // NAME 2 builder; was Unknown1C: Find_Object(ID) found it at the last build
	bool IsSymbolClickable;										// +0x1D (0x5935C0 clears it with +0x24)  // NAME 2 builder; was Unknown1D: the symbol gets a CONTEXT button
	float AssistFlashTime;									// +0x20 (0x5982A0: 15.0f; 0x5935C0 runs it down, then clears +0x48's flag 0x800)  // NAME 2 builder; was Unknown20: seconds the ASSIST button keeps flashing
	float SymbolTime;									// +0x24 (0x5935C0 runs it down, then releases +0x3C / +0x38 / +0x28)  // NAME 2 builder; was Unknown24: seconds the symbol stays
	char *SymbolName;									// +0x28 (deleted, no destructor)  // NAME 2 builder; was Unknown28: the symbol model's name
	PowerDisplayClass *PowerDisplay;  // NAME 2 builder; was Unknown2C: the member's shield / hull display
	RefCountPtr<RenderObjClass> SymbolAnchor;				// +0x30 (0x593830 sets it)  // NAME 2 builder; was Unknown30: the model whose 'icon' bone takes the symbol
	RefCountPtr<RenderObjClass> FrameModel;				// +0x34 (0x5934A0: slot +0x38, released)  // NAME 2 builder; was Unknown34: the tsi03a_frame model of the row
	RefCountPtr<RenderObjClass> SymbolModel;				// +0x38 (slot +0x38, released)	// NAME 3 agree qwen+sonnet; was Unknown38
	UIMeshBttnClass *SymbolButton;								// +0x3C	// NAME 3 agree qwen+sonnet; was Unknown3C
	UIMeshBttnClass *InfoButton;								// +0x40 (0x597000: the four buttons' slot +0x40)	// NAME 3 agree qwen+sonnet; was Unknown40
	UIMeshBttnClass *TargetButton;								// +0x44	// NAME 3 agree qwen+sonnet; was Unknown44
	UIMeshBttnClass *AssistButton;  // NAME 2 builder; was Unknown48: its tooltip is ASSIST
	UIMeshBttnClass *HelpButton;								// +0x4C	// NAME 3 agree qwen+sonnet; was Unknown4C
	UIMeshBttnClass *BootButton;								// +0x50 (0x595530: the BOOT button)	// NAME 3 agree qwen+sonnet; was Unknown50
};

#include "..\shared\ro_funcs.h"

// What +0xE8 points to (0x34 bytes; constructor 0x592910 over the window; its inline destructor calls 0x592BB0)
class UIGroupUnknownE8Class  // NAME 1 neutral: a class, named on the bounty board
{
public:
	~UIGroupUnknownE8Class();							// 0x5929E0 (the group window's destructor expands it)  // NAME 1 neutral: destructor of the class above, no name to give
	void Update_Highlight();								// 0x592A80: the highlight fades (the window's slot +0x60)	// NAME 3 agree qwen+sonnet; was Unknown_592A80
	void Highlight_Ship(int index);						// 0x593180: model index highlighted for 2 seconds  // NAME 3 agree qwen+sonnet [index 1 neutral]; was Unknown_593180: neutral
	void Release_Formation_Model();								// 0x592BB0  // NAME 2 builder; was Unknown_592BB0: drops the formation model and its ships
	RefCountPtr<RenderObjClass> Get_Formation_Model();		// 0x5944A0 (0x594040, 0x598370): Unknown04	// NAME 3 agree qwen+sonnet; was Unknown_5944A0
	void Build_Formation_Model();								// 0x592C50 (0x598370)	// NAME 3 agree qwen+sonnet; was Unknown_592C50

	UIGroupUnknownE8Class(GroupInterface *owner);			// 0x592910 (0x594040)  // NAME 1 neutral [owner 2]: constructor of the class above

	GroupInterface *Owner;							// +0x00 (the constructor's argument)	// NAME 3 agree qwen+sonnet; was Unknown00
	RefCountPtr<RenderObjClass> FormationModel;				// +0x04 (0x5944A0 returns it)	// NAME 3 agree qwen+sonnet; was Unknown04
	RefCountPtr<RenderObjClass> ShipModels[6];			// +0x08 (the eh vector destructor iterator with 0x4740B0)	// NAME 3 agree qwen+sonnet; was Unknown08
	int Unknown20;										// +0x20 (0x592BB0 clears +0x20..+0x28)  // NAME 1 neutral: only zeroed, no reader found
	int Unknown24;										// +0x24  // NAME 1 neutral: only zeroed, no reader found
	int Unknown28;										// +0x28  // NAME 1 neutral: only zeroed, no reader found
	int HighlightedShip;										// +0x2C: the highlighted model's index, -1 for none (0x593180)  // NAME 2 builder; was Unknown2C: index of the highlighted ship, -1 none
	float HighlightTime;									// +0x30 (0x593180: 2.0f)  // NAME 2 builder; was Unknown30: seconds of highlight left
};

#include "ui_symbolchat.h"	// SymbolChatInterface: the symbol chat menu the group window holds at +0xAC (0x64A480)

#define MAX_VISIBLE_GROUP_MEMBERS	5	// the client's FAIL_IF 'Members.size() >= MAX_VISIBLE_GROUP_MEMBERS' compares with 5 (0x596130)

// ui_group.cpp's group window (the main view's +0x1D8; 0xF4 bytes, table 0xAF1C34)
class GroupInterface : public MeshInterfaceClass  // NAME 5 thunk confirmed
{
public:
	GroupInterface(SpaceClientClass *client);						// 0x593BD0 (0xF4 bytes; the main view's 0x50C690)  // NAME 3 agree qwen+sonnet [client]: what 0x50C690 passes
	virtual ~GroupInterface();							// 0x593D70 (slot 0x593D40)
	virtual void One_Time();							// 0x594040 (0x50C690 calls it after construction)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Update_Render();							// 0x5944D0  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x5946D0  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Install_Control_Keys(ControlKeysManager *manager);	// 0x5985A0 (FAIL_IF '!manager')  // NAME 3 agree qwen+sonnet [manager 2 builder]; was Unknown_70: the FAIL_IF's
	virtual void Remove_Control_Keys(ControlKeysManager *manager);	// 0x598720 (FAIL_IF '!manager')	// NAME 5 thunk confirmed [manager 2]; was Set_Control_Keys: override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// 0x595480 (0x50C690: the view, 0)  // NAME 5 thunk confirmed [view 1, arg 2]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Hide_Member_Names();								// 0x5954C0 (the destructor expands it: the NAMEnn_TSI03A styles hidden)  // NAME 2 builder; was Unknown_5954C0: the NAMEnn texts hidden
	private: std::vector<GroupMemberInfoClass *>::iterator Get_Member(const std::string &name); public:	// 0x596090 (the asserts' 'Get_Member(name) != Members.end()')  // NAME 2 builder [name 2]: the asserts'
	void Update_Members();								// 0x5966A0: 0x595530 when a member's presence changed, then every member's timers  // NAME 2 builder; was Unknown_5966A0: rebuild on a presence change, then the timers
	private: void Process_Symbol_Chat(); public:								// 0x596DB0: a picked symbol sent as a group chat line	// NAME 5 thunk probable; was Unknown_596DB0
	void Build_Member_List();								// 0x595530  // NAME 2 builder; was Unknown_595530: builds the member rows
	void Sync_Group_Info(bool all);						// 0x596770 (slot +0x60 passes false)  // NAME 2 builder [all 2]; was Unknown_596770: GroupInfo applied to Members
	void Process_Message_Boxes();								// 0x597650 (slot +0x60, every frame)  // NAME 2 builder; was Unknown_597650: answers of the GROUP_INVITE / GROUP_LEAVE boxes
	void Send_Symbol_Chat(const char *text, bool leader);	// 0x596E20: a group chat line '<S>n owner`text' (FAIL_IFs '!avatar' 1388, '!d_name' 1391)  // NAME 2 builder [text 2, leader 2]; was Unknown_596E20
	void Show_Group_Controls();								// 0x597BF0: the formation buttons shown, GRP_DISBAND / GRP_LEAVE  // NAME 2 builder; was Unknown_597BF0: the formation buttons and panel shown
	void Add_Member(const std::string &name, int id, int position);	// 0x596130 (FAIL_IFs 'Get_Member(name) != Members.end()' 1165, 'Members.size() >= MAX_VISIBLE_GROUP_MEMBERS' 1168)  // NAME 3 agree qwen+sonnet [position 3 agree, id 3 agree]: what it does / neutral
	void Remove_Member(const std::string &name);			// 0x596390 (Get_Member, then 0x596560)  // NAME 3 agree qwen+sonnet: what it does
	private: std::vector<GroupMemberInfoClass *>::iterator Remove_Member(const std::vector<GroupMemberInfoClass *>::iterator &it); public:	// 0x596560 (FAIL_IF 'it == Members.end()' 1198)  // NAME 5 thunk confirmed agree qwen+sonnet [it 2 builder]: what it does / the FAIL_IF's: GroupInterface private helpers, 4 of 5 off slots, chance 4.3e-14
	private: int Get_Member_Slot(int id); public:					// 0x596040: the index of the member with that ID, else -1 (private in the client: the thunk order's `AAEHH`)  // NAME 5 thunk probable [id 3 agree]; was Unknown_596040
	void Enable_Member_Buttons(bool on);						// 0x597000: each member's four gadgets' slot +0x40  // NAME 2 builder [on 2]; was Unknown_597000
	private: int Get_Main_Sort_Level(RefCountPtr<RenderObjClass> model); public:	// 0x597200: the sort level of the model's 'main' sub-object, else 0	// NAME 5 thunk probable [model 3 agree]; was Unknown_597200
	void Set_Bar_Sort_Levels(RefCountPtr<RenderObjClass> model, bool raise);	// 0x597310: the hull / shield bars sorted 2 / 1 above or below the model's 'main'  // NAME 2 builder [model 2, raise 2]; was Unknown_597310
	void Ask_Leave_Group();								// 0x5975D0: the leave / disband question ('GROUP_LEAVE')  // NAME 2 builder; was Unknown_5975D0
	private: bool Is_Formation_Available(); public:						// 0x5979A0: GroupInfo.FormationName is set (private in the client: the thunk order's `AAE_NXZ`)	// NAME 5 thunk probable; was Unknown_5979A0
	private: bool Is_In_Formation(); public:								// 0x597A60: GroupInfo.Formation is not 0 (private in the client: the thunk order's `AAE_NXZ`)	// NAME 5 thunk probable; was Unknown_597A60
	void Show_Member_Symbol(const char *text, const char *name, int leader);	// 0x597080 (CLIENT_CHAT_EVENT 165: a 'group' message '<S>n name`text')  // NAME 2 builder [text 2, name 2, leader 2]; was Unknown_597080
	void Notify_Member_Changed(unsigned id);					// 0x597820 (a ClientGroupEvent of true)  // NAME 2 builder [id 2]; was Unknown_597820: called when a member is added or removed
	void Unknown_5978A0(unsigned id);					// 0x5978A0 (the same)  // NAME 1 neutral [id 2]: same body as Notify_Member_Changed, no caller
	protected: void Emit_Group_Event(unsigned id, bool value); public:		// 0x597920: a ClientGroupEvent for the object (FAIL_IF '!client', line 1594)	// NAME 5 thunk probable [id 3 agree, value 3 agree]; was Unknown_597920
	private: bool Is_Group_Leader(); public:								// 0x597B00: GroupInfo's +0x120 (FAIL_IFs '!client', '!sclient')	// NAME 5 thunk probable; was Unknown_597B00
	void Set_Formation_Active(bool active);					// 0x597B70: SpaceClientClass +0x13C0  // NAME 2 builder [active 2]; was Unknown_597B70: the space client's +0x13C0
	void Hide_Group_Controls();								// 0x597D10 (FAIL_IF '!SymbolChatUI' on +0xAC)  // NAME 2 builder; was Unknown_597D10: the pair of Show_Group_Controls
	void Set_Formation_Buttons_Visible(bool value);						// 0x597E40  // NAME 3 agree qwen+sonnet [value 3 agree]; was Unknown_597E40: stored in +0xF0 (false while +0xF1)
	private: void Update_Formation_Display(); public:								// 0x598370	// NAME 5 thunk probable; was Unknown_598370
	void Clear_Formation_Alert();								// 0x5981B0 (cpacket.cpp: CTA_RESPONSE 189's request type 14, when the player doesn't lead the group)  // NAME 2 builder; was Unknown_5981B0: CTA_RESPONSE type 14
	void Set_Formation_Alert(bool on);						// 0x598200 (CTA_RESPONSE 189's type 15 passes true)  // NAME 2 builder [on 2]; was Unknown_598200: CTA_RESPONSE type 15 flashes the FORMATION button
	void Flash_Assist_Button(int avatar_id);					// 0x5982A0 (CTA_RESPONSE 189's type 17)  // NAME 2 builder [avatar_id 2]; was Unknown_5982A0
	RefCountPtr<SymbolChatInterface> SymbolChatUI;			// +0xAC (FAIL_IF '!SymbolChatUI'; 0x594040 makes it, 0xAC bytes, 0x64A480)  // NAME 5 assert: ui_group.cpp l.1714
	std::vector<GroupMemberInfoClass *> Members;			// +0xB0 (constructed with a count of 0)  // NAME 2 builder [Members]: the asserts'
	UIMeshBttnClass *FormationButtons[9];							// +0xC0 the formation buttons (0x594040)	// NAME 3 agree qwen+sonnet; was Unknown0C0
	RefCountPtr<RenderObjClass> FormationPanel;				// +0xE4 (0x597D10 hides it: slot +0x184)  // NAME 2 builder; was Unknown0E4: the formation_butto sub-object
	UIGroupUnknownE8Class *FormationDisplay;					// +0xE8 (0x594040 news it; the destructor deletes it)  // NAME 2 builder; was Unknown0E8: the formation model with its ships
	float FormationAlertTime;									// +0xEC (0x598200: 15.0f or 0)  // NAME 2 builder; was Unknown0EC: seconds the FORMATION button keeps flashing
	bool AreFormationButtonsVisible;									// +0xF0  // NAME 2 builder; was Unknown0F0
	bool IsStarbaseView;									// +0xF1 (0x5981B0 / 0x598200 / 0x5982A0 / 0x5985A0 do nothing while it is set)  // NAME 2 builder; was Unknown0F1: set only by the starbase view; formation controls off
};

#endif // UI_GROUP_H
