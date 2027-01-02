// Earth & Beyond client (reconstruction): app\Client\dynamic_window_text.cpp (__FILE__ 0xB76DB8). Notes at the end of the file.
#include "dynamic_window_text.h"
#include "fontmanager.h"
#include "..\shared\g_assert.h"


















RefCountPtr<TextDynamicWindow> TextDynamicWindow::Create(const std::string &font_name, const std::string &text, unsigned int flags)  // NAME 2 builder [font_name 5 assert, text 2, flags 2]: FAIL_IF font_name.empty(), FontSys initial text and window flags
{
	FAIL_IF(font_name.empty()) return NULL;

	RefCountPtr<FontSys> font = Create_NEW(new FontSys(font_name.c_str(), 0, text.c_str()));
	FAIL_IF(!font) return NULL;

	return Create_NEW(new TextDynamicWindow(font, flags));
}

TextDynamicWindow::TextDynamicWindow(const RefCountPtr<FontSys> &font, unsigned int flags) :
	RenderObjectDynamicWindow(flags),
	Font(font)
{
	Set_Render_Object(font);
}

TextDynamicWindow::~TextDynamicWindow()
{
}

void TextDynamicWindow::Set_Text(const std::string &text)  // NAME 5 thunk confirmed [text 2]: 0x51D690, FontSys::Change_Text
{
	FAIL_IF(!Font) return;
	Font->Change_Text(text.c_str(), 0);
	Invalidate();
}

/*
**	Reconstruction notes (DW1, 2026-11-01)
**
**	Client 0x51D290-0x51D74D: Create 0x51D290 (FAIL_IF 'font_name.empty()' on line 25, '!font' on 28; the
**	constructor inlined), the constructor 0x51D500, deleting destructor 0x51D5D0, destructor 0x51D600,
**	Set_Text 0x51D690 (FAIL_IF '!Font' on 46), then the template instances Create_NEW<TextDynamicWindow>
**	0x51D700 and ~RefCountPtr<FontSys> 0x51D730.
*/
