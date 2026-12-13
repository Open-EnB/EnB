// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\gadget_list_manager.h (name assumed from gadget_list_manager.cpp,
**	whose __FILE__ is 'e:\build\beta\G\app\Client\gadget_list_manager.cpp'; the client holds no string of this header)
**
**	The gadgets of a view (UIViewClass +0x2C; SpaceClientClass +0x1278's for the packets): one list per interface, kept
**	sorted by the gadgets' +0x0C, in GroupLists between the first and the last sort group's (constructor 0x6611B0,
**	destructor 0x661430, 0x4C bytes), and the iterator over them (0x0C bytes, 0x661D20-0x661E80).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __GADGET_LIST_MANAGER_H  // NAME 2 d24 [gadget_list_manager.h]: header name assumed from the client's gadget_list_manager.cpp
#define __GADGET_LIST_MANAGER_H

#include <list>
#include <vector>
#include <string>	// std::string with its streams (hash_map.h brings only <xstring>): ctype<unsigned short>::id's initialiser, which the client's objects including this header have
#include <hash_map.h>

class GadgetClass;
class InterfaceMemberClass;

typedef std::list<GadgetClass *> GadgetListType;  // NAME 1: neutral (D10)

__STL_BEGIN_NAMESPACE
__STL_TEMPLATE_NULL struct hash<InterfaceMemberClass *> {  // the key's address (as co_data.h's)  // NAME 2 builder
	size_t operator()(InterfaceMemberClass *iface) const { return((size_t)iface); }  // NAME 3 agree qwen+sonnet [iface 2]
};
__STL_END_NAMESPACE

class GadgetListManager  // NAME 5 thunk confirmed; was GadgetListManagerClass
{
public:
	GadgetListManager();											// 0x6611B0  // NAME 1 neutral
	~GadgetListManager();											// 0x661430 (G_ASSERT 'GroupLists.empty()')  // NAME 1 neutral

	bool Has_Gadgets(InterfaceMemberClass *iface);							// 0x661610 (gadget.cpp's input: the interface's list to the front of the groups)  // NAME 3 agree qwen+sonnet [iface 3 agree]; was Unknown_661610: neutral
	void Add_Gadget(GadgetClass *gadget);							// 0x661700 (FAIL_IF '!list', '(*it) == gadget': put in, by +0x0C)  // NAME 5 thunk probable [gadget 3 agree]; was Unknown_661700
	void Remove_Gadget(GadgetClass *gadget);							// 0x6617E0 (FAIL_IF '!list', G_ASSERT 'size != list->size()': taken out)  // NAME 5 thunk probable [gadget 3 agree]; was Unknown_6617E0
	GadgetClass *Find_Gadget(const char *name);						// 0x661940 (FAIL_IF '!name': by the gadget's +0x24; cpacket.cpp)  // NAME 5 thunk probable [name 2 builder]; was Find_Gadget_By_Name
	GadgetClass *Unknown_661AA0(bool shown, bool flag);					// 0x661AA0 (FAIL_IF '!gadget': the first of +0x3C under the pointer)  // NAME 1 neutral [shown 1, flag 1]
	void Add_Group_List(GadgetListType *list);							// 0x661B40 (a list into GroupLists, after the first)  // NAME 3 agree qwen+sonnet [list 1 neutral]; was Unknown_661B40: neutral
	private: GadgetListType *Get_Gadget_Group(GadgetClass *gadget, bool add); public:		// 0x661BB0 (FAIL_IF '!gadget', G_ASSERT 'add': the gadget's list)  // NAME 5 thunk probable [add 2 builder, gadget 3 agree]; was Get_Gadget_List
	std::list<GadgetListType *>::iterator Unknown_661CE0();				// 0x661CE0 (GroupLists.begin())  // NAME 1 neutral
	std::list<GadgetListType *>::iterator Unknown_661D00();				// 0x661D00 (GroupLists.end())  // NAME 1 neutral

	std::list<GadgetListType *> GroupLists;								// +0x00 (G_ASSERT 'GroupLists.empty()')  // NAME 5 assert: gadget_list_manager.cpp l.55
	std::hash_map<InterfaceMemberClass *, GadgetListType> Unknown0C;				// +0x0C (by the gadgets' interface, +0x08; 100 buckets)  // NAME 2 builder
	GadgetListType Unknown24;											// +0x24 (the first sort group's)
	GadgetListType Unknown30;											// +0x30 (the last sort group's)
	std::vector<GadgetClass *> GadgetsUnderPointer;								// +0x3C (gadget.cpp's input: the gadgets under the pointer)	// NAME 3 agree qwen+sonnet; was Unknown3C
};

// What walks a manager's gadgets, list by list (0x0C bytes)
class GadgetListIteratorClass  // NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	GadgetListIteratorClass(GadgetListManager *manager);			// 0x661D20 (FAIL_IF '!Manager')  // NAME 3 agree qwen+sonnet [manager 3 agree]: the member's
	GadgetListIteratorClass(const GadgetListIteratorClass &);			// 0x661D70 (copy ctor; or operator=, same 25B bytes, 0 callers)	// NAME 3 agree qwen+sonnet [other]
	~GadgetListIteratorClass() {}										// (empty: 0x661940 keeps an unwind state for it)
	bool Next_List(bool first);									// 0x661DA0 (to the next list with gadgets)  // NAME 3 agree qwen+sonnet [first 3 agree]; was Unknown_661DA0: neutral
	GadgetListIteratorClass &operator ++();								// 0x661E10 (FAIL_IF '!Manager')
	GadgetClass *Get();													// 0x661E80 (FAIL_IF '!Manager')  // NAME 1: neutral (D10)

	GadgetListManager *Manager;									// +0x00 (the FAIL_IFs' '!Manager')  // NAME 5 assert: gadget_list_manager.cpp l.217
	std::list<GadgetListType *>::iterator ListIt;						// +0x04  // NAME 3 agree qwen+sonnet: neutral (D10)
	GadgetListType::iterator GadgetIt;									// +0x08  // NAME 3 agree qwen+sonnet: neutral (D10)
};

#endif // __GADGET_LIST_MANAGER_H
