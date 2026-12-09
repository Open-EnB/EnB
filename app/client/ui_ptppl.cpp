// Earth & Beyond client (reconstruction): app\Client\ui_ptppl.cpp. Notes at the end of the file.
#include <stdio.h>

#include "rendobj.h"
#include "layer.h"
#include "refcount.h"
#include "texture.h"
#include "..\shared\g_assert.h"
#include "gadget.h"
#include "fontmanager.h"
#include "gd_uisld.h"
#include "local_interface_sort.h"
#include "assetmgr.h"
#include "ui_ptppl.h"



















#include "pt_data.h"



























// 0x5E09D0
UIPTPplClass::UIPTPplClass(UIViewClass *view, LayerClass *layer) :
	InterfaceMemberClass(view, layer->Peek_Scene()),
	Layer(*layer),
	ScrollBar(NULL),
	Unknown0C8(NULL),
	Unknown0CC(0),
	TerrainTexture(NULL),
	CircleTexture(NULL),
	SelectedPerson(-1),
	SelectedRow(-1),
	Unknown0E0(false)
{
	ListScreen = WW3DAssetManager::Get_Instance()->Create_Render_Obj("TLI08A"); G_ASSERT(ListScreen);
	DescScreen = WW3DAssetManager::Get_Instance()->Create_Render_Obj("TLI09A"); G_ASSERT(DescScreen);
	ScrollBar = new UISliderGadget(ListScreen, "pull_cargo02", "bar_cargo03", &Layer, 0, 0);
	Unknown64.Unknown_6870E0(ScrollBar, 1, View, 1, 1);
	TerrainTexture = WW3DAssetManager::Get_Instance()->Get_Texture("IF_TERR.TGA", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true);
	CircleTexture = WW3DAssetManager::Get_Instance()->Get_Texture("IF_CIR20.TGA", MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, true);
	PeopleList = new PeopleListClass;
}

// 0x5E0C60
UIPTPplClass::~UIPTPplClass()
{
	Deactivate();
	GadgetClass::Destroy(ScrollBar);
	ScrollBar = NULL;
	delete PeopleList;
	REF_PTR_RELEASE(TerrainTexture);
	REF_PTR_RELEASE(CircleTexture);
	ListScreen->Release_Ref();
	DescScreen->Release_Ref();
}

// 0x5E0DE0
void UIPTPplClass::One_Time()
{
	Initialize();
}

// 0x5E0E00
void UIPTPplClass::Activate()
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
				sprintf(name, "Name%02d_PT_PEOPLE", i);
				FontSys *person = TheFontManager->Get_Style(name, ListScreen);	// NAME 2 builder
				if (!person) break;
				UIPTPplRowStruct *row = new UIPTPplRowStruct;	// NAME 2 builder
				Rows.push_back(row);
				row->Name = person;
				sprintf(name, "Prof%02d_PT_PEOPLE", i);
				row->Prof = TheFontManager->Get_Style(name, ListScreen);
				sprintf(name, "Loc%02d_PT_PEOPLE", i);
				row->Loc = TheFontManager->Get_Style(name, ListScreen);
				sprintf(name, "Level%02d_PT_PEOPLE", i);
				row->Level = TheFontManager->Get_Style(name, ListScreen);
				i++;
			}
		}
		{
			char name[32];	// NAME 2 builder
			if (!Unknown0E0) {
				unsigned int j;	// NAME 2 builder
				for (j = 0; j < Rows.size(); j++) {
					sprintf(name, "B%02d", j);
					RenderObjClass *robj = ListScreen->Get_Sub_Object_By_Name(name);	// NAME 2 builder
					GadgetClass *button = new UIMeshBttnClass(robj, Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 0);	// NAME 2 builder
					robj->Release_Ref();
					Unknown64.Unknown_6870E0(button, j + 6, View, 1, 0);
				}
				for (j = 0; j < 4; j++) {
					sprintf(name, "S%02d", j);
					RenderObjClass *robj = ListScreen->Get_Sub_Object_By_Name(name);	// NAME 2 builder
					GadgetClass *button = new UIMeshBttnClass(robj, Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 0);	// NAME 2 builder
					robj->Release_Ref();
					Unknown64.Unknown_6870E0(button, j + 2, View, 1, 0);
				}
				Unknown0E0 = true;
			}
		}
		InterfaceMemberClass::Activate();
		Select_Person(-1);
	}
}

// 0x5E11E0
void UIPTPplClass::Deactivate()
{
	if (Active) {
		TheFontManager->Remove(ListScreen);
		TheFontManager->Remove(DescScreen);
		ListScreen->Remove();
		DescScreen->Remove();
		for (std::vector<UIPTPplRowStruct *>::iterator it = Rows.begin(); it != Rows.end(); it++) {
			delete *it;
		}
		Rows.clear();
		if (Unknown0C8) Unknown0C8->Release_Ref();
		InterfaceMemberClass::Deactivate();
	}
}

// 0x5E12F0
void UIPTPplClass::Update_Render()
{
}

// 0x5E1310
bool UIPTPplClass::Process_Input(int key)
{
	switch (key) {
		case 1:
			Unknown_5E15F0();
			return(true);
		case 2:
			return(true);
		case 3:
			return(true);
		case 4:
			return(true);
		case 5:
			return(true);
	}
	Select_Person(ScrollBar->Get_Value() + key - 6);
	return(true);
}

// 0x5E1390
void UIPTPplClass::Select_Person(int index)
{
	if (index < PeopleList->Count()) {
		if (SelectedPerson != index || index == -1) {
			SelectedPerson = index;
			Unknown_5E15F0();
		}
		FontGroup *font = TheFontManager->Find(DescScreen);  // NAME 2 builder
		FontSys *combat = TheFontManager->Get_Style("Combat_PT_PEOPLE", DescScreen);
		FontSys *trade = TheFontManager->Get_Style("Trade_PT_PEOPLE", DescScreen);
		FontSys *explore = TheFontManager->Get_Style("Explore_PT_PEOPLE", DescScreen);
		FontSys *profession = TheFontManager->Get_Style("Profession_PT_PEOPLE", DescScreen);
		FontSys *person = TheFontManager->Get_Style("Person_Name_PT_PEOPLE", DescScreen);
		if (SelectedPerson <= -1) {
			font->Unknown_6D0A70("WRAP_Profile00_PT_PEOPLE", "Select Person");
			combat->Change_Text(" ", 0);
			trade->Change_Text(" ", 0);
			explore->Change_Text(" ", 0);
			profession->Change_Text(" ", 0);
			person->Change_Text(" ", 0);
		} else {
			PersonRecordStruct *record = PeopleList->Get_Record(SelectedPerson);
			font->Unknown_6D0A70("WRAP_Profile00_PT_PEOPLE", record->Background);
			combat->Set_Text(0, "Combat: %d", record->Combat);
			trade->Set_Text(0, "Trade: %d", record->Trade);
			explore->Set_Text(0, "Explore: %d", record->Explore);
			profession->Change_Text(record->Profession, 0);
			person->Change_Text(record->Name, 0);
		}
	}
}

// 0x5E15F0
void UIPTPplClass::Unknown_5E15F0()
{
	if (ScrollBar->Unknown0B0) {
		ScrollBar->Set_Range(ScrollBar->Unknown0AC, 0, ScrollBar->Unknown0B4);
	}
	int count = PeopleList->Count() < 0 ? 0 : PeopleList->Count();

	if (count != ScrollBar->Unknown0AC) {
		ScrollBar->Set_Range(count, ScrollBar->Unknown0B0, ScrollBar->Unknown0B4);
	}
	int index = ScrollBar->Get_Value();	// NAME 3 agree qwen+sonnet
	int old = SelectedRow;
	int row = 0;
	SelectedRow = SelectedPerson - index;
	for (std::vector<UIPTPplRowStruct *>::iterator it = Rows.begin(); it != Rows.end(); it++) {
		if (old == row) {
			(*it)->Name->Set_Has_Focus(false);
			(*it)->Prof->Set_Has_Focus(false);
			(*it)->Loc->Set_Has_Focus(false);
			(*it)->Level->Set_Has_Focus(false);
		}
		if (SelectedRow == row) {
			(*it)->Name->Set_Has_Focus(true);
			(*it)->Prof->Set_Has_Focus(true);
			(*it)->Loc->Set_Has_Focus(true);
			(*it)->Level->Set_Has_Focus(true);
		}
		row++;
		PersonRecordStruct *record = PeopleList->Get_Record(index++);
		if (record) {
			(*it)->Name->Change_Text(record->Name, 0);
			(*it)->Prof->Change_Text(record->Profession, 0);
			(*it)->Loc->Change_Text(record->Location, 0);
			(*it)->Level->Set_Text(0, "%d", record->Level);
		} else {
			(*it)->Name->Change_Text(" ", 0);
			(*it)->Prof->Change_Text(" ", 0);
			(*it)->Loc->Change_Text(" ", 0);
			(*it)->Level->Change_Text(" ", 0);
		}

	}
}

/*
**	Reconstruction notes (app\Client\ui_ptppl.cpp, the petition terminal's people page: ui_pterm.cpp's 0x5DE030
**	makes it, 0xE4 bytes).
**
**	The client's __FILE__ (0xB84F3C) and the constructor's G_ASSERTs on lines 75 / 76 ('ListScreen' 'TLI08A',
**	'DescScreen' 'TLI09A') name the file and the two screens; the class name is class-from-file (D24). The object
**	runs from the constructor 0x5E09D0 through the adjustor thunks 0x5E1B70 / 0x5E1B80; ui_ptrade.cpp's object
**	opens with its PermStringInit static at 0x5E1B90. The page is ui_ptmis.cpp's pattern (tables 0xAF6388 /
**	0xAF637C / 0xAF6370; template copies 0x5E1860 ~vector, 0x5E18A0 insert) with four styles a row, the two
**	textures 'IF_TERR.TGA' / 'IF_CIR20.TGA' (REF_PTR_RELEASE in the destructor), +0xC8 released on close
**	(nothing in the file sets it) and a profile ('Combat: %d', 'Trade: %d', 'Explore: %d') under the list.
**
**	pt_data.cpp's people list (0x696CD0) comes from pt_data.h (included where its local declaration stood); the
**	scroll bar 0x675370 is gd_uisld.h's UISliderGadget (its local declaration's lines left blank). The class is
**	declared in ui_ptppl.h (PROVISIONAL name, D137).
*/
