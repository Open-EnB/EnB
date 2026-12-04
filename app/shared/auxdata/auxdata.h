// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\shared\auxdata\auxdata.h (the client's assert string
**	'..\shared/auxdata/auxdata.h', G_ASSERT 't' on line 155: D25, D41).
**
**	The aux-data root AuxDataClass (auxdata.cpp's object 0x4A3B40-0x4A4780; the class's name by the thunk order) and
**	the aux-data lookup the client inlines in its callers (186 sites, co.cpp's 0x6F58B0, 0x6F5E40,
**	0x6F5ED0, ...): the root's Lookup finds the named field, the field's per-class global at +0x04
**	tests its type (the bool field's 0xC416AC) and the assert catches a mismatch. The helper's name is ours (D24).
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

class LinearBuffer;
class PolicyClass;
class PolicyStateClass;
class DeltaChangeTableClass;

// vtable 0xAEAB88 (DeltaContainer's 0xAEABE4 with its own destructor), size 0xA0
// NAME 5 thunk A: binary.md 5.11 (??0 6310 in 6310-6315, ??_G 14896 in 14889-14901, ??_E 3 in 1-7); was UnknownRootClass. The root of every aux-data tree (vtable 0xAEAB88)
class AuxDataClass : public DeltaContainer
{
public:
	AuxDataClass(int unknown, const char *name);		// 0x4A3BD0  // NAME 5 thunk A [unknown 1, name 2]
	virtual ~AuxDataClass() {}							// +0x04 0x4A3D30 (deleting 0x4A3D00): inline, as every root's destructor has it (0x6FBA30 ...); only the deleting destructor and unwind funclets call the copy  // NAME 5 thunk A

	// 0x4A3D50: an update of what changed since the last (UpdateCollectorClass, encode.cpp), in the
	// record form or the tree form, whichever is smaller; 0 when there is nothing to send
	LinearBuffer *Encode(PolicyClass *policy, DeltaChangeTableClass *changes);  // NAME 2 builder [policy 2, changes 2]: describes what it does

	int Unknown9C;					// +0x9C the constructor's int (the factory's second argument)  // NAME 1 neutral: its use is not known
};

// vtable 0xAEAC40, size 0xAC: a root that sends its fields (the Player root 0x752510 derives from
// it). Unknown_48 gives it a policy (everything INCLUDE) and a change table, and Encode_Changes
// writes an update from them.
// NAME 1: neutral, after AuxDataClass; it adds the encoder's side (policy, change table)
class UnknownSendRootClass : public AuxDataClass
{
public:
	UnknownSendRootClass(int unknown, const char *name);	// 0x4A3FF0 (name isn't used: the client's root is named "Hull")  // NAME 1 neutral [unknown 1, name 2]: the class's placeholder name
	virtual ~UnknownSendRootClass();							// +0x04 0x4A4590 (deleting 0x4A4080)  // NAME 1 neutral: the class's placeholder name
	virtual void Initialize();										// +0x48 0x4A40B0  // NAME 2 d24: override of the NAME 5 virtual
	// 0x4A4660 (no caller in the client): sets the change table's time, rescans it when a field
	// moved, and encodes when something changed
	LinearBuffer *Encode_Changes(unsigned int time);  // NAME 2 builder [time 2]: describes what it does

	PolicyClass *Policy;					// +0xA0  // NAME 3 agree qwen+sonnet: describes what it does
	PolicyStateClass *PolicyState;	// +0xA4 the policy's state (0x4AF190's, 0x14 bytes)	// NAME 3 agree qwen+sonnet; was UnknownA4
	DeltaChangeTableClass *Changes;			// +0xA8  // NAME 2: describes what it does
};

#include "unknown_root_time.h"	// Get_Milliseconds, the aux-data clock 0x4A3B40

// Layout (2026-12-03, the 2002 builds beside retail). The find's assert is this header's only one: line 155 in retail
// (186 sites), line 183 in EA's 2002 builds (client.exe linked 2002-08-24, 179 sites; the creator of 2002-09-13), while
// rtti.h 32, delta_template.h 91 / 110, delta_array.h 71 / 93 and delta_item_array.h 60 kept their lines: 28 lines left
// the part above the find. In 2002 the send root's functions were inline in a header sclient.cpp saw: Initialize (2002's
// 0x6EA0F0), the destructor (0x6EA580) and the policy helper classes' virtuals (0x6EA310-0x6EA550) are COMDATs of
// sclient.obj there, the constructor is inlined in the Player root's (0x6E980D) and Encode_Changes has no copy; retail
// has the four out of line in auxdata.obj (0x4A3FF0, 0x4A40B0, 0x4A4590, 0x4A4660; 26 lines of bodies in auxdata.cpp).
// What the blank lines below held is not known: nothing with an assert, and not the three policy helper classes that
// 2002's inline Initialize needed in a header (auxdata.obj's COMDAT order puts them in policy.h, see there).



































































// The field named name under root, as a C (a delta class: DeltaTemplate<T>, DeltaString);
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

// Has the named field changed: the changed find as a bool, one inline level over it. The client's bool-only changed tests
// run one more inline level than the find alone: co.cpp's 0x6FFC80 (Owner's Cast called, Name / Rank / Title inline) is exact only
// through it, and it is neutral at 0x6F5F60, 0x700400's strings, ui_ptrade 0x5E37F0, galaxy_map_pip 0x53F9E0, mainview 0x512400,
// ui_cpit 0x583790, ui_groupopt 0x59B220 and ui_refinery 0x5EC6D0 (run 2026-12-03 eve). Where it would be a type's first
// Cast<C> in the file it moves that Cast's COMDAT (0x700400's GuildRank and colours, ui_manu 0x5B1230): those keep the find.
template<class C> inline bool Unknown_Is_Field_Changed(DeltaContainer *root, const AuxDataName &name)	// NAME 2 builder [root 2, name 2]: whether the named field changed
{
	return(Unknown_Find_Changed_Field_By_Name<C>(root, name) != NULL);
}

// The find, the set find and the changed find by the field's name as a string, the name built here, one inline level more
// over the find. Not the client's: none of its 25 out-of-line copies takes a string; this layer stood for a find the client
// calls out of line at a function's earliest sites (0x58CB50 and 0x5DC4A0 are exact without it: the finds above called with
// the literal, the values read through Get_Value()). No new callers; each goes when its last caller is reworked that way.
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
