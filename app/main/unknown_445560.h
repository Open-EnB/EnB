// Earth & Beyond client (reconstruction): app\main\unknown_445560.h, the version and build strings of
// unknown_445560.cpp (0x445560-0x4456C0; the .cpp's name is provisional, NAME 1). One declaration of each, and the
// version struct 0x4456C0 returns (audit 2026-11-29, item #2: main_client.cpp and tsk_login.cpp declared their own).
#ifndef UNKNOWN_445560_H  // NAME 1 [unknown_445560.h]: named after unknown_445560.cpp, whose name is provisional
#define UNKNOWN_445560_H

struct VersionStruct							// NAME 3 agree qwen+sonnet; was Unknown_VersionStruct: two ints (tsk_login.cpp reads Major / Minor of 0x4456C0's)
{
	VersionStruct(int major = 0, int minor = 0) : Major(major), Minor(minor) {}	// NAME 1 [major, minor, VersionStruct 2 builder]: its members
	int Major;											// NAME 3 agree qwen+sonnet: tsk_login.cpp's
	int Minor;											// NAME 3 agree qwen+sonnet: tsk_login.cpp's
};

extern unsigned long Unknown_BDBE4C;	// 0xBDBE4C: WinMain's GetTickCount at start-up  // NAME 1 [Unknown_BDBE4C]: neutral (D10)
const char *Get_Build_Time();	// 0x445560: string resource 1  // NAME 5 thunk confirmed; was Unknown_445560: the family Get_Build_Time / _Date / _User (0x4455C0) / _Platform (0x4455F0) / _Type, each `const char *`: four slots hit only so (`char *` misses), 0x445590's bucket is the same either way; this one 1 hit of 6 names tried, chance 0.004 (AP2, run 2026-12-04)
const char *Get_Build_Date();	// 0x445590: string resource 2  // NAME 5 thunk confirmed; was Unknown_445590: const as its family (Get_Build_Time's note)
const char *Get_Build_Type();	// 0x445610: 'Release'  // NAME 5 thunk confirmed; was Unknown_445610: chance 0.0021 (SL, run 2026-12-04), const as its family (Get_Build_Time's note)
VersionStruct *Unknown_4456C0();	// 0x4456C0: the client's version (0xBDBE78)  // NAME 1 [Unknown_4456C0]: neutral (D10)

#endif // UNKNOWN_445560_H
