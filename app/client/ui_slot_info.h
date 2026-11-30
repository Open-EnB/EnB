// Earth & Beyond client (reconstruction): app\client\ui_slot_info.h, the slot information screens' base (the client's
// ui_slot_info.cpp, 'e:\build\beta\G\app\Client\ui_slot_info.cpp' at 0xB8A6DC; this header's name is provisional,
// NAME 1). Laid out from the constructor 0x62FDF0; its code in ui_slot_info.cpp (SK1, 2026-11-09).
#ifndef UI_SLOT_INFO_H  // NAME 1 [ui_slot_info.h]: provisional header name for ui_slot_info.cpp
#define UI_SLOT_INFO_H

#include "ui_dynamicwindow.h"

// What the screens show: an inventory's or a skill's slot data (slot_data.h; 0x630280 gets it from its argument's slot +0x10)
class SlotDataClass;
class SkillInfoInterfaceClass;	// ui_skill_info.h's (the +0x8C answer)






// ui_slot_info.cpp's screen (0xB0 bytes; tables 0xAF814C / 0xAF8140 / 0xAF8134 / 0xAF811C; 0x630280 makes the
// item examination window or 0x62B930's)
class SlotInfoInterfaceClass : public DynamicWindowInterfaceClass  // NAME 3 agree qwen+sonnet; was UISlotInfoClass: (2 d24) / class-from-file (D24) for app\Client\ui_slot_info.cpp
{
public:
	SlotInfoInterfaceClass(ClientClass *client, const char *name);						// 0x62FDF0 (flags 8)  // NAME 2 builder [client 1, name 1]: the base's
	virtual ~SlotInfoInterfaceClass();																// 0x62FEC0 (slot 0x62FE90)
	virtual void Activate();																// 0x62FFB0 (G_ASSERT '_ActiveInterface != this')  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();																// 0x630020 (G_ASSERT 'this == _ActiveInterface')	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D); (D10)
	virtual int Unknown_88() { return(0); }													// +0x88 0x532150 (inline: emitted in ui_item_examination.cpp)  // NAME 1: neutral (D10)
	virtual SkillInfoInterfaceClass *Unknown_8C() { return(0); }								// +0x8C 0x532170 (inline: emitted in ui_item_examination.cpp; the skill window or NULL: ui_skills.cpp's 0x62D39B reads [eax+0xB0] of the answer)  // NAME 1: neutral (D10)
	virtual SlotDataClass *Peek_Slot_Data() = 0;												// +0x90  // NAME 2 d24: override of the NAME 5 virtual
	virtual bool Unknown_94() = 0;															// +0x94  // NAME 1: neutral (D10)

	bool Show_Slot_Info(UIViewClass *view, int slot, bool a, bool b);						// 0x630070 (the slot's information shown beside it; SlotDataInterface's 0x62E8B0)  // NAME 3 agree qwen+sonnet [view 1 neutral, slot 1 neutral, a 1 neutral, b 1 neutral]; was Unknown_630070: what 0x62E8B0 passes

	int UnknownAC;																			// +0xAC (0x68AAA0's slot)  // NAME 1: neutral (D10)
	static SlotInfoInterfaceClass *_ActiveInterface;												// 0xBE5E5C (the one shown)  // NAME 2 builder: the asserts'
};

class SpaceClientClass;
class SlotDataClass;
SlotInfoInterfaceClass *Create_Slot_Info(SpaceClientClass *client, SlotDataClass *slot_data);			// 0x630280 (G_ASSERT 'false' l.252: an item's examination window or a skill's information window)  // NAME 3 agree qwen+sonnet [client 1 neutral, slot_data 1 neutral]; was Unknown_630280: what SlotDataInterface's 0x62DF90 passes

#endif
