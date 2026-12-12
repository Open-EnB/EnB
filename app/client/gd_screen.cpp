// Earth & Beyond client (reconstruction): gd_screen.cpp. Notes at the end of the file.
#include <stdlib.h>
#include "gd_screen.h"


ScreenGadget::ScreenGadget(int arg) :  // NAME 5 thunk confirmed
	Gadget2DClass(0, 0, 640, 480, arg)
{
	Set_Last_Sort_Group(true);
}


ScreenGadget::~ScreenGadget()  // NAME 5 thunk confirmed
{
}


/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown (PROVISIONAL, D137; the file name is a stand-in that sorts between gd_robj.cpp and
**	gd_scut_proxy.cpp). ScreenGadget 0x66C8F0 / 0x66C970 / 0x66C9A0 (table 0xAFAB64) is an object of its own: retail's
**	.rdata has its table right after gd_robj.cpp's (0xAFAAA0 + 0xC4) and before gd_scut_proxy.cpp's SGI prime list
**	(0xAFABF0), so the object that holds it includes no hashtable header; and its code follows gd_robj.cpp's static
**	initialiser 0x66C8C0 with no initialiser of its own before 0x66C9C0 (no header with static objects).
*/
