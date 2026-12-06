// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\textgadg.h (name assumed from textgadg.cpp, whose
**	__FILE__ is 'e:\build\beta\G\app\Client\textgadg.cpp'; the client holds no string of this header)
**
**	The UI kit's text gadgets (the edit boxes): TextGadgetClass (table 0xAFD980, constructor 0x6AA000,
**	0x44 bytes: the text in a StringEditClass, the active box '_ActiveUI' 0xBE66C0) and FontSysEditGadget over
**	it (table 0xAFDA10, constructor 0x6AA810, 0x80 bytes: the text drawn by a FontSys on a model,
**	with a cursor). The login screen's name and password boxes are FontSysEditGadget. Declared as far as
**	textgadg.cpp and its callers use them (D10).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __TEXTGADG_H  // NAME 2 d24 [textgadg.h]: header name assumed from the client's textgadg.cpp
#define __TEXTGADG_H

#include "gadget.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\wwmath\aabox.h"

class StringEditClass;
class FontSys;
class FontSysCursor;
class Font32Bit;

// The text gadgets' flags (the constructors' flags argument, FontSysEditGadget +0x7C): constants in .rdata
// 0xB08C90-0xB08CC4 (1, 2, 4 ... 0x1000, then 0x2C0), defined in stredit.cpp (its .rdata place; textgadg.cpp loads them)
extern const int Unknown_B08C90;			// 0xB08C90 (0x1)  // NAME 1: neutral (D10)
extern const int Unknown_B08C94;			// 0xB08C94 (0x2)  // NAME 1: neutral (D10)
extern const int Unknown_B08C98;			// 0xB08C98 (0x4: StringEditClass's digits)  // NAME 1: neutral (D10)
extern const int TextGadgetFlags;			// 0xB08C9C (0x8)  // NAME 3 agree qwen+sonnet; was Unknown_B08C9C: neutral (D10)
extern const int Unknown_B08CA0;			// 0xB08CA0 (0x10)  // NAME 1: neutral (D10)
extern const int Unknown_B08CA8;			// 0xB08CA8 (0x40: StringEditClass's enter flag)  // NAME 1: neutral (D10)
extern const int Unknown_B08CAC;			// 0xB08CAC (0x80: the cursor's last argument)  // NAME 1: neutral (D10)
extern const int Unknown_B08CB0;			// 0xB08CB0 (0x100: the text's x offset from the box)  // NAME 1: neutral (D10)
extern const int Unknown_B08CB4;			// 0xB08CB4 (0x200)  // NAME 1: neutral (D10)
extern const int Unknown_B08CB8;			// 0xB08CB8 (0x400: the text scrolled to fit the box)  // NAME 1: neutral (D10)
extern const int Unknown_B08CBC;			// 0xB08CBC (0x800: the model as given, not its top container)  // NAME 1: neutral (D10)
extern const int Unknown_B08CC0;			// 0xB08CC0 (0x1000: the cursor blinks)  // NAME 1: neutral (D10)
extern const int TEXT_GADGET_FLAGS;			// 0xB08CC4 (0x2C0: the login boxes' flags)  // NAME 3 agree qwen+sonnet; was Unknown_B08CC4: neutral (D10)

class TextGadgetClass : public GadgetClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	TextGadgetClass(int length, unsigned int flags, const char *chars);	// 0x6AA000 (two StringEditClass of the length)  // NAME 1 neutral [length 1, flags 1, chars 1, TextGadgetClass 2]: what FontSysEditGadget passes (StringEditClass's)
	protected: virtual ~TextGadgetClass(); public:										// +0x00 0x6AA140 (deleting 0x6AA110)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual bool Action(KernelEventClass *event, float x, float y, unsigned int mask);	// +0x2C 0x6AA200 (the keys: tab, enter, escape, the rest to the edit buffer)	// NAME 2 builder [event 2, x 2, y 2, mask 2]; was Unknown_2C
	virtual bool Is_Over(float x, float y) { return(false); }		// +0x30 0x65C920 (folded)  // NAME 5: thunk order confirmed, binary.md 5.11
	virtual void Activate(bool on);									// +0x74 0x6AA720 (G_ASSERT '_ActiveUI == this': the input focus)  // NAME 5 thunk confirmed [on 2]; was Unknown_74: NS3 2026-12-04: +0x74 TextGadgetClass / FontSysEditGadget, 2 of 2 members land, chance 9.5e-4 over 1,130 names (joint with the class 5.5e-6)

	void Unknown_6AA340(char *print, int s_size, int *cursorpos, bool *insert, const char *prompt, bool password);	// 0x6AA340 (the text to draw: the prompt, then the text or its stars)  // NAME 2 builder [print, s_size, cursorpos, prompt]: the asserts'; NAME 1 [insert, password]: what 0x6AAD10 passes
	void Set_Text(const char *text, bool append);						// 0x6AA570  // NAME 3 agree qwen+sonnet [text 1 neutral, append 1 neutral]: what it does / neutral
	void Unknown_6AA5F0();												// 0x6AA5F0 (Hidden gets a star per character; no caller: inlined in 0x6AA340)
	int Get_Text_Length();												// 0x6AA690  // NAME 2: what it does
	char *Get_Text();													// 0x6AA6C0 (a copy, deleted by the caller)  // NAME 3 agree qwen+sonnet: what it does
	char *Get_Hidden_Text();											// 0x6AA6F0 (a copy of the stars)  // NAME 2: what it does
	void Set_Has_Text(bool on) { TextChanged = on; }					// (the petition boxes: one load of the gadget per call, 0x5D4890 / 0x5D6BC0)  // NAME 3 agree qwen+sonnet [on 3 agree]; was Set_Unknown3B: neutral (D10)
	bool Has_Text() { return(TextChanged); }							// (inline: the petition box's 0x5D6EE0 tests it before appending)  // NAME 2 builder: Set_Has_Text's flag
	StringEditClass *Edit;													// +0x30 (the text)  // NAME 2: what it holds
	StringEditClass *PasswordEdit;												// +0x34 (the password's stars, 0x6AA5F0)  // NAME 3 agree qwen+sonnet; was Hidden: what it holds
	bool Dirty;														// +0x38 (0x6AAD10 redraws and clears it)  // NAME 3 agree qwen+sonnet; was Changed: what 0x6AAD10 does with it
	bool EnterPressed;														// +0x39 (tab with no next box: ui_login.cpp clears it)	// NAME 3 agree qwen+sonnet; was Unknown39
	bool EscapePressed;														// +0x3A (escape)	// NAME 3 agree qwen+sonnet; was Unknown3A
	bool TextChanged;														// +0x3B (a key changed the text: the focus keeps it)	// NAME 3 agree qwen+sonnet; was Unknown3B
	bool Active;														// +0x3C (slot +0x74's)  // NAME 2: what slot +0x74 sets
	TextGadgetClass *Next;											// +0x40 (tab moves the focus to it)  // NAME 2: what slot +0x2C does with it

	static TextGadgetClass *_ActiveUI;								// 0xBE66C0  // NAME 5: the assert's
};

class FontSysEditGadget : public TextGadgetClass  // NAME 5 thunk confirmed; was UnknownTextGadgetClass: 5 of 6 slots land, chance 3.6e-15 per class, x 27M names x 39 classes 3.7e-6 (NS3 2026-12-04)
{
public:
	FontSysEditGadget(InterfaceMemberClass *iface, int length, const char *string_name, RenderObjClass *model, unsigned int flags, const char *chars);	// 0x6AA810  // NAME 1 neutral [string_name 5 assert, iface 1, length 1, model 1, flags 1, chars 1]: string_name the assert's; the rest what ui_login.cpp passes (chars: StringEditClass's)
	virtual ~FontSysEditGadget();											// +0x00 0x6AAB60 (deleting 0x6AAB30)  // NAME 5 thunk confirmed
	virtual void Unknown_28(LayerClass *layer);							// +0x28 0x6AB0F0 (the cursor into the layer's scene)  // NAME 3 agree qwen+sonnet [layer]: what the windows pass
	virtual void Get_Bounding_Box(AABoxClass &box) const;							// +0x64 0x6AB080 (the text's bounding box)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Activate(bool on);									// +0x74 0x6AACD0 (off: the cursor hidden)  // NAME 5 thunk confirmed [on 2]; was Unknown_74: NS3 2026-12-04: +0x74 TextGadgetClass / FontSysEditGadget, 2 of 2 members land, chance 9.5e-4 over 1,130 names (joint with the class 5.5e-6)

	void Update();												// 0x6AAD10 (every frame: G_ASSERT 'font', FAIL_IF 'max >= 255': the text redrawn, the cursor blinked)	// NAME 3 agree qwen+sonnet; was Unknown_6AAD10
	void Set_Unknown58(float scale) { Unknown58 = scale; Dirty = true; }	// (+0x58 and +0x38 stored through one load: 0x5D4890, 0x5D6BC0, ui_log 0x5AB030)  // NAME 1: neutral (D10)
	static char *Wrap_Text(char *string, float pwidth, RefCountPtr<Font32Bit> &font, int &cp);	// 0x6AB190 (FAIL_IF 'pwidth <= 0.0f', G_ASSERT 'cp >= 0': the string clipped to the width around the cursor)	// NAME 5 thunk probable [pwidth 2, cp 2, string 1, font 1]; was Unknown_6AB190

	RefCountPtr<FontSys> Text;									// +0x44 (0x4E8 bytes, 0x6D47C0: string_name's style on the model)  // NAME 2: what it draws
	RefCountPtr<RenderObjClass> Model;									// +0x48  // NAME 3 agree qwen+sonnet: the constructor's model
	RefCountPtr<FontSysCursor> Cursor;								// +0x4C (fontsys_cursor.cpp's, 0x685680)  // NAME 3 agree qwen+sonnet: what it is
	char Unknown50;														// +0x50 (' ')
	char Unknown51;														// +0x51 (' ')
	unsigned int Unknown54;												// +0x54 (GetTickCount at the cursor's last blink)
	float Unknown58;													// +0x58 (1.0: the clip width's scale)
	bool Unknown5C;														// +0x5C (the password's: stars)
	AABoxClass Box;														// +0x60 (the model's named sub-object's bounding box)  // NAME 2: what it holds
	float Unknown78;													// +0x78 (the text's x inside the box)
	unsigned int TextFlags;													// +0x7C (the constructor's)  // NAME 2 builder; was Flags: as RA's EditClass::TextFlags (EDIT.H), so that GadgetClass::Flags stays visible
};

#endif // __TEXTGADG_H
