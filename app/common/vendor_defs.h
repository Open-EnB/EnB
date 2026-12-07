// Earth & Beyond client (reconstruction): app\common\vendor_defs.h
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Common\vendor_defs.h (name assumed from vendor_defs.cpp;
**	no assert names it)
**
**	A vendor's and an ambient character's type and their text converters (the key/value pairs'
**	Type_Name / String_To_Value / Value_To_String, vendor_defs.cpp 0x84C270-0x84C42C; nothing in
**	the client calls them).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef VENDOR_DEFS_H  // NAME 2 d24 [vendor_defs.h]: header name assumed from the client's vendor_defs.cpp
#define VENDOR_DEFS_H

// The client's Type_Name 'VendorTypeEnum'; its names (0xBB10D8) are Weapon, System, Core, Consumable,
// Junk, Component, Resource, BlackMarket.
enum VendorTypeEnum	// NAME 5 string: the client's Type_Name
{
	VENDOR_TYPE_INVALID = -1,	// NAME 5 assert: 'r <= VENDOR_TYPE_INVALID'
	VENDOR_TYPE_WEAPON = 0,	// NAME 2 builder: 'Weapon' of 0xBB10D8
	VENDOR_TYPE_SYSTEM,	// NAME 2 builder: 'System' of 0xBB10D8
	VENDOR_TYPE_CORE,	// NAME 2 builder: 'Core' of 0xBB10D8
	VENDOR_TYPE_CONSUMABLE,	// NAME 2 builder: 'Consumable' of 0xBB10D8
	VENDOR_TYPE_JUNK,	// NAME 2 builder: 'Junk' of 0xBB10D8
	VENDOR_TYPE_COMPONENT,	// NAME 2 builder: 'Component' of 0xBB10D8
	VENDOR_TYPE_RESOURCE,	// NAME 2 builder: 'Resource' of 0xBB10D8
	VENDOR_TYPE_BLACK_MARKET,	// NAME 2 builder: 'BlackMarket' of 0xBB10D8
	VENDOR_TYPE_NUM	// NAME 5 assert: 'r >= VENDOR_TYPE_NUM'
};

// The client's Type_Name 'AmbientTypeEnum'; its names (0xBB10F8) are None, Npc, Vendor, Bartender.
enum AmbientTypeEnum	// NAME 5 string: the client's Type_Name
{
	AMBIENT_TYPE_INVALID = -1,	// NAME 5 assert: 'r <= AMBIENT_TYPE_INVALID'
	AMBIENT_TYPE_NONE = 0,	// NAME 2 builder: 'None' of 0xBB10F8
	AMBIENT_TYPE_NPC,	// NAME 2 builder: 'Npc' of 0xBB10F8
	AMBIENT_TYPE_VENDOR,	// NAME 2 builder: 'Vendor' of 0xBB10F8
	AMBIENT_TYPE_BARTENDER,	// NAME 2 builder: 'Bartender' of 0xBB10F8
	AMBIENT_TYPE_NUM	// NAME 5 assert: 'r >= AMBIENT_TYPE_NUM'
};

const char *Type_Name(VendorTypeEnum *);								// 0x84C270
bool String_To_Value(const char *text, VendorTypeEnum *value);		// 0x84C290
char *Value_To_String(char *buf, int size, VendorTypeEnum r);		// 0x84C2E0
const char *Type_Name(AmbientTypeEnum *);								// 0x84C360
bool String_To_Value(const char *text, AmbientTypeEnum *value);		// 0x84C380
char *Value_To_String(char *buf, int size, AmbientTypeEnum r);		// 0x84C3D0

#endif
