// Earth & Beyond client (reconstruction): app\client\gd_inv_slider.h, the inventory windows' slider (the client's
// gd_inv_slider.cpp per its asserts, 'e:\build\beta\G\app\Client\gd_inv_slider.cpp' at 0xB8D080; this header's name is
// provisional, NAME 1, D137). Laid out from the constructor 0x669FB0 and 0x66A300 (PW1, 2026-11-09).
#ifndef GD_INV_SLIDER_H  // NAME 1 [gd_inv_slider.h]: provisional header name for gd_inv_slider.cpp
#define GD_INV_SLIDER_H

#include "gd_slider.h"		// GadgetSlider
#include "..\..\wwlib\ref_ptr.h"	// RefCountPtr (SlotData)

class InventoryInterface;			// ui_inv.h's inventory window
class SlotDataClass;		// slot_data.h's
class SlotDataEventDataChange;	// slot_data.h's (the signal's event)

// The inventory slider (0x13C bytes, table 0xAFA3F4: the destructor 0x66A160 and slot +0xA4 0x66A2B0 its own; the cargo,
// vault, trade and inventory windows make it)
class GadgetInvSlider : public GadgetSlider	// NAME 5: the client's RTTI (the receiver of the callback 0xAFA3D8: MemberCallback<SlotDataClass, GadgetInvSlider, ...>)
{
public:
	GadgetInvSlider(InventoryInterface *inventory, LayerClass *layer);	// 0x669FB0 (FAIL_IFs '!Inventory' l.34, '!SlotData' l.37)  // NAME 2 builder [inventory 2, layer 2]: the FAIL_IF's
	protected: virtual ~GadgetInvSlider(); public:						// +0x00 0x66A190 (deleting 0x66A160)  // NAME 5 thunk confirmed: virtual protected dtor / ??_G family 21 of 896 slots, chance 1.0e-33
	virtual bool Is_Over(float x, float y);			// +0x30 0x66A280 (the count refreshed, then the base's)  // NAME 1 [x, y]: GadgetClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Set_Value(float val, bool arg2);		// +0xA4 0x66A2B0 (the base's, then the inventory scrolled: 0x62E940)  // NAME 1 [val, arg2]: GadgetSlider's  // NAME 2 d24: override of the NAME 5 virtual
	void Unknown_66A300(int a, int b);					// 0x66A300 (FAIL_IFs '!Inventory' l.90, '!Is_Attached()' l.91: +0x130 / +0x134 by the slider's direction)  // NAME 1 [a, b]: neutral
	void Unknown_66A3C0(bool force);					// 0x66A3C0 (FAIL_IFs l.106 / 108 / 109 / 110: the notches from the inventory's count)  // NAME 3 agree qwen+sonnet [force]: neutral
	void Unknown_66A4E0(SlotDataEventDataChange *event, SlotDataClass *slot_data);	// 0x66A4E0 (FAIL_IF '!event' l.127: the signal's callback)  // NAME 3 agree qwen+sonnet [event, slot_data 1 neutral]: the FAIL_IF's / as ui_slot_data.cpp's
	bool Is_Attached() { return(SliderObject.Peek() != NULL); }	// (inline: the FAIL_IFs '!Is_Attached()')  // NAME 2 builder: the FAIL_IFs'

	InventoryInterface *Inventory;								// +0x128 (FAIL_IF '!Inventory')  // NAME 5 assert: gd_inv_slider.cpp l.34
	RefCountPtr<SlotDataClass> SlotData;				// +0x12C (the inventory's +0x98 through Create_Peek 0x66A530; FAIL_IF '!SlotData')  // NAME 5 assert: gd_inv_slider.cpp l.37
	int SlotsPerNotch;									// +0x130 (FAIL_IF 'SlotsPerNotch <= 0')  // NAME 5 assert: gd_inv_slider.cpp l.109
	int VisibleNotches;									// +0x134 (FAIL_IF 'VisibleNotches <= 0')  // NAME 5 assert: gd_inv_slider.cpp l.110
	int LastCount;											// +0x138 (the inventory's count last seen)  // NAME 3 agree qwen+sonnet; was Count: what it holds
};

#endif // GD_INV_SLIDER_H
