// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\duration.h (the client's __FILE__ string is
**	"..\shared/duration.h": E&B compiled with ".." on the include path, see progress.md)
**
**	A time span: a signed 64-bit Time (the name is the FAIL_IF's, "Time > INT_MAX") counted in
**	units of UNIT milliseconds. Get's FAIL_IF is on the client's line 190 (D25), so the lines
**	above it are kept free for the rest of the header (not rebuilt yet). The client doesn't name
**	the classes (D24). Notes at the end of the file.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __DURATION_H
#define __DURATION_H

#include <limits.h>
#include "g_assert.h"

template<int UNIT> class DurationTemplateClass  // NAME 2 d24: by convention (D24) from the client's file duration.h (D37)
{
public:
	DurationTemplateClass() {}
	DurationTemplateClass(__int64 time) : Time(time) {}
	template<int FROM> DurationTemplateClass(const DurationTemplateClass<FROM> &that) : Time(0)
	{
		Time = that.Time * FROM / UNIT;
	}

	bool operator<(const DurationTemplateClass &that) const { return Time < that.Time; }
	bool operator>=(const DurationTemplateClass &that) const { return Time >= that.Time; }
	DurationTemplateClass operator-(const DurationTemplateClass &that) const { return DurationTemplateClass(Time - that.Time); }
	DurationTemplateClass &operator-=(const DurationTemplateClass &that) { Time -= that.Time; return *this; } DurationTemplateClass &operator=(const DurationTemplateClass &that) { Time = that.Time; return *this; } DurationTemplateClass(const DurationTemplateClass &that) : Time(that.Time) {}

	// (the rest of the class, not rebuilt yet: Get's FAIL_IF stays on line 190)


















































































































































	// Time as an int, clamped (0x4A8270 inlines it; the FAIL_IF reports the upper clamp only)
	int Get() const  // the client's name (time_string_format.cpp's FAIL_IF, 'RemainingTime.Get() < 0')
	{
		FAIL_IF(Time > INT_MAX) return INT_MAX;
		if (Time < INT_MIN) {
			return INT_MIN;
		}
		return (int)Time;
	}

	__int64 Time;		// +0x00
};


// a 64-bit time clamped to an int: MessageLinePacketClass's value constructor (0x89D760) inlines it,
// its FAIL_IF on the client's line 205 (see the notes)
inline int Clamp_Int(__int64 t)  // NAME 2: describes what it does
{
	FAIL_IF(t > INT_MAX) return INT_MAX;
	if (t < INT_MIN) {
		return INT_MIN;
	}
	return (int)t;
}

typedef DurationTemplateClass<1> MillisecondsClass;		// NAME 2: the unit of DurationClass
typedef DurationTemplateClass<1000> SecondsClass;		// NAME 2: the unit (time_string_format.cpp's " second")
typedef DurationTemplateClass<60000> MinutesClass;		// NAME 2: the unit (" minute")
typedef DurationTemplateClass<3600000> HoursClass;		// NAME 2: the unit (" hour")
typedef DurationTemplateClass<86400000> DaysClass;		// NAME 2: the unit (" day")

class DurationClass : public MillisecondsClass  // NAME 2 d24: by convention (D24) from the client's file duration.h (D37)
{
public:
	DurationClass() {}
	DurationClass(__int64 time) : MillisecondsClass(time) {}
	template<int FROM> DurationClass(const DurationTemplateClass<FROM> &that)	// NAME 2 builder [FROM 2, that 2]: same conversion to milliseconds as the base template
	{
		Time = that.Time * FROM;
	}

	bool operator==(const DurationClass &that) const { return Time == that.Time; }
	bool operator!=(const DurationClass &that) const { return Time != that.Time; }
	bool operator<(const DurationClass &that) const { return Time < that.Time; }
	bool operator>=(const DurationClass &that) const { return Time >= that.Time; }
	DurationClass operator-(const DurationClass &that) const { return DurationClass(Time - that.Time); }
	DurationClass &operator+=(const DurationClass &that) { Time += that.Time; return *this; }	// NAME 2 builder [that 2]
	template<class T> DurationClass operator+(const T &that) const { DurationClass result(*this); result += that; return result; }	// 0x514B00 (out of line in MainViewClass::Update, a template instance)  // NAME 2 builder [that 2, result 2]
};

inline bool operator > (const DurationClass &a, const DurationClass &b) { return(a.Time > b.Time); }	// NAME 5 assert [a 2, b 2]: ui_interrupt.cpp l.125
inline DurationClass Millisecond(int ms) { return(DurationClass((__int64)ms)); }	// NAME 5 assert [ms 2]: ui_interrupt.cpp l.125, '(ActivationTime - StartTime) > Millisecond(0)'

#endif //__DURATION_H

/*
**	Reconstruction notes
**
**	One template for every unit: time_string_format.obj holds four out-of-line copies of Get
**	(0x4FFA80, 0x4FFAF0, 0x4FFB60, 0x4FFBD0), each with the FAIL_IF on line 190, called on the day,
**	hour, minute and second counts, and four converting constructors to milliseconds (0x4FF940
**	.. 0x4FFA30: Time = 0, then Time = count * unit); one header line can only give one member
**	function, so Get is a member of a class template, instantiated per unit. DurationClass (the
**	delta files' type) keeps its own operators on the millisecond instance.
**
**	The template's copy constructor and operator= are user-written (member-wise, on line 38 so
**	line 190 stays): the client calls _Tidy(false) out of line in time_string_format's 0x4FE780 and
**	its four static formatters and stores their limits as immediates, which the compiler's bitwise
**	copy doesn't give (LV1's value-class-copy lever, run 2026-11-15; +11 pairs in five files).
**	With them DurationClass needs no operator= of its own: the implicit one calls the template's
**	inline, which keeps the interpolator's Set 0x4A6590 (both halves stored before the vtable load)
**	and gives aux_roots 0x6FB1E0 back (DU, run 2026-11-15).
**	Both are the client's copy shape, not budget spenders (D302; DU1, run 2026-12-09, full verifies against the
**	implicit ones): the user-written copies are scalar __int64 copies through the reference, the implicit ones
**	struct copies. Without operator= 24 functions are lost outright, each where the client copies member-wise:
**	DeltaInterpolator::Update 0x4A6380 loads EndTime's two halves into edx:ecx before the change test (the implicit
**	copy is propagated to the compare's memory operands); the static formatters 0x4FF390.. store RemainingTime from
**	the zero register esi (the implicit copy materialises its own xor eax / xor ecx temporary); SetClientTime
**	0x737960 rereads +0x10C4 after storing it through the reference (the implicit copy keeps ebx). Without the copy
**	constructor 10 are lost (time_string_format, ui_scan): the static formatters store the limits as immediates,
**	the implicit copy builds them in registers first.
**
**	DurationClass::operator+ (0x514B00, out of line in MainViewClass::Update, its only copy) and operator+= are seen
**	by every file (H2, run 2026-12-06: the __DURATION_SUM guard that kept them to mainview.cpp and ui_scan.cpp for
**	aux_roots.cpp's SYMBOL_PAD windows, BG7 run 2026-11-19, went with the pads).
**	It is a member template over operator+= (N17, run 2026-12-05): the client places 0x514B00 among mainview.obj's
**	template instances, and VC6 keeps it out of line under ClientClass::Get_Server_Time only with its own nested
**	inline call (a plain sum inlines, res 70).
**	The conversion to DurationClass is inferred from the sum in InventoryRenderClass::Update_Render (0x68C6B0).
**	The right operand is in seconds. The client multiplies it by 1000 and adds both halves to Get_Time(). This
**	is the same unit conversion as 0x4FF940..0x4FFA30 above. The derived constructor has no known standalone copy.
**
**	Clamp_Int is the client's: MessageLinePacketClass's value constructor (0x89D760, pkmessageline's
**	object) inlines a clamp whose FAIL_IF ('t > INT_MAX') reports ..\shared\duration.h, line 205
**	(A10, run 2026-11-26-night; it sat at the end of pkmessageline.cpp before). The lines after it
**	moved down; nothing below it uses __LINE__, and an includer's own __LINE__s don't depend on them.
*/
