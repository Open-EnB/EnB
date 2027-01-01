#include "client_item_property_attribute.h"

ClientItemAttributeProperty::ClientItemAttributeProperty(int sort, const std::string &label, const std::string &units, const std::string &tooltip, int unknown, int level) :
	Unknown08(sort),
	Label(label),
	Units(units),
	Tooltip(tooltip),
	Unknown3C(unknown),
	Level(level)
{
}

ClientItemAttributeProperty::~ClientItemAttributeProperty()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
}

int ClientItemAttributeProperty::Unknown_08()  // NAME 1 neutral: the slot, use not shown
{
	return(Unknown3C);
}

std::string ClientItemAttributeProperty::Get_Tooltip_Text() const
{
	return(Tooltip);
}

void ClientItemAttributeProperty::Accept(ClientItemPropertyVisitorClass *visitor)  // NAME 2 builder [visitor 2]: what it does
{
	visitor->Visit(this);
}

/*
**	Reconstruction notes (RECONSTRUCTED): the client's 0x51F9C0-0x51FE8F, the attribute properties' base
**	(table 0xAEDC08, 0x44 bytes; the subclasses client_item_property_attribute_distance.cpp and its siblings
**	follow): the constructor 0x51F9C0, the destructors 0x51FBD0 / 0x51FBA0, the table's slots 0x51FCB0 /
**	0x51FCD0 / 0x51FE50, and <string>'s guarded static 0x51FE70 closing the object. No assert: the file's
**	name is provisional (D137, NAME 2), after its header client_item_property_attribute.h (__FILE__ 0xB7883C).
*/
