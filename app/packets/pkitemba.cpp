// Earth & Beyond client (reconstruction): app\packets\pkitemba.cpp. Notes at the end of the file.
#include "pkitemba.h"
#include "..\shared\g_assert.h"
#include <stdio.h>

ItemBasePacketClass::ItemBasePacketClass(int item_template_id, int category, int subcategory, int item_type, const RefCountPtr<ItemInfoClass> &info,
	short game_basset, short icon_base_asset, short tech_level, int cost, int max_stack, unsigned int effect_usage, int flags,
	const std::string &name, const std::string &description, const std::string &manufacturer, int channel) :  // NAME 2 builder [name 2, description 2, manufacturer 2, channel 2]
	Channel(channel),
	ItemTemplateID(item_template_id),
	Category(category),
	Subcategory(subcategory),
	ItemType(item_type),
	Name(name),
	Description(description),
	Manufacturer(manufacturer),
	Cost(cost),
	MaxStack(max_stack),
	GameBasset(game_basset),
	IconBaseAsset(icon_base_asset),
	TechLevel(tech_level),
	EffectUsage(effect_usage),
	Flags(flags),
	Info(info)
{
















	FAIL_IF(!Info) {
		Info = Create_NEW(new ItemInfoClass);
	}
}

ItemBasePacketClass::ItemBasePacketClass(PacketClass *raw)
{
	Info = Create_NEW(new ItemInfoClass);
	raw->Get_Data(&ItemTemplateID);
	raw->Get_Data(&Category, sizeof(Category));
	raw->Get_Data(&Subcategory, sizeof(Subcategory));
	raw->Get_Data(&ItemType, sizeof(ItemType));
	Info->Read(raw);
	raw->Get_Data(&GameBasset);
	raw->Get_Data(&IconBaseAsset);
	raw->Get_Data(&TechLevel);
	raw->Get_Data(&Cost);
	raw->Get_Data(&MaxStack);
	int effect_usage;
	raw->Get_Data(&effect_usage);
	EffectUsage = effect_usage;
	raw->Get_Data(&Flags, sizeof(Flags));
	raw->Get_Data(&Name);
	raw->Get_Data(&Description);
	raw->Get_Data(&Manufacturer);
}

ItemBasePacketClass::~ItemBasePacketClass()
{
	Info = 0;
}

PacketClass *ItemBasePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(37, Get_Data_Size());
	raw->Add_Data(ItemTemplateID);
	raw->Add_Data(&Category, sizeof(Category));
	raw->Add_Data(&Subcategory, sizeof(Subcategory));
	raw->Add_Data(&ItemType, sizeof(ItemType));
	Info->Write(raw);
	raw->Add_Data(GameBasset);
	raw->Add_Data(IconBaseAsset);
	raw->Add_Data(TechLevel);
	raw->Add_Data(Cost);
	raw->Add_Data(MaxStack);
	int effect_usage = EffectUsage;
	raw->Add_Data(effect_usage);
	raw->Add_Data(&Flags, sizeof(Flags));
	raw->Add_Data(Name);
	raw->Add_Data(Description);
	raw->Add_Data(Manufacturer);
	return(raw);
}

int ItemBasePacketClass::Get_Data_Size()
{
	return(PacketClass::Get_Size(Manufacturer) + PacketClass::Get_Size(Description) + PacketClass::Get_Size(Name)
		+ sizeof(ItemTemplateID) + sizeof(Category) + sizeof(Subcategory) + sizeof(ItemType) + sizeof(GameBasset) + sizeof(IconBaseAsset)
		+ sizeof(TechLevel) + sizeof(Cost) + sizeof(MaxStack) + sizeof(EffectUsage) + sizeof(Flags) + Info->Get_Size());
}

int ItemBasePacketClass::Get_Debug_String(char *buffer, int len)  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
{
	int n = _snprintf(buffer, len, "%s {ItemTemplateID=%d Category=%d Subcategory=%d ItemType=%d Name=%0.64s Cost=%d MaxStack=%d TechLevel=%d EffectUsage=%d  GameBasset=%d IconBaseAsset=%hd Flags=%x}",
		"Item_Base", ItemTemplateID, Category, Subcategory, ItemType, Name.c_str(), Cost, MaxStack, TechLevel, EffectUsage, GameBasset, IconBaseAsset, Flags);
	if (len > 0) {
		buffer[len - 1] = 0;
	}
	if (n <= 0) {
		n = len - 1;
	}
	return(n);
}


/*
**	Reconstruction notes (pkitemba.cpp)
**
**	* Client 0x895300-0x895BD0 (0x8952D0 is the previous object's guarded static, 0xC416FC; this one's is
**	  0x895BD0); its FAIL_IF '!Info' (line 42) names the file. Opcode 37 (ITEM_BASE), written by hand
**	  (builder P5, 2026-10-27): the value constructor first. Info, a RefCountPtr to the item's
**	  0x90-byte description (0x83F490, not rebuilt), reads, writes and sizes its own part of the
**	  message between ItemType and GameBasset; both constructors make one through Create_NEW
**	  (0x528EF0, the shared out-of-line copy) when there is none.
*/
