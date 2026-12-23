// Earth & Beyond client (reconstruction): the two signal dispatchers, each a function-local static.
// PLACEMENT: provisional (D137): no __FILE__; client 0x4F7EF0-0x4F8000 in app/shared, an object of its own between
// unknown_signalbase.cpp and signal_list.cpp: two plain functions (each with its static atexit function behind it,
// 0x4F7F40 / 0x4F7FB0, no thunks) that stand behind unknown_signalbase.cpp's template instance 0x4F7C50, then
// <string>'s guard 0x4F7FD0 (CRT entry 135).
#include "unknown_signalbase.h"


// @0x4F7EF0
SignalMap &Get_Signal_Map_Instance()	// NAME 2 builder; was Unknown_4F7EF0: order-fit (D319); returns the one SignalMap; the pair with the list's puts the four variables in the client's .bss order (1,786 pairs of function and static names tried, 60 fit); 0x4F7EF0's thunk slot does not confirm it
{
	static SignalMap s_signal_map;	// NAME 2 builder; was s_map: order-fit (D319); the one SignalMap
	return(s_signal_map);
}

// @0x4F7F60
SignalList &Get_Signal_List_Instance()	// NAME 2 builder; was Unknown_4F7F60: order-fit (D319); returns the one SignalList; as Get_Signal_Map_Instance
{
	static SignalList s_signal_list;	// NAME 2 builder; was s_list: order-fit (D319); the one SignalList
	return(s_signal_list);
}
