// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: ..\shared/kv_acc_array.h (the asserts' __FILE__, relative as E&B's headers are)
**
**	A string accessor over an array of floats (KVStringAccessorClass, kv_pair_string.h): the values as
**	one text, separated by Separator, for KVEncoderBaseClass::Add_String: avatar_desc.cpp's
**	body and head weights (0x4C3110-0x4C3BE0; a plain class, notes below). The asserts sit on the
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
class KVArrayAccessorClass : public KVStringAccessorClass  // NAME 2 d24: by convention (D24) from kv_acc_array.h
{
public:
	KVArrayAccessorClass(float *array, unsigned int capacity, char separator) :	// NAME 2 builder [array 2, capacity 2, separator 2]: the array, its length, the text's separator
		Array(array), Capacity(capacity), Separator(separator), Text("")
	{
	}
	virtual const char *Get() const;								// +0x04 0x4C32D0  // NAME 2 builder: the array as text
	virtual void Set(const char *value);							// +0x08 0x4C34D0  // NAME 2 builder [value 2]: the array from text (the base's slot)
	virtual KVStringAccessorClass *Clone() const { return new KVArrayAccessorClass(Array, Capacity, Separator); }	// +0x0C 0x4C37E0  // NAME 2 builder

	float *Array;								// +0x04  // NAME 3 agree qwen+sonnet: what it holds
	unsigned int Capacity;				// +0x08  // NAME 5: the FAIL_IF 'index >= Capacity'
	char Separator;						// +0x0C  // NAME 5: the assert 'strchr(buffer, Separator) == 0'
	mutable std::string Text;			// +0x10 what Get returns  // NAME 2: what it holds
};

// The accessor for an array (0x4C3110 for float: avatar_desc.cpp's weights; a function template, notes below)
template <class T> KVStringAccessorClass *Make_Array_Accessor(T *array, unsigned int capacity, char separator)  // NAME 2 builder [array 2, capacity 2, separator 2]: what it does
{
	return new KVArrayAccessorClass(array, capacity, separator);
}




// 0x4C34D0 (npos read from memory: a plain class's members are bound before xstring's npos value is known, notes below)
inline void KVArrayAccessorClass::Set(const char *value)	// NAME 2 builder [value 2]: as declared
{
	Text = value;
	for (unsigned int i = 0; i < Capacity; i++) {
		Array[i] = 0;
	}
	if (Text.length() != 0) {
		unsigned int start = 0;
		std::string::size_type end = Text.find(Separator);
		unsigned int index = 0;
		while (end != std::string::npos) {
			FAIL_IF(index >= Capacity) return;
			std::string token = Text.substr(start, end - start);
			float item;	// NAME 2 builder: the converted token


			bool converted = String_To_Value(token.c_str(), &item);
			G_ASSERT(converted);
			start = end + 1;
			Array[index] = item;
			index++;
			end = Text.find(Separator, start);
		}
	}
}




// 0x4C32D0
inline const char *KVArrayAccessorClass::Get() const
{
	Text = "";
	unsigned long i = 0;  // NAME 2 builder [i]: the array index
	if (Capacity > 0) {
		for (;;) {
			char buffer[128];  // NAME 5 [buffer]: the strchr assert
			Text += Value_To_String(buffer, sizeof(buffer), Array[i]);
			G_ASSERT(strchr(buffer, Separator) == 0);
			char sep;  // NAME 2 builder [sep]: the byte copied before growing Text
			std::char_traits<char>::assign(sep, Separator);
			Text += sep;
			const std::pair<size_t, size_t> progress = std::make_pair(++i, Capacity);  // NAME 2 builder [progress]: next index and array length after the append
			if (progress.first >= progress.second) break;
		}
	}
	return Text.c_str();
}

#endif //__KV_ACC_ARRAY_H

/*
**	Reconstruction notes
**
**	Set clears the array, then converts each separated token (std::string::substr out of line,
**	0x4C39B0); the last token needs a trailing separator, which Get always writes. Make_Array_Accessor
**	is called out of line by the visitor (0x4BFED0).
**
**	A plain class, not a template over the value type (run 2026-12-02, N1): the client's Get and Set read
**	std::string::npos from memory (0xAE70A8) at every inlined append / find. VC6 folds npos to -1 only in
**	std::string members first instantiated in the end-of-unit template pass, after npos's own definition;
**	a template KVArrayAccessorClass<T> puts append(n, c) and find(c, pos) there (folded), a plain class's
**	members are bound in the normal pass (read from memory, as the client). A probe instantiating
**	append(n, c) from an ordinary function above showed the same switch.
**
**	Make_Array_Accessor is a function template (run 2026-12-09, FOB; VC6 mangles its instance as a plain
**	function): the client emits it and the class's virtuals (Get, Set, Clone, substr, the destructors,
**	0x4C3110-0x4C3BE0) among the template instances behind Convert_Names, where an instance first
**	references the vtable; a plain inline puts them after the visitor, its first caller. The class stays
**	plain, so Get and Set still read npos from memory.
*/
