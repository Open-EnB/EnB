// Earth & Beyond client (reconstruction): app\main\unknown_4441e0.h, the global random generators of
// unknown_4441e0.cpp (initialisers 0x4441E0-0x444240; the .cpp's name is provisional, NAME 1, D137). One
// declaration of each generator other files use (audit 2026-11-29, item #2).
#ifndef UNKNOWN_4441E0_H  // NAME 1 [unknown_4441e0.h]: named after unknown_4441e0.cpp, whose name is provisional
#define UNKNOWN_4441E0_H

#include "random.h"

extern RandomClass GlobalRandom;	// 0xBDBB84 (initialiser 0x4441E0)  // NAME 2 builder: provisional, the general generator (80 readers); bssorder.py: gives the client's .bss order of unknown_4441e0.obj (0xBDADC8, 0xBDB1B8, 0xBDB1C0, this 0xBDBB84: S 3520, slot 4224); was TheRandom, Unknown_BDBB84
extern Random2Class ClientRandom;	// 0xBDADC8 (initialiser 0x444200)  // NAME 2 builder: provisional, the sound picks' and ship animations' generator; bssorder.py: gives the client's .bss order; was Unknown_BDADC8
extern Random4Class The_Camera_Random;	// 0xBDB1C0 (initialiser 0x444240)  // NAME 3 agree qwen+sonnet; was Unknown_BDB1C0: neutral (D10)

#endif // UNKNOWN_4441E0_H
