// Earth & Beyond client (reconstruction): app\client\ui_item_examination_title.h, the item examination window's title
// panel ('TITLE_IEI00'; 0x70 bytes, table 0xAEE818, its container side 0xAEE808 at +0x08; constructor 0x539980,
// destructor 0x539E80, deleting 0x539E50; made by the examination window 0x531660 at its +0xC4). The client's
// ui_item_examination_title.cpp (its __FILE__ in 0x53A2F0's FAIL_IFs '!text') follows the panel's code; this header's
// name is assumed from it (NAME 3).
#ifndef UI_ITEM_EXAMINATION_TITLE_H  // NAME 2 d24 [ui_item_examination_title.h]: header name assumed from the client's ui_item_examination_title.cpp
#define UI_ITEM_EXAMINATION_TITLE_H

#include "dynamic_window_horizontal.h"
#include "dynamic_window_vertical.h"
#include "dynamic_window_text.h"
#include "dynamic_window_icon.h"
#include <string>

// What the title's slots get (the filler 0x537830's slots +0x08 / +0x0C pass them on)
#include "item\client_item_property_name.h"
#include "item\client_item_property_icon.h"
#include "item\client_item_property_type.h"	// ClientItemPropertyTypeClass: the subtitles (slot +0x10 of the filler passes it)

class ItemExaminationInterfaceTitleWindow : public HorizontalDynamicWindow  // NAME 5 thunk confirmed: name-bounties-tried.tsv 2027-01-01; the client's anchored thunks 0x4020D1 ??0; was ItemExaminationTitleClass
{
public:
	ItemExaminationInterfaceTitleWindow();															// 0x539980  // NAME 5 thunk confirmed: anchored 0x4020D1
	virtual ~ItemExaminationInterfaceTitleWindow();													// +0x04 0x539E80 (deleting 0x539E50)  // NAME 2 builder

	void Clear();																			// 0x539F70 (the name emptied, the subtitles removed)  // NAME 3 agree qwen+sonnet: as the options panel's
	void Set_Name(const ClientItemNameProperty &name);								// 0x53A0A0  // NAME 1 [Set_Name, name]: what it does
	void Set_Icon(const ClientItemIconProperty &icon);							// 0x53A2C0  // NAME 1 [Set_Icon, icon]: what it does
	void Set_Subtitles(const ClientItemTypeProperty &info);					// 0x53A2F0 (FAIL_IFs '!text')  // NAME 1 [Set_Subtitles, info]: what it does

protected:
	RefCountPtr<IconDynamicWindow> Icon;												// +0x64 (the item's icon, 32 x 32)  // NAME 3 agree qwen+sonnet: what it holds
	RefCountPtr<DynamicWindowTextClass> Text;												// +0x68 ('TITLE_IEI00')  // NAME 1 [Text]: what it holds
	RefCountPtr<HorizontalDynamicWindow> Subtitles;									// +0x6C (0x53A2F0's 'SUBTITLE_..._IEI00' texts)  // NAME 1 [Subtitles]: what it holds
};

#include "manufacturing_category_ui_util.h"	// Unknown_7EA190 0x7EA190 (an icon's texture name by id; the title asks for 100), Get_Item_Type_Name 0x7EB4D0 (an item type's name)
#include "..\shared\damtype.h"	// Unknown_49E210 0x49E210 (a damage type's name)

#endif
