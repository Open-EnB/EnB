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

// A field under root that is set (+0x70), else NULL. The flat if: the nested ifs with Is_Valid() send ui_manu 0x5B4B10's filter find out of line (KD); ui_experience.cpp keeps Is_Valid() at depth 2 under its inline_depth(2) through the set find by string below.
template<class C> inline C *Unknown_Find_Set_Field(DeltaContainer *root, const AuxDataName &name)	// NAME 1: neutral (D10)
{
	C *t = Unknown_Find_Field<C>(root, name);
	if (t && t->Is_Valid()) {
		return(t);
	}
	return(NULL);
}

// A field under root that changed (+0x70 above 1), else NULL: the set find's twin (the name built by the caller; ui_ship_cust 0x61E8E0's
// changed branch as its set branch, co.cpp's decal pools 0x6FD310, sclient 0x74BFB0's MusicID).
template<class C> inline C *Unknown_Find_Changed_Field_By_Name(DeltaContainer *root, const AuxDataName &name)	// NAME 1 neutral [root 2, name 2]: neutral (D10), the changed find
{
	C *t = Unknown_Find_Field<C>(root, name);	// NAME 1 neutral [t 1]
	if (t && t->Is_Changed()) {
		return(t);
	}
	return(NULL);
}

// The find and the set find by the field's name as a string (own names: an overload would take the call sites that pass a string
// for the AuxDataName today, 18 in other files), the name built here, one inline level more over the find. Under
// inline_depth(2) (ui_experience.cpp, ui_power.cpp) the find called this way is at depth 3 and out of line
// (0x546710 / 0x5BF2B0 at 0x58CB50's and 0x5DC4A0's first sites) while Is_Valid() stays inline, as the client.
template<class C> inline C *Unknown_Find_Field_By_String(DeltaContainer *root, const char *string)	// NAME 1 neutral [root 2, string 2]: neutral (D10), the find by string
{
	AuxDataName name(string);	// NAME 2 builder
	return(Unknown_Find_Field<C>(root, name));
}

template<class C> inline C *Unknown_Find_Set_Field_By_String(DeltaContainer *root, const char *string)	// NAME 1 neutral [root 2, string 2]: neutral (D10), the set find by string
{
	C *t = Unknown_Find_Field_By_String<C>(root, string);	// NAME 1 neutral [t 1]
	if (t && t->Is_Valid()) {
		return(t);
	}
	return(NULL);
}

// The changed field by string (+0x70 above 1), else NULL: the set find's twin. The client calls the find out of line in
// both branches of 0x54A640 (set and changed), as through this layer (and in 0x545190's four changed finds, which keep
// ui_analyze.cpp's own layers: they match only with the root copied after the name, a form that costs ship_stats_display).
template<class C> inline C *Unknown_Find_Changed_Field_By_String(DeltaContainer *root, const char *string)	// NAME 1 neutral [root 2, string 2]: neutral (D10), the changed find by string
{
	C *t = Unknown_Find_Field_By_String<C>(root, string);	// NAME 1 neutral [t 1]
	if (t && t->Is_Changed()) {
		return(t);
	}
	return(NULL);
}

#endif //__AUXDATA_H
