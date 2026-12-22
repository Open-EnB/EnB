// Earth & Beyond client (reconstruction): app\shared\time_string_format.cpp (the client's
// __FILE__ 'e:\build\beta\G\app\shared\time_string_format.cpp', the FAIL_IF in 0x4FEDB0;
// 0x4FE780-0x4FF7B0, the duration.h instances to 0x4FFBD0). Notes at the end of the file.
#include <stdlib.h>
#include "g_assert.h"
#include "time_string_format.h"


// any limits: a formatter of its own per call
// @0x4FE780
std::string Time_String(const MillisecondsClass &time, const MillisecondsClass &largest, const MillisecondsClass &smallest, const MillisecondsClass &minimum)
{
	TimeStringFormatClass format(largest, smallest, minimum);
	return format.Format(time);
}

// "1 day, 2 hours, 3 minutes, 4 seconds, 5ms": the units from the largest down
// the ms unit: the name string first, then the portion copy, whose Get reads the copy's registers (0x4FEBD2)
// @0x4FE890
std::string TimeStringFormatClass::Format(const MillisecondsClass &time)
{
	if (time < Minimum) {
		return Format(Minimum);
	}
	Result = "";
	RemainingTime = time;
	Started = false;
	if (Add(DaysClass(RemainingTime), " day", true)
		&& Add(HoursClass(RemainingTime), " hour", true)
		&& Add(MinutesClass(RemainingTime), " minute", true)
		&& Add(SecondsClass(RemainingTime), " second", true)) {
		std::string name("ms");  // NAME 2 builder: the unit name "ms"
		MillisecondsClass portion;  // NAME 2 builder: remaining milliseconds passed to Add_Unit
		portion = RemainingTime;
		Add_Unit(portion, portion.Get(), name, false);
	}
	return Result;
}

// false: stop (the last unit, or the FAIL_IF)
// (0x4FEDB0 exact: Append's goto separates lexical inliner order from CFG block layout, cutting assign and both appends out of line while laying assign first)
// @0x4FEDB0 DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
bool TimeStringFormatClass::Add_Unit(const MillisecondsClass &portion, int count, const std::string &name, bool plural)
{
	if (Largest.Get() != 0 && portion >= Largest) {
		return true;
	}
	RemainingTime -= portion;







	FAIL_IF(RemainingTime.Get() < 0) return false;
	if (portion.Get() != 0) {
		Started = true;
	}
	if (!Started) {
		return true;
	}
	Append(Unit_String(count, name, plural));
	return portion >= Smallest;
}

// "1 day", "3 days" ("s" when plural)
// @0x4FF050
std::string TimeStringFormatClass::Unit_String(int count, const std::string &name, bool plural)
{
	if (count == 1) {
		return std::string("1") + name;
	}
	char buffer[64];
	itoa(count, buffer, 10);
	std::string text = std::string(buffer) + name;
	if (plural) {
		text += "s";
	}
	return text;
}

TimeStringFormatClass::~TimeStringFormatClass() {}

// days and hours, at least one day
// @0x4FF390
std::string Simple_Time_To_Text(const DaysClass &time)  // NAME 2 builder
{
	static TimeStringFormatClass day_string_format(0, 86400000, 86400000);  // NAME 2 builder: order-fit (D319); the limits for a time in days
	return day_string_format.Format(time);
}

// days and hours, at least one hour
// @0x4FF490
std::string Simple_Time_To_Text(const HoursClass &time)  // NAME 2 builder
{
	static TimeStringFormatClass hour_string_format(0, 86400000, 3600000);  // NAME 2 builder: order-fit (D319); the limits for a time in hours
	return hour_string_format.Format(time);
}

// hours and minutes, at least one minute
// @0x4FF590
std::string Simple_Time_To_Text(const MinutesClass &time)  // NAME 2 builder
{
	static TimeStringFormatClass minute_string_format(86400000, 3600000, 60000);  // NAME 2 builder: order-fit (D319); the limits for a time in minutes
	return minute_string_format.Format(time);
}

// minutes and seconds, at least one second
// @0x4FF6A0
std::string Simple_Time_To_Text(const SecondsClass &time)  // NAME 2 builder
{
	static TimeStringFormatClass second_string_format(3600000, 60000, 1000);  // NAME 2 builder: order-fit (D319); the limits for a time in seconds
	return second_string_format.Format(time);
}

// "250ms"
// @0x4FF7B0
std::string Time_String(const MillisecondsClass &time)
{
	char buffer[64];
	itoa(time.Get(), buffer, 10);
	return std::string(buffer) + "ms";
}

/*
**	Reconstruction notes
**
**	The client's FAIL_IF text names RemainingTime and its accessor 'Get()': duration.h's Get (line 190),
**	renamed from Get_Int for it. Nothing in client.exe calls these
**	functions (only their incremental-link thunks reach them), so the parameter types are by the
**	unit each formatter's limits use. The limits are milliseconds (86400000 a day).
**
**	Simple_Time_To_Text and its statics are order-fit names (D319): as overloads of Time_String with a static 'format'
**	each, the hours' guard has the .bss key 308 where the client's order needs 488 or more. Of about 280,000 pairs of
**	a descriptive function name and a descriptive static name, 5 put all eight variables in the client's order (chance
**	alone gives about that many); this pair is the plainest. None of the four thunk slots confirms the name.
*/
