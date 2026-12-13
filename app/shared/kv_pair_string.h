// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\kv_pair_string.h (name assumed from
**	kv_pair_string.cpp; no assert names it)
**
**	A pair whose value is a string reached through an accessor (the constructor's assert:
**	"key && accessor"). Only what kv_encoder_base.cpp and the Delta fields use so far. The client
**	doesn't name the classes (D24).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __KV_PAIR_STRING_H  // NAME 2 d24 [kv_pair_string.h]: header name assumed from the client's kv_pair_string.cpp
#define __KV_PAIR_STRING_H

#include "kv_pair.h"

#include "string_value.h"	// KVStringAccessorClass

// vtable 0xAEB810, size 0x14
class KVStringPairClass : public KVPairClass  // NAME 5 thunk confirmed
{
public:
	KVStringPairClass(const char *key, KVStringAccessorClass *accessor, bool even = true, bool odd = true);	// 0x4B7FC0  // NAME 2 builder [key 2, accessor 2, even 2, odd 2]
	private: KVStringPairClass(const KVStringPairClass &that); public:							// 0x4B8170 (line 44)  // NAME 5 thunk confirmed [that 2]
	virtual ~KVStringPairClass();													// +0x00 0x4B80E0 (deleting 0x4B80B0)
	virtual KVPairClass *Clone() const;											// +0x04 0x4B8250
	virtual const char *Get_Type() const { return "char *"; }									// +0x08 0x4B8090  // NAME 5 thunk confirmed; was Get_Type_Name
	virtual char *Get_Value(char *buf, int size) const;				// +0x0C 0x4B8360  // NAME 5 thunk probable [buf 1, size 2] ; was Get_Value_String
	virtual bool Set_Value(const char *text);							// +0x10 0x4B83A0	// NAME 5 thunk probable; was Set_Value_String
	virtual bool Is_Changed() const;												// +0x14 0x4B83D0
	virtual void Update();													// +0x18 0x4B8450  // NAME 5 thunk confirmed; was Update_Saved

	KVStringAccessorClass *Accessor;		// +0x0C  // NAME 5 assert: kv_pair_string.cpp l.44
	char *Unknown10;					// +0x10 the saved value (strdup)
};

#endif //__KV_PAIR_STRING_H
