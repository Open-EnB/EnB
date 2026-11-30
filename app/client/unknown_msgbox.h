// Earth & Beyond client (reconstruction): app\client\unknown_msgbox.h, the free functions of unknown_msgbox.cpp
// that other files call (the .cpp's name is provisional, NAME 1). One declaration of each (audit 2026-11-29, item #2).
#ifndef UNKNOWN_MSGBOX_H  // NAME 1 [unknown_msgbox.h]: named after unknown_msgbox.cpp, whose name is provisional
#define UNKNOWN_MSGBOX_H

#include "..\..\wwlib\ref_ptr.h"

class FontSys;
class RenderObjClass;

RefCountPtr<FontSys> Unknown_589CA0(const RefCountPtr<RenderObjClass> &robj);	// 0x589CA0: the text of an element (ui_ping.cpp's 0x5D85B0 calls it too)  // NAME 1 [Unknown_589CA0, robj]: neutral (D10)

#endif // UNKNOWN_MSGBOX_H
