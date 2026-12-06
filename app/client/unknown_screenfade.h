// Earth & Beyond client (reconstruction): app\client\unknown_screenfade.h, the screen fade and the letterbox of
// unknown_screenfade.cpp (0x7FF230-0x7FFBE0; the .cpp's name is provisional, NAME 1), which scriptedmovie.cpp calls.
// One declaration of each (audit 2026-11-29, item #2).
#ifndef UNKNOWN_SCREENFADE_H  // NAME 1 [unknown_screenfade.h]: named after unknown_screenfade.cpp, whose name is provisional
#define UNKNOWN_SCREENFADE_H

void Unknown_7FF230();	// 0x7FF230: the scripted movie view's constructor calls it (the renderer over the whole screen)  // NAME 1 [Unknown_7FF230]: neutral (D10)
void Unknown_7FF3A0();	// 0x7FF3A0: the scripted movie view's destructor calls it  // NAME 1 [Unknown_7FF3A0]: neutral (D10)
void Unknown_7FF3D0();	// 0x7FF3D0: one frame on (the fades moved, the fade quad, the letterbox's bars)  // NAME 1 [Unknown_7FF3D0]: neutral (D10)
void Unknown_7FF810();	// 0x7FF810: their render  // NAME 1 [Unknown_7FF810]: neutral (D10)
void Unknown_7FF830(bool on, float time);	// 0x7FF830: the letterbox in (on) or out over time seconds  // NAME 1 [Unknown_7FF830, on, time]: what Enable_Letterbox passes
void Set_Fade_Color(float red, float green, float blue, float time);	// 0x7FFA30: the fade's colour; floats, not Vector3: the client pushes each channel (0x808880; the view's constructor 0x8000C0 pushes four zeros), a Vector3 by value or by reference loses 0x808880 and 0x8000C0  // NAME 2 builder [red 2, green 2, blue 2, time 2]; was Unknown_7FFA30 (thunk order: Set_Fade_Color / Set_Screen_Fade_Color miss, and 24 name x MMMM / Vector3 forms miss)
void Unknown_7FFBE0(float opacity, float time);	// 0x7FFBE0: the fade's opacity  // NAME 1 [Unknown_7FFBE0, opacity, time]: what Set_Screen_Fade_Opacity passes

#endif // UNKNOWN_SCREENFADE_H
