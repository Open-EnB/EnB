// Earth & Beyond client (reconstruction): app\client\ui_refinery.h, the refinery window (the client's ui_refinery.cpp per
// its asserts; this header's name is provisional, NAME 1). Laid out from the constructor 0x5EB810 and the destructor
// 0x5EBA50 (RF1, 2026-11-09); the window is ui_manu.cpp's manufacturing window cut down (TSM03A for TSM01A).
#ifndef UI_REFINERY_H  // NAME 1 [ui_refinery.h]: provisional header name for ui_refinery.cpp
#define UI_REFINERY_H

#include "sclient.h"
#include "ui_inv.h"		// UIInvRobjStripClass, the strips of slots
#include "..\..\wwlib\ref_ptr.h"

class GadgetSlider;				// gd_slider.h's slider (+0xB0)
class UIMeshBttnClass;		// gd_uimesh.h's buttons (+0xBC, +0xCC)
class FontSys;					// fontmanager.h's text objects (+0xF4)
class StarbaseViewClass;			// sbaseview.cpp's starbase view (+0xAC)

class UIManuListClass;			// ui_manu.cpp's formula list ('KnownFormula')

// ui_refinery.cpp's refinery window (0xB08 bytes, tables 0xAF6DBC / 0xAF6DB0 / 0xAF6DA4; made by 0x69F8F0, sbaseview.cpp,
// case 5: the starbase view's +0x184)
class RefineryInterface : public MeshInterfaceClass  // NAME 5 thunk confirmed; was UIRefineryClass: 8 of 17 slots land, chance 1.9e-16 (FS 2026-12-04)
{
public:
	RefineryInterface(StarbaseViewClass *view, LayerClass &layer);	// 0x5EB810 (0xB08 bytes: 0x69F8F0's new)  // NAME 5 thunk confirmed [view 2, layer 2]
	virtual ~RefineryInterface();							// 0x5EBA50 (G_ASSERT 'State == UI_CLOSED', l.94; deleting 0x5EBA20)  // NAME 5 thunk confirmed
	virtual void One_Time();							// 0x5EBC30  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x5EC270  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x5EC570	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x5EC6D0  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x5EC990  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// 0x5EC220 (InterfaceMemberClass's, then the two sub-windows')  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Set_Text(int index, bool show, const char *text);	// 0x5ECBB0 (FAIL_IF '!font', l.390): a text of Unknown_B85C48 set and shown  // NAME 3 agree qwen+sonnet [index 1 neutral, show 1 neutral, text 1 neutral]; was Unknown_5ECBB0: as ui_manu.h's 0x5B1AF0
	void Select_Row(int row);						// 0x5ECCE0: row picked, its item id asked for  // NAME 3 agree qwen+sonnet [row 3 agree]; was Unknown_5ECCE0: neutral
	void Unknown_5ECDD0(int row);						// 0x5ECDD0: the row's text highlighted when it is the pick  // NAME 3 agree qwen+sonnet [row]: neutral
	protected: void Update_Slots(); public:								// 0x5ECE20: the rows refilled	// NAME 5 thunk confirmed; was Unknown_5ECE20: Update_Slots 5 of 8 role slots land, chance 6.6e-12 (LX 2026-12-04)
	protected: void Update_Buttons(); public:								// 0x5ECEF0: the go and stack buttons by the item's 'Validity' and 'AdditionalIterations'	// NAME 5 thunk probable agree qwen+sonnet; was Unknown_5ECEF0: one access edit on the class, chance per slot in sigpass (probable)
	void Reset_Selection();								// 0x5ED230: no pick, the slider to the top	// NAME 3 agree qwen+sonnet; was Unknown_5ED230
	protected: void Setup_List_Slider(int top); public:						// 0x5ED2A0: the slider to row top	// NAME 5 thunk confirmed [top 3]; was Set_Slider_Top (Unknown_5ED2A0): Setup_List_Slider 8 of 10 role slots land, chance 1.1e-18; hash-tied with Refresh_Scroller_Limit: the code pairs it with Update_List_Slider (LX 2026-12-04)
	protected: void Update_List_Slider(); public:								// 0x5ED310: the first row from the slider (the rows refilled when it moved)	// NAME 5 thunk confirmed; was Unknown_5ED310: Update_List_Slider 7 of 9 role slots land, chance 1.2e-16 (LX 2026-12-04)
	void Scroll_To_Pick();								// 0x5ED350: the slider moved to show the pick	// NAME 3 agree qwen+sonnet; was Unknown_5ED350
	void Request_Refresh();								// 0x5ED440: a refresh asked for (+0xAF0 2)	// NAME 3 agree qwen+sonnet; was Unknown_5ED440
	void Unknown_5ED470();								// 0x5ED470: the pick's item id asked for  // NAME 1 neutral
	void Send_Item_ID(int item_id);					// 0x5ED530: REFINERY_ITEM_ID sent  // NAME 3 agree qwen+sonnet [item_id 3 agree]; was Unknown_5ED530: the packet's ItemID
	void Unknown_5ED5F0();								// 0x5ED5F0: MANUFACTURE_ACTION 126 of 2 sent (refine)  // NAME 1 neutral
	void Refine_Stack();								// 0x5ED800: MANUFACTURE_ACTION 126 of 3 sent (refine the stack)	// NAME 3 agree qwen+sonnet; was Unknown_5ED800
	void Unknown_5EDA10(const UIManuListClass *list);			// 0x5EDA10: the list filled from a formula list  // NAME 1 neutral [list 1]: (D10); not testable against the thunk order
	void Unknown_5EDCC0();								// 0x5EDCC0: the credits and cost texts (0x5ECBB0 inlined twice)  // NAME 1 neutral
	void Unknown_5EDFD0();								// 0x5EDFD0: the target's texts and the failure message  // NAME 1 neutral

	StarbaseViewClass *StarbaseView;							// +0x0AC (the constructor's view)	// NAME 3 agree qwen+sonnet; was Unknown0AC
	GadgetSlider *Unknown0B0;							// +0x0B0 (the list's slider: its +0xD4 the first row)
	RefCountPtr<RObjInventoryInterface> Unknown0B4;  // NAME 1 neutral: +0x0B4 'TSM03A.E%02d'
	RefCountPtr<RObjInventoryInterface> ResultStrip;			// +0x0B8 'TSM03A.RESULT'	// NAME 3 agree qwen+sonnet; was Unknown0B8
	UIMeshBttnClass *Unknown0BC[4];  // NAME 1 neutral: +0x0BC (+0xC0..+0xC8: slot +0x54's buttons 'exit', 'go', 'r_stack')
	UIMeshBttnClass *RowButtons[10];					// +0x0CC the rows' buttons ('desc%02d')	// NAME 3 agree qwen+sonnet; was Unknown0CC
	RefCountPtr<FontSys> Unknown0F4[10];				// +0x0F4 the rows' texts
	const char *Unknown11C[500];						// +0x11C the list's names
	bool Unknown8EC[500];								// +0x8EC
	int FirstRow;									// +0xAE0 the first row shown	// NAME 3 agree qwen+sonnet; was Unknown0AE0
	int EntryCount;									// +0xAE4 the entries in the list	// NAME 3 agree qwen+sonnet; was Unknown0AE4
	int State;											// +0xAE8 (UI_CLOSED when shut)  // NAME 5 assert: ui_refinery.cpp l.94
	AuxDataClass *TargetAuxData;					// +0xAEC: the target item's aux data	// NAME 3 agree qwen+sonnet; was Unknown0AEC
	int Unknown0AF0;									// +0xAF0: what is pending (1 an item id, 2 a refresh, 3 an attempt)
	float Unknown0AF4;									// +0xAF4 (counted down by slot +0x60)
	int SelectedRow;									// +0xAF8 the pick (-1 for none)	// NAME 3 agree qwen+sonnet; was Unknown0AF8
	bool Unknown0AFC;									// +0xAFC (the PDA's 0x695780)
	bool TutorialPlayed;									// +0xAFD (the tutorial animation played)	// NAME 3 agree qwen+sonnet; was Unknown0AFD
	int RequestedItemID;									// +0xB00 the item id asked for (-1 for none)	// NAME 3 agree qwen+sonnet; was Unknown0B00
	bool Unknown0B04;									// +0xB04 (a list shown)
	bool Unknown0B05;									// +0xB05 (an attempt made by the buttons)
};

#endif // UI_REFINERY_H
