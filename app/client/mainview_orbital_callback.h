// Earth & Beyond client (reconstruction): app\client\mainview_orbital_callback.h, the main view's callback for its
// OrbitalManagerClass (orbitalmanager.cpp's ViewInterface, +0x1D0: the orbital scene and the sector's number). mainview.cpp
// news it (0x50BA60) and defines its two slots; orbitalmanager.cpp calls them and deletes it (no destructor slot).
// scriptedmovie.cpp's ScriptedMovieOrbitalCallbackClass (table 0xB07CFC) is laid out alike and passed as this type. A
// two-slot abstract base for both compiles to the same bytes (appfile, 2026-11-30), but OrbitalManagerClass then takes the base
// and orbitalmanager.h's changed declaration loses frameint.cpp's 0x53EB00 in the full verify (a cross-file tie-break).
// PLACEMENT: provisional (D137): the client names no header; mainview.cpp is the class's owner (its table, its constructor)
#ifndef MAINVIEW_ORBITAL_CALLBACK_H  // NAME 1 [mainview_orbital_callback.h]: provisional, after the class it declares
#define MAINVIEW_ORBITAL_CALLBACK_H

class MainViewClass;
class SimpleSceneClass;

// the orbitals' callback (table 0xAED01C: 0x50C2B0 / 0x50C2D0, 8 bytes)
class MainViewOrbitalCallbackClass	// NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	MainViewOrbitalCallbackClass(MainViewClass *view) : View(view) {}	// NAME 3 agree qwen+sonnet [view 1]: neutral
	virtual SimpleSceneClass *Unknown_00();			// 0x50C2B0 (inline in mainview.cpp: the orbital scene)  // NAME 1 neutral
	virtual unsigned Unknown_04();					// 0x50C2D0 (inline in mainview.cpp: the sector)  // NAME 1 neutral
	MainViewClass *View;							// +0x04  // NAME 2: what it holds
};

#endif // MAINVIEW_ORBITAL_CALLBACK_H
