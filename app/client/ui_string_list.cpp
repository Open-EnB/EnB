// Earth & Beyond client (reconstruction): app\Client\ui_string_list.cpp. Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include "rendobj.h"
#include "layer.h"
#include "refcount.h"
#include "..\shared\g_assert.h"
#include "gadget.h"
#include "fontmanager.h"
#include "gd_uisld.h"
#include "ui_mesh.h"
#include "ui_string_list.h"





















StringListInterfaceClass::StringListInterfaceClass(UIMeshClass *mesh, UIViewClass *view, LayerClass *layer, const char *format, bool owns_strings, int unknown) :
	InterfaceMemberClass(view, layer->Scene),
	TopIndex(0),
	Unknown0B8(0),
	OwnsStrings(owns_strings),
	Dirty(true),
	ScrollBar(NULL),
	Unknown0C4(0),
	Unknown0C8(0),
	Selected(NULL)
{
	char name[256];
	int i = -1;
	do {
		i++;
		sprintf(name, "DESC%02d", i);
	} while (mesh->Get_Bone_Index(name));
	int count = i;
	Lines.resize(count);

	for (i = 0; i < count; i++) {
		sprintf(name, "DESC%02d", i);
		sprintf(name, format, i);
		FontSys *string = TheFontManager->Get_Style(name, mesh->Peek_Object());

		G_ASSERT(string);
		if (string) {
			string->Add_Ref();
		}
		Lines[i] = new UIStringListLineStruct(string);
	}

	ScrollBar = new UISliderGadget(mesh->Peek_Object(), "pull_cargo01", "bar_cargo01", layer, 0, 0);
	Unknown64.Unknown_6870E0(ScrollBar, 1, view, 1, 0);
}


StringListInterfaceClass::~StringListInterfaceClass()
{
	Shown.clear();

	Clear();








	for (std::vector<UIStringListLineStruct *>::iterator line = Lines.begin(); line != Lines.end(); line++) {
		(*line)->Text->Release_Ref();
		delete *line;
		*line = NULL;
	}
	Lines.clear();
}




void StringListInterfaceClass::Clear()
{
	for (std::vector<UIStringListItemStruct *>::iterator it = Items.begin(); it != Items.end(); it++) {
		if (OwnsStrings) {
			delete [] (*it)->String;
		}
		delete *it;
		*it = NULL;
	}
	Items.clear();
}


void StringListInterfaceClass::One_Time()
{
}




void StringListInterfaceClass::Set_Dirty()
{
	Dirty = true;
}


void StringListInterfaceClass::Add(int id, const char *string)  // NAME 2 builder [id 2, string 2]
{
	char *copy;
	if (OwnsStrings) {
		copy = new char[strlen(string) + 1];
		strcpy(copy, string);
	} else {
		copy = (char *)string;
	}
	Items.push_back(new UIStringListItemStruct(id, copy));
	Set_Dirty();
	if (Active) {
		Update_Scroll_Bar();
	}
}



void StringListInterfaceClass::Activate()
{
	if (!Active) {
		Refresh();
		Update_Scroll_Bar();
		InterfaceMemberClass::Activate();
	}
}


void StringListInterfaceClass::Deactivate()
{
	if (Active) {
		InterfaceMemberClass::Deactivate();
	}
}


void StringListInterfaceClass::Update_Render()
{
	Refresh();
}


bool StringListInterfaceClass::Process_Input(int key)  // NAME 2 builder [key 2]
{
	switch (key) {
		case 1:
			TopIndex = ScrollBar->Get_Value();
			if (TopIndex < 0) {
				TopIndex = 0;
			}
			Dirty = true;
			return(true);
		default:
			key -= 2;
			if (key < (int)Lines.size()) {
				UIStringListItemStruct *item = Shown[key];
				if (Selected != item) {
					Selected = item;
				}
			}
	}
	return(false);
}

bool StringListInterfaceClass::Refresh()
{
	if (!Dirty) {
		return(false);
	}

	Shown.clear();
	std::vector<UIStringListItemStruct *>::iterator it = Items.begin() + TopIndex;
	std::vector<UIStringListLineStruct *>::iterator line_it = Lines.begin();
	for (; line_it != Lines.end(); ) {
		if (it == Items.end()) {
			break;
		}
		UIStringListLineStruct *line = *line_it++;
		G_ASSERT(line);
		if (line) {

			UIStringListItemStruct *item = *it++;


			G_ASSERT(item);
			if (item) {
				line->Text->Change_Text(item->String, (item == Selected) ? 2 : 0);
				Shown.push_back(item);
			}
		}
	}





	for (; line_it != Lines.end(); ) {
		UIStringListLineStruct *line = *line_it++;
		G_ASSERT(line);
		if (line) {
			line->Text->Change_Text(" ", 0);
		}
	}
	Dirty = false;
	return(true);
}







int StringListInterfaceClass::Find(int id)  // NAME 2 builder [id 2]
{
	std::vector<UIStringListItemStruct *>::iterator iterator;
	for (iterator = Items.begin(); iterator != Items.end(); iterator++) {
		if ((*iterator)->Id == id) {
			return(iterator - Items.begin());
		}
	}
	G_ASSERT(iterator != Items.end());
	return(0);
}


static void Set_Bottom(UISliderGadget *bar, int count)	// device (D302): inline-helper, holds 0x648AA0 and 0x648C50 (UK 2026-12-11: Update_Scroll_Bar with the two tests written out stays out of line in Add / Activate, res 56; the keyword drops its uncalled copy 0x649090)  // NAME 2 builder [bar 2, count 2]: moves the slider's range to count when it differs
{
	if (count != bar->Unknown0AC) {
		bar->Set_Range(count, bar->Unknown0B0, bar->Unknown0B4);
	}
}

// 0x649090
void StringListInterfaceClass::Update_Scroll_Bar()
{
	if (ScrollBar->Unknown0B0 != 0) {
		ScrollBar->Set_Range(ScrollBar->Unknown0AC, 0, ScrollBar->Unknown0B4);
	}
	unsigned int lines = Lines.size();
	unsigned int items = Items.size();
	if (lines >= items) {
		Set_Bottom(ScrollBar, 0);
	} else {
		Set_Bottom(ScrollBar, items - lines);
	}
}







/*
**	Reconstruction notes
**
**	Client 0x6483D0-0x649860 (the object's guarded <string> initialiser at 0x649840; the adjustor
**	thunks 0x649870 / 0x649880 to the deleting destructor follow it; 0x649890, 'TRADE01A', is the
**	next object). Own functions 0x6483D0-0x649090, then the vector instances 0x649170-0x649800:
**	~vector 0x649170 (items) / 0x6491B0 (lines), the items' erase 0x6491F0, _Destroy 0x649240,
**	insert 0x649520 and copy 0x6497C0, the lines' insert 0x649260, _Destroy 0x649500 and copy 0x649800.
**
**	Forms the bytes settle: the destructor calls Clear() (its erase stays out of line, 0x6491F0) and
**	clear()s the shown items; Update_Scroll_Bar 0x649090 is inlined by Add and Activate (insert stays
**	out of line) and kept uncalled out of line; the constructor counts the
**	bones in one variable and keeps the count in another, and takes a sixth, unused argument
**	(ret 0x18); Unknown_68 is a switch (dec / je).
*/
