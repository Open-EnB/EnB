// Earth & Beyond client (reconstruction): app\Client\ui_treem.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ww3d.h"
#include "rendobj.h"
#include "layer.h"
#include "refcount.h"
#include "texture.h"
#include "assetmgr.h"
#include "..\shared\g_assert.h"
#include "gadget.h"
#include "fontmanager.h"
#include "gd_uisld.h"
#include "local_interface_sort.h"
#include "ui_mesh.h"
#include "ui_treem.h"
#include "..\audio\soundlib.h"





































TreeMenuInterface::TreeMenuInterface(UIMeshClass &mesh, UIViewClass *view, LayerClass &layer, const char *format, bool owns_strings) :  // NAME 5 thunk confirmed [mesh 2]
	InterfaceMemberClass(view, layer.Scene),
	Lines(16),
	Opened(NULL),
	TopIndex(0),
	ShownCount(0),
	TopCount(0),
	OwnsStrings(owns_strings),
	Unknown0D5(true),
	Dirty(true),
	ScrollBar(NULL),
	ClickTime(0),
	Selected(NULL)
{
	char name[256];
	int id = 2;
	int i = 0;
	while (true) {
		sprintf(name, "DESC%02d", i);
		if (!mesh.Get_Bone_Index(name)) {
			break;
		}
		TreeMenuInterface::LineStruct *line = Lines.Uninitialized_Add();	// NAME 2 builder
		line->Desc = new UIMeshBttnClass(&mesh, name, layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 5);
		Unknown64.Unknown_6870E0(line->Desc, id++, view, 1, 0);

		sprintf(name, "PM%02d", i);
		G_ASSERT(mesh.Get_Bone_Index(name));
		line->PlusMinus = new UIMeshBttnClass(&mesh, name, layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 4);
		Unknown64.Unknown_6870E0(line->PlusMinus, id++, view, 1, 0);

		sprintf(name, format, i);
		line->String = TheFontManager->Get_Style(name, mesh.Peek_Object());


		G_ASSERT(line->String);
		line->String->Add_Ref();
		i++;
	}

	MinusTexture = WW3DAssetManager::Get_Instance()->Get_Texture("IF_MINUS.TGA", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true);
	PlusTexture = WW3DAssetManager::Get_Instance()->Get_Texture("IF_PLUS.TGA", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true);
	NoneTexture = WW3DAssetManager::Get_Instance()->Get_Texture("IF_NONE.TGA", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true);

	ScrollBar = new UISliderGadget(mesh.Peek_Object(), "pull_cargo01", "bar_cargo01", &layer, 0, 0);
	Unknown64.Unknown_6870E0(ScrollBar, 1, view, 1, 0);
}


void TreeMenuInterface::One_Time()
{
}


TreeMenuInterface::~TreeMenuInterface()  // NAME 5 thunk confirmed
{
	if (OwnsStrings) {
		for (int i = 0; i < Items.Count(); i++) {
			free(Items[i].String);
		}
	}
	for (int j = 0; j < Lines.Count(); j++) {
		TreeMenuInterface::LineStruct &line = Lines[j];	// NAME 2 builder
		line.String->Release_Ref();
	}
	NoneTexture->Release_Ref();
	MinusTexture->Release_Ref();
	PlusTexture->Release_Ref();
}


void TreeMenuInterface::Add(int id, const char *string)  // NAME 2 builder [id 2, string 2]
{
	TreeMenuInterface::ItemStruct *item = Items.Uninitialized_Add();	// NAME 2 builder
	item->Id = id;
	if (OwnsStrings) {
		string = strdup(string);
	}
	item->String = (char *)string;
	item->Level = 0;
	item->Flags = 0x10;
	ShownCount++;
	TopCount++;
	Dirty = true;
	if (Active) {
		Update_Scroll_Bar();
	}
}


void TreeMenuInterface::Add_Child(int id, const char *string, int parent)  // NAME 2 builder [id 2, string 2, parent 2]
{
	int index = Find(parent);
	TreeMenuInterface::ItemStruct &item = Items[index];	// NAME 2 builder
	item.Flags |= 1;
	TreeMenuInterface::ItemStruct child;	// NAME 2 builder
	if (OwnsStrings) {
		child.String = strdup(string);
	} else {
		child.String = (char *)string;
	}
	child.Id = id;
	child.Level = item.Level + 1;
	child.Flags = 0;
	Items.Insert(index + 1, child);
	Dirty = true;
}


void TreeMenuInterface::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort(this);
		Refresh();
		Update_Scroll_Bar();
		InterfaceMemberClass::Activate();
	}
}


void TreeMenuInterface::Deactivate()
{
	if (Active) {
		InterfaceMemberClass::Deactivate();
	}
}


void TreeMenuInterface::Update_Render()
{
	Refresh();
}


// 0x655460: falls through to InterfaceMemberClass::Process_Input(key) (0x5156D0, inlined)
bool TreeMenuInterface::Process_Input(int key)  // NAME 2 builder [key 2]
{
	switch (key) {
		case 1:
			TopIndex = ScrollBar->Get_Value();
			Dirty = true;
			return(true);
		default:
			key -= 2;
			bool plus_minus = (key % 2) == 1;
			int index = key / 2;
			if (index < Lines.Count()) {
				TreeMenuInterface::ItemStruct *item = Shown[index];	// NAME 2 builder
				if (!plus_minus && Selected != item) {
					Selected = item;
				}
				if (item->Flags & 1) {
					if (!plus_minus) {
						unsigned int time = WW3D::Get_Frame_Time();
						if (time - ClickTime > 1000000) {
							ClickTime = time;
							ClickIndex = index;
							return(true);
						}
						if (index != ClickIndex) {
							return(true);
						}
					}
					Toggle(item);
					SoundLibrary::Play_2D_Sound("TextClick01.wav", 2);
					return(true);
				}
			}
	}
	return(InterfaceMemberClass::Process_Input(key));
}












































bool TreeMenuInterface::Refresh()
{
	if (Dirty) {
	Shown.Clear();
	Shown.Resize(Lines.Count());
	TreeMenuInterface::ItemStruct *item = &Items[0];	// NAME 2 builder
	int i;
	for (i = 0; i < TopIndex; i++) {
		item = Next_Sibling(item);
		G_ASSERT(item);
	}

	for (i = 0; i < Lines.Count(); i++) {
		TreeMenuInterface::LineStruct *line = &Lines[i];	// NAME 2 builder
		if (item != NULL) {
			char text[256];
			memset(text, ' ', sizeof(text));
			text[item->Level] = '\0';
			strcat(text, item->String);
			if (Opened != NULL && Parent(item) == Opened) {
				line->String->Change_Text(text, 2);
			} else {
				line->String->Change_Text(text, 0);
			}
			if (item->Flags & 1) {
				line->PlusMinus->Enable(true);
				line->Desc->Enable(true);
				if (item->Flags & 2) {
					line->PlusMinus->Set_Texture(MinusTexture);
				} else {
					line->PlusMinus->Set_Texture(PlusTexture);
				}
			} else {
				if (item->Level != 0) {
					line->PlusMinus->Enable(false);
				} else {
					line->PlusMinus->Set_Texture(NoneTexture);
					line->PlusMinus->Enable(true);
				}
				line->Desc->Enable(true);
			}
			Shown[i] = item;
			item = Next_Shown(item);
		} else {
			line->String->Change_Text(" ", 0);
			line->PlusMinus->Enable(false);
			line->Desc->Enable(false);
			Shown[i] = NULL;
		}
	}
	Opened = NULL;
	Unknown0D5 = false;
	Dirty = false;
	return(true);
	}
	return(false);
}


TreeMenuInterface::ItemStruct *TreeMenuInterface::Prev(TreeMenuInterface::ItemStruct *item)  // NAME 2 builder [item 2]
{
	if (item != NULL && item > &Items[0]) {
		return(item - 1);
	}
	return(NULL);
}


TreeMenuInterface::ItemStruct *TreeMenuInterface::Next(TreeMenuInterface::ItemStruct *item)  // NAME 2 builder [item 2]
{
	if (item != NULL && item < &Items[Items.Count() - 1]) {
		return(item + 1);
	}
	return(NULL);
}




















TreeMenuInterface::ItemStruct *TreeMenuInterface::Next_Shown(TreeMenuInterface::ItemStruct *item)  // NAME 2 builder [item 2]
{
	TreeMenuInterface::ItemStruct *next;	// NAME 2 builder
	if (item->Flags & 2) {
		next = Next(item);
		G_ASSERT(item->Level + 1 == next->Level);
		return(next);
	}

	next = Next_Sibling(item);
	if (next != NULL) {


		G_ASSERT(item->Level == next->Level);
		return(next);
	}

	TreeMenuInterface::ItemStruct *parent = item;	// NAME 2 builder
	next = NULL;
	while ((parent = Parent(parent)) != NULL) {
		next = Next_Sibling(parent);
		if (next != NULL) {
			break;
		}
	}
	return(next);
}





TreeMenuInterface::ItemStruct *TreeMenuInterface::Parent(TreeMenuInterface::ItemStruct *item)  // NAME 2 builder [item 2]
{
	if (item->Level == 0) {
		return(NULL);
	}
	for (TreeMenuInterface::ItemStruct *prev = Prev(item); prev != NULL; prev = Prev(prev)) {	// NAME 2 builder
		if (prev->Level < item->Level) {
			G_ASSERT(prev->Level + 1 == item->Level);
			return(prev);
		}
	}

	G_ASSERT(false);
	return(NULL);
}


TreeMenuInterface::ItemStruct *TreeMenuInterface::Next_Sibling(TreeMenuInterface::ItemStruct *item)  // NAME 2 builder [item 2]
{
	bool valid = item != NULL && item < &Items[Items.Count() - 1]; TreeMenuInterface::ItemStruct *next = valid ? item + 1 : NULL;	// NAME 2 builder [valid 2, next 2]
	while (next != NULL) {
		if (next->Level == item->Level) { return(next); }
		if (next->Level < item->Level) { break; }
		next = Next(next);
	}
	return(NULL);
}









void TreeMenuInterface::Open(TreeMenuInterface::ItemStruct *item)  // NAME 2 builder [item 2]
{
	if (item->Flags & 1) {
		item->Flags |= 2;
		Opened = item;
		for (TreeMenuInterface::ItemStruct *next = Next(item); next != NULL; next = Next_Sibling(next)) {	// NAME 2 builder
			G_ASSERT(item->Level + 1 == next->Level);
			ShownCount++;
			next->Flags |= 0x10;
		}
		Dirty = true;
	}
}






void TreeMenuInterface::Close(TreeMenuInterface::ItemStruct *item)  // NAME 2 builder [item 2]
{
	if (item->Flags & 1) {
		item->Flags &= ~2;
		for (TreeMenuInterface::ItemStruct *next = Next(item); next != NULL; next = Next_Sibling(next)) {	// NAME 2 builder
			G_ASSERT(item->Level + 1 == next->Level);
			Close(next);
			ShownCount--;
			next->Flags &= ~0x10;
		}
		Dirty = true;
	}
}


void TreeMenuInterface::Toggle(TreeMenuInterface::ItemStruct *item)  // NAME 2 builder [item 2]
{
	if (item->Flags & 2) {
		Close(item);
	} else {
		Open(item);
	}
}










int TreeMenuInterface::Find(int id)  // NAME 2 builder [id 2]
{
	for (int i = 0; i < Items.Count(); i++) {
		if (Items[i].Id == id) {
			return(i);
		}
	}
	G_ASSERT(false);
	return(0);
}


void TreeMenuInterface::Update_Scroll_Bar()
{
	if (ScrollBar->Unknown0B0 != 0) {
		ScrollBar->Set_Range(ScrollBar->Unknown0AC, 0, ScrollBar->Unknown0B4);
	}
	int count = TopCount - 1;
	if (count != ScrollBar->Unknown0AC) {
		ScrollBar->Set_Range(count, ScrollBar->Unknown0B0, ScrollBar->Unknown0B4);
	}
}

/*
**	Reconstruction notes
**
**	Client 0x654860-0x656FF0 (__FILE__ e:\build\beta\G\app\Client\ui_treem.cpp, 0xB8C240). The object
**	starts with the constructor 0x654860 (0x6547C0-0x654850 are ui_trade.cpp's: its RefCountPtr
**	assignment and its adjustor thunks to 0x650790) and ends with the adjustor thunks 0x656FD0 / 0x656FE0
**	to the deleting destructor, after the guarded <string> initialiser 0x656FA0; 0x656FF0 ('Inv_Sort_Vault',
**	'fa_vault00a.ini') is ui_vault.cpp's. Own functions 0x654860-0x656350, then wwlib vector.h's
**	instances 0x6563D0-0x656F30 for the items (DynamicVectorClass, 16 bytes), the lines
**	(DynamicVectorClass, 12 bytes) and the shown items (VectorClass of pointers); their ID / operator==
**	compare elements by address, so the element structs' operators do.
**
**	No constructor call to the class survives in the client (the constructor and Add / Add_Child have no
**	callers; the tables 0xAF9110 / 0xAF9104 / 0xAF90F8 are stored only by the constructor and destructor).
**	Prev, Next, Parent, Toggle, Find and Update_Scroll_Bar are uncalled out-of-line copies of functions
**	the earlier ones inline; Next_Sibling (0x655DE0) and Close (0x655F70) are also called.
**
**	Forms the bytes settle: the constructor's bone loop is a while (true) with the count kept in i; the
**	destructor releases the textures in the order none, minus, plus; Add_Child builds the new item in a
**	stack temporary before DynamicVectorClass::Insert; Unknown_68 tests 'plus / minus' once as a bool and
**	reads the frame time once; Refresh's early-out is the else of 'if (Dirty)'; Next_Shown walks up with a
**	separate parent variable and returns one result variable.
*/
