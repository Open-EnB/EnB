// Earth & Beyond client (reconstruction): app\client\mainview_orbital_callback.h, the main view's callback for its
// OrbitalManagerClass (orbitalmanager.cpp's ViewInterface, +0x1D0: the orbital scene and the sector's number). mainview.cpp
// news it (0x50BA60) and defines its two slots; orbitalmanager.cpp calls them and deletes it (no destructor slot).
// PLACEMENT: provisional (D137): the client names no header; mainview.cpp is the class's owner (its table, its constructor)
#ifndef MAINVIEW_ORBITAL_CALLBACK_H  // NAME 1 [mainview_orbital_callback.h]: provisional, after the class it declares
#define MAINVIEW_ORBITAL_CALLBACK_H

#include "..\shared\orbitalmanager.h"	// OrbitalManagerViewInterfaceClass

class MainViewClass;
class SimpleSceneClass;

// the orbitals' callback (table 0xAED01C: 0x50C2B0 / 0x50C2D0, 8 bytes)
class MainViewOrbitalCallbackClass : public OrbitalManagerViewInterfaceClass	// NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	MainViewOrbitalCallbackClass(MainViewClass *view) : View(view) {}	// NAME 3 agree qwen+sonnet [view 1]: neutral
	virtual SimpleSceneClass *Get_Orbital_Scene();	// 0x50C2B0 (inline in mainview.cpp)  // NAME 2 builder; was Unknown_00
	virtual unsigned Get_Sector();					// 0x50C2D0 (inline in mainview.cpp)  // NAME 2 builder; was Unknown_04
	MainViewClass *View;							// +0x04  // NAME 2: what it holds
};

#endif // MAINVIEW_ORBITAL_CALLBACK_H
