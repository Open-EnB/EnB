#include "..\shared\g_assert.h"
#include "ui_item_examination.h"
#include "ui_item_examination_attributes.h"
#include "ui_item_examination_options.h"
#include "gd_dynamicwindow.h"
#include "gadget.h"
#include "fontdatabase.h"
#include "control_keys_manager.h"
#include "..\shared\auxdata\permstr.h"
extern FontStringFilesClass *Unknown_BE67BC;	// NAME 1: neutral (D10), as sclient.h declares it
#include "inv_data.h"	// InvDataClass::Unknown_688830 (0x688830) and inv_data_peek.h's Get_Item (0x68AAA0)
static Vector2 CloseButtonSize(16.0f, 16.0f);	// 0xBE5A50 (0x531630)  // NAME 3 agree qwen+sonnet: what it sizes


























































ItemExaminationInterface::ItemExaminationInterface(LineDisplayClientClass *client, const RefCountPtr<InvDataClass> &item) :
	SlotInfoInterfaceClass(client, "ITEM_EXAMINATION_MAIN"),
	Item(item),
	State(UI_CLOSED)
{
	UnknownA8 = false;
	UnknownA9 = false;
	Unknown_BE67BC->Load("FA_IEI00.INI");
	RefCountPtr<VerticalDynamicWindow> left = Create_NEW(new VerticalDynamicWindow(6));	// NAME 1 [left, right]: neutral
	RefCountPtr<VerticalDynamicWindow> right = Create_NEW(new VerticalDynamicWindow(6));
	GadgetClass *main_gadget = Get_Main_Gadget();
	FAIL_IF(!main_gadget) return;

	Title = Create_NEW(new ItemExaminationTitleClass());
	Add_Element(Title, 0);

	CloseButton = DynamicWindowIconClass::Create("if_x.tga", CloseButtonSize, 0x60);


	G_ASSERT(CloseButton);
	if (CloseButton) {
		DynamicWindowGadgetClass *gadget = new DynamicWindowGadgetClass(CloseButton, 0x55, 3, false);
		gadget->Set_Unknown14("Close this window");
		gadget->Unknown2C_06 = false;
		Add_Gadget(gadget, 1, -2);
		gadget->Set_Sort_Order(-1000);
		gadget->Unknown5C_03 = true;
	}
	Add_Element(CloseButton, 0);

	Attributes = Create_NEW(new UIItemExaminationAttributesClass(this));
	left->Insert_Element(Attributes, 0);
	Description = Create_NEW(new UIItemExaminationDescriptionClass());
	left->Insert_Element(Description, 1);
	Specials = Create_NEW(new UIItemExaminationSpecialsClass(this));
	right->Insert_Element(Specials, 0);
	Options = Create_NEW(new UIItemExaminationOptionsClass(this));
	right->Insert_Element(Options, 1);
	Add_Element(left, 1);
	Add_Element(right, 1);
	GadgetClass *mover = Unknown_51A9C0(this);	// NAME 1 [mover]: neutral
	Add_Gadget(mover, 2, -2);
	mover->Unknown_65FFC0(-1, main_gadget);
}

ItemExaminationInterface::~ItemExaminationInterface()
{
	ItemExaminationInterface::Deactivate();
	Remove_All(true);
	Unknown_58ADA0();
	Unknown_BE67BC->Unload("FA_IEI00.INI");
}

SlotDataClass *ItemExaminationInterface::Peek_Slot_Data()
{
	return(Item.Peek());
}

void ItemExaminationInterface::Unknown_54()
{
	Keys.Add(KernelEventClass(0x1B, 0), (void *)1);
	InterfaceClass::Unknown_54();
}

void ItemExaminationInterface::Activate()
{
	if (State == UI_CLOSED) {
		State = 2;
		SlotInfoInterfaceClass::Activate();
	}
}



















void ItemExaminationInterface::Deactivate()
{
	switch (State) {
		case 0:
		case 3:
			break;
		case 1:
		case 2:
			State = UI_CLOSED;
			SlotInfoInterfaceClass::Deactivate();
			Title->Clear();
			Attributes->Clear();
			Specials->Clear();
			Options->Clear();
			Description->Clear();
			break;
		default:
			G_ASSERT(0);
	}
}

void ItemExaminationInterface::Unknown_60()
{
	SlotInfoInterfaceClass::Unknown_60();
}

bool ItemExaminationInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
			Deactivate();
			return(true);
	}
	return(SlotInfoInterfaceClass::Process_Input(key));
}

void ItemExaminationInterface::Unknown_7C(UIViewClass *view, bool arg)
{
	InterfaceClass::Unknown_7C(view, arg);
}
class SpaceClientClass;	// The callees of Unknown_94 from files the tree does not have yet (interim here, D137)
class LineDisplayClientClass  // NAME 1: neutral (D10), as ui_cinfo.cpp declares it
{
public:
	virtual void Unknown_00(); virtual void Unknown_04(); virtual void Unknown_08(); virtual void Unknown_0C();
	virtual void Unknown_10(); virtual void Unknown_14();
	virtual SpaceClientClass *As_Space_Client();							// +0x18 (as ui_manu.cpp's)  // NAME 2 builder: the FAIL_IF's in ui_manu.cpp
};

#include "item\client_item_property_builder.h"	// ClientItemPropertyBuilderClass (0x521B80 / 0x521BB0 / 0x521BD0)
#include "ui_item_examination_property_router.h"	// UIItemExaminationPropertyRouterClass (0x537830 / 0x5378C0)







bool ItemExaminationInterface::Unknown_94()
{
	FAIL_IF(State != UI_CLOSED) return(false);
	InvDataPeekClass *holder = Item->Unknown_688830();	// NAME 1 [holder, slot, entry]: neutral
	int slot = UnknownAC;
	InvDataPeekItemStruct *entry = holder->Get_Item(slot, false);
	if (entry == NULL || *(int *)entry == -1 || *(int *)entry == -2) {
		return(false);
	}







	LineDisplayClientClass *client = Client;
	FAIL_IF(!client) return(false);
	SpaceClientClass *space_client = client->As_Space_Client();
	FAIL_IF(!space_client) return(false);
	ClientItemPropertyBuilderClass info(space_client, (InvDataPeekItem *)entry, Item, slot);	// NAME 1 [info]: neutral
	UIItemExaminationPropertyRouterClass visitor(*Title, *Attributes, *Specials, *Options, *Description);	// NAME 1 [visitor]: neutral
	info.Build(visitor);
	Attributes->Rebuild();
	Specials->Rebuild();
	Options->Rebuild();
	return(true);
}

/*
**	Reconstruction notes (from the retail client.exe, SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ui_item_examination.cpp (its __FILE__ 0xB786DC: FAIL_IF '!main_gadget'
**	line 82, G_ASSERT 'CloseButton' line 90, G_ASSERT '0' line 178, FAIL_IFs 'State != UI_CLOSED' / '!client' /
**	'!space_client' lines 221 / 236 / 238).
**
**	IE2 (run 2026-11-05-night): the object 0x5315E0-0x532B9F, all exact: the close button's size 0x531630, the
**	constructor 0x531660, the destructor 0x5321C0 (deleting 0x532190; the slot +0x5C inlined), the slots 0x532460-0x532640,
**	the Create_NEW copies 0x532930-0x532AB0 and the adjustor thunks 0x532B70 / 0x532B80 / 0x532B90. The bases
**	(ui_slot_info.cpp's, ui_dynamicwindow.cpp's) and the title, description and specials panels are declared only.
**	Unknown_94's lookup needs the call before the slot read (one expression loaded UnknownAC first).
**
**	X1 (run 2026-11-14): Item is the InvDataClass 0x630280 passes (no UISlotInfoItemClass view); Unknown_94 calls
**	InvDataClass::Unknown_688830, InvDataPeekClass::Get_Item, ClientItemPropertyBuilderClass and
**	UIItemExaminationPropertyRouterClass by their own names (phantom views before: the window never opened).
*/
