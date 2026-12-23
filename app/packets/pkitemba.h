// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\packets\pkitemba.h (the .cpp named by its FAIL_IF)
**
**	The packet class of client 0x895300-0x895BD0 (opcode 37, ITEM_BASE).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef PKITEMBA_H
#define PKITEMBA_H

#include "pk.h"
#include "refcount.h"
#include "ref_ptr.h"
#include <string>
#include "..\common\item_info.h"	// ItemInfoClass

// opcode 37 (0x0025, ITEM_BASE): vtable 0xB0AE94, constructor 0x8955C0, 0x6C bytes
class ItemBasePacketClass : public VirtualPacketClass  // NAME 3 agree qwen+sonnet: (2 net7) / the client's Print text 'Item_Base' and Net-7's ITEM_BASE
{
public:
	ItemBasePacketClass(int item_template_id, int category, int subcategory, int item_type, const RefCountPtr<ItemInfoClass> &info,
		short game_basset, short icon_base_asset, short tech_level, int cost, int max_stack, unsigned int effect_usage, int flags,
		const std::string &name, const std::string &description, const std::string &manufacturer, int channel);	// 0x895300	// NAME 3 agree qwen+sonnet [name 2, description 2, manufacturer 2, channel 2]
	ItemBasePacketClass(PacketClass *raw);	// 0x8955C0
	virtual ~ItemBasePacketClass();	// +0x00 0x895820 / 0x895590
	virtual PacketClass *Encode();	// +0x04 0x895960  // NAME 5 thunk confirmed
	virtual bool Process_Packet(void *client);	// +0x08 0x7371B0 (cpacket.cpp)
	virtual int Get_Data_Size();	// +0x0C 0x895AF0
	virtual int Get_Debug_String(char *buffer, int len);	// +0x10 0x895B40  // NAME 5 thunk confirmed [buffer 2, len 2]; was Print
	virtual int Get_Channel() { return(Channel); }	// +0x18 0x895570

	int Channel;	// +0x0C (the value constructor's last argument; not sent)  // NAME 3 agree qwen+sonnet: what Get_Channel returns
	int ItemTemplateID;	// +0x10 (network order)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'ItemTemplateID='
	int Category;	// +0x14  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Category='
	int Subcategory;	// +0x18  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Subcategory='
	int ItemType;	// +0x1C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'ItemType='
	std::string Name;	// +0x20  // NAME 2 gen: the client's Print text 'Name='
	std::string Description;	// +0x30  // NAME 2 builder: CItemTemplateClass's Description; was Unknown30
	std::string Manufacturer;	// +0x40  // NAME 2 builder: the maker the item's properties show ('This item was manufactured by a corporation.'); was Unknown40
	int Cost;	// +0x50 (network order)  // NAME 2 gen: the client's Print text 'Cost='
	int MaxStack;	// +0x54 (network order)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'MaxStack='
	short GameBasset;	// +0x58  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'GameBasset='
	short IconBaseAsset;	// +0x5A  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'IconBaseAsset='
	short TechLevel;	// +0x5C  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'TechLevel='
	unsigned int EffectUsage;	// +0x60 (sent as an int, network order)  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'EffectUsage='
	int Flags;	// +0x64  // NAME 3 agree qwen+sonnet: (2 gen) / the client's Print text 'Flags='
	RefCountPtr<ItemInfoClass> Info;	// +0x68  // NAME 5 assert: pkitemba.cpp l.42
};

#endif
