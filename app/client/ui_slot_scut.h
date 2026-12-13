// Earth & Beyond client (reconstruction): app\client\ui_slot_scut.h. The header's name is provisional (NAME 2: the client has
// only ui_slot_scut.cpp's __FILE__ 0xB8A74C). The class is laid out from its constructor 0x630490 and destructor 0x6307B0.
#ifndef UI_SLOT_SCUT_H
#define UI_SLOT_SCUT_H

#include <set>
#include "intrface.h"
#include "gadget.h"
#include "gd_robj.h"
#include "..\shared\unknown_signalbase.h"
#include "ui_scut_gadgets.h"

class SlotDataInterface;
// (gd_slot_data.h's stand-in SlotDataIFaceClass went, 2026-12-02: its slots take SlotDataInterface)

#include "slot_data.h"		// SlotDataClass (0x6A7420), SlotDataEventDataChange
#include "slot_data_render.h"	// SlotDataRenderClass, Unknown_6A90A0 (0x6A90A0)
#include "gd_slot_data.h"	// SlotDataGadget, SlotDataShortcutGadget (0x670E30)
#include "ui_slot_data.h"	// SlotDataInterface (0x62DE80)

// The shortcut gadgets of a slot interface's slots (0x60 bytes, table 0xAF82A8; 0x62E150 makes it). The name is the client's RTTI:
// MemberCallback<SlotDataClass, SlotDataShortcutInterface, ...> 0xB8A7C0
class SlotDataShortcutInterface : public ShortcutGadgetsInterface	// NAME 5: the client's RTTI
{
public:
	SlotDataShortcutInterface(SlotDataInterface *slot_interface, const std::string &name, SpaceClientClass *sclient);	// 0x630490 (FAIL_IFs l.61, l.64)  // NAME 3 agree qwen+sonnet [slot_interface, name 2 builder, sclient 2 builder]; was slot_iface: the FAIL_IF's / the base's
	virtual ~SlotDataShortcutInterface();				// +0x00 0x6307B0 (deleting 0x630650; FAIL_IF l.72)
	virtual void Set_UI(const RefCountPtr<ShortcutInterface> &ui);	// +0x04 0x630980 (FAIL_IF l.83)  // NAME 2: the base's
	protected: virtual RenderObjGadgetClass *Create_Shortcut_Gadget(int slot); public:		// +0x0C 0x631000 (FAIL_IFs l.247-256)	// NAME 5 thunk probable [slot 2]; was Unknown_0C
	virtual bool Unknown_10(RenderObjGadgetClass *gadget, std::string &key);	// +0x10 0x631540 (FAIL_IFs l.295, l.298)  // NAME 2 [gadget, key]: the base's
	protected: virtual RenderObjGadgetClass *Create_Gadget_From_Key(const char *key); public:	// +0x14 0x631270 (FAIL_IFs l.269-276)  // NAME 5 thunk probable [key 2] ; was Unknown_14
	virtual int Unknown_18();							// +0x18 0x6315C0 (FAIL_IF l.306)

	void Slot_Data_Changed(SlotDataEventDataChange *event, SlotDataClass *slot_data);	// 0x6309D0 (the SlotDataEventDataChange callback)  // NAME 2: what it does; NAME 2 [event, slot_data]: the callback's types
	void Update(SlotDataClass *slotdata);				// 0x6309F0 (FAIL_IFs l.95, l.96, l.179, l.182, l.226; G_ASSERT 'restored' l.138): a shortcut for each new slot  // NAME 2: what it does; NAME 2 builder [slotdata]: the FAIL_IF's

	SlotDataInterface *SlotIFace;						// +0x48 (FAIL_IF '!SlotIFace' l.61)  // NAME 2 builder: the FAIL_IF's
	bool Updated;										// +0x4C (0x6309F0: set on its first full pass)  // NAME 2: what it holds
	std::set<int> Slots;								// +0x50 (the slots shortcuts have been made for)  // NAME 2: what it holds
};

#endif // UI_SLOT_SCUT_H
