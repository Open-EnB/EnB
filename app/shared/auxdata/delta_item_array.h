// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\auxdata\delta_item_array.h (the client's __FILE__
**	string '..\shared/auxdata/delta_item_array.h', from 0x701D70, line 60)
**
**	A compound of count compound fields T(name), named "0", "1", ... (M1.3): the item arrays
**	(Cargo, Equipped: vtable 0xB00F54, global 0xC41624, elements 0xB0111C). The client doesn't name
**	the template (D24). The loop: a do-while behind a count test (`jae exit; jmp top`, 0x6F9ED0).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __DELTA_ITEM_ARRAY_H
#define __DELTA_ITEM_ARRAY_H

#include <stdio.h>
#include "delta.h"
#include "..\g_assert.h"

template<class T> class DeltaItemVector : public DeltaContainer  // NAME 5 thunk A: binary.md 5.11
{
public:
	DeltaItemVector(const char *name, unsigned int count);  // NAME 5 thunk confirmed [name 2, count 2]
	~DeltaItemVector();  // NAME 5 thunk confirmed
	T *Get_Item(int index) const { return((T *)Items[index]); }	// (inline) the index-th item, typed; measured, not attested (an inline-only member has no thunk slot): GroupInterface 0x596770 reads the group's five members through one inline level over the element read (in place: six inline decisions wrong, res 174; an int index, unsigned res 113); identical code at the 12 exact functions measured through it, ui_faction 0x58DC20 154 -> 68  // device (D302): inline-helper, holds 0x596770 0x598920  // NAME 2 builder [index 2]: what it returns

	static int TypeID;	// the per-class global at +0x04 (0xB00F54's: 0xC41624)  // NAME 2 builder; was UnknownGlobal: the class's type number from Delta_Type_Counter (delta.h)
};

// TypeID: defined in delta_numbering.h

// (the lines down to the constructor's assert hold code of the client's header not rebuilt yet:
// the assert is on line 60)

template<class T> DeltaItemVector<T>::~DeltaItemVector()  // NAME 5 thunk confirmed
{
	for (unsigned int i = 0; i < Items.size(); i++) {	// NAME 1 neutral: a filler name
		delete Items[i];
	}
}



template<class T> DeltaItemVector<T>::DeltaItemVector(const char *name, unsigned int count) :	// NAME 3 agree qwen+sonnet [name 2, count 2]
	DeltaContainer(name)
{
	Unknown04 = TypeID;
	char item_name[256];
	unsigned int i = 0;
	if (count > 0) {
		do {
			sprintf(item_name, "%d", i);
			T *item = new T(item_name);
			if (item == 0) {
				G_ASSERT(item);
				break;
			}
			Add_Child(item);
		} while (++i < count);
	}
}

// An item array with a vtable and per-class global of its own (the Buff's Elements 0xB01EBC, Ship's BuffArray
// 0xB00B0C): the client builds the base, then stores the two (0x707292, 0x6F73DA). A template: the client
// numbers its globals (0xC416A4, 0xC41600) as template statics, at an object's end (ui_buff 0x561CB0, co
// 0x707A20), and the bases' (0xC41694, 0xC41570) a round later (0x561D00, 0x709B80). Placement interim (D137).
template<class T> class DeltaDerivedItemArrayClass : public DeltaItemVector<T>	// NAME 1: neutral (no client name)
{
public:
	DeltaDerivedItemArrayClass(const char *name, unsigned int count);
	~DeltaDerivedItemArrayClass();	// user-declared: Ship's destructor stores 0xB00B0C first (0x6F8EA9)  // NAME 1: the class's (neutral)

	static int TypeID;	// the per-class global at +0x04 (delta_numbering.h)  // NAME 2 builder; was UnknownGlobal: the class's type number from Delta_Type_Counter (delta.h)
};

template<class T> DeltaDerivedItemArrayClass<T>::DeltaDerivedItemArrayClass(const char *name, unsigned int count) :
	DeltaItemVector<T>(name, count)
{
	Unknown04 = TypeID;
}

template<class T> DeltaDerivedItemArrayClass<T>::~DeltaDerivedItemArrayClass()	// NAME 1: the class's (neutral)
{
}

#endif //__DELTA_ITEM_ARRAY_H
