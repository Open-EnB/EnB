// Earth & Beyond client (reconstruction): app\shared\unknown_4914c0.cpp (PROVISIONAL, D137). Notes at the end of the file.
#include <math.h>
#include "unknown_4914c0.h"
#include "ww3d.h"

float Unknown_B721A0 = 1.0f;	// 0xB721A0: the device width / 640  // NAME 1: neutral (D10)
float Unknown_B721A4 = 1.0f;	// 0xB721A4: the device height / 480  // NAME 1: neutral (D10)
bool Unknown_BE34D0;			// 0xBE34D0: set, the scales stay as they are  // NAME 1: neutral (D10)

// 0x4914C0
void Unknown_4914C0()	// NAME 1 neutral: a filler kept (the name reaches symbols.json); it sets the device scales, proposed Update_Device_Scale
{
	int width;	// NAME 2 builder
	int height;	// NAME 2 builder
	int bits;	// NAME 2 builder
	bool windowed;	// NAME 2 builder

	WW3D::Get_Device_Resolution(width, height, bits, windowed);
	if ((float)width > 0.0f && (float)height > 0.0f) {
		Unknown_B721A0 = (float)width * (1.0f / 640.0f);
		Unknown_B721A4 = (float)height * (1.0f / 480.0f);
	}
}

// 0x491550
void Unknown_491550(float *x, float *y)	// NAME 1 neutral [x 2, y 2]: a filler kept (the name reaches symbols.json); it snaps a point to whole device pixels, proposed Snap_To_Device_Pixels
{
	if (!Unknown_BE34D0) {
		Unknown_4914C0();
	}
	*x = Unknown_B721A0 * *x;
	*y = Unknown_B721A4 * *y;
	*x = (float)floor(*x);
	*y = (float)floor(*y);
	*x = *x / Unknown_B721A0;
	*y = *y / Unknown_B721A4;
}

/*
**	Reconstruction notes
**
**	The object lies between unknown_490900.cpp (the viewer settings, 0x490900-0x491290) and proj_man.cpp (its guarded
**	MIN_STATIC_SHADOW_COS_HALF_THETA initialiser 0x491660, cos at 0xBE34D4). Its boundary is the client's .data: the two
**	scales 0xB721A0 / 0xB721A4 (1.0 each) lie behind the 'Settings' key names 0xB72048-0xB7219C that the INI loader
**	0x4909D0 reads, and VC6 puts an object's plain .data in front of its string literals, so the scales are not that
**	object's; proj_man.cpp's first literal follows them at 0xB721AC (8 bytes and the link's pad). The flag 0xBE34D0
**	(bss) stands in front of proj_man.cpp's cos. No __FILE__, no assert. The device scale 0x4914C0 (no caller) is
**	inlined into 0x491550, which snaps a point to whole device pixels.
**	PLACEMENT: provisional (D137): a neutral name between unknown_490900.cpp and proj_man.cpp.
*/
