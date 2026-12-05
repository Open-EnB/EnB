// Earth & Beyond client (reconstruction): app\client\unknown_585920.h, the pull and choice helpers of
// unknown_585920.cpp (0x585920 .. 0x585FB0, the point-to-screen 0x585FD0 and the blend weights 0x5860B0; the .cpp's
// name and placement are interim, D137). One definition of each class, the union of the copies ui_avatr.cpp,
// ui_avatar_cust.cpp, ui_ship_cust.cpp, ui_shipcust.cpp, ui_starbase_light.cpp and ui_debug_light.cpp held
// (audit 2026-11-29, item #2): unknown_585920.cpp's members, ui_avatr.cpp's inline Show and the inline getters.
#ifndef UNKNOWN_585920_H  // NAME 1 [unknown_585920.h]: named after unknown_585920.cpp, whose name is provisional
#define UNKNOWN_585920_H

#include "rendobj.h"
#include "gadget.h"
#include "unknown_671300.h"

class CameraClass;
class Vector2;
class Vector3;

// ui_avatr.cpp's pull: a gadget with its pull model (0x10 bytes; the avatar window's +0x160 / +0x16C / +0x180)
class UIAvatrPullClass	// NAME 1: neutral (D10), as ui_avatr.cpp's
{
public:
	UIAvatrPullClass();									// 0x585920	// NAME 2 builder
	~UIAvatrPullClass();								// 0x585950	// NAME 2 builder
	void Unknown_5859A0();								// 0x5859A0 (the pull model onto the gadget's box centre)	// NAME 1 neutral
	void Unknown_585A80();								// 0x585A80 (the gadget's model and the pull shown)	// NAME 1 neutral
	void Hide();								// 0x585AC0 (the gadget's model and the pull hidden)	// NAME 3 agree qwen+sonnet; was Unknown_585AC0
	void Unknown_585B00(float delta);					// 0x585B00 (+0x0C moved, wrapping in 0 .. 1)  // NAME 3 agree qwen+sonnet [delta, Unknown_585B00 1 neutral]: neutral
	void Show(bool on)		// NAME 1 [on 2 builder]: neutral (D10): inline (ui_avatr.cpp's 0x556630)
	{
		Gadget->Enable(on);
		Gadget->Unknown_8C(!on);
		Pull->Set_Hidden(!on);
	}

	Unknown_671300Class *Gadget;								// +0x00  // NAME 3 agree qwen+sonnet: neutral (D10), ui_ship_cust.cpp's copy's score
	RenderObjClass *Pull;								// +0x04  // NAME 2: what ui_avatr.cpp's 0x556290 puts there
	bool Unknown08;										// +0x08 (dragged)	// NAME 1 neutral
	float Unknown0C;									// +0x0C (0.5)	// NAME 1 neutral
};

// ui_avatr.cpp's choice (its +0x2DC .. +0x2F4; ui_avatar_cust.cpp's +0x368 .. +0x378 are the same class)
class UIAvatrUnknown2ECStruct	// NAME 1: neutral (D10), as ui_avatr.cpp's
{
public:
	UIAvatrUnknown2ECStruct(RenderObjClass *model, const char *name, const char *texture, const char *part, bool two_digits);	// 0x585B50 (0x24 bytes)  // NAME 1 [model, name, texture, part, two_digits, UIAvatrUnknown2ECStruct 1 neutral]: what ui_avatr.cpp's 0x559900 passes
	~UIAvatrUnknown2ECStruct();							// 0x585BF0 (ui_avatr.cpp's 0x559F30)	// NAME 1 neutral
	void Unknown_585C90();								// 0x585C90 (the next choice, wrapping to 0)	// NAME 1 neutral
	void Unknown_585CC0();								// 0x585CC0 (the previous choice, wrapping to +0x20)	// NAME 1 neutral
	void Set_Choice(int choice);					// 0x585CF0 (+0x18 set)  // NAME 3 agree qwen+sonnet [choice 3 agree qwen+sonnet]; was Unknown_585CF0: neutral
	void Unknown_585D10();								// 0x585D10 (+0x20: how many '%s%02d' models, or '%s%02d.tga' textures, exist)	// NAME 1 neutral
	void Enable_Gadgets();								// 0x585F30 (both gadgets' slot +0x40 on)	// NAME 3 agree qwen+sonnet; was Unknown_585F30
	void Disable_Gadgets();								// 0x585F60 (both gadgets' slot +0x40 off)	// NAME 3 agree qwen+sonnet; was Unknown_585F60
	void Unknown_585F90();								// 0x585F90 (empty)	// NAME 1 neutral
	void Unknown_585FB0();								// 0x585FB0 (empty)	// NAME 1 neutral
	int Get_Value() { return(Unknown18); }				// inline: the choice (ui_avatar_cust.cpp's 0x54EAD0 / 0x54CBC0 / 0x54E950, ui_avatr.cpp's 0x559010 / 0x5591E0)  // NAME 3 agree qwen+sonnet; was Get_Unknown18: neutral (D10)
	int Get_Unknown20() { return(MaxChoice); }			// inline: how many head types 0x558170 picks from (ui_avatr.cpp's 0x557290)  // NAME 1 [Get_Unknown20]: neutral (D10)
	GadgetClass *Gadgets[2];							// +0x00 (0x585BF0 destroys them)	// NAME 3 agree qwen+sonnet; was Unknown00
	RenderObjClass *Unknown08;							// +0x08 (the window's model, referenced)	// NAME 1 neutral
	char *Unknown0C;									// +0x0C (the models' name)	// NAME 1 neutral
	char *TextureName;									// +0x10 (the textures' name)	// NAME 3 agree qwen+sonnet; was Unknown10
	char *Unknown14;									// +0x14 (the part: 'HEAD', 'HAIR', 'BEARD', 'FACE', 'TATTOO', ...)	// NAME 1 neutral
	int Unknown18;										// +0x18 (the choice)
	bool TwoDigits;										// +0x1C ('%s%02d00' instead of '%s%02d')	// NAME 3 agree qwen+sonnet; was Unknown1C
	int MaxChoice;										// +0x20 (the last choice)	// NAME 3 agree qwen+sonnet; was Unknown20
};

void Unknown_585FD0(CameraClass *camera, const Vector3 &point, Vector3 *screen);	// 0x585FD0 (cdecl): a point to the screen through the camera's view plane, z < 0 in front (ui_starbase.cpp's 0x63F490)  // NAME 1 [Unknown_585FD0, camera, point, screen]: neutral (D10)
void Unknown_5860B0(float *weights, Vector2 uv);	// 0x5860B0 (cdecl): five blend weights from a point (u, v) in 0 .. 1  // NAME 1 [Unknown_5860B0, weights, uv]: neutral (D10)

#endif // UNKNOWN_585920_H
