// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\auxdata\delta_array.h (the client's __FILE__
**	string '..\shared/auxdata/delta_array.h', from the float array's constructor 0x703550, line 71, and Get_Value's
**	'index < Items.size()' on line 93, inlined in inv_data_peek.cpp's 0x68AB80)
**
**	A compound of count leaf fields DeltaTemplate<T>, named "0", "1", ... (sprintf "%d",
**	0xB71A6C), each made with the array's value (M1.3). The float array's vtable is 0xB00C20 (its
**	global 0xC415DC), the 20-byte one's 0xB00BC4. The client doesn't name the template (D24).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __DELTA_ARRAY_H
#define __DELTA_ARRAY_H

#include <stdio.h>
#include "delta_template.h"
#include "..\g_assert.h"

template<class T> class DeltaArray : public DeltaContainer  // NAME 5 thunk A: binary.md 5.11
{
public:
	DeltaArray(const char *name, int count, const T &value = T());  // NAME 5 thunk A [name 2, count 2, value 2]
	~DeltaArray();  // NAME 5 thunk A

	const T &Get_Value(unsigned int index) const;	// (inline: inv_data_peek.cpp 0x68AB80)  // NAME 2 builder [index 2]: describes what it does
	// the field itself, unchecked (inline, for its Is_Changed(): co.cpp 0x6FD310, inv_data_peek.cpp 0x68AB80): 0x6FD310 reaches the field's class through it, where co's object has DeltaTemplate<ProjectedDecalClass>'s members 0x7054C0-0x705710
	const DeltaTemplate<T> *Get_Item(unsigned int index) const { return((DeltaTemplate<T> *)Items[index]); }	// NAME 2 builder [index 2]: describes what it does
	static int TypeID;	// the per-class global at +0x04 (float: 0xC415DC)  // NAME 2 builder; was UnknownGlobal: the class's type number from Delta_Type_Counter (delta.h)
};

// TypeID: defined in delta_numbering.h

// (the lines down to the constructor's assert hold code of the client's header not rebuilt yet:
// the assert is on line 71)

template<class T> DeltaArray<T>::~DeltaArray()  // NAME 5 thunk A
{
	for (unsigned int i = 0; i < Items.size(); i++) {	// NAME 1 neutral: a filler name
		delete Items[i];
	}
}











template<class T> DeltaArray<T>::DeltaArray(const char *name, int count, const T &value) :	// NAME 5 thunk A [name 2, count 2, value 2]
	DeltaContainer(name)
{
	Unknown04 = TypeID;
	char item_name[256];
	int i = 0;
	if (count > 0) {
		do {
			sprintf(item_name, "%d", i);
			DeltaTemplate<T> *item = new DeltaTemplate<T>(item_name, value);  // NAME 2 builder
			if (item == 0) {
				G_ASSERT(item);
				break;
			}
			Add_Child(item);
		} while (++i < count);
	}
}












template<class T> inline const T &DeltaArray<T>::Get_Value(unsigned int index) const  // NAME 2 builder [index 2]
{

	G_ASSERT(index < Items.size());
	return(((DeltaTemplate<T> *)Items[index])->Value);
}


#endif //__DELTA_ARRAY_H
