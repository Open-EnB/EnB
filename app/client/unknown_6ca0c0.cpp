// Earth & Beyond client (reconstruction): app\client\unknown_6ca0c0.cpp. Notes at the end of the file.
#include "unknown_6ca0c0.h"
#include "fontsys.h"
#include "fontstring.h"	// ColorInfoStruct, EffectInfoStruct
#include "font32bit.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\wwlib\wwstring.h"
#include "..\..\wwmath\aabox.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>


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

// RANDLETTER's, STRETCH's and STAY's "..." through fontsys.h's Append_Ellipsis (the client calls the += copy's Get_Length out of line, 0x6CAC4E, as 0x6D676E; STRETCH's inlines whole, the same bytes as written out). The texture rebuilds (XSpacing from MinXSpacing at +0xD28, then 0x6D8DC0 on +0x2D0) are written out at their three sites


// 0x6CA0C0 FontSys::Update_Effect
void FontSys::Update_Effect(EffectInfoStruct *effect)
{
	FontSys *style = this;
	if (effect == NULL) {
		return;
	}

	// Unknown270 is the effect clock (ms), Unknown274[0] its value at the last step. Unknown274[2], [3], [4], [5], [10]
	// are per-effect elapsed times, [7] is 1 on an effect's first step, [11] the STAY wait. Unknown254[k] = 2 marks a
	// property changed (0 the shake offset, 1 the color, 2 the rotation (Unknown2F4[1]), 3 the alpha, 4 the scale (Unknown2F4[0]), 5 the spacing).
	// IsComplete is 'complete' (Is_Complete), Unknown4C5 cleared means the mesh must be rebuilt.
	int now = style->Unknown270;
	int delta = now - style->Unknown274[0];



	int *rect = style->TextRect;			// left, right, top, bottom (pixels of the text texture)

	switch (effect->EffectType) {

	case FONT_EFFECT_PULSE: {
		if (style->Unknown274[7] == 1) {
			style->Unknown274[3] = 0;
		}
		style->Unknown2F4[0] = (float)sin((float)style->Unknown274[3] * effect->Speed * 0.0062831f) * effect->Intensity + 1.0f;
		style->Unknown254[4] = 2;
		style->IsComplete = true;
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_BLINK: {
		const int first_step = style->Unknown274[7] == 1;	// NAME 2 builder: the first step resets the blink clock
		if (first_step) {
			style->Unknown274[3] = 0;
		}
		int period = (int)(500.0f / effect->Speed);
		float half = (float)period * 0.5f;
		float phase = (float)(style->Unknown274[3] % period);
		if (phase <= half) {
			style->CurrentColor.Alpha = phase / half;
		} else {
			style->CurrentColor.Alpha = ((float)period - phase) / half;
		}
		style->Unknown254[3] = 2;
		style->IsComplete = true;
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_ROTATE: {
		if (style->Unknown274[7] == 1) {
			style->Unknown2F4[1] = -1.0f;
			style->Unknown274[2] = 0;
		}
		float angle = (float)style->Unknown274[2] * effect->Speed * 0.0062831f;
		if (effect->Initial == effect->Intensity) {
			style->Unknown2F4[1] = (float)-cos(angle);
			style->IsComplete = true;
		} else {
			if (angle > 1.5707963f) {
				angle = 1.5707963f;
				style->IsComplete = true;
			}
			if (effect->Initial < effect->Intensity) {
				style->Unknown2F4[1] = (float)-sin(angle);
			} else {
				style->Unknown2F4[1] = (float)-cos(angle);
			}
		}
		style->Unknown254[2] = 2;
		style->Unknown274[2] += delta;
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_FADE: {
		float rate = effect->Speed / 2000.0f;	// NAME 2 builder
		if (effect->Initial < 0.0) {
			style->CurrentColor.Alpha = Approach(style->CurrentColor.Alpha, effect->Intensity, (float)delta * rate);
		} else {

			if (effect->Initial < effect->Intensity) {
				style->CurrentColor.Alpha = WWMath::Min(effect->Intensity, rate * (float)style->Unknown274[4] + effect->Initial);



			} else {
				style->CurrentColor.Alpha = WWMath::Max(effect->Intensity, effect->Initial - rate * (float)style->Unknown274[4]);



			}
			style->Unknown274[4] += delta;
		}
		if (style->CurrentColor.Alpha == effect->Intensity) {
			style->IsComplete = true;
		}
		style->Unknown254[3] = 2;
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_RANDLETTER: {
		// The letters revealed so far (Speed per 200 ms), the rest random characters (or spaces with Initial <= 0).

		int length = style->Info.Text.Get_Length();	// NAME 2 builder: source text character count
		int target = (int)((float)style->Unknown270 * effect->Speed) / 200;
		int shown = min(length, target);	// NAME 2 builder: revealed character count
		StringClass text;

		if (effect->Direction == FONT_DIRECTION_RIGHT) {
			// left to right: the first letters, then random ones
			StringClass head(style->Info.Text); int count = length - shown;	// NAME 2 builder [head, count]: revealed prefix and trailing random count
			head.Erase(shown, count);
			head.Get_Length();	// the client's own statement, its result unused: a whole Get_Length (empty test, [buffer - 4], strlen, the length stored) at 0x6CA50B-0x6CA52D before the copy's length read
			text = head;
			for (int i = count; i > 0; i--) {
				text += Random_Letter();
			}
		} else if (effect->Direction == FONT_DIRECTION_LEFT) {
			// right to left: random letters, then the last ones
			StringClass tail(style->Info.Text); int count = length - shown;	// NAME 2 builder [tail, count]: revealed suffix and leading random count
			for (int i = count; i > 0; i--) {
				text += Random_Letter();
			}
			tail.Erase(0, count);
			tail.Get_Length();	// the client's own statement, as head's (0x6CA7D7-0x6CA7FD)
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

		style->Append_Ellipsis(text);

		char *buffer = text.Get_Buffer(text.Get_Length()); style->Font.Peek()->XSpacing = style->Font.Peek()->MinXSpacing; style->Unknown4C4 = style->TextTexture.Unknown_6D8DC0(&style->Font, buffer, 0);	// NAME 2 builder: the text 0x6D8DC0 prints
		style->Unknown4C5 = false;
		rect[0] = 0;
		rect[1] = style->TextWidth = style->Font->String_Pixel_Width(buffer);
		if (target > length) {
			style->IsComplete = true;
		} else {
			style->IsComplete = false;
		}
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_SCROLL: {
		// Position is the text's position; Unknown4DC / Unknown4E0 the x / y scale Render undoes
		float step = (float)delta * effect->Speed / 50.0f;	// NAME 2 builder
		switch (effect->Direction) {
		case FONT_DIRECTION_UP:
			if (style->CurrentLine > 0) {
				// a line of a multi-line template stops at its last line's place (Unknown454)
				style->Position.Y = WWMath::Min(style->Unknown454, step + style->Position.Y);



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
					AABoxClass bounds = attach->Get_Bounding_Box();	// NAME 2 builder: the attached sub-object's box (24-byte slot at [esp+0x24], Extent.X at +0x30)
					float width, height;
					style->Unknown_6D5B10(width, height);
					int box = (int)(bounds.Extent.X * 1.9f);	// NAME 2 builder: the box's width on screen, 1.9 times its X extent
					if (width > (float)box) {
						float move = step / style->Unknown4DC;
						style->Position.X = style->Position.X - move;
						style->Unknown4C5 = false;
						style->ScrollDistance = move + style->ScrollDistance;
						if (style->ScrollDistance > width) {
							float sum = width;	// NAME 2 builder: total wrap shift (width + the box's width)
							sum += (float)box;
							style->Position.X = sum + style->Position.X;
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
		float step = (float)delta * effect->Speed / 50.0f;	// NAME 2 builder
		Vector3 pos;	// NAME 2 builder: where the text is; the client keeps y in pos.Y ([esp+0x40]) in both arms and reads Get_Position's result through eax (0x6CB00B)
		if (style->UseAbsolutePosition) {
			pos.X = style->Unknown464.X;
			pos.Y = style->Unknown464.Y;
		} else {
			pos = style->Get_Position();
		}
		float x = style->Info.Target.X * 640.0f - pos.X;	// NAME 2 builder: target X offset from pos
		float y = style->Info.Target.Y * 480.0f - pos.Y;	// NAME 2 builder: target Y offset from pos
		const bool at_target = style->Position.X == x && style->Position.Y == y;	// NAME 2 builder: both position components have reached their limits
		if (at_target) {
			style->IsComplete = true;
			return;
		}
		const float x_step = step / style->Unknown4DC;	// NAME 2 builder: horizontal movement in text coordinates
		style->Position.X = Approach(style->Position.X, x, x_step);
		style->Position.Y = Approach(style->Position.Y, y, step / style->Unknown4E0);
		style->IsComplete = false;
		break;
	}

	case FONT_EFFECT_SCALE: {
		float rate = effect->Speed / 500.0f;	// NAME 2 builder
		const bool approach_target = effect->Initial < 0.0f;	// NAME 2 builder: a negative initial scale selects Approach
		if (approach_target) {
			style->Unknown2F4[0] = Approach(style->Unknown2F4[0], effect->Intensity, (float)delta * rate);
		} else {
			const bool growing = effect->Initial < effect->Intensity;	// NAME 2 builder: initial scale is below the target
			if (growing) {
				style->Unknown2F4[0] = WWMath::Min(effect->Intensity, rate * (float)style->Unknown274[5] + effect->Initial);



			} else if (effect->Initial > effect->Intensity) {
				style->Unknown2F4[0] = WWMath::Max(effect->Intensity, effect->Initial - rate * (float)style->Unknown274[5]);



			}
			style->Unknown274[5] += delta;
		}
		const bool at_target = style->Unknown2F4[0] == effect->Intensity;	// NAME 2 builder: current scale has reached the target
		if (at_target) {
			style->IsComplete = true;
		}
		style->Unknown254[4] = 2;
		style->Unknown4C5 = false;
		break;
	}

	case FONT_EFFECT_LETTER:
	case FONT_EFFECT_WIPE: {
		// A clip of the texture rectangle growing (Intensity > 0) or shrinking from one side: WIPE by time,
		// LETTER by the width of the letters shown so far.
		style->IsComplete = false;
		int amount;
		if (effect->EffectType == FONT_EFFECT_WIPE) {
			int value = (int)((float)style->Unknown270 * effect->Speed * 0.01f);
			amount = max(1, value);
		} else {
			int length = style->Info.Text.Get_Length();
			int target = (int)((float)style->Unknown270 * effect->Speed) / 200;
			int shown = min(length, target);	// NAME 2 builder: revealed character count
			StringClass text(style->Info.Text.Get_Buffer(length));
			if (effect->Direction == FONT_DIRECTION_RIGHT) {
				text.Erase(shown, length - shown);
			} else {
				text.Erase(0, length - shown);
			}
			int value = style->Font->String_Pixel_Width(text.Get_Buffer(text.Get_Length()));
			amount = max(1, value);
		}



		int old, val;	// NAME 2 builder [old, val]: previous clip edge and clamped wipe height
		if (effect->Intensity > 0.0f) {
			// wiping in
			switch (effect->Direction) {
			case FONT_DIRECTION_LEFT: {
				old = style->TextRect[0];
				rect[0] = max(style->TextWidth - amount, 1);
				style->TextRect[1] = style->TextWidth;
				const int at_limit = style->TextRect[0] == 1;	// NAME 2 builder: this wipe edge has reached its limit
				if (at_limit) {
					style->IsComplete = true;
				}
				if (old != style->TextRect[0]) style->Unknown4C5 = false;
				break;
			}
			case FONT_DIRECTION_RIGHT: {
				old = style->TextRect[1];
				rect[0] = 0;
				rect[1] = min(amount, style->TextWidth);
				const int at_limit = rect[1] == style->TextWidth;	// NAME 2 builder: this wipe edge has reached its limit
				if (at_limit) {
					style->IsComplete = true;
				}
				if (old != rect[1]) style->Unknown4C5 = false;
				break;
			}
			case FONT_DIRECTION_UP: {
				old = style->TextRect[2];
				rect[2] = max(style->TextHeight - amount, 0);
				rect[3] = style->TextHeight;
				const int at_limit = rect[2] == 0;	// NAME 2 builder: this wipe edge has reached its limit
				if (at_limit) {
					style->IsComplete = true;
				}
				if (old != rect[2]) style->Unknown4C5 = false;
				break;
			}
			case FONT_DIRECTION_DOWN: {
				old = style->TextRect[3];
				rect[2] = 0; val = min(amount, style->TextHeight);
				style->TextRect[3] = val;
				const int at_limit = val == style->TextHeight;	// NAME 2 builder: this wipe edge has reached its limit
				if (at_limit) {
					style->IsComplete = true;
				}
				if (old != val) style->Unknown4C5 = false;
				break;
			}
			}
		} else {
			// wiping out
			switch (effect->Direction) {
			case FONT_DIRECTION_LEFT: {
				old = style->TextRect[1];
				rect[0] = 0;
				rect[1] = max(style->TextWidth - amount, 1);
				const int at_limit = rect[1] == 1;	// NAME 2 builder: this wipe edge has reached its limit
				if (at_limit) {
					style->IsComplete = true;
				}
				if (old != rect[1]) style->Unknown4C5 = false;
				break;
			}
			case FONT_DIRECTION_RIGHT: {
				old = style->TextRect[0];
				rect[0] = min(amount, style->TextWidth);
				rect[1] = style->TextWidth;
				const int at_limit = style->TextRect[0] == style->TextWidth;	// NAME 2 builder: this wipe edge has reached its limit
				if (at_limit) {
					style->IsComplete = true;
				}
				if (old != rect[0]) style->Unknown4C5 = false;
				break;
			}
			case FONT_DIRECTION_UP: {
				old = style->TextRect[3];
				rect[2] = 0;
				int value = max(style->TextHeight - amount, 1);	// NAME 2 builder: clamped wipe-out height
				rect[3] = value;
				const int at_limit = rect[3] == 1;	// NAME 2 builder: this wipe edge has reached its limit
				if (at_limit) {
					style->IsComplete = true;
				}
				if (old != value) style->Unknown4C5 = false;
				break;
			}
			case FONT_DIRECTION_DOWN: {
				old = style->TextRect[2]; val = min(amount, style->TextHeight);
				rect[2] = val;
				style->TextRect[3] = style->TextHeight;
				const int at_limit = val == style->TextHeight;	// NAME 2 builder: this wipe edge has reached its limit
				if (at_limit) {
					style->IsComplete = true;
				}
				if (old != rect[2]) style->Unknown4C5 = false;
				break;
			}
			}
		}
		break;
	}

	case FONT_EFFECT_GLOW: {
		// the brighter of the two colors, channel by channel
		style->Unknown4C5 = false;


		style->TargetColor.Color.X = (float)(max(style->Colors[1]->RGB.X, style->Colors[style->ColorIndex]->RGB.X)) * 0.00392156f;
		style->TargetColor.Color.Y = (float)(max(style->Colors[1]->RGB.Y, style->Colors[style->ColorIndex]->RGB.Y)) * 0.00392156f;
		style->TargetColor.Color[2] = (float)(max(style->Colors[1]->RGB.Z, style->Colors[style->ColorIndex]->RGB.Z)) * 0.00392156f;
		style->Unknown254[1] = 2;
		break;
	}

	case FONT_EFFECT_DROP: {
		style->Unknown444 = 1;
		style->Unknown418 = (int)effect->Offset.X;
		style->DropOffsetY = (int)effect->Offset.Y;
		style->IsComplete = true;
		break;
	}

	case FONT_EFFECT_CYCLE: {
		// between the two colors on a sine
		style->Unknown4C5 = false;
		const int first_step = style->Unknown274[7] == 1;	// NAME 2 builder: the first step resets the color cycle clock
		if (first_step) {
			style->Unknown274[3] = 0;
		}
		const ColorInfoStruct *second = style->Colors[1];
		const ColorInfoStruct *current = style->Colors[style->ColorIndex];
		float wave = sin((float)style->Unknown274[3] * effect->Speed * 0.0062831f);
		TPoint3D<int> half = (second->RGB - current->RGB) / 2;
		TPoint3D<int> mid = (second->RGB + current->RGB) / 2;	// NAME 2 builder: midpoint RGB between second and current color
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
		style->IsComplete = true;
		break;
	}

	case FONT_EFFECT_SHAKE: {
		style->Unknown4C5 = false;
		float dx = (float)rand() * effect->Intensity * (1.0f / 32768.0f);
		float dy = (float)rand() * effect->Intensity * (1.0f / 32768.0f);
		style->Unknown488[0] = effect->Intensity * 0.5f - dx;
		style->Unknown488.Y = effect->Intensity * 0.5f - dy;
		style->Unknown254[0] = 2;
		style->IsComplete = true;
		break;
	}

	case FONT_EFFECT_REVERT: {
		// the scale, alpha and rotation back to 1, 1, -1 unless another effect drives them; the position back
		float step = (float)delta * effect->Speed * 0.001f;
		const int restore_scale = style->Unknown254[4] == 0 && style->Unknown2F4[0] != 1.0f;	// NAME 2 builder: undriven scale returns to 1
		if (restore_scale) {
			style->Unknown2F4[0] = Approach(style->Unknown2F4[0], 1.0f, step);
			style->Unknown4C5 = false;
		}
		const int restore_alpha = style->Unknown254[3] == 0 && style->CurrentColor.Alpha != 1.0f;	// NAME 2 builder: undriven alpha returns to 1
		if (restore_alpha) {
			style->CurrentColor.Alpha = Approach(style->CurrentColor.Alpha, 1.0f, step);
			style->Unknown4C5 = false;
		}
		const int restore_rotation = style->Unknown254[2] == 0 && style->Unknown2F4[1] != -1.0f;	// NAME 2 builder: undriven rotation returns to -1
		if (restore_rotation) {
			style->Unknown2F4[1] = Approach(style->Unknown2F4[1], -1.0f, step);
			style->Unknown4C5 = false;
		}
		const int restore_line_y = style->CurrentLine > 0 && style->Unknown274[7] == 0 && style->Position.Y != style->Unknown470.Y;	// NAME 2 builder: the current line returns to its original Y
		if (restore_line_y) {
			style->Position.Y = style->Unknown470.Y;
			style->Unknown4C5 = false;
		}
		const int restore_line_x = style->Unknown274[7] == 0 && style->Position.X != style->Unknown470.X;	// NAME 2 builder: the text returns to its original X
		if (restore_line_x) {
			style->Position[0] = style->Unknown470.X;
			style->ScrollDistance = 0;
			style->Unknown4C5 = false;
		}
		const int restore_font = style->FontIndex == 1 && style->Unknown274[7] == 0;	// NAME 2 builder: the first font is restored
		if (restore_font) {
			style->FontIndex = 0;
			style->Unknown_6CE4E0(0);
			style->Unknown4C5 = false;
		}
		break;
	}

	case FONT_EFFECT_SCROLL_REVERT: {
		// as REVERT, the vertical position only
		float step = (float)delta * effect->Speed * 0.001f;
		const int restore_scale = style->Unknown254[4] == 0 && style->Unknown2F4[0] != 1.0f;	// NAME 2 builder: undriven scale returns to 1
		if (restore_scale) {
			style->Unknown2F4[0] = Approach(style->Unknown2F4[0], 1.0f, step);
			style->Unknown4C5 = false;
		}
		const int restore_alpha = style->Unknown254[3] == 0 && style->CurrentColor.Alpha != 1.0f;	// NAME 2 builder: undriven alpha returns to 1
		if (restore_alpha) {
			style->CurrentColor.Alpha = Approach(style->CurrentColor.Alpha, 1.0f, step);
			style->Unknown4C5 = false;
		}
		const int restore_rotation = style->Unknown254[2] == 0 && style->Unknown2F4[1] != -1.0f;	// NAME 2 builder: undriven rotation returns to -1
		if (restore_rotation) {
			style->Unknown2F4[1] = Approach(style->Unknown2F4[1], -1.0f, step);
			style->Unknown4C5 = false;
		}
		const int restore_line_y = style->CurrentLine > 0 && style->Unknown274[7] == 0 && style->Position.Y != style->Unknown470.Y;	// NAME 2 builder: the current line returns to its original Y
		if (restore_line_y) {
			style->Position.Y = style->Unknown470.Y;
			style->Unknown4C5 = false;
		}
		const int restore_font = style->FontIndex == 1 && style->Unknown274[7] == 0;	// NAME 2 builder: the first font is restored
		if (restore_font) {
			style->FontIndex = 0;
			style->Unknown_6CE4E0(0);
			style->Unknown4C5 = false;
		}
		break;
	}

	case FONT_EFFECT_SWITCH: {
		// to the other font (Info.FontType[1]) once, at the effect's start
		const bool switch_font = style->Unknown274[9] == 0 || (style->Unknown274[7] == 1 && style->Unknown274[8] == 0);	// NAME 2 builder: the effect changes the active font
		if (switch_font) {
			style->FontIndex = 1 - style->FontIndex;
			style->Unknown_6CE4E0(style->FontIndex);
		}
		style->IsComplete = true;
		style->Unknown4C5 = false;
		style->Unknown274[9]++;
		break;
	}

	case FONT_EFFECT_STRETCH: {
		// the letter spacing from Initial toward Intensity
		float rate = effect->Speed / 20.0f;	// NAME 2 builder
		float spacing;
		if (effect->Initial < effect->Intensity) {
			spacing = WWMath::Min(effect->Intensity, rate * (float)style->Unknown274[10] + effect->Initial);


		} else {
			spacing = WWMath::Max(effect->Intensity, effect->Initial - rate * (float)style->Unknown274[10]);


		}
		style->Unknown448 = (int)spacing;
		int &xs = style->Unknown448; style->Font->Set_XSpacing(xs);	// NAME 2 builder: alias read keeps the client's reload after the direct store (0x6CBEC7)
		StringClass text(style->Info.Text);
		style->Append_Ellipsis(text);


		char *buffer = text.Get_Buffer(text.Get_Length()); style->Unknown4C4 = style->TextTexture.Unknown_6D8DC0(&style->Font, buffer, 0);	// NAME 2 builder: the text 0x6D8DC0 prints
		rect[1] = style->TextWidth = style->Font->String_Pixel_Width(buffer);
		style->TextRect[3] = style->TextHeight = style->Font->Get_Height();
		style->Unknown274[10] += delta;
		if ((float)style->Unknown448 == effect->Intensity) {
			style->IsComplete = true;
		}
		style->Unknown254[5] = 2;
		bool &dirty = style->Unknown4C5; dirty = false;	// NAME 2 builder: alias store pins Unknown4C5 = false below ~StringClass's lea (0x6CC097)
		break;
	}

	case FONT_EFFECT_STAY: {
		// Time seconds (negative: until the others complete), then the next stage of the text's life (Unknown440)
		int limit = (int)(effect->Time * 1000.0f);
		bool timed_out = now >= limit && limit >= 0;	// NAME 2 builder: whether positive stay time has elapsed
		bool all_done = limit < 0 && style->IsComplete;
		if (!timed_out && !all_done) {
			break;
		}
		const int elapsed = style->Unknown274[11] + delta;	// NAME 2 builder: time accumulated in STAY
		if (elapsed >= (style->LineCount - style->CurrentLine) * (style->Info.TimeSpacing * 1000.0f)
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
				const int phase = style->Get_Effect_Phase();	// NAME 2 builder: current effect phase
				if (phase == 2) {
					// the last stage: Unknown450 says what then (0 again, 1 hide, 2 remove)
					const int action = style->Unknown450;	// NAME 2 builder: the configured action after the last phase
					switch (action) {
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
					const int next_phase = (style->Get_Effect_Phase() + 1) % 3;	// NAME 2 builder: the next of the three effect phases
					style->Unknown440 = next_phase;
				}
				if (style->RestoreText) {
					// the text saved in Unknown2F0 back
					style->Info.Text = style->SavedText;
					StringClass text(style->Info.Text);	// NAME 2 builder
					style->Append_Ellipsis(text);


					char *buffer = text.Get_Buffer(text.Get_Length()); style->Font.Peek()->XSpacing = style->Font.Peek()->MinXSpacing; style->Unknown4C4 = style->TextTexture.Unknown_6D8DC0(&style->Font, buffer, 0);	// NAME 2 builder: the text 0x6D8DC0 prints
					rect[1] = style->TextWidth = style->Font->String_Pixel_Width(buffer);
					style->TextRect[3] = style->TextHeight = style->Font->Get_Height();
				}
			} else {
				style->Unknown2F4[1] = -1.0f;
				style->Unknown270 -= limit;
				style->Unknown274[0] -= limit;
				style->Unknown440++;
			}
			rect[0] = 0;
			rect[1] = style->TextWidth;
			rect[2] = 0;
			style->Set_Complete(false);
			rect[3] = style->TextHeight;
			style->Clear_Revealed_Letters();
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

// ---- 0x6CCE60-0x6CE960: FontSys's members after the layout core (formerly unknown_6cce60.cpp)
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
		ColorInfoStruct *&color = Colors[ColorIndex];	// NAME 2 builder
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
		StringClass text = Info.Text;	// NAME 2 builder
		Append_Ellipsis(text);


		const char *buf = text.Get_Buffer(text.Get_Length());	// NAME 2 builder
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
	float sx = (float)Width * 0.0015625f;		// 1 / 640  // NAME 2 builder
	float sy = (float)Height * 0.0020833334f;	// 1 / 480  // NAME 2 builder
	float x;	// NAME 2 builder
	float y;	// NAME 2 builder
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
		int a = (int)((float)(TextWidth / 2) + Info.BoxOffset.X);	// NAME 1 neutral: one box edge, its use not shown
		int b = (int)((float)(TextHeight / 2) + Info.BoxOffset.Y);	// NAME 1 neutral: one box edge, its use not shown
		if (Info.Rotate90) {
			int t = b;	// NAME 1 neutral: a swap temporary
			b = a;
			a = t;
		}
		Vector3 pos;	// NAME 2 builder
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
		for (int i = 0; i < 0xFF; i++) {	// NAME 2 builder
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
	EffectInfoStruct *effect = Effects[5][index];	// NAME 2 builder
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
void FontSys::Unknown_6CDAB0(EffectInfoStruct *effect)	// NAME 1 neutral [effect 2]: fontsys.h names the function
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
				for (int i = 0; i < 0xFF; i++) LetterRevealed[i] = 0;	// NAME 2 builder
			}
			break;
	}
}

// (Font32Bit::XSpacing (+0xD28) back to MinXSpacing (+0xD2C) is written out at its sites: the file-local Reset_XSpacing layer held nothing, FX)





// (Change_Text's effects site prints the text written out, its buffer through SavedText.Peek_Buffer(): the inline
// accessor in the argument position is the unit the file-local Print_Text layer stood for, FX)







struct UnknownFontSys254Struct { int Unknown00[6]; int Unknown18; int Unknown1C; int Unknown20[16]; void Reset() { Unknown18 = 0; Unknown1C = 0; Unknown20[0] = 0; Unknown20[1] = 0; Unknown20[2] = 0; Unknown20[3] = 0; Unknown20[4] = 0; Unknown20[5] = 0; Unknown20[6] = 0; Unknown20[7] = 0; Unknown20[8] = 0; Unknown20[9] = 0; Unknown20[10] = 0; Unknown20[11] = 0; for (int k = 0; k < 4; k++) Unknown20[12 + k] = 0; Unknown00[0] = 0; Unknown00[1] = 0; Unknown00[2] = 0; Unknown00[3] = 0; Unknown00[4] = 0; Unknown00[5] = 0; } };	// NAME 1 [UnknownFontSys254Struct, Reset, Unknown00, Unknown18, Unknown1C, Unknown20, k 2]: neutral (D10): FontSys +0x254..+0x2B0 as the sub-object the client resets through its own pointer (the stores 0x6D5170 repeats in this order; as this-> members VC6 keeps Change_Text's seven loads / stores below the earlier member stores); provisional view until fontsys.h holds it
static inline void Set_Opaque_Color(FontStyleColorStruct *c, float r, float g, float b) { c->Color.Set(r, g, b); c->Alpha = 1.0f; }	// device (D302): inline-helper, holds 0x6CDBC0 (DEV 2026-12-09: written out at both sites, res 4)	// NAME 3 agree qwen+sonnet [c 2, r 2, g 2, b 2]: what it does; the colour and its alpha through one pointer (the client schedules the alpha store above the three fstp: one base, no alias)
// 0x6CDBC0: the client's profile label 'FontSys::Change_Text'. The new text (NULL or empty is " ") into +0x2F0 and Info.Text,
// rendered into +0x2D0's texture when it changed, the text rectangle from the font. With unknown set the effects
// start over (1: every effect state reset first; else, with EffectOff effects, the style only goes to state 2: the
// off effects run first); without it the text is replaced in place (the position x back to +0x470's).
void FontSys::Change_Text(const char *text, int unknown)	// NAME 2 builder [text 2, unknown 1]: the client's profile label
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
				for (int j = 0; j < 0xFF; j++) {	// NAME 2 builder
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
			for (int i = 0; i < 4; i++) {	// NAME 2 builder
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
	char buffer[0x400];	// NAME 2 builder
	if (format) {
		va_list args;	// NAME 2 builder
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
	StringClass text(Info.Text);	// NAME 2 builder
	Append_Ellipsis(text);
	char *buffer = text.Get_Buffer(SavedText.Get_Length());	// NAME 2 builder
	FontStruct *font = fontDatabase->Find_Font(Info.FontType[FontIndex], Scale);	// NAME 2 builder
	Font = font->font32Ptr;
	Font->XSpacing = Font->MinXSpacing;
	Unknown4C4 = TextTexture.Unknown_6D8DC0(&Font, buffer, 0);
	TextRect[1] = TextWidth = Font->String_Pixel_Width(buffer);
	TextRect[3] = TextHeight = Font->Get_Height();
	Unknown4C5 = false;
}

// 0x6CE7D0: the style restarted in state unknown (+0x440: 0 the EffectOn effects, 1 EffectConst, 2 EffectOff): the
// clocks and effect states cleared, the text placed again (0x6D5D40) and its rectangle reset to the text's size.
void FontSys::Unknown_6CE7D0(int unknown)	// NAME 1 neutral [unknown 1]: fontsys.h names the function
{
	int i;	// NAME 2 builder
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
	int old = ColorIndex;	// NAME 2 builder
	ColorIndex = (on != false);
	if (ColorIndex != old) {
		Unknown4C5 = false;
	}
	if (Unknown254[1] == 0) {
		Unknown254[1] = 1;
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
**	ColorInfoStruct / EffectInfoStruct are fontstring.h's (defined once since the audit 2026-11-29, item #2; out of fontdatabase.h since IMD2, 2026-12-09: retail's object has no <string> initialiser, so it never included fontdatabase.h).
**
**	The switch is the client's: EffectType 1..20 through the jump table 0x6CC4BC; the names are the ini words of
**	FontDatabaseClass::Get_Effect_Type 0x6C25A0 (PULSE ... STRETCH), the directions Get_Direction 0x6C2460's.
**	The constants from the client: 0.0062831 (2 pi / 1000 per ms), 500 / Speed (BLINK's period), 0.0005 / 0.002
**	(FADE / SCALE rates), 0.02 (SCROLL / MOVE), 0.01 (WIPE, TOGGLE), 0.001 (REVERT), 0.05 (STRETCH), 1/255, 1.9
**	(SCROLL's box: the attached object's bounding box Extent.X times 1.9), 1000 (STAY's Time in seconds); the
**	strings " " (0xB6E948) and "..." (0xB750A8, appended while Unknown406 is set). The text texture is rebuilt through
**	Unknown_6D8DC0 (fonttexture.cpp) on +0x2D0 with the font's XSpacing reset to MinXSpacing first (RANDLETTER, STAY).
**
**	fontmanager.h types as floats what this function reads and writes so: CurrentColor.Alpha (alpha), TargetColor
**	(0..1), ScrollDistance (SCROLL's distance), Unknown488 (SHAKE's offset). 0x6CE4E0 (the font switch) is further down this file.
**
**	CB1 (run 2026-12-08, agy Gemini 4 Carbon high): masked 15 -> 13, regs 9 -> 7, raw 17 -> 13 (mismatched regions
**	4 -> 3 of 110; 107 of 110 regions 0/0 raw exact, unwind map and all 4 jump tables equal):
**	dropped six invented locals/references (top-level alpha, scale, rotation references, RANDLETTER's source
**	reference, GLOW's z reference, and SCROLL LEFT's box_width local): without rotation's alias-store barrier
**	Unknown2F4[1] = -1.0f lets VC6 hoist Unknown440's load above it at 0x6CC40B (r109 2 -> 0), paired with
**	FontSys::Get_Effect_Phase() in STAY (matching Unknown_6D60C0 and Update_Text) to keep STRETCH's Append_Ellipsis
**	Store_Length out of line at 0x6CBF92; without box_width VC6 CSEs (float)box across width > (float)box and
**	width + (float)box, restoring [esp+0x18] + [esp+0x1c] at 0x6CAED6 (r63 raw 2 -> 0); CYCLE's mid restored to
**	natural TPoint3D<int> mid = (second->RGB + current->RGB) / 2, MOVE's x / y declared at first use, and STAY's
**	timed_out simplified to now >= limit && limit >= 0. Left (13): r43/r46/r49 (9+2+2) RANDLETTER operator+=(char)
**	SIB [buf+len] vs [len+buf] operand order and site b's cross-jump into 0x6CA9B1.
**	N28 (run 2026-12-05, agy Neon round two): masked 20 -> 15, regs 14 -> 9, raw 22 -> 17 (mismatched regions 5 -> 4 of 111):
**	all 25 provisional Set_Complete calls replaced with direct style->IsComplete stores, traded against 7 real WWMath::Min/Max
**	float clamps (FADE / SCROLL UP / SCALE / STRETCH), 12 real always.h min/max int clamps (RANDLETTER / WIPE / LETTER / all 8
**	WIPE arms) and the natural AABoxClass bounds = attach->Get_Bounding_Box() copy in SCROLL LEFT; DOWN wipe-in / wipe-out
**	clamp into a shared val = min(amount, style->TextHeight) local (matching UP wipe-out's value local), making r78 WIPE
**	(171/171), r80 CYCLE (174/174) and r97 STAY (48/48) 0/0 exact while keeping amount in edi. Left (15): r43/r46/r49 13,
**	r110 @0x6CC40B 2. Key-shift sweep (s04..s64) confirms 0x6CA0C0 is not key % 64 sensitive.
**	N3 (run 2026-12-05, agy Neon): masked 24 -> 20, regs 18 -> 14, raw 26 -> 22 (mismatched regions 7 -> 5 of 111):
**	STRETCH's Unknown448 stored directly then read through int &xs (r85 0x6CBEBB 2 -> 0: Font loads above the store
**	and Unknown448 reloads after it), STRETCH's Unknown4C5 cleared through bool &dirty (r95 0x6CC089 2 -> 0: 254[5]
**	stays above ~StringClass's lea, 4C5 below it), SCROLL LEFT's wrap shift summed in float sum = width + box_width
**	(keeps r64 0x6CAED6 0/0). Devices measured: Approach (fontsys.h) is client-evidenced (inlined in place 399-562,
**	FADE only 120, by-ref void 324; client 0x6CA2A4 spills target by value); head/tail Get_Length() removed 231.
**	WWMath::Min / Max match all 7 float clamps (FADE / SCROLL UP / SCALE / STRETCH) byte-for-byte (spend 7 inline
**	units, pushing RANDLETTER's Append_Ellipsis out of line unless Set_Complete calls are cut). r43/r46/r49: win20
**	(after RANDLETTER) shifted FO_Live's window and k=1..6,11,13,15,17 oscillates (k=6 d flips, k=11 back, k=13
**	L L L B B B exact, k=15 back, k=17 B B B L). Left (20): r43/r46/r49 13, r78 DOWN wipes 5 (171/171 regs 0 with
**	TextRect[3] = amount and amount == TextHeight, amount esi vs edi), r110 0x6CC40B 2.
**	FO (run 2026-12-04): the frame is the client's 0x38 (was 0x2C; masked 27 -> 24, raw 260 -> 26, the unwind funclets
**	equal): SCROLL LEFT's box is an AABoxClass local whose Extent.X alone is written, the lone slot at [esp+0x30] of a
**	24-byte object at 0x24 (0x6CAE6B / 0x6CAE74; a whole copy has the frame too but its two Vector3 copy expansions
**	turn CYCLE's X sum, 0x6CB82A: 30; a Vector3 extent shares MOVE's slot and leaves 0x2C); MOVE's position is a
**	Vector3 set per arm: X / Y from Unknown464 (y kept at pos.Y, [esp+0x40], 0x6CAFF9), or assigned from Get_Position,
**	whose temporary VC6 packs onto pos itself (lea edx, [esp+0x3c]; fld [eax]; the Y copied onto itself, 0x6CB010).
**	Left (24): r43 / r46 / r49 13 (below), DOWN's wipe compares 5, three scheduled movs (0x6CBEBB, 0x6CC089, 0x6CC40B).
**	RANDLETTER's appends (r43 / r46 / r49): the client's four random-order sites share one tail from cmp bl, [m_NullChar]
**	(0x6CA9B1; a memory compare, where the unmerged RIGHT / LEFT sites reload al first: the merge is made before codegen)
**	and store [buf + len] at the three later sites, [len + buf] at the first and in the RIGHT / LEFT loops; ours stores
**	[len + buf] at all six in every real form tried (about 190: locals live or dead, char locals and copies, references,
**	pointers, inline layers, codeless expansions, continue / else-if / flag loop bodies). The order is state, not
**	spelling: in the exact Split_Four 0x6C2A10 the one site flips with a second char variable, and again at four live ints.
**	What sets it here (diagnostics, never kept): the count of locals with two definitions that are live ahead of the
**	site, in an earlier case or at the top (a later case does not count; branches alone and dead locals count nothing,
**	single-definition locals far less: 56 where 20 do). 14 such locals flip site d, 20 site c as well; a dummy inline
**	with two of them gives the client's L L L B B B at 13 to 17 expansions, and there r43 / r46 / r49 are exact, the tail
**	merge included (18 and more reshape the whole case). So the client's source holds about 26 to 34 more such
**	definitions ahead of site b than this one, in code that compiles the same. At any such count five regions that are
**	exact now move (0x6CAE83 2, 0x6CB7A8 6, 0x6CC0BE 1, 0x6CC2B1 3, 0x6CC2C0 9): their forms belong to this count.
**	No real form found: always.h's min / max for the int clamps is the same code and flips nothing (the float ones
**	cost 2 at 0x6CAE83), locals declared with an initial value and assigned afterwards give 56, STAY's forms 26 to 111.
**	SB (run 2026-12-04): the +0x404 stores through FontSys::Set_Complete(bool), an inline member beside Is_Complete (264 -> 85;
**	through style-> 87, only the true stores 99, only the false ones 168); the file-local Rebuild_Texture written out at its
**	three sites and STRETCH's "..." through Append_Ellipsis (both the same bytes). STAY's reveal reset through
**	FontSys::Clear_Revealed_Letters() (85 -> 27): one statement-level inline unit anywhere after STAY's copy (a dead
**	read there counts the same, never kept) sends the copy's operator= Get_Length out of line and STRETCH's as the client.
**	F4 (run 2026-12-03-night): RANDLETTER's two Get_Length statements after Erase are back (365 -> 264): the client's bytes hold them (above), they are not devices.
**	D302 (D14, run 2026-12-03-night, rule C5): the dead Get_Length / Peek_Buffer reads and the invented file-local layers
**	Set_Complete (the +0x404 stores), Add_Dots and Copy_Text are gone: they held no pair, only residue (29 -> 365; the
**	earlier form is stashed in docs/attempts/6CA0C0/). The notes below describe that earlier form.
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
**
**	One object with 0x6CCE60-0x6CE960 (was unknown_6cce60.cpp, merged 2026-12-11 by IM2): the client has one
**	prime list between fontdatabase's 0xAFEA50 and fontmanager's 0xAFEB88 (0xAFEADC, before 0x6CA0C0's
**	literals 0xAFEB64-0xAFEB87); 0x6CCE60's code needs FontDatabaseClass (Find_Font) and so <hash_map.h>, which
**	this object now reaches through it instead of a bare include. Notes of that part:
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
