// Earth & Beyond client (reconstruction): app\main\main.h, the window-message and exception handlers of
// main.cpp (0x445330-0x4454C0) that main_client.cpp's WinMain hands out. The client holds no string of this header:
// its name follows the .cpp's (NAME 2). One declaration of each (audit 2026-11-29, item #2).
#ifndef MAIN_H  // NAME 2 builder [main.h]: named after main.cpp, the file that defines these
#define MAIN_H

#include <windows.h>

bool Unknown_429D00();	// 0x429D00: false when HKLM\...\Earth and Beyond's DisableExceptions is a non-zero DWORD; WinMain's own copy is inline  // NAME 1 [Unknown_429D00]: neutral (D10)
int Unknown_445330(EXCEPTION_POINTERS *info);	// 0x445330: Exception_Handler(code, info) (cdecl)  // NAME 1 [Unknown_445330, info]: its type
void Application_Exception_Callback();	// 0x445350  // NAME 3 agree qwen+sonnet; was Unknown_445350: the application's exception callback
static int Unknown_445420(int unknown, int active);	// 0x445420: WM_ACTIVATEAPP: the kernel's rendering on / off  // NAME 1 [Unknown_445420, unknown, active]: its reads
static int Unknown_4454A0(int unknown, int unknown2);	// 0x4454A0: WM_DESTROY  // NAME 1 [Unknown_4454A0, unknown, unknown2]: neutral
static int On_Close(int unknown, int unknown2);	// 0x4454C0: WM_CLOSE  // NAME 3 agree qwen+sonnet [unknown 1 neutral, unknown2 1 neutral]; was Unknown_4454C0: neutral

#endif // MAIN_H
