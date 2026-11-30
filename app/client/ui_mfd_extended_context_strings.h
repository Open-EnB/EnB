// Earth & Beyond client (reconstruction): app\client\ui_mfd_extended_context_strings.h (the client's
// ui_mfd_extended_context_strings.cpp per its asserts; this header's name is provisional, NAME 1)
#ifndef UI_MFD_EXTENDED_CONTEXT_STRINGS_H  // NAME 1 [ui_mfd_extended_context_strings.h]: provisional header name
#define UI_MFD_EXTENDED_CONTEXT_STRINGS_H

#include <string>
#include <vector>
#include "ui_mfd_extended_context_base.h"	// not ui_mfd_extended_context.h: the client's object has no PermStringInit

class FontSys;

// A panel of text lines (vtable 0xAF39FC, slots +0x14..+0x1C pure): one FontSys per named string template
class UIMFDExtendedContextStringsClass : public UIMFDExtendedContextClass	// NAME 3 agree qwen+sonnet: (2 d24) / D24 class-from-file for ui_mfd_extended_context_strings.cpp
{
public:
	UIMFDExtendedContextStringsClass(ClientObjectClass *co, MFDInterface *owner);	// 0x5C1090 (co unused)  // NAME 3 agree qwen+sonnet [co 2 builder, owner 2 builder]: what its subclass passes
	virtual ~UIMFDExtendedContextStringsClass();		// 0x5C1110 (deleting 0x5C10E0)
	virtual void Unknown_08();							// +0x08 0x5C17D0 (the fonts into the display's scene)
	virtual void Unknown_0C();							// +0x0C 0x5C18F0 (and out)
	virtual void Unknown_10();							// +0x10 0x5C1970 (the changed lines' text)
	virtual std::string Get_String_Name(int index) = 0;	// +0x14 (empty: no more lines)  // NAME 3 agree qwen+sonnet; was Get_Font_Name: what it returns
	virtual bool Line_Changed(unsigned int line_index) = 0;	// +0x18  // NAME 2: what it returns; NAME 5 [line_index]: the client's assert
	virtual std::string Get_Line_Text(unsigned int line_index) = 0;	// +0x1C  // NAME 3 agree qwen+sonnet [line_index 5 assert]: what it returns / the client's assert

	void Create_Fonts();								// 0x5C1220  // NAME 2: what it does
	void Set_Texts();									// 0x5C1670  // NAME 2: what it does
	unsigned int Get_Line_Count();						// 0x5C1B30  // NAME 3 agree qwen+sonnet: what it returns

	std::vector<FontSys *> Fonts;						// +0x0C  // NAME 5: the client's assert 'Fonts.size() == StringEmpty.size()'
	std::vector<bool> StringEmpty;						// +0x1C  // NAME 5: the client's assert
	int NonEmptyLineCount;									// +0x2C (the lines that aren't empty)  // NAME 3 agree qwen+sonnet; was UnknownCount: neutral (D10)
};

#endif
