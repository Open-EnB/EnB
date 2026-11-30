// Earth & Beyond client (reconstruction): app\dbgmgr\dbgmgr.h, the debug log of dbgmgr.cpp
// (e:\build\beta\G\app\dbgmgr\dbgmgr.cpp). The client holds no string of this header: its name follows the .cpp's
// (NAME 2). One declaration of each function other files call (audit 2026-11-29, item #2).
#ifndef DBGMGR_H  // NAME 2 builder [dbgmgr.h]: named after dbgmgr.cpp, the file that defines these
#define DBGMGR_H

void Unknown_509C40(int type, const char *buf);	// 0x509C40: the log's output (WWDebug's handler 0x509C10 and the print forms)  // NAME 1 [Unknown_509C40, type, buf]: neutral (D10)
void Unknown_Debug_Printf(const char *format, ...);	// 0x509DC0 (D38)  // NAME 1 [Unknown_Debug_Printf, format 2 builder]: neutral (D10)
void Unknown_Debug_Print(const char *text);	// 0x509E30: the log line  // NAME 1 [Unknown_Debug_Print, text 2 builder]: neutral (D10)
void Unknown_509E70();	// 0x509E70: opens the log ('Earth and Beyond')  // NAME 1 [Unknown_509E70]: neutral (D10)
void Unknown_509EB0();	// 0x509EB0: closes it (the allocation count assert, WWMemoryLog's Release_Log)  // NAME 1 [Unknown_509EB0]: neutral (D10)
void Unknown_Debug_Begin_Step(const char *buf);	// 0x509EF0: WinMain's step log  // NAME 1 [Unknown_Debug_Begin_Step, buf 2 builder]: neutral (D10)
void Debug_End_Step(const char *buf);	// 0x50A1E0  // NAME 3 agree qwen+sonnet [buf 2 builder]; was Unknown_Debug_End_Step

#endif // DBGMGR_H
