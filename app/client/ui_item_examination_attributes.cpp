#include "ui_item_examination_attributes.h"
#include "item/client_item_property_attribute.h"
#include "dynamic_window_text.h"
#include "gd_dynamicelement.h"
#include "gadget_collection_interface.h"
#include "..\shared\g_assert.h"
#include <algorithm>

ItemExaminationInterfaceAttributesWindow::ItemExaminationInterfaceAttributesWindow(GadgetCollectionInterface &listener) :  // NAME 2 builder [listener 2]: what they hold
	BackgroundDynamicWindow("ITEM_EXAMINATION_ATTRIBUTES", 6),
	Listener(&listener)
{
	RefCountPtr<VerticalDynamicWindow> contents = Create_NEW(new VerticalDynamicWindow(6));
	Vector2 min_size(120.0f, 40.0f);
	contents->Set_Desired_Size(min_size);
	RefCountPtr<TextDynamicWindow> title = TextDynamicWindow::Create("ATTRIBUTES_IEI00", "Attributes", 6);  // NAME 2 builder: the section heading
	contents->Add_Element(title);
	List = Create_NEW(new VerticalDynamicWindow(6));
	contents->Add_Element(List);
	Set_Contents(contents);
}

ItemExaminationInterfaceAttributesWindow::~ItemExaminationInterfaceAttributesWindow()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
	List->Remove_All(true);
	Set_Contents(NULL);
	Attributes.clear();
	List = NULL;
}

void ItemExaminationInterfaceAttributesWindow::Add_Attribute(ClientItemAttributeProperty *attribute)
{
	RefCountPtr<ClientItemAttributeProperty> ptr = Create_Peek(attribute);  // NAME 2 builder: what it holds
	Attributes.push_back(ptr);
}

void ItemExaminationInterfaceAttributesWindow::Rebuild()
{
	std::sort(Attributes.begin(), Attributes.end());
	for (std::vector< RefCountPtr<ClientItemAttributeProperty> >::iterator it = Attributes.begin(); it != Attributes.end(); ++it) {  // NAME 2 builder: what it holds
		RefCountPtr<ItemAttributeObject> row = Create_NEW(new ItemAttributeObject(*it, *Listener));  // NAME 2 builder: what it holds
		List->Add_Element(row);
	}
}

void ItemExaminationInterfaceAttributesWindow::Clear()
{
	List->Remove_All(true);
	Attributes.clear();
}

ItemAttributeObject::ItemAttributeObject(const RefCountPtr<ClientItemAttributeProperty> &attribute, GadgetCollectionInterface &listener) :
	HorizontalDynamicWindow(6),
	Listener(&listener),
	Gadget(NULL)
{
	RefCountPtr<TextDynamicWindow> label = TextDynamicWindow::Create("ATTRIBUTE00_IEI00", attribute->Label, 0x12);  // NAME 2 builder: the attribute label
	Add_Element(label);
	static Vector2 value_size(65.0f, 0.0f);	// NAME 2 builder: order-fit, provisional (.bss key after the guard); was value_column_size
	RefCountPtr<HorizontalDynamicWindow> value = Create_NEW(new HorizontalDynamicWindow(0));
	value->Set_Desired_Size(value_size);
	RefCountPtr<TextDynamicWindow> amount = TextDynamicWindow::Create("ATTRIBUTE00_VAR_IEI00", attribute->Unknown_14() + " ", 0x10);  // NAME 2 builder: the displayed attribute value
	value->Add_Element(amount);
	RefCountPtr<TextDynamicWindow> units = TextDynamicWindow::Create("ATT00_UNIT_IEI00", attribute->Units, 0x10);  // NAME 2 builder: the units next to the value
	value->Add_Element(units);
	Add_Element(value);
	std::string tooltip = attribute->Get_Tooltip_Text();  // NAME 2 builder
	if (!tooltip.empty()) {
		Gadget = new DynamicWindowElementGadgetClass(*this);
		Gadget->Set_ToolTip(tooltip.c_str());
		Gadget->Unknown2C_06 = false;
		Listener->Add_Gadget(Gadget, Listener->Get_Next_Gadget_Id(), -2);
	}
}

ItemAttributeObject::~ItemAttributeObject()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
	if (Gadget != NULL) {
		Listener->Unknown84_0C(Gadget);
		GadgetClass::Destroy(Gadget);
		Gadget = NULL;
	}
	Remove_All(true);
}

/*
**	Reconstruction notes (from the retail client.exe, SHA-256 249f8524...51c4). PLACEMENT: provisional (D137): a __FILE__ or assert of the object would name the file (named from its window section).
**	Original location: unknown, assumed e:\build\beta\G\app\Client\ui_item_examination_attributes.cpp (interim,
**	D137): the client holds no __FILE__ of it; its code runs from the panel's constructor 0x532BA0 (after
**	ui_item_examination.cpp's adjustor thunks 0x532B70-0x532B90) to the row's and the sort's copies before
**	the description panel's constructor 0x534CA0 ('ITEM_EXAMINATION_DESCRIPTION').
**
**	Partial (IE1, run 2026-11-05-night): the constructor 0x532BA0, the destructor 0x533000 (deleting 0x532FD0),
**	Add_Attribute 0x5331B0, Rebuild 0x533250 and Clear 0x5333B0 exact, with the copies they bring. The constructor
**	needs the minimum size as a named Vector2 (a temporary gives a frame 4 bytes larger); the destructor needs
**	Set_Contents(NULL), clear() and List = NULL (erase(begin, end) or RefCountPtr<>() temporaries change what VC6
**	inlines in its erase). IE3 (run 2026-11-10): the row ItemAttributeObject, constructor 0x533450
**	(its value column's minimum size a function-local static, guard 0xBE5A60), destructor 0x533AC0 and deleting
**	0x533A90 exact: label, value and units texts, the tooltip on a DynamicWindowElementGadgetClass (0x6686F0).
*/
