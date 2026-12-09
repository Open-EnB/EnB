// Earth & Beyond client (reconstruction): app\Client\ui_ptnew.cpp. Notes at the end of the file.
#include <stdio.h>
#include "..\shared\auth_product.h"
#include "rendobj.h"
#include "layer.h"
#include "refcount.h"
#include "..\shared\g_assert.h"
#include "gadget.h"
#include "fontmanager.h"
#include "gd_uisld.h"
#include "local_interface_sort.h"
#include "assetmgr.h"
#include "ui_ptnew.h"



















#include "pt_data.h"

















































// 0x5DF970
UIPTNewClass::UIPTNewClass(UIViewClass *view, LayerClass *layer) :
	InterfaceMemberClass(view, layer->Peek_Scene()),
	Layer(*layer),
	ScrollBar(NULL),
	SelectedItem(-1),
	SelectedRow(-1),
	ButtonsMade(false)
{
	ListScreen = WW3DAssetManager::Get_Instance()->Create_Render_Obj("TLI11A"); G_ASSERT(ListScreen);
	DescScreen = WW3DAssetManager::Get_Instance()->Create_Render_Obj("TLI07A"); G_ASSERT(DescScreen);
	ScrollBar = new UISliderGadget(ListScreen, "pull_cargo02", "bar_cargo03", &Layer, 0, 0);
	Unknown64.Unknown_6870E0(ScrollBar, 1, View, 1, 1);
	NewsList = new NewsListClass;
}

// 0x5DFBB0
UIPTNewClass::~UIPTNewClass()
{
	Deactivate();
	ListScreen->Release_Ref();
	DescScreen->Release_Ref();
	GadgetClass::Destroy(ScrollBar);
	ScrollBar = NULL;
	delete NewsList;
}

// 0x5DFDC0
void UIPTNewClass::One_Time()
{
	Initialize();
}

// 0x5DFDE0
void UIPTNewClass::Activate()
{
	if (!Active) {
		InterfaceSortScopeClass sort(this);
		ListScreen->Add(Layer.Peek_Scene());
		DescScreen->Add(Layer.Peek_Scene());
		TheFontManager->Add(ListScreen);
		TheFontManager->Add(DescScreen);
		{
			char name[32];	// NAME 2 builder
			int i = 0;	// NAME 2 builder
			while (true) {
				sprintf(name, "Date%02d_PT_NEWS", i);
				FontSys *date = TheFontManager->Get_Style(name, ListScreen);	// NAME 2 builder
				if (!date) break;
				UIPTNewRowStruct *row = new UIPTNewRowStruct;	// NAME 2 builder
				Rows.push_back(row);
				row->Date = date;
				sprintf(name, "Location%02d_PT_NEWS", i);
				row->Location = TheFontManager->Get_Style(name, ListScreen);
				sprintf(name, "Title%02d_PT_NEWS", i);
				row->Title = TheFontManager->Get_Style(name, ListScreen);
				i++;
			}
		}
		{
			char name[32];	// NAME 2 builder
			if (!ButtonsMade) {
				unsigned int j;	// NAME 2 builder
				for (j = 0; j < Rows.size(); j++) {
					sprintf(name, "B%02d", j);
					RenderObjClass *robj = ListScreen->Get_Sub_Object_By_Name(name);	// NAME 2 builder
					GadgetClass *button = new UIMeshBttnClass(robj, Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 0);	// NAME 2 builder
					robj->Release_Ref();
					Unknown64.Unknown_6870E0(button, j + 5, View, 1, 0);
				}
				for (j = 0; j < 3; j++) {
					sprintf(name, "S%02d", j);
					RenderObjClass *robj = ListScreen->Get_Sub_Object_By_Name(name);	// NAME 2 builder
					GadgetClass *button = new UIMeshBttnClass(robj, Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 0);	// NAME 2 builder
					robj->Release_Ref();
					Unknown64.Unknown_6870E0(button, j + 2, View, 1, 0);
				}
				ButtonsMade = true;
			}
		}
		InterfaceMemberClass::Activate();
		Unknown_5E0470();
	}
}

// 0x5E0180
void UIPTNewClass::Deactivate()
{
	if (Active) {
		TheFontManager->Remove(ListScreen);
		TheFontManager->Remove(DescScreen);
		ListScreen->Remove();
		DescScreen->Remove();
		for (std::vector<UIPTNewRowStruct *>::iterator it = Rows.begin(); it != Rows.end(); it++) {
			delete *it;
		}
		Rows.clear();
		InterfaceMemberClass::Deactivate();
	}
}

// 0x5E0260
void UIPTNewClass::Update_Render()
{
}

// 0x5E0280
bool UIPTNewClass::Process_Input(int key)
{
	switch (key) {
		case 1:
			Unknown_5E0470();
			return(true);
		case 2:
			return(true);
		case 3:
			return(true);
		case 4:
			return(true);
	}
	Select_Item(ScrollBar->Get_Value() + key - 5);
	return(true);
}

// 0x5E03A0
void UIPTNewClass::Select_Item(int index)
{
	if (index < NewsList->Count()) {
		if (SelectedItem != index || index == -1) {
			SelectedItem = index;
			Unknown_5E0470();
		}
		FontGroup *font = TheFontManager->Find(DescScreen);  // NAME 2 builder
		if (SelectedItem <= -1) {
			font->Unknown_6D0A70("WRAP_NEWS00_PT_NEWS", "Select News");
		} else {
			font->Unknown_6D0A70("WRAP_NEWS00_PT_NEWS", NewsList->Get_Record(SelectedItem)->Story);
		}
	}
}

// 0x5E0470
void UIPTNewClass::Unknown_5E0470()
{
	if (ScrollBar->Unknown0B0) {
		ScrollBar->Set_Range(ScrollBar->Unknown0AC, 0, ScrollBar->Unknown0B4);
	}
	int count = NewsList->Count() < 0 ? 0 : NewsList->Count();

	if (count != ScrollBar->Unknown0AC) {
		ScrollBar->Set_Range(count, ScrollBar->Unknown0B0, ScrollBar->Unknown0B4);
	}
	int index = ScrollBar->Get_Value();	// NAME 3 agree qwen+sonnet
	int old = SelectedRow;
	int row = 0;
	SelectedRow = SelectedItem - index;
	for (std::vector<UIPTNewRowStruct *>::iterator it = Rows.begin(); it != Rows.end(); it++) {
		if (old == row) {
			(*it)->Date->Set_Has_Focus(false);
			(*it)->Location->Set_Has_Focus(false);
			(*it)->Title->Set_Has_Focus(false);
		}
		if (SelectedRow == row) {
			(*it)->Date->Set_Has_Focus(true);
			(*it)->Location->Set_Has_Focus(true);
			(*it)->Title->Set_Has_Focus(true);
		}
		row++;
		NewsRecordStruct *record = NewsList->Get_Record(index++);
		if (record) {
			(*it)->Date->Change_Text(record->Date, 0);
			(*it)->Location->Change_Text(record->Location, 0);
			(*it)->Title->Change_Text(record->Headline, 0);
		} else {
			(*it)->Date->Change_Text(" ", 0);
			(*it)->Location->Change_Text(" ", 0);
			(*it)->Title->Change_Text(" ", 0);
		}

	}
}

/*
**	Reconstruction notes (app\Client\ui_ptnew.cpp, the petition terminal's news page: ui_pterm.cpp's 0x5DE030
**	makes it, 0xD4 bytes).
**
**	The client's __FILE__ (0xB84E6C) and the constructor's G_ASSERTs on lines 92 / 93 ('ListScreen' 'TLI11A',
**	'DescScreen' 'TLI07A') name the file and the two screens; the class name is class-from-file (D24). The object
**	runs from the constructor 0x5DF970 through the adjustor thunks 0x5E09B0 / 0x5E09C0; ui_ptppl.cpp's
**	constructor follows at 0x5E09D0. The page is ui_ptmis.cpp's pattern (tables 0xAF6244 / 0xAF6238 /
**	0xAF622C; template copies 0x5E0680 ~vector, 0x5E06C0 _Destroy, 0x5E06E0 insert); it differs in its strings,
**	in releasing the screens before the scroll bar and the list in its destructor, and in opening on the list
**	(0x5E0470) instead of a cleared selection.
**
**	pt_data.cpp's news list (0x696810) comes from pt_data.h (included where its local declaration stood); the
**	scroll bar 0x675370 is gd_uisld.h's UISliderGadget (its local declaration's lines left blank). The class is
**	declared in ui_ptnew.h (PROVISIONAL name, D137).
*/
