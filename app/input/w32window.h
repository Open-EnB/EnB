// Earth & Beyond client (reconstruction): app\input\w32window.h, the main window of w32window.cpp. The client
// holds no string of this header: its name follows the .cpp's (NAME 2). One declaration (audit 2026-11-29, item #2).
#ifndef W32WINDOW_H  // NAME 2 builder [w32window.h]: named after w32window.cpp, the file that defines it
#define W32WINDOW_H

#include <windows.h>

HWND Create_Main_Window(HINSTANCE instance, int width, int height, bool topmost);	// 0x431CA0: registers the class, makes the 'Earth & Beyond' window  // NAME 5 thunk probable [instance 1, width 1, height 1, topmost 1]; was Unknown_431CA0

#endif // W32WINDOW_H
