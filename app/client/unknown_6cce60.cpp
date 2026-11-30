// Earth & Beyond client (reconstruction): app\client\unknown_6cce60.cpp. Notes at the end of the file.
#include "fontmanager.h"
#include "fontdatabase.h"
#include "font32bit.h"
#include "unknown_fontsound.h"
#include "wwprofile.h"
#include "..\..\wwlib\wwstring.h"
#include <string.h>

// fontdatabase.cpp defines it in its own file; its layout restated here (data members only, as unknown_6ca0c0.cpp does).
struct ColorInfoStruct  // fontdatabase.cpp's (0x10 bytes)
{
	StringClass Name;														// +0x00
	TPoint3D<int> RGB;														// +0x04
};

struct EffectInfoStruct  // fontdatabase.cpp's (0x24 bytes)
{
	StringClass Name;														// +0x00
	int EffectType;															// +0x04: unknown_6ca0c0.h's FontEffectType
	float Initial;															// +0x08
	float Intensity;														// +0x0C
	float Speed;															// +0x10
	float Time;																// +0x14
	int Direction;															// +0x18
	TPoint2D<float> Offset;													// +0x1C
};

extern Unknown_6BCFB0Class *TheFontSoundManager;	// NAME 3 agree qwen+sonnet; was Unknown_BE67B4: neutral (D10): FontSys's sounds (main_client.cpp declares it so)
void Unknown_42ECF0(float *x, float *y);	// 0x42ECF0 (cdecl): the pointer's position, 0..1 (gadget.cpp, scriptedmovie.cpp declare it so)  // NAME 1 [x, y]: neutral
bool Unknown_42EC60(int key, int arg);	// 0x42EC60 (cdecl): a button down (gadget.cpp declares it so)  // NAME 1 [button, arg]: neutral
static inline void Add_Dots(StringClass &text) { text += "..."; }	// NAME 3 agree qwen+sonnet: what it does; the one-line layer spends the budget so the client's += calls Get_Length and Store_Length out of line (0x6CCFDC / 0x6CD009)
// 0x6CCE60: Update_Text's countdowns after the effects (+0x254 .. +0x268, one per frame): at zero each puts back what
// its effect changed (+0x488 the offset, +0x27C, +0x4A4 the colour from Colors[+0x44C], +0x284, +0x288, and +0x29C
// with the text rebuilt from Info.Text, "..." added while +0x406 says the line is clipped).
// Exact: Font.Peek() read once, the buffer in a local for both calls, the "..." through Add_Dots (Q2 2026-11-22: the one-line layer replaces F3's two dead reads, 10 -> 0)
void FontSys::Unknown_6CCE60()
{
	if (Unknown254[0] > 0 && --Unknown254[0] == 0) {
		Unknown488[0] = 0;
		Unknown488[1] = 0;
		Unknown488[2] = 0;
	}
	if (Unknown254[2] > 0 && --Unknown254[2] == 0) {
		Unknown274[2] = 0;
	}
	if (Unknown254[1] > 0 && --Unknown254[1] == 0) {
		ColorInfoStruct *&color = Colors[ColorIndex];
		float *rgb = (float *)&TargetColor;	// floats r, g, b, a (fontsys.cpp's 0x6D5170)
		rgb[0] = (float)color->RGB.X * 0.00392156f;
		rgb[1] = (float)color->RGB.Y * 0.00392156f;
		rgb[2] = (float)color->RGB.Z * 0.00392156f;
	}
	if (Unknown254[3] > 0 && --Unknown254[3] == 0) {
		Unknown274[4] = 0;
	}
	if (Unknown254[4] > 0 && --Unknown254[4] == 0) {
		Unknown274[5] = 0;
	}
	if (Unknown254[5] > 0 && --Unknown254[5] == 0) {
		Unknown274[10] = 0;
		StringClass text = Info.Text;
		if (Unknown406) {
			Add_Dots(text);
		}
		const char *buf = text.Get_Buffer(text.Get_Length());
		Font32Bit *font = Font.Peek(); *(int *)((char *)font + 0xD28) = *(int *)((char *)font + 0xD2C);	// Font->XSpacing = Font->MinXSpacing (protected in font32bit.h)
		Unknown4C4 = TextTexture.Unknown_6D8DC0(&Font, buf, 0);
		TextRect[1] = TextWidth = Font->String_Pixel_Width(buf);
		TextRect[3] = TextHeight = Font->Get_Height();
	}
}

// 0x6CD180: true while the pointer is over the text (+0x250 1: inside the screen rectangle +0x430; 2: inside the text's
// box, its half size plus Info.BoxOffset, placed by Info.Justify); counts the frames in +0x290 and plays Info.SoundOver
// on the first.
// Exact: each branch has its own success tail (the client inlines the last Play copy further), a Vector3 sum for the box centre.
bool FontSys::Is_Mouse_Over()
{
	if (Unknown440 != 1 || Unknown250 == 0 || !Unknown4E4) {
		return false;
	}
	float sx = (float)Width * 0.0015625f;		// 1 / 640
	float sy = (float)Height * 0.0020833334f;	// 1 / 480
	float x;
	float y;
	Unknown_42ECF0(&x, &y);
	x = (float)Width * x - (float)(Width / 2);
	y = (float)(Height / 2) - (float)Height * y;
	if (Unknown250 == 1) {
		if ((float)Unknown430[3] * sy < y && (float)Unknown430[2] * sy > y &&
			(float)Unknown430[0] * sx < x && (float)Unknown430[1] * sx > x) {
			if (++Unknown274[7] == 1) {
				if (SoundEnabled) {
					TheFontSoundManager->Play(Info.SoundOver);
				}
				Unknown274[1] = 0;
			}
			return true;
		}
	} else {
		int a = (int)((float)(TextWidth / 2) + Info.BoxOffset.X);
		int b = (int)((float)(TextHeight / 2) + Info.BoxOffset.Y);
		if (Info.Rotate90) {
			int t = b;
			b = a;
			a = t;
		}
		Vector3 pos;
		if (UseAbsolutePosition) {
			pos = Unknown464 + Position;
		} else {
			pos = Get_Position() + Position;
		}
		pos.X *= sx;
		pos.Y *= sy;
		if (Info.Justify[0] == 1) {
			y = (float)b + y;
		} else if (Info.Justify[0] == 2) {
			y = y - (float)b;
		}
		if (Info.Justify[1] == 3) {
			x = x - (float)a;
		} else if (Info.Justify[1] == 4) {
			x = (float)a + x;
		}
		if (pos.Y - (float)b < y && y < pos.Y + (float)b && pos.X - (float)a < x && pos.X + (float)a > x) {
			if (++Unknown274[7] == 1) {
				if (SoundEnabled) {
					TheFontSoundManager->Play(Info.SoundOver);
				}
				Unknown274[1] = 0;
			}
			return true;
		}
	}
	Unknown274[7] = 0;
	return false;
}

// 0x6CD6F0: true while the click effects run (+0x294 ms, from Info.TriggerTime): +0x250 2 starts them on button 1 down
// over the text (0x6CD180's +0x290), 1 while +0x301 is set; the start resets the timers and plays Info.SoundClick.
bool FontSys::Unknown_6CD6F0()
{
	if (Unknown440 != 1) {
		return false;
	}
	if (Unknown250 == 0) {
		return false;
	}
	if (Unknown250 == 2 && Unknown274[8] > 0) {
		return true;
	}
	if (Unknown250 == 1 && Unknown274[8] > 0) {
		if (Unknown301) {
			return true;
		}
		Unknown274[8] = 0;
		return false;
	}
	if ((Unknown250 == 1 && Unknown301) || (Unknown250 == 2 && Unknown_42EC60(1, 0) && Unknown274[7] > 0)) {
		Unknown274[8] = (int)(Info.TriggerTime * 1000.0f);
		Unknown270 = 0;
		Unknown274[0] = 0;
		Unknown274[9] = 0;
		Unknown274[10] = 0;
		Unknown274[1] = 0;
		RevealedCount = 0;
		IsComplete = false;
		for (int i = 0; i < 0xFF; i++) {
			LetterRevealed[i] = 0;
		}
		if (SoundEnabled) {
			TheFontSoundManager->Play(Info.SoundClick);
		}
		return true;
	}
	return false;
}

// 0x6CD950: EffectTriggered[index] runs for time seconds (+0x2A4.., ms; the index clamped to 0..3 for the timer
// only, as the client does) and the state its effect type keeps is reset.
// NOT EXACT: registers (D64; attempts.csv): the cases in the client's body order, the clamp in its shape (the copy in
// the else arm); VC6 gives the clamped slot edi and index ebp, the client the reverse (0x6CD950)
void FontSys::Trigger_Effect(int index, float time)
{
	int slot; if (index < 0) { slot = 0; } else { slot = index; if (index > 3) { slot = 3; } }
	Unknown274[12 + slot] = (int)(time * 1000.0f);
	EffectInfoStruct *effect = Effects[5][index];
	if (effect == NULL) {
		return;
	}
	switch (effect->EffectType) {
		case 20:	// STRETCH
			Unknown274[10] = 0;
			break;
		case 19:	// SWITCH
			Unknown274[9] = 0;
			break;
		case 1:		// PULSE
			Unknown274[3] = 0;
			break;
		case 3:		// ROTATE
			Unknown274[2] = 0;
			break;
		case 4:		// FADE
			Unknown270 = 0;
			Unknown274[0] = 0;
			Unknown274[4] = 0;
			break;
		case 5:		// RANDLETTER
			Unknown270 = 0;
			Unknown274[0] = 0;
			RevealedCount = 0;
			IsComplete = false;
			for (slot = 0; slot < 0xFF; slot++) {
				LetterRevealed[slot] = 0;
			}
			break;
	}
}

// 0x6CDAB0: an EffectOn effect's starting state, for Change_Text (ROTATE turns the y scale over, FADE starts at its
// Initial alpha, RANDLETTER clears the shown letters, SCROLL puts the text back at Info.Offset, SCALE starts at Initial).
void FontSys::Unknown_6CDAB0(EffectInfoStruct *effect)
{
	if (effect == NULL) {
		return;
	}
	switch (effect->EffectType) {
		case 3:		// ROTATE
			Unknown2F4[1] = -1.0f;
			break;
		case 7:		// SCROLL
			Position.X = Info.Offset.X * 640.0f;
			Position.Y = Info.Offset.Y * 480.0f;
			break;
		case 4:		// FADE
			((float *)&CurrentColor)[3] = effect->Initial;
			Unknown274[4] = 0;
			break;
		case 9:		// SCALE
			Unknown2F4[0] = effect->Initial;
			Unknown274[5] = 0;
			break;
		case 5:		// RANDLETTER
			Unknown270 = 0;
			RevealedCount = 0;
			{
				for (int i = 0; i < 0xFF; i++) LetterRevealed[i] = 0;
			}
			break;
	}
}

// Font32Bit::XSpacing (+0xD28) back to MinXSpacing (+0xD2C): the client stores it directly (both protected in
// font32bit.h; an inline of Font32Bit's or a friend in the original).
static inline void Reset_XSpacing(Font32Bit *font)
{
	*(int *)((char *)font + 0xD28) = *(int *)((char *)font + 0xD2C);
}

// The text printed into +0x2D0's texture again: the layer of Change_Text's effects site (the client reads Font through
// &Font there: lea eax, [ebp+0x24C] / mov ecx, [eax]; the two unknown == 0 sites are written out, no layer)
static inline void Print_Text(FontSys *f)	// NAME 3 agree qwen+sonnet: what it does
{
	Reset_XSpacing(f->Font.Peek());
	f->Unknown4C4 = f->TextTexture.Unknown_6D8DC0(&f->Font, f->SavedText, 0);
	f->Unknown4C5 = false;
}

struct UnknownFontSys254Struct { int Unknown00[6]; int Unknown18; int Unknown1C; int Unknown20[16]; void Reset() { Unknown18 = 0; Unknown1C = 0; Unknown20[0] = 0; Unknown20[1] = 0; Unknown20[2] = 0; Unknown20[3] = 0; Unknown20[4] = 0; Unknown20[5] = 0; Unknown20[6] = 0; Unknown20[7] = 0; Unknown20[8] = 0; Unknown20[9] = 0; Unknown20[10] = 0; Unknown20[11] = 0; for (int k = 0; k < 4; k++) Unknown20[12 + k] = 0; Unknown00[0] = 0; Unknown00[1] = 0; Unknown00[2] = 0; Unknown00[3] = 0; Unknown00[4] = 0; Unknown00[5] = 0; } };	// NAME 1 [UnknownFontSys254Struct, Reset]: neutral (D10): FontSys +0x254..+0x2B0 as the sub-object the client resets through its own pointer (the stores 0x6D5170 repeats in this order; as this-> members VC6 keeps Change_Text's seven loads / stores below the earlier member stores); provisional view until fontsys.h holds it
static inline void Set_Opaque_Color(FontStyleColorStruct *c, float r, float g, float b) { c->Color.Set(r, g, b); c->Unknown0C = 1.0f; }	// NAME 3 agree qwen+sonnet: what it does; the colour and its alpha through one pointer (the client schedules the alpha store above the three fstp: one base, no alias)
// 0x6CDBC0: the client's profile label 'FontSys::Change_Text'. The new text (NULL or empty is " ") into +0x2F0 and Info.Text,
// rendered into +0x2D0's texture when it changed, the text rectangle from the font. With unknown set the effects
// start over (1: every effect state reset first; else, with EffectOff effects, the style only goes to state 2: the
// off effects run first); without it the text is replaced in place (the position x back to +0x470's).
void FontSys::Change_Text(const char *text, int unknown)
{
	WWPROFILE("FontSys::Change_Text");
	if (unknown == 0) {
		Invalidate_Cached_Bounding_Volumes();
		if (text == NULL) {
			SavedText = " ";
			Font->XSpacing = Font->MinXSpacing;
			Unknown4C4 = TextTexture.Unknown_6D8DC0(&Font, SavedText, 0);
			Unknown4C5 = false;
		} else if (SavedText != text) {
			SavedText = text;
			if (SavedText.Is_Empty()) {
				SavedText = " ";
			}
			Font->XSpacing = Font->MinXSpacing;
			Unknown4C4 = TextTexture.Unknown_6D8DC0(&Font, SavedText, 0);
			Unknown4C5 = false;
		}
		Info.Text = SavedText;
		TextRect[1] = TextWidth = Font->String_Pixel_Width(SavedText);
		TextRect[3] = TextHeight = Font->Get_Height();
		Position.X = Unknown470.X;
		ScrollDistance = 0;
	} else {
		Invalidate_Cached_Bounding_Volumes();
		IsComplete = false;
		if (text == NULL) {
			SavedText = " ";
		} else {
			SavedText = text;
		}
		if (SavedText.Is_Empty()) {
			SavedText = " ";
		}
		if ((Effects[2][0] == NULL && Effects[2][1] == NULL && Effects[2][2] == NULL) || unknown == 1) {
			if (unknown == 1) {
				Unknown444 = 0;
				Unknown2F4[0] = 1.0f;
				Unknown2F4[1] = -1.0f;
				Unknown488[0] = 0;
				Unknown488[1] = 0;
				Unknown488[2] = 0;
				if (Colors[0] != NULL) {
					Set_Opaque_Color(&CurrentColor, (float)Colors[0]->RGB.X * 0.00392156f, (float)Colors[0]->RGB.Y * 0.00392156f, (float)Colors[0]->RGB.Z * 0.00392156f);
					Set_Opaque_Color(&SecondColor, (float)Colors[1]->RGB.X * 0.00392156f, (float)Colors[1]->RGB.Y * 0.00392156f, (float)Colors[1]->RGB.Z * 0.00392156f);
					TargetColor = CurrentColor;
				}
				for (int j = 0; j < 0xFF; j++) {
					LetterRevealed[j] = 0;
				}
				((UnknownFontSys254Struct *)Unknown254)->Reset();
			}
			Unknown440 = 0;
			if (Info.Text != (const char *)SavedText) {
				Info.Text = SavedText;
				Print_Text(this);
			}
			TextRect[1] = TextWidth = Font->String_Pixel_Width(SavedText);
			TextRect[3] = TextHeight = Font->Get_Height();
			for (int i = 0; i < 4; i++) {
				Unknown_6CDAB0(Effects[0][i]);
			}
		} else {
			RestoreText = true;
			Unknown440 = 2;
		}
		Unknown274[1] = 0;
		Unknown274[2] = 0;
		Unknown270 = 0;
		Unknown274[0] = 0;
	}
	if (strcmp(SavedText, " ") == 0) {
		IsBlank = true;
	} else {
		IsBlank = false;
	}
}



















// 0x6CE4E0: the font set to Info.FontType[font_index] (clamped to 0..1) and the text printed again with it (with
// "..." while +0x406 says the line is clipped); the effects SWITCH / REVERT (0x6CA0C0) call it.
// The "..." through an inline layer with the +0x406 test inside: one level deeper, VC6's budget calls operator+=
// out of line as the client does (dead spenders at the top level never do: they drop the copy's operator= instead)
static inline void Clip_Text(FontSys *f, StringClass &text)	// NAME 3 agree qwen+sonnet: what it does
{
	if (f->Unknown406) {
		text += "...";
	}
}

#include <stdio.h>
#include <stdarg.h>
// @0x6CE420
void __cdecl FontSys::Set_Text(int unknown, const char *format, ...)
{
	char buffer[0x400];
	if (format) {
		va_list args;
		va_start(args, format);
		_vsnprintf(buffer, sizeof(buffer), format, args);
		va_end(args);
		buffer[sizeof(buffer) - 1] = 0;
		Change_Text(buffer, unknown);
	} else {
		Change_Text(NULL, unknown);
	}
}

void FontSys::Unknown_6CE4E0(int font_index)
{
	FontIndex = font_index;
	if (FontIndex < 0) {
		FontIndex = 0;
	}
	if (FontIndex > 1) {
		FontIndex = 1;
	}
	StringClass text(Info.Text);
	Clip_Text(this, text);
	char *buffer = text.Get_Buffer(SavedText.Get_Length());
	FontStruct *font = fontDatabase->Find_Font(Info.FontType[FontIndex], Scale);
	Font = font->font32Ptr;
	Reset_XSpacing(Font.Peek());
	Unknown4C4 = TextTexture.Unknown_6D8DC0(&Font, buffer, 0);
	TextRect[1] = TextWidth = Font->String_Pixel_Width(buffer);
	TextRect[3] = TextHeight = Font->Get_Height();
	Unknown4C5 = false;
}

// 0x6CE7D0: the style restarted in state unknown (+0x440: 0 the EffectOn effects, 1 EffectConst, 2 EffectOff): the
// clocks and effect states cleared, the text placed again (0x6D5D40) and its rectangle reset to the text's size.
void FontSys::Unknown_6CE7D0(int unknown)
{
	int i;
	Unknown440 = unknown;
	ShowDelay = 0;
	Unknown270 = 0;
	Unknown274[0] = 0;
	Unknown274[1] = 0;
	Unknown274[2] = 0;
	Unknown274[3] = 0;
	Unknown274[4] = 0;
	Unknown274[5] = 0;
	Unknown274[6] = 0;
	Unknown274[7] = 0;
	Unknown274[8] = 0;
	Unknown274[9] = 0;
	Unknown274[10] = 0;
	Unknown274[11] = 0;
	for (i = 0; i < 4; i++) Unknown274[12 + i] = 0;
	Reset_Effects();
	TextRect[0] = 0;
	TextRect[1] = TextWidth;
	TextRect[2] = 0;
	TextRect[3] = TextHeight;
	IsComplete = false;
	RevealedCount = 0;
	for (i = 0; i < 0xFF; i++) LetterRevealed[i] = 0;
	Unknown254[0] = 0;
	Unknown254[1] = 0;
	Unknown254[2] = 0;
	Unknown254[3] = 0;
	Unknown254[4] = 0;
	Unknown254[5] = 0;
}

// 0x6CE910: on while the box has the focus (ColorIndex: which of Colors the text uses); a change redraws the text.
void FontSys::Set_Has_Focus(bool on)
{
	int old = ColorIndex;
	ColorIndex = (on != false);
	if (ColorIndex != old) {
		Unknown4C5 = false;
	}
	if (Unknown254[1] == 0) {
		Unknown254[1] = 1;
	}
}

/*
**	Notes
**
**	Interim file (D137, TXT3): FontSys's members 0x6CCE60-0x6CD900, right after the layout core 0x6CA0C0
**	(unknown_6ca0c0.cpp, TXT2) and probably the same source file (fontsys.cpp's constructors are at 0x6D47C0, so
**	the client's FontSys code spans two objects or one large one); no __FILE__ or string ties them yet.
**	The +0x254 .. +0x29C words are fontmanager.h's Unknown254[6] / Unknown274[16] (+0x290 = Unknown274[7] the
**	mouse-over frames, +0x294 = Unknown274[8] the click time left).
**	Forms: +0x303 is cleared by a byte loop everywhere (VC6 turns it into the rep stosd / stosw / stosb with the
**	lea edi first, as the client has it; memset puts the lea after the count): 0x6CD6F0 and 0x6CDAB0 exact.
**	0x6CE7D0: Unknown274[0..11] and Unknown254 are cleared one store each (a loop of 16 or 6 becomes rep stosd),
**	the four timers +0x2A4 (Unknown274[12..15]) by a loop of their own, which VC6 unrolls with a second zero
**	register (ecx), as the client has it; Unknown420 is written in index order (any other order moves the loads).
*/
