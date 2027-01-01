// Earth & Beyond client (reconstruction): app\client\textgadg.cpp. Notes after the declarations.
#include <windows.h>
#include <string.h>
#include "textgadg.h"
#include "shared/auxdata/permstr.h"	// (its PermStringInitClass static: 0x6A9FB0, CRT entry 513)
#include "..\common\stredit.h"
#include "fontmanager.h"
#include "font32bit.h"
#include "fontsys_cursor.h"
#include "..\kernel\kernel.h"
#include "..\audio\soundlib.h"
#include "..\input\input.h"
#include "rendobj.h"
#include "layer.h"
#include "scene.h"
#include "ww3d.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
#include "..\shared\ro_funcs.h"	// the render-object helpers









typedef char Unknown_RefCountPtr_Scene_Size[sizeof(RefCountPtr<SceneClass>)];	// NAME 1: not the client's: instantiates RefCountPtr<SceneClass> so its friend Create_Peek (0x514960) is visible (VC6 injects a template's friends on instantiation, as sclient.cpp)

TextGadgetClass *TextGadgetClass::_ActiveUI = NULL;

/*
**	Reconstruction notes (textgadg.cpp, client 0x6AA000-0x6AB310; __FILE__ 0xB91874, asserts on the client's lines
**	194-564, D25: blank lines keep them there).
**
**	TextGadgetClass (0x6AA000-0x6AA810): the text in StringEditClass Edit (stredit.cpp: the edit buffer, the cursor,
**	the keys); Hidden holds a star per character for
**	the password box. Slot +0x74 moves the input focus ('_ActiveUI', 0xBE66C0) and the keyboard's text mode
**	(input.cpp's 0x42EE00, a bool here). Slot +0x2C takes the key events (mask 0x100) while active: tab to Next (or
**	Unknown39 when none), enter, escape (EscapePressed), the rest to Edit (TextChanged, Changed).
**	FontSysEditGadget (0x6AA810-0x6AB190): a FontSys (fontmanager.h, 0x4E8 bytes) named string_name on the model
**	(or its top container), the box of the model's sub-object named by the style's Attach, a cursor
**	(fontsys_cursor.cpp's FontSysCursor, 0x685680). 0x6AAD10 runs every frame: on Changed the text redrawn
**	(clipped to the box around the cursor, 0x6AB190; with flag 0x400 scrolled to fit the screen-scaled box), the
**	cursor moved; while active the cursor blinks at GetCaretBlinkTime (flag 0x1000).
**	The flags are extern constants in .rdata 0xB08C90-0xB08CC4 (1 ... 0x1000, 0x2C0): their file is not known; the tree
**	defines them in gadget.cpp (an interim place, since the stand-in build went, 2026-11-21).
**	0x6AB320- after this file ('TOOLTIPS', 'Interface_Tooltip_Delay') are tooltip.cpp's (its EH handlers follow this
**	file's at 0xAC14A9; tooltip.cpp in this tree).
*/

TextGadgetClass::TextGadgetClass(int length, unsigned int flags, const char *chars) :
	GadgetClass(KEYBOARD),
	Edit(NULL),
	PasswordEdit(NULL),
	Dirty(false),
	EnterPressed(false),
	EscapePressed(false),
	TextChanged(false),
	Active(false),
	Next(NULL)
{
	Edit = new StringEditClass(length, NULL, flags, chars);
	PasswordEdit = new StringEditClass(length, NULL, TEXT_GADGET_FLAGS, NULL);
}

TextGadgetClass::~TextGadgetClass()
{
	if (_ActiveUI == this) {
		Activate(false);
	}
	delete Edit;
	delete PasswordEdit;
}

bool TextGadgetClass::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [x 2, event 2, y 2, mask 2]; was Unknown_2C
{
	if ((mask & KEYBOARD) && Active) {
		if (!event->Is_Up()) {
			switch (event->Key) {
				case 9:
					SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
					Activate(false);
					if (Next != NULL) {
						Next->Activate(true);
					} else {
						EnterPressed = true;
					}
					break;
				case 0x0D:
					SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
					Activate(false);
					break;
				case 0x1B:
					SoundLibrary::Play_2D_Sound("Roll_Select02b.wav", 2);
					Activate(false);
					EscapePressed = true;
					break;
				default:
					SoundLibrary::Play_2D_Sound("fontclick.wav", 2);
					if (Edit->Process_Key(event)) {
						TextChanged = true;
						Dirty = true;
					}
					break;
			}
		}
		GadgetClass::Action(event, x, y, mask);
		return(true);
	}
	return(false);
}










































































void TextGadgetClass::Unknown_6AA340(char *print, int s_size, int *cursorpos, bool *insert, const char *prompt, bool password)
{
	int dummy;
	if (cursorpos == NULL) {
		cursorpos = &dummy;
	}
	G_ASSERT(print);
	G_ASSERT(cursorpos);
	if (prompt != NULL) {


		G_ASSERT((unsigned)s_size > strlen(prompt));
		strcpy(print, prompt);
	} else {
		*print = '\0';
	}
	*cursorpos = strlen(print);
	if (password) {
		Unknown_6AA5F0();
	}
	char *text = (password ? PasswordEdit : Edit)->Get_String();
	if (text != NULL) {
		strncat(print, text, s_size - strlen(print) - 1);
		*cursorpos += Edit->Cursor - Edit->String;
		delete text;
	}
	if (insert != NULL) {
		*insert = Edit->InsertMode;
	}
}

void TextGadgetClass::Set_String(const char *text, bool append)
{
	Dirty = true;
	if (!append) {
		Edit->Clear();
	}
	if (text != NULL && *text != '\0') {
		Edit->Insert(text);
	}
}

void TextGadgetClass::Unknown_6AA5F0()
{
	char stars[256];
	int len = strlen(Edit->String);
	if (len > 0) {
		memset(stars, '*', len);
	}
	stars[len] = '\0';
	PasswordEdit->Clear();
	PasswordEdit->Insert(stars);
}

int TextGadgetClass::Get_Text_Length()
{
	return(Edit->Get_Length());
}

char *TextGadgetClass::Get_String()
{
	return(Edit->Get_String(Edit->Get_Length() + 1));
}

char *TextGadgetClass::Get_Hidden_Text()
{
	return(PasswordEdit->Get_String(PasswordEdit->Get_Length() + 1));
}






























void TextGadgetClass::Activate(bool on)
{
	if (Active != on) {
		Active = on;
		if (on) {
			FAIL_IF(_ActiveUI == this) {
			} else if (_ActiveUI != NULL) {
				_ActiveUI->Activate(false);
			}
			_ActiveUI = this;
			if (!TextChanged) {
				Edit->Clear();
			}
		} else if (_ActiveUI == this) {
			_ActiveUI = NULL;
		}
		Enable_Key_Repeat(Active);
		Dirty = true;
	}
}





























FontSysEditGadget::FontSysEditGadget(InterfaceMemberClass *iface, int length, const char *string_name, RenderObjClass *model, unsigned int flags, const char *chars) :  // NAME 1 neutral [iface 2, length 2, model 2, flags 2, chars 2]
	TextGadgetClass(length, flags, chars),
	Text(NULL),
	Model(Create_Peek(model)),
	Cursor(NULL),
	Unknown50(' '),
	Unknown51(' '),
	Unknown54(0),
	Unknown58(1.0f),
	Unknown5C(false),
	Unknown78(0),
	TextFlags(flags)
{
	G_ASSERT(string_name && *string_name);
	Cursor = Unknown_685680(iface);
	if (!(TextFlags & Unknown_B08CBC)) {
		while (model->Get_Container() != NULL) {
			model = model->Get_Container();
		}
	}
	Text = Create_NEW(new FontSys(string_name, model, 0));
	RenderObjClass *sub = model->Get_Sub_Object_By_Name(Text->Info.Attach);
	Box = sub->Get_Bounding_Box();
	sub->Release_Ref();
	if (TextFlags & Unknown_B08CB0) {
		Vector3 pos = Text->Get_Position();
		Unknown78 = pos.X - (Box.Center.X - Box.Extent.X);
	} else {
		Unknown78 = 0;
	}
}

FontSysEditGadget::~FontSysEditGadget()  // NAME 5 thunk confirmed
{
	if (Active) {
		Activate(false);
	}
	Text = NULL;
}

void FontSysEditGadget::Activate(bool on)
{
	if (!on) {
		Cursor->Hide();
	}
	TextGadgetClass::Activate(on);
}







// 0x6AAD10: the box as a reference (Get_Bounding_Box called before any argument is pushed); the first two flag
// tests read Flags through a this pointer local (test ecx, eax with Flags first, as in the client)
void FontSysEditGadget::Update()
{
	bool changed = Dirty;
	Dirty = false;
	if (changed) { FontSysEditGadget *self = this;	// NAME 1 [self]: neutral (D10)
		RefCountPtr<Font32Bit> &font = Text->Font;
		G_ASSERT(font);
		if (font == NULL) {
			return;
		}
		int max = Edit->MaxLen;



		FAIL_IF(max >= 255) {
			max = 255;
		}
		char print[256];
		int cursorpos;
		bool insert;
		Unknown_6AA340(print, max + 1, &cursorpos, &insert, NULL, Unknown5C);
		char *string = print;
		if (Model) {
			const AABoxClass &box = Model->Get_Bounding_Box(); string = Wrap_Text(print, box.Extent.X * Unknown58 * 2.0f, font, cursorpos);	// NAME 1 [box]: neutral (D10)
		}
		if (self->TextFlags & Unknown_B08CB8) {
			if (Active) {
				int width;
				int height;
				int bits;
				bool windowed;
				WW3D::Get_Device_Resolution(width, height, bits, windowed);
				float text_width = font->Get_Text_Width(print, (float)width);
				float max_width = (Box.Extent.X * 2.0f - Unknown78 * 2.0f) * (width * (1.0f / 640.0f));	// NAME 2 builder
				if (text_width >= max_width) {
					char *p = print;
					do {
					} while (font->Get_Text_Width(p++, (float)width) > max_width && *p != '\0');
					if (*p-- != '\0') {
						memmove(print, p, strlen(p) + 1);
					}
				}
			}
			Vector3 pos = Text->Get_Position();
			Text->Unknown_6D88F0(Box.Center.X - Box.Extent.X + Unknown78, pos.Y + Box.Extent.Y, Box.Extent.X + Box.Center.X - Unknown78, pos.Y - Box.Extent.Y);
		}
		Text->Change_Text(string, 0);
		Unknown54 = 0;
		Cursor->Unknown_685AB0(Text, cursorpos, insert, (self->TextFlags & Unknown_B08CAC) != 0);
	}
	if (Active) {
		if (TextFlags & Unknown_B08CC0) {
			unsigned int now = GetTickCount();
			if (now - Unknown54 > GetCaretBlinkTime()) {
				if (!Cursor->Is_Hidden() && Unknown54 != 0) {
					Cursor->Set_Hidden(true);
				} else {
					Cursor->Set_Hidden(false);
				}
				Unknown54 = now;
			}
		} else {
			Text->Set_Has_Focus(true);
		}
	} else {
		Text->Set_Has_Focus(false);
		Cursor->Hide();
	}
}

void FontSysEditGadget::Get_Bounding_Box(AABoxClass &box) const  // NAME 2 builder [box 2]
{
	if (Text) {
		box = Text->Get_Bounding_Box();
		return;
	}
	GadgetClass::Get_Bounding_Box(box);
}

void FontSysEditGadget::Set_Layer(LayerClass *layer)  // NAME 1 neutral
{
	Cursor->Set_Scene(Create_Peek(layer->Scene));
}

































































char *FontSysEditGadget::Wrap_Text(char *string, float pwidth, RefCountPtr<Font32Bit> &font, int &cp)
{
	FAIL_IF(pwidth <= 0.0f) {
		pwidth = 1.0f;
	}
	float width = font->Get_Text_Width(string, 640.0f);
	if (width > pwidth) {
		int i = strlen(string) - 1;
		while (width > pwidth) {
			if (cp >= i) {
				break;
			}
			width -= font->Get_Char_Width(string[i], 640.0f);
			i--;
		}
		string[i + 1] = '\0';
		while (width > pwidth) {
			width -= font->Get_Char_Width(*string, 640.0f);
			string++;
			cp--;
		}




		G_ASSERT(cp >= 0);
	}
	return(string);
}
