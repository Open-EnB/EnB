// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: app\client\ui_string_list.h (PROVISIONAL, D137: the header of ui_string_list.cpp)
**
**	A scrolled list of strings shown in a mesh's 'DESC%02d' text styles (ui_string_list.cpp,
**	0x6483D0-0x649860). No constructor call to it survives in the client.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UI_STRING_LIST_H  // NAME 1 [ui_string_list.h]: provisional header name for ui_string_list.cpp
#define UI_STRING_LIST_H

#include "intrface.h"
#include <vector>

class UIMeshClass;
class UIViewClass;
class LayerClass;
class FontSys;
class UIMeshSliderClass;

// One entry of the list (8 bytes)
struct UIStringListItemStruct  // NAME 1: neutral (D10)
{
	UIStringListItemStruct(int id, char *string) : Id(id), String(string) {}
	int Id;												// +0x00 (what 0x649010 looks up)  // NAME 3 agree qwen+sonnet: neutral
	char *String;										// +0x04 (copied when the list owns its strings)  // NAME 3 agree qwen+sonnet: what Change_Text gets
};

// One shown line (4 bytes): its text style, referenced
struct UIStringListLineStruct  // NAME 1: neutral (D10)
{
	UIStringListLineStruct(FontSys *text) : Text(text) {}
	FontSys *Text;										// +0x00  // NAME 3 agree qwen+sonnet: neutral
};

// The list (0xD0 bytes, tables 0xAF8770 / 0xAF8764 / 0xAF8758)
class StringListInterfaceClass : public InterfaceMemberClass  // NAME 5 thunk confirmed; was UIStringListClass: 7 of 13 slots land, chance 5.1e-14 (FS 2026-12-04)
{
public:
	StringListInterfaceClass(UIMeshClass *mesh, UIViewClass *view, LayerClass *layer, const char *format, bool owns_strings, int unknown);	// 0x6483D0 (ret 0x18: the last argument unused)  // NAME 3 agree qwen+sonnet [mesh 1 neutral, view 1 neutral, layer 1 neutral, format 1 neutral, owns_strings 1 neutral, unknown 1 neutral]: what it does with them
	virtual ~StringListInterfaceClass();						// 0x648770 (deleting 0x648740)  // NAME 5 thunk confirmed
	virtual void One_Time();							// 0x648A60 (empty)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x648C50 (opens: the lines shown, the scroll bar set)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x648D60 (closes when active)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x648D80 (the lines shown)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x648DA0 (1 the scroll bar, 2.. a line selected)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Add(int id, const char *string);		// +0x88 0x648AA0  // NAME 1: what it does
	virtual bool Refresh();								// +0x8C 0x648E40 (the lines' texts from the items; false when unchanged)  // NAME 3 agree qwen+sonnet: what it does
	void Clear();										// 0x648990  // NAME 3 agree qwen+sonnet: what it does
	void Set_Dirty();									// 0x648A80  // NAME 3 agree qwen+sonnet: what it does
	int Find(int id);									// 0x649010 (the item's index; G_ASSERT 'iterator != Items.end()')  // NAME 3 agree qwen+sonnet: what it does
	void Update_Scroll_Bar();							// 0x649090 (inlined by Add and Activate, the out-of-line copy uncalled)  // NAME 3 agree qwen+sonnet: what it does; was Unknown_649090 (the out-of-line copy of this layer)


	std::vector<UIStringListItemStruct *> Items;		// +0x84  // NAME 5 assert: ui_string_list.cpp l.242
	std::vector<UIStringListItemStruct *> Shown;		// +0x94 (the items on the lines)  // NAME 3 agree qwen+sonnet: neutral
	std::vector<UIStringListLineStruct *> Lines;		// +0xA4 (one per 'DESC%02d' bone)  // NAME 3 agree qwen+sonnet: neutral
	int TopIndex;										// +0xB4 (the scroll bar's first row)  // NAME 3 agree qwen+sonnet: neutral
	int Unknown0B8;										// +0xB8
	bool OwnsStrings;									// +0xBC  // NAME 3 agree qwen+sonnet: neutral
	bool Dirty;											// +0xBD  // NAME 3 agree qwen+sonnet: neutral
	UIMeshSliderClass *ScrollBar;				// +0xC0 ('pull_cargo01', 'bar_cargo01')  // NAME 3 agree qwen+sonnet: neutral
	int Unknown0C4;										// +0xC4
	int Unknown0C8;										// +0xC8
	UIStringListItemStruct *Selected;					// +0xCC  // NAME 3 agree qwen+sonnet: neutral
};

#endif
