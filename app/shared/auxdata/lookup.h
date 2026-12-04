// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\auxdata\lookup.h (name assumed from lookup.cpp)
**
**	A compound field's lookup table (DeltaContainer::Lookup, made by Get_Lookup 0x4A5510).
**	Only what delta.cpp and lookup.cpp use so far (lookup.cpp's constructor 0x4AC250 is not rebuilt yet).
**	The layout comes from it and from ~DeltaContainer (0x4A5070): a std::vector at +0x00 and a
**	std::map at +0x10, size 0x20: the vector holds the fields (lookup.cpp's index accessors), the
**	map's key and value types are placeholders until lookup.cpp's name functions are rebuilt.
**	The client doesn't name the class (D24).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __LOOKUP_H  // NAME 2 d24 [lookup.h]: header name assumed from the client's lookup.cpp
#define __LOOKUP_H

#include <vector>
#include <map>

class DeltaItem;
class DeltaContainer;
class AuxDataName;

class DeltaLookup  // NAME 5 thunk: T1's order test 2026-12-03, `??0DeltaLookup@@QAE@PAVDeltaContainer@@@Z` and both Is_Changed overloads on their slots; was LookupClass
{
public:
	DeltaLookup(DeltaContainer *owner);				// 0x4AC250  // NAME 5 thunk [owner 2]: `??0DeltaLookup@@QAE@PAVDeltaContainer@@@Z` sits at its slot in the thunk order (the class's name)

	// The name is the asserts'; the signed/unsigned compare is the client's (jl, then jb).
	bool Is_Valid_Index(int index) const { return index >= 0 && index < Entries.size(); }
	DeltaItem *Get_Delta(int index) const;				// 0x4AC850  // NAME 2 builder [index 2]: describes what it does
	bool Is_Valid(int index) const;				// 0x4AC8D0, the field's ChangeState != DELTA_UNSET (it holds a value)	// NAME 5 thunk [index 2]: T1's order test 2026-12-03 (both overloads on their slots); was Is_Set, Unknown_Test_70
	bool Is_Changed(int index) const;		// 0x4AC960, the field's ChangeState > DELTA_APPLIED (a new value not yet taken up)	// NAME 3 agree qwen+sonnet [index 2]; was Unknown_Test_70_Above_1
	DeltaItem *Find(const AuxDataName &name);				// 0x4AC9F0 (no wildcards)  // NAME 2 builder [name 2]: describes what it does
	const DeltaItem *Find_Entry(const char *key) const { std::map<const char *, DeltaItem *>::const_iterator i = Unknown10.find(key); if (i == Unknown10.end()) return 0; return (*i).second; }	// inline: the field named key or 0; its find is 0x4ACBD0, out of line below Is_Set / Is_Changed (lookup.cpp's notes)  // NAME 2 builder [key 2, i 1]
	bool Is_Valid(const AuxDataName &name) const;			// 0x4ACA90, by name (no wildcards)	// NAME 5 thunk [name 2]: T1's order test 2026-12-03; was Is_Set, Unknown_Test_70
	bool Is_Changed(const AuxDataName &name) const;	// 0x4ACB20, by name (no wildcards)	// NAME 3 agree qwen+sonnet [name 2]; was Unknown_Test_70_Above_1

	std::vector<DeltaItem *> Entries;					// +0x00 (the name is a guess)  // NAME 2 [Entries]: describes what it does
	std::map<const char *, DeltaItem *> Unknown10;	// +0x10 the fields by their interned names  // NAME 1 neutral [Unknown10]
																// (the key copied to a temporary: an rvalue pointer)
};

#endif //__LOOKUP_H
