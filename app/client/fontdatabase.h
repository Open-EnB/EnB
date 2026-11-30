// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\fontdatabase.h (name assumed from
**	fontdatabase.cpp, whose __FILE__ is 'e:\build\beta\G\app\Client\fontdatabase.cpp')
**
**	The font database: fontsys.ini's INIT-n sections (one per screen resolution, with the chat fonts'
**	ids, font files, scales and spacings), the font files the client knows (AllFonts) and the eight
**	fonts in use (Font[MAXFONTS]). The client's asserts name AllFonts, Font, font32Ptr, MAXFONTS,
**	Find_Font_File_Index and the locals info, chat_index, idx, fdb; the rest are D10 / D24 names.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __FONTDATABASE_H  // NAME 2 d24 [fontdatabase.h]: header name assumed from the client's fontdatabase.cpp
#define __FONTDATABASE_H

#include <string>
#include <vector>
#include <hash_map.h>
#include "..\..\wwlib\wwstring.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\refcount.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\wwlib\point.h"

#define MAXFONTS 8

class FontDatabaseClass;
class INIClass;

struct FontInitStruct  // NAME 2: one INIT-n section of fontsys.ini (a screen resolution's fonts)
{
	FontInitStruct()
	{
		ResWidth = 0;
		ResHeight = 0;
		for (int i = 0; i < MAXFONTS; i++) {
			FontID[i] = "";
			Font[i] = "";
			Scale[i] = 1.0f;
			Spacing[i] = 0;
			Unknown98[i] = 0;
			DefaultFont[i] = "";
			DefaultScale[i] = 1.0f;
			DefaultSpacing[i] = 0;
			DefaultYSpacing[i] = 0;
		}
	}

	bool Load_Saved_Font(unsigned int idx, FontDatabaseClass *fdb);				// 0x6C5C60: the chat font's saved font file, scale, spacing  // NAME 3 agree qwen+sonnet; was Load_Font: what it does
	bool Save_Fonts(FontDatabaseClass *fdb);								// 0x6C57B0: the chat fonts into their options' text  // NAME 2: what it does
	int Find_Chat_Index(const char *chat_name);								// 0x6C5730  // NAME 3 agree qwen+sonnet: the chat_index of the asserts

	int ResWidth;															// +0x00, ResWidth  // NAME 2: the ini key
	int ResHeight;															// +0x04, ResHeight  // NAME 2: the ini key
	std::string Name;														// +0x08, "WxH:"  // NAME 2: what it holds
	StringClass FontID[MAXFONTS];											// +0x18, FontID%d  // NAME 2: the ini key
	StringClass Font[MAXFONTS];												// +0x38, Font%d  // NAME 2: the ini key
	float Scale[MAXFONTS];													// +0x58, Scale%d  // NAME 3 agree qwen+sonnet: the ini key
	int Spacing[MAXFONTS];													// +0x78, Spacing%d  // NAME 3 agree qwen+sonnet: the ini key
	int Unknown98[MAXFONTS];												// +0x98  // NAME 1 [Unknown98]: neutral (D10)
	StringClass DefaultFont[MAXFONTS];										// +0xB8  // NAME 3 agree qwen+sonnet: what 0x6C3D40 restores Font from
	float DefaultScale[MAXFONTS];											// +0xD8  // NAME 3 agree qwen+sonnet: what 0x6C3D40 restores Scale from
	int DefaultSpacing[MAXFONTS];											// +0xF8  // NAME 3 agree qwen+sonnet: what 0x6C3D40 restores Spacing from
	int DefaultYSpacing[MAXFONTS];											// +0x118  // NAME 3 agree qwen+sonnet; was DefaultUnknown98: neutral (D10)
};

#include "font32bit.h"												// Font32Class (font32bit.cpp, FNT1): what font32Ptr points at

























#include "fontstring.h"	// FontStruct, FontSoundStruct, FontStringStruct

class FontDatabaseClass  // NAME 2 d24: by convention (D24) from the client's fontdatabase.cpp
{
public:
	FontDatabaseClass();													// 0x6BE5C0
	~FontDatabaseClass();													// 0x6BEBF0
	void Reload();														// 0x6C1EC0: the ini files again (the constructor inlines it)  // NAME 3 agree qwen+sonnet: what it does
	void Load();														// inline: what the constructor does  // NAME 2: what it does
	void Load_Init(INIClass &ini, char *section, FontInitStruct *info);	// 0x6BF330: one INIT section and its templates  // NAME 2: what it does
	void Unknown_6BE520();												// 0x6BE520: walks Strings, the body compiled out  // NAME 1 [Unknown_6BE520]: neutral (D10)
	void Load_String_Template(INIClass &ini, char *section, StringInfo *str);	// 0x6C0430: one string template and its Template%d templates  // NAME 3 agree qwen+sonnet; was Load_String: what it does
	void Unknown_6BF910();												// 0x6BF910: loads fontsys.ini's INIT sections  // NAME 1 [Unknown_6BF910]: neutral (D10)
	void Unknown_6BFD00(const char *ini_name);								// 0x6BFD00: COLOR-n and EFFECT-n sections  // NAME 1 [Unknown_6BFD00]: neutral (D10)
	void Unknown_6C2080();
	int Get_Blend_Type(StringClass &name);									// 0x6C2340: BlendType's text to its value  // NAME 2: what it does
	int Get_Direction(StringClass &name);								// 0x6C2460: Direction's text to its value  // NAME 2: what it does
	int Get_Effect_Type(StringClass &name);							// 0x6C25A0: EffectType's text to its value  // NAME 2: what it does												// 0x6C2080  // NAME 1 [Unknown_6C2080]: neutral (D10)
	void Parse_Justify(const char *text, int *values);					// 0x6C2890: two comma-separated directions  // NAME 3 agree qwen+sonnet; was Parse_Directions: what it does
	void Split_Four(const char *text, StringClass *values);				// 0x6C2A10: four comma-separated fields  // NAME 2: what it does
	FontStruct *Find_Font(const StringClass &name, float &scale);			// 0x6C2BF0  // NAME 3 agree qwen+sonnet: what it does
	FontInitStruct *Get_Current_Info(int width, int height);						// 0x6C2CB0  // NAME 3 agree qwen+sonnet; was Get_Info: as Get_Info, for a given resolution
	ColorInfoStruct *Find_Color(const char *name);							// 0x6C2D00  // NAME 3 agree qwen+sonnet: what it does
	EffectInfoStruct *Find_Effect(const char *name);						// 0x6C2E10  // NAME 3 agree qwen+sonnet: what it does
	StringInfo *Find_String(const char *name);						// 0x6C2F20  // NAME 3 agree qwen+sonnet: what it does
	void Remove_String(const char *name);									// 0x6C3030  // NAME 3 agree qwen+sonnet: what it does
	void Add_String(StringInfo *str);									// 0x6C3380  // NAME 3 agree qwen+sonnet: what it does
	void Add_Effect(EffectInfoStruct *effect);								// 0x6C3550  // NAME 3 agree qwen+sonnet: what it does
	void Add_Color(ColorInfoStruct *color);									// 0x6C3720  // NAME 3 agree qwen+sonnet: what it does
	void Clear_Infos();													// 0x6BEE60  // NAME 2: what it does
	void Clear_Tables();													// 0x6BEFD0: Colors and Effects  // NAME 2: what it does
	void Clear_Strings();												// 0x6BF1F0  // NAME 3 agree qwen+sonnet: what it does
	void Set_Font(const char *chat_name, unsigned int font_index, float scale, int spacing, int value98, bool force);	// 0x6C38F0: 0xFFFFFF (16777215.0f) keeps a value  // NAME 2: what it does
	void Restore_Font(const char *chat_name);								// 0x6C3D40: the INIT section's defaults  // NAME 2: what it does
	int Find_Font_File_Index(const char *name);							// 0x6C3FB0, the client's name (its assert)
	int Get_Font_File_Index(const char *chat_name);							// 0x6C4070  // NAME 3 agree qwen+sonnet: what it does
	const char *Get_Font_File_Name(unsigned int index);						// 0x6C4270  // NAME 3 agree qwen+sonnet: what it does
	float Get_Scale(const char *chat_name);									// 0x6C42E0  // NAME 3 agree qwen+sonnet: what it returns
	int Get_Spacing(const char *chat_name);									// 0x6C4450  // NAME 3 agree qwen+sonnet: what it returns
	int Get_Unknown98(const char *chat_name);								// 0x6C45B0  // NAME 1 [Get_Unknown98]: neutral (D10)
	FontInitStruct *Get_Current_Info();												// 0x6C4720  // NAME 3 agree qwen+sonnet; was Get_Info: the INIT section for the resolution
	void Load_String_File(const char *file_name);								// 0x6C1500: a string file's templates into Strings (FontStringFilesClass::Load)  // NAME 3 agree qwen+sonnet; was Unknown_6C1500: neutral (D10)
	void Unload_String_File(const char *file_name);								// 0x6C1AA0: their removal (FontStringFilesClass::Unload)  // NAME 3 agree qwen+sonnet; was Unknown_6C1AA0: neutral (D10)
	void Load_Saved_Fonts();												// 0x6C47B0: the fonts whose INIT entry 0x6C5C60 changes, set again  // NAME 3 agree qwen+sonnet; was Unknown_6C47B0: neutral (D10)
	void Unknown_6C49C0();													// 0x6C49C0  // NAME 1 [Unknown_6C49C0]: neutral (D10)

	std::vector<FontInitStruct *> Infos;									// +0x00  // NAME 3 agree qwen+sonnet: the INIT sections, by resolution
	std::hash_map<std::string, ColorInfoStruct *> Colors;					// +0x10  // NAME 3 agree qwen+sonnet: what it holds
	std::hash_map<std::string, EffectInfoStruct *> Effects;					// +0x28  // NAME 3 agree qwen+sonnet: what it holds
	std::hash_map<std::string, StringInfo *> Strings;					// +0x40  // NAME 3 agree qwen+sonnet: what it holds
	std::vector<std::string> AllFonts;										// +0x58, the client's name (its assert)
	FontStruct Font[MAXFONTS];												// +0x68, the client's name (its assert)
};

extern FontDatabaseClass *fontDatabase;									// 0xBE67B8, created by 0x526DE0  // NAME 5: the client's FAIL_IF '!::fontDatabase' (ui_option_font.cpp 0x5CD780; P-CP2-1)

struct StringFileEntryStruct  // NAME 3 agree qwen+sonnet; was FontStringFileStruct: one loaded string file (0x14 bytes)
{
	StringFileEntryStruct() : Name(""), Count(0) {}

	std::string Name;														// +0x00: the file name in lower case  // NAME 2: what it holds
	int Count;															// +0x10: Load / Unload references  // NAME 2: what it counts
};

class FontStringFilesClass  // NAME 2: the string files in use, counted (0x18 bytes, 0xBE67BC; fc_default.ini always)
{
public:
	FontStringFilesClass();												// 0x6C4C80
	~FontStringFilesClass();											// 0x6C4F50

	static std::string Lower(const char *name);							// 0x6C4A80  // NAME 2: what it does
	StringFileEntryStruct *Find(const char *name);							// 0x6C51A0  // NAME 2: what it does
	void Load(const char *name);											// 0x6C52B0  // NAME 2: what it does
	void Unload(const char *name);											// 0x6C55B0  // NAME 2: what it does

	std::hash_map<std::string, StringFileEntryStruct *> Files;				// +0x00  // NAME 2: what it holds
};
extern FontStringFilesClass *Unknown_BE67BC;							// 0xBE67BC (fontdatabase.cpp's; main_client.cpp creates it)  // NAME 1: neutral (D10)
// One COLOR-n / EFFECT-n section of the font ini files (FontDatabaseClass::Colors / Effects; FontSys's effects
// read them, unknown_6ca0c0.cpp, unknown_6cce60.cpp). Defined once here (audit 2026-11-29, item #2).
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

#endif //__FONTDATABASE_H
