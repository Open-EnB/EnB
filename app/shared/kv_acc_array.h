// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: ..\shared/kv_acc_array.h (the asserts' __FILE__, relative as E&B's headers are)
**
**	A string accessor over an array of floats (KVStringAccessorClass, kv_pair_string.h): the values as
**	one text, separated by Separator, for KVEncoderBaseClass::Add_String: avatar_desc.cpp's
**	body and head weights (0x4C3110-0x4C3BE0; a class template, notes below). The asserts sit on the
**	client's lines 66, 72 and 93 (D25); notes at the end of the file.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __KV_ACC_ARRAY_H  // NAME 5 [kv_acc_array.h]: the asserts' __FILE__
#define __KV_ACC_ARRAY_H

#include "kv_pair_string.h"
#include "g_assert.h"
#include "strconv_lib.h"
#include <string>
#include <string.h>

// vtable 0xAEBA6C (float), 0x20 bytes
template <class T> class KVArrayAccessor : public KVStringAccessorClass  // NAME 5 thunk confirmed: Get, Set and Clone's slots land; was KVArrayAccessorClass
{
public:
	KVArrayAccessor(T *array, unsigned int capacity, char separator) :	// NAME 2 builder [array 2, capacity 2, separator 2]: the array, its length, the text's separator
		Array(array), Capacity(capacity), Separator(separator), Text("")
	{
	}

	virtual const char *Get() const	// +0x04 0x4C32D0  // NAME 5 thunk confirmed: the array as text
	{
		Text = "";
		for (unsigned int i = 0; i < Capacity; i++) {  // NAME 2 builder: the array index
			Append_Value(i);
		}
		return Text.c_str();
	}











	virtual void Set(const char *value)	// +0x08 0x4C34D0  // NAME 5 thunk confirmed [value 2]: the array from text (the base's slot)
	{
		Text = value;
		for (unsigned int i = 0; i < Capacity; i++) {  // NAME 2 builder: the array index
			Array[i] = 0;
		}
		if (Text.length() != 0) {
			unsigned int start = 0;  // NAME 2 builder: where the token starts
			std::string::size_type end = Text.find(Separator);  // NAME 2 builder: where the token ends
			unsigned int index = 0;  // NAME 5 [index]: the FAIL_IF 'index >= Capacity'
			while (end != std::string::npos) {
				FAIL_IF(index >= Capacity) return;
				std::string token = Text.substr(start, end - start);  // NAME 2 builder: one value's text
				T item;	// NAME 2 builder: the converted token


				bool converted = String_To_Value(token.c_str(), &item);  // NAME 5 [converted]: the assert
				G_ASSERT(converted);
				start = end + 1;
				Array[index] = item;
				index++;
				end = Text.find(Separator, start);
			}
		}
	}
	virtual KVStringAccessorClass *Clone() const { return new KVArrayAccessor<T>(Array, Capacity, Separator); }	// +0x0C 0x4C37E0  // NAME 5 thunk confirmed

	char Get_Separator() const { return Separator; }	// NAME 2 builder: returns Separator

private:




	void Append_Value(unsigned int index) const	// NAME 2 builder [index 2]: one value and its separator added to Text (inlined into Get)
	{
		char buffer[128];  // NAME 5 [buffer]: the strchr assert
		Text += Value_To_String(buffer, sizeof(buffer), Array[index]);
		G_ASSERT(strchr(buffer, Separator) == 0);
		Text += Get_Separator();
	}

	T *Array;								// +0x04  // NAME 3 agree qwen+sonnet: what it holds
	unsigned int Capacity;				// +0x08  // NAME 5: the FAIL_IF 'index >= Capacity'
	char Separator;						// +0x0C  // NAME 5: the assert 'strchr(buffer, Separator) == 0'
	mutable std::string Text;			// +0x10 what Get returns  // NAME 2: what it holds
};

// The accessor for an array (0x4C3110 for float: avatar_desc.cpp's weights)
template <class T> KVArrayAccessor<T> *Create_Array_Accessor(T *array, unsigned int capacity, char separator)  // NAME 5 thunk probable [array 2, capacity 2, separator 2]; was Make_Array_Accessor
{
	return new KVArrayAccessor<T>(array, capacity, separator);
}

#endif //__KV_ACC_ARRAY_H

/*
**	Reconstruction notes
**
**	Set clears the array, then converts each separated token (std::string::substr out of line,
**	0x4C39B0); the last token needs a trailing separator, which Get always writes. Make_Array_Accessor
**	is called out of line by the visitor (0x4BFED0).
**
**	The form (run 2026-12-22, about 2,700 variants through emitorder.py) is the one that meets these facts of the client:
**	 * the thunk order takes the names KVArrayAccessor<float> (Get, Set and Clone, three slots) and Create_Array_Accessor
**	   returning KVArrayAccessor<float> *; with KVArrayAccessorClass every slot misses;
**	 * the functions' order is Create_Array_Accessor, Get, Set, Clone, substr, ??_G, the destructor, then
**	   KVTemplatePairClass<int>'s: a class template with all its bodies inside the class. The return type completes the
**	   class where the call deduces the function template; returning KVStringAccessorClass * the bodies are parsed a wave
**	   later, behind KVTemplatePairClass<int>'s, and std::string::npos is folded to -1 (the client reads 0xAE70A8);
**	 * Get is declared ahead of Set (the functions and the literals from 0xB7441C), yet its strchr assert is on line 93, behind
**	   Set's 66 and 72: the assert stands in a later member that Get inlines (Append_Value);
**	 * the separator is copied to a byte of the stack before Text grows, and the first append's _Eos is out of line:
**	   Append_Value and Get_Separator give both, without a budget device.
*/
