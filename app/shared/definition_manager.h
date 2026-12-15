// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\definition_manager.h (the client's __FILE__ of
**	its asserts, through ini_manager.cpp)
**
**	A reference-counting cache of named definitions: Acquire(name) creates a definition once
**	(the derived class's Create) and counts its users, Release(name) drops one; a definition no
**	longer used is destroyed (the derived class's Destroy) at once when Unknown08 is 1 or its own flag is
**	set, otherwise when the manager frees the unused ones (Free_Unused, the destructor). The
**	definitions are kept by name in an SGI hash_map (libs/sgistl, D87). The client names
**	Definitions, drc->RefCount and the iterators (ref_it, p) through its asserts.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __DEFINITION_MANAGER_H
#define __DEFINITION_MANAGER_H

#include <string>
#include <hash_map.h>
#include "..\..\wwlib\refcount.h"
#include "g_assert.h"

// One cached definition and its users (12 bytes)
template <class T>
struct DefinitionRefCount  // NAME 2 builder: from the client's 'drc->RefCount'
{
	DefinitionRefCount(T *definition) : Definition(definition), RefCount(0), Unknown08(false) {}

	T *Definition;			// +0x00  // NAME 2: what it holds
	int RefCount;			// +0x04
	bool Unknown08;		// +0x08: destroy as soon as it is unused  // NAME 1: neutral placeholder (D10)
};

// The cache (0x24 bytes; vtable slots: Delete_This, the destructor, Create, Destroy)
template <class T>
class DefinitionManagerClass : public RefCountClass  // NAME 3 agree qwen+sonnet: (2 d24) / by convention (D24) from the client's definition_manager.h
{
public:
	typedef std::hash_map<std::string, DefinitionRefCount<T> *> DefinitionMap;
	typedef DefinitionMap::iterator DefinitionIterator;	// NAME 2 builder: the iterator passed to Remove_Definition

	DefinitionManagerClass() : Unknown08(0) {}

	virtual T *Create_Definition(const std::string &name) = 0;	// NAME 5 thunk probable [name 2]; was Create: override of the slot the rows name (0x410F91)




















































	virtual void Delete_Definition(T *definition)								// NAME 2 [definition 2] : what it does
	{
		G_ASSERT(false);
	}
	virtual ~DefinitionManagerClass();  // NAME 2 builder
	T *Acquire(const std::string &name);							// NAME 2 [name 2]: what it does
	void Release(const std::string &name);							// NAME 2 [name 2]: what it does
	void Free_Unused();														// NAME 2: what it does
	void Remove_Definition(DefinitionIterator &it);								// NAME 3 agree qwen+sonnet [it 2]; was Remove: what it does
	int Unknown08;								// +0x08: 1 destroys a definition as soon as it is unused  // NAME 1: neutral placeholder (D10)
	DefinitionMap Definitions;					// +0x0C  // NAME 5 assert
};
// Defined behind the class, as the client's line numbers (105-212) and its order of the instances say
template <class T> DefinitionManagerClass<T>::~DefinitionManagerClass()  // NAME 2 builder
{
	Free_Unused();
	G_ASSERT(!Definitions.size());
}

template <class T> T *DefinitionManagerClass<T>::Acquire(const std::string &name)  // NAME 2 builder [name 2]
{
	DefinitionIterator find = Definitions.find(name);  // NAME 2 builder
	if (find == Definitions.end()) {
		T *definition = Create_Definition(name);  // NAME 2 builder
		if (definition == 0) {
			return 0;
		}
		DefinitionRefCount<T> *drc = new DefinitionRefCount<T>(definition);  // NAME 5 assert
		std::pair<DefinitionIterator, bool> p;  // NAME 5 assert
		p = Definitions.insert(DefinitionMap::value_type(name, drc));
		G_ASSERT(p.second);
		find = p.first;
	}
	(*find).second->RefCount++;
	return (*find).second->Definition;
}




template <class T> void DefinitionManagerClass<T>::Release(const std::string &name)  // NAME 2 builder [name 2]
{
	DefinitionIterator ref_it = Definitions.find(name);  // NAME 5 assert
	FAIL_IF(ref_it == Definitions.end()) return;
	DefinitionRefCount<T> *drc = (*ref_it).second;  // NAME 5 assert
	drc->RefCount--;
	if (drc->RefCount == 0 && (Unknown08 == 1 || drc->Unknown08)) {
		Remove_Definition(ref_it);
	}
}

template <class T> void DefinitionManagerClass<T>::Free_Unused()  // NAME 2 builder
{
	for (DefinitionIterator it = Definitions.begin(); it != Definitions.end(); ) {  // NAME 2 builder
		DefinitionRefCount<T> *drc = (*it).second; if (drc->RefCount == 0) {  // NAME 5 assert
			DefinitionIterator remove = it++;  // NAME 2 builder
			Remove_Definition(remove);
		} else {
			++it;
		}
	}
}












































template <class T> void DefinitionManagerClass<T>::Remove_Definition(DefinitionIterator &it)  // NAME 3 agree qwen+sonnet [it 2]
{
	DefinitionRefCount<T> *drc = (*it).second;  // NAME 5 assert
	FAIL_IF(drc->RefCount) return;
	if (drc->Definition) {
		Delete_Definition(drc->Definition);
		drc->Definition = 0;
	}
	delete drc;
	Definitions.erase(it);
}

#endif //__DEFINITION_MANAGER_H
