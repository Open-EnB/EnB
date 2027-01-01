// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Header of client_item_property_attribute_string.cpp (__FILE__ 0xB77288); its own name is assumed from it
**	(NAME 3, D137).
**
**	A text as an attribute property (0x54 bytes, table 0xAEDCB4): its value is the text itself.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef CLIENT_ITEM_PROPERTY_ATTRIBUTE_STRING_H  // NAME 2 d24 [client_item_property_attribute_string.h]: assumed from the client's client_item_property_attribute_string.cpp
#define CLIENT_ITEM_PROPERTY_ATTRIBUTE_STRING_H

#include "..\..\wwlib\refcount.h"
#include "..\..\wwlib\ref_ptr.h"
#include "client_item_property_attribute.h"
#include <string>

class ClientItemStringAttributeProperty : public ClientItemAttributeProperty  // NAME 5 thunk confirmed: name-bounties-tried.tsv 2027-01-01
{
public:
	static RefCountPtr<ClientItemStringAttributeProperty> Create(int sort, const std::string &label, const std::string &units, const std::string &tooltip, int unknown, const std::string &value);	// 0x521560 (FAIL_IFs 'label.empty()', 'tooltip.empty()', lines 29 and 30)  // NAME 3 agree qwen+sonnet [label 2 builder, tooltip 2 builder, sort 1 neutral, units 1 neutral, unknown 1 neutral, value 1 neutral]: as the icon's / the FAIL_IFs' / the builder's

	ClientItemStringAttributeProperty(int sort, const std::string &label, const std::string &units, const std::string &tooltip, int unknown, const std::string &value);	// 0x5216D0 (the base's level 1)	// NAME 3 agree qwen+sonnet [sort 2, label 2, units 2, tooltip 2, unknown 1 neutral, value 2]
	virtual ~ClientItemStringAttributeProperty();	// 0x5218E0 (deleting 0x5218B0)  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
	virtual std::string Unknown_14();	// +0x14 0x521950 (Value)  // NAME 1: neutral (D10)

	std::string Value;	// +0x44  // NAME 3 agree qwen+sonnet: the builder's value
};

#endif
