// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\dynamic_window_text.h (name assumed from
**	dynamic_window_text.cpp, whose __FILE__ is 0xB76DB8; the client holds no string of this header)
**
**	A dynamic window's line of text: a FontSys shown as the element's render object (table
**	0xAED9CC, 0x50 bytes; constructor 0x51D500, destructor 0x51D600; made by Create 0x51D290).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef DYNAMIC_WINDOW_TEXT_H  // NAME 2 d24 [dynamic_window_text.h]: header name assumed from the client's dynamic_window_text.cpp
#define DYNAMIC_WINDOW_TEXT_H

#include "dynamic_window_render_object.h"
#include <string>

class FontSys;

class TextDynamicWindow : public RenderObjectDynamicWindow  // NAME 5 thunk confirmed; was DynamicWindowTextClass
{
public:
	TextDynamicWindow(const RefCountPtr<FontSys> &font, unsigned int flags);			// 0x51D500  // NAME 3 agree qwen+sonnet [font 1 neutral, flags 1 neutral]: 'Font'; the base's
	virtual ~TextDynamicWindow();																// +0x04 0x51D600 (deleting 0x51D5D0)  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv

	static RefCountPtr<TextDynamicWindow> Create(const std::string &font_name, const std::string &text, unsigned int flags);	// 0x51D290 (FAIL_IF 'font_name.empty()', '!font')  // NAME 2 builder [font_name 5 assert, text 2, flags 2]: FAIL_IF font_name.empty(), FontSys initial text and window flags
	void Set_Text(const std::string &text);															// 0x51D690 (FAIL_IF '!Font'; FontSys::Change_Text)  // NAME 5 thunk confirmed [text 2]: 0x51D690

protected:
	RefCountPtr<FontSys> Font;																// +0x4C (FAIL_IF '!Font')
};

#endif
