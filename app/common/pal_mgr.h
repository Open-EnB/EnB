// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Common\pal_mgr.h (name assumed from pal_mgr.cpp; no assert
**	names it)
**
**	Public and secret palette loader and sampler (pal_mgr.cpp, 0x848130-0x848C61).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __PAL_MGR_H  // NAME 2 d24 [pal_mgr.h]: header name assumed from the client's pal_mgr.cpp
#define __PAL_MGR_H

#include <vector>

class Vector3;
struct PaletteImageClass;

// The palette lists and their loader: class statics by the guarded atexit destructors 0x848170 / 0x848200 (guard
// 0xBF3F78 bits 1, 2); Init and Shutdown by the thunk order (0x408D9B, 0x402108).
class PaletteManagerClass  // NAME 5 thunk probable: ?Init@PaletteManagerClass@@SAXXZ and ?Shutdown@PaletteManagerClass@@SAXXZ land in their slots' near parts
{
public:
	static void Init(void);			// 0x848250: palette_public.ini / palette_secret.ini's PAL%02d images  // NAME 5 thunk probable: bucket 5294 in slot 0x408D9B's near part 5292-5296; was Load_Palettes
	static void Shutdown(void);		// 0x848810: both lists cleared  // NAME 5 thunk probable: bucket 696 in slot 0x402108's near part 693-696; was Unknown_848810
	static void Sample_Public_Palette(int palette, float u, float v, Vector3 *rgb);	// 0x8488A0  // NAME 2 builder [palette 5 assert, u 2, v 2, rgb 5 assert]; a class static by its FAIL_IF text 'palette > (int) Public_Palettes.size()' (the list unqualified); was Unknown_8488A0: the public palette's colour at (u, v); palette, rgb the FAIL_IF texts 'palette < 0', '!rgb'
	static void Sample_Secret_Palette(int palette, float u, float v, Vector3 *rgb);	// 0x848A10  // NAME 2 builder [palette 5 assert, u 2, v 2, rgb 5 assert]; was Unknown_848A10: the secret palette's colour at (u, v); palette, rgb the FAIL_IF texts 'palette < 0', '!rgb'

	static std::vector<PaletteImageClass *> Public_Palettes;	// 0xBF3F58  // NAME 2 builder: palette_public.ini's PAL%02d images
	static std::vector<PaletteImageClass *> Secret_Palettes;	// 0xBF3F68  // NAME 2 builder: palette_secret.ini's PAL%02d images
};

#endif //__PAL_MGR_H
