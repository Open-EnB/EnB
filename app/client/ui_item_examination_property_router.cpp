#include "..\shared\g_assert.h"
#include "ui_item_examination_property_router.h"
#include "ui_item_examination_title.h"	// the panes' headers, not ui_item_examination.h (its hash_map): no __stl_prime_list copy before the router's vtable 0xAEE6A0
#include "ui_item_examination_attributes.h"
#include "ui_item_examination_options.h"
#include "ui_item_examination_specials.h"
#include "item\client_item_property_description.h"
#include "ui_item_examination_description.h"

ItemExaminationInterfacePropertyRouter::ItemExaminationInterfacePropertyRouter(ItemExaminationInterfaceTitleWindow &title, ItemExaminationInterfaceAttributesWindow &attributes, ItemExaminationInterfaceSpecialsWindow &specials, ItemExaminationInterfaceOptionsWindow &options, ItemExaminationInterfaceDescriptionWindow &description) :
	Title(title),
	Attributes(attributes),
	Specials(specials),
	Options(options),
	Description(description)
{
}

ItemExaminationInterfacePropertyRouter::~ItemExaminationInterfacePropertyRouter()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
}

void ItemExaminationInterfacePropertyRouter::Clear()  // NAME 2 builder: what it does
{
	Title.Clear();
	Description.Clear();
}


























void ItemExaminationInterfacePropertyRouter::Route(const RefCountPtr<const ClientItemPropertyClass> &property)  // NAME 2 builder [property 2]: what it does
{
	FAIL_IF(!property) return;
	const_cast<ClientItemPropertyClass *>(property.Peek())->Accept(this);
}



void ItemExaminationInterfacePropertyRouter::Visit(ClientItemPropertyClass *property)
{
	G_ASSERT(0);
}

void ItemExaminationInterfacePropertyRouter::Visit(ClientItemNameProperty *property)
{
	Title.Set_Name(*property);
}

void ItemExaminationInterfacePropertyRouter::Visit(ClientItemCategoryProperty *property)
{
}

void ItemExaminationInterfacePropertyRouter::Visit(ClientItemIconProperty *property)
{
	Title.Set_Icon(*property);
}

void ItemExaminationInterfacePropertyRouter::Visit(ClientItemTypeProperty *property)
{
	Title.Set_Subtitles(*property);
}

void ItemExaminationInterfacePropertyRouter::Visit(ClientItemDescriptionProperty *property)
{
	Description.Set_Description(property->Description);
}

void ItemExaminationInterfacePropertyRouter::Visit(ClientItemAttributeProperty *property)
{
	Attributes.Add_Attribute(property);
}

void ItemExaminationInterfacePropertyRouter::Visit(ClientItemSpecialProperty *property)	// NAME 2 builder
{
	Specials.Add_Special(property);
}

void ItemExaminationInterfacePropertyRouter::Visit(ClientItemOptionProperty *property)
{
	Options.Add_Option(property);
}

/*
**	Reconstruction notes (from the retail client.exe, SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ui_item_examination_property_router.cpp (its __FILE__ 0xB78AB0:
**	FAIL_IF '!property' line 56, G_ASSERT '0' line 64).
**
**	IE2 (run 2026-11-05-night): the object 0x537830-0x537ABF, all exact: the constructor 0x537830, the destructor
**	0x5378C0 (deleting 0x537880), Clear 0x5378E0, Route 0x537910 and the visitor slots 0x537960-0x537A80. Its own side
**	has no destructor of its own (the client's deleting destructor inlines only this class's vptr stores); the
**	visitor's default slots 0x530390-0x530490 belong to the item property files. ui_item_examination.cpp's
**	Unknown_94 calls it by its own name since X1 (2026-11-14).
*/
