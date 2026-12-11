// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown (no __FILE__ or assert in its object; the file name is the thunk-order class name).
**	PLACEMENT: provisional (D137): the file name, split_string_font, is the class's thunk-order name (the object's
**	seven thunk slots hash to SplitStringFontClass) and sorts between split_string.obj and symbol_substitution.obj,
**	where the object links (app\shared, in name order); a string, assert or link map naming the object 0x4FA8F0-0x4FAC0F
**	would settle it.
**
**	A SplitStringClass measured with a font (0x2C bytes, vtable 0xAECBAC): the widths come from the
**	font's slots +0x24 / +0x28 at a 640-wide screen, from the base's without a font. Built on the stack
**	by FontGroup 0x6CF930 and LineDisplayInterface::Add_Line 0x5A7690, among nine others.
*/


#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __SPLIT_STRING_FONT_H  // NAME 2 d24: header name follows the class's thunk-order name (provisional, D137)
#define __SPLIT_STRING_FONT_H

#include "split_string.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\client\font32bit.h"	// Font32Bit only: no hash_map (fontdatabase.h's), the client's object has no __stl_prime_list copy (.rdata 0xAECBAC)

class SplitStringFontClass : public SplitStringClass  // NAME 5 thunk confirmed: five of its seven thunk slots hash to SplitStringFontClass; was FontSplitStringClass
{
public:
	SplitStringFontClass(const RefCountPtr<Font32Bit> &font, const char *text = NULL, float width = 0.0f, unsigned int cursor = 0);	// 0x4FA8F0	// NAME 5 thunk probable [font 2, text 2, width 2, cursor 2]: slot 0x416ED7 hits with an unsigned int cursor
	virtual ~SplitStringFontClass();												// 0x4FA9F0 (deleting 0x4FA9C0)  // NAME 5 thunk confirmed: slots 0x410AAF, 0x40840E, 0x412CC9

	void Set_Font(const RefCountPtr<Font32Bit> &font);							// 0x4FAAC0  // NAME 2 builder [font 2]: what it does

protected:
	virtual float String_Width(const char *buff);									// slot +0x04, 0x4FAB30  // NAME 5 thunk confirmed [buff 2]; was Get_Text_Width: slot 0x40F682
	virtual float Char_Width(char c);											// slot +0x08, 0x4FAB70  // NAME 2 builder [c 2]; was Get_Char_Width: thunk slot 0x40B302 misses in every form tried

	RefCountPtr<Font32Bit> Font;													// +0x28  // NAME 2: what it holds
};

#endif // __SPLIT_STRING_FONT_H
