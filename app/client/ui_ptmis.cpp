// Earth & Beyond client (reconstruction): app\Client\ui_ptmis.cpp. Notes at the end of the file.
#include <stdio.h>

#include "rendobj.h"
#include "layer.h"
#include "refcount.h"
#include "..\shared\g_assert.h"
#include "gadget.h"
#include "fontmanager.h"
#include "gd_uisld.h"
#include "local_interface_sort.h"
#include "assetmgr.h"
#include "ui_ptmis.h"



















#include "pt_data.h"




























// 0x5DE8A0
UIPTMisClass::UIPTMisClass(UIViewClass *view, LayerClass *layer) :
	InterfaceMemberClass(view, layer->Peek_Scene()),
	Layer(*layer),
	ScrollBar(NULL),
	SelectedMission(-1),
	SelectedRow(-1),
	ButtonsMade(false)
{
	ListScreen = WW3DAssetManager::Get_Instance()->Create_Render_Obj("TLI03A"); G_ASSERT(ListScreen);
	DescScreen = WW3DAssetManager::Get_Instance()->Create_Render_Obj("TLI06A"); G_ASSERT(DescScreen);
	ScrollBar = new UISliderGadget(ListScreen, "pull_cargo02", "bar_cargo03", &Layer, 0, 0);
	Unknown64.Unknown_6870E0(ScrollBar, 1, View, 1, 1);
	Unknown0B4 = new Unknown696320Class;
}

// 0x5DEAE0
UIPTMisClass::~UIPTMisClass()
{
	Deactivate();
	GadgetClass::Destroy(ScrollBar);
	ScrollBar = NULL;
	delete Unknown0B4;
	ListScreen->Release_Ref();
	DescScreen->Release_Ref();
}

// 0x5DECF0
void UIPTMisClass::One_Time()
{
	Initialize();
}

// 0x5DED10
void UIPTMisClass::Activate()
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
				sprintf(name, "Mission%02d_PT_MIS", i);
				FontSys *mission = TheFontManager->Get_Style(name, ListScreen);	// NAME 2 builder
				if (!mission) break;
				UIPTMisRowStruct *row = new UIPTMisRowStruct;	// NAME 2 builder
				Rows.push_back(row);
				row->Mission = mission;
				sprintf(name, "Request%02d_PT_MIS", i);
				row->Request = TheFontManager->Get_Style(name, ListScreen);
				sprintf(name, "Payoutval%02d_PT_MIS", i);
				row->Payout = TheFontManager->Get_Style(name, ListScreen);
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
		Select_Mission(-1);
	}
}

// 0x5DF120
void UIPTMisClass::Deactivate()
{
	if (Active) {
		TheFontManager->Remove(ListScreen);
		TheFontManager->Remove(DescScreen);
		ListScreen->Remove();
		DescScreen->Remove();
		for (std::vector<UIPTMisRowStruct *>::iterator it = Rows.begin(); it != Rows.end(); it++) {
			delete *it;
		}
		Rows.clear();
		InterfaceMemberClass::Deactivate();
	}
}

// 0x5DF200
void UIPTMisClass::Update_Render()
{
}

// 0x5DF220
bool UIPTMisClass::Process_Input(int key)
{
	switch (key) {
		case 1:
			Unknown_5DF410();
			return(true);
		case 2:
			return(true);
		case 3:
			return(true);
		case 4:
			return(true);
	}
	Select_Mission(ScrollBar->Get_Value() + key - 5);
	return(true);
}

// 0x5DF340
void UIPTMisClass::Select_Mission(int index)
{
	if (index < Unknown0B4->Count()) {
		if (SelectedMission != index || index == -1) {
			SelectedMission = index;
			Unknown_5DF410();
		}
		FontGroup *font = TheFontManager->Find(DescScreen);  // NAME 2 builder
		if (SelectedMission <= -1) {
			font->Unknown_6D0A70("WRAP_Mission_desc_PT_MIS", "Select Mission");
		} else {
			font->Unknown_6D0A70("WRAP_Mission_desc_PT_MIS", Unknown0B4->Get_Record(SelectedMission)->Desc);
		}
	}
}

// 0x5DF410
void UIPTMisClass::Unknown_5DF410()
{
	if (ScrollBar->Unknown0B0) {
		ScrollBar->Set_Range(ScrollBar->Unknown0AC, 0, ScrollBar->Unknown0B4);
	}
	int count = Unknown0B4->Count() < 0 ? 0 : Unknown0B4->Count();

	if (count != ScrollBar->Unknown0AC) {
		ScrollBar->Set_Range(count, ScrollBar->Unknown0B0, ScrollBar->Unknown0B4);
	}
	int index = ScrollBar->Get_Value();	// NAME 3 agree qwen+sonnet
	int old = SelectedRow;
	int row = 0;
	SelectedRow = SelectedMission - index;
	for (std::vector<UIPTMisRowStruct *>::iterator it = Rows.begin(); it != Rows.end(); it++) {
		if (old == row) {
			(*it)->Mission->Set_Has_Focus(false);
			(*it)->Request->Set_Has_Focus(false);
			(*it)->Payout->Set_Has_Focus(false);
		}
		if (SelectedRow == row) {
			(*it)->Mission->Set_Has_Focus(true);
			(*it)->Request->Set_Has_Focus(true);
			(*it)->Payout->Set_Has_Focus(true);
		}
		row++;
		Unknown696320RecordStruct *record = Unknown0B4->Get_Record(index++);
		if (record) {
			(*it)->Mission->Change_Text(record->Type, 0);
			(*it)->Request->Change_Text(record->Sponsor, 0);
			(*it)->Payout->Change_Text(record->Payout, 0);
		} else {
			(*it)->Mission->Change_Text(" ", 0);
			(*it)->Request->Change_Text(" ", 0);
			(*it)->Payout->Change_Text(" ", 0);
		}

	}
}

/*
**	Reconstruction notes (app\Client\ui_ptmis.cpp, the petition terminal's missions page: ui_pterm.cpp's 0x5DE030
**	makes it, 0xD4 bytes).
**
**	The client's __FILE__ (0xB84D98) and the constructor's G_ASSERTs on lines 71 / 72 ('ListScreen' 'TLI03A',
**	'DescScreen' 'TLI06A') name the file and the two screens; the class name is class-from-file (D24), as
**	ui_ptrade.cpp's PlayerTradeInterface. The object runs from the constructor 0x5DE8A0 (after ui_pterm.cpp's last function
**	0x5DE880) through the adjustor thunks 0x5DF950 / 0x5DF960; ui_ptnew.cpp's constructor follows at 0x5DF970.
**	Its own slots (tables 0xAF6100 / 0xAF60F4 / 0xAF60E8 over InterfaceMemberClass): the destructor, +0x54 (0x5DECF0,
**	the base's body emitted as the class's own), +0x58 open, +0x5C close, +0x60 empty, +0x68 the buttons.
**	std::vector<UIPTMisRowStruct *> gives the template copies 0x5DF620 (~vector, the constructor's unwind),
**	0x5DF660 (_Destroy) and 0x5DF680 (insert, push_back's). The guarded <string> initialiser 0x5DF920 ends
**	the object's code before the thunks (ui_ptnew.cpp's 0x5E0980, ui_ptppl.cpp's 0x5E1B40 likewise).
**
**	Forms: the rows are found by a while (true) loop (a for (;;) is rotated); the rows and the buttons are made
**	by two inline helpers, each with its own name buffer (one function's buffer leaves the row pointer and the
**	buttons' new temporaries in two stack slots, the frame 4 bytes larger); slot +0x68 has a return per case
**	(a shared break gives a compare chain, not the client's jump table); the description's test is
**	'<= -1'; the count clamp reads Count() twice.
**
**	pt_data.cpp's missions list (0x696320) comes from pt_data.h (included where its local declaration stood,
**	so no assert moves); the scroll bar 0x675370 is gd_uisld.h's UISliderGadget (included where gd_uimesh.h
**	stood, its local declaration's lines left blank). The class is declared in ui_ptmis.h (PROVISIONAL name, D137).
*/
