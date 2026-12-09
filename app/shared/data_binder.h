// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\data_binder.h (the client's asserts
**	'..\shared/data_binder.h', lines 99 and 101, in co_data.cpp's instances)
**
**	A registry that binds data objects of any type to a key: one SGI hash_map (libs/sgistl, D87)
**	per data type, keyed by the type's typeid name, each holding the type's objects by key. The
**	client's only user is co_data.cpp (the client objects' radar, gutter, starmap, navigation and
**	emote data, keyed by the object). The asserts' names are the client's (value_map, it); the
**	rest is named from what it does (D10, D24); the asserts sit on the client's lines.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __DATA_BINDER_H  // NAME 5 [data_binder.h]: the client's assert path
#define __DATA_BINDER_H

#include <string>
#include <typeinfo.h>
#include <hash_map.h>
#include "g_assert.h"

// The value maps' hasher, the key's address (the client's name by the thunk order: hashtable::resize of the five
// value maps lands in all five windows with `Upointer_hash@@`, a global struct, as the HashFcn argument)
struct pointer_hash  // NAME 5 thunk confirmed: five slots (0x7A3B50, 0x7A3D20, 0x7A3EF0, 0x7A40C0, 0x7A4290)
{
	size_t operator()(const void *pointer) const { return((size_t)pointer); }  // NAME 2 builder [pointer 2 builder]: inlined everywhere, no slot
};

// The binder's member templates take their type as an empty object passed by reference
template<class T>
struct DataBinderType  // NAME 1: neutral (D10), an empty tag type
{
};

template<class KEY>
class DataBinderClass  // NAME 3 agree qwen+sonnet: (2 d24) / by convention (D24) from the client's data_binder.h
{
public:
	typedef std::hash_map<std::string, void *> TypeMapType;  // NAME 3 agree qwen+sonnet: what it holds
	DataBinderClass() {}  // the client's 0x79DE00: declared, it stands with the template instances after Remove_Emote_Data (an implicit one comes right after Instance); the line is one of the blank ones below, which keeps the asserts on 99 / 101  // NAME 5 thunk confirmed: the constructor 0x407A77

	static DataBinderClass &Instance();  // the client's 0x79D250 (co_data.cpp): a function-local static  // NAME 2: what it does

	// The client's instances (co_data.cpp, KEY = ClientObjectClass *), per type in the order
	// radar, gutter, starmap, navigation, emote: Has 0x79F860 (0x55 bytes), Get 0x79F8E0 (0x77),
	// Remove 0x79F980 (0x1B4), each type 0x350 bytes further (byte-exact); the const Get_Value_Map 0x7A1050
	// (0xE6), each 0x2C0 further; the value maps' find 0x7A0A10, find_or_insert 0x7A0EC0, erase
	// 0x7A0F80, resize 0x7A3B50 and constructor 0x7A2140 (libs/sgistl). The type map (DataBinderClass's
	// constructor is 0x79DE00): the (n, hash, equal) constructor 0x79E6E0, its destructor
	// 0x79D2C0, the const find 0x7A1E60 (Has and Get, through the const Get_Value_Map), the
	// other find 0x7A2BE0 (Remove only: its Get_Value_Map is the non-const overload, inlined, which
	// is why Remove's first type name string calls _Tidy and assign where its second, a level
	// higher, expands them), operator[] 0x7A1F30, erase 0x7A1C80. Has and Get compare a
	// const_iterator with end() (the client converts both iterators through 0x7A0920, a
	// 0x13-byte const_iterator(const iterator &), where they are inlined). The client emits
	// Has, Get and Remove of a type together and before the value map's members: they are first
	// named in one function body, co_data.h's Remove (so Remove is compiled before the bucket
	// vector's _Destroy, which keeps the erased name's dead stores and its EH state store).
	// The per-type access (made on request, deleted on removal) is co_data.h's, since its T
	// must be named (VC6 can't call a member template with an explicit argument).


	// The type's map, 0 when no value of the type is bound. 0x7A1050 (radar) and the next four: byte-exact
	// (the name in a local and its implicit conversion: the client takes its length before the string's zero stores)
	template<class T>
	std::hash_map<KEY, T *, pointer_hash> *Get_Value_Map(const DataBinderType<T> &) const  // NAME 2: what it does
	{
		const char *name = typeid(T *).name();
		TypeMapType::const_iterator it = Types.find(name);
		if (it == Types.end()) {
			return(0);
		}
		return((std::hash_map<KEY, T *, pointer_hash> *)(*it).second);
	}

	// Has 0x79F860 (radar) and the next four: byte-exact
	template<class T>
	bool Has(const KEY &key, const DataBinderType<T> &type) const  // NAME 2: what it does
	{
		std::hash_map<KEY, T *, pointer_hash> *value_map = Get_Value_Map(type);  // NAME 2 builder
		if (value_map == 0) {
			return(false);
		}
		std::hash_map<KEY, T *, pointer_hash>::const_iterator it = value_map->find(key);  // NAME 2 builder
		return(it != value_map->end());
	}

	template<class T>
	T *const &Get(const KEY &key, const DataBinderType<T> &type) const  // NAME 2: what it does
	{
		std::hash_map<KEY, T *, pointer_hash> *value_map = Get_Value_Map(type);  // NAME 5 assert: the G_ASSERT's 'value_map' (0xB9E750)

		G_ASSERT(value_map);
		std::hash_map<KEY, T *, pointer_hash>::const_iterator it = value_map->find(key);  // NAME 5 assert: the G_ASSERT's 'it != value_map->end()' (0xB9E734)
		G_ASSERT(it != value_map->end());
		return((*it).second);
	}

	// Binds data to key. The dead size() read is not the client's: it keeps the value map's pair
	// constructor 0x7A0A80 out of line in co_data.h's Get, as the client has it
	template<class T>
	void Bind(const KEY &key, T *data)  // NAME 2: what it does
	{
		std::hash_map<KEY, T *, pointer_hash> *value_map = Make_Value_Map(DataBinderType<T>());  // NAME 2 builder
		(*value_map)[key] = data;
		Types.size();	// device (D302): dead-read x1, holds 0x79E300 0x79E8B0 0x79EC90 0x79F070 0x79F450 (without it: frame 0x4C, the Has part's first const_iterator conversion inlines)
	}

	// The type's map, made when the type has none (inline in co_data.h's Get: the client takes the name once).
	// The found map has its own variable: VC6 gives esi to the heavier of the name and the map (references
	// weighted by their block), and one variable for both the found and the made map outweighs the name, which
	// the client has in esi (0x79E52E) with the map in edi
	template<class T>
	std::hash_map<KEY, T *, pointer_hash> *Make_Value_Map(const DataBinderType<T> &)  // NAME 2: what it does
	{
		const char *name = typeid(T *).name();
		std::hash_map<KEY, T *, pointer_hash> *found = (std::hash_map<KEY, T *, pointer_hash> *)Types[name];  // NAME 2 builder
		std::hash_map<KEY, T *, pointer_hash> *value_map;  // NAME 2 builder
		if (found == 0) {
			value_map = new std::hash_map<KEY, T *, pointer_hash>;
			Types[name] = value_map;
		} else {
			value_map = found;
		}
		return(value_map);
	}

	// Unbinds the value bound to key (the caller deletes it); the type's map goes with its last value
	template<class T>
	void Remove(const KEY &key, const DataBinderType<T> &type)  // NAME 2: what it does
	{
		std::hash_map<KEY, T *, pointer_hash> *value_map = Get_Value_Map(type);  // NAME 2 builder
		if (value_map != 0) {
			value_map->erase(key);
			if (value_map->size() == 0) {
				Types.erase(std::string(typeid(T *).name()));
				delete value_map;
			}
		}
	}

	template<class T>
	std::hash_map<KEY, T *, pointer_hash> *Get_Value_Map(const DataBinderType<T> &)  // NAME 2: what it does
	{
		const char *name = typeid(T *).name();
		TypeMapType::iterator it = Types.find(name);
		if (it == Types.end()) {
			return(0);
		}
		return((std::hash_map<KEY, T *, pointer_hash> *)(*it).second);
	}

private:
	TypeMapType Types;  // +0x00  // NAME 2: what it holds
};

#endif //__DATA_BINDER_H
