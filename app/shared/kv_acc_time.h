// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown (name PROVISIONAL, D137, as kv_acc_array.h): the time accessors of kv_acc.cpp, which
**	kv_time_adds.cpp's adds make.
*/
#ifndef __KV_ACC_TIME_H	// NAME 2 builder [kv_acc_time.h]: PROVISIONAL
#define __KV_ACC_TIME_H

#include "kv_accessor.h"

// A tick count (milliseconds of Get_Milliseconds) as wall-clock seconds (vtable 0xAEB39C, 0xC bytes)
class KVTickSecondsClass : public KVAccessorClass<unsigned int>	// NAME 3 agree qwen+sonnet; was KVTickSecondsAccessorClass: what it does
{
public:
	KVTickSecondsClass(unsigned int *value);						// 0x4B1160
	virtual const unsigned int &Get() const;											// 0x4B11E0  // NAME 5 thunk confirmed: KVAccessorClass<T>::Get, const
	virtual void Set(const unsigned int &value);								// 0x4B1270
	virtual KVAccessorClass<unsigned int> *Clone() const;	// 0x4B1300  // NAME 2 builder: copy accessor

	unsigned int *Value;		// +0x04  // NAME 2: what it holds
	mutable unsigned int Seconds;	// +0x08 Get's result (Get is const)  // NAME 2: what it holds
};

// A count of tenths of a second as wall-clock seconds (vtable 0xAEB3B0, 0xC bytes)
class KVTenthsSecondsClass : public KVAccessorClass<unsigned int>	// NAME 3 agree qwen+sonnet; was KVTenthsSecondsAccessorClass: what it does
{
public:
	KVTenthsSecondsClass(unsigned int *value);						// 0x4B1340
	virtual const unsigned int &Get() const;											// 0x4B13C0  // NAME 5 thunk confirmed: KVAccessorClass<T>::Get, const
	virtual void Set(const unsigned int &value);								// 0x4B14B0
	virtual KVAccessorClass<unsigned int> *Clone() const;	// 0x4B15A0  // NAME 2 builder: copy accessor

	unsigned int *Value;		// +0x04  // NAME 2: what it holds
	mutable unsigned int Seconds;	// +0x08 Get's result (Get is const)  // NAME 2: what it holds
};

// A count of tenths of a second as a span of seconds (vtable 0xAEB3C4, 0xC bytes)
class KVTickAccessor : public KVAccessorClass<unsigned int>	// NAME 5 thunk probable; was KVTenthsSpanClass: 5 of its 7 slots land (??1 / ??_E / Set / Clone / Get const)
{
public:
	KVTickAccessor(unsigned int *value);						// 0x4B15E0  // NAME 5 thunk probable [value 2]: the class's name
	virtual const unsigned int &Get() const;											// 0x4B1660  // NAME 5 thunk confirmed: lands as const
	virtual void Set(const unsigned int &value);								// 0x4B16B0
	virtual KVAccessorClass<unsigned int> *Clone() const;	// 0x4B1700  // NAME 2 builder: copy accessor

	unsigned int *Value;		// +0x04  // NAME 2: what it holds
	mutable unsigned int Seconds;	// +0x08 Get's result (Get is const)  // NAME 2: what it holds
};

#endif //__KV_ACC_TIME_H
