// Earth & Beyond client (reconstruction): app\client\ui_manu.h, the manufacturing window (the client's ui_manu.cpp per its
// asserts; this header's name is provisional, NAME 1). Laid out from the constructor 0x5AFA00 and the destructor 0x5AFCD0
// (MU1, 2026-10-31).
#ifndef UI_MANU_H  // NAME 1 [ui_manu.h]: provisional header name for ui_manu.cpp
#define UI_MANU_H

#include "sclient.h"
#include "ui_inv.h"		// UIInvRobjStripClass, the strips of slots
#include "..\shared\duration.h"
class GadgetClass;			// gadget.cpp's
class CheckGadgetClass;	// the check buttons (the tech level filters at +0x11C)
class FontSys;		// fontmanager.h's text objects (+0x16C, +0x194)
class StarbaseViewClass;		// sbaseview.cpp's starbase view (+0xAC)
class GadgetSlider;	// gd_slider.cpp's slider (+0xB0)
class DeltaContainer;
class ManufacturingInterface;
class UIManuListClass;		// a formula list of the target item's aux data
class AuxDataName;

#include "ui_manu_util.h"	// CategoryColumnClass: what +0xC0..+0xC8 point to (ui_manu_util.cpp's)


// One tech level filter (8 bytes, ten at +0x11C: levels 1..9, then all)
struct UIManuRowStruct	// NAME 1: neutral (D10)
{
	CheckGadgetClass *OnButton;						// +0x00 'T_LEV_ON_%02d' (slots +0x40 / +0x8C)  // NAME 3 agree qwen+sonnet; was Gadget: what it holds
	CheckGadgetClass *OffGadget;					// +0x04 'T_LEV_OFF_%02d'	// NAME 3 agree qwen+sonnet; was Unknown04
};

// The levels of the category tree that 0x5B3B90 / 0x5B3CA0 / 0x5B3D70 walk, as far as they read them
class DeltaItem; class UIManuItemClass	// NAME 1: neutral (D10): the bottom level
{
public:
	char Unknown000[0x84];								// +0x000
	std::vector<DeltaItem *> Unknown084;				// +0x084 (its size bounds the flag test; DeltaItem *: the client's size call 0x4A58C0 in 0x5B3E00)  // NAME 1 neutral [Unknown084]
	char Unknown094[0x1A8 - 0x094];						// +0x094
	int Unknown1A8;										// +0x1A8: the item id (0x5B2FE0 sends it)
	char Unknown1AC[0x230 - 0x1AC];						// +0x1AC
	bool Unknown230;									// +0x230
};
class UIManuLevel2Class	// NAME 1: neutral (D10)
{
public:
	char Unknown000[0x230];								// +0x000
	std::vector<UIManuItemClass *> Unknown230;			// +0x230
};
class UIManuLevel1Class	// NAME 1: neutral (D10)
{
public:
	char Unknown000[0x1A8];								// +0x000
	std::vector<UIManuLevel2Class *> Unknown1A8;		// +0x1A8
};
class UIManuNodeClass	// NAME 1: neutral (D10): the tree's root
{
public:
	char Unknown000[0x84];								// +0x000
	std::vector<UIManuLevel1Class *> Unknown084;		// +0x084
};

#define NUM_TECH_LEVEL_FILTER_CHECK_BUTTONS	10	// the FAIL_IF's (0x5B67C0 compares with 9 and 1)

enum
{
	USER_INPUT = 0										// (the G_ASSERTs 'source != USER_INPUT'; the buttons pass 0)  // NAME 2 builder: the asserts'
};
#ifndef ENB_UI_STATE_ENUM	// UI_CLOSED / UI_OPEN: also ui_manu.h / ui_analyze.h (sbaseview.cpp includes both)
#define ENB_UI_STATE_ENUM
enum
{
	UI_CLOSED = 0,										// (the destructor's G_ASSERT 'State == UI_CLOSED'; slot +0x5C sets it)  // NAME 2 builder: the assert's
	UI_OPEN = 2											// (slot +0x58 sets it)  // NAME 1: neutral (D10)
};
#endif

// ui_manu.cpp's manufacturing window (0xBC8 bytes, tables 0xAF2D4C / 0xAF2D40 / 0xAF2D34; made by 0x69F8F0, sbaseview.cpp)
// (natural alignment: the __int64 at +0xBB8 rounds the size up to 0xBC8, 0x69F8F0's new; no #pragma pack)
class ManufacturingInterface : public MeshInterfaceClass  // NAME 5 thunk confirmed; was UIManuClass: 6 of 21 slots land, chance 2.6e-10 (FS 2026-12-04)
{
public:
	ManufacturingInterface(StarbaseViewClass *view, LayerClass &layer);	// 0x5AFA00 (0xBC8 bytes: 0x69F8F0's new)  // NAME 5 thunk confirmed [view 2, layer 2]
	virtual ~ManufacturingInterface();								// 0x5AFCD0 (slot 0x5AFCA0)  // NAME 5 thunk confirmed
	virtual void One_Time();							// 0x5AFFC0  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x5B0BB0  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x5B10A0	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x5B1230  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x5B16C0  // NAME 1 [key]: InterfaceMemberClass's  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Change_View(UIViewClass *view, bool arg);	// 0x5B0B40 (InterfaceMemberClass's, then the three sub-windows')  // NAME 5 thunk confirmed [view 1, arg 1]; was Unknown_7C: 8 of 9 hierarchy slots land, chance 3.6e-15 (FS 2026-12-04)
	void Unknown_5B1AF0(int index, bool show, const char *text);	// 0x5B1AF0 (FAIL_IF '!font', l.651): a text of Unknown_B81868 set and shown  // NAME 1 [index, show, text]: neutral
	void Unknown_5B1C20(int level);						// 0x5B1C20: level picked again: the known formulas (G_ASSERT 'list', l.685)  // NAME 1 [level]: neutral; NAME 2 builder [list]: the assert's
	void Unknown_5B1ED0(int row);						// 0x5B1ED0: row picked on level 3, its item id asked for  // NAME 1 [row]: neutral
	void Unknown_5B2060(int index);						// 0x5B2060: entry index of the current level picked, the next level shown  // NAME 1 [index]: neutral
	void Highlight_Row(int row);						// 0x5B21A0: the row's two texts highlighted when it is the current level's pick  // NAME 3 agree qwen+sonnet [row 1 neutral]; was Unknown_5B21A0: neutral
	protected: void Update_Slots(); public:								// 0x5B2230: the rows refilled (level 3: names; else the category buttons)	// NAME 5 thunk confirmed; was Unknown_5B2230: Update_Slots 5 of 8 role slots land, chance 6.6e-12 (LX 2026-12-04)
	void Unknown_5B2820();								// 0x5B2820: no level, no picks, the slider to the top  // NAME 1 neutral
	protected: void Setup_List_Slider(int top); public:						// 0x5B28E0: the slider to row top	// NAME 5 thunk confirmed [top 1]; was Set_Slider_Top (Unknown_5B28E0): Setup_List_Slider 8 of 10 role slots land, chance 1.1e-18; hash-tied with Refresh_Scroller_Limit: the code pairs it with Update_List_Slider (LX 2026-12-04)
	protected: void Update_List_Slider(); public:								// 0x5B2950: the first row from the slider (the rows refilled when it moved)	// NAME 5 thunk confirmed; was Update_Scroll_Position (Unknown_5B2950): Update_List_Slider 7 of 9 role slots land, chance 1.2e-16 (LX 2026-12-04)
	void Scroll_To_Pick();								// 0x5B2990: the slider moved to show the level 3 pick	// NAME 3 agree qwen+sonnet; was Unknown_5B2990
	void Unknown_5B2A80(char *name, char *text, int index);	// 0x5B2A80: list entry index's name, else ""  // NAME 1 [name, text, index]: neutral
	void Clear_List();								// 0x5B2B40: the list emptied	// NAME 3 agree qwen+sonnet; was Unknown_5B2B40
	void Unknown_5B2BD0(bool arg);						// 0x5B2BD0 ('PrimaryCategories')  // NAME 1 [arg]: what 0x5B2060 passes
	void Unknown_5B2FE0();								// 0x5B2FE0 ('PrimaryCategories')  // NAME 1 neutral
	protected: void Update_Buttons(); public:								// 0x5B2480: the category columns and the go button by the item's 'Validity' (0x5B1AF0 inlined twice)	// NAME 5 thunk probable agree qwen+sonnet; was Unknown_5B2480: one access edit on the class, chance per slot in sigpass (probable)
	void Update_Category_Icon(int level);						// 0x5B42F0: the icon of a category column  // NAME 3 agree qwen+sonnet [level 1 neutral]; was Unknown_5B42F0: neutral
	void Unknown_5B2F20();								// 0x5B2F20: the known formulas listed (level 3)  // NAME 1 neutral
	void Unknown_5B3260(const UIManuListClass *list);			// 0x5B3260: the list filled from a formula list  // NAME 1 neutral [list 1]: (D10); not testable against the thunk order (the class has no anchor)
	void Redraw_Previous_Attempts(bool force);					// 0x5B3580: the previous attempts listed  // NAME 5 thunk probable [force 1 neutral]; was Unknown_5B3580: neutral
	void Show_Previous_Attempts(bool all);						// 0x5B3640: to the previous attempts  // NAME 3 agree qwen+sonnet [all 1 neutral]; was Unknown_5B3640: neutral
	void Unknown_5B3850();								// 0x5B3850: the level 3 pick's item id asked for  // NAME 1 neutral
	void Unknown_5B5320();								// 0x5B5320: the target's texts (lines 1517-1646)  // NAME 1 neutral
	void Unknown_5B4680();								// 0x5B4680: the picks set to the item's 'CurrentItemCategory'  // NAME 1 neutral
	void Unknown_5B4850();								// 0x5B4850: MANUFACTURE_ACTION 126 of 0 sent, the go button dimmed (0x5B1AF0 inlined twice)  // NAME 1 neutral
	void Set_Selection(int level1, int level2, int level3) { Unknown0B80[0] = level1; Unknown0B80[1] = level2; Unknown0B80[2] = level3; }	// (inline in 0x5B4680) the pick on each of the three levels  // NAME 2 builder [level1 2, level2 2, level3 2]: what it sets
	AuxDataClass *Get_Target_Aux_Data() { return(TargetAuxData); }	// (inline in 0x5B3850) the aux data the lists are found in; measured, not attested: one inline call between the two finds of 0x5B3850 (after the first, or in the second's arguments) sends the first find's Cast out of line as the client's 0x5B7260 (none: both inline); at the other finds of the file it costs pairs (0x5B5320, 0x5B4B10), so only there, and only at the second find ("KnownFormula": the first reads TargetAuxData, identical code)  // device (D302): inline-helper, holds 0x5B3850, 0x5B1ED0  // NAME 2 builder
	void Clear_All_Picks() { for (int i = 0; i < 4; i++) { Unknown0B80[i] = -1; } }	// (inline in 0x5B2820, 0x5B3640) no pick on the three levels nor in the list; in 0x5B3640 it is the one inline call between the two 'PreviousAttempts' finds that the client's code needs (the loop written out there: the first Cast inline)  // NAME 2 builder [i 1]
	void Update_Buttons_And_Go_Button() { Update_Buttons(); Unknown_5B4850(); }	// (inline in 0x5B3640) the two calls that end 0x5B3640 (and 0x5B1C20, written out there); measured, not attested: exactly one inline call after 0x5B3640's second find sends that find's Cast out of line as the client's (none: inline; two: the whole find called)  // device (D302): inline-helper, holds 0x5B3640  // NAME 2 builder
	void Unknown_5B39B0(int item_id);	// NAME 3 agree qwen+sonnet [item_id]
	void Unknown_5B3E00();								// 0x5B3E00 ('PrimaryCategories')  // NAME 1 neutral
	void Unknown_5B4B10();								// 0x5B4B10: the cost and quality texts (lines 1473-1495)					// 0x5B39B0: MANUFACTURE_ITEM_ID 123 sent  // NAME 2 [item_id]: the packet's ItemID
	void Start_Manufacture();								// 0x5B3A70: MANUFACTURE_ACTION 126 of 2 sent for the level 3 pick	// NAME 3 agree qwen+sonnet; was Unknown_5B3A70
	bool Is_Category_Empty(UIManuNodeClass *tree, int a);	// 0x5B3B90: no item under the primary category a is flagged  // NAME 3 agree qwen+sonnet [tree 1 neutral, a 1 neutral]; was Unknown_5B3B90: neutral
	bool Is_Subcategory_Empty(UIManuNodeClass *tree, int a, int b);	// 0x5B3CA0: the same under a / b  // NAME 3 agree qwen+sonnet [tree 1 neutral, a 1 neutral, b 1 neutral]; was Unknown_5B3CA0: neutral
	bool Unknown_5B3D70(UIManuNodeClass *tree, int a, int b, int c);	// 0x5B3D70: the same for a / b / c  // NAME 1 [tree, a, b, c]: neutral
	CheckGadgetClass *Create_Tech_Level_Button(int id, const char *bttn_name, int tech_level, bool plain);	// 0x5B6410: a check button over the mesh's sub-object (FAIL_IFs '!bttn_name || !*bttn_name' l.1722, '!robj' l.1725)  // NAME 3 agree qwen+sonnet [bttn_name 2 builder, id 1 neutral, tech_level 1 neutral, plain 1 neutral]; was Unknown_5B6410: the FAIL_IF's / neutral
	bool Unknown_All_Levels_Checked();					// (inline in 0x5B67C0) every tech level filter checked  // NAME 1: neutral (D10)
	void Set_Tech_Level_Filter(int tech_level, bool on, int source);	// 0x5B67C0: a tech level filter set (FAIL_IF l.1746, G_ASSERT 'source != USER_INPUT' l.1755)  // NAME 3 agree qwen+sonnet [tech_level 2 builder, source 3 agree, on 1 neutral]; was Unknown_5B67C0: the asserts' / neutral
	void Unknown_5B6A80(bool on, int source);			// 0x5B6A80: every tech level filter set (G_ASSERT l.1808)  // NAME 3 agree qwen+sonnet [source, on 1 neutral]: the assert's / neutral
	void Update_Filter_Buttons();								// 0x5B6CA0: the rows enabled at level 3 when nothing is pending	// NAME 3 agree qwen+sonnet; was Unknown_5B6CA0
	void Unknown_5B6D30();								// 0x5B6D30: the filter request warning (FAIL_IFs '!Client' l.1834, '!Client->As_Space_Client()' l.1835)  // NAME 1 neutral
	void Update_Category_Icons() { Update_Category_Icon(0); Update_Category_Icon(1); Update_Category_Icon(2); }	// (inline in 0x5B4680) the three columns' icons  // NAME 2 builder: what it does
	StarbaseViewClass *StarbaseView;							// +0x0AC (the constructor's view)	// NAME 3 agree qwen+sonnet; was Unknown0AC
	GadgetSlider *ListSlider;						// +0x0B0 (the list's slider: its +0xD4 the first row)	// NAME 3 agree qwen+sonnet; was Unknown0B0
	RefCountPtr<UIInvRobjStripClass> Unknown0B4;				// +0x0B4 'TSM01A.E%02d' (slots +0x58 / +0x5C / +0x7C passed on)
	RefCountPtr<UIInvRobjStripClass> ResultStrip;				// +0x0B8 'TSM01A.RESULT'	// NAME 3 agree qwen+sonnet; was Unknown0B8
	RefCountPtr<UIInvRobjStripClass> OverStrip;				// +0x0BC 'TSM01A.OVER'	// NAME 3 agree qwen+sonnet; was Unknown0BC
	CategoryColumnClass *CategoryColumns[3];				// +0x0C0 (the destructor deletes them)	// NAME 3 agree qwen+sonnet; was Unknown0C0
	ButtonGadgetClass *Unknown0CC[7];							// +0x0CC (+0xD0..+0xE4: slot +0x54's buttons 'exit', the category columns 'item00' / 'cat00' / 'sub00', 'recent00', 'go')
	ButtonGadgetClass *RowButtons[10];						// +0x0E8 the rows' buttons ('desc%02d')	// NAME 3 agree qwen+sonnet; was Unknown0E8
	RefCountPtr<RenderObjClass> ColumnIcons[3];			// +0x110	// NAME 3 agree qwen+sonnet; was Unknown110
	UIManuRowStruct TechLevelFilters[10];						// +0x11C the list's rows	// NAME 3 agree qwen+sonnet; was Unknown11C
	RefCountPtr<FontSys> RowNameTexts[10];			// +0x16C the rows' first texts	// NAME 3 agree qwen+sonnet; was Unknown16C
	RefCountPtr<FontSys> RowValueTexts[10];			// +0x194 the rows' second texts	// NAME 3 agree qwen+sonnet; was Unknown194
	const char *ListNames[500];						// +0x1BC the list's names ("" when empty)	// NAME 3 agree qwen+sonnet; was Unknown1BC
	bool Unknown98C[500];								// +0x98C
	int Unknown0B80[4];									// +0xB80 the pick on each level (-1 for none)
	int FirstRow;									// +0xB90 the first row shown	// NAME 3 agree qwen+sonnet; was Unknown0B90
	int ListCount;									// +0xB94 the entries in the list	// NAME 3 agree qwen+sonnet; was Unknown0B94
	int CurrentLevel;									// +0xB98 the current level (-1 for none; 3 the items)	// NAME 3 agree qwen+sonnet; was Unknown0B98
	int State;											// +0xB9C (UI_CLOSED when shut)  // NAME 3 agree qwen+sonnet: the assert's
	AuxDataClass *TargetAuxData;					// +0xBA0: the target item's aux data	// NAME 3 agree qwen+sonnet; was Unknown0BA0
	int Unknown0BA4;									// +0xBA4 (1 while an item id is pending)
	float Unknown0BA8;									// +0xBA8 (0x5B3A70: 1.0f)
	bool PDAWasOpen;									// +0xBAC	// NAME 3 agree qwen+sonnet; was Unknown0BAC
	bool Unknown0BAD;									// +0xBAD
	bool Unknown0BAE;									// +0xBAE
	int PendingItemId;									// +0xBB0 the item id asked for (-1 for none)	// NAME 3 agree qwen+sonnet; was Unknown0BB0
	bool Unknown0BB4;									// +0xBB4
	DurationClass NextFilterTime;							// +0xBB8 (slot +0x60: the next time a filter request is given back)	// NAME 3 agree qwen+sonnet; was Unknown0BB8
	unsigned int FilterRequestCount;							// +0xBC0 (compared with Unknown_B8183C)	// NAME 3 agree qwen+sonnet; was Unknown0BC0
};


#endif // UI_MANU_H
