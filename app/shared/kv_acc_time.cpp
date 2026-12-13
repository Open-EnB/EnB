// Earth & Beyond client (reconstruction): notes at the end of the file
#include <time.h>
#include "kv_acc_time.h"

#include "auxdata\unknown_root_time.h"	// Get_Milliseconds alone: the client's kv_acc_time.obj has no _PermStringInit initialiser (auxdata.h's permstr.h); PLACEMENT: provisional (D137): the clock alone, not auxdata.h; the client's header for it is not shown

inline unsigned int Round_Tenths(unsigned int value)	// NAME 2: what it does
{
	return (unsigned int)((__int64)value + 0.5);
}

// @0x4B1160
KVTickSecondsClass::KVTickSecondsClass(unsigned int *value) : Value(value), Seconds(0)
{
}

// @0x4B11E0
const unsigned int &KVTickSecondsClass::Get() const  // NAME 5 thunk confirmed: KVAccessorClass<T>::Get, const by the thunk order
{
	if (*Value == 0) {
		Seconds = 0;
		return Seconds;
	}
	unsigned int ticks = Get_Milliseconds();
	unsigned int value = *Value;
	bool later;
	unsigned int span;
	if (value > ticks) {
		later = true;
		span = value - ticks;
	} else {
		later = false;
		span = ticks - value;
	}
	span /= 1000;
	unsigned int now = time(NULL);
	if (later) {
		Seconds = now + span;
	} else {
		Seconds = now - span;
	}
	return Seconds;
}

// @0x4B1270
void KVTickSecondsClass::Set(const unsigned int &value)
{
	if (value == 0) {
		*Value = 0;
		return;
	}
	unsigned int now = time(NULL);
	unsigned int seconds = value;
	bool later;
	unsigned int span;
	if (seconds > now) {
		later = true;
		span = seconds - now;
	} else {
		later = false;
		span = now - seconds;
	}
	span *= 1000;
	unsigned int ticks = Get_Milliseconds();
	if (later) {
		*Value = ticks + span;
	} else {
		*Value = ticks - span;
	}
}

// @0x4B1300
KVAccessorClass<unsigned int> *KVTickSecondsClass::Clone() const
{
	return new KVTickSecondsClass(Value);
}

// @0x4B1340
KVTenthsSecondsClass::KVTenthsSecondsClass(unsigned int *value) : Value(value), Seconds(0)
{
}

// @0x4B13C0
const unsigned int &KVTenthsSecondsClass::Get() const  // NAME 5 thunk confirmed: KVAccessorClass<T>::Get, const by the thunk order
{
	if (*Value == 0) {
		Seconds = 0;
		return Seconds;
	}
	unsigned int tenths = Round_Tenths(Get_Milliseconds() / 1000 * 10);
	unsigned int value = *Value;
	bool later;
	unsigned int span;
	if (value > tenths) {
		later = true;
		span = value - tenths;
	} else {
		later = false;
		span = tenths - value;
	}
	span = Round_Tenths(span / 10);
	unsigned int now = time(NULL);
	if (later) {
		Seconds = now + span;
	} else {
		Seconds = now - span;
	}
	return Seconds;
}

// @0x4B14B0
void KVTenthsSecondsClass::Set(const unsigned int &value)
{
	if (value == 0) {
		*Value = 0;
		return;
	}
	unsigned int now = time(NULL);
	unsigned int seconds = value;
	bool later;
	unsigned int span;
	if (seconds > now) {
		later = true;
		span = seconds - now;
	} else {
		later = false;
		span = now - seconds;
	}
	span = Round_Tenths(span * 10);
	unsigned int tenths = Round_Tenths(Get_Milliseconds() / 1000 * 10);
	if (later) {
		*Value = tenths + span;
	} else {
		*Value = tenths - span;
	}
}

// @0x4B15A0
KVAccessorClass<unsigned int> *KVTenthsSecondsClass::Clone() const
{
	return new KVTenthsSecondsClass(Value);
}

// @0x4B15E0
KVTickAccessor::KVTickAccessor(unsigned int *value) : Value(value)  // NAME 5 thunk probable [value 2]: the class's name
{
}

// @0x4B1660
const unsigned int &KVTickAccessor::Get() const  // NAME 5 thunk confirmed: lands as const
{
	Seconds = Round_Tenths(*Value / 10);
	return Seconds;
}

// @0x4B16B0
void KVTickAccessor::Set(const unsigned int &value)  // NAME 5 thunk confirmed [value 2]: lands
{
	*Value = Round_Tenths(value * 10);
}

// @0x4B1700
KVAccessorClass<unsigned int> *KVTickAccessor::Clone() const
{
	return new KVTickAccessor(Value);
}

/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown; no assert, no __FILE__: the name is PROVISIONAL (D137), after kv_acc_time.h. The time
**	accessors' object, client 0x4B1160-0x4B1723 (KVTickSeconds, KVTenthsSeconds, KVTenthsSpan): an object of its own
**	by the CRT table, it has no initialiser (kv_encoder.cpp's 0x4B1740, entry 81, follows the string accessors' guard
**	0x4B1130, entry 80), so it never sees <string>; split from kv_acc.cpp (DE, 2026-11-18).
*/
