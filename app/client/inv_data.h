// Earth & Beyond client (reconstruction): app\client\inv_data.h, an inventory's slot data (the client's inv_data.cpp per
// its asserts, 'e:\build\beta\G\app\Client\inv_data.cpp' at 0xB8FDC4; this header's name is provisional, NAME 1, D137).
// Laid out from the constructor 0x688410 and the destructor 0x6886D0 (ID1, 2026-11-10).
#ifndef INV_DATA_H  // NAME 1 [inv_data.h]: provisional header name for inv_data.cpp
#define INV_DATA_H

#include <vector>
#include <hash_set.h>
#include "slot_data.h"
#include "inv_data_peek.h"

class ClientObjectClass;

// An inventory's slot data (0x18C bytes, table 0xAFC9B0 and, for its RefCountClass at +0x18, 0xAFC9A4): ui_inv.cpp's slot
// +0x88 (0x59FA00) and ui_trade.cpp (0x652670) make it for an inventory type (1 the cargo, 2 the equipment, ...: 0x689100)
class InvDataClass : public SlotDataClass	// NAME 2 builder: Peek_Inv_Data, inv_data's __FILE__ 0xB8FDC4
{
public:
	enum { NO_SLOT = -1 };								// NAME 2 builder: ui_inv.cpp's FAIL_IFs 'slot == InvDataClass::NO_SLOT'
	InvDataClass(int inv_type, SpaceClientClass *client);		// 0x688410  // NAME 1 [inv_type, client]: what 0x59FA00 passes
	virtual ~InvDataClass();							// +0x00 0x6886D0 (deleting 0x6886A0)
	virtual InvDataClass *Unknown_10() { return(this); }	// +0x10 0x688680
	virtual bool Unknown_18();							// +0x18 0x688B50 (either list changed)
	protected: virtual AuxDataClass *Get_Aux_Data(); public:			// +0x1C 0x6889F0 (the inventory's aux root, both lists attached to it)  // NAME 5 thunk confirmed; was Unknown_1C: protected (the name hits the thunk order only so; with SkillDataClass's 0x6A4EE0, joint chance 8.4e-7)
	virtual bool Unknown_20();							// +0x20 0x688B90 (the shown slots rebuilt when the used slots changed)
	protected: virtual void Clear_Data(); public:							// +0x24 0x688EF0 (both lists attached again, then the base's)	// NAME 5 thunk confirmed; was Unknown_24: override of the slot the rows name (0x404A6B, 0x406636)

	InvDataPeekClass *Unknown_688830();				// 0x688830 (+0x54)  // NAME 1: neutral (D10)
	InvDataPeekClass *Unknown_688850();				// 0x688850 (+0xD8)  // NAME 1: neutral (D10)
	void Set_Filter(unsigned int mask, const std::hash_set<int> *ids);	// 0x688870 (ui_trade.cpp: a category's bit, 0 for all)  // NAME 3 agree qwen+sonnet [mask 1 neutral, ids 1 neutral]; was Unknown_688870: neutral
	ClientObjectClass *Peek_Object() { return(Object); }	// NAME 2 builder: the G_ASSERT '!Peek_Object()' (l.97)

protected:
	bool Unknown_688F70();								// 0x688F70 (the used slots, true when they changed)  // NAME 1: neutral (D10)
	static const char *Get_List_Name(int inv_type, int list);	// 0x689100 (the aux list's name: list 0 the items, 1 the ammo)  // NAME 3 agree qwen+sonnet [list 1 neutral]; was Unknown_689100: neutral (D10) / neutral

public:
	int InvType;										// +0x50 the inventory type (0x522860 routes 0x52AD00's property when 2)  // NAME 3 agree qwen+sonnet; was Unknown50: neutral
	InvDataPeekClass Items;							// +0x54 the items (0x689100's list 0)  // NAME 3 agree qwen+sonnet; was Unknown54: neutral
	InvDataPeekClass Ammo;							// +0xD8 the ammo (0x689100's list 1)  // NAME 3 agree qwen+sonnet; was UnknownD8: neutral
	unsigned int Unknown15C;							// +0x15C the item types shown (bits; -1 all)  // NAME 1: neutral
	unsigned int ItemTypes;							// +0x160 the item types present (bits)  // NAME 3 agree qwen+sonnet; was Unknown160: neutral
	std::hash_set<int> Unknown164;						// +0x164 the item templates shown (-1 alone: none)  // NAME 1: neutral
	std::vector<bool> SlotUsed;						// +0x17C each slot used  // NAME 3 agree qwen+sonnet; was Unknown17C: neutral
};

#endif //INV_DATA_H
