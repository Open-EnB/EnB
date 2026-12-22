// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown; the object at client 0x445560-0x445725 has no __FILE__ string. The
**	'Main.cpp:' log texts are in the object before it (CRT entries 17-23, closed by <string>'s guard
**	0x445540), which is main.cpp; this object's initialisers are entries 24-27. Name PROVISIONAL (D137,
**	S2 run 2026-11-18): the client links objects in name order and this one sorts between main\main.cpp
**	and the object at 0x445740 (shared\unknown_445740.cpp); the folder stays app\main. Named version.cpp for what it holds (was unknown_445560.cpp).
**
**	WinMain's helpers: the build texts and versions. Notes at the end.
*/



#include <windows.h>
#include "..\..\wwlib\Except.h"
#include "..\..\wwlib\win.h"
#include "ww3d.h"
#include "WWAudio.h"
#include "..\kernel\kernel.h"

#include "..\dbgmgr\dbgmgr.h"

#include "version.h"







static char Time_String[128];						// 0xBDBE90  // NAME 2 builder: Get_Build_Time's buffer; was Unknown_BDBE90
static char Date_String[128];						// 0xBDBF10  // NAME 2 builder: Get_Build_Date's buffer; was Unknown_BDBF10
static char User_String[128];						// 0xBDBF90  // NAME 2 builder: Get_Build_User's buffer; was Unknown_BDBF90

// 0x445560
const char *Get_Build_Time()	// NAME 5 thunk confirmed; was Unknown_445560: the header's
{
	LoadString(ProgramInstance, 1, Time_String, sizeof(Time_String));
	return Time_String;  // NAME 2 builder: Get_Build_Time's buffer; bssorder.py: gives the client's .bss order of version.obj; was Unknown_BDBE90
}

// 0x445590
const char *Get_Build_Date()	// NAME 5 thunk confirmed; was Unknown_445590: the header's
{
	LoadString(ProgramInstance, 2, Date_String, sizeof(Date_String));
	return Date_String;  // NAME 2 builder: Get_Build_Date's buffer; bssorder.py: gives the client's .bss order; was Unknown_BDBF10
}

// 0x4455C0
const char *Get_Build_User()	// NAME 5 thunk confirmed; was Unknown_4455C0: string resource 3; with its four siblings (the family's note in version.h), 1 hit of 14 names tried, chance 0.0034
{
	LoadString(ProgramInstance, 3, User_String, sizeof(User_String));
	return User_String;  // NAME 2 builder: Get_Build_User's buffer; bssorder.py: gives the client's .bss order; was Unknown_BDBF90
}

// 0x4455F0
const char *Get_Build_Platform()	// NAME 5 thunk confirmed; was Get_Platform_String: 0x4455F0; with its four siblings (the family's note in version.h), 1 hit of 3 names tried, chance 0.0007
{
	return "Windows";
}

char *Build_Type = "Release";						// 0xB704A0  // NAME 3 agree qwen+sonnet; was Unknown_B704A0: neutral (D10)

// 0x445610
const char *Get_Build_Type()	// NAME 5 thunk confirmed; was Unknown_445610: the header's
{
	return Build_Type;
}

static VersionClass Client_Version(42);		// 0xBDBE78 (initialiser 0x445630)  // NAME 3 agree qwen+sonnet; was Unknown_BDBE78: neutral (D10)
static VersionClass Server_Version;			// 0xBDBE80 (0x445660)  // NAME 2 builder: Get_Server_Version's; its .bss key 284 lies in the client's window 266..320; was Unknown_BDBE80
static VersionClass Unused01_Version;		// 0xBDBE88 (0x445680)  // NAME 2 builder; was Unknown_BDBE88: order-fit (D319); only its initialiser and an uncalled accessor touch it; 960 such pairs tried, 8 fit
static VersionClass Unused02_Version;		// 0xBDBE70 (0x4456A0)  // NAME 2 builder; was Unknown_BDBE70: order-fit (D319); as Unused01_Version

// 0x4456C0
const VersionClass &Get_Client_Version()  // NAME 5 thunk confirmed
{
	return Client_Version;
}

// 0x4456E0
const VersionClass &Get_Server_Version()	// NAME 5 thunk confirmed; was Unknown_4456E0: the header's
{
	return Server_Version;
}

// 0x445700
const VersionClass &Unknown_445700()	// NAME 1 neutral: no caller; about 280,000 names of the form Get_<X>_<Y>_Version miss its thunk slot
{
	return Unused01_Version;
}

// 0x445720
const VersionClass &Unknown_445720()	// NAME 1 neutral: no caller; as Unknown_445700
{
	return Unused02_Version;
}


/*
**	Reconstruction notes (2026-11-01, builder MC): every function above is byte-exact with appfile.py
**	match, the four version initialisers ($E functions 0x445630, 0x445660, 0x445680, 0x4456A0: the
**	first stores 42, 0) included.
**
**	* 0x445330 goes to SetUnhandledExceptionFilter (cast, it is cdecl) and 0x445350 to Except.cpp's
**	  Register_Application_Exception_Callback, both from WinMain; the handlers 0x445420 (WM_ACTIVATEAPP),
**	  0x4454A0 (WM_DESTROY) and 0x4454C0 (WM_CLOSE) go to input.cpp's 0x42F940. Their first argument is
**	  not read; the second is WM_ACTIVATEAPP's wParam.
**	* 0x917840 is WW3D::Is_Windowed (it returns DX8Wrapper's IsWindowed 0xC0063D); 0x918FA0 is
**	  WW3D::On_Activate_App (WW3D_DX8 is not defined: `return WW3D_ERROR_OK`); 0xC404D8 is
**	  WWAudioClass's instance.
**	* The object's edges: it ends at 0x445725 (the next function 0x445740 does vector arithmetic on a
**	  transform: another file). Before 0x445330 lie 0x444290 (SysFreeString of a member: a _bstr_t
**	  Data_t's), 0x444F60 and 0x4450B0 (copies of a string with a trailing field), after kernel.cpp's
**	  list helpers; whether they belong to this object is not known. 0x445510 (`delete` of the pointer
**	  at the object's start; no reference in the client) sits between the handlers and the texts and is
**	  not written: its class is unknown.
**	* The bss order (0xBDBE4C, 0xBDBE50, 0xBDBE70-0xBDBE8C, 0xBDBE90-0xBDC00F) is not checked.
**	* (2026-11-02, builder KRN) 0x445510's body is hanim.h's NamedPivotMapClass::WeightInfoStruct
**	  destructor (`if (Name) delete [] Name`, 8-byte element): the client passes it (thunk 0x417F58) to
**	  `eh vector destructor iterator` in VectorClass<WeightInfoStruct>::Resize 0x45D0F0 and in 0x42A100 /
**	  0x45CB70; an inline COMDAT the linker placed here, so this object made it: what in main.cpp uses
**	  the vector is not known. 0x445540 is <string>'s guarded static (0xC416FC, atexit 0x42B320, workflow.md
**	  §3.3 app\packets): this file includes <string>. Neither is written (too short for verify to count).
*/
