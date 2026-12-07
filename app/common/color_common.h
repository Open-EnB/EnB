// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\common\color_common.h (name assumed from color_common.cpp, whose __FILE__ is
**	0xBA93DC)
**
**	color_common.cpp's functions: the chat colours by type, the chat type by name (the 24 names of 0xBA928C) and the
**	decal index check against decal_textures.ini / decal_swatches.ini / secret_decal_textures.ini. None has a caller
**	in the retail client.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef COLOR_COMMON_H  // NAME 2 d24 [color_common.h]: header name assumed from the client's color_common.cpp
#define COLOR_COMMON_H

class Vector3;

enum ChatTypeEnum	// NAME 2 builder: the name table 0xBA928C (0x831C80 gives the value of a name); a chat line's type, 0x74D990's first argument
{
	CHAT_TYPE_CONTEXT = 0,	// NAME 2 builder: 'Context' of 0xBA928C
	CHAT_TYPE_OOC,	// NAME 2 builder: 'OOC' of 0xBA928C
	CHAT_TYPE_BROADCAST,	// NAME 2 builder: 'Broadcast' of 0xBA928C
	CHAT_TYPE_TELL,	// NAME 2 builder: 'Tell' of 0xBA928C
	CHAT_TYPE_GROUP,	// NAME 2 builder: 'Group' of 0xBA928C
	CHAT_TYPE_NPC,	// NAME 2 builder: 'NPC' of 0xBA928C
	CHAT_TYPE_TIP,	// NAME 2 builder: 'Tip' of 0xBA928C
	CHAT_TYPE_LOCAL,	// NAME 2 builder: 'Local' of 0xBA928C
	CHAT_TYPE_GUILD,	// NAME 2 builder: 'Guild' of 0xBA928C
	CHAT_TYPE_GENERAL_CHANNEL,	// NAME 2 builder: 'GeneralChannel' of 0xBA928C
	CHAT_TYPE_OOC_CHANNEL,	// NAME 2 builder: 'OOCChannel' of 0xBA928C
	CHAT_TYPE_NEWBIE_CHANNEL,	// NAME 2 builder: 'NewbieChannel' of 0xBA928C
	CHAT_TYPE_MARKET_CHANNEL,	// NAME 2 builder: 'MarketChannel' of 0xBA928C
	CHAT_TYPE_PRIVATE_CHANNEL,	// NAME 2 builder: 'PrivateChannel' of 0xBA928C
	CHAT_TYPE_RACE_CHANNEL,	// NAME 2 builder: 'RaceChannel' of 0xBA928C
	CHAT_TYPE_CLASS_CHANNEL,	// NAME 2 builder: 'ClassChannel' of 0xBA928C
	CHAT_TYPE_ECHO,	// NAME 2 builder: 'Echo' of 0xBA928C
	CHAT_TYPE_ERROR_CONTEXT,	// NAME 2 builder: 'ErrorContext' of 0xBA928C
	CHAT_TYPE_ERROR_OOC,	// NAME 2 builder: 'ErrorOOC' of 0xBA928C
	CHAT_TYPE_ERROR_SYSTEM,	// NAME 2 builder: 'ErrorSystem' of 0xBA928C
	CHAT_TYPE_COMBAT,	// NAME 2 builder: 'Combat' of 0xBA928C
	CHAT_TYPE_WARNING,	// NAME 2 builder: 'Warning' of 0xBA928C
	CHAT_TYPE_ATTENTION,	// NAME 2 builder: 'Attention' of 0xBA928C
	CHAT_TYPE_DEBUG	// NAME 2 builder: 'Debug' of 0xBA928C
};

void Get_Chat_Color(int type, Vector3 &color);		// 0x831A70: the colour of a chat type (0..15; G_ASSERT 'false' l.47, white)  // NAME 3 agree qwen+sonnet [type 1 neutral, color 1 neutral]; was Unknown_831A70: neutral (D10)
bool Unknown_831C80(const char *name, int &type);	// 0x831C80: the chat type of a name (0xBA928C, stricmp; G_ASSERT '0' l.92)  // NAME 1 [name, type]: neutral (D10)
int Validate_Decal_Index(int index, bool special);		// 0x831CF0: the decal index, or 0x7FFFFFF when no ini has it  // NAME 3 agree qwen+sonnet [index 1 neutral, special 1 neutral]; was Unknown_831CF0: neutral (D10): special also allows the swatches (< 0) and the secret textures (1000..)

#endif
