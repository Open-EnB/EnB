// Earth & Beyond client (reconstruction): app\display\display.h, the display start-up and shut-down of
// display.cpp. The client holds no string of this header: its name follows the .cpp's (NAME 2). One declaration of
// each (audit 2026-11-29, item #2: main_client.cpp declared its own).
#ifndef DISPLAY_H  // NAME 2 builder [display.h]: named after display.cpp, the file that defines these
#define DISPLAY_H

#include <windows.h>

extern int Display_Window;	// 0xBDADB8: the display's window (0: no display; WinMain skips to the assets)  // NAME 3 agree qwen+sonnet; was Unknown_BDADB8: as main_client.cpp
void Unknown_442AC0(HWND window);	// 0x442AC0: display.cpp's start-up  // NAME 1 [Unknown_442AC0, window]: what WinMain passes
void Unknown_442FF0();	// 0x442FF0: display.cpp's shut-down (WW3D::Shutdown)  // NAME 1 [Unknown_442FF0]: neutral (D10)

#endif // DISPLAY_H
