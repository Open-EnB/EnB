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

class Vector3;

void Load_Palettes(void);										// 0x848250  // NAME 3 agree qwen+sonnet; was Unknown_848250: neutral (D10)
void Unknown_848810(void);										// 0x848810  // NAME 1: neutral (D10)
void Sample_Public_Palette(int palette, float u, float v, Vector3 *rgb);	// 0x8488A0  // NAME 2 builder [palette 5 assert, u 2, v 2, rgb 5 assert]; was Unknown_8488A0: the public palette's colour at (u, v); palette, rgb the FAIL_IF texts 'palette < 0', '!rgb'
void Sample_Secret_Palette(int palette, float u, float v, Vector3 *rgb);	// 0x848A10  // NAME 2 builder [palette 5 assert, u 2, v 2, rgb 5 assert]; was Unknown_848A10: the secret palette's colour at (u, v); palette, rgb the FAIL_IF texts 'palette < 0', '!rgb'

#endif //__PAL_MGR_H
