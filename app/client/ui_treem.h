// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: app\client\ui_treem.h (PROVISIONAL, D137: the header of ui_treem.cpp)
**
**	A tree of strings with plus / minus buttons shown in a mesh's 'DESC%02d' / 'PM%02d' bones
**	(ui_treem.cpp, 0x654860-0x656FF0). No constructor call to it survives in the client.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UI_TREEM_H  // NAME 1 [ui_treem.h]: provisional header name for ui_treem.cpp
#define UI_TREEM_H

#include "intrface.h"
#include "vector.h"

class UIMeshClass;
class UIViewClass;
class LayerClass;
class FontSys;
class TextureClass;
class UIMeshBttnClass;
class UIMeshSliderClass;


// The tree (0xF8 bytes, tables 0xAF9110 / 0xAF9104 / 0xAF90F8)
class TreeMenuInterface : public InterfaceMemberClass  // NAME 5 thunk confirmed; was UITreeMClass: 7 of 22 slots land, chance 3.7e-11 over 1.29M (NS 2026-12-04)
{
public:
	// One item of the tree (16 bytes; the vector instances compare items by address)
	struct ItemStruct  // NAME 5 thunk confirmed: nested, 19 of 30 slots land as TreeMenuInterface::ItemStruct (IM8 ccs.py --owner, 1e-48 expected false); was UITreeMItemStruct
	{
		bool operator == (const ItemStruct &that) const { return(&that == this); }	// NAME 2 builder [that 2]
		bool operator != (const ItemStruct &that) const { return(&that != this); }	// NAME 2 builder [that 2]

		int Id;												// +0x00 (what Find looks up)  // NAME 3 agree qwen+sonnet: neutral
		char *String;										// +0x04 (copied when the tree owns its strings)  // NAME 1: neutral
		int Level;											// +0x08  // NAME 5: the asserts' 'item->Level'
		unsigned int Flags;									// +0x0C (1 has children, 2 open, 0x10 shown)  // NAME 3 agree qwen+sonnet: neutral
	};

	// One shown line (12 bytes)
	struct LineStruct  // NAME 5 thunk confirmed: nested, 12 of 14 slots land as TreeMenuInterface::LineStruct (IM8 subchk.py, its sibling's owner); was UITreeMLineStruct
	{
		bool operator == (const LineStruct &that) const { return(&that == this); }	// NAME 2 builder [that 2]
		bool operator != (const LineStruct &that) const { return(&that != this); }	// NAME 2 builder [that 2]

		UIMeshBttnClass *Desc;							// +0x00 ('DESC%02d')  // NAME 3 agree qwen+sonnet: the bone's
		UIMeshBttnClass *PlusMinus;						// +0x04 ('PM%02d')  // NAME 3 agree qwen+sonnet: the bone's
		FontSys *String;									// +0x08  // NAME 5: the assert's 'line->String'
	};
	TreeMenuInterface(UIMeshClass &mesh, UIViewClass *view, LayerClass &layer, const char *format, bool owns_strings);	// 0x654860 (ret 0x14)  // NAME 5 thunk confirmed [view 2, layer 2, format 2, owns_strings 2, mesh 2]  // NAME 5 thunk probable (sigpass 2026-12-05): ptrref PA>AA: LayerClass & (the body only dereferences it)
	virtual ~TreeMenuInterface();							// 0x654E50 (deleting 0x654D80)  // NAME 5 thunk confirmed
	virtual void One_Time();							// 0x654E30 (empty)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// 0x655330 (opens: the lines shown, the scroll bar set)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// 0x655420 (closes when active)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// 0x655440 (the lines shown)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// 0x655460 (1 the scroll bar, 2.. a line's text or plus / minus button)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Add(int id, const char *string);		// +0x88 0x655070 (a top-level item)  // NAME 3 agree qwen+sonnet: what it does
	virtual void Add_Child(int id, const char *string, int parent);	// +0x8C 0x6551B0 (an item under the item 'parent')  // NAME 3 agree qwen+sonnet: what it does
	virtual bool Refresh();								// +0x90 0x655700 (the lines' texts and buttons from the items; false when unchanged)  // NAME 3 agree qwen+sonnet: what it does
	ItemStruct *Prev(ItemStruct *item);			// 0x655AA0  // NAME 3 agree qwen+sonnet: what it does
	ItemStruct *Next(ItemStruct *item);			// 0x655AD0  // NAME 3 agree qwen+sonnet: what it does
	ItemStruct *Next_Shown(ItemStruct *item);		// 0x655B10  // NAME 3 agree qwen+sonnet: what it does
	ItemStruct *Parent(ItemStruct *item);			// 0x655D40  // NAME 3 agree qwen+sonnet: what it does
	protected: ItemStruct *Next_Sibling(ItemStruct *item); public:	// 0x655DE0: protected (IAE) by the thunk order  // NAME 5 thunk probable [item 2]
	void Open(ItemStruct *item);					// 0x655E50  // NAME 3 agree qwen+sonnet: what it does
	void Close(ItemStruct *item);				// 0x655F70  // NAME 3 agree qwen+sonnet: what it does
	void Toggle(ItemStruct *item);				// 0x6560A0  // NAME 3 agree qwen+sonnet: what it does
	int Find(int id);									// 0x656300 (the item's index; G_ASSERT 'false')  // NAME 3 agree qwen+sonnet: what it does
	void Update_Scroll_Bar();							// 0x656350  // NAME 3 agree qwen+sonnet: what it does

	DynamicVectorClass<ItemStruct> Items;		// +0x84  // NAME 3 agree qwen+sonnet: neutral
	DynamicVectorClass<LineStruct> Lines;		// +0x9C (one per 'DESC%02d' bone)  // NAME 3 agree qwen+sonnet: neutral
	VectorClass<ItemStruct *> Shown;				// +0xB4 (the items on the lines)  // NAME 3 agree qwen+sonnet: neutral
	ItemStruct *Opened;							// +0xC4 (the item last opened: its children drawn in style 2)  // NAME 3 agree qwen+sonnet: neutral
	int TopIndex;										// +0xC8 (the scroll bar's first top-level item)  // NAME 3 agree qwen+sonnet: neutral
	int ShownCount;										// +0xCC (items shown)  // NAME 3 agree qwen+sonnet: neutral
	int TopCount;										// +0xD0 (top-level items)  // NAME 3 agree qwen+sonnet: neutral
	bool OwnsStrings;									// +0xD4  // NAME 3 agree qwen+sonnet: neutral
	bool Unknown0D5;									// +0xD5 (set by the constructor, cleared by Refresh)
	bool Dirty;											// +0xD6  // NAME 3 agree qwen+sonnet: neutral
	int Unknown0D8;										// +0xD8
	UIMeshSliderClass *ScrollBar;				// +0xDC ('pull_cargo01', 'bar_cargo01')  // NAME 3 agree qwen+sonnet: neutral
	unsigned int ClickTime;								// +0xE0 (a text's first click, for the double click)  // NAME 3 agree qwen+sonnet: neutral
	int ClickIndex;										// +0xE4  // NAME 3 agree qwen+sonnet: neutral
	ItemStruct *Selected;						// +0xE8  // NAME 3 agree qwen+sonnet: neutral
	TextureClass *MinusTexture;							// +0xEC ('IF_MINUS.TGA')  // NAME 3 agree qwen+sonnet: neutral
	TextureClass *PlusTexture;							// +0xF0 ('IF_PLUS.TGA')  // NAME 3 agree qwen+sonnet: neutral
	TextureClass *NoneTexture;							// +0xF4 ('IF_NONE.TGA')  // NAME 3 agree qwen+sonnet: neutral
};

#endif
