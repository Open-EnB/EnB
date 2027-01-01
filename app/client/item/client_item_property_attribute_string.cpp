#include "client_item_property_attribute_string.h"
#include "..\..\shared\g_assert.h"
























RefCountPtr<ClientItemStringAttributeProperty> ClientItemStringAttributeProperty::Create(int sort, const std::string &label, const std::string &units, const std::string &tooltip, int unknown, const std::string &value)
{
	FAIL_IF(label.empty()) return(RefCountPtr<ClientItemStringAttributeProperty>());
	FAIL_IF(tooltip.empty()) return(RefCountPtr<ClientItemStringAttributeProperty>());
	return(Create_NEW(new ClientItemStringAttributeProperty(sort, label, units, tooltip, unknown, value)));
}

ClientItemStringAttributeProperty::ClientItemStringAttributeProperty(int sort, const std::string &label, const std::string &units, const std::string &tooltip, int unknown, const std::string &value) :  // NAME 2 builder [sort 2, label 2, units 2, tooltip 2, unknown 1 neutral, value 2]: what they hold
	ClientItemAttributeProperty(sort, label, units, tooltip, unknown, 1),
	Value(value)
{
}

ClientItemStringAttributeProperty::~ClientItemStringAttributeProperty()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
}

std::string ClientItemStringAttributeProperty::Unknown_14()
{
	return(Value);
}

/*
**	Reconstruction notes (RECONSTRUCTED): the client's 0x521560-0x521B1F (Create 0x521560, its FAIL_IFs at
**	lines 29 and 30; the constructor 0x5216D0, the destructors 0x5218E0 / 0x5218B0, the table 0xAEDCB4's slot
**	0x521950, Create_NEW<ClientItemStringAttributeProperty> 0x521AD0, and <string>'s guarded static
**	0x521B00).
*/
