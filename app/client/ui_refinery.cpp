// Earth & Beyond client (reconstruction): app\Client\ui_refinery.cpp. Notes at the end of the file.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui_refinery.h"
#include "client.h"
#include "sbaseview.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "gd_slider.h"
#include "local_interface_sort.h"
#include "rendobj.h"
#include "control_keys_manager.h"
#include "..\packets\pkmanufactureitemcatagorypacket.h"
#include "..\shared\g_assert.h"
#include "shared/auxdata/auxdata.h"
#include "..\shared\money.h"
#include "..\audio\soundlib.h"
#include "fontmanager.h"	// FontSys, FontManager (0xBE67C4) and fontdatabase.h's FontStringFilesClass (0xBE67BC)
#include "..\..\ww3d2\ww3d.h"	// WW3D::Get_Frame_Time (read inline)
#include "..\shared\auth_product.h"











#include "..\shared\ro_funcs.h"

#include "..\shared\unknown_4a1590.h"

// The control keys event slot +0x54 registers (0x10 bytes; as ui_jobs.cpp's)










enum
{
	UI_CLOSED = 0,										// (the destructor's G_ASSERT 'State == UI_CLOSED'; slot +0x5C sets it)  // NAME 3 agree qwen+sonnet: the assert's
	UI_OPEN = 2											// (slot +0x58 sets it)  // NAME 3 agree qwen+sonnet: neutral (D10)
};

// The window's buttons (0xB85C38: slot +0x54's ids 1..3), the names of its texts (0xB85C48) and its messages (0xB85C60)
static const char *Unknown_B85C38[] = { "not used", "exit", "go", "r_stack" };	// NAME 1: neutral (D10)
static const char *Unknown_B85C48[] = { "Credits_TSM03a", "Go_TSM03a", "Stack_TSM03a", "Cost_TSM03a", "Result_TSM03a", "" };	// NAME 1: neutral (D10)
static const char *Unknown_B85C60[] = { "Refining Resource", "Attempt Succeeded" };	// NAME 1: neutral (D10)

// @0x5EB810
RefineryInterface::RefineryInterface(StarbaseViewClass *view, LayerClass &layer) :  // NAME 5 thunk confirmed
	MeshInterfaceClass(new UIMeshClass("TSM03A", true), (UIViewClass *)view, layer),
	StarbaseView(view),
	Unknown0B0(NULL),
	Unknown0B4(0),
	ResultStrip(0),
	FirstRow(0),
	EntryCount(0),
	State(UI_CLOSED),
	TargetAuxData(0),
	Unknown0AF0(0),
	Unknown0AF4(0),
	SelectedRow(-1),
	Unknown0AFC(false),
	TutorialPlayed(false),
	RequestedItemID(-1),
	Unknown0B04(false),
	Unknown0B05(false)
{
	memset(Unknown0BC, 0, sizeof(Unknown0BC));
	memset(RowButtons, 0, sizeof(RowButtons));
	for (int i = 0; i < 10; i++) {
		Unknown0F4[i] = NULL;
	}
	memset(Unknown11C, 0, sizeof(Unknown11C));
	memset(Unknown8EC, 1, sizeof(Unknown8EC));
	Unknown_BE67BC->Load("FA_TSM03A.INI");
}



// @0x5EBA50
RefineryInterface::~RefineryInterface()
{
	G_ASSERT(State == UI_CLOSED);
	if (Unknown0B0) {
		Unknown0B0->Attach(RefCountPtr<RenderObjClass>(), 0, 0);
	}
	Unknown0B4 = NULL;
	ResultStrip = NULL;
	Unknown_BE67BC->Unload("FA_TSM03A.INI");
}

// @0x5EBC30
void RefineryInterface::One_Time()
{
	for (int id = 1; id < 4; id++) {
		RefCountPtr<RenderObjClass> robj = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name(Unknown_B85C38[id]));	// NAME 3 agree qwen+sonnet
		if (robj) {
			Unknown_496AE0(robj.Peek(), 0);
			Unknown0BC[id] = new UIMeshBttnClass(robj.Peek(), Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
			Unknown64.Unknown_6870E0(Unknown0BC[id], id, View, 1, 0);
			Unknown_5BB4F0(Unknown0BC[id]);
		}
	}
	char name[64];
	for (int row = 0; row < 10; row++) {	// NAME 3 agree qwen+sonnet
		_snprintf(name, sizeof(name), "desc%02d", row);
		RowButtons[row] = new UIMeshBttnClass(InterfaceMesh, name, Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3);
		Unknown64.Unknown_6870E0(RowButtons[row], row + 5, View, 1, 0);
		Unknown_5BB4F0(RowButtons[row]);
	}
	GadgetClass::Set_Tooltip(Unknown0BC[2], "UI_REFINE", "ICON_GO");
	GadgetClass::Set_Tooltip(Unknown0BC[3], "UI_REFINE", "ICON_STACK");
	KeyList.Add(KernelEventClass(0x1B), (void *)1);
	Unknown0B0 = new GadgetSlider(false, &Layer);
	Unknown0B0->Attach(Create_Peek(InterfaceMesh->Peek_Object()), 0, 1);
	Unknown64.Unknown_6870E0(Unknown0B0, 15, View, 1, 0);
	Unknown_5BB4F0(Unknown0B0);
	Unknown0B4 = Create_NEW(new RObjInventoryInterface(Client->As_Space_Client(), InterfaceMesh->Peek_Object(), 6, "TSM03A.E%02d", 12));
	Unknown0B4->One_Time();
	Unknown0B4->Change_View(View, 0);
	ResultStrip = Create_NEW(new RObjInventoryInterface(Client->As_Space_Client(), InterfaceMesh->Peek_Object(), 1, "TSM03A.RESULT", 13));
	ResultStrip->One_Time();
	ResultStrip->Change_View(View, 0);
	RefCountPtr<RenderObjClass> tutorial = Create_Get(InterfaceMesh->Peek_Object()->Get_Sub_Object_By_Name("tutorial"));
	if (tutorial) {
		tutorial->Set_Hidden(true);
	}
	Initialize();
}

// @0x5EC220
void RefineryInterface::Change_View(UIViewClass *view, bool arg)  // NAME 1 neutral
{
	InterfaceMemberClass::Change_View(view, arg);
	Unknown0B4->Change_View(view, arg);
	ResultStrip->Change_View(view, arg);
}

// (the player id through client.h's Get_Player_ID(), the accessor 0x74EDB0 reads; BD1, was an inline helper of this file)

// @0x5EC270
void RefineryInterface::Activate()
{

	SpaceClientClass *sclient = Client->As_Space_Client();
	Client->Send_Packet(&ManufactureSetModePacketClass(sclient->Get_Player_ID(), 4));
	if (State == UI_CLOSED) {
		InterfaceSortScopeClass scope(this);
		State = UI_OPEN;
		Unknown0AFC = sclient->PDAWindow->Open_Window(false);
		Reset_Selection();
		TheFontManager->Add(InterfaceMesh->Peek_Mesh_Object());
		char buffer[256];
		for (int i = 0; i < 10; i++) {
			_snprintf(buffer, sizeof(buffer), "desc%02d_TSM03a", i);
			Unknown0F4[i] = Create_Peek(TheFontManager->Get_Style(buffer, InterfaceMesh->Peek_Mesh_Object()));
			Unknown0F4[i]->Set_Sort_Level(RowButtons[i]->Peek_Render_Obj()->Get_Sort_Level() - 1);
			Unknown0F4[i]->Change_Text("", 0);
		}
		StarbaseView->Show_Backdrop();
		Unknown0B4->Activate();
		ResultStrip->Activate();
		MeshInterfaceClass::Activate();
		Unknown_5EDCC0();
		ClientObjectClass *target = Client->As_Space_Client()->Get_Manufacturing_Object();	// NAME 2 builder
		if (target) {
			TargetAuxData = target->AuxData;
		}
		Request_Refresh();
		Update_Buttons();
		Update_Slots();
		sclient->Send_UI_Trigger(0x1D);
	}
}

// @0x5EC570
void RefineryInterface::Deactivate()
{
	State = UI_CLOSED;
	StarbaseView->Hide_Backdrop();
	SpaceClientClass *sclient = Client->As_Space_Client();
	Client->Send_Packet(&ManufactureActionPacketClass(sclient->Get_Player_ID(), 0));
	Client->Send_Packet(&ManufactureSetModePacketClass(sclient->Get_Player_ID(), 0));
	Unknown0B4->Deactivate();
	ResultStrip->Deactivate();
	if (Unknown0AFC) {
		sclient->PDAWindow->Unknown_695A00(0, 1);
	}
	TargetAuxData = 0;
	TheFontManager->Remove(InterfaceMesh->Peek_Mesh_Object());
	MeshInterfaceClass::Deactivate();
	sclient->Send_UI_Trigger(0x1E);
}

#include "shared/auxdata/formula_entry.h"	// FormulaEntryClass, UIManuListClass, UIManuComponentsClass, UIManuTechLevelFilterClass (after auxdata.h; it includes aux_manu.h)
























// (ui_manu.cpp's aux data classes, as this file reads them: each per-class global is its aux data type's)

// (the set-field find: auxdata.h's Find_Valid; BD1, was this file's copy Unknown_Find_Valid)



// @0x5EC6D0
void RefineryInterface::Update_Render()
{

	Unknown_5EDFD0();
	if (Unknown0AF4 != 0.0f) {
		Unknown0AF4 -= (float)(__int64)(WW3D::Get_Frame_Time()) / 1000.0f;
		if (Unknown0AF4 >= 0.0f) {
			goto slider;
		}
		Unknown0AF4 = 0;
		Set_Text(4, true, Unknown_B85C48[5]);
	} else if (Unknown0AF0 != 0) {
		if (Unknown0AF0 == 1) {

			const UIManuComponentsClass *components = Find_Changed<UIManuComponentsClass>(TargetAuxData, "ManufactureComponents");	// NAME 2 builder
			if (components) {
				Unknown0AF0 = 0;
				Update_Buttons();
				if (!TutorialPlayed) {
					InterfaceMesh->Unknown_5B8DF0(0, "tsm03a.tsm03a-1", false, 0, 0, 0, -1);
					TutorialPlayed = true;
				}
			}
		}
		if (Unknown0AF0 == 3) {

			const DeltaTemplate<ManufacturingValidityEnum> *validity = Find_Valid<DeltaTemplate<ManufacturingValidityEnum> >(TargetAuxData, "Validity");	// NAME 2 builder
			int value = validity->Get_Value();	// NAME 2 builder
			if (Is_Validity_Attempt((ManufacturingValidityEnum)value)) {
				Unknown0AF0 = 0;
				Set_Text(4, true, Unknown_B85C60[1]);
				SoundLibrary::Play_2D_Sound("success_1.wav", 2);
				Send_Item_ID(RequestedItemID);
				goto refresh;
			}
		}
		goto slider;
	} else if (!((DeltaItem *)TargetAuxData)->Is_Changed()) {
		goto slider;
	}
refresh:
	Update_Buttons();
slider:
	Update_List_Slider();
	MeshInterfaceClass::Update_Render();
}

// @0x5EC990: an unhandled key goes to the base's inline Process_Input (InterfaceMemberClass's 0x5156D0: false); the client spends that inline call, without it the inlined Select_Row's 0x5ED470 inlines the Cast the client calls (0x5B7260)
bool RefineryInterface::Process_Input(int key)
{

	if (Unknown0AF4 != 0.0f) {
		return(true);
	}
	Unknown0B05 = false;
	switch (key) {
		case 1:
			SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
			StarbaseView->Request_Close();
			return(true);
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
			SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
			Select_Row(key - 5);
			return(true);
		case 2:
			SoundLibrary::Play_2D_Sound("manufacture_1.wav", 2);
			Unknown0B05 = true;
			Unknown_5ED5F0();
			return(true);
		case 3:
			SoundLibrary::Play_2D_Sound("manufacture_1.wav", 2);
			Unknown0B05 = true;
			Refine_Stack();
			return(true);
	}
	return(MeshInterfaceClass::Process_Input(key));
}




























































// @0x5ECBB0
void RefineryInterface::Set_Text(int index, bool show, const char *text)
{
	int i = index;	// NAME 2 builder: style index, as in 0x5B1AF0 and 0x544C50
	const char *name = Unknown_B85C48[i];	// NAME 2 builder: style name loaded before the mesh at 0x5EDD5A and 0x5EDE75
	RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(name, InterfaceMesh->Peek_Mesh_Object()));	// NAME 2 builder: font returned by Get_Style
	FAIL_IF(!font) return;
	font->Change_Text(text, 0);
	font->Set_Hidden(!show);
}

// @0x5ECCE0
void RefineryInterface::Select_Row(int row)
{
	if (EntryCount != 0 && row < EntryCount) {
		SelectedRow = FirstRow + row;
		Unknown_5ED470();
		Update_Slots();
		Update_Buttons();
	}
}

// @0x5ECDD0
void RefineryInterface::Unknown_5ECDD0(int row)  // NAME 1 neutral
{
	if (SelectedRow == FirstRow + row) {
		Unknown0F4[row]->Set_Has_Focus(true);
	} else {
		Unknown0F4[row]->Set_Has_Focus(false);
	}
}

// @0x5ECE20
void RefineryInterface::Update_Slots()	// NAME 5 thunk confirmed; was Unknown_5ECE20
{
	if (TargetAuxData) {
		for (int i = 0; i < 10; i++) {
			char text[64];
			int index = FirstRow + i;
			if (index < EntryCount && Unknown11C[index]) {
				Safe_Strncpy(text, sizeof(text), Unknown11C[index]);
			} else {
				text[0] = '\0';
			}
			Unknown0F4[i]->Change_Text(text, 0);
			Unknown0F4[i]->IsMouseEnabled = true;
			Unknown_5ECDD0(i);
		}
	}
}

// 0x5ECEF0: exact with the flags as && expressions and the busy test clearing both (the client threads the busy path to the disabled go; 0x5465C0 / 0x5B7130 out of line as the client)
void RefineryInterface::Update_Buttons()
{
	RefCountPtr<FontSys> go;
	go = Create_Peek(TheFontManager->Get_Style(Unknown_B85C48[1], InterfaceMesh->Peek_Mesh_Object()));
	RefCountPtr<FontSys> stack = Create_Peek(TheFontManager->Get_Style(Unknown_B85C48[2], InterfaceMesh->Peek_Mesh_Object()));
	const DeltaTemplate<ManufacturingValidityEnum> *validity = Find_Valid<DeltaTemplate<ManufacturingValidityEnum> >(TargetAuxData, "Validity");	// NAME 2 builder

	const UIManuTechLevelFilterClass *iterations = Find_Valid<UIManuTechLevelFilterClass>(TargetAuxData, "AdditionalIterations");	// NAME 2 builder

	bool can_go;
	bool can_stack;
	can_go = validity && validity->Get_Value() == 13;
	can_stack = can_go && iterations && (unsigned int)iterations->Get_Value() > 0;





	if (Unknown0AF0 != 0) {
		can_stack = false; can_go = false;
	}
	if (can_go) {
		Unknown0BC[2]->Enable(true);
		go->Set_Alpha(1.0f);
	} else {
		Unknown0BC[2]->Enable(false);
		Unknown0BC[2]->Enable(false);
		go->Set_Alpha(0.33f);
	}
	if (can_stack) {
		Unknown0BC[3]->Enable(true);
		stack->Set_Alpha(1.0f);
		char text[52];
		sprintf(text, "Refine %d", iterations->Get_Value() + 1);
		stack->Change_Text(text, 0);
	} else {
		Unknown0BC[3]->Enable(false);
		stack->Set_Alpha(0.33f);
		stack->Change_Text("Refine Stack", 0);
	}
	Unknown0BC[1]->Enable(true);
}

// @0x5ED230
void RefineryInterface::Reset_Selection()
{
	SelectedRow = -1;
	Setup_List_Slider(0);	// through 0x5ED2A0: its 0x5ED310 one level deeper, out of line in Activate 0x5EC270 as the client's (D10: it replaced two dead finds there)

}

// @0x5ED2A0
void RefineryInterface::Setup_List_Slider(int top)	// NAME 5 thunk confirmed; was Set_Slider_Top
{
	Unknown0B0->Set_Range((float)top, 10.0f, true);
	Update_List_Slider();
}

// @0x5ED310
void RefineryInterface::Update_List_Slider()	// NAME 5 thunk confirmed; was Unknown_5ED310
{
	int top = (int)Unknown0B0->Get_Value();	// NAME 3 agree qwen+sonnet
	if (FirstRow != top) {
		FirstRow = top;
		Update_Slots();
	}
}

// @0x5ED350
void RefineryInterface::Scroll_To_Pick()
{
	GadgetSlider *slider = Unknown0B0;
	int top = (int)slider->Get_Value();	// NAME 3 agree qwen+sonnet
	int bottom = top + 9;
	int pick = SelectedRow;
	if (pick < top) {
		slider->Set_Value((float)pick, 0);
		Update_List_Slider();
	} else if (pick > bottom) {
		slider->Set_Value((float)(pick - bottom + top), 0);
		Update_List_Slider();
	}
}

// @0x5ED440
void RefineryInterface::Request_Refresh()
{
	Unknown0B04 = false;
	Unknown0AF0 = 2;
}

// @0x5ED470
void RefineryInterface::Unknown_5ED470()
{
	int pick = SelectedRow;
	if (pick >= 0) {

		const UIManuListClass *list = Find_Valid<UIManuListClass>(TargetAuxData, "KnownFormula");	// NAME 2 builder: the target's KnownFormula list, when set
		if (list) {
			Send_Item_ID(((FormulaEntryClass *)list->Items[pick])->Unknown1A8);
		}
	}
}

// @0x5ED530
void RefineryInterface::Send_Item_ID(int item_id)
{
	if (item_id != -1) {
		Client->Send_Packet(&RefinerySetItemIDPacketClass(Client->As_Space_Client()->Get_Player_ID(), item_id));
		Unknown0AF0 = 1;
		RequestedItemID = item_id;
	}
}

// @0x5ED5F0
void RefineryInterface::Unknown_5ED5F0()
{
	int pick = SelectedRow;
	if (pick >= 0) {
		Client->Send_Packet(&ManufactureActionPacketClass(Client->As_Space_Client()->Get_Player_ID(), 2));
		Unknown0AF0 = 3;
		Unknown0BC[2]->Enable(false);
		Unknown0BC[3]->Enable(false);
		RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(Unknown_B85C48[1], InterfaceMesh->Peek_Mesh_Object()));
		font->Set_Alpha(0.33f);
		font = Create_Peek(TheFontManager->Get_Style(Unknown_B85C48[2], InterfaceMesh->Peek_Mesh_Object()));
		font->Set_Alpha(0.33f);
		font->Change_Text("Refine Stack", 0);
	}
}

// @0x5ED800
void RefineryInterface::Refine_Stack()
{
	int pick = SelectedRow;
	if (pick >= 0) {
		Client->Send_Packet(&ManufactureActionPacketClass(Client->As_Space_Client()->Get_Player_ID(), 3));
		Unknown0AF0 = 3;
		Unknown0BC[2]->Enable(false);
		Unknown0BC[3]->Enable(false);
		RefCountPtr<FontSys> font = Create_Peek(TheFontManager->Get_Style(Unknown_B85C48[1], InterfaceMesh->Peek_Mesh_Object()));
		font->Set_Alpha(0.33f);
		font = Create_Peek(TheFontManager->Get_Style(Unknown_B85C48[2], InterfaceMesh->Peek_Mesh_Object()));
		font->Set_Alpha(0.33f);
		font->Change_Text("Refine Stack", 0);
	}
}

// @0x5EDA10
void RefineryInterface::Unknown_5EDA10(const UIManuListClass *list)
{
	int i = 0;
	int pick = -1;
	if (list) {
		EntryCount = list->Items.size();
		for (i = 0; i < EntryCount; i++) {
			FormulaEntryClass *entry = (FormulaEntryClass *)list->Items[i];	// NAME 2 builder
			const char *name = entry->Unknown120;
			if (strcmp(name, "") == 0) {
				EntryCount = i;
				break;
			}
			Unknown11C[i] = name;
			Unknown8EC[i] = false;
			if (RequestedItemID != -1 && RequestedItemID == entry->Unknown1A8) {
				pick = i;
			}
		}
	} else {
		EntryCount = i;
	}
	for (i = EntryCount; i < 500; i++) {
		Unknown11C[i] = NULL;
		Unknown8EC[i] = true;
	}
	SelectedRow = pick;
	Setup_List_Slider(EntryCount);
	Scroll_To_Pick();
	Unknown0B04 = (list != NULL);
}


void RefineryInterface::Unknown_5EDCC0()
{
	MoneyType credits;	// NAME 2 builder
	AuxDataClass *aux = (AuxDataClass *)Client->As_Space_Client()->AuxData; const DeltaMoney *money = Find_Valid<DeltaMoney>(aux, "Money");	// NAME 2 builder [aux, money]
	if (money) {
		credits = money->Get_Value();
	}
	Set_Text(0, true, credits.Amount_As_Text(false).c_str());
	MoneyType cost;	// NAME 2 builder
	const DeltaMoney *negotiated = Find_Valid<DeltaMoney>(TargetAuxData, "NegotiatedCost");	// NAME 2 builder
	if (negotiated) {
		cost = negotiated->Get_Value();
	}
	Set_Text(3, true, cost.Amount_As_Text(false).c_str());
}

static std::string Unknown_5EE7F0(int validity);
static std::string Get_Selected_Item_Name(AuxDataClass *auxdata, ClientClass *client);	// NAME 2 builder; was Unknown_5EE460: order-fit (D319); see the definition


void RefineryInterface::Unknown_5EDFD0()
{
	const DeltaTemplate<ManufacturingValidityEnum> *validity = Find_Changed<DeltaTemplate<ManufacturingValidityEnum> >(TargetAuxData, "Validity");	// NAME 2 builder
	if (validity) {
		int value = validity->Get_Value(); std::string reason = Unknown_5EE7F0(value);	// NAME 2 builder [value, reason]
		if (reason.length()) {
			if (Unknown0B05) {
				SelectedRow = -1;
			} else {
				ClientClass *client = Client; std::string item = Get_Selected_Item_Name(TargetAuxData, client);	// NAME 2 builder [client, item]
				std::string message = "Unable to create " + item + std::string(". ") + reason + ".";
				Client->As_Space_Client()->Show_Message(CHAT_TYPE_ERROR_CONTEXT, (char *)message.c_str(), 0);
			}
		}
	}

	MoneyType credits;	// NAME 2 builder
	AuxDataClass *aux = (AuxDataClass *)Client->As_Space_Client()->AuxData; const DeltaMoney *money = Find_Changed<DeltaMoney>(aux, "Money");	// NAME 2 builder [aux, money 2]
	if (money) {
		credits = money->Get_Value();
		Set_Text(0, true, credits.Amount_As_Text(false).c_str());
	}
	MoneyType cost;	// NAME 2 builder
	const DeltaMoney *negotiated = Find_Changed<DeltaMoney>(TargetAuxData, "NegotiatedCost");	// NAME 2 builder
	if (negotiated) {
		cost = negotiated->Get_Value();
		Set_Text(3, true, cost.Amount_As_Text(false).c_str());
	}
	const UIManuListClass *list = Find_Changed<UIManuListClass>(TargetAuxData, "KnownFormula");	// NAME 2 builder
	if (list) {
		Unknown_5EDA10(list);
		Update_Slots();
		if (Unknown0AF0 == 0) {
			Update_Buttons();
		}
	}
}

#include "..\common\item_template.h"










// 0x5EE460
static std::string Get_Selected_Item_Name(AuxDataClass *auxdata, ClientClass *client)	// NAME 2 builder [auxdata 2, client 2]; was Unknown_5EE460: order-fit (D319); the name of the item selected for refining, as ui_manu's copy
{
	static std::string unknown_item("Unknown Item");	// NAME 2 builder: order-fit (D319); as in ui_manu
	FAIL_IF(!auxdata) return(unknown_item);
	FAIL_IF(!client) return(unknown_item);

	const UIManuComponentsClass *target_item_auxdata_set = Find_Valid<UIManuComponentsClass>(auxdata, "ManufactureTarget");	// NAME 2 builder: the target's ManufactureTarget component set, when set
	FAIL_IF(!target_item_auxdata_set) return(unknown_item);



	int item_template_id = ((DeltaItemContainer *)target_item_auxdata_set->Items[0])->ItemTemplateID.Get_Value();  // NAME 2 builder
	FAIL_IF(item_template_id == -1) return(unknown_item);

	CItemTemplateClass *item_template = Find_Item_Template(item_template_id, client);	// NAME 2 builder: holds Find_Item_Template(item_template_id, client)
	FAIL_IF(!item_template) return(unknown_item);
	return(item_template->Get_Name());
}

// 0x5EE7F0
static std::string Unknown_5EE7F0(int validity)	// NAME 1: neutral (D10)  // NAME 1 [validity]: the 'Validity' value
{
	switch (validity) {
		case 4:
			return("Insufficient credits to refine item.");
		case 6:
			return("More empty cargo space required to refine item.");
		case 12:
			return("You cannot refine an unique resource you already possess.");
		case 5:
			return("Missing required component(s)");
		case 8:
			return("Item too difficult to refine.");
		case 7:
			return("Not qualified to refine item.");
		case 0:
		case 13:
		case 14:
		case 15:
		case 16:
		case 17:
			return("");
		default:
			return("Unexpected error.");
	}
	return("");	// (the final return after the switch, unreachable: it gives the client's inline cuts; BD1)
}

#include "shared/auxdata/permstr.h"	// (its PermStringInitClass static: 0xBE5D89, initialised by 0x5EB7C0)

/*
** Notes (RF1, 2026-11-09). The client's refinery window: ui_manu.cpp's manufacturing window cut down to one list (the
** known formulas of the target item's aux data), the go and stack buttons and two ui_inv.cpp sub-windows. Function order
** follows the client's: the constructor 0x5EB810, deleting destructor 0x5EBA20, destructor 0x5EBA50, slots +0x54
** 0x5EBC30, +0x7C 0x5EC220, +0x58 0x5EC270, +0x5C 0x5EC570, +0x60 0x5EC6D0, +0x68 0x5EC990, then the helpers to 0x5EDFD0,
** its static helpers 0x5EE460 / 0x5EE7F0 and the find 0x5EEBA0. The PermStringInit static 0x5EB7C0 (its atexit
** 0x5EB7F0) comes from permstr.h. 0x5EB7B0 (a this-adjusting thunk to 0x5EAB90) belongs to the file before.
** 0x5EDFD0 is exact: existing changed-field lookups preserve the >1 tests and caller name storage;
** a Money root local and assignment of the value/client locals at their argument sites recover retail
** argument scheduling and the final list helper boundary. All later assertion lines are preserved.
** 0x5EDCC0 is exact: the existing set-field lookup recovers the cost Cast boundary, and assigning
** the real font index at both argument sites recovers the retail argument-load order.
*/
