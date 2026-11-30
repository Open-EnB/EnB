// Earth & Beyond client (reconstruction): app\client\unknown_6ca0c0.cpp. Notes at the end of the file.
#include "unknown_6ca0c0.h"
#include "fontsys.h"
#include "fontstring.h"
#include "font32bit.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\wwlib\wwstring.h"
#include "..\..\wwmath\aabox.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// fontdatabase.cpp defines these two in its own file; their layouts restated here (data members only, no
// constructors, so nothing of theirs is emitted from this object). Proposal: move both to fontdatabase.h.
struct ColorInfoStruct  // fontdatabase.cpp's (0x10 bytes)
{
	StringClass Name;														// +0x00
	TPoint3D<int> RGB;														// +0x04
};

struct EffectInfoStruct  // fontdatabase.cpp's (0x24 bytes)
{
	StringClass Name;														// +0x00
	int EffectType;															// +0x04: FontEffectType	// NAME 3 agree qwen+sonnet
	float Initial;															// +0x08
	float Intensity;														// +0x0C
	float Speed;															// +0x10
	float Time;																// +0x14
	int Direction;															// +0x18: FontEffectDirection
	TPoint2D<float> Offset;													// +0x1C
};

// Moves value toward target by step without passing it (the client's inlined pattern in every gradual effect).
static inline float Approach(float value, float target, float step)
{
	if (value > target) {
		value -= step;
		if (target > value) value = target;
	} else if (value < target) {
		value += step;
		if (target < value) value = target;
	}
	return value;
}

// A random character for RANDLETTER: '0'-'9', 'A'-'Z', 'a'-... (rand() / 442 is 0..74; the gaps after '9' and 'Z' skipped).
char Random_Letter()	// NAME 2: random ASCII alphanumeric for FONT_EFFECT_RANDLETTER (0x6CA070)
{
	int c = rand() / 442 + '0';
	if (c > '9' && c < 'A') {
		c += 7;
	} else if (c > 'Z' && c < 'a') {
		c += 6;
	}

	return c;
}

// The client writes the font's XSpacing (+0xD28) from MinXSpacing (+0xD2C) directly; font32bit.h has both protected
// (an inline of the client's header, or public members: to settle). Reached through a derived class meanwhile.
struct Font32SpacingAccess : public Font32Bit
{
	static void Reset_XSpacing(Font32Bit *font) { Font32SpacingAccess *f = (Font32SpacingAccess *)font; f->XSpacing = f->MinXSpacing; }
};

// The text as drawn after a change (the effects that rebuild the string: RANDLETTER, STAY, STRETCH share the tail).
static void Rebuild_Texture(FontSys *style, char *buffer, bool reset_spacing)
{
	if (reset_spacing) {
		Font32SpacingAccess::Reset_XSpacing(style->Font.Peek());
	}
	style->Unknown4C4 = style->TextTexture.Unknown_6D8DC0(&style->Font, buffer, 0);
}
static inline void Add_Dots(StringClass &text) { text += "..."; } static inline void Append_Dots(StringClass &text, bool on) { if (on) { text += "..."; text.Peek_Buffer(); } }	// NAME 2: Update_Text's "..." layer (fontsys.cpp): the client calls the += copy's Get_Length out of line here too (0x6CAC4E, as 0x6D676E); the dead read is the layer's budget (D272)
static inline void Copy_Text(StringClass &text, const StringClass &from) { text = from; }  // NAME 2: what it does; an inline layer, the client calls the copy's Get_Length out of line (0x6CC2AC)
static inline void Set_Complete(FontSys *style, bool done) { style->IsComplete = done; }  // NAME 3 agree qwen+sonnet: Is_Complete's setter (0x67EEE0 reads +0x404); an inline layer, as the client spends inline budget here
// NOT EXACT: worked toward the client's bytes (FX1 / FX, runs 2026-11-20 and -21; FS 2026-11-22; B1 2026-11-27: the clamps and products read from the compares, notes at the end): case order, branch senses, inline layers, budget, Append_Dots (RANDLETTER / STAY), STAY's buffer local (pushed to 0x6D8DC0 and String_Pixel_Width, 0x6CC3B8 / 0x6CC3D3)
void FontSys::Update_Effect(EffectInfoStruct *effect)
{
	FontSys *style = this;
	if (effect == NULL) {
		return;
	}

	// Unknown270 is the effect clock (ms), Unknown274[0] its value at the last step. Unknown274[2], [3], [4], [5], [10]
	// are per-effect elapsed times, [7] is 1 on an effect's first step, [11] the STAY wait. Unknown254[k] = 2 marks a
	// property changed (0 the shake offset, 1 the color, 2 the rotation, 3 the alpha, 4 the scale, 5 the spacing).
	// IsComplete is 'complete' (Is_Complete), Unknown4C5 cleared means the mesh must be rebuilt.
	int now = style->Unknown270;
	int delta = now - style->Unknown274[0];
	float &alpha = style->CurrentColor.Unknown0C;
	float &scale = style->Unknown2F4[0];
	float &rotation = style->Unknown2F4[1];
	int *rect = style->TextRect;			// left, right, top, bottom (pixels of the text texture)

	switch (effect->EffectType) {

	case FONT_EFFECT_PULSE: {
		if (style->Unknown274[7] == 1) {
			style->Unknown274[3] = 0;
		}
		scale = (float)sin((float)style->Unknown274[3] * effect->Speed * 0.0062831f) * effect->Intensity + 1.0f;
		style->Unknown254[4] = 2;
		Set_Complete(style, true);
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_BLINK: {
		if (style->Unknown274[7] == 1) {
			style->Unknown274[3] = 0;
		}
		int period = (int)(500.0f / effect->Speed);
		float half = (float)period * 0.5f;
		float phase = (float)(style->Unknown274[3] % period);
		if (phase <= half) {
			alpha = phase / half;
		} else {
			alpha = ((float)period - phase) / half;
		}
		style->Unknown254[3] = 2;
		Set_Complete(style, true);
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_ROTATE: {
		if (style->Unknown274[7] == 1) {
			rotation = -1.0f;
			style->Unknown274[2] = 0;
		}
		float angle = (float)style->Unknown274[2] * effect->Speed * 0.0062831f;
		if (effect->Initial == effect->Intensity) {
			rotation = (float)-cos(angle);
			Set_Complete(style, true);
		} else {
			if (angle > 1.5707963f) {
				angle = 1.5707963f;
				Set_Complete(style, true);
			}
			if (effect->Initial < effect->Intensity) {
				rotation = (float)-sin(angle);
			} else {
				rotation = (float)-cos(angle);
			}
		}
		style->Unknown254[2] = 2;
		style->Unknown274[2] += delta;
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_FADE: {
		float rate = effect->Speed * 0.0005f;
		if (effect->Initial < 0.0) {
			alpha = Approach(alpha, effect->Intensity, (float)delta * rate);
		} else {

			if (effect->Initial < effect->Intensity) {
				float value = rate * (float)style->Unknown274[4] + effect->Initial;
				float high = effect->Intensity;
				if (high < value) value = high;
				alpha = value;
			} else {
				float value = effect->Initial - rate * (float)style->Unknown274[4];
				float low = effect->Intensity;
				if (low > value) value = low;
				alpha = value;
			}
			style->Unknown274[4] += delta;
		}
		if (alpha == effect->Intensity) {
			Set_Complete(style, true);
		}
		style->Unknown254[3] = 2;
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_RANDLETTER: {
		// The letters revealed so far (Speed per 200 ms), the rest random characters (or spaces with Initial <= 0).
		const StringClass &source = style->Info.Text;
		int length = source.Get_Length();
		int target = (int)((float)style->Unknown270 * effect->Speed) / 200;
		int shown; if (length < target) shown = length; else shown = target;
		StringClass text;

		if (effect->Direction == FONT_DIRECTION_RIGHT) {
			// left to right: the first letters, then random ones
			StringClass head(source); int count = length - shown;
			head.Erase(shown, count);
			head.Get_Length();
			text = head;
			for (int i = count; i > 0; i--) {
				text += Random_Letter();
			}
		} else if (effect->Direction == FONT_DIRECTION_LEFT) {
			// right to left: random letters, then the last ones
			StringClass tail(source); int count = length - shown;
			for (int i = count; i > 0; i--) {
				text += Random_Letter();
			}
			tail.Erase(0, count);
			tail.Get_Length();
			text += tail;
		} else {
			// in random order: LetterRevealed[i] marks letter i revealed, RevealedCount counts them
			while (shown != style->RevealedCount) {
				int span = 0x8000 / (length - style->RevealedCount);
				int pick = rand() / span;
				int hidden = 0;
				for (int i = 0; i < length; i++) {
					if (style->LetterRevealed[i] == 0) {
						if (hidden == pick) {
							style->LetterRevealed[i] = 1;
							break;
						}
						hidden++;
					}
				}
				style->RevealedCount++;
			}
			for (int i = 0; i < length; i++) {
				// Intensity >= 1 reveals the marked letters; below 1 it hides them
				if (effect->Intensity < 1.0f) {
					if (style->LetterRevealed[i] != 0) {
						if (effect->Initial > 0.0f) {
							text += Random_Letter();
						} else {
							text += " ";
						}
					} else {
						text += style->Info.Text.Get_Buffer(length)[i];
					}
				} else {
					if (style->LetterRevealed[i] != 0) {
						text += style->Info.Text.Get_Buffer(length)[i];
					} else {
						if (effect->Initial > 0.0f) {
							text += Random_Letter();
						} else {
							text += " ";
						}
					}
				}
			}
		}

		Append_Dots(text, style->Unknown406);

		char *buffer = text.Get_Buffer(text.Get_Length()); Rebuild_Texture(style, buffer, true);
		style->Unknown4C5 = false;
		rect[0] = 0;
		rect[1] = style->TextWidth = style->Font->String_Pixel_Width(buffer);
		if (target > length) {
			Set_Complete(style, true);
		} else {
			Set_Complete(style, false);
		}
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_SCROLL: {
		// Position is the text's position; Unknown4DC / Unknown4E0 the x / y scale Render undoes
		float step = (float)delta * effect->Speed * 0.02f;
		switch (effect->Direction) {
		case FONT_DIRECTION_UP:
			if (style->CurrentLine > 0) {
				// a line of a multi-line template stops at its last line's place (Unknown454)
				float y = step + style->Position.Y;
				float high = style->Unknown454;
				if (high < y) y = high;
				style->Position.Y = y;
			} else {
				style->Position.Y = step / style->Unknown4E0 + style->Position.Y;
			}
			style->Unknown4C5 = false;
			break;
		case FONT_DIRECTION_DOWN:
			style->Position.Y = style->Position.Y - step / style->Unknown4E0;
			style->Unknown4C5 = false;
			break;
		case FONT_DIRECTION_LEFT:
			if (style->Object != NULL) {
				// a ticker: wraps after WrapWidth (screen widths), or after the attached sub-object's box
				RefCountPtr<RenderObjClass> attach = Create_Get(style->Object->Get_Sub_Object_By_Name(style->Info.Attach));

				if (attach == NULL || style->Info.WrapWidth != 0.0f) {
					float move = step / style->Unknown4DC;
					style->Position.X = style->Position.X - move;
					style->Unknown4C5 = false;
					if (style->Info.WrapWidth > 0.0f) {
						style->ScrollDistance = move + style->ScrollDistance;
						float wrap = style->Info.WrapWidth * 640.0f;
						if (style->ScrollDistance > wrap) {
							style->Position.X = wrap + style->Position.X;
							style->ScrollDistance = style->ScrollDistance - wrap;
						}
					}
				} else {
					float extent = attach->Get_Bounding_Box().Extent.X;
					float width, height;
					style->Unknown_6D5B10(width, height);
					int box = (int)(extent * 1.9f);
					float box_width = (float)box;
					if (width > box_width) {
						float move = step / style->Unknown4DC;
						style->Position.X = style->Position.X - move;
						style->Unknown4C5 = false;
						style->ScrollDistance = move + style->ScrollDistance;
						if (style->ScrollDistance > width) {
							style->Position.X = width + box_width + style->Position.X;
							style->ScrollDistance = (float)-box;
						}
					}
				}
			}
			break;
		case FONT_DIRECTION_RIGHT:
			style->Position.X = step / style->Unknown4DC + style->Position.X;
			style->Unknown4C5 = false;
			break;
		}
		break;
	}

	case FONT_EFFECT_MOVE: {
		// toward Info.Target (screen fractions), relative to the object's position
		style->Unknown4C5 = false;
		float step = (float)delta * effect->Speed * 0.02f;
		float x, y;
		if (style->UseAbsolutePosition) {
			x = style->Unknown464[0];
			y = style->Unknown464[1];
		} else {
			Vector3 pos = style->Get_Position();
			x = pos.X;
			y = pos.Y;
		}
		x = style->Info.Target.X * 640.0f - x;
		y = style->Info.Target.Y * 480.0f - y;
		if (style->Position.X == x && style->Position.Y == y) {
			Set_Complete(style, true);
			return;
		}
		style->Position.X = Approach(style->Position.X, x, step / style->Unknown4DC);
		style->Position.Y = Approach(style->Position.Y, y, step / style->Unknown4E0);
		Set_Complete(style, false);
		break;
	}

	case FONT_EFFECT_SCALE: {
		float rate = effect->Speed * 0.002f;
		if (effect->Initial < 0.0f) {
			scale = Approach(scale, effect->Intensity, (float)delta * rate);
		} else {
			if (effect->Initial < effect->Intensity) {
				float value = rate * (float)style->Unknown274[5] + effect->Initial;
				float high = effect->Intensity;
				if (high < value) value = high;
				scale = value;
			} else if (effect->Initial > effect->Intensity) {
				float value = effect->Initial - rate * (float)style->Unknown274[5];
				float low = effect->Intensity;
				if (low > value) value = low;
				scale = value;
			}
			style->Unknown274[5] += delta;
		}
		if (scale == effect->Intensity) {
			Set_Complete(style, true);
		}
		style->Unknown254[4] = 2;
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_LETTER:
	case FONT_EFFECT_WIPE: {
		// A clip of the texture rectangle growing (Intensity > 0) or shrinking from one side: WIPE by time,
		// LETTER by the width of the letters shown so far.
		Set_Complete(style, false);
		int amount;
		if (effect->EffectType == FONT_EFFECT_WIPE) {
			int value = (int)((float)style->Unknown270 * effect->Speed * 0.01f);
			if (value < 1) amount = 1; else amount = value;
		} else {
			int length = style->Info.Text.Get_Length();
			int target = (int)((float)style->Unknown270 * effect->Speed) / 200;
			int shown; if (length < target) shown = length; else shown = target;
			StringClass text(style->Info.Text.Get_Buffer(length));
			if (effect->Direction == FONT_DIRECTION_RIGHT) {
				text.Erase(shown, length - shown);
			} else {
				text.Erase(0, length - shown);
			}
			int value = style->Font->String_Pixel_Width(text.Get_Buffer(text.Get_Length()));
			amount = (value < 1) ? 1 : value;
		}



		int old;
		if (effect->Intensity > 0.0f) {
			// wiping in
			switch (effect->Direction) {
			case FONT_DIRECTION_LEFT:
				old = style->TextRect[0];
				rect[0] = (style->TextWidth - amount > 1) ? style->TextWidth - amount : 1;
				style->TextRect[1] = style->TextWidth;
				if (style->TextRect[0] == 1) Set_Complete(style, true);
				if (old != style->TextRect[0]) style->Unknown4C5 = false;
				break;
			case FONT_DIRECTION_RIGHT:
				old = style->TextRect[1];
				rect[0] = 0;
				rect[1] = (amount < style->TextWidth) ? amount : style->TextWidth;
				if (rect[1] == style->TextWidth) Set_Complete(style, true);
				if (old != rect[1]) style->Unknown4C5 = false;
				break;
			case FONT_DIRECTION_UP:
				old = style->TextRect[2];
				rect[2] = (style->TextHeight - amount > 0) ? style->TextHeight - amount : 0;
				rect[3] = style->TextHeight;
				if (rect[2] == 0) Set_Complete(style, true);
				if (old != rect[2]) style->Unknown4C5 = false;
				break;
			case FONT_DIRECTION_DOWN:
				old = style->TextRect[3];
				rect[2] = 0; if (amount >= style->TextHeight) amount = style->TextHeight;
				rect[3] = amount;
				if (amount == style->TextHeight) Set_Complete(style, true);
				if (old != amount) style->Unknown4C5 = false;
				break;
			}
		} else {
			// wiping out
			switch (effect->Direction) {
			case FONT_DIRECTION_LEFT:
				old = style->TextRect[1];
				rect[0] = 0;
				rect[1] = (style->TextWidth - amount > 1) ? style->TextWidth - amount : 1;
				if (rect[1] == 1) Set_Complete(style, true);
				if (old != rect[1]) style->Unknown4C5 = false;
				break;
			case FONT_DIRECTION_RIGHT:
				old = style->TextRect[0];
				rect[0] = (amount < style->TextWidth) ? amount : style->TextWidth;
				rect[1] = style->TextWidth;
				if (style->TextRect[0] == style->TextWidth) Set_Complete(style, true);
				if (old != rect[0]) style->Unknown4C5 = false;
				break;
			case FONT_DIRECTION_UP:
				old = style->TextRect[3];
				rect[2] = 0;
				{ int value = (style->TextHeight - amount > 1) ? style->TextHeight - amount : 1; rect[3] = value;
				if (rect[3] == 1) Set_Complete(style, true);
				if (old != value) style->Unknown4C5 = false; }
				break;
			case FONT_DIRECTION_DOWN:
				old = style->TextRect[2]; if (amount >= style->TextHeight) amount = style->TextHeight;
				rect[2] = amount;
				style->TextRect[3] = style->TextHeight;
				if (style->TextRect[2] == style->TextHeight) Set_Complete(style, true);
				if (old != rect[2]) style->Unknown4C5 = false;
				break;
			}
		}
		break;
	}

	case FONT_EFFECT_GLOW: {
		// the brighter of the two colors, channel by channel
		style->Unknown4C5 = false;


		style->TargetColor.Color.X = (float)(max(style->Colors[1]->RGB.X, style->Colors[style->ColorIndex]->RGB.X)) * 0.00392156f;
		style->TargetColor.Color.Y = (float)(max(style->Colors[1]->RGB.Y, style->Colors[style->ColorIndex]->RGB.Y)) * 0.00392156f;
		float &z = style->TargetColor.Color[2]; z = (float)(max(style->Colors[1]->RGB.Z, style->Colors[style->ColorIndex]->RGB.Z)) * 0.00392156f;
		style->Unknown254[1] = 2;
		break;
	}

	case FONT_EFFECT_DROP: {
		style->Unknown444 = 1;
		style->Unknown418 = (int)effect->Offset.X;
		style->DropOffsetY = (int)effect->Offset.Y;
		Set_Complete(style, true);
		break;
	}

	case FONT_EFFECT_CYCLE: {
		// between the two colors on a sine
		style->Unknown4C5 = false;
		if (style->Unknown274[7] == 1) {
			style->Unknown274[3] = 0;
		}
		const ColorInfoStruct *second = style->Colors[1];
		const ColorInfoStruct *current = style->Colors[style->ColorIndex];
		float wave = sin((float)style->Unknown274[3] * effect->Speed * 0.0062831f);
		TPoint3D<int> half = (second->RGB - current->RGB) / 2;
		TPoint3D<int> mid(second->RGB.X + current->RGB.X, second->RGB.Y + current->RGB.Y, second->RGB.Z + current->RGB.Z); mid = mid / 2;
		style->TargetColor.Color.X = (half.X * wave + mid.X) * 0.00392156f;
		style->TargetColor.Color.Y = (half.Y * wave + mid.Y) * 0.00392156f;
		style->TargetColor.Color[2] = (half.Z * wave + mid.Z) * 0.00392156f;
		style->Unknown254[1] = 2;
		break;
	}

	case FONT_EFFECT_TOGGLE: {
		// toward the second color
		style->Unknown4C5 = false;
		const ColorInfoStruct *second = style->Colors[1];
		float step = (float)delta * effect->Speed * 0.01f;
		style->TargetColor.Color.X = Approach(style->TargetColor.Color.X, (float)second->RGB.X * 0.00392156f, step);
		style->TargetColor.Color.Y = Approach(style->TargetColor.Color.Y, (float)second->RGB.Y * 0.00392156f, step);
		style->TargetColor.Color.Z = Approach(style->TargetColor.Color.Z, (float)second->RGB.Z * 0.00392156f, step);
		style->Unknown254[1] = 2;
		Set_Complete(style, true);
		break;
	}

	case FONT_EFFECT_SHAKE: {
		style->Unknown4C5 = false;
		float dx = (float)rand() * effect->Intensity * (1.0f / 32768.0f);
		float dy = (float)rand() * effect->Intensity * (1.0f / 32768.0f);
		style->Unknown488[0] = effect->Intensity * 0.5f - dx;
		style->Unknown488.Y = effect->Intensity * 0.5f - dy;
		style->Unknown254[0] = 2;
		Set_Complete(style, true);
		break;
	}

	case FONT_EFFECT_REVERT: {
		// the scale, alpha and rotation back to 1, 1, -1 unless another effect drives them; the position back
		float step = (float)delta * effect->Speed * 0.001f;
		if (style->Unknown254[4] == 0 && scale != 1.0f) {
			scale = Approach(scale, 1.0f, step);
			style->Unknown4C5 = false;
		}
		if (style->Unknown254[3] == 0 && alpha != 1.0f) {
			alpha = Approach(alpha, 1.0f, step);
			style->Unknown4C5 = false;
		}
		if (style->Unknown254[2] == 0 && rotation != -1.0f) {
			rotation = Approach(rotation, -1.0f, step);
			style->Unknown4C5 = false;
		}
		if (style->CurrentLine > 0 && style->Unknown274[7] == 0 && style->Position.Y != style->Unknown470.Y) {
			style->Position.Y = style->Unknown470.Y;
			style->Unknown4C5 = false;
		}
		if (style->Unknown274[7] == 0 && style->Position.X != style->Unknown470.X) {
			style->Position[0] = style->Unknown470.X;
			style->ScrollDistance = 0;
			style->Unknown4C5 = false;
		}
		if (style->FontIndex == 1 && style->Unknown274[7] == 0) {
			style->FontIndex = 0;
			style->Unknown_6CE4E0(0);
			style->Unknown4C5 = false;
		}
		break;
	}

	case FONT_EFFECT_SCROLL_REVERT: {
		// as REVERT, the vertical position only
		float step = (float)delta * effect->Speed * 0.001f;
		if (style->Unknown254[4] == 0 && scale != 1.0f) {
			scale = Approach(scale, 1.0f, step);
			style->Unknown4C5 = false;
		}
		if (style->Unknown254[3] == 0 && alpha != 1.0f) {
			alpha = Approach(alpha, 1.0f, step);
			style->Unknown4C5 = false;
		}
		if (style->Unknown254[2] == 0 && rotation != -1.0f) {
			rotation = Approach(rotation, -1.0f, step);
			style->Unknown4C5 = false;
		}
		if (style->CurrentLine > 0 && style->Unknown274[7] == 0 && style->Position.Y != style->Unknown470.Y) {
			style->Position.Y = style->Unknown470.Y;
			style->Unknown4C5 = false;
		}
		if (style->FontIndex == 1 && style->Unknown274[7] == 0) {
			style->FontIndex = 0;
			style->Unknown_6CE4E0(0);
			style->Unknown4C5 = false;
		}
		break;
	}

	case FONT_EFFECT_SWITCH: {
		// to the other font (Info.FontType[1]) once, at the effect's start
		if (style->Unknown274[9] == 0 || (style->Unknown274[7] == 1 && style->Unknown274[8] == 0)) {
			style->FontIndex = 1 - style->FontIndex;
			style->Unknown_6CE4E0(style->FontIndex);
		}
		Set_Complete(style, true);
		style->Unknown4C5 = false;
		style->Unknown274[9]++;
		break;
	}

	case FONT_EFFECT_STRETCH: {
		// the letter spacing from Initial toward Intensity
		float rate = effect->Speed * 0.05f;
		float spacing;
		if (effect->Initial < effect->Intensity) {
			spacing = rate * (float)style->Unknown274[10] + effect->Initial;
			float high = effect->Intensity;
			if (high < spacing) spacing = high;
		} else {
			spacing = effect->Initial - rate * (float)style->Unknown274[10];
			float low = effect->Intensity;
			if (low > spacing) spacing = low;
		}
		int &xs = style->Unknown448; xs = (int)spacing;
		style->Font->Set_XSpacing(style->Unknown448);
		StringClass text(style->Info.Text);
		if (style->Unknown406) {
			Add_Dots(text);
		}
		char *buffer = text.Get_Buffer(text.Get_Length()); Rebuild_Texture(style, buffer, false);
		rect[1] = style->TextWidth = style->Font->String_Pixel_Width(buffer);
		style->TextRect[3] = style->TextHeight = style->Font->Get_Height();
		style->Unknown274[10] += delta;
		if ((float)style->Unknown448 == effect->Intensity) {
			Set_Complete(style, true);
		}
		style->Unknown254[5] = 2;
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_STAY: {
		// Time seconds (negative: until the others complete), then the next stage of the text's life (Unknown440)
		int limit = (int)(effect->Time * 1000.0f);
		bool timed_out = !(now < limit || limit < 0);
		bool all_done = limit < 0 && style->IsComplete;
		if (!timed_out && !all_done) {
			break;
		}
		if (style->Unknown274[11] + delta >= (style->LineCount - style->CurrentLine) * (style->Info.TimeSpacing * 1000.0f)
			|| style->Info.Spacing >= 0.0f) {
			style->Reset_Effects();
			style->Unknown274[2] = 0;
			style->Unknown274[3] = 0;
			style->Unknown274[1] = 0;
			style->Unknown274[4] = 0;
			style->Unknown274[9] = 0;
			style->Unknown274[10] = 0;
			style->Unknown274[11] = 0;
			if (all_done) {
				style->Unknown270 = 0;
				style->Unknown274[0] = 0;
				if (style->Unknown440 == 2) {
					// the last stage: Unknown450 says what then (0 again, 1 hide, 2 remove)
					switch (style->Unknown450) {
					case 0:
						style->Unknown440 = 0;
						break;
					case 1:
						style->Set_Hidden(1);
						break;
					case 2:
						style->Remove();
						break;
					}
				} else {
					style->Unknown440 = (style->Unknown440 + 1) % 3;
				}
				if (style->RestoreText) {
					// the text saved in Unknown2F0 back
					Copy_Text(style->Info.Text, style->SavedText);
					StringClass text(style->Info.Text); text.Peek_Buffer();
					Append_Dots(text, style->Unknown406);


					char *buffer = text.Get_Buffer(text.Get_Length()); Rebuild_Texture(style, buffer, true);
					rect[1] = style->TextWidth = style->Font->String_Pixel_Width(buffer);
					style->TextRect[3] = style->TextHeight = style->Font->Get_Height();
				}
			} else {
				rotation = -1.0f;
				style->Unknown270 -= limit;
				style->Unknown274[0] -= limit;
				style->Unknown440++;
			}
			rect[0] = 0;
			rect[1] = style->TextWidth;
			rect[2] = 0;
			Set_Complete(style, false);
			rect[3] = style->TextHeight;
			style->RevealedCount = 0;
			memset(style->LetterRevealed, 0, sizeof(style->LetterRevealed));
			int *changed = style->Unknown254; changed[0] = 0;
			changed[1] = 0;
			changed[2] = 0;
			changed[3] = 0;
			changed[4] = 0;
			changed[5] = 0;
		} else {
			style->Unknown274[11] += delta;
		}
		break;
	}
	}
}

/*
**	Reconstruction notes
**
**	0x6CA070 (56 bytes, Random_Letter, exact) sits right before 0x6CA0C0 in this object (inlined at its three
**	RANDLETTER call sites in 0x6CA0C0, out-of-line copy with thunk 0x40F2D6).
**	0x6CA0C0 (11,680 bytes) and 0x6D5B10 (0x80, now in fontsys.cpp): FNT4 of the POC queue (.work/poc/ledger.md), builder TXT2, run 2026-11-02.
**	Interim file (D137): the function before 0x6CA0C0 is fontdatabase.cpp's, the next one avatar_file's; no known file
**	fits. Both are FontSys members, as in the client (__thiscall over the style; PF, run 2026-11-02-night; 0x6D5B10
**	sits just before fontsys.cpp's Get_Obj_Space_Bounding_Sphere 0x6D5B90, so its file is probably fontsys.cpp).
**	ColorInfoStruct / EffectInfoStruct stay restated above: defining them in fontdatabase.h instantiates their TPoints
**	there, which costs fontdatabase.cpp's Load_Init its match (fontdatabase.cpp's notes).
**
**	The switch is the client's: EffectType 1..20 through the jump table 0x6CC4BC; the names are the ini words of
**	FontDatabaseClass::Get_Effect_Type 0x6C25A0 (PULSE ... STRETCH), the directions Get_Direction 0x6C2460's.
**	The constants from the client: 0.0062831 (2 pi / 1000 per ms), 500 / Speed (BLINK's period), 0.0005 / 0.002
**	(FADE / SCALE rates), 0.02 (SCROLL / MOVE), 0.01 (WIPE, TOGGLE), 0.001 (REVERT), 0.05 (STRETCH), 1/255, 1.9
**	(SCROLL's box: the attached object's bounding box Extent.X times 1.9), 1000 (STAY's Time in seconds); the
**	strings " " (0xB6E948) and "..." (0xB750A8, appended while Unknown406 is set). The text texture is rebuilt through
**	Unknown_6D8DC0 (fonttexture.cpp) on +0x2D0 with the font's XSpacing reset to MinXSpacing first (RANDLETTER, STAY).
**
**	fontmanager.h types as floats what this function reads and writes so: CurrentColor.Unknown0C (alpha), TargetColor.Color
**	(0..1), ScrollDistance (SCROLL's distance), Unknown488 (SHAKE's offset). 0x6CE4E0 (the font switch) is in unknown_6cce60.cpp.
**
**	Inline budget (FX, run 2026-11-21): Set_Complete is a file-local layer over the +0x404 stores; with it the client's
**	out-of-line Store_Length in LETTER (0x6CB343, 0x6CB425) follows. STRETCH's "..." goes through a one-line Add_Dots layer
**	(0x6CCE60's form, no reads) and STAY's copy has one dead Peek_Buffer read (D272; B1h's lead: the client's call string).
**	STRETCH stores Unknown448 through a reference local (B1x): the client rereads it for Set_XSpacing (0x6CBEC7), as VC6
**	does when the store goes through an alias; that also gives the copy's registers (EmptyString ecx, 0x6CBED3; 57 -> 43).
**
**	Read from the client's compares (B1, run 2026-11-27-night; residue 134 -> 69): RANDLETTER's and LETTER's shown clamp is
**	an if / else with length first (edi = length, cmp length, target / jl, 0x6CA3DE, 0x6CB2D8; it also sends STRETCH's copy
**	operator= out of line as the client, 0x6CBF44); FADE's and STRETCH's elapsed-time product is written in each branch
**	(fimul after the Initial / Intensity compare, 0x6CA313, 0x6CBE75), STRETCH over a rate local; wipe-out UP keeps its
**	clamp in a local (cmp ecx, eax after the +0x404 store, 0x6CB6A0); STRETCH stores rect[3] through style (fild
**	Unknown448 hoisted above the +0x42C store, 0x6CC05E). GLOW is always.h's max(C1, Ck) (B1h: its arguments loaded right to left, Ck first, &Colors[k] kept in eax, 0x6CB6FB-0x6CB715; 69 -> 57).
**	Stores through Vector3::operator[] (D3, run 2026-11-28; 43 -> 39): GLOW's and CYCLE's Z (Color[2]) and REVERT's
**	47C[0] go through the returned reference, an alias store that keeps the next store below it as in the client (the
**	+0x258 mark after the Z fstp, 0x6CB779 / 0x6CB8A6; +0x458 after the 47C store, 0x6CBC29); SHAKE's Y is .Y, the
**	operator[] it spent going to REVERT's (inline budget, D272: REVERT's alone costs STAY's operator= its call 0x6CC2AC).
**	STAY clears Unknown254 through a pointer local (39 -> 36): stores through one pointer keep their order, the client's
**	+0x254 .. +0x268 (0x6CC482; direct stores come out 25C, 260 first). Its live range costs LETTER's shown a stack slot
**	(it takes esi, 0x6CB2D8) unless another goes: SCROLL's ScrollDistance is used directly (the reference local gave the same
**	SCROLL code), and STAY's operator= has no dead read (the budget that sends its Get_Length out of line, 0x6CC2AC).
**	SHAKE stores its marks after both offsets (31 from 35): VC6 lets the direct +0x254 / +0x404 stores rise across the
**	direct +0x48C store into the fmul's latency but not above the Intensity load (effect may alias style), the client's
**	0x6CBA40-0x6CBA5A; with Y through operator[] (an alias store) they cannot cross it. GLOW's Z goes through a float
**	reference to the operator[] element (STAY's 274[11] + delta order, 0x6CC0FC).
**	STAY's Info.Text = Unknown2F0 goes through a one-line Copy_Text layer and its TextHeight store through style, not
**	rect (31 -> 29: the destructor's lea above the 2C8 store, 0x6CC3EC; alone the rect change costs the copy's
**	out-of-line Get_Length, 0x6CC2AC, which the layer keeps).
*/
