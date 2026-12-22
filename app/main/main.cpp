// Earth & Beyond client (reconstruction): app\main\main.cpp. Notes at the end of the file.
// The four global random generators (0x4441E0-0x444240) are unknown_4441e0.cpp's (notes).
#include "..\shared\auth_product.h"
#include <windows.h>
#include <winsock.h>
#include <stdlib.h>
#include "..\..\wwlib\argv.h"
#include "..\..\wwlib\ffactory.h"
#include "..\..\wwlib\wwfile.h"
#include "..\..\wwlib\Except.h"
#include "..\..\wwlib\win.h"
#include "wwmemlog.h"
#include "wwmath.h"
#include "ww3d.h"
#include "assetmgr.h"
#include "dx8webbrowser.h"
#include "..\shared\g_assert.h"
#include "..\shared\combo_ffactory.h"
#include "..\kernel\kernel.h"
#include "..\common\udpconn.h"
#include "..\audio\soundlib.h"
#include "..\client\option.h"
#include "..\client\buff_database.h"
#include "..\client\tutorial_manager.h"
#include "..\client\tasks\tsk_movie.h"
#include "..\client\tasks\tsk_smovie.h"
#include "..\client\tasks\tsk_menu.h"
#include "..\client\tasks\tsk_login.h"
#include "..\client\ui_registration.h"
#include "..\dbgmgr\dbgmgr.h"	// Unknown_Debug_Printf, Unknown_Debug_Begin_Step, Debug_End_Step, Unknown_509E70 (opens the log), Unknown_509EB0 (closes it)
#include "hanim.h"	// NamedPivotMapClass::WeightInfoStruct: this object owns its ??_E 0x42A100 and destructor 0x445510 (notes, TS3)
#include "..\client\tasks\settings_store.h"	// ATL (atlcom.h) ahead of <iostream> (notes, TS3)
#include <iostream>
#include <windows.h>
#include "..\..\wwlib\Except.h"
#include "ww3d.h"
#include "WWAudio.h"
#include "..\kernel\kernel.h"
#include "main.h"
#include <string>	// <string>'s guard 0x445540 (CRT entry 23) closes the object

#include "..\dbgmgr\dbgmgr.h"
unsigned long StartupTickCount;	// 0xBDBE4C: WinMain's GetTickCount at start-up (main.obj's .bss: between _Ios_init 0xBDBE49 and 0xBDBE50)  // NAME 2 builder: provisional, WinMain's GetTickCount at start-up (C28: main.obj's .bss in the client); was Unknown_BDBE4C (in version.cpp)
static bool InException = false;								// 0xBDBE50  // NAME 2 builder: provisional, order-fit (bssorder): set once by Application_Exception_Callback; was Unknown_BDBE50
static int Unknown_BDBE54[5] = {0};  // NAME 1 neutral: unreferenced, nothing shows its use; client 0xBDBE54 in main.obj's .bss slot 0xBDBE48-0xBDBE70 (S 28-34). PLACEMENT: provisional (D137): main or an object without .bss of ours before version could own it
// 0x445330
int Unknown_445330(EXCEPTION_POINTERS *info)
{
	return Exception_Handler(info->ExceptionRecord->ExceptionCode, info);
}

// 0x445350
void Application_Exception_Callback()	// NAME 3 agree qwen+sonnet; was Unknown_445350
{
	if (!InException) {
		InException = true;
	}
}

#define MAIN_CPP
#include "main_client.cpp"	// WinMain (its __FILE__ 'e:\build\beta\G\app\main\main_client.cpp'): the client's main.obj held it (notes)

// 0x445420
static int Unknown_445420(int unknown, int active)	// NAME 1 neutral [unknown 1 neutral, active 2 builder]: the WM_ACTIVATEAPP handler (main.h)
{
	if (WW3D::Is_Windowed()) {
		return -1;
	}
	KernelClass *kernel = KernelClass::Get_Instance();
	if (kernel == NULL) {
		return -1;
	}
	if (active) {
		Unknown_Debug_Print("Main.cpp: activating kernel rendering.");
		kernel->Render_Enabled = true;
		if (WWAudioClass::Get_Instance() != NULL) {
			WWAudioClass::Get_Instance()->Temp_Disable_Audio(false);
		}
		WW3D::On_Activate_App();
	} else {
		Unknown_Debug_Print("Main.cpp: deactivating kernel rendering.");
		kernel->Render_Enabled = false;
		if (WWAudioClass::Get_Instance() != NULL) {
			WWAudioClass::Get_Instance()->Temp_Disable_Audio(true);
		}
		WW3D::On_Deactivate_App();
	}
	return -1;
}

// 0x4454A0
static int Unknown_4454A0(int unknown, int unknown2)	// NAME 1 neutral [unknown 1 neutral, unknown2 1 neutral]: the WM_DESTROY handler (main.h)
{
	KernelClass *kernel = KernelClass::Get_Instance();
	if (kernel != NULL) {
		kernel->Render_Enabled = false;
		kernel->Quit = true;
	}
	return -1;
}

// 0x4454C0
static int On_Close(int unknown, int unknown2)	// NAME 3 agree qwen+sonnet; was Unknown_4454C0
{
	return 0;
}

/*
**	Notes
**
**	RECONSTRUCTED (XI, 2026-11-17): client.exe 0x4441E0-0x445560, an object of its own after kernel.cpp: the CRT
**	initialiser table lists, in this order, the four generators' initialisers (entries 17-20: 0x4441E0 RandomClass
**	0xBDBB84, 0x444200 Random2Class 0xBDADC8, 0x444220 Random3Class(0, 0) 0xBDB1B8, 0x444240 Random4Class(0x1105)
**	0xBDB1C0), then <iostream>'s ios_base::Init (0x4442C0, atexit 0x444380) and _Winit (0x445260, atexit 0x445300) and
**	<string>'s guard 0x445540 last; so the generators are defined before <iostream> is included. SG (run 2026-11-18):
**	the object also holds 0x445330-0x4454C0 (main.cpp's exception hooks and window-message handlers, whose log texts
**	start 'Main.cpp:'), before the guard; main.cpp's own initialisers are entries 24-27. Its other code is
**	library instances only (0x444290, 0x444F60, 0x4450B0); 0x444390-0x444F60 is int3 fill.
**	S2 (run 2026-11-18): the file is main.cpp, by its own log texts ('Main.cpp: activating / deactivating
**	kernel rendering.' in 0x445420; client wins, CLAUDE.md); it was unknown_4441e0.cpp in app\kernel. The
**	object after it (0x445560-0x445725, the build texts and versions), which held the name before, is
**	version.cpp. The directory stays app\main, beside main_client.cpp (interim, D137).
**	IM8 (run 2026-11-26): main.cpp compiles main_client.cpp (WinMain) inside this object. The client's run of
**	this object holds WinMain's full-link slot: 0x444390-0x444F60 is 3,024 bytes of int3 after ios_base::Init's
**	atexit 0x444380, 16 bytes short of the 3,040-byte WinMain the 2004-03-17 update moved to 0x526DE0 (binary.md
**	5); main_client has no object run, no CRT entry and no <string> guard of its own in the client (its only
**	function is that guest), and this object closes with one guard (0x445540) for both files. main_client.cpp
**	alone compiles to nothing (#ifdef MAIN_CPP).
**	TS3 (run 2026-12-10): the include order is the 2004-03-17 object's section order, read from client.exe's
**	slots under the update's positional rule (docs/binary.md 5.15): ??_Estringdispid (missed 0x444260's
**	48-byte slot, first fit 0x4299B0), ~stringdispid 0x444290, ios_base::Init's pair 0x4442C0 / 0x444380,
**	_Winit's 0x445260 / 0x445300, 0x445330, Application_Exception_Callback 0x445350, then Exceptions_Enabled
**	and WinMain (both missing the slots of the 176 bytes 0x445370-0x445420: 0x429D00, 0x526DE0), then
**	0x445420, 0x4454A0, On_Close. So ATL (settings_store.h's atlcom.h, which emits the stringdispid pair) comes
**	ahead of <iostream>, and main_client.cpp after Application_Exception_Callback; the literals keep their order
**	(DisableExceptions 0xB6FBC0, WinMain's from 0xB6FC0C, then 'Main.cpp: deactivating' 0xB7043C). After On_Close the object owns NamedPivotMapClass::WeightInfoStruct's
**	vector deleting destructor (missed its slot, first fit 0x42A100) and destructor 0x445510, before the guard:
**	so it reaches hanim.h (DynamicVectorClass<WeightInfoStruct>); rs_hanim's run in the client has no such pair
**	(Unknown_3C 0x45A010, then rs_link 0x45A090). WWAudioClass::_LOGICAL_TYPE_STRUCT's pair, emitted here too,
**	is unknown_431e30's (0x4338D0, 0x433950).
**	IMB (run 2026-12-09): 0x429D00 (the DisableExceptions reader, 144 bytes, a thunk and no caller) is this
**	object's, defined in main_client.cpp before WinMain, which holds the same code inline: the client has it as a
**	guest filling 0x429AF0's slot (528 + 144 = up16(528 + 132)), an update placement like WinMain's; its two
**	literals 0xB6FBC0 / 0xB6FBD8 open this object's string run in .data (after GUID_ATLVer30 0xB6FBA8, before
**	WinMain's 'shutting down winsock services' 0xB6FC0C), where the first object defining them puts them, and
**	inpdsp.obj's run (the link line's first object) has none. It was in inpdsp.cpp by its address.
**	N4 (run 2026-12-02): the object's three initialisers (ios_base::Init 0x4442C0, _Winit 0x445260, <string>'s
**	guard 0x445540) and the two atexit destructors they push (0x444380, 0x445300) are credited by the CRT table's
**	zero-bounded stretch, entries 21-23 (objmatch USE_N4_XCU_ZERO_STRETCH): the windows of the table round could
**	not place them, the range reaching the guest WinMain 0x526DE0. Their bytes were always identical.
**	STAGE-1 STAND-IN (build/2004-02-05 only, TS4 2026-12-10): the February object, read from client.exe's old
**	slots from 0x444260 under the update's positional rule (48, 48, 192, 3808, 160, 48, 32, 208, 128, 32, 80, 48,
**	32): Unknown_445330, Application_Exception_Callback, Exceptions_Enabled, WinMain, 0x445420, 0x4454A0, On_Close,
**	??_EWeightInfoStruct, the guard, ~WeightInfoStruct, the stringdispid pair, the four <iostream> initialisers. No
**	non-/YX include order gives it (the guard and the WeightInfoStruct pair are end-of-unit instances; the ATL pair
**	and <iostream>'s are emitted where parsed); compiled /YX (libdefs APP_YX_EXTRA, this branch only) with
**	main_client.cpp's headers leading the block and hanim.h ahead of settings_store.h, the PCH's header inlines lag
**	behind the end-of-unit instances and the object gives that list exactly.
*/
