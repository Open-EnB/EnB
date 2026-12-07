#include "..\ui_item_examination_property_router.h"

void ClientItemPropertyVisitorClass::Visit(ClientItemPropertyClass *property)
{
}

void ClientItemPropertyVisitorClass::Visit(ClientItemPropertyNameClass *property)
{
	Visit((ClientItemPropertyClass *)property);
}

void ClientItemPropertyVisitorClass::Visit(ClientItemPropertyIconClass *property)
{
	Visit((ClientItemPropertyClass *)property);
}

void ClientItemPropertyVisitorClass::Visit(ClientItemPropertyCategoryClass *property)
{
	Visit((ClientItemPropertyClass *)property);
}

void ClientItemPropertyVisitorClass::Visit(ClientItemPropertyTypeClass *property)
{
	Visit((ClientItemPropertyClass *)property);
}

void ClientItemPropertyVisitorClass::Visit(ClientItemPropertyDescriptionClass *property)
{
	Visit((ClientItemPropertyClass *)property);
}

void ClientItemPropertyVisitorClass::Visit(ClientItemPropertyAttributeClass *property)
{
	Visit((ClientItemPropertyClass *)property);
}

void ClientItemPropertyVisitorClass::Visit(ClientItemSpecialProperty *property)	// NAME 2 builder
{
	Visit((ClientItemPropertyClass *)property);
}

void ClientItemPropertyVisitorClass::Visit(ClientItemPropertyOptionClass *property)
{
	Visit((ClientItemPropertyClass *)property);
}

/*
**	Reconstruction notes (RECONSTRUCTED): the client's 0x530390-0x5304CF, the item property visitor's default
**	slots (table 0xAEE6DC; ui_item_examination_property_router.h declares the class): Unknown_20 0x530390 does
**	nothing, the other eight 0x5303B0-0x530490 (in reverse slot order) hand their property to it; <string>'s guarded
**	static 0x5304B0 closes the object. No assert: the file's name is provisional (D137, NAME 2), after the property
**	files around it (client_item_property_type.cpp before, client_item_property_special_level_requirement.cpp after).
*/
