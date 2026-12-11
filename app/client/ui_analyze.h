// Earth & Beyond client (reconstruction): app\client\ui_analyze.h, the analysis window (the client's ui_analyze.cpp
// per its asserts; this header's name is provisional, NAME 1). Laid out from the constructor 0x5435D0 (AN1, 2026-11-06).
#ifndef UI_ANALYZE_H  // NAME 1 [ui_analyze.h]: provisional header name for ui_analyze.cpp
#define UI_ANALYZE_H

#include "ui_mesh_interface.h"
#include "gd_uimesh.h"
#include "layer.h"
#include "ui_inv.h"		// UIInvRobjStripClass, the strips of slots
#include "..\..\wwlib\ref_ptr.h"

class StarbaseViewClass;		// sbaseview.cpp's starbase view (+0xD0)
class UIMeshBttnClass;	// gd_uimesh.h's (+0xE0)
class AuxDataClass;			// auxdata.h (+0x10C)
class RObjInventoryInterface;	// ui_inv.h (+0x0D4..+0x0DC)


#ifndef ENB_UI_STATE_ENUM	// UI_CLOSED / UI_OPEN: also ui_manu.h / ui_analyze.h (sbaseview.cpp includes both)
#define ENB_UI_STATE_ENUM
enum
{
	UI_CLOSED = 0,										// (the destructor's G_ASSERT 'State == UI_CLOSED'; slot +0x5C sets it)  // NAME 2 builder: the assert's
	UI_OPEN = 2											// (slot +0x58 sets it)  // NAME 1: neutral (D10)
};
#endif

// ui_analyze.cpp's analysis window (0x11C bytes, tables 0xAEF120 / 0xAEF114 / 0xAEF108; constructor 0x5435D0, made by
// sbaseview.cpp's 0x69F8F0 case 6; laid out from the constructor; as far as this file's rebuilt functions use it)
class AnalyzeDismantleInterface : public MeshInterfaceClass  // NAME 5 thunk confirmed; was UIAnalyzeClass
{
public:
	AnalyzeDismantleInterface(StarbaseViewClass *view, LayerClass &layer);	// 0x5435D0 (0x11C bytes: sbaseview.cpp's 0x69F8F0 case 6)  // NAME 3 agree qwen+sonnet [view 1 neutral, layer 1 neutral]: as ui_manu.cpp's  // NAME 5 thunk probable (sigpass 2026-12-05): LayerClass & (not const): passes it to MeshInterfaceClass
	virtual ~AnalyzeDismantleInterface();  // NAME 2 builder: 0x5437C0 (G_ASSERT 'State == UI_CLOSED', l.116; deleting 0x543790)
	virtual void One_Time();							// 0x5439F0 (the buttons, the three sub-windows, the icons)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x544090  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x544270	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x5443F0 (the result shown when the attempt ends)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x544BB0  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// 0x544020 (InterfaceMemberClass's, then the three sub-windows')  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Unknown_544D80();								// 0x544D80: the cost and probability texts
	void Update_Changed_Texts();								// 0x545190: the cost and probability texts as they change, the 'Validity' message	// NAME 3 agree qwen+sonnet; was Unknown_545190
	void Unknown_545610();								// 0x545610 ('Validity', 'Mode')
	void Start_Analysis();								// 0x5458B0: the analysis started (key 5)	// NAME 3 agree qwen+sonnet; was Unknown_5458B0
	void Unknown_544C50(int index, bool show, const char *text);	// 0x544C50 (FAIL_IF '!font', l.483): a text set and shown (as ui_manu.cpp's 0x5B1AF0)  // NAME 1 [index, show, text]: neutral
	void Unknown_545D30();								// 0x545D30: MANUFACTURE_ACTION 126 of 0 sent, the category columns hidden  // NAME 1 neutral: button 6's ('ICON_INV') action and Deactivate's first step; what action 0 asks of the server is not shown (tryname: Cancel_Analysis, Stop_Analysis, Reset miss)
	void Unknown_545E40();								// 0x545E40: the category icons set to the item's 'CurrentItemCategory'
	void Hide_Categories();								// 0x546000: the category columns and their icons hidden  // NAME 2 builder; was Unknown_546000 (tryname: Hide_Categories, Hide_Category_Buttons, Clear_Categories miss)
	void Show_Failure_Message();								// 0x546090: the item's 'FailureMessage' shown	// NAME 3 agree qwen+sonnet; was Unknown_546090
	void Update_Category_Icons(int a, int b, int c) { Unknown_5461C0(0, a, -1, -1); Unknown_5461C0(1, a, b, -1); Unknown_5461C0(2, a, b, c); }	// (inline: 0x545E40's one call after its last find; ui_manu.h's Update_Category_Icons, its sister screen's, is the same kind, C15)	// NAME 2 builder [a 2, b 2, c 2]: the three columns' icons for the pick (as ui_manu.cpp's Update_Category_Icon per level)
	void Disable_Go() { Buttons[5]->Enable(false); Unknown_544C50(1, true, ""); }	// (inline: 0x545610's early exit and Start_Analysis's tail, the same two statements; with it 0x545610 needs no dead read, F4 p7)	// NAME 2 builder: the go button off and its text cleared
	void Unknown_5461C0(int level, int a, int b, int c);	// 0x5461C0: the icon of a category column (as ui_manu.cpp's 0x5B42F0)  // NAME 1 [level, a, b, c]: neutral

	LayerClass Unknown0AC;								// +0x0AC (the constructor's layer)
	StarbaseViewClass *Unknown0D0;							// +0x0D0 (the constructor's view: sbaseview.cpp's starbase view)
	RefCountPtr<RObjInventoryInterface> Unknown0D4;  // NAME 1 neutral: +0x0D4 'TSM02A.E%02d'
	RefCountPtr<RObjInventoryInterface> ResultStrip;			// +0x0D8 'TSM02A.RESULT'	// NAME 3 agree qwen+sonnet; was Unknown0D8
	RefCountPtr<RObjInventoryInterface> OverStrip;			// +0x0DC 'TSM02A.OVER'	// NAME 3 agree qwen+sonnet; was Unknown0DC
	UIMeshBttnClass *Buttons[7];					// +0x0E0 (+0xE8..+0xF0: the category columns)	// NAME 3 agree qwen+sonnet; was Unknown0E0
	RefCountPtr<RenderObjClass> CategoryIcons[3];			// +0x0FC the category columns' icons	// NAME 3 agree qwen+sonnet; was Unknown0FC
	int State;											// +0x108 (UI_CLOSED when shut)  // NAME 5 assert: ui_analyze.cpp l.116
	AuxDataClass *TargetAuxData;						// +0x10C: the item's aux data	// NAME 2 builder: as ui_manu.h's TargetAuxData, the same root of the same screen pair (C12); was Unknown10C
	bool IsAnalyzing;									// +0x110	// NAME 3 agree qwen+sonnet; was Unknown110
	float Unknown114;									// +0x114 (0x546090: 2.0f)
	bool Unknown118;									// +0x118
};

#endif // UI_ANALYZE_H
