// Earth & Beyond client (reconstruction): app\shared\ (file name unknown). Notes at the end of the file.
// PLACEMENT: provisional (D137): named after the class's thunk-order name; it links between split_string.obj and
// symbol_substitution.obj, so its real name sorts between those two.
#include "split_string_font.h"


SplitStringFontClass::SplitStringFontClass(const RefCountPtr<Font32Bit> &font, const char *text, float width, unsigned int cursor) :
	SplitStringClass(NULL, 0, 0)
{
	Set_Font(font);
	if (text) {
		Split_String(text, width, cursor);
	}
}


SplitStringFontClass::~SplitStringFontClass()
{
	Split_String(NULL, 0, 0);
	Set_Font(NULL);
}


void SplitStringFontClass::Set_Font(const RefCountPtr<Font32Bit> &font)
{
	Font = font;
}


float SplitStringFontClass::String_Width(const char *buff)
{
	if (Font) {
		return Font->Get_Text_Width(buff, 640.0f);
	}
	return SplitStringClass::String_Width(buff);
}


float SplitStringFontClass::Char_Width(char c)
{
	if (Font) {
		return Font->Get_Char_Width(c, 640.0f);
	}
	return SplitStringClass::Char_Width(c);
}


/*
**	Reconstruction notes
**
**	client.exe 0x4FA8F0-0x4FAC0F: the constructor 0x4FA8F0 (deleting destructor 0x4FA9C0), the
**	destructor 0x4FA9F0, Set_Font 0x4FAAC0 (inlined in both: the destructor's Set_Font(NULL) is the
**	stack temporary of EH state 2), the width virtuals 0x4FAB30 / 0x4FAB70, RefCountPtr<Font32Bit>'s
**	destructor 0x4FABB0 (the instance this object emits) and the static initialiser 0x4FABF0 that
**	ends the object (the same as split_string.cpp's 0x4FA8C0).
*/
