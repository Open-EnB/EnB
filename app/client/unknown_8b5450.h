// Earth & Beyond client (reconstruction): app\client\unknown_8b5450.h
/*
**	PLACEMENT: provisional (D137): 0x8B5450-0x8B5500 (queue row 492; 0x8B5510 / 0x8B5540 are already
**	wlib/wdebug.cpp's DebugLibSemaphore init/dtor). Client evidence / EA matchbot wlib/threadfac.h
**	identifies this as Runnable (vtable 0xB0C4BC: slot 0 deleting dtor 0x8B5480, slot 1 purecall),
**	with ThreadCount_ and CritSec_ moved from static to per-instance members at +0x04 / +0x08.
**	ThreadFactory and the two launchers (0x8B52D0-0x8B5424, E&B's revision: _beginthread, void
**	launchers, the count per instance) are the object's first half: the whole object is wlib's
**	threadfac.cpp (0x8B52D0-0x8B5500, matchbot's function order). Kept separate from
**	libs/wwonline/wlib/threadfac.h, which holds E&B's revision of the classes (audit 2026-11-29, item #2).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __UNKNOWN_8B5450_H
#define __UNKNOWN_8B5450_H

#include "..\..\libs\wwonline\wlib\threadfac.h"	// ThreadFactory, Runnable (E&B's revision: the count and its lock per instance)

#endif //__UNKNOWN_8B5450_H
