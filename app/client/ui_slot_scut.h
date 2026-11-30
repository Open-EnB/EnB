// Earth & Beyond client (reconstruction): app\client\ui_slot_scut.h. The header's name is provisional (NAME 2: the client has
// only ui_slot_scut.cpp's __FILE__ 0xB8A74C). The class is laid out from its constructor 0x630490 and destructor 0x6307B0.
#ifndef UI_SLOT_SCUT_H
#define UI_SLOT_SCUT_H

#include <set>
#include "intrface.h"
#include "gadget.h"
#include "gd_robj.h"
#include "unknown_signalbase.h"
#include "ui_scut_gadgets.h"

class SlotDataInterface;
class SlotDataIFaceClass;

// The event the slot data signals (the client's RTTI, 0xB8A690)
class SlotDataEventDataChange {};	// NAME 5: the client's RTTI

// slot_data.cpp's class, as far as this file calls it
class SlotDataClass	// NAME 5: the client's RTTI, 0xB8A5C8
{
public:
	static SignalMap &Get_Signal_Map();					// 0x6A7AB0 (the function-local static 0xBE6688)	// NAME 3 agree qwen+sonnet; was Unknown_6A7AB0
	static SignalMap &Signal() { return(Get_Signal_Map()); }
	int Unknown_6A7990();								// 0x6A7990 (the slots: +0x44's vector's size)
	int Unknown_6A7A00(unsigned int index);				// 0x6A7A00 (one of them, or -1)  // NAME 3 agree qwen+sonnet [index]: neutral

	char Unknown00[0x24];								// +0x00
	int Unknown24;										// +0x24 (0x6309F0 stops while it is zero)
};

// slot_data_render.cpp's render (reference counted), as far as this file calls it
class SlotDataRenderClass : public RefCountClass	// NAME 2: slot_data_render.cpp's file, the asserts' 'slot_render'
{
public:
	virtual void Init();  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Unknown_0C(std::string &key);			// +0x0C (0x631540: the slot's %d_Key)  // NAME 2 [key]: what 0x614FB0 makes of it
	virtual int Unknown_10(const char *key); 			// +0x10 (0x631270: restores the slot from a %d_Key)  // NAME 2 [key]: the FAIL_IF's
	virtual void Unknown_14();
	virtual void Unknown_18();
	virtual void Unknown_1C();
	virtual void Unknown_20();
	virtual void Unknown_24();
	virtual void Unknown_28();
	virtual void Update_Render();  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Set_Sort_Level();	// NAME 5 thunk confirmed; was Unknown_30
	virtual void Unknown_34();
	virtual void Unknown_38();
	virtual void Unknown_3C();
	virtual void Set_Slot(int slot);					// +0x40 (0x631000)  // NAME 5 thunk [slot 3 agree]: what 0x62DA30 passes / thunk order confirmed, binary.md 5.11


};
class Unknown6A90A0Interface; SlotDataRenderClass *Unknown_6A90A0(int kind, Unknown6A90A0Interface *iface, RenderObjClass *robj);	// 0x6A90A0 (slot_data_render.cpp; FAIL_IF '!iface')
// gd_slot_data.cpp's gadget, as far as this file calls it
class SlotDataGadget : public RenderObjGadgetClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	virtual SlotDataGadget *As_SlotDataShortcutGadget();			// +0xA4 (0x6309F0: 'scut_gadg')	// NAME 5 thunk confirmed; was Unknown_A4
	virtual void Unknown_A8(int arg);					// +0xA8 (0x6309F0 passes 0)  // NAME 1 [arg]: neutral
	int Get_Slot();								// 0x670910 (its render's slot)	// NAME 3 agree qwen+sonnet; was Unknown_670910

	char Unknown60[0x64 - sizeof(RenderObjGadgetClass)];
	SlotDataRenderClass *SlotRender;					// +0x64 (0x670910's FAIL_IF '!SlotRender')  // NAME 3 agree qwen+sonnet: the FAIL_IF's
};

// The 0x70-byte gadget of a shortcut (table 0xAFB1A4)
class SlotDataShortcutGadget : public SlotDataGadget  // NAME 5: thunk order A, binary.md 5.11
{
public:
	SlotDataShortcutGadget(SlotDataIFaceClass *slot_iface, SlotDataRenderClass *slot_render, LayerClass *layer);	// 0x670E30 (gd_slot_data.h's, which this declaration must match)
	char ReportEvents[0x70 - 0x68];	// NAME 3 agree qwen+sonnet; was Unknown68
};

// The slot windows' base (0x62DE80, tables 0xAF7F5C / 0xAF7F50 / 0xAF7F44), as far as this file calls it
class SlotDataInterface : public InterfaceClass	// NAME 5: the client's RTTI (MemberCallback<SlotDataClass, SlotDataInterface, ...> 0xB8A5F0)
{
public:
	virtual void Unknown_88();
	virtual void Unknown_8C();
	virtual int Unknown_90();
	virtual int Unknown_94();							// +0x94 (0x6315C0: the bar)
	virtual void Unknown_98();
	virtual bool Unknown_9C(int slot, bool arg);		// +0x9C (0x631000, 0x6309F0: does the slot belong)  // NAME 2 [slot]: what they pass; NAME 1 [arg]: neutral

	SlotDataClass *Get_Slot_Data() { return(SlotData); }
	char Unknown84[0x98 - 0x84];						// +0x84
	SlotDataClass *SlotData;							// +0x98 (0x62DE80's class's FAIL_IF '!SlotData')  // NAME 3 agree qwen+sonnet: the FAIL_IF's
};

// The shortcut gadgets of a slot interface's slots (0x60 bytes, table 0xAF82A8; 0x62E150 makes it). The name is the client's RTTI:
// MemberCallback<SlotDataClass, SlotDataShortcutInterface, ...> 0xB8A7C0
class SlotDataShortcutInterface : public ShortcutGadgetsInterface	// NAME 5: the client's RTTI
{
public:
	SlotDataShortcutInterface(SlotDataInterface *slot_interface, const std::string &name, SpaceClientClass *sclient);	// 0x630490 (FAIL_IFs l.61, l.64)  // NAME 3 agree qwen+sonnet [slot_interface, name 2 builder, sclient 2 builder]; was slot_iface: the FAIL_IF's / the base's
	virtual ~SlotDataShortcutInterface();				// +0x00 0x6307B0 (deleting 0x630650; FAIL_IF l.72)
	virtual void Set_UI(const RefCountPtr<ShortcutInterface> &ui);	// +0x04 0x630980 (FAIL_IF l.83)  // NAME 2: the base's
	virtual RenderObjGadgetClass *Create_Shortcut_Gadget(int slot);		// +0x0C 0x631000 (FAIL_IFs l.247-256)	// NAME 5 thunk probable [slot 2]; was Unknown_0C
	virtual bool Unknown_10(RenderObjGadgetClass *gadget, std::string &key);	// +0x10 0x631540 (FAIL_IFs l.295, l.298)  // NAME 2 [gadget, key]: the base's
	virtual RenderObjGadgetClass *Unknown_14(const char *key);	// +0x14 0x631270 (FAIL_IFs l.269-276)  // NAME 2 builder [key]: the FAIL_IF's
	virtual int Unknown_18();							// +0x18 0x6315C0 (FAIL_IF l.306)

	void Slot_Data_Changed(SlotDataEventDataChange *event, SlotDataClass *slot_data);	// 0x6309D0 (the SlotDataEventDataChange callback)  // NAME 2: what it does; NAME 2 [event, slot_data]: the callback's types
	void Update(SlotDataClass *slotdata);				// 0x6309F0 (FAIL_IFs l.95, l.96, l.179, l.182, l.226; G_ASSERT 'restored' l.138): a shortcut for each new slot  // NAME 2: what it does; NAME 2 builder [slotdata]: the FAIL_IF's

	SlotDataInterface *SlotIFace;						// +0x48 (FAIL_IF '!SlotIFace' l.61)  // NAME 2 builder: the FAIL_IF's
	bool Updated;										// +0x4C (0x6309F0: set on its first full pass)  // NAME 2: what it holds
	std::set<int> Slots;								// +0x50 (the slots shortcuts have been made for)  // NAME 2: what it holds
};

#endif // UI_SLOT_SCUT_H
