// Earth & Beyond client (reconstruction): app\client\ui_slot_data.h, the slot windows' base (the client's ui_slot_data.cpp
// per its asserts, 'e:\build\beta\G\app\Client\ui_slot_data.cpp'; this header's name is provisional, NAME 1, D137). The
// class's name is the client's RTTI (MemberCallback<SlotDataClass, SlotDataInterface, ...> 0xB8A5F0); laid out from the
// constructor 0x62DE80 (UI1, 2026-11-09), its functions in ui_slot_data.cpp (SK1, 2026-11-09).
#ifndef UI_SLOT_DATA_H  // NAME 1 [ui_slot_data.h]: provisional header name for ui_slot_data.cpp
#define UI_SLOT_DATA_H

#include <vector>
#include <string>
#include "intrface.h"
#include "..\..\wwlib\ref_ptr.h"

class SpaceClientClass;
class RenderObjClass;
class SlotDataGadget;		// gd_slot_data.h's slot gadgets (+0x88)
class SlotDataClass;			// slot_data.h's (+0x98)
class SlotDataEventDataChange;	// slot_data.h's (the signal's event)
struct KernelEventClass;
class ShortcutGadgetsInterface;		// ui_scut_gadgets.h's (+0x84)
class DragSlotDataClass;		// drag_slot_data.cpp's (+0xA0)
class SlotInfoInterface;			// ui_slot_info.h's (+0x9C)

// ui_slot_data.cpp's slot window (0xBC bytes, constructors 0x62DE80 / 0x62DD20, destructor 0x62E320 (deleting 0x62DE50);
// tables 0xAF7F5C / 0xAF7F50 / 0xAF7F44; slots +0x88, +0xA4 and +0xA8 are _purecall)
class SlotDataInterface : public InterfaceMemberClass	// NAME 5: the client's RTTI (MemberCallback<SlotDataClass, SlotDataInterface, ...>)
{
public:
// (the stand-in build's empty-window constructor went with it, 2026-11-21)



	protected: SlotDataInterface(SpaceClientClass *client); public:					// 0x62DE80  // NAME 5 thunk confirmed [client]: neutral: protected ctor / dtor family (S2) 8 of 800 slots, chance 1.1e-10
	SlotDataInterface(UIViewClass *view, SceneClass *scene);	// 0x62DD20 (no caller found)  // NAME 1 neutral [view 1, scene 2]: InterfaceMemberClass's (scene was int unknown)
	protected: virtual ~SlotDataInterface(); public:						// 0x62E320  // NAME 5 thunk confirmed: virtual protected dtor / ??_G family 21 of 896 slots, chance 1.0e-33
	virtual void One_Time();							// 0x62DF90 (FAIL_IF '!SlotData' l.149, G_ASSERT 'SelectedHilight' l.160)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x62E7C0  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x62E800	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x62E870  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual void Update_Inactive();	// 0x62E890  // NAME 5 thunk confirmed; was Unknown_64
	virtual bool Process_Input(int key);					// 0x62E850 (true)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// 0x62E660  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	virtual SlotDataClass *Unknown_88() = 0;			// +0x88 (ui_inv.cpp's 0x59FA00: a new InvDataClass; ui_skills.cpp's 0x62D270)
	virtual InterfaceMemberClass *Unknown_8C() { return(this); }	// +0x8C 0x549760 (inline)  // NAME 1 neutral
	virtual InterfaceMemberClass *Unknown_90() { return(NULL); }	// +0x90 0x549780 (inline: the inventory windows' answer, slot_data_render.cpp's factory)  // NAME 1 neutral
	virtual InterfaceMemberClass *Unknown_94() { return(NULL); }	// +0x94 0x585160 (inline: the skill windows' answer, slot_data_render.cpp's factory)  // NAME 1 neutral
	virtual bool Unknown_98(SlotDataGadget *gadget, KernelEventClass *event, unsigned int mask);	// +0x98 0x62E8B0 (a right press: the slot's information)  // NAME 1 neutral [gadget 2 builder, event 2 builder, mask 1 neutral]: what SlotDataGadget's 0x670B20 passes
	virtual bool Unknown_9C(int slot, bool arg) { return(false); }  // NAME 1 neutral [slot 1 neutral, arg 1 neutral]: +0x9C 0x62DE30 (false)
	virtual bool Unknown_A0(SlotDataGadget *gadget) { return(true); }	// +0xA0 0x585180 (inline)  // NAME 1 [gadget]: what 0x62E8B0 passes
	virtual void Unknown_A4(std::string &name, int index, int arg) = 0;	// +0xA4 (ui_inv.cpp's 0x59FB20: the name and '_%d'; 0x62EB90 passes the slot and the button)  // NAME 1 [name, index, arg]: what 0x59FB20 does with them (arg unused)
	virtual const char *Unknown_A8() = 0;				// +0xA8 (ui_inv.cpp's 0x5851C0: its +0xCC; the skill windows' 'Skills')
	virtual SlotDataGadget *Unknown_AC(RenderObjClass *robj, const int *slot);	// +0xAC 0x62EF80 (FAIL_IFs l.701 / 704 / 711: a button made for the model)  // NAME 1 [robj, slot]: neutral (ui_mount.cpp passes a button's sub-object and NULL)
	virtual void Unknown_B0();							// +0xB0 0x62ED40 (every button's slot from UnknownA8 on)
	virtual void Unknown_B4(int slot, int index);		// +0xB4 0x62EB90 (FAIL_IF '!gadget' l.565: one button's slot and tooltip)  // NAME 1 [slot, index]: neutral
	virtual void Set_Buttons_Enabled(bool arg);					// +0xB8 0x62EE10 (FAIL_IF '!gadget' l.655: every button's +0xA8)  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_B8: neutral
	protected: virtual void Remove_Buttons(); public:							// +0xBC 0x62EEA0 (the buttons destroyed)  // NAME 5 thunk probable; was Unknown_BC
	virtual bool Unknown_C0(RefCountPtr<RenderObjClass> &robj, const char *format, int count);	// +0xC0 0x62F260 (+0xC4's)  // NAME 1 [robj, format, count]: neutral
	protected: virtual bool Create_Buttons(RenderObjClass *robj, const char *format, int count); public:	// +0xC4 0x62F190 (FAIL_IF '!bttn' l.761: a button for each named sub-object)  // NAME 5 thunk probable [robj 1 neutral, format 1 neutral, count 1 neutral]; was Create_Slots
	virtual void Highlight_Selected();							// +0xC8 0x62F300 (the selection's highlight; the trade window calls it after setting +0xB4 to -1)  // NAME 5 thunk probable; was Unknown_C8
	virtual void Unknown_CC();							// +0xCC 0x62E580 (the slots changed: from the top)
	virtual void Unknown_D0();							// +0xD0 0x62E5B0 (+0xB8(false))
	void Create_Shortcut_UI();								// 0x62E150 (FAIL_IF 'ShortcutUI' l.172, G_ASSERT '!Is_Active()' l.173: the shortcut bar)	// NAME 3 agree qwen+sonnet; was Unknown_62E150
	void Slot_Data_Changed(SlotDataEventDataChange *event, SlotDataClass *slot_data);	// 0x62E5D0 (FAIL_IFs '!event' l.236, 'SlotData != slot_data' l.237)  // NAME 2: as ui_slot_scut.cpp's; NAME 2 builder [event, slot_data]: the FAIL_IFs'
	bool Scroll_To_Notch(unsigned int notches, unsigned int notch_size);	// 0x62E940 (FAIL_IFs l.452 / 453)  // NAME 3 agree qwen+sonnet [notch_size 2 builder, notches 1 neutral]; was Unknown_62E940: the FAIL_IFs' / neutral
	bool Scroll_Up(int notches, unsigned int notch_size);	// 0x62E9E0 (FAIL_IFs l.479 / 480: up)  // NAME 3 agree qwen+sonnet [notch_size 2 builder, notches 1 neutral]; was Unknown_62E9E0: the FAIL_IFs' / neutral
	bool Scroll_Down(unsigned int notches, unsigned int notch_size);	// 0x62EAA0 (FAIL_IFs l.511 / 512: down)  // NAME 3 agree qwen+sonnet [notch_size 2 builder, notches 1 neutral]; was Unknown_62EAA0: the FAIL_IFs' / neutral
	void Set_Visible_Button_Count(int count);						// 0x62EDC0 (VisibleButtons, at most the buttons)  // NAME 3 agree qwen+sonnet [count 1 neutral]; was Unknown_62EDC0: neutral
	SlotDataGadget *Get_Button(unsigned int idx);	// 0x62F290 (FAIL_IF 'idx >= Buttons.size()' l.780)  // NAME 3 agree qwen+sonnet [idx 2 builder]; was Unknown_62F290: the FAIL_IF's
	void Unknown_62F4D0(RefCountPtr<RenderObjClass> &robj, int id);	// 0x62F4D0 (FAIL_IF '!robj' l.822: a back gadget; the attributes tab passes its 'new_frame' and 0x138C)  // NAME 1 [robj 5 assert, id, Unknown_62F4D0 1]: neutral
	void Set_Drag_Enabled(bool on);						// 0x62F5B0 (AllowDrag and every button's 0x670C90)  // NAME 3 agree qwen+sonnet [on 1 neutral]; was Unknown_62F5B0: neutral
	void Set_Filter(const char *name);				// 0x62F620 (a name into every button's render)  // NAME 5 thunk probable [name 1 neutral]; was Unknown_62F620: chance 0.0027 (SL, run 2026-12-04)

	ShortcutGadgetsInterface *ShortcutUI;					// +0x84 (0x62E150 news it: FAIL_IF 'ShortcutUI' l.172; ui_inv.cpp's 0x5A0740 makes the shortcut)  // NAME 5 assert: ui_slot_data.cpp l.172
	std::vector<SlotDataGadget *> Buttons;		// +0x88 (the slots' gadgets: the trade window's 0x652890 reads 0..4 as '!bttn')  // NAME 2 builder: the FAIL_IF 'idx >= Buttons.size()'
	SlotDataClass *Get_Slot_Data() { return(SlotData); }	// (ui_slot_scut.cpp: an inline layer with no code of its own)  // NAME 2 builder: what it returns
	SlotDataClass *SlotData;							// +0x98 (referenced; FAIL_IF '!SlotData' l.149)  // NAME 2 builder: the FAIL_IF's
	SlotInfoInterface *SlotInfo;							// +0x9C (referenced: ui_slot_info.cpp's 0x630280 makes it)  // NAME 3 agree qwen+sonnet; was Unknown9C: neutral (D10)
	DragSlotDataClass *SlotDrag;						// +0xA0 (0x62DF90 news it, drag_slot_data.cpp's 0x6851B0)  // NAME 3 agree qwen+sonnet: ui_skills.cpp's assert 'from_slot != SlotDrag->Get_Slot()'
	RenderObjClass *SelectedHilight;					// +0xA4 ('select01', referenced)  // NAME 5 assert: ui_slot_data.cpp l.160
	int UnknownA8;										// +0xA8 (the first slot shown)  // NAME 1: neutral (D10)
	int VisibleButtons;									// +0xAC  // NAME 5 assert: ui_slot_data.cpp l.453
	int UnknownB0;										// +0xB0 (-1: the buttons' 0x65FFA0)
	int SelectedSlot;										// +0xB4 (the selected slot, -1 none: the trade window sets -1 before slot +0xC8)  // NAME 3 agree qwen+sonnet; was UnknownB4: neutral (D10)
	unsigned char ClickSelects : 1;						// +0xB8 bit 0 (ui_inv.cpp's 0x5A05B0: a click selects)  // NAME 3 agree qwen+sonnet; was UnknownB8_0: neutral (D10)
	unsigned char DropTractors : 1;						// +0xB8 bit 1 (ui_inv.cpp's 0x59FE30: a drop tractors)  // NAME 3 agree qwen+sonnet; was UnknownB8_1: neutral (D10)
	unsigned char AllowDrag : 1;						// +0xB8 bit 2 (ui_inv.cpp's 0x5A05B0: a drag starts)  // NAME 3 agree qwen+sonnet; was UnknownB8_2: neutral (D10)
	unsigned char UnknownB8_3 : 1;						// +0xB8 bit 3 (the constructor: set; 0x62EB90: empty buttons hidden)  // NAME 1: neutral (D10)
};

#endif // UI_SLOT_DATA_H
