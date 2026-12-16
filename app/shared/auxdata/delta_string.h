// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\auxdata\delta_string.h (name assumed from
**	delta_string.cpp; no assert names it)
**
**	A leaf field holding a heap string (strdup/free). Not a DeltaTemplate: its vtable 0xAEB0E4
**	overrides slots 0, 4, 0x2C and 0x30 of DeltaItem's with delta_string.cpp's code. The client
**	doesn't name the classes (D24).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __DELTA_STRING_H  // NAME 2 d24 [delta_string.h]: header name assumed from the client's delta_string.cpp
#define __DELTA_STRING_H

#include "delta.h"
#include "..\kv_encoder.h"
#include "..\kv_pair_string.h"

// vtable 0xAEB0E4, size 0x88
class DeltaString : public DeltaItem  // NAME 5 thunk confirmed
{
public:
	DeltaString(const char *name, const char *string = "");			// 0x4A78F0 (the default: DeltaItemVector<DeltaString>, 0x701B60)  // NAME 2 builder [name 2, string 2]
	virtual ~DeltaString();														// +0x04 0x4A79E0
	virtual void Add_Pairs(KVEncoderClass *visitor);					// +0x00 0x4A7E60  // NAME 5 thunk probable [visitor 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
	virtual bool Read(LinearBuffer &buf, const DurationClass &base);	// +0x2C 0x4A7CA0
protected: virtual bool Write(LinearBuffer *buf) const; public:									// +0x30 0x4A7BB0  // NAME 5 thunk confirmed [buf 2]: protected, const, LinearBuffer * by the thunk order

	void Assign(const char *s);														// 0x4A7A10  // NAME 2: describes what it does
	void Set(const char *s);															// 0x4A7AA0 (Assign if it differs)  // NAME 2: describes what it does
	DeltaString &operator=(const DeltaString &that);				// 0x4A7DC0
	const char *Get() const { return String; }  // NAME 2: describes what it does

	char *String;						// +0x84 (the asserts' name)

	static int TypeID;		// the per-class global at +0x04 (0xBE3A9C)  // NAME 2 builder; was UnknownGlobal: the class's type number from Delta_Type_Counter (delta.h)
};

#endif //__DELTA_STRING_H
