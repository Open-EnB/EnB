// Earth & Beyond client (reconstruction): app\client\unknown_msgbox.h, the function template of unknown_msgbox.cpp
// that another file calls (the .cpp's name is provisional, NAME 1). One declaration of each (audit 2026-11-29, item #2).
#ifndef UNKNOWN_MSGBOX_H  // NAME 1 [unknown_msgbox.h]: named after unknown_msgbox.cpp, whose name is provisional
#define UNKNOWN_MSGBOX_H

#include "..\..\wwlib\ref_ptr.h"

// 0x589CA0 (an element's text: FontSys out of a RenderObjClass): a template, the client has it behind unknown_msgbox.cpp's
// last std instance, not among the file's functions; ui_ping.cpp's 0x5D85B0 calls the same copy
template <class T, class RHS> RefCountPtr<T> Ref_Cast(const RefCountPtr<RHS> &rhs)	// NAME 2 builder [rhs 2]: what it does; was Unknown_589CA0
{
	return(Create_Peek((T *)rhs.Peek()));
}

#endif // UNKNOWN_MSGBOX_H
