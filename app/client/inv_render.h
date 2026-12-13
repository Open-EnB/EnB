// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\inv_render.h (name assumed from inv_render.cpp, whose __FILE__ is
**	'e:\build\beta\G\app\Client\inv_render.cpp' at 0xB90220; the client holds no string of this header)
**
**	What draws an inventory item's slot: table 0xAFCBD8, constructor 0x68BF10, destructor 0x68C190, 0x58 bytes, and its
**	derived classes (tables 0xAFCCA0, 0xAFCD04; 0xAFCDF0 is inv_trade_render.h's), which 0x6A90A0 makes. Rebuilt as far as the listed addresses.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef INV_RENDER_H
#define INV_RENDER_H

#include <string>
#include "slot_data_render.h"
#include "shared/duration.h"

class FontSys;
class InvDataClass;
class ShortcutRangeGauge;	// shortcut_range_gauge.h
class ItemTemplateClass;	// client.h's item template
class SlotDataInterface;

class InventoryRenderClass : public SlotDataRenderClass  // NAME 5 thunk confirmed
{
public:
	protected: InventoryRenderClass(bool arg); friend SlotDataRenderClass *Unknown_6A90A0(int kind, SlotDataInterface *iface, RenderObjClass *robj); friend void Unknown_Refresh(InventoryRenderClass *render, int level, int count, bool usable, ItemTemplateClass *item); public:	// 0x68BF10  // NAME 5 thunk confirmed [arg 1 neutral]: protected constructor (IAE), the factory 0x6A90A0 a friend; Unknown_Refresh (Update_Render's helper, marked in inv_render.cpp) a friend for the protected Set_Count
	virtual ~InventoryRenderClass();												// +0x04 0x68C190 (deleting 0x68C160)
	protected: virtual bool Init(SlotDataClass *sd, RenderObjClass *robj);		// +0x08 0x68C2D0  // NAME 5 thunk confirmed [sd 1, robj 2]
	public: virtual void *Unknown_18() { return(this); }							// +0x18 0x68C110
	virtual const char *Unknown_28(std::string *string);					// +0x28 0x68CCC0
	virtual void Update_Render(bool force);									// +0x2C 0x68C6B0  // NAME 5 thunk confirmed [force 2]
	virtual int Set_Sort_Level(int level);										// +0x30 0x68D690	// NAME 5 thunk confirmed; was Unknown_30
	virtual TextureClass *Unknown_34();										// +0x34 0x68CBA0
	protected: virtual void Set_Count(int count); public:						// +0x50 0x68D790 (the count's text)	// NAME 5 thunk confirmed [count 1]; was Unknown_50: protected (MAE)

	const std::string &Get_Filter() { return(Unknown44); }					// NAME 3 agree qwen+sonnet: what 0x68EB10 compares it with
	InvDataClass *Peek_Inv_Data();											// 0x68D620  // NAME 2 builder: the assert '!Peek_Inv_Data()->Get_Client()'
	protected: void Set_Level(int value); public:											// 0x68D700 (the level's text)	// NAME 5 thunk probable [value 1]; was Unknown_68D700
	int Unknown_68D7E0(int slot);											// 0x68D7E0  // NAME 1 [slot]: neutral
	protected: void Set_Indicator(bool on, const RefCountPtr<RenderObjClass> &robj); friend void Set_Cannot_Use_Indicator(InventoryRenderClass *render, bool usable); public:	// 0x68EAE0 (onto or off the container; protected, with Set_Cannot_Use_Indicator a friend)  // NAME 5 thunk probable [on 1, robj 1]; was Unknown_68EAE0
	void Unknown_68EB10(ItemTemplateClass *item);							// 0x68EB10  // NAME 1 neutral [item 3 agree]: neutral (D10)

	FontSys *LevelFont;														// +0x2C ('INVENTORY_LEVEL')  // NAME 3 agree qwen+sonnet; was LevelText: its string template
	FontSys *CountFont;														// +0x30 ('INVENTORY_COUNT')  // NAME 3 agree qwen+sonnet; was CountText: its string template
	char Unknown34[4];														// +0x34
	DurationClass NextRefreshTime;												// +0x38 (the next time 0x68C6B0 looks)	// NAME 3 agree qwen+sonnet; was Unknown38
	RefCountPtr<RenderObjClass> CannotUseIndicator;							// +0x40  // NAME 2 builder: 0x68C2D0's assert
	std::string Unknown44;													// +0x44 ('All')
	char Unknown54[4];														// +0x54
};

class InvItemRenderClass : public InventoryRenderClass  // NAME 5 thunk confirmed
{
public:
	protected: InvItemRenderClass(); friend SlotDataRenderClass *Unknown_6A90A0(int kind, SlotDataInterface *iface, RenderObjClass *robj); public:	// 0x68D870  // NAME 5 thunk confirmed: protected constructor (IAE), the factory 0x6A90A0 a friend
	virtual ~InvItemRenderClass();											// +0x04 0x68D8E0 (deleting 0x68D8B0)
	virtual void Update_Render(bool force);									// +0x2C 0x68D9E0  // NAME 5 thunk confirmed [force 2]
	virtual void Set_Slot(int slot);										// +0x40 0x68D950  // NAME 5 thunk confirmed [slot 2]
	protected: virtual void Set_Count(int count); public:										// +0x50 0x68D900 (Unknown58's text)	// NAME 5 thunk confirmed [count 1]; was Unknown_50

	bool Unknown_68DA20(bool force);										// 0x68DA20

	int Unknown58;															// +0x58
	int TemplateID;															// +0x5C (-1)	// NAME 3 agree qwen+sonnet; was Unknown5C
};

class InvEquipRenderClass : public InventoryRenderClass  // NAME 5 thunk confirmed; was Unknown68DC20Class
{
public:
	protected: InvEquipRenderClass(); friend SlotDataRenderClass *Unknown_6A90A0(int kind, SlotDataInterface *iface, RenderObjClass *robj); public:  // NAME 5 thunk confirmed: 0x68DC20, protected constructor with factory 0x6A90A0 a friend
	virtual ~InvEquipRenderClass();  // NAME 2 builder: +0x04 0x68E120 (deleting 0x68DC90)
	protected: virtual bool Init(SlotDataClass *sd, RenderObjClass *robj); public:		// +0x08 0x68DCC0  // NAME 5 thunk probable; was Unknown_08
	virtual const char *Unknown_28(std::string *string);					// +0x28 0x68F510
	virtual void Update_Render(bool force);									// +0x2C 0x68E360  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Unknown_3C();												// +0x3C 0x68E340  // NAME 1 neutral: sets FirstUpdate

	RefCountPtr<RenderObjClass> OnIndicator;	// +0x58  // NAME 5 assert: inv_render.cpp l.533
	RefCountPtr<RenderObjClass> OutOfAmmoIndicator;	// +0x5C  // NAME 5 assert: inv_render.cpp l.536
	RefCountPtr<RenderObjClass> ValidityIndicator;	// +0x60  // NAME 5 assert: inv_render.cpp l.539
	RefCountPtr<RenderObjClass> WrongTargetTypeIndicator;	// +0x64 ('item_noskill')  // NAME 2: skill_render.cpp's, same model
	RefCountPtr<RenderObjClass> RechargeIndicator;	// +0x68  // NAME 5 assert: inv_render.cpp l.545
	ShortcutRangeGauge *RangeGauge;											// +0x6C (destructor 0x6A3F10)	// NAME 3 agree qwen+sonnet; was Unknown6C
	float Unknown70;														// +0x70 (the range)
	float Distance;														// +0x74 (-1)	// NAME 3 agree qwen+sonnet; was Unknown74
	DurationClass ReadyTime;												// +0x78	// NAME 3 agree qwen+sonnet; was Unknown78
	unsigned Unknown80;														// +0x80
	unsigned Unknown84;														// +0x84 (0x100)
	bool FirstUpdate;															// +0x88	// NAME 3 agree qwen+sonnet; was Unknown88
};

const char *Get_Roman_Numeral(int value);	// 0x68FA30 (inv_render.cpp)  // NAME 2 builder [value 2 builder]: what it does

#endif
