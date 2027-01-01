#include "client_item_property_name.h"

RefCountPtr<ClientItemNameProperty> ClientItemNameProperty::Create(const std::string &name)
{
	return(Create_NEW(new ClientItemNameProperty(name)));
}

ClientItemNameProperty::ClientItemNameProperty(const std::string &name) :  // NAME 2 builder [name 2]: what they hold
	Name(name)
{
}

ClientItemNameProperty::~ClientItemNameProperty()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
}

int ClientItemNameProperty::Unknown_08()
{
	return(0);
}

std::string ClientItemNameProperty::Get_Tooltip_Text() const
{
	return("name tooltip");
}

void ClientItemNameProperty::Accept(ClientItemPropertyVisitorClass *visitor)  // NAME 2 builder [visitor 2]: what it does
{
	visitor->Visit(this);
}

/*
**	Reconstruction notes (RECONSTRUCTED): the client's 0x52A360-0x52A82F (Create 0x52A360, the constructor
**	0x52A430, the destructors 0x52A620 / 0x52A5F0, the table 0xAEDDA0's slots 0x52A690 / 0x52A6B0 / 0x52A7C0,
**	Create_NEW<ClientItemNameProperty> 0x52A7E0, and <string>'s guarded static 0x52A810). No assert:
**	the file's name is provisional (D137), after its neighbour client_item_property_icon.cpp.
*/
