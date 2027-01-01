#include "client_item_property_unknown_529810.h"

RefCountPtr<ClientItemCategoryProperty> ClientItemCategoryProperty::Create(int id)
{
	return(Create_NEW(new ClientItemCategoryProperty(id)));
}

ClientItemCategoryProperty::ClientItemCategoryProperty(int id) :  // NAME 5 thunk confirmed [id 2]: the class, name-bounties-tried.tsv
	Unknown08(id)
{
}

ClientItemCategoryProperty::~ClientItemCategoryProperty()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
}

int ClientItemCategoryProperty::Unknown_08()
{
	return(0);
}

std::string ClientItemCategoryProperty::Get_Tooltip_Text() const
{
	return("category tooltip");
}

void ClientItemCategoryProperty::Accept(ClientItemPropertyVisitorClass *visitor)  // NAME 2 builder [visitor 2]: what it does
{
	visitor->Visit(this);
}

/*
**	Reconstruction notes (RECONSTRUCTED): the client's 0x529810-0x529A8F (Create 0x529810, the constructor
**	0x5298B0, the destructors 0x529910 / 0x5298E0, the table 0xAEDD58's slots 0x529930 / 0x529950 / 0x529A60,
**	Create_NEW<ClientItemCategoryProperty> 0x529A80; no <string> guarded static at its end, as the icon's
**	file). No assert: the file's name is provisional (D137), neutral (what the int is, is not known: the builder
**	passes the item's +0x08).
*/
