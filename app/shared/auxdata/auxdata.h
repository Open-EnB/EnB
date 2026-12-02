// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\shared\auxdata\auxdata.h (the client's assert string
**	'..\shared/auxdata/auxdata.h', G_ASSERT 't' on line 155: D25, D41).
**
**	The aux-data lookup the client inlines in its callers (84 of them, co.cpp's 0x6F58B0, 0x6F5E40,
**	0x6F5ED0, ...): the root's Lookup finds the named field, the field's per-class global at +0x04
**	tests its type (the bool field's 0xC416AC) and the assert catches a mismatch. The client doesn't
**	name the helper (D24).
*/


#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __AUXDATA_H
#define __AUXDATA_H

#include "delta.h"
#include "delta_template.h"
#include "lookup.h"
#include "name.h"
#include "..\g_assert.h"
#include "rtti.h"
#include "delta_money.h"	// the money field's whole-class specialisation before any use (else its users instantiate the primary template: a second global)






















































































































// The field named name under root, as a C (a delta class: DeltaTemplateClass<T>, DeltaString);
// NULL when there is no root, no such field, or (asserting) a field of another type (rtti.h's test).
template<class C> C *Unknown_Find_Field(DeltaContainer *root, const AuxDataName &name)  // NAME 1: neutral (D10)
{
	if (!root) return(NULL);
	LookupClass *lookup = root->Get_Lookup();
	DeltaItem *d = lookup->Find(name);  // NAME 1 neutral [d]
	if (!d) return(NULL);
	// early returns: the client's out-of-line copies 0x514B60 / 0x7079B0 (IB1)
	C *t = UnknownRTTIClass<C>::Cast(d);
	G_ASSERT(t);
	return(t);
}

// A field under root that is set (+0x70), else NULL. Its direct ChangeState read stays: Is_Valid() here goes out of line in ui_experience 0x58CB50 (one layer deeper, under that file's inline_depth(2)), in any form tried.
template<class C> inline C *Unknown_Find_Set_Field(DeltaContainer *root, const AuxDataName &name)	// NAME 1: neutral (D10)
{
	C *t = Unknown_Find_Field<C>(root, name);
	if (t) {
		if (t->ChangeState) {	// direct ChangeState test: the member form loses 0x58CB50, 0x5B4B10 (inline budget)
			return(t);
		}
	}
	return(NULL);
}

#endif //__AUXDATA_H
