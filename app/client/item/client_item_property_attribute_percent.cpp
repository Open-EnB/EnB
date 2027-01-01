#include "client_item_property_attribute_percent.h"
#include "..\..\shared\g_assert.h"
#include <stdio.h>
























RefCountPtr<ClientItemPercentAttributeProperty> ClientItemPercentAttributeProperty::Create(int sort, const std::string &label, const std::string &tooltip, int unknown, float base, float actual, int level)
{
	FAIL_IF(label.empty()) return(RefCountPtr<ClientItemPercentAttributeProperty>());
	FAIL_IF(tooltip.empty()) return(RefCountPtr<ClientItemPercentAttributeProperty>());
	return(Create_NEW(new ClientItemPercentAttributeProperty(sort, label, tooltip, unknown, base, actual, level)));
}

ClientItemPercentAttributeProperty::ClientItemPercentAttributeProperty(int sort, const std::string &label, const std::string &tooltip, int unknown, float base, float actual, int level) :  // NAME 2 builder [sort 2, label 2, tooltip 2, unknown 1 neutral, base 2, actual 2, level 2]: what they hold
	ClientItemAttributeProperty(sort, label, "", tooltip, unknown, level),
	Base(base),
	Actual(actual)
{
}

ClientItemPercentAttributeProperty::~ClientItemPercentAttributeProperty()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
}

std::string ClientItemPercentAttributeProperty::Unknown_14()
{
	char buffer[128];
	_snprintf(buffer, sizeof(buffer), "%0.0f%%", Actual * 100.0f);
	return(buffer);
}

/*
**	Reconstruction notes (RECONSTRUCTED): the client's 0x520B20-0x52104F (Create 0x520B20, its FAIL_IFs at
**	lines 30 and 31; the constructor 0x520D00, the destructors 0x520E70 / 0x520E40, the table 0xAEDC7C's slot
**	0x520E90, Create_NEW<ClientItemPercentAttributeProperty> 0x520FF0, and <string>'s guarded static 0x521020).
*/
