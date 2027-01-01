#include "client_item_property_attribute_float.h"
#include "..\..\shared\g_assert.h"
#include <stdio.h>
























RefCountPtr<ClientItemFloatAttributeProperty> ClientItemFloatAttributeProperty::Create(int sort, const std::string &label, const std::string &units, const std::string &tooltip, int unknown, float base, float actual, int level)
{
	FAIL_IF(label.empty()) return(RefCountPtr<ClientItemFloatAttributeProperty>());
	FAIL_IF(units.empty()) return(RefCountPtr<ClientItemFloatAttributeProperty>());
	FAIL_IF(tooltip.empty()) return(RefCountPtr<ClientItemFloatAttributeProperty>());
	return(Create_NEW(new ClientItemFloatAttributeProperty(sort, label, units, tooltip, unknown, base, actual, level)));
}

ClientItemFloatAttributeProperty::ClientItemFloatAttributeProperty(int sort, const std::string &label, const std::string &units, const std::string &tooltip, int unknown, float base, float actual, int level) :  // NAME 2 builder [sort 2, label 2, units 2, tooltip 2, unknown 1 neutral, base 2, actual 2, level 2]: what they hold
	ClientItemAttributeProperty(sort, label, units, tooltip, unknown, level),
	Base(base),
	Actual(actual)
{
}

ClientItemFloatAttributeProperty::~ClientItemFloatAttributeProperty()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
}

std::string ClientItemFloatAttributeProperty::Unknown_14()
{
	char buffer[128];
	_snprintf(buffer, sizeof(buffer), "%0.1f", Actual);
	return(buffer);
}

/*
**	Reconstruction notes (RECONSTRUCTED): the client's 0x5203D0-0x52078F (Create 0x5203D0, its FAIL_IFs at
**	lines 30, 31 and 32; the constructor 0x520530, the destructors 0x5205D0 / 0x5205A0, the table 0xAEDC44's slot
**	0x5205F0, Create_NEW<ClientItemFloatAttributeProperty> 0x520730, and <string>'s guarded static 0x520760).
*/
