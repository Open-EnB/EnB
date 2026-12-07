// Earth & Beyond client (reconstruction): app\common\itemtype.h
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Common\itemtype.h (name assumed from itemtype.cpp, whose
**	__FILE__ is 0xBAEB90; no assert names the header)
**
**	An item's type ('System' .. 'Override'), its basic type ('Loot' .. 'Other') and the item lists' sort
**	orders ('no sort' .. 'value descending'), with their names and text converters (itemtype.cpp,
**	0x843110-0x8436BF), and the mount types' masks by name (ui_mount.cpp's Build 0x5C77A0 names a mount).
**	Only the mount type's name (Get_Mount_Type_Name) and the trade window's category names (Trade_Category_Names) have
**	callers in the client (the __ITEMTYPE_ALL guard around the rest went in run 2026-11-30).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef ITEMTYPE_H  // NAME 2 d24 [itemtype.h]: header name assumed from the client's itemtype.cpp
#define ITEMTYPE_H

const char *Get_Mount_Type_Name(int mount_type);	// 0x843440: a mount's type as text (the mask table's name; NULL when none)  // NAME 3 agree qwen+sonnet [mount_type 1 neutral]; was Unknown_843440: neutral (D10) / what it is given
extern const char *Trade_Category_Names[];		// 0xBAE854: the trade window's category names ('Devices', ...; ui_trade.cpp)  // NAME 3 agree qwen+sonnet; was Unknown_BAE854: neutral (D10)



// An item's type: the client's FAIL_IF texts 'item_type <= ITEMTYPE_NONE', 'item_type >= NUM_ITEMTYPE'.
enum ItemTypeEnum	// NAME 2: the client's 'UnknownItemType'
{
	ITEMTYPE_NONE = -1,	// NAME 5 assert: 'item_type <= ITEMTYPE_NONE'
	ITEMTYPE_SYSTEM = 0,	// NAME 2 builder: 'System' of 0xBAE800
	ITEMTYPE_WEAPON,	// NAME 2 builder: 'Weapon' of 0xBAE800
	ITEMTYPE_SHIELD,	// NAME 2 builder: 'Shield' of 0xBAE800
	ITEMTYPE_SENSOR,	// NAME 2 builder: 'Sensor' of 0xBAE800
	ITEMTYPE_EJECTION,	// NAME 2 builder: 'Ejection' of 0xBAE800
	ITEMTYPE_TURRET,	// NAME 2 builder: 'Turret' of 0xBAE800
	ITEMTYPE_ENGINE,	// NAME 2 builder: 'Engine' of 0xBAE800
	ITEMTYPE_POWER,	// NAME 2 builder: 'Power' of 0xBAE800
	ITEMTYPE_CONTROLLER,	// NAME 2 builder: 'Controller' of 0xBAE800
	ITEMTYPE_ROBOT,	// NAME 2 builder: 'Robot' of 0xBAE800
	ITEMTYPE_AMMO,	// NAME 2 builder: 'Ammo' of 0xBAE800
	ITEMTYPE_EQUIPABLE,	// NAME 2 builder: 'Equipable' of 0xBAE800
	ITEMTYPE_ACTIVATABLE,	// NAME 2 builder: 'Activatable' of 0xBAE800
	ITEMTYPE_BASE,	// NAME 2 builder: 'Base' of 0xBAE800
	ITEMTYPE_BEAM,	// NAME 2 builder: 'Beam' of 0xBAE800
	ITEMTYPE_MISSILE,	// NAME 2 builder: 'Missile' of 0xBAE800
	ITEMTYPE_PROJECTILE,	// NAME 2 builder: 'Projectile' of 0xBAE800
	ITEMTYPE_COUNTER,	// NAME 2 builder: 'Counter' of 0xBAE800
	ITEMTYPE_OVERRIDE,	// NAME 2 builder: 'Override' of 0xBAE800
	NUM_ITEMTYPE	// NAME 5 assert: 'item_type >= NUM_ITEMTYPE' (19: the table's twentieth name, 'All', is not below it)
};
// An item's basic type: 'a <= BASICITEMTYPE_NOT_BASIC', 'a >= NUM_BASICITEMTYPE'.
enum BasicItemTypeEnum	// NAME 2: the client's 'UnknownBasicItemType'
{
	BASICITEMTYPE_NOT_BASIC = -1,	// NAME 5 assert: 'a <= BASICITEMTYPE_NOT_BASIC'
	BASICITEMTYPE_LOOT = 0,	// NAME 2 builder: 'Loot' of 0xBAE8A8
	BASICITEMTYPE_QUEST_ITEM,	// NAME 2 builder: 'Quest Item' of 0xBAE8A8
	BASICITEMTYPE_DELIVERY_ITEM,	// NAME 2 builder: 'Delivery Item' of 0xBAE8A8
	BASICITEMTYPE_TRADE_GOOD,	// NAME 2 builder: 'Trade Good' of 0xBAE8A8
	BASICITEMTYPE_COMPONENT,	// NAME 2 builder: 'Component' of 0xBAE8A8
	BASICITEMTYPE_HARVESTABLE,	// NAME 2 builder: 'Harvestable' of 0xBAE8A8
	BASICITEMTYPE_RESOURCE,	// NAME 2 builder: 'Resource' of 0xBAE8A8
	BASICITEMTYPE_OTHER,	// NAME 2 builder: 'Other' of 0xBAE8A8
	NUM_BASICITEMTYPE	// NAME 5 assert: 'a >= NUM_BASICITEMTYPE'
};
// An item list's sort order: 'a <= ITEMSORT_NAME_ASC', 'a >= NUM_ITEMSORT' (0 is 'no sort').
enum ItemSortEnum	// NAME 3 agree qwen+sonnet
{
	ITEMSORT_NONE = 0,	// NAME 2 builder: 'no sort' of 0xBAE920
	ITEMSORT_NAME_ASC,	// NAME 5 assert: 'a <= ITEMSORT_NAME_ASC', 'name ascending' of 0xBAE920
	ITEMSORT_NAME_DESC,	// NAME 2 builder: 'name descending' of 0xBAE920
	ITEMSORT_TECH_ASC,	// NAME 2 builder: 'tech ascending' of 0xBAE920
	ITEMSORT_TECH_DESC,	// NAME 2 builder: 'tech descending' of 0xBAE920
	ITEMSORT_TYPE_ASC,	// NAME 2 builder: 'type ascending' of 0xBAE920
	ITEMSORT_TYPE_DESC,	// NAME 2 builder: 'type descending' of 0xBAE920
	ITEMSORT_QUALITY_ASC,	// NAME 2 builder: 'quality ascending' of 0xBAE920
	ITEMSORT_QUALITY_DESC,	// NAME 2 builder: 'quality descending' of 0xBAE920
	ITEMSORT_VALUE_ASC,	// NAME 2 builder: 'value ascending' of 0xBAE920
	ITEMSORT_VALUE_DESC,	// NAME 2 builder: 'value descending' of 0xBAE920
	NUM_ITEMSORT	// NAME 5 assert: 'a >= NUM_ITEMSORT'
};

bool String_To_Value(const char *buf, ItemTypeEnum *item_type);				// 0x843110
char *Value_To_String(char *buf, int size, ItemTypeEnum item_type);			// 0x8431B0
std::string Get_Item_Type_Display_Name(ItemTypeEnum item_type);							// 0x8431F0: the type's display name ('Beam Weapon' ...)  // NAME 3 agree qwen+sonnet; was Item_Type_Name: what it returns
int Unknown_8433C0(const char *buf);											// 0x8433C0: the mask of the first name buf starts with  // NAME 1: neutral (D10)
bool String_To_Value(const char *buf, BasicItemTypeEnum *a);					// 0x843480
char *Value_To_String(char *buf, int size, BasicItemTypeEnum a);				// 0x843500
bool String_To_Value(const char *buf, ItemSortEnum *a);						// 0x843590
char *Value_To_String(char *buf, int size, ItemSortEnum a);					// 0x843610 (copies the basic type's name: the client's)



#endif
