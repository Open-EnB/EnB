// Earth & Beyond client (reconstruction): the two signal dispatchers, each a function-local static.
// PLACEMENT: provisional (D137): no __FILE__; client 0x4F7EF0-0x4F8000 in app/shared, an object of its own between
// unknown_signalbase.cpp and signal_list.cpp: two plain functions (each with its static atexit function behind it,
// 0x4F7F40 / 0x4F7FB0, no thunks) that stand behind unknown_signalbase.cpp's template instance 0x4F7C50, then
// <string>'s guard 0x4F7FD0 (CRT entry 135).
#include "unknown_signalbase.h"


// @0x4F7EF0
SignalMap &Unknown_4F7EF0()
{
	static SignalMap s_map;
	return(s_map);
}

// @0x4F7F60
SignalList &Unknown_4F7F60()
{
	static SignalList s_list;
	return(s_list);
}
