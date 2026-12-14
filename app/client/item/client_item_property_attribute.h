// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\item/client_item_property_attribute.h (its FAIL_IFs'
**	__FILE__, 0xB7883C).
**
**	The class (its own code in client_item_property_attribute.cpp, 0x51F9C0-0x51FE9F)
**	and operator<. An attribute property of an item: reference counted, sorted by the int at +0x08
**	(operator< 0x5343A0, the FAIL_IFs at lines 75 and 76). The client's 18 asserts naming this header are
**	operator<'s, there and inlined into std::sort's helpers 0x5345E0 / 0x534700 / 0x534AE0 (all exact).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef CLIENT_ITEM_PROPERTY_ATTRIBUTE_H  // NAME 2 builder [client_item_property_attribute.h]: the client's __FILE__ 0xB7883C
#define CLIENT_ITEM_PROPERTY_ATTRIBUTE_H

#include "..\..\wwlib\refcount.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\shared\g_assert.h"
#include "..\ui_item_examination_property_router.h"





























#include <string>

class ClientItemPropertyAttributeClass : public ClientItemPropertyClass  // NAME 3 agree qwen+sonnet: class from file (D24), client_item_property_attribute.h; its base the router.h one (client_item_property_builder.cpp converts its RefCountPtrs to it for Route); table 0xAEDC08, 0x44 bytes
{
public:
	ClientItemPropertyAttributeClass(int sort, const std::string &label, const std::string &units, const std::string &tooltip, int unknown, int level);	// 0x51F9C0 (FAIL_IFs 'label.empty()', 'tooltip.empty()' in the subclasses' Create)  // NAME 3 agree qwen+sonnet [label 2 builder, tooltip 2 builder, sort 1 neutral, units 1 neutral, unknown 1 neutral, level 1 neutral]: the subclasses' FAIL_IFs / as client_item_property_builder.h names its subclasses' Create
	virtual ~ClientItemPropertyAttributeClass();											// 0x51FBD0 (deleting 0x51FBA0)
	virtual int Unknown_08();																// +0x08 0x51FCB0 (Unknown3C)
	virtual std::string Get_Tooltip();														// +0x0C 0x51FCD0 (Tooltip)  // NAME 2: what its callers do with it (ui_item_examination_attributes / _options / _specials.cpp make it the row's tooltip; P-L14-2)
	virtual void Accept(ClientItemPropertyVisitorClass *visitor);							// +0x10 0x51FE50 (the visitor's slot +0x08)
	virtual std::string Unknown_14() = 0;													// +0x14 (pure; distance 0x520210 formats its value)  // NAME 1: neutral (D10)

	int Unknown08;																			// +0x08 (operator< compares it)  // NAME 1 [Unknown08]: neutral (D10)
	std::string Label;																		// +0x0C  // NAME 3 agree qwen+sonnet: the subclasses' FAIL_IF 'label.empty()'
	std::string Units;																	// +0x1C (distance passes "units")  // NAME 3 agree qwen+sonnet; was Unknown1C: neutral (D10)
	std::string Tooltip;																	// +0x2C  // NAME 3 agree qwen+sonnet: the subclasses' FAIL_IF 'tooltip.empty()'
	int Unknown3C;																			// +0x3C  // NAME 1: neutral (D10)
	int Level;																			// +0x40  // NAME 3 agree qwen+sonnet; was Unknown40: neutral (D10)
};

inline bool operator<(const RefCountPtr<ClientItemPropertyAttributeClass> &lhs, const RefCountPtr<ClientItemPropertyAttributeClass> &rhs)	// 0x5343A0
{
	FAIL_IF(!lhs) return false;
	FAIL_IF(!rhs) return true;
	int lhs_sort = lhs->Unknown08;
	int rhs_sort = rhs->Unknown08;
	return lhs_sort < rhs_sort;
}

#endif
