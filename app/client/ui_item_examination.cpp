#include "..\shared\g_assert.h"
#include "ui_item_examination.h"
#include "ui_item_examination_attributes.h"
#include "ui_item_examination_options.h"
#include "gd_dynamicwindow.h"
#include "gadget.h"
#include "fontdatabase.h"
#include "control_keys_manager.h"
#include "shared/auxdata/permstr.h"

#include "inv_data.h"	// InvDataClass::Unknown_688830 (0x688830) and inv_data_peek.h's Get_Item (0x68AAA0)
#include "sclient.h"	// SpaceClientClass (the header above has the views only)
static Vector2 CloseButtonSize(16.0f, 16.0f);	// 0xBE5A50 (0x531630)  // NAME 3 agree qwen+sonnet: what it sizes

























































ItemExaminationInterface::ItemExaminationInterface(SpaceClientClass *client, const RefCountPtr<InvDataClass> &item) :	// NAME 2 builder: the class's constructor (the header's tag)
	SlotInfoInterface(client, "ITEM_EXAMINATION_MAIN"),
	Item(item),
	State(UI_CLOSED)
{
	UnknownA8 = false;
	UnknownA9 = false;
	Unknown_BE67BC->Load("FA_IEI00.INI");
	RefCountPtr<VerticalDynamicWindow> left = Create_NEW(new VerticalDynamicWindow(6));	// NAME 1 [left, right]: neutral
	RefCountPtr<VerticalDynamicWindow> right = Create_NEW(new VerticalDynamicWindow(6));
	GadgetClass *main_gadget = Peek_Main_Gadget();	// NAME 2 builder
	FAIL_IF(!main_gadget) return;

	Title = Create_NEW(new ItemExaminationInterfaceTitleWindow());
	Add_Element(Title, 0);

	CloseButton = IconDynamicWindow::Create("if_x.tga", CloseButtonSize, 0x60);


	G_ASSERT(CloseButton);
	if (CloseButton) {
		DynamicWindowGadgetClass *gadget = new DynamicWindowGadgetClass(CloseButton, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 3, false);	// NAME 2 builder
		gadget->Set_ToolTip("Close this window");
		gadget->IsTooltipQuick = false;
		Add_Gadget(gadget, 1, -2);
		gadget->Set_Sort_Order(-1000);
		gadget->Unknown5C_03 = true;
	}
	Add_Element(CloseButton, 0);

	Attributes = Create_NEW(new ItemExaminationInterfaceAttributesWindow(*this));
	left->Insert_Element(Attributes, 0);
	Description = Create_NEW(new ItemExaminationInterfaceDescriptionWindow());
	left->Insert_Element(Description, 1);
	Specials = Create_NEW(new ItemExaminationInterfaceSpecialsWindow(*this));
	right->Insert_Element(Specials, 0);
	Options = Create_NEW(new ItemExaminationInterfaceOptionsWindow(*this));
	right->Insert_Element(Options, 1);
	Add_Element(left, 1);
	Add_Element(right, 1);
	GadgetClass *mover = Unknown_51A9C0(this);	// NAME 1 [mover]: neutral
	Add_Gadget(mover, 2, -2);
	mover->Set_Relative_Sort_Order(-1, main_gadget);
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

void ItemExaminationInterface::One_Time()
{
	Keys.Add(KernelEventClass(0x1B, 0), (void *)1);
	InterfaceMemberClass::One_Time();
}

void ItemExaminationInterface::Activate()
{
	if (State == UI_CLOSED) {
		State = 2;
		SlotInfoInterface::Activate();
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
			SlotInfoInterface::Deactivate();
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

void ItemExaminationInterface::Update_Render()
{
	SlotInfoInterface::Update_Render();
}

bool ItemExaminationInterface::Process_Input(int key)
{
	switch (key) {
		case 1:
			Deactivate();
			return(true);
	}
	return(SlotInfoInterface::Process_Input(key));
}

void ItemExaminationInterface::Change_View(UIViewClass *view, bool arg)
{
	InterfaceMemberClass::Change_View(view, arg);
}
class SpaceClientClass;	// The callees of Unknown_94 from files the tree does not have yet (interim here, D137)








#include "item\client_item_property_builder.h"	// ClientItemPropertyBuilderClass (0x521B80 / 0x521BB0 / 0x521BD0)
#include "ui_item_examination_property_router.h"	// UIItemExaminationPropertyRouterClass (0x537830 / 0x5378C0)







bool ItemExaminationInterface::Unknown_94()
{
	FAIL_IF(State != UI_CLOSED) return(false);
	InvDataPeekClass *holder = Item->Unknown_688830();	// NAME 1 [holder, slot, entry]: neutral
	int slot = UnknownAC;
	CItemTemplateClass *entry = holder->Get_Item(slot, false);
	if (entry == NULL || entry->ItemTemplateID == -1 || entry->ItemTemplateID == -2) {
		return(false);
	}







	ClientClass *client = Client;	// NAME 2 builder
	FAIL_IF(!client) return(false);
	SpaceClientClass *space_client = client->As_Space_Client();
	FAIL_IF(!space_client) return(false);
	ClientItemPropertyBuilderClass info(space_client, entry, Item, slot);	// NAME 1 [info]: neutral
	ItemExaminationInterfacePropertyRouter visitor(*Title, *Attributes, *Specials, *Options, *Description);	// NAME 1 [visitor]: neutral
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
**	ItemExaminationInterfacePropertyRouter by their own names (phantom views before: the window never opened).
*/
