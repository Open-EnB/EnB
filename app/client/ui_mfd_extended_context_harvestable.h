// Earth & Beyond client (reconstruction): app\client\ui_mfd_extended_context_harvestable.h (the client's
// ui_mfd_extended_context_harvestable.cpp per its asserts; this header's name is provisional, NAME 1)
#ifndef UI_MFD_EXTENDED_CONTEXT_HARVESTABLE_H  // NAME 1 [ui_mfd_extended_context_harvestable.h]: provisional header name
#define UI_MFD_EXTENDED_CONTEXT_HARVESTABLE_H

#include <list>
#include <vector>
#include "ui_mfd_extended_context_strings.h"
#include "ui_mfd_extended_context.h"	// UIMFDExtendedContextWatchClass
#include "inv_data_peek.h"	// InvDataPeekClass (Peek)

class ClientClass;

// The panel of a harvestable object's contents (0xE4 bytes, vtable 0xAF3934; 'TEXT%02d_HARV' from 'fa_harvesting.ini')
class UIMFDExtendedContextHarvestableClass : public UIMFDExtendedContextStringsClass	// NAME 3 agree qwen+sonnet: (2 d24) / D24 class-from-file for ui_mfd_extended_context_harvestable.cpp
{
public:
	UIMFDExtendedContextHarvestableClass(ClientObjectClass *co, MFDInterface *owner);	// 0x5BFB00	// NAME 3 agree qwen+sonnet
	static RefCountPtr<UIMFDExtendedContextClass> Create(ClientObjectClass *self, ClientObjectClass *co, MFDInterface *owner);	// 0x5BF790 ('0 == co', l.45)  // NAME 1 neutral [self 2, co 5 assert, owner 2]: what the Watch template calls (Create misses the thunk order); was Unknown_5BF790
	virtual ~UIMFDExtendedContextHarvestableClass();	// 0x5BFDD0 (deleting 0x5BFDA0)
	virtual void Unknown_08();							// 0x5BFF10
	virtual void Unknown_0C();							// 0x5BFF30
	virtual void Unknown_10();							// 0x5BFF50
	virtual std::string Get_String_Name(int index);		// 0x5C0110	// NAME 3 agree qwen+sonnet; was Get_Font_Name
	virtual bool Line_Changed(unsigned int line_index);	// 0x5C0240
	virtual std::string Get_Line_Text(unsigned int line_index);	// 0x5C0350

	bool Has_Contents(unsigned int slot);				// 0x5C0750  // NAME 2: what it returns
	void Update_Index_Map();							// 0x5C07E0  // NAME 2: what it does

	InvDataPeekClass Peek;								// +0x30  // NAME 2: what it is
	bool UnknownB4;										// +0xB4
	std::list<int> Slots;								// +0xB8 (the slots with contents)  // NAME 2: what it holds
	std::vector<unsigned long> CurrentIndexMap;					// +0xC4  // NAME 5: the client's assert
	std::vector<unsigned long> PreviousIndexMap;					// +0xD4  // NAME 5: the client's assert
};

void Unknown_5BF730();	// 0x5BF730: 'fa_harvesting.ini' loaded (ui_mfd_extended_context.cpp's 0x5BF4B0 calls it)  // NAME 1: neutral (D10)
void Unknown_5BF760();	// 0x5BF760: the same file unloaded  // NAME 1: neutral (D10)

#endif
