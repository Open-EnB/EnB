// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\kv_pair.h (name assumed from kv_pair.cpp; no
**	assert names it)
**
**	One key/value pair of an encoder's list (kv_encoder_base.h): the key interned, two flags
**	(the encoder's two bit classes of the field's mask), and the value in the derived classes
**	(kv_pair_string.cpp: a string accessor). The client doesn't name the classes (D24).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __KV_PAIR_H  // NAME 2 d24 [kv_pair.h]: header name assumed from the client's kv_pair.cpp
#define __KV_PAIR_H

#include "auxdata\permstr.h"
#include "strconv_lib.h"

// vtable 0xAEB7EC (the destructor, then six pure slots), size 0x0C
class KVPairClass  // NAME 3 agree qwen+sonnet: (2 d24) / by convention (D24) from the client's file kv_pair.cpp
{
public:
	KVPairClass(const char *key, bool even, bool odd);						// 0x4B7EB0	// NAME 3 agree qwen+sonnet
	virtual ~KVPairClass();															// +0x00 0x4B7F50 (deleting 0x4B7F20)
	// The slots' purposes from the string and float pairs (kv_pair_string.cpp; the float pair's
	// 0x4484C0-0x448610); the names are descriptive guesses (D10).
	virtual KVPairClass *Clone() const = 0;									// +0x04 a copy (accessor cloned)  // NAME 5 thunk confirmed
	virtual const char *Get_Type() const = 0;							// +0x08 ("char *": 0x4B8090, "float")  // NAME 5 thunk confirmed; was Get_Type_Name: 29 of 30 KVTemplatePairClass slots and KVStringPairClass
	virtual char *Get_Value(char *buf, int size) const = 0;		// +0x0C the value as text, into buf  // NAME 5 thunk confirmed [buf 1, size 2]
	virtual bool Set_Value(const char *text) = 0;					// +0x10 parses text into the value	// NAME 5 thunk probable; was Set_Value_String: override of the slot the rows name (0x405FB0); descriptive name of the vtable slot (D57)
	virtual bool Is_Changed() const = 0;										// +0x14 the value differs from the saved one  // NAME 5 thunk confirmed
	virtual void Update() = 0;											// +0x18 saves the current value  // NAME 5 thunk confirmed; was Update_Saved: 28 of 30 KVTemplatePairClass slots and KVStringPairClass

	PermString Key;					// +0x04  // NAME 2 builder: after the assert's parameter key (kv_pair.cpp)
	bool Unknown08;					// +0x08 the encoder's even bits (KVEncoderBaseClass::Unknown_Test)
	bool Unknown09;					// +0x09 the odd bits

	// what Clone's copy reads them through (inline: the client passes each through a temporary, 0x4F71F0)
	bool Get_Even() const { return Unknown08; }	// NAME 3 agree qwen+sonnet; was Get_Unknown08: neutral (D10)
	bool Get_Odd() const { return Unknown09; }	// NAME 3 agree qwen+sonnet; was Get_Unknown09: neutral (D10)
};

#include "kv_accessor.h"	// KVAccessorClass<T>

// A pair holding a typed accessor and the value it had when the pair was made (float: vtable
// 0xAE7860, size 0x14; the constructor is inline)
template<class T> class KVTemplatePairClass : public KVPairClass  // NAME 5 thunk A: binary.md 5.11
{
public:
	KVTemplatePairClass(const char *key, KVAccessorClass<T> *accessor, bool even, bool odd) :  // NAME 5 thunk confirmed [key 2, accessor 2, even 2, odd 2]
		KVPairClass(key, even, odd),
		Accessor(accessor),
		Value(accessor->Get())
	{
	}
	// Clone's copy: the accessor cloned, the saved value kept (the time pair's 0x4A8770)
	KVTemplatePairClass(const KVTemplatePairClass<T> &that) :  // NAME 5 thunk confirmed [that 2]
		KVPairClass(that.Key.Get_String(), that.Get_Even(), that.Get_Odd()),
		Accessor(that.Accessor->Clone()),
		Value(that.Value)
	{
	}
	// The destructor and Clone ... Update in the class, Set_Value out of it: the client's objects emit each pair's
	// Clone, Get_Type, Get_Value, Is_Changed, Update, then every pair's ??_G and ~ side by side, then
	// every Set_Value (0x4A8770-0x4A8990; 0x4484C0-0x448B60 for two pairs; sclient's 0x759C10-0x75A200 for three, co's
	// 0x708DC0-0x7099A0): VC6 emits an out-of-class ~ with Set_Value instead (measured on sclient's and co's objects, IN)
	virtual ~KVTemplatePairClass() { delete Accessor; }  // NAME 5 thunk confirmed
	virtual KVPairClass *Clone() const  // NAME 5 thunk confirmed
	{
		return new KVTemplatePairClass<T>(*this);
	}
	virtual const char *Get_Type() const  // NAME 5 thunk confirmed; was Get_Type_Name
	{
		return Type_Name(Value);
	}
	virtual char *Get_Value(char *buf, int size) const  // NAME 5 thunk confirmed [buf 2, size 2]
	{
		const T &current = Accessor->Get();	// the money pair 0x4A7630 loads the value before buf / size  // NAME 2 builder [current 2]
		return Value_To_String(buf, size, current);
	}
	virtual bool Set_Value(const char *text);	// NAME 5 thunk probable; was Set_Value_String: override of the slot the rows name (0x405FB0)
	virtual bool Is_Changed() const  // NAME 5 thunk confirmed
	{
		return Value != Accessor->Get();
	}
	virtual void Update()  // NAME 5 thunk confirmed; was Update_Saved
	{
		Value = Accessor->Get();
	}

	KVAccessorClass<T> *Accessor;		// +0x0C  // NAME 3 agree qwen+sonnet: after the assert's parameter accessor (kv_pair.cpp)
	T Value;									// +0x10 the saved value  // NAME 2: describes what it does
};

// The out-of-class bodies (the time field's unsigned int pair in delta_time.cpp's object: ~ 0x4A8910,
// Set_Value 0x4A8990, vtable 0xAEB26C; the float pair's in a client object, 0x4488E0 / 0x448B10, vtable 0xAE7860)





template<class T> bool KVTemplatePairClass<T>::Set_Value(const char *text)  // NAME 5 thunk confirmed [text 2]
{
	T value;
	if (String_To_Value(text, &value)) {
		Accessor->Set(value);
		return true;
	}
	return false;
}

#endif //__KV_PAIR_H
