// Earth & Beyond client (reconstruction): app\client\unknown_6ca0c0.h. Interim file (D137): see unknown_6ca0c0.cpp's notes.
#ifndef UNKNOWN_6CA0C0_H
#define UNKNOWN_6CA0C0_H

class EffectsInfo;

// EffectsInfo::EffectType: the ini words FontDatabaseClass::Get_Effect_Type 0x6C25A0 maps  // NAME 2: the client's ini words
enum FontEffectType
{
	FONT_EFFECT_NONE = 0,
	FONT_EFFECT_PULSE = 1,
	FONT_EFFECT_BLINK = 2,
	FONT_EFFECT_ROTATE = 3,
	FONT_EFFECT_FADE = 4,
	FONT_EFFECT_RANDLETTER = 5,
	FONT_EFFECT_LETTER = 6,
	FONT_EFFECT_SCROLL = 7,
	FONT_EFFECT_MOVE = 8,
	FONT_EFFECT_SCALE = 9,
	FONT_EFFECT_WIPE = 10,
	FONT_EFFECT_GLOW = 11,
	FONT_EFFECT_DROP = 12,
	FONT_EFFECT_STAY = 13,
	FONT_EFFECT_SHAKE = 14,
	FONT_EFFECT_TOGGLE = 15,
	FONT_EFFECT_REVERT = 16,
	FONT_EFFECT_SCROLL_REVERT = 17,
	FONT_EFFECT_CYCLE = 18,
	FONT_EFFECT_SWITCH = 19,
	FONT_EFFECT_STRETCH = 20
};

// EffectsInfo::Direction: FontDatabaseClass::Get_Direction 0x6C2460 (TOP / BOTTOM are UP / DOWN)  // NAME 2: the client's ini words
enum FontEffectDirection
{
	FONT_DIRECTION_NONE = 0,
	FONT_DIRECTION_UP = 1,
	FONT_DIRECTION_DOWN = 2,
	FONT_DIRECTION_LEFT = 3,
	FONT_DIRECTION_RIGHT = 4,
	FONT_DIRECTION_RANDOM = 5
};

// FontSys +0x254..+0x2B0. Change_Text (0x6CDBC0) and the constructor setup (0x6D5170)
// clear the same clocks, four timers and six effect states through a single base.
// This view is provisional until fontsys.h groups those fields.
struct UnknownFontSys254Struct	// NAME 1 neutral: the client's name for this part of FontSys is unknown
{
	int ChangeTimers[6];	// NAME 2 builder: FontSys's, +0x254
	int ShowDelay;		// NAME 2 builder: FontSys's, +0x26C
	int EffectTime;		// NAME 2 builder: FontSys's, +0x270
	int EffectClocks[16];	// NAME 2 builder: FontSys's, +0x274, then four timers at +0x2A4

	void Reset()	// NAME 2 builder: clears the clocks and effect state
	{
		ShowDelay = 0;
		EffectTime = 0;
		EffectClocks[0] = 0;
		EffectClocks[1] = 0;
		EffectClocks[2] = 0;
		EffectClocks[3] = 0;
		EffectClocks[4] = 0;
		EffectClocks[5] = 0;
		EffectClocks[6] = 0;
		EffectClocks[7] = 0;
		EffectClocks[8] = 0;
		EffectClocks[9] = 0;
		EffectClocks[10] = 0;
		EffectClocks[11] = 0;
		for (int k = 0; k < 4; k++) {	// NAME 2 builder [k]: timer index
			EffectClocks[12 + k] = 0;
		}
		ChangeTimers[0] = 0;
		ChangeTimers[1] = 0;
		ChangeTimers[2] = 0;
		ChangeTimers[3] = 0;
		ChangeTimers[4] = 0;
		ChangeTimers[5] = 0;
	}
};

// 0x6CA0C0 (one step of one effect) and 0x6D5B10 (the text rectangle in screen units) are FontSys
// members (fontmanager.h), as the client's __thiscall calls have them.

#endif
