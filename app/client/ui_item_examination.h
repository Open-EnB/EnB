// Earth & Beyond client (reconstruction): app\client\ui_item_examination.h, the item examination window (the client's
// ui_item_examination.cpp, 'e:\build\beta\G\app\Client\ui_item_examination.cpp' at 0xB786DC; this header's name is
// provisional, NAME 1). Laid out from the constructor 0x531660 and the destructor 0x5321C0.
#ifndef UI_ITEM_EXAMINATION_H  // NAME 1 [ui_item_examination.h]: provisional header name for ui_item_examination.cpp
#define UI_ITEM_EXAMINATION_H

#include "ui_slot_info.h"
#include "dynamic_window_class.h"
#include "dynamic_window_horizontal.h"
#include "dynamic_window_background.h"
#include "control_keys_manager.h"
#include "ui_item_examination_description.h"
#include "ui_item_examination_title.h"
#include "ui_item_examination_specials.h"

class UIItemExaminationAttributesClass;
class UIItemExaminationOptionsClass;
class InvDataClass;

// From dynamic_window_move.cpp (not in the tree yet)
GadgetClass *Unknown_51A9C0(DynamicWindowInterface *window);									// 0x51A9C0 (dynamic_window_move.cpp: the window's move gadget)  // NAME 1 neutral [window 1]: neutral

// The item examination window (0xDC bytes; tables 0xAEE2C8 / 0xAEE2BC / 0xAEE2B0 / 0xAEE298; ui_slot_info.cpp's
// 0x630280 makes it)
class ItemExaminationInterface : public SlotInfoInterface  // NAME 5: thunk order A, binary.md 5.11
{
public:
	ItemExaminationInterface(SpaceClientClass *client, const RefCountPtr<InvDataClass> &item);	// 0x531660  // NAME 5 thunk confirmed builder [client 1, item 1]: neutral: ctor takes SpaceClientClass *, family 3 of 17 (sigpass) / 4 of 27 (S2) slots, chance 7.2e-11
	virtual ~ItemExaminationInterface();														// 0x5321C0 (deleting 0x532190)
	virtual void One_Time();																// 0x532480 (Escape_Text into the key list)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();																// 0x5324D0  // NAME 5: thunk order probable, binary.md 5.11
	virtual void Deactivate();																// 0x532500 (the panels cleared)	// NAME 5 thunk confirmed; was Unknown_5C: (D10)
	virtual void Update_Render();																// 0x5325C0 (the base's)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);														// 0x5325E0 (key 1 closes)  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);									// 0x532610 (the base's)  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	virtual SlotDataClass *Peek_Slot_Data();													// 0x532460 (Item)  // NAME 5: thunk order probable, binary.md 5.11
	virtual bool Unknown_94();																// 0x532640 (FAIL_IF 'State != UI_CLOSED', '!client', '!space_client')  // NAME 1: neutral (D10)

	enum { UI_CLOSED = 0 };																	// (the FAIL_IF 'State != UI_CLOSED')  // NAME 3 agree qwen+sonnet: the FAIL_IF's

	RefCountPtr<InvDataClass> Item;														// +0xB0  // NAME 3 agree qwen+sonnet: neutral (D10)
	ControlKeyListClass Keys;																// +0xB4  // NAME 3 agree qwen+sonnet: neutral (D10)
	int State;																				// +0xC0 (FAIL_IF 'State != UI_CLOSED')  // NAME 3 agree qwen+sonnet: the FAIL_IF's
	RefCountPtr<ItemExaminationTitleClass> Title;											// +0xC4  // NAME 3 agree qwen+sonnet: neutral (D10)
	RefCountPtr<DynamicWindowIconClass> CloseButton;										// +0xC8 (G_ASSERT 'CloseButton')  // NAME 2 builder: the assert's
	RefCountPtr<UIItemExaminationAttributesClass> Attributes;								// +0xCC  // NAME 3 agree qwen+sonnet: neutral (D10)
	RefCountPtr<UIItemExaminationSpecialsClass> Specials;									// +0xD0  // NAME 3 agree qwen+sonnet: neutral (D10)
	RefCountPtr<UIItemExaminationOptionsClass> Options;										// +0xD4  // NAME 3 agree qwen+sonnet: neutral (D10)
	RefCountPtr<UIItemExaminationDescriptionClass> Description;								// +0xD8  // NAME 3 agree qwen+sonnet: neutral (D10)
};

#endif
