// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\auxdata\delta_template.h (the client's __FILE__
**	string, from the float field's Read 0x4A6DF0, line 110)
**
**	A leaf field holding one value of type T (the float field's vtable 0xAEAEB0 overrides slots 0,
**	1, 0x2C and 0x30 of DeltaItem's). Only what the delta files use so far: the constructor,
**	Set_Value, and the generic Write and Read (the float field's 0x4A6E60 and 0x4A6DF0, asserts on
**	the client's lines 91 and 110, D25). The client doesn't name the template (D24).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __DELTA_TEMPLATE_H
#define __DELTA_TEMPLATE_H
#include "..\kv_encoder.h"	// KVEncoderClass for Unknown_00's body (it includes delta.h first; line count kept: the asserts' __LINE__)
#include "delta.h"
#include "shared/duration.h"
#include "linearbu.h"
#include "..\g_assert.h"

template<class T> class DeltaTemplate : public DeltaItem  // NAME 5 thunk A: binary.md 5.11
{
public:
	// in class, as the client's objects show: an object numbers the types whose constructors it compiles (the
	// guard-less initialiser of the types reached while parsing, workflow.md 3.4); float's is inlined in 0x4A6110
	DeltaTemplate(const char *name, const T &value = T()) : DeltaItem(name), Value(value) { Unknown04 = TypeID; }  // NAME 2 builder [name 2, value 2]

	virtual void Add_Pairs(KVEncoderClass *visitor);					// +0x00 (float: 0x4A6C90)  // NAME 5 thunk probable [visitor 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
	virtual bool Read(LinearBuffer &buf, const DurationClass &base);	// +0x2C (float: 0x4A6DF0)
protected: virtual bool Write(LinearBuffer *buf) const; public:				// +0x30 (float: 0x4A6E60)  // NAME 5 thunk confirmed [buf 2]: protected, const, LinearBuffer * by the thunk order

	// stores the value and reports the change through On_Change (inlined in 0x4A6590)
	void Set_Value(const T &value)  // NAME 3 agree qwen+sonnet: describes what it does
	{
		if (Value != value) {
			Value = value;
			On_Change(this);
		}
	}
	const T &Get_Value() const { return(Value); }	// (inline; the time field's copy is out of line: 0x60ECD0, from ui_scan.cpp 0x60E6A0)  // NAME 2 builder: what it returns, as the time field's
	T Value;			// +0x84, or +0x88 for an 8-aligned T (MoneyType)  // NAME 3 agree qwen+sonnet: describes what it does

	static int TypeID;	// the per-class global at +0x04 (float: 0xC416F0, time: 0xBE3AA4)  // NAME 2 builder; was UnknownGlobal: the class's type number from Delta_Type_Counter (delta.h)
};

// TypeID is defined (and numbered at start-up) in delta_numbering.h, by the objects that include it

// The time field: a whole-class specialisation (the interpolator's constructor 0x4A6110 calls its constructor
// 0x4A8150 out of line where it inlines the float fields'; delta_time.cpp's object holds its members and global)
template<> class DeltaTemplate<DurationClass> : public DeltaItem  // NAME 5 thunk A: binary.md 5.11
{
public:
	DeltaTemplate(const char *name, const DurationClass &value = DurationClass());	// 0x4A8150

	virtual void Add_Pairs(KVEncoderClass *visitor);					// +0x00  // NAME 5 thunk probable [visitor 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
	virtual bool Read(LinearBuffer &buf, const DurationClass &base);	// +0x2C 0x4A81D0
protected: virtual bool Write(LinearBuffer *buf) const; public:				// +0x30 0x4A8270  // NAME 5 thunk confirmed [buf 2]: protected, const, LinearBuffer * by the thunk order

	void Set_Value(const DurationClass &value)  // NAME 3 agree qwen+sonnet: describes what it does
	{
		if (Value != value) {
			Value = value;
			On_Change(this);
		}
	}

	const DurationClass &Get_Value() const;	// out of line in ui_scan.cpp 0x60E6A0 (0x60ECD0)  // NAME 3 agree qwen+sonnet: describes what it does
	DurationClass Value;	// +0x88 (8-aligned)  // NAME 3 agree qwen+sonnet: describes what it does

	static int TypeID;	// 0xBE3AA4  // NAME 2 builder; was UnknownGlobal: the class's type number from Delta_Type_Counter (delta.h)
};

// (the lines down to Write hold code of the client's header not rebuilt yet: its asserts are on
// lines 91 and 110)
inline const DurationClass &DeltaTemplate<DurationClass>::Get_Value() const { return Value; }  // NAME 3 agree qwen+sonnet: describes what it does






template<class T> bool DeltaTemplate<T>::Write(LinearBuffer *buf) const  // NAME 5 thunk confirmed [buf 2]: protected, const, LinearBuffer * by the thunk order
{
	if (buf->Write(&Value, sizeof(Value)) != sizeof(Value)) {
		G_ASSERT(0);
		return false;
	}
	return true;
}










template<class T> bool DeltaTemplate<T>::Read(LinearBuffer &buf, const DurationClass &)  // NAME 2 builder: DeltaItem's Read (thunk order not testable)
{
	T value;
	if (buf.Read(&value, sizeof(value)) != sizeof(value)) {
		G_ASSERT(0);
		return false;
	}
	Value = value;
	return true;
}

// The field's value for the encoder (float: vtable 0xAEAF1C)
template<class T> class KVDeltaAccessorClass : public KVAccessorClass<T>  // NAME 5 thunk confirmed; was DeltaValueAccessorClass: 92 slots land (??1 / ??_G / ??_E / Clone / Set of every T)
{
public:
	KVDeltaAccessorClass(DeltaTemplate<T> *owner) : Owner(owner) {}  // NAME 2 builder [owner 2]
	virtual const T &Get() const { return Owner->Value; }							// float: 0x4A6EE0
	virtual void Set(const T &value) { Owner->Set_Value(value); }			// float: 0x4A6F00
	virtual KVAccessorClass<T> *Clone() const { return new KVDeltaAccessorClass<T>(Owner); }	// float: 0x4A6F40

	DeltaTemplate<T> *Owner;		// +0x04  // NAME 3 agree qwen+sonnet: describes what it does
};

template<class T> void DeltaTemplate<T>::Add_Pairs(KVEncoderClass *visitor)  // NAME 5 thunk probable [visitor 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
{
	visitor->Add_Accessor(EncoderMask, Name.Get_String(), new KVDeltaAccessorClass<T>(this));
}

#endif //__DELTA_TEMPLATE_H
