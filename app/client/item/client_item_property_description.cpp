#include "client_item_property_description.h"

RefCountPtr<ClientItemDescriptionProperty> ClientItemDescriptionProperty::Create(const std::string &description)
{
	return(Create_NEW(new ClientItemDescriptionProperty(description)));
}

ClientItemDescriptionProperty::ClientItemDescriptionProperty(const std::string &description) :  // NAME 2 builder [description 2]: what they hold
	Description(description)
{
}

ClientItemDescriptionProperty::~ClientItemDescriptionProperty()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
}

int ClientItemDescriptionProperty::Unknown_08()
{
	return(0);
}

std::string ClientItemDescriptionProperty::Get_Tooltip_Text() const
{
	return("description");
}

void ClientItemDescriptionProperty::Accept(ClientItemPropertyVisitorClass *visitor)  // NAME 2 builder [visitor 2]: what it does
{
	visitor->Visit(this);
}

/*
**	Reconstruction notes (RECONSTRUCTED): the client's 0x529AE0-0x529FAF (Create 0x529AE0, the constructor
**	0x529BB0, the destructors 0x529DA0 / 0x529D70, the table 0xAEDD70's slots 0x529E10 / 0x529E30 / 0x529F40,
**	Create_NEW<ClientItemDescriptionProperty> 0x529F60, and <string>'s guarded static 0x529F90). No assert:
**	the file's name is provisional (D137), after its neighbour client_item_property_icon.cpp.
*/
