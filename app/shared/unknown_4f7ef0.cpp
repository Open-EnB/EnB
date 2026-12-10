// Earth & Beyond client (reconstruction): the two signal dispatchers, each a function-local static.
// PLACEMENT: provisional (D137): no __FILE__; client 0x4F7EF0-0x4F8000 in app/shared, an object of its own between
// unknown_signalbase.cpp and signal_list.cpp: two plain functions (each with its static atexit function behind it,
// 0x4F7F40 / 0x4F7FB0, no thunks) that stand behind unknown_signalbase.cpp's template instance 0x4F7C50, then
// <string>'s guard 0x4F7FD0 (CRT entry 135).
#include "unknown_signalbase.h"


// @0x4F7EF0
SignalMap &Unknown_4F7EF0()	// NAME 1 neutral: 26 free-function names and 7 static-member forms miss the thunk order
{
	static SignalMap s_map;	// NAME 2 builder
	return(s_map);
}

// @0x4F7F60
SignalList &Unknown_4F7F60()	// NAME 1 neutral: as Unknown_4F7EF0 (the name not found by the thunk order)
{
	static SignalList s_list;	// NAME 2 builder
	return(s_list);
}
