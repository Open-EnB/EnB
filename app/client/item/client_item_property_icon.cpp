#include "client_item_property_icon.h"
#include "..\..\shared\g_assert.h"























RefCountPtr<ClientItemIconProperty> ClientItemIconProperty::Create(const RefCountPtr<TextureClass> &icon_texture)
{
	FAIL_IF(!icon_texture) return(RefCountPtr<ClientItemIconProperty>());
	return(Create_NEW(new ClientItemIconProperty(icon_texture)));
}

ClientItemIconProperty::ClientItemIconProperty(const RefCountPtr<TextureClass> &icon_texture) :  // NAME 2 builder [icon_texture 2]: what they hold
	IconTexture(icon_texture)
{
}

ClientItemIconProperty::~ClientItemIconProperty()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
}

int ClientItemIconProperty::Unknown_08()
{
	return(0);
}

std::string ClientItemIconProperty::Get_Tooltip_Text() const
{
	return("category tooltip");
}

void ClientItemIconProperty::Accept(ClientItemPropertyVisitorClass *visitor)  // NAME 2 builder [visitor 2]: what it does
{
	visitor->Visit(this);
}

/*
**	Reconstruction notes (RECONSTRUCTED): the client's 0x529FC0-0x52A30F (Create 0x529FC0, its FAIL_IF
**	'!icon_texture' at line 28; the constructor 0x52A0B0, the destructors 0x52A120 / 0x52A0F0, the table
**	0xAEDD88's slots 0x52A1B0 / 0x52A1D0 / 0x52A2E0, and Create_NEW<ClientItemIconProperty> 0x52A300).
*/
