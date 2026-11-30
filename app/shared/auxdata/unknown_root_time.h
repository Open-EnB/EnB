// Earth & Beyond client (reconstruction): app\shared\auxdata\unknown_root_time.h, the aux-data clock of unknown_root.cpp
// (0x4A3B40) alone. unknown_root.h includes it; the objects that call only the clock include this one: unknown_root.h's
// delta.h -> name.h -> permstr.h adds a static initialiser (_PermStringInit) their client objects lack.
// PLACEMENT: provisional (D137): the client holds no name for this header; its home moves with unknown_root.cpp's name
#ifndef __UNKNOWN_ROOT_TIME_H  // NAME 1 [unknown_root_time.h]: provisional, unknown_root.cpp's stem and the clock it declares
#define __UNKNOWN_ROOT_TIME_H

// The aux-data clock 0x4A3B40: milliseconds since its first call (timeGetTime).
unsigned int Get_Milliseconds();	// NAME 5 thunk probable; was Unknown_Get_Ticks

#endif //__UNKNOWN_ROOT_TIME_H
