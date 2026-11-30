// Earth & Beyond client (reconstruction): app\client\item\client_item_property_builder.h, the declarations of the
// client's client_item_property_builder.cpp (its FAIL_IFs' __FILE__ 'e:\build\beta\G\app\Client\item\client_item_property_builder.cpp';
// this header's name is assumed from it, NAME 1).
#ifndef CLIENT_ITEM_PROPERTY_BUILDER_H  // NAME 1 [client_item_property_builder.h]: header name assumed from the client's client_item_property_builder.cpp
#define CLIENT_ITEM_PROPERTY_BUILDER_H

#include "..\..\wwlib\refcount.h"
#include "..\..\wwlib\ref_ptr.h"
#include "client_item_property_special.h"
#include "client_item_property_special_effect.h"
#include "client_item_property_special_maker.h"
#include "client_item_property_special_profession_requirement.h"
#include "client_item_property_special_race_requirement.h"
#include "client_item_property_special_skill_requirement.h"
#include "client_item_property_special_flag.h"
#include "client_item_property_special_level_requirement.h"
#include "client_item_property_type.h"
#include "client_item_property_attribute.h"
#include "client_item_property_attribute_distance.h"
#include "client_item_property_attribute_string.h"
#include "client_item_property_attribute_seconds.h"
#include "client_item_property_attribute_percent.h"
#include "client_item_property_attribute_integer.h"
#include "client_item_property_attribute_float.h"
#include "client_item_property_option.h"
#include "client_item_property_icon.h"
#include "client_item_property_name.h"
#include "client_item_property_description.h"
#include "client_item_property_unknown_529810.h"
#include "client_item_property_option_auto_fire.h"
#include "..\..\ww3d2\texture.h"
#include <string>
#include <vector>
#include "..\..\common\item_info.h"	// ItemInfoClass, ItemEffectDescriptionClass, ItemEffectClass
#include "..\inv_data_peek.h"	// InvDataPeekClass (InvDataClass::Unknown_688830)

class SpaceClientClass;
class UIItemExaminationPropertyRouterBaseClass;

// The callees in files the tree does not have yet (interim here, D137)

// An item's flags (the item's +0x58; the labels and tooltips 0x5285A0 gives them)
struct ItemFlagsStruct  // NAME 1: neutral (D10)
{
	bool Is_NotTradable() const { return(NotTradable); }	// NAME 3 agree qwen+sonnet: neutral (D10); an inline layer the client spends budget on
	bool Is_Temporary() const { return(Temporary); }	// NAME 3 agree qwen+sonnet: neutral (D10); an inline layer the client spends budget on
	bool Is_Unique() const { return(Unique); }	// NAME 3 agree qwen+sonnet: neutral (D10); an inline layer the client spends budget on
	bool Is_NotStorable() const { return(NotStorable); }	// NAME 3 agree qwen+sonnet: neutral (D10); an inline layer the client spends budget on
	bool Is_NotDestroyable() const { return(NotDestroyable); }	// NAME 3 agree qwen+sonnet: neutral (D10); an inline layer the client spends budget on
	bool Is_NotManufacturable() const { return(NotManufacturable); }	// NAME 3 agree qwen+sonnet: neutral (D10); an inline layer the client spends budget on
	unsigned int NotTradable : 1;																		// bit 0 'Not Tradable'  // NAME 2: its label
	unsigned int Temporary : 1;																			// bit 1 'Temporary'  // NAME 2: its label
	unsigned int Unique : 1;																			// bit 2 'Unique'  // NAME 2: its label
	unsigned int NotStorable : 1;																		// bit 3 'Not Storable'  // NAME 2: its label
	unsigned int NotDestroyable : 1;																	// bit 4 'Not Destroyable'  // NAME 2: its label
	unsigned int Unknown5 : 1;																			// NAME 1: neutral
	unsigned int Unknown6 : 1;																			// NAME 1: neutral
	unsigned int NotManufacturable : 1;																	// bit 7 'Not Manufacturable'  // NAME 2: its label
};

// The slot's item (inv_data_peek.cpp's, not rebuilt; inv_render.cpp's name): 0x68AAA0 returns 0x8318B0's answer, so this is
// client.h's ItemTemplateClass (0x60 bytes, constructor 0x831340) under a second name, field for field (+0x0C ItemType,
// +0x14 Name, +0x48 TechLevel, +0x50 MaxStack, +0x58 Flags, +0x5C Info); one class with it waits for client.h (I8).
class InvDataPeekItem  // NAME 3 agree qwen+sonnet; was Unknown688830Item: neutral (D10)
{
public:
	const RefCountPtr<ItemInfoClass> &Get_Template_Info() const { return(TemplateInfo); }	// NAME 1: neutral (D10); an inline layer the client spends budget on
	int Get_Type() { return(Type); }																	// (inv_render.cpp: 0x68CFF0's type 13)  // NAME 1: neutral (D10)
	const std::string &Get_Name() { return(Name); }													// (inv_render.cpp's tooltip)  // NAME 1: neutral (D10)
	// (0x831840 is client.h's item template's Get_Icon_Texture: callers cast)																		// 0x831840 (its +0x10, with a reference)  // NAME 1: neutral (D10)
	char Unknown00[4];
	int Unknown04;																						// +0x04 (inv_render.cpp's group)  // NAME 1: neutral
	int Unknown08;																						// +0x08 (0x529810's)  // NAME 1: neutral
	int Type;																							// +0x0C (inv_render.cpp's Get_Type)  // NAME 3 agree qwen+sonnet; was Unknown0C
	char Unknown10[4];  // NAME 1 neutral: filler
	std::string Name;																					// +0x14 (0x52A360's)  // NAME 2: inv_render.cpp's Get_Name
	std::string Description;																			// +0x24 (0x529AE0's)  // NAME 3 agree qwen+sonnet: what 0x521C10 makes of it
	std::string Unknown34;																				// +0x34 (0x52C770's, flag true)  // NAME 1: neutral
	char Unknown44[0x48 - 0x44];
	int Level;																						// +0x48 (0x52FFB0 / 0x530070's)  // NAME 3 agree qwen+sonnet; was Unknown48: neutral
	char Unknown4C[4];  // NAME 1 neutral: filler
	int Unknown50;																						// +0x50 (inv_render.cpp's stack count limit)  // NAME 1: neutral
	char Unknown54[4];  // NAME 1 neutral: filler
	union {
		ItemFlagsStruct Flags;																			// +0x58  // NAME 3 agree qwen+sonnet: the specials 0x5285A0 makes of them
		int Unknown58;																					// +0x58 as one number (inv_render.cpp's sub kind)  // NAME 1: neutral
	};
	RefCountPtr<ItemInfoClass> TemplateInfo;													// +0x5C  // NAME 3 agree qwen+sonnet: the FAIL_IFs '!template_info'
};

#include "..\inv_data.h"	// InvDataClass (Unknown_688830, Unknown50: 0x522860 routes 0x52AD00's property when 2)












// An effect as a special property: ClientItemPropertySpecialEffectClass, client_item_property_special_effect.h
// (two lines for three here and the #include above: the inline FAIL_IFs below keep their lines)

// A flag as a special property
// ClientItemPropertySpecialFlagClass: client_item_property_special_flag.h (one line for two here and the #include)

// The properties 0x521C10 makes (each Create allocates the property and hands it to Create_NEW)
// The level, damage type and type: ClientItemPropertyTypeClass, client_item_property_type.h (a ClientItemPropertyClass,
// not a special; its two Creates 0x52FFB0 / 0x530070; three lines for four here and the #include, so the
// line count stays)
// The maker: ClientItemPropertySpecialMakerClass, client_item_property_special_maker.h (one line for two here and the #include)

// The attributes and requirements 0x522860 makes
enum { MODE_NONE_BF = 0 };																				// the mode flags' none (G_ASSERT 'mode_flags != MODE_NONE_BF')  // NAME 2 builder: the client's assert
// ClientItemPropertySpecialLevelRequirementClass: client_item_property_special_level_requirement.h (one line for two here and the #include)
// ClientItemPropertySpecialProfessionRequirementClass: client_item_property_special_profession_requirement.h (one line for two here and the #include)
// ClientItemPropertySpecialRaceRequirementClass: client_item_property_special_race_requirement.h (one line for two here and the #include)
// ClientItemPropertySpecialSkillRequirementClass: client_item_property_special_skill_requirement.h (one line for two here and the #include)
#include "..\..\shared\unknown_4fac20.h"

// What hands an item's properties to a router (16 bytes on the caller's stack: the item examination window's slot +0x94
// 0x532640, inv_render.cpp's 0x68C3E0 and 0x68C6B0)
class ClientItemPropertyBuilderClass  // NAME 3 agree qwen+sonnet: (2 d24) / class-from-file (D24) for client_item_property_builder.cpp
{
public:
	ClientItemPropertyBuilderClass(SpaceClientClass *space_client, InvDataPeekItem *item, const RefCountPtr<InvDataClass> &data, int slot);	// 0x521B80  // NAME 3 agree qwen+sonnet [space_client, item, data 1 neutral, slot 1 neutral]: neutral
	~ClientItemPropertyBuilderClass();																	// 0x521BB0
	void Build(UIItemExaminationPropertyRouterBaseClass &router);										// 0x521BD0  // NAME 2 [Build]: what it does; NAME 1 [router]: what it gets

private:
	void Build_Basic_Properties(UIItemExaminationPropertyRouterBaseClass &router);								// the name, icon, description, quality and structure  // NAME 3 agree qwen+sonnet; was Unknown_521C10: neutral (D10)
	void Build_Attribute_Properties(UIItemExaminationPropertyRouterBaseClass &router);								// the attributes and requirements  // NAME 3 agree qwen+sonnet; was Unknown_522860: neutral (D10)
	void Build_Effect_Properties(UIItemExaminationPropertyRouterBaseClass &router);								// the effects  // NAME 3 agree qwen+sonnet; was Unknown_527F40: neutral (D10)
	void Build_Flag_Properties(UIItemExaminationPropertyRouterBaseClass &router);								// the flags  // NAME 3 agree qwen+sonnet; was Unknown_5285A0: neutral (D10)
	void Unknown_528460(UIItemExaminationPropertyRouterBaseClass &router, const ItemEffectDescriptionClass &effects);	// the effects to specials  // NAME 1: neutral (D10); NAME 1 [effects]

	SpaceClientClass *SpaceClient;																				// +0x00  // NAME 3 agree qwen+sonnet: neutral
	InvDataPeekItem *Item;																			// +0x04  // NAME 3 agree qwen+sonnet: neutral
	const RefCountPtr<InvDataClass> &Data;																// +0x08 (a reference: the constructor stores its address)  // NAME 3 agree qwen+sonnet: neutral
	int Slot;																							// +0x0C  // NAME 3 agree qwen+sonnet: neutral
};

#endif
