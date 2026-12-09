// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Interim placement (D137): the fonts in use, the string templates and the ini colours / effects (ColorInfoStruct, EffectInfoStruct), out of fontdatabase.h: the client's fonttexture, unknown_51c800 and unknown_6ca0c0 objects have no
**	<string> initialiser, so the header they took FontSys and its structs from reaches neither <string> nor hash_map.h.
*/
#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __FONTSTRING_H	// NAME 1 [fontstring.h]: neutral, what it declares (D10)
#define __FONTSTRING_H

#include "..\..\wwlib\wwstring.h"
#include "font32bit.h"	// Font32Class (FontStruct's font)

struct FontStruct  // NAME 2: one of the fonts in use (0xC bytes)
{
	FontStruct() { font32Ptr = NULL; Name = ""; Scale = 1.0f; }			// 0x6BE7C0 (destructor 0x6BEB60)

	RefCountPtr<Font32Bit> font32Ptr;														// +0x00, the client's name (its assert)
	StringClass Name;														// +0x04  // NAME 2: what Find_Font compares
	float Scale;															// +0x08  // NAME 3 agree qwen+sonnet: Scale%d is copied in
};

struct FontSoundStruct  // NAME 2 [FontSoundStruct]: a string template's sound: the ini keys Sound*ID / Sound*Vol / Sound*Dur
{
	StringClass ID;														// +0x00  // NAME 2: the ini key
	float Vol;															// +0x04  // NAME 2: the ini key
	float Dur;															// +0x08  // NAME 2: the ini key
	void Reset() { ID = ""; Vol = 1.0f; Dur = -1.0f; }		// inlined in StringInfo::Reset 0x6BE0E0  // NAME 2: what it does
};

class StringInfo  // NAME 5 thunk confirmed: a class, not a struct (stl30k), binary.md 5.11
{
public:
	StringInfo();													// 0x6BDA40
	StringInfo(const char *string_id, const char *text);				// 0x6BDD30
	// operator=: the implicit one, inlined in 0x6D0A70 and 0x6D47C0 (a loop per array member, the points and
	// scalars copied, the sounds' 0x6D0F70 called); written out, it loses 0x6D0A70



















	void Init();														// 0x6BE0E0: the defaults  // NAME 5 thunk probable; was Reset

	StringClass StringID;													// +0x00, StringID (the table's key)  // NAME 2: the ini key
	StringClass Unknown04;												// +0x04  // NAME 1 [Unknown04]: neutral (D10)
	StringClass Text;														// +0x08: the String%d lines joined by spaces  // NAME 2: what it holds
	StringClass RenderObj;													// +0x0C, RenderObj  // NAME 2: the ini key
	StringClass Attach;													// +0x10, Attach  // NAME 2: the ini key
	int BlendType[2];														// +0x14, BlendType / AltBlendType  // NAME 3 agree qwen+sonnet: the ini keys
	StringClass FontType[2];												// +0x1C, FontType / AltFontType  // NAME 3 agree qwen+sonnet: the ini keys
	StringClass Color[2];													// +0x24, Color / AltColor  // NAME 3 agree qwen+sonnet: the ini keys
	int Justify[2];															// +0x2C, Justify (two directions)  // NAME 2: the ini key
	TPoint2D<float> Offset;														// +0x34, Offset  // NAME 3 agree qwen+sonnet: the ini key
	TPoint2D<float> Target;														// +0x3C, Target  // NAME 3 agree qwen+sonnet: the ini key
	TPoint2D<float> BoxOffset;													// +0x44, BoxOffset  // NAME 2: the ini key
	float Width;															// +0x4C, Width  // NAME 3 agree qwen+sonnet: the ini key
	float Wait;															// +0x50, Wait  // NAME 2: the ini key
	float TimeSpacing;														// +0x54, TimeSpacing  // NAME 2: the ini key
	float TriggerTime;														// +0x58, TriggerTime  // NAME 2: the ini key
	float Spacing;															// +0x5C, Spacing  // NAME 2: the ini key
	float WrapWidth;														// +0x60, WrapWidth  // NAME 2: the ini key
	bool Rotate90;															// +0x64, Rotate90  // NAME 2: the ini key
	bool Underline;															// +0x65, Underline  // NAME 2: the ini key
	FontSoundStruct SoundOn;													// +0x68, SoundOnID / SoundOnVol / SoundOnDur  // NAME 3 agree qwen+sonnet: the ini keys
	FontSoundStruct SoundOver;												// +0x74, SoundOverID / SoundOverVol / SoundOverDur  // NAME 3 agree qwen+sonnet: the ini keys
	FontSoundStruct SoundClick;												// +0x80, SoundClickID / SoundClickVol / SoundClickDur  // NAME 3 agree qwen+sonnet: the ini keys
	StringClass EffectOn[4];												// +0x8C, EffectOn  // NAME 2: the ini key
	StringClass EffectConst[4];												// +0x9C, EffectConst  // NAME 2: the ini key
	StringClass EffectOff[4];												// +0xAC, EffectOff  // NAME 2: the ini key
	StringClass MouseOver[4];												// +0xBC, MouseOver  // NAME 2: the ini key
	StringClass MouseClick[4];												// +0xCC, MouseClick  // NAME 2: the ini key
	StringClass EffectTriggered[4];											// +0xDC, EffectTriggered  // NAME 2: the ini key
};

// One COLOR-n / EFFECT-n section of the font ini files (FontDatabaseClass::Colors / Effects; FontSys's effects
// read them, unknown_6ca0c0.cpp, unknown_6cce60.cpp). Defined once (audit 2026-11-29, item #2), here and not in fontdatabase.h:
// retail's unknown_6ca0c0 object, which reads both, has no <string> initialiser (IMD2, 2026-12-09).
struct ColorInfoStruct  // NAME 3 agree qwen+sonnet; was FontColorStruct: one COLOR-n section of fontcode.ini / fontart.ini (0x10 bytes)
{
	ColorInfoStruct() { Name = ""; RGB.X = RGB.Y = RGB.Z = 0; }	// NAME 2 builder: the struct's constructor (inline in fontdatabase.cpp's loaders)

	StringClass Name;														// +0x00, ColorID (the table's key; the destructor 0x6BF1B0 is its)  // NAME 2: the ini key
	TPoint3D<int> RGB;														// +0x04, RGB  // NAME 2: the ini key
};

struct EffectInfoStruct  // NAME 3 agree qwen+sonnet; was FontEffectStruct: one EFFECT-n section of fontcode.ini / fontart.ini (0x24 bytes)
{
	EffectInfoStruct()	// NAME 2 builder: the struct's constructor (inline in fontdatabase.cpp's loaders)
	{
		Name = "";
		EffectType = 0;
		Initial = 0;
		Intensity = 1.0f;
		Speed = 1.0f;
		Time = 0;
		Direction = 0;
		Offset.X = 0;
		Offset.Y = 0;
	}

	StringClass Name;														// +0x00, EffectID (the table's key; the destructor 0x6BF1D0 is its)  // NAME 2: the ini key
	int EffectType;														// +0x04, EffectType through 0x6C25A0  // NAME 2: the ini key
	float Initial;															// +0x08, Initial  // NAME 2: the ini key
	float Intensity;														// +0x0C, Intensity  // NAME 3 agree qwen+sonnet: the ini key
	float Speed;															// +0x10, Speed  // NAME 2: the ini key
	float Time;															// +0x14, Time  // NAME 2: the ini key
	int Direction;															// +0x18, Direction through 0x6C2460  // NAME 3 agree qwen+sonnet: the ini key
	TPoint2D<float> Offset;													// +0x1C, Offset  // NAME 3 agree qwen+sonnet: the ini key
};

#endif
