// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\lookup_table.h (name assumed from
**	lookup_table.cpp, whose __FILE__ is 'e:\build\beta\G\app\shared\lookup_table.cpp')
**
**	Named lookup tables read from an ini file: each section is a table, its Type entry says how it
**	maps an index to a value. 'continuous' tables hold a list of values (Values=a,b,c) indexed by the
**	whole part of the index; 'floor', 'ceiling', 'closest' and 'interpolated' tables hold samples
**	(index=value entries) and take the sample at or below, at or above, nearest to, or interpolate
**	between the two around the index. The tables are kept by section name in an SGI hash_map
**	(libs/sgistl, D87). Every class is reference counted (wwlib's RefCountClass, E&B's ref_ptr.h).
**	The client names the members through its asserts (_LookupTables, Tables, the self-test's
**	floor / ceiling / closest / interpolate); the classes are named by convention (D24).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __LOOKUP_TABLE_H  // NAME 2 d24 [lookup_table.h]: header name assumed from the client's lookup_table.cpp
#define __LOOKUP_TABLE_H

#include <string>
#include <vector>
#include <hash_map.h>
#include "..\..\wwlib\refcount.h"
#include "..\..\wwlib\ref_ptr.h"

struct INISection;

// One table: maps an index to a value (vtable 0xAEC798, its Lookup a pure virtual)
class LookupTableClass : public RefCountClass  // NAME 5 thunk confirmed: ??0LookupTableClass@@QAE@XZ (0x4EDAB0) and RefCountPtr<LookupTableClass>'s slots on order; wwmath's LookupTableClass is in the client too (two classes, one name)
{
public:
	protected: virtual ~LookupTableClass(); public: virtual float Lookup(float index) const = 0;													// slot 2  // NAME 2 [~LookupTableClass, Lookup, index]: what it does (the self-test's floor->Lookup(index))

	static RefCountPtr<LookupTableClass> Create(const std::string &type, INISection *section);	// 0x4ED390: by the section's Type  // NAME 2: what it does
	// The loaded tables (lookup_table.cpp's _LookupTables, 0xBE566C) and their access: statics of this class (thunk order, D290)
	static void Initialize(const std::string &filename);										// 0x4EC260: loads, then runs the self-test  // NAME 5 thunk probable [filename 2] ; was Init
	static void Shutdown();														// 0x4EC6B0  // NAME 5 thunk confirmed; was LookupTableManagerClass::Shutdown
	static float Lookup(const std::string &name, float index);						// 0x4EC710  // NAME 5 thunk confirmed [name 2] ; was LookupTableManagerClass::Lookup
	static RefCountPtr<LookupTableClass> Get_Table(const std::string &name);		// 0x4EC760  // NAME 5 thunk confirmed [name 2] ; was LookupTableManagerClass::Get_Table
};

// The tables of one ini file by section name (vtable 0xAEC77C, 0x20 bytes)
class LookupTableSetClass : public RefCountClass  // NAME 3 agree qwen+sonnet: what it holds
{
public:
	LookupTableSetClass();																			// 0x4ECC10	// NAME 3 agree qwen+sonnet
	protected: virtual ~LookupTableSetClass();																// 0x4ECE50

	public: float Lookup(const std::string &name, float index) const;									// 0x4ED0B0  // NAME 5 thunk probable [name 2 builder, index 2 builder]: const on order
	RefCountPtr<LookupTableClass> Get_Table(const std::string &name);							// 0x4ED220  // NAME 5 thunk probable [name 2] ; was Get

	static RefCountPtr<LookupTableSetClass> Create(const std::string &filename);		// 0x4EC7D0  // NAME 5 thunk probable [filename 2] ; was Load

	std::hash_map<std::string, RefCountPtr<LookupTableClass> > Tables;					// +0x08
};

#endif //__LOOKUP_TABLE_H
