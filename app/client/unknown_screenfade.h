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
void Unknown_7FFA30(float red, float green, float blue, float time);	// 0x7FFA30: the fade's colour  // NAME 1 [Unknown_7FFA30, red, green, blue, time]: what Set_Screen_Fade_Color passes
void Unknown_7FFBE0(float opacity, float time);	// 0x7FFBE0: the fade's opacity  // NAME 1 [Unknown_7FFBE0, opacity, time]: what Set_Screen_Fade_Opacity passes

#endif // UNKNOWN_SCREENFADE_H
