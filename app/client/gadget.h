// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\gadget.h (name assumed from gadget.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\client\gadget.cpp'; the client holds no string of this header)
**
**	The UI kit's gadget: the base of every button, text and slider of the windows (the client's RTTI
**	.?AVGadgetClass@@: SignalBaseClass::MemberCallback<GadgetClass, ...>). Table 0xAF9AF0 (29 slots, +0x30 pure),
**	constructor 0x65ED50, destructor 0x65EE60 (G_ASSERT 'Destroyed'), 0x30 bytes. Its one-line slots
**	0x50A8C0-0x50AAC0 are emitted next to smouse.cpp (inline here). Declared as far as gadget.cpp and intrface.cpp
**	use it (D10); the windows' own stand-ins (ui_*.cpp) are merged into it later.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __GADGET_H  // NAME 2 d24 [gadget.h]: header name assumed from the client's gadget.cpp
#define __GADGET_H

class SignalMap;
class LayerClass;
class InterfaceMemberClass;
class GadgetListManager;
class RenderObjClass;
class UserClickIndicatorClass;
class Vector3;
class UIViewClass;
class AABoxClass;

struct KernelEventClass;  // kernel.h's input event (0x10 bytes): what slots +0x2C / +0x34 get

// The gadgets slots +0x08 to +0x14 answer with (each its own class's 'are you a ...')
class RenderObjGadgetClass;
class RObjProxyGadgetClass;
class SlotDataGadget;
class UIScutProxyGadgetClass;

// Slot +0x64 fills an AABoxClass (0x18 bytes; ret 4 and nothing in eax: an out-parameter): zero in the base,
// 0x660E40 a centre and half extents, textgadg.cpp's 0x6AB080 its text's bounding box member by member




// A gadget's flash (+0x20, 0x10 bytes): the model, its clone in the scene and the click indicator
struct GadgetFlashStruct  // NAME 1: neutral (D10)
{
	GadgetFlashStruct() : Model(NULL), Clone(NULL), Indicator(NULL), WasHovered(false) {}  // NAME 2 builder
	~GadgetFlashStruct();												// 0x660320

	RenderObjClass *Model;												// +0x00 (slot +0x24's)  // NAME 3 agree qwen+sonnet: neutral (D10)
	RenderObjClass *Clone;												// +0x04 (its clone, in the model's scene)  // NAME 1: neutral (D10)
	UserClickIndicatorClass *Indicator;									// +0x08 (0x3C bytes, user_click_indicator.cpp)  // NAME 3 agree qwen+sonnet: neutral (D10)
	bool WasHovered;														// +0x0C (0x6609A0: held)  // NAME 2 builder: Update_Flash sets it once the gadget is hovered in front, and stops the flash when the pointer leaves; was Unknown0C
};

class GadgetClass  // NAME 5: the client's RTTI .?AVGadgetClass@@
{
public:
	// The input flags (RA's GadgetClass::FlagEnum, REDALERT\GADGET.H:100-111: the client's bits are the same; 0x65F780 sets them
	// as RA's GadgetClass::Input does), and E&B's own bits above KEYBOARD
	typedef enum FlagEnum {													// NAME 2 builder [FlagEnum 2]: RA's
		LEFTPRESS    = 0x0001,	// Left mouse button press.  // NAME 2 builder: RA's
		LEFTHELD     = 0x0002,	// Left mouse button is being held down.  // NAME 2 builder: RA's
		LEFTRELEASE  = 0x0004,	// Left mouse button released.  // NAME 2 builder: RA's
		LEFTUP       = 0x0008,	// Left mouse button is being held up.  // NAME 2 builder: RA's
		RIGHTPRESS   = 0x0010,	// Right mouse button press.  // NAME 2 builder: RA's
		RIGHTHELD    = 0x0020,	// Right mouse button is being held down.  // NAME 2 builder: RA's
		RIGHTRELEASE = 0x0040,	// Right mouse button released.  // NAME 2 builder: RA's
		RIGHTUP      = 0x0080,	// Right mouse button is being held up.  // NAME 2 builder: RA's
		KEYBOARD     = 0x0100,	// Keyboard input processing (maybe).  // NAME 2 builder: RA's (0x65F780: any other key)
		SHIFTHELD    = 0x0200,	// E&B: the event's shift bit (0x65F780: Is_Shift)  // NAME 2 builder
		CTRLHELD     = 0x0400,	// E&B: the event's ctrl bit (0x65F780: Is_Ctrl)  // NAME 2 builder
		ALTHELD      = 0x0800,	// E&B: the event's alt bit (0x65F780: Alt)  // NAME 2 builder
		WHEEL        = 0x1000	// E&B: a mouse wheel key, 0x101 / 0x102 (0x65F780)  // NAME 2 builder
	} FlagEnum;

	GadgetClass(unsigned int mask);										// 0x65ED50 (+0x10 Flags; the id from the counter 0xB8C9E0)  // NAME 2 builder [mask 2]: RA's GadgetClass(..., unsigned flags, ...) (REDALERT\GADGET.H)
	protected: virtual ~GadgetClass(); public:												// +0x00 0x65EE60 (G_ASSERT 'Destroyed'; deleting 0x65EDD0)  // NAME 5 thunk probable
	protected: virtual void On_Destroy(); public:											// +0x04 0x65EF90 (empty; Destroy calls it before the delete)	// NAME 5 thunk confirmed; was Unknown_04
	virtual RenderObjGadgetClass *As_RObjGadget() { return(NULL); }		// +0x08 0x50A8C0 (the first of five 'are you a ...' slots, +0x08 to +0x1C: NULL here, the gadget itself in the class that is one; this one gd_robj.h's RenderObjGadgetClass, 0x51AD20)  // NAME 2: what it answers (D239: named after the client's FAIL_IF '!gadget->As_SlotDataShortcutGadget()' of the same family)
	virtual RObjProxyGadgetClass *As_RObjProxyGadget() { return(NULL); }								// +0x0C 0x50A8E0 (gd_proxy.h's RObjProxyGadgetClass answers this one: 0x66B510)  // NAME 2: what it answers (D239: named after the client's FAIL_IF '!gadget->As_SlotDataShortcutGadget()' of the same family)
	virtual SlotDataGadget *As_SlotDataGadget() { return(NULL); }								// +0x10 0x50A900 (gd_slot_data.h's SlotDataGadget answers this one: 0x670740)  // NAME 3 agree qwen+sonnet: what it answers (D239: named after the client's FAIL_IF '!gadget->As_SlotDataShortcutGadget()' of the same family)
	virtual UIScutProxyGadgetClass *As_UIScutProxyGadget() { return(NULL); }								// +0x14 0x50A920 (the shortcut bar's proxy button, gd_scut_proxy.h's UIScutProxyGadgetClass, answers this one: 0x66CA10, ui_scut.cpp's 0x610F30)  // NAME 2: what it answers (D239: named after the client's FAIL_IF '!gadget->As_SlotDataShortcutGadget()' of the same family)
	virtual GadgetClass *As_ViewButton() { return(NULL); }								// +0x18 0x50A940 (the rectangle gadget of constructor 0x6B56A0, table 0xAFE0C4, answers this one: 0x6B57B0)  // NAME 2 builder: what it answers (the As_ family); thunk miss; was Unknown_18
	virtual GadgetClass *As_StarbaseViewButton() { return(NULL); }								// +0x1C 0x50A960 (the rectangle gadget of constructor 0x6B6050, table 0xAFE174, answers this one: 0x6B60A0)  // NAME 2 builder: what it answers (the As_ family); thunk miss; was Unknown_1C
	virtual void Update_Tooltip(bool current) {}									// +0x20 0x50A980  // NAME 5 thunk confirmed [current 2 builder]; was Unknown_20: with SlotDataGadget's 0x670990, joint chance 3.2e-6 (SL, run 2026-12-04); current: true for the gadget the tooltip turns to, false for the one it leaves
	virtual RenderObjClass *Get_Flash_Model(Vector3 *position, float *frame, bool indicator) { return(NULL); }	// +0x24 0x50A9A0 (the flash's model, where it is and its animation frame)  // NAME 2 builder [position 2, frame 2, indicator 2]: the model Start_Flashing and Update_Flash flash; thunk miss; was Unknown_24
	virtual void Set_Layer(LayerClass *layer) {}						// +0x28 0x50A9C0 (the windows pass their layer)  // NAME 2 builder [layer 2]: the overrides put their cursor or model into the layer's scene; thunk miss; was Unknown_28
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x2C 0x65F4B0 (the event gets the id; the peer's slot +0x44: RA's ControlClass::Action, CONTROL.CPP:122-145)	// NAME 2 builder [event 2, x 2, y 2, mask 2]
	virtual bool Is_Over(float x, float y) = 0;						// +0x30 (pure; 0x65F780: the pointer over the gadget)  // NAME 5 thunk confirmed [x 1, y 1]: what 0x65F780 passes
	virtual bool Clicked_On(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x34 0x65F500 (flags &= Flags, then slot +0x2C)  // NAME 2 builder [event 2, x 1 neutral, y 1 neutral, mask 2]; was Unknown_34: RA's GadgetClass::Clicked_On, the same body (REDALERT\GADGET.CPP:193-215: flags &= Flags, then Action); thunk miss (the event type's name is unproven)
	virtual int Unknown_38() { return(0); }								// +0x38 0x50A9E0  // NAME 1 neutral: returns 0, no override and no caller found
	virtual int Unknown_3C(int arg) { return(0); }						// +0x3C 0x50AA00  // NAME 1 neutral [arg 1]: returns 0, no override and no caller found
	virtual void Enable(bool on);									// +0x40 0x65F640 (bit 5 of +0x2C; off: the held gadgets and the flash cleared)  // NAME 5 thunk confirmed [on 1]
	virtual void Peer_To_Peer(unsigned int mask, KernelEventClass *event, GadgetClass *gadget) {}	// +0x44 0x50AA20 (slot +0x2C: a peer gadget's event)  // NAME 2 builder [mask 2, event 2, gadget 2]; was Unknown_44: RA's GadgetClass::Peer_To_Peer(unsigned flags, KeyNumType &key, ControlClass &whom), the same arguments in the same order; thunk miss (the event type's name is unproven)
	virtual void Set_Peer(GadgetClass *peer) { Peer = peer; }		// +0x48 0x50AA40  // NAME 5 thunk probable [peer 2]; was Set_Owner: RA's ControlClass::Make_Peer sets the same Peer
	virtual GadgetClass *Peek_Peer() { return(Peer); }					// +0x4C 0x50AA60  // NAME 5 thunk probable; was Get_Owner
	virtual void Unknown_50() {}										// +0x50 0x50AA80  // NAME 1 neutral: empty here; camctl's override calls its control's slot +0x04 when the pointer leaves the band
	virtual void Add_To_Manager(GadgetListManager *manager, InterfaceMemberClass *iface);	// +0x54 0x6600F0 (FAIL_IF '!manager': onto the manager, 0x661700; 'InList')  // NAME 2 builder [manager 2, iface 2]: puts the gadget on the manager; thunk miss (Add, Add_To_List, Add_To_Manager); was Unknown_54
	virtual void Remove(GadgetListManager *manager);			// +0x58 0x660140 (FAIL_IF '!manager': off the manager, 0x6617E0)  // NAME 5 thunk confirmed [manager 2]; was Unknown_58: this and RenderObjGadgetClass's override both hit
	virtual int Get_ID() { return(Id); }								// +0x5C 0x50AAA0  // NAME 5 thunk probable; was Get_Id: RA's ControlClass::Get_ID
	virtual bool Is_Enabled() const { return(Enabled); }					// +0x60 0x50AAC0 (bit 5 of +0x2C: slot +0x40's)  // NAME 5 thunk probable: gd_key_press.cpp's FAIL_IF 'Is_Enabled()' l.135, where it calls this slot
	virtual void Get_Bounding_Box(AABoxClass &box) const;							// +0x64 0x6602F0 (zero)  // NAME 5 thunk [box 3 agree]: what it fills / thunk order probable, binary.md 5.11
	protected: virtual bool Sticky_Acquire();											// +0x68 0x6601E0 (G_ASSERT '*sticky == NULL': stuck on the last event's button)  // NAME 5 thunk confirmed; was Unknown_68: protected, as the client's ?Sticky_Acquire@GadgetClass@@MAE_NXZ (with TextEditorGadget's override); RA's Sticky_Process on LEFTPRESS
	virtual void Sticky_Release(); public:											// +0x6C 0x660250 (G_ASSERT '*sticky == this': released)  // NAME 5 thunk confirmed; was Unknown_6C: protected, as the client's ?Sticky_Release@GadgetClass@@MAEXXZ (with TextEditorGadget's override); RA's Sticky_Process on LEFTRELEASE
	protected: virtual void Clear_Sticky(); public:											// +0x70 0x6602C0 (both held gadgets' slot +0x6C)  // NAME 5 thunk probable; was Delete

	static void Destroy(GadgetClass *del_me);							// 0x65EED0 (FAIL_IF '!del_me': DestroyGadgetEvent, slot +0x40 off, 'Destroyed', slot +0x04, deleted)  // NAME 2: describes what it does; NAME 2 [del_me]: the FAIL_IF's
	static SignalMap &Get_Gadget_Signals();									// 0x65ECE0: the function-local static 0xBE5EE8 (DestroyGadgetEvent, FlashingGadgetEvent)  // NAME 2 builder; was Get_Signal_Map: order-fit, 36 names tried; the old name is refused by its thunk slot 0x40A993
	static void Set_Tooltip(GadgetClass *gadget, const char *section, const char *entry, ...);	// 0x65EFB0 (tooltip.ini; ui_group.cpp: "UI_FORMATION", "HELP")  // NAME 3 agree qwen+sonnet [gadget 1 neutral, section 1 neutral, entry 1 neutral]: describes what it does / INIClass's
	void Set_ToolTip(const char *text);								// 0x65F2D0 (the tooltip's text; ui_chat_panel.cpp passes NULL)  // NAME 5 thunk probable [text 2] ; was Set_Unknown14
	const char *Get_Tooltip_Text();										// 0x65F320  // NAME 3 agree qwen+sonnet; was Get_Unknown14: neutral (D10): the member it returns
	static void Set_Tooltip_Name(GadgetClass *gadget, const char *format, ...);	// 0x65F340 ('_%d' after the name)  // NAME 2: describes what it does; NAME 1 [gadget, format]: neutral
	static GadgetClass *Find_Under_Pointer(GadgetListManager *manager, bool enabled_only, bool topmost);	// 0x65F5F0 (FAIL_IF '!manager': the manager's 0x661AA0)  // NAME 2 builder [manager 2, enabled_only 2, topmost 2]: the manager's first gadget under the pointer; was Unknown_65F5F0
	static KernelEventClass Process_Input(GadgetListManager *manager);	// 0x65F780 (the input queue's next event to the manager's gadgets)  // NAME 3 agree qwen+sonnet [manager 1 neutral]: describes what it does / neutral
	void Set_Sort_Order(int order);										// 0x65FFA0 (+0x0C; ui_group.cpp passes -1)	// NAME 5 thunk probable [order 2]; was Unknown_65FFA0
	void Set_Relative_Sort_Order(int offset, GadgetClass *gadget);					// 0x65FFC0 (+0x0C: the gadget's, or this one's, plus arg)  // NAME 2 builder [offset 2, gadget 2]: sort order = that gadget's (or its own) plus offset; was Unknown_65FFC0
	void Set_First_Sort_Group(bool on);									// 0x65FFF0 (FAIL_IF 'InList', 'LastSortGroup')  // NAME 2: the FAIL_IFs; NAME 1 [on]: neutral
	void Set_Last_Sort_Group(bool on);									// 0x660070 (FAIL_IF 'InList', 'FirstSortGroup')  // NAME 2: the FAIL_IFs; NAME 1 [on]: neutral
	void Start_Flashing(bool indicator, UIViewClass *view);				// 0x6603A0 (G_ASSERT '!Flash': the flash started; ui_group.cpp)	// NAME 5 thunk probable [indicator 1, view 1]; was Unknown_6603A0
	void Stop_Flashing();												// 0x6607D0 (the flash stopped, FlashingGadgetEvent)	// NAME 5 thunk probable; was Unknown_6607D0
	void Update_Flash_Transform();												// 0x6608F0 (the flash's clone to the model's transform)	// NAME 5 thunk probable; was Unknown_6608F0
	bool Is_Double_Clicked() const;												// 0x660940	// NAME 5 thunk probable; was Is_Unknown2C_00: (D10)
	InterfaceMemberClass *Get_Interface() { return(Interface); }				// (inline: gadget_list_manager.cpp's 0x661BB0 copies it)  // NAME 3 agree qwen+sonnet: neutral (D10): what it returns
	bool Is_Mouse_Over() { return(IsMouseOver); }					// (inline: gadget_list_manager.cpp's 0x661AA0)  // NAME 3 agree qwen+sonnet; was Is_Unknown2C_02: neutral (D10)
	bool Is_Hovered_Front() { return((bool)(Is_Mouse_Over() ? IsFrontHover : 0)); }	// (inline, one word load: Update_Flash 0x6609A0, ui_talkt.cpp's 0x64E7A0)  // NAME 3 agree qwen+sonnet; was Is_Unknown2C_02_03: neutral (D10)
	bool Is_Topmost_Under_Pointer() { return(IsTopmostUnderPointer); }					// (inline: 0x661AA0)  // NAME 2 builder: the first gadget in the list under the pointer; was Is_Unknown2C_04
	bool Is_Tooltip_Quick() { return(IsTooltipQuick); }					// (inline: tooltip.cpp's 0x6AB5B0 / 0x6AB930, the short delay)  // NAME 2 builder: tooltip.cpp shortens the delay from 1200 to 30; was Is_Unknown2C_06
	bool Is_Tooltip_Changed() { return(TooltipChanged); }					// (inline: tooltip.cpp's 0x6AB5B0, the tooltip changed)  // NAME 3 agree qwen+sonnet; was Is_Unknown2C_07: neutral (D10)
	bool Is_Tooltip_Shown() { return(IsTooltipShown); } inline bool Is_Held();	// (inline: gd_slot_data.cpp's 0x671150; Is_Held: inline, below: gd_text_editor.cpp 0x6720A0)  // NAME 2 builder: its tooltip window is up (Is_Held: either button sticks on it); was Is_Unknown2C_08
	bool Is_First_Sort_Group() { return(FirstSortGroup); }				// (inline: 0x661BB0)  // NAME 2: as Set_First_Sort_Group
	bool Is_Last_Sort_Group() { return(LastSortGroup); }				// (inline: 0x661BB0)  // NAME 2: as Set_Last_Sort_Group
	void Set_Selected(bool on) { IsSelected = on; }						// (inline: +0x2C bit 11; 0x61BD80 exact at 0x61BAC0/0x61BCE0, twin ui_shipcust.cpp exact at 0x6257A0/0x6259C0)  // NAME 2 builder [on 2]: sets IsSelected
	void Update_Double_Click();											// 0x660960 (bit 0, with +0x28's half second)  // NAME 2 builder: a second press within half a second sets IsDoubleClicked; was Toggle_Unknown2C_00
	void Update_Flash();												// 0x6609A0 (FAIL_IF '!Flash': the flash's frame)	// NAME 3 agree qwen+sonnet; was Unknown_6609A0

	int Id;																// +0x04 (from the counter 0xB8C9E0; slot +0x5C)  // NAME 2: what slot +0x2C writes into the event
	InterfaceMemberClass *Interface;											// +0x08 (slot +0x54's interface; 0x65F780 emits GadgetGroupToFrontEvent with it)  // NAME 2 builder
	int SortOrder;														// +0x0C (0x65FFA0 / 0x65FFC0)  // NAME 2 builder: Set_Sort_Order's member; was Unknown0C
	unsigned int Flags;													// +0x10 (the constructor's; slot +0x34 masks with it)  // NAME 2 builder; was Mask: RA's GadgetClass::Flags (the FlagEnum bits it accepts)
	char *Tooltip;													// +0x14 (the tooltip's text: 0x65EFB0, 0x65F2D0; 0x65F320 returns it)  // NAME 2 builder: the text Set_ToolTip stores; was Unknown14
	GadgetClass *Peer;													// +0x18 (slots +0x48 / +0x4C; slot +0x2C calls its +0x44)  // NAME 2 builder; was Owner: RA's ControlClass::Peer (set by Set_Peer, told by slot +0x2C, RA's Action)
	int Unknown1C;														// +0x1C  // NAME 1 neutral: the constructor clears it, no reader found
	GadgetFlashStruct *Flash;											// +0x20 (the asserts' '!Flash')  // NAME 5 assert: gadget.cpp l.864
	char *TooltipName;													// +0x24 (the tooltip's name, '%s_%s': 0x65F340)  // NAME 2 builder: what Set_Tooltip_Name stores; was Unknown24
	float DoubleClickTimer;													// +0x28 (slot +0x34: a timer, 0.5 when bit 0 is set)  // NAME 2 builder: half a second after a left press, counted down; was Unknown28
	unsigned int IsDoubleClicked : 1;										// +0x2C bit 0 (slot +0x34 toggles it)  // NAME 2 builder: Is_Double_Clicked's bit; was Unknown2C_00
	unsigned int InList : 1;											// +0x2C bit 1 (FAIL_IF 'InList'; slot +0x54 sets it)  // NAME 2 builder: the FAIL_IFs'
	unsigned int IsMouseOver : 1;										// +0x2C bit 2 (0x65F780: under the pointer; the windows' mouse-over sound)  // NAME 2 builder: Is_Mouse_Over's bit; was Unknown2C_02
	unsigned int IsFrontHover : 1;										// +0x2C bit 3  // NAME 2 builder: set on the front enabled gadget under the pointer (Is_Hovered_Front); was Unknown2C_03
	unsigned int IsTopmostUnderPointer : 1;										// +0x2C bit 4  // NAME 2 builder: set on the first gadget in the list under the pointer; was Unknown2C_04
	unsigned int Enabled : 1;										// +0x2C bit 5 (slot +0x40 / +0x60 Is_Enabled; the constructor sets it)	// NAME 3 agree qwen+sonnet; was Unknown2C_05
	unsigned int IsTooltipQuick : 1;										// +0x2C bit 6  // NAME 2 builder: the buff gadget sets it while hovered, the tooltip delay is short; was Unknown2C_06
	unsigned int TooltipChanged : 1;										// +0x2C bit 7 (the tooltip changed)	// NAME 3 agree qwen+sonnet; was Unknown2C_07
	unsigned int IsTooltipShown : 1;										// +0x2C bit 8  // NAME 2 builder: Show_Window sets it, Hide_Window clears it; was Unknown2C_08
	unsigned int Destroyed : 1;											// +0x2C bit 9 (G_ASSERT 'Destroyed')  // NAME 2 builder: the assert's
	unsigned int HighlightDisabled : 1;										// +0x2C bit 10 (0x6603A0: no model)  // NAME 2 builder: skips the flash model and the emissive highlight; nothing sets it; was Unknown2C_0A
	unsigned int IsSelected : 1;										// +0x2C bit 11 (0x6609A0: the flash stays)	// NAME 3 agree qwen+sonnet; was Unknown2C_0B
	unsigned int FirstSortGroup : 1;									// +0x2C bit 12 (FAIL_IF 'FirstSortGroup')  // NAME 2 builder: the FAIL_IF's
	unsigned int LastSortGroup : 1;										// +0x2C bit 13 (FAIL_IF 'LastSortGroup')  // NAME 2 builder: the FAIL_IF's
	unsigned int Unknown2C_0E : 18;										// +0x2C bits 14-31 (the constructor leaves them)  // NAME 1 neutral: unused bits, the constructor leaves them
};

// The gadget intrface.cpp news for a partial deactivation (0x40 bytes, constructor 0x660D30, table 0xAF9B80)
class Gadget2DClass : public GadgetClass  // NAME 5 thunk confirmed; was RectangleGadgetClass
{
public:
	Gadget2DClass(int x, int y, int width, int height, int mask);	// 0x660D30 (intrface.cpp passes 0, 0, 0, 0, 0)  // NAME 2 builder [x 2, y 2, width 2, height 2, mask 2]: the 640 x 480 rectangle and the base's mask; was a, b, c, d, e
	virtual bool Is_Over(float x, float y);							// +0x30 0x660DD0  // NAME 5 thunk confirmed [x 2 builder, y 2 builder]: override of GadgetClass's confirmed Is_Over family
	virtual void Get_Bounding_Box(AABoxClass &box) const;							// +0x64 0x660E40  // NAME 2 d24 [box 3 agree]: what it fills / override of the NAME 5 virtual

	float X;															// +0x30 (the constructor's a / 640: 0x660DD0's test, 0x660E40's box)  // NAME 2 builder: rectangle coordinate or extent used by the hit test
	float Y;															// +0x34 (b / 480)  // NAME 2 builder: rectangle coordinate or extent used by the hit test
	float Width;														// +0x38 (c / 640)  // NAME 2 builder: rectangle coordinate or extent used by the hit test
	float Height;														// +0x3C (d / 480)  // NAME 2 builder: rectangle coordinate or extent used by the hit test
};

class DestroyGadgetEvent  // NAME 5: the client's RTTI .?AVDestroyGadgetEvent@@
{
};

class FlashingGadgetEvent  // NAME 5: the client's RTTI .?AVFlashingGadgetEvent@@
{
public:
	FlashingGadgetEvent(GadgetClass *gadget) : Gadget(gadget) {}		// NAME 1 [gadget]: neutral

	GadgetClass *Gadget;												// +0x00  // NAME 1: neutral (D10)
};

class GadgetGroupToFrontEvent  // NAME 5: the client's RTTI .?AVGadgetGroupToFrontEvent@@
{
public:
	GadgetGroupToFrontEvent(InterfaceMemberClass *iface) : Interface(iface) {}  // NAME 1 neutral [iface 1]: neutral

	InterfaceMemberClass *Interface;											// +0x00  // NAME 1: neutral (D10)
};

extern GadgetClass *LeftStuckOn;										// 0xBE5F24 (held by the first button: slot +0x68)  // NAME 2 builder (RA's StuckOn); was Unknown_BE5F24
extern GadgetClass *RightStuckOn;										// 0xBE5F28 (held by the second button)  // NAME 2 builder (RA's StuckOn); was Unknown_BE5F28
inline bool GadgetClass::Is_Held() { return(LeftStuckOn == this || RightStuckOn == this); }	// NAME 2 builder

extern KernelEventClass LastProcessedEvent;	// 0xBE5EB0 (gadget.cpp's 0x65F780: the last input event)  // NAME 2 builder; was Unknown_BE5EB0: order-fit, 25 names tried
extern unsigned int LastEventMask;	// 0xBE5F34 (gadget.cpp's: the event mask; slot +0x2C, the key modifiers)  // NAME 2 builder: the mask of the last event a gadget took; was Unknown_BE5F34

#endif // __GADGET_H
