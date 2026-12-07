// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\shared\auxdata\auxdata.h (the client's assert string
**	'..\shared/auxdata/auxdata.h', G_ASSERT 't' on line 155: D25, D41).
**
**	The aux-data root AuxDataClass (auxdata.cpp's object 0x4A3B40-0x4A4780; the class's name by the thunk order) and
**	the aux-data lookup the client inlines in its callers (186 sites, co.cpp's 0x6F58B0, 0x6F5E40,
**	0x6F5ED0, ...): the root's Lookup finds the named field, the field's per-class global at +0x04
**	tests its type (the bool field's 0xC416AC) and the assert catches a mismatch. The helper's name is ours (D24). Find_Valid_Or_Default at the end is a marked device (D302), not the client's as far as known.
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
	AuxDataClass(int game_id, const char *name);		// 0x4A3BD0  // NAME 5 thunk A [game_id 2, name 2]
	virtual ~AuxDataClass() {}							// +0x04 0x4A3D30 (deleting 0x4A3D00): inline, as every root's destructor has it (0x6FBA30 ...); only the deleting destructor and unwind funclets call the copy  // NAME 5 thunk A

	// 0x4A3D50: an update of what changed since the last (UpdateCollectorClass, encode.cpp), in the
	// record form or the tree form, whichever is smaller; 0 when there is nothing to send
	LinearBuffer *Encode(PolicyClass *policy, DeltaChangeTableClass *changes);  // NAME 2 builder [policy 2, changes 2]: describes what it does

	int GameID;						// +0x9C the object's id (ClientObjectClass's constructor passes its id to the factory 0x6F6000, which passes it on)  // NAME 2: what it holds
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
template<class C> const C *Find(AuxDataClass *root, const AuxDataName &name)  // NAME 5 thunk [root 2, name 2]: T1's order test 2026-12-03, `?Find@@YAPBV<T>@@PAVAuxDataClass@@ABVAuxDataName@@@Z` at 9 of its 10 copies (a free function, a const result, an AuxDataClass * root); was Unknown_Find_Field
{
	if (!root) return(NULL);
	DeltaLookup *lookup = root->Get_Lookup();	// NAME 2 builder
	DeltaItem *d = lookup->Find(name);  // NAME 1 neutral [d]
	if (!d) return(NULL);
	// early returns: the client's out-of-line copies 0x514B60 / 0x7079B0 (IB1)
	C *t = safe_cast<C>(d);	// NAME 5 assert: the client's assert text `t` (auxdata.h line 155, 0xB767D8)
	G_ASSERT(t);
	return(t);
}

// A field under root that is set (+0x70), else NULL. The flat if: the nested ifs with Is_Valid() send ui_manu 0x5B4B10's filter find out of line (KD); ui_experience.cpp keeps Is_Valid() at depth 2 under its inline_depth(2) through the set find by string below.
template<class C> inline const C *Find_Valid(AuxDataClass *root, const AuxDataName &name)	// NAME 5 thunk [root 2, name 2]: T1's order test 2026-12-03, `?Find_Valid@@YAPBV<T>@@PAVAuxDataClass@@ABVAuxDataName@@@Z` at 3 of its 3 copies; was Unknown_Find_Set_Field
{
	const C *t = Find<C>(root, name);	// NAME 1 neutral: a filler name
	if (t && t->Is_Valid()) {
		return(t);
	}
	return(NULL);
}

// A field under root that changed (+0x70 above 1), else NULL: the set find's twin (the name built by the caller; ui_ship_cust 0x61E8E0's
// changed branch as its set branch, co.cpp's decal pools 0x6FD310, sclient 0x74BFB0's MusicID).
template<class C> inline const C *Find_Changed(AuxDataClass *root, const AuxDataName &name)	// NAME 2 builder [root 2, name 2]: Find_Valid's twin for the changed state, named in its family; its one copy 0x5EEBA0 cannot be tested in the thunk order (its type has no retail name); was Unknown_Find_Changed_Field_By_Name
{
	const C *t = Find<C>(root, name);	// NAME 1 neutral [t 1]
	if (t && t->Is_Changed()) {
		return(t);
	}
	return(NULL);
}

// (No bool twin of the changed find here: a function template whose template argument is not in its signature, template<class C> bool f(root, name),
// gets ONE decorated name from VC6 for all its instantiations, and a file that uses two types runs the last one's body at every site, inline copies
// included. The removed Unknown_Is_Field_Changed<C> did that in co.cpp: IsInPVP's test cast to DeltaString. The finds are safe: they return C *.)

// The set field under root, else def (NULL by default): the set find one inline level up, the name built by the caller (the literal at the call).
// Its name is ours: client.exe shows this level only through the inline count (no out-of-line copy, so no thunk slot to test a name on: every caller of the
// out-of-line Find / Find_Valid / Find_Changed copies is a plain function). At ui_pda_cargo 0x5D0A50 (Money) and ui_attrb 0x547FD0 (XPDebt), two of
// the three Update_*(bool all) functions, the set find sits one level deeper than the changed find beside it (direct: res 37 / 49; the third, ui_attrb
// 0x547C20, takes the set find direct), and at ui_cpit 0x57D6C0 the LockSpeed cast lies one level down (direct: res 17) while Get_Lock_States stays
// out of Process_Input 0x5806E0 only with the level's third parameter (the level without it: 0x5806E0 lost). N38 2026-12-06 measured 30 picker forms
// (set / changed by a flag, inline or not; none holds the three) and the pass-throughs: this one holds all three, with each Update's early return
// after its if / else (0x547FD0 now as 0x5D0A50 and 0x547C20). A device (D302) until client evidence names the level: inline-helper, holds 0x5D0A50
// 0x547FD0 0x57D6C0 0x5806E0; in place of Unknown_Get_Set_Field and 0x57D6C0's dead read.
template<class C> inline const C *Find_Valid_Or_Default(AuxDataClass *root, const AuxDataName &name, const C *def = NULL)	// device (D302): inline-helper, holds 0x5D0A50 0x547FD0 0x57D6C0 0x5806E0 (N38: one level over the set find with a third parameter; client.exe shows the level only through the count)	// NAME 2 builder [root 2, name 2, def 2]: the set field or the default
{
	const C *t = Find_Valid<C>(root, name);	// NAME 1 neutral: a filler name
	return(t ? t : def);
}

#endif //__AUXDATA_H
