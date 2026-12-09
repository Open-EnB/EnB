// Earth & Beyond client (reconstruction): app\client\unknown_6cce60.cpp. Notes at the end of the file.
#include "fontmanager.h"
#include "fontdatabase.h"
#include "font32bit.h"
#include "unknown_fontsound.h"
#include "wwprofile.h"
#include "..\..\wwlib\wwstring.h"
#include <string.h>
#include "..\input\input.h"	// Unknown_42EC60, Unknown_42ECF0

// (ColorInfoStruct / EffectInfoStruct: fontdatabase.h's; blank lines keep the assert's __LINE__)


















// (two lines in place of the removed local declarations: the assert below keeps the client's __LINE__)

// (the "..." through fontsys.h's FontSys::Append_Ellipsis, the layer the five client sites share: += with Get_Length / Store_Length out of line, 0x6CCFDC / 0x6CD009)
// 0x6CCE60: Update_Text's countdowns after the effects (+0x254 .. +0x268, one per frame): at zero each puts back what
// its effect changed (+0x488 the offset, +0x27C, +0x4A4 the colour from Colors[+0x44C], +0x284, +0x288, and +0x29C
// with the text rebuilt from Info.Text, "..." added while +0x406 says the line is clipped).
// Exact: Font.Peek() read once, the buffer in a local for both calls, the "..." through Append_Ellipsis (C63, run 2026-12-03-night: the shared layer in place of the file-local Add_Dots)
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
		// the target colour: the current ini colour, 0..255 as 0..1
		TargetColor.Color.X = (float)color->RGB.X * 0.00392156f;
		TargetColor.Color.Y = (float)color->RGB.Y * 0.00392156f;
		TargetColor.Color.Z = (float)color->RGB.Z * 0.00392156f;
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
		Append_Ellipsis(text);


		const char *buf = text.Get_Buffer(text.Get_Length());
		Font32Bit *font = Font.Peek(); font->XSpacing = font->MinXSpacing;	// FontSys is Font32Bit's friend  // NAME 2 builder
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
		Set_Complete(false);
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
// The cases in the client's body order; the clamp in its shape, the else arm's value in a variable of its own (with slot
// assigned from it VC6 weighs index over slot: index edi, slot ebp, as the client). DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
void FontSys::Trigger_Effect(int index, float time)
{
	int slot; if (index < 0) { slot = 0; } else { int clamped = index; if (index > 3) { clamped = 3; } slot = clamped; }	// NAME 2 builder [slot, clamped]: the effect's slot and the index clamped to 0..3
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
			Set_Complete(false);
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
			CurrentColor.Alpha = effect->Initial;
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

// (Font32Bit::XSpacing (+0xD28) back to MinXSpacing (+0xD2C) is written out at its sites: the file-local Reset_XSpacing layer held nothing, FX)





// (Change_Text's effects site prints the text written out, its buffer through SavedText.Peek_Buffer(): the inline
// accessor in the argument position is the unit the file-local Print_Text layer stood for, FX)







struct UnknownFontSys254Struct { int Unknown00[6]; int Unknown18; int Unknown1C; int Unknown20[16]; void Reset() { Unknown18 = 0; Unknown1C = 0; Unknown20[0] = 0; Unknown20[1] = 0; Unknown20[2] = 0; Unknown20[3] = 0; Unknown20[4] = 0; Unknown20[5] = 0; Unknown20[6] = 0; Unknown20[7] = 0; Unknown20[8] = 0; Unknown20[9] = 0; Unknown20[10] = 0; Unknown20[11] = 0; for (int k = 0; k < 4; k++) Unknown20[12 + k] = 0; Unknown00[0] = 0; Unknown00[1] = 0; Unknown00[2] = 0; Unknown00[3] = 0; Unknown00[4] = 0; Unknown00[5] = 0; } };	// NAME 1 [UnknownFontSys254Struct, Reset]: neutral (D10): FontSys +0x254..+0x2B0 as the sub-object the client resets through its own pointer (the stores 0x6D5170 repeats in this order; as this-> members VC6 keeps Change_Text's seven loads / stores below the earlier member stores); provisional view until fontsys.h holds it
static inline void Set_Opaque_Color(FontStyleColorStruct *c, float r, float g, float b) { c->Color.Set(r, g, b); c->Alpha = 1.0f; }	// device (D302): inline-helper, holds 0x6CDBC0 (DEV 2026-12-09: written out at both sites, res 4)	// NAME 3 agree qwen+sonnet [c 2, r 2, g 2, b 2]: what it does; the colour and its alpha through one pointer (the client schedules the alpha store above the three fstp: one base, no alias)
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
		Set_Complete(false);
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
				{ Font32Bit *font = Font.Peek(); font->XSpacing = font->MinXSpacing; Unknown4C4 = TextTexture.Unknown_6D8DC0(&Font, SavedText.Peek_Buffer(), 0); Unknown4C5 = false; }	// NAME 2 builder [font 2]: the font it prints with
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
// The "..." through fontsys.h's Append_Ellipsis (the +0x406 test inside, one level deeper; the client's shape at its six sites): operator+= called
// out of line as the client does (dead spenders at the top level never do: they drop the copy's operator= instead)
// (the file-local Clip_Text layer is gone, C63: the shared Append_Ellipsis holds the same level)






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

// 0x6CE4B0: no caller in the client
void FontSys::Switch_Font()
{
	FontIndex = 1 - FontIndex;
	Unknown_6CE4E0(FontIndex);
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
	Append_Ellipsis(text);
	char *buffer = text.Get_Buffer(SavedText.Get_Length());
	FontStruct *font = fontDatabase->Find_Font(Info.FontType[FontIndex], Scale);
	Font = font->font32Ptr;
	Font->XSpacing = Font->MinXSpacing;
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
	Set_Complete(false);
	Clear_Revealed_Letters();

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
**	FX (run 2026-12-04): the +0x404 stores through FontSys::Set_Complete; 0x6CE7D0 clears the reveal state through
**	Clear_Revealed_Letters (its byte loop the client's rep stos with the lea first; memset there loses 0x6CE7D0).
**	0x6CD6F0 / 0x6CD950 / 0x6CDAB0 keep the stores written out: the client stores +0x414, +0x404, then the letters
**	(the setter between the pair; Clear_Revealed_Letters with +0x404 inside fits them but loses 0x6CE7D0 and 0x6CA0C0
**	27 -> 35); 0x6CDAB0 through it loses Change_Text. The Reset_XSpacing / Print_Text layers are gone:
**	Change_Text's effects site written out loses (27) unless its buffer goes through SavedText.Peek_Buffer() (exact).
**	0x6CE7D0: Unknown274[0..11] and Unknown254 are cleared one store each (a loop of 16 or 6 becomes rep stosd),
**	the four timers +0x2A4 (Unknown274[12..15]) by a loop of their own, which VC6 unrolls with a second zero
**	register (ecx), as the client has it; Unknown420 is written in index order (any other order moves the loads).
*/
