// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\shared\auxdata\auxdata.h (the client's assert string
**	'..\shared/auxdata/auxdata.h', G_ASSERT 't' on line 155: D25, D41).
**
**	The aux-data root AuxDataClass (auxdata.cpp's object 0x4A3B40-0x4A4780; the class's name by the thunk order) and
**	the aux-data lookup the client inlines in its callers (186 sites, co.cpp's 0x6F58B0, 0x6F5E40,
**	0x6F5ED0, ...): the root's Lookup finds the named field, the field's per-class global at +0x04
**	tests its type (the bool field's 0xC416AC) and the assert catches a mismatch. The helper's name is ours (D24). Unknown_Get_Set_Field at the end is a marked device (D302), not the client's as far as known.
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

// One more inline level over the set find, the name built by the caller (the literal at the call). PROVISIONAL, a device:
// what the client's code is at its three sites is not known. client.exe shows the level only through the inline count: at
// ui_pda_cargo 0x5D0A50 (Money), ui_attrb 0x547C20 (Money) and 0x547FD0 (XPDebt), the three Update_*(bool all) functions,
// the set find sits one level deeper than the changed find beside it (direct: 0x5D0A50 res 37, 0x547C20 res 61). The
// unthreaded NULL merge they show (xor eax, eax; test eax, eax) is no evidence for a layer by itself: it is at 6 of
// the client's 123 set tests and comes from the result being stored or joined (ui_scan 0x60F8C5 has it with the direct
// find). In place of the three _By_String twins (not the client's: none of its 25 out-of-line copies takes a string;
// removed 2026-12-03) and of ui_attrb.cpp's two class-local getters. Open: what real code the level is (not a money
// setter: MoneyType::Set closes ui_ptrade 0x5E3340 but none of these; the lead is the idiom, a set / changed pair picked by `all`).
template<class C> inline C *Unknown_Get_Set_Field(DeltaContainer *root, const AuxDataName &name)	// device (D302): inline-helper, holds 0x5D0A50 0x547C20 0x547FD0 (provisional: one more inline level over the set find; client.exe shows the level only through the count)	// NAME 2 builder [root 2, name 2]: the set find's result, one inline level up
{
	return(Unknown_Find_Set_Field<C>(root, name));
}

#endif //__AUXDATA_H
