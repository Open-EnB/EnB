// Earth & Beyond client (reconstruction): app\common\starbase_defs.h
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Common\starbase_defs.h (name assumed from starbase_defs.cpp,
**	whose __FILE__ is 0xBB0E54; no assert names the header)
**
**	A starbase's rooms, facilities, room decorations and art styles (the client's Get_Type_Name strings
**	'StarbaseRoomEnum', 'StarbaseFacilityEnum', 'StarbaseRoomDecorationEnum', 'StarbaseArtEnum'), with
**	their names and text converters (starbase_defs.cpp, 0x84A640-0x84A9E2; none has a caller in the client).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef STARBASE_DEFS_H  // NAME 2 d24 [starbase_defs.h]: header name assumed from the client's starbase_defs.cpp
#define STARBASE_DEFS_H

// The bounds are the client's FAIL_IF texts ('r <= STARBASE_ROOM_INVALID', 'r >= STARBASE_ROOM_NUM' ...).
enum StarbaseRoomEnum	// NAME 5 string: the client's Type_Name
{
	STARBASE_ROOM_INVALID = -1,	// NAME 5 assert: the FAIL_IF's
	STARBASE_ROOM_HANGAR = 0,	// NAME 2 builder: 'Hangar' of 0xBB0C98
	STARBASE_ROOM_MAIN_HALL,	// NAME 2 builder: 'MainHall' of 0xBB0C98
	STARBASE_ROOM_BAZAAR,	// NAME 2 builder: 'Bazaar' of 0xBB0C98
	STARBASE_ROOM_NPC_LOUNGE,	// NAME 2 builder: 'NPCLounge' of 0xBB0C98
	STARBASE_ROOM_PLAYER_LOUNGE,	// NAME 2 builder: 'PlayerLounge' of 0xBB0C98
	STARBASE_ROOM_NUM	// NAME 5 assert: the FAIL_IF's
};
enum StarbaseFacilityEnum	// NAME 5 string: the client's Type_Name
{
	STARBASE_FACILITY_INVALID = -1,	// NAME 5 assert: the FAIL_IF's
	STARBASE_FACILITY_REFINERY = 0,	// NAME 2 builder: 'Refinery' of 0xBB0CAC
	STARBASE_FACILITY_ANALYZE,	// NAME 2 builder: 'Analyze' of 0xBB0CAC
	STARBASE_FACILITY_MANUFACTURING,	// NAME 2 builder: 'Manufacturing' of 0xBB0CAC
	STARBASE_FACILITY_NEWS,	// NAME 2 builder: 'News' of 0xBB0CAC
	STARBASE_FACILITY_WEB,	// NAME 2 builder: 'Web' of 0xBB0CAC
	STARBASE_FACILITY_TRAINING,	// NAME 2 builder: 'Training' of 0xBB0CAC
	STARBASE_FACILITY_CUSTOMIZE,	// NAME 2 builder: 'Customize' of 0xBB0CAC
	STARBASE_FACILITY_REPAIR,	// NAME 2 builder: 'Repair' of 0xBB0CAC
	STARBASE_FACILITY_BANK,	// NAME 2 builder: 'Bank' of 0xBB0CAC
	STARBASE_FACILITY_NUM = 10	// NAME 5 assert: the FAIL_IF's (10, one past the nine names)
};
enum StarbaseRoomDecorationEnum	// NAME 5 string: the client's Type_Name
{
	STARBASE_ROOM_DECORATION_INVALID = -1,	// NAME 5 assert: the FAIL_IF's
	STARBASE_ROOM_DECORATION_DIVIDERS = 0,	// NAME 2 builder: 'Dividers' of 0xBB0CD0
	STARBASE_ROOM_DECORATION_RAFTERS,	// NAME 2 builder: 'Rafters' of 0xBB0CD0
	STARBASE_ROOM_DECORATION_BAR,	// NAME 2 builder: 'Bar' of 0xBB0CD0
	STARBASE_ROOM_DECORATION_TABLES,	// NAME 2 builder: 'Tables' of 0xBB0CD0
	STARBASE_ROOM_DECORATION_MONITORS,	// NAME 2 builder: 'Monitors' of 0xBB0CD0
	STARBASE_ROOM_DECORATION_EYECANDY,	// NAME 2 builder: 'Eyecandy' of 0xBB0CD0
	STARBASE_ROOM_DECORATION_SMALL_ROOM,	// NAME 2 builder: 'SmallRoom' of 0xBB0CD0
	STARBASE_ROOM_DECORATION_ALT_ROOM,	// NAME 2 builder: 'AltRoom' of 0xBB0CD0
	STARBASE_ROOM_DECORATION_FOG,	// NAME 2 builder: 'Fog' of 0xBB0CD0
	STARBASE_ROOM_DECORATION_NUM	// NAME 5 assert: the FAIL_IF's
};
enum StarbaseArtEnum	// NAME 5 string: the client's Type_Name
{
	STARBASE_ART_INVALID = -1,	// NAME 5 assert: the FAIL_IF's
	STARBASE_ART_TERRAN = 0,	// NAME 2 builder: 'Terran' of 0xBB0CF4
	STARBASE_ART_JENQUAI,	// NAME 2 builder: 'Jenquai' of 0xBB0CF4
	STARBASE_ART_PROGEN,	// NAME 2 builder: 'Progen' of 0xBB0CF4
	STARBASE_ART_SOLSEC,	// NAME 2 builder: 'Solsec' of 0xBB0CF4
	STARBASE_ART_BLACK11,	// NAME 2 builder: 'Black11' of 0xBB0CF4
	STARBASE_ART_HIGHPORT,	// NAME 2 builder: 'Highport' of 0xBB0CF4
	STARBASE_ART_NET7,	// NAME 2 builder: 'Net7' of 0xBB0CF4
	STARBASE_ART_PLEASURE_PORT,	// NAME 2 builder: 'PleasurePort' of 0xBB0CF4
	STARBASE_ART_PIRATES,	// NAME 2 builder: 'Pirates' of 0xBB0CF4
	STARBASE_ART_THULE,	// NAME 2 builder: 'Thule' of 0xBB0CF4
	STARBASE_ART_NUM	// NAME 5 assert: the FAIL_IF's
};

const char *Type_Name(StarbaseRoomEnum value);										// 0x84A640
bool String_To_Value(const char *buf, StarbaseRoomEnum *r);							// 0x84A660
char *Value_To_String(char *buf, int size, StarbaseRoomEnum r);						// 0x84A6B0
const char *Type_Name(StarbaseFacilityEnum value);									// 0x84A730
bool String_To_Value(const char *buf, StarbaseFacilityEnum *r);						// 0x84A750
char *Value_To_String(char *buf, int size, StarbaseFacilityEnum r);					// 0x84A7A0
const char *Type_Name(StarbaseRoomDecorationEnum value);							// 0x84A820
bool String_To_Value(const char *buf, StarbaseRoomDecorationEnum *r);				// 0x84A840
char *Value_To_String(char *buf, int size, StarbaseRoomDecorationEnum r);			// 0x84A890
const char *Type_Name(StarbaseArtEnum value);										// 0x84A910
bool String_To_Value(const char *buf, StarbaseArtEnum *r);							// 0x84A930
char *Value_To_String(char *buf, int size, StarbaseArtEnum r);						// 0x84A980

#endif
