#include "..\..\shared\auxdata\aux_item.h"	// the item family's constructors (0x529580 numbers them)
#include "client_item_property_builder.h"	// ItemTemplateClass (0x831840): client.h's item template, through inv_data.h
#include "..\ui_item_examination_property_router.h"
#include "..\..\shared\g_assert.h"
ClientItemPropertyBuilderClass::ClientItemPropertyBuilderClass(SpaceClientClass *space_client, ItemTemplateClass *item, const RefCountPtr<InvDataClass> &data, int slot) :
	SpaceClient(space_client),
	Item(item),
	Data(data),
	Slot(slot)
{
}

ClientItemPropertyBuilderClass::~ClientItemPropertyBuilderClass()
{
}

void ClientItemPropertyBuilderClass::Build(UIItemExaminationPropertyRouterBaseClass &router)
{
	Build_Basic_Properties(router);
	Build_Attribute_Properties(router);
	Build_Effect_Properties(router);
	Build_Flag_Properties(router);
}

static inline int Get_Item_Subcategory(const ItemTemplateClass *item) { return(item->Subcategory); }	// device (D302): inline-helper, holds 0x521C10 (Item->Subcategory at its site loses it)  // NAME 2 builder [item 1 neutral]; was Unknown_Item_Unknown08: neutral (D10)
// 0x521C10
void ClientItemPropertyBuilderClass::Build_Basic_Properties(UIItemExaminationPropertyRouterBaseClass &router)
{
	std::string maker = Data->Unknown_688830()->Get_Builder_Name(Slot);	// NAME 1 [maker, name, maker2, value, quality, level, structure, tooltip]: neutral
	std::string name = Item->Name;
	std::string maker2 = Item->Manufacturer;
	router.Route(ClientItemPropertyNameClass::Create(name));
	router.Route(ClientItemPropertyCategoryClass::Create(Get_Item_Subcategory(Item)));
	router.Route(ClientItemPropertyIconClass::Create(Create_Get(Item->Get_Icon_Texture())));
	int value = 0; const RefCountPtr<ItemInfoClass> &template_info = Item->Info;	// NAME 5 assert [template_info, value 1]: the FAIL_IF '!template_info' (l.818)
	if (template_info->Get_Int(ITEM_INFO_DAMAGE_TYPE, &value)) {
		int subcategory = Item->Subcategory; int tech_level = Item->TechLevel; router.Route(ClientItemPropertyTypeClass::Create(tech_level, value, subcategory));	// NAME 2 builder [subcategory, tech_level]: the fields they read; was id, type; both branches start with the same loads, which VC6 hoists above the branch as the client has them
	} else {
		int subcategory = Item->Subcategory; int tech_level = Item->TechLevel; router.Route(ClientItemPropertyTypeClass::Create(tech_level, subcategory));	// NAME 2 builder [subcategory, tech_level]: the fields they read; was id, type
	}
	router.Route(ClientItemPropertyDescriptionClass::Create(Item->Description));
	float quality = Data->Unknown_688830()->Get_Quality(Slot);
	if (quality != -1.0f) {
		int level;
		if (quality < 1.0f) {
			level = 0;
		} else if (quality > 1.0f) {
			level = 2;
		} else {
			level = 1;
		}
		RefCountPtr<ClientItemPropertyClass> quality_property = ClientItemPropertyAttributePercentClass::Create(0, "Quality", "Quality of this item compared to others of its kind", 0.0f, 1.0f, quality, level);	// NAME 1 [quality_property, structure_property]: neutral
		router.Route(RefCountPtr<const ClientItemPropertyClass>(quality_property));
		float structure = Data->Unknown_688830()->Get_Structure(Slot);
		if (structure != -1.0f) {
			std::string tooltip;
			if (structure >= 1.0f) {
				level = 2;
				tooltip = "This item is functioning perfectly.";
			} else if (structure > 0.5f) {
				level = 1;
				tooltip = "This item has taken damage but is still functioning.";
			} else if (structure > 0.0f) {
				level = 0;
				tooltip = "This item has been severely damaged but is still functioning.";
			} else {
				level = 0;
				tooltip = "This item is no longer operational and must be repaired.";
			}
			RefCountPtr<ClientItemPropertyClass> structure_property = ClientItemPropertyAttributePercentClass::Create(6, "Structure", tooltip, 0.0f, 1.0f, structure, level);
			router.Route(RefCountPtr<const ClientItemPropertyClass>(structure_property));
		}
	}
	if (!maker.empty()) {
		RefCountPtr<ClientItemPropertyClass> special = ClientItemPropertySpecialMakerClass::Create(maker, ClientItemPropertySpecialMakerClass::MAKER_PLAYER); router.Route(RefCountPtr<const ClientItemPropertyClass>(special));	// NAME 1 [special]: neutral
	} else if (!maker2.empty()) {
		RefCountPtr<ClientItemPropertyClass> special = ClientItemPropertySpecialMakerClass::Create(maker2, ClientItemPropertySpecialMakerClass::MAKER_CORPORATION); router.Route(RefCountPtr<const ClientItemPropertyClass>(special));
	}
}


// 0x522860: each level comparison is inside its Has_Field test. The Mode separator still calls char_traits::assign at 0x526757.
void ClientItemPropertyBuilderClass::Build_Attribute_Properties(UIItemExaminationPropertyRouterBaseClass &router)
{
	Data->Unknown_688830()->Get_Quality(Slot);
	const RefCountPtr<ItemInfoClass> &template_info = Item->Info;	// NAME 5 assert: the FAIL_IF '!template_info' (l.155)  // NAME 1 [info, count, i, ok, base, actual, level and the cases' locals]: neutral




































































	FAIL_IF(!template_info) return;
	RefCountPtr<ItemInfoClass> info = Create_NEW(new ItemInfoClass);
	info->Apply_Delta(Data->Unknown_688830()->Get_Instance_Info(Slot));
	unsigned int count = template_info->Get_Field_Count();
	for (unsigned int i = 0; i < count; i++) {
		int id = template_info->Get_Field_Info(i);
		if (id == -1) {
			continue;
		}
		switch (id) {
		case ITEM_INFO_00:


			G_ASSERT(0);
			break;
		case ITEM_INFO_AMMO: {
			std::string ammo;
			bool ok = template_info->Get_String(ammo, i);


			G_ASSERT(ok);
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeStringClass::Create(10, "Ammo", "", "Ammunition required for this weapon", 0, ammo));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_AUTO_FIRE:
			if (Data->InvType == 2) {
				RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyOptionAutoFireClass::Create(SpaceClient, Data, Slot));  // NAME 2 builder: Route argument
				router.Route(property);
			}
			break;
		case ITEM_INFO_PROFESSION_RESTRICTIONS: {
			int profession = 0;
			template_info->Get_Int(ITEM_INFO_PROFESSION_RESTRICTIONS, &profession);
			if (profession != 0) {
				RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertySpecialProfessionRequirementClass::Create(SpaceClient, profession));  // NAME 2 builder: Route argument
				router.Route(property);
			}
			break;
		}
		case ITEM_INFO_COMBAT_LEVEL: {
			int combat_level_required = 0;
			template_info->Get_Int(ITEM_INFO_COMBAT_LEVEL, &combat_level_required);












			FAIL_IF(combat_level_required <= 0) break;
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertySpecialLevelRequirementClass::Create(SpaceClient, 0, combat_level_required));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_DAMAGE: {
			int base = 0;
			bool ok = template_info->Get_Int(ITEM_INFO_DAMAGE, &base);


			G_ASSERT(ok);
			int actual = base;
			int level = 1;
			if (info->Has_Field(ITEM_INFO_DAMAGE) != false) {
				ok = info->Get_Int(ITEM_INFO_DAMAGE, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 0;
				} else if (actual > base) {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeIntegerClass::Create(5, "Damage", "units", "Base damage inflicted by weapon", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_EFFECT_RANGE: {
			int base;
			template_info->Get_Int(ITEM_INFO_EFFECT_RANGE, &base);
			int level = 1;
			int actual = base;
			if (info->Has_Field(ITEM_INFO_EFFECT_RANGE) != false) {
				info->Get_Int(ITEM_INFO_EFFECT_RANGE, &actual);
				if (actual < base) {
					level = 0;
				} else {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeDistanceClass::Create(10, "Effect Range", "Range of effect.", 1, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_EFFECT_RADIUS: {
			int base;
			template_info->Get_Int(ITEM_INFO_EFFECT_RADIUS, &base);
			int level = 1;
			int actual = base;
			if (info->Has_Field(ITEM_INFO_EFFECT_RADIUS) != false) {
				info->Get_Int(ITEM_INFO_EFFECT_RADIUS, &actual);
				if (actual < base) {
					level = 0;
				} else {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeDistanceClass::Create(10, "Effect Radius", "Radius of effect.", 1, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_ENERGY_USE: {
			float base = 0.0f;
			bool ok = template_info->Get_Float(ITEM_INFO_ENERGY_USE, &base);














			G_ASSERT(ok);
			int level = 1;
			float actual = base;
			if (info->Has_Field(ITEM_INFO_ENERGY_USE) != false) {
				ok = info->Get_Float(ITEM_INFO_ENERGY_USE, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 2;
				} else if (actual > base) {
					level = 0;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeFloatClass::Create(6, "Energy Use", "units", "Energy required to activate item", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_ENERGY_DRAIN: {
			float base = 0.0f;
			bool ok = template_info->Get_Float(ITEM_INFO_ENERGY_DRAIN, &base);



			G_ASSERT(ok);
			float actual = base;
			int level = 1;
			if (info->Has_Field(ITEM_INFO_ENERGY_DRAIN) != false) {
				ok = info->Get_Float(ITEM_INFO_ENERGY_DRAIN, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 2;
				} else if (actual > base) {
					level = 0;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeFloatClass::Create(6, "Energy Drain", "units/sec", "Energy required to activate item", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_EQUIP_SKILL: {
			std::string skill;
			int tech_level = Item->TechLevel;	// NAME 2 builder: the field it reads; was unknown
			template_info->Get_String(ITEM_INFO_EQUIP_SKILL, skill);
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertySpecialSkillRequirementClass::Create(SpaceClient, skill, tech_level, ClientItemPropertySpecialSkillRequirementClass::REQUIRED_TO_EQUIP));	// NAME 2 builder
			router.Route(property);
			break;
		}
		case ITEM_INFO_EXPLORE_LEVEL: {
			int explore_level_required = 0;
			template_info->Get_Int(ITEM_INFO_EXPLORE_LEVEL, &explore_level_required);







			FAIL_IF(explore_level_required <= 0) break;
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertySpecialLevelRequirementClass::Create(SpaceClient, 1, explore_level_required));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_OVERALL_LEVEL: {
			int total_level_required = 0;
			template_info->Get_Int(ITEM_INFO_OVERALL_LEVEL, &total_level_required);








			FAIL_IF(total_level_required <= 0) break;
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertySpecialLevelRequirementClass::Create(SpaceClient, 3, total_level_required));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_MANEUVERABILITY: {
			int base = 0;
			bool ok = template_info->Get_Int(ITEM_INFO_MANEUVERABILITY, &base);


			G_ASSERT(ok);
			int actual = base;
			int level = 1;
			if (info->Has_Field(ITEM_INFO_MANEUVERABILITY) != false) {
				ok = info->Get_Int(ITEM_INFO_MANEUVERABILITY, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 0;
				} else if (actual > base) {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeFloatClass::Create(6, "Maneuverability", "units", "Ability to defeat anti-missile systems", 0, (float)base, (float)actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_MAX_POWER: {
			int base = 0;
			bool ok = template_info->Get_Int(ITEM_INFO_MAX_POWER, &base);



			G_ASSERT(ok);
			int actual = base;
			int level = 1;
			if (info->Has_Field(ITEM_INFO_MAX_POWER) != false) {
				ok = info->Get_Int(ITEM_INFO_MAX_POWER, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 0;
				} else if (actual > base) {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeFloatClass::Create(6, "Max Power", "units", "Maximum amount of power this reactor can hold", 0, (float)base, (float)actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_RACE_RESTRICTIONS: {
			int race_restrictions = 0, race = 0;  // NAME 2 builder [race_restrictions, race]: the two race fields below
			template_info->Get_Int(ITEM_INFO_RACE_RESTRICTIONS, &race_restrictions);
			template_info->Get_Int(ITEM_INFO_RACE, &race);
			const std::pair<int, int> requirement = std::make_pair(race_restrictions, race);  // NAME 2 builder: the two inputs to the race requirement
			if (requirement.second != 0 || requirement.first != 0) {
				RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertySpecialRaceRequirementClass::Create(SpaceClient, requirement.first, requirement.second));  // NAME 2 builder
				router.Route(property);
			}
			break;
		}
		case ITEM_INFO_RANGE: {
			int base;
			template_info->Get_Int(ITEM_INFO_RANGE, &base);
			int level = 1;
			int actual = base;
			if (info->Has_Field(ITEM_INFO_RANGE) != false) {
				info->Get_Int(ITEM_INFO_RANGE, &actual);
				if (actual < base) {
					level = 0;
				} else {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeDistanceClass::Create(6, "Range", "The maximum targeting range of the item.", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_RECHARGE: {
			float base;
			template_info->Get_Float(ITEM_INFO_RECHARGE, &base);
			int level = 1;
			float actual = base;
			if (info->Has_Field(ITEM_INFO_RECHARGE) != false) {
				info->Get_Float(ITEM_INFO_RECHARGE, &actual);
				if (actual < base) {
					level = 0;
				} else {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeFloatClass::Create(6, "Recharge", "units/sec", "The amount of energy regenerated per second.", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_RELOAD_TIME: {
			float base;
			template_info->Get_Float(ITEM_INFO_RELOAD_TIME, &base);
			float actual = base;
			int level = 1;
			if (info->Has_Field(ITEM_INFO_RELOAD_TIME) != false) {
				info->Get_Float(ITEM_INFO_RELOAD_TIME, &actual);
				if (actual < base) {
					level = 0;
				} else {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeSecondsClass::Create(6, "Reload Time", "The number of seconds that must elapse between activations.", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_ROUNDS_FIRED: {
			int base;
			template_info->Get_Int(ITEM_INFO_ROUNDS_FIRED, &base);
			int level = 1;
			int actual = base;
			if (info->Has_Field(ITEM_INFO_ROUNDS_FIRED) != false) {
				info->Get_Int(ITEM_INFO_ROUNDS_FIRED, &actual);
				if (actual < base) {
					level = 0;
				} else {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeIntegerClass::Create(6, "Rounds Fired", "rounds", "The number of rounds fired per burst.", 1, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_SHIELD_USE: {
			float base = 0.0f;
			bool ok = template_info->Get_Float(ITEM_INFO_SHIELD_USE, &base);



























			G_ASSERT(ok);
			float actual = base;
			int level = 1;
			if (info->Has_Field(ITEM_INFO_SHIELD_USE) != false) {
				ok = info->Get_Float(ITEM_INFO_SHIELD_USE, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 2;
				} else if (actual > base) {
					level = 0;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeFloatClass::Create(6, "Shield Use", "units", "Shield energy required to activate item", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_CAPACITY: {
			int base = 0;
			bool ok = template_info->Get_Int(ITEM_INFO_CAPACITY, &base);



			G_ASSERT(ok);
			int level = 1;
			int actual = base;
			if (info->Has_Field(ITEM_INFO_CAPACITY) != false) {
				ok = info->Get_Int(ITEM_INFO_CAPACITY, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 0;
				} else if (actual > base) {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeIntegerClass::Create(6, "Capacity", "units", "Maximum amount of damage this shield can absorb when fully charged.", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_SHIELD_DRAIN: {
			float base = 0.0f;
			bool ok = template_info->Get_Float(ITEM_INFO_SHIELD_DRAIN, &base);



			G_ASSERT(ok);
			float actual = base;
			int level = 1;
			if (info->Has_Field(ITEM_INFO_SHIELD_DRAIN) != false) {
				ok = info->Get_Float(ITEM_INFO_SHIELD_DRAIN, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 2;
				} else if (actual > base) {
					level = 0;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeFloatClass::Create(6, "Shield Drain", "units/sec", "Shield energy required to activate item", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_SHIELD_RECHARGE: {
			float base;
			template_info->Get_Float(ITEM_INFO_SHIELD_RECHARGE, &base);
			int level = 1;
			float actual = base;
			if (info->Has_Field(ITEM_INFO_SHIELD_RECHARGE) != false) {
				info->Get_Float(ITEM_INFO_SHIELD_RECHARGE, &actual);
				if (actual < base) {
					level = 0;
				} else {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeFloatClass::Create(6, "Recharge", "units/sec", "The amount of shield energy regenerated per second.", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_ACTIVATE_SKILL_LEVEL: {
			std::string skill;
			int unknown = 1;
			template_info->Get_String(ITEM_INFO_ACTIVATE_SKILL, skill);
			template_info->Get_Int(ITEM_INFO_ACTIVATE_SKILL_LEVEL, &unknown);
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertySpecialSkillRequirementClass::Create(SpaceClient, skill, unknown, ClientItemPropertySpecialSkillRequirementClass::REQUIRED_TO_ACTIVATE));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_SIGNATURE: {
			int base = 0;
			bool ok = template_info->Get_Int(ITEM_INFO_SIGNATURE, &base);















			G_ASSERT(ok);
			int actual = base;
			int level = 1;
			if (info->Has_Field(ITEM_INFO_SIGNATURE) != false) {
				ok = info->Get_Int(ITEM_INFO_SIGNATURE, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 2;
				} else if (actual > base) {
					level = 0;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeDistanceClass::Create(6, "Signature", "Specifies an increased distance that an NPC will notice the player when engine is equipped.", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_THRUST: {
			int base = 0;
			bool ok = template_info->Get_Int(ITEM_INFO_THRUST, &base);







			G_ASSERT(ok);
			int actual = base;
			int level = 1;
			if (info->Has_Field(ITEM_INFO_THRUST) != false) {
				ok = info->Get_Int(ITEM_INFO_THRUST, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 0;
				} else if (actual > base) {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeIntegerClass::Create(6, "Thrust", "units", "Higher thrust values will increase the ship's maximum speed.", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_TRADE_LEVEL: {
			int trade_level_required = 0;
			template_info->Get_Int(ITEM_INFO_TRADE_LEVEL, &trade_level_required);





			FAIL_IF(trade_level_required <= 0) break;
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertySpecialLevelRequirementClass::Create(SpaceClient, 2, trade_level_required));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_WARP: {
			int base = 0;
			bool ok = template_info->Get_Int(ITEM_INFO_WARP, &base);


			G_ASSERT(ok);
			int actual = base;
			int level = 1;
			if (info->Has_Field(ITEM_INFO_WARP) != false) {
				ok = info->Get_Int(ITEM_INFO_WARP, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 0;
				} else if (actual > base) {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeIntegerClass::Create(6, "Warp", "", "Shows how fast the ship will travel while warping with this engine equipped.", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_WARP_DRAIN: {
			float base = 0.0f;
			bool ok = template_info->Get_Float(ITEM_INFO_WARP_DRAIN, &base);



			G_ASSERT(ok);
			int level = 1;
			float actual = base;
			if (info->Has_Field(ITEM_INFO_WARP_DRAIN) != false) {
				ok = info->Get_Float(ITEM_INFO_WARP_DRAIN, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 0;
				} else if (actual > base) {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeFloatClass::Create(6, "Warp Drain", "units/sec", "How fast engine will drain reactor when in free warp (warping with no target.)", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_MODES: {
			int mode_flags = 0;
			bool ok = template_info->Get_Int(ITEM_INFO_MODES, &mode_flags);



			G_ASSERT(ok);
			G_ASSERT(mode_flags != MODE_NONE_BF);
			if (mode_flags != MODE_NONE_BF) {
				std::vector<std::string> modes;
				if (mode_flags & MODE_MANUFACTURE_BF) modes.push_back("Manufacturing");
				if (mode_flags & MODE_ANALYZE_BF) modes.push_back("Analyze");
				if (mode_flags & MODE_DISMANTLE_BF) modes.push_back("Dismantle");
				if (mode_flags & MODE_REFINING_BF) modes.push_back("Refining");
				std::string text = String_Join(modes, ", ");
				RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeStringClass::Create(6, "Mode", "", "Which activities this Override item benefits", 0, text));  // NAME 2 builder: Route argument
				RefCountPtr<const ClientItemPropertyClass> route = property; router.Route(route);
			}
			break;
		}
		case ITEM_INFO_BUILD_VALUE: {
			float base = 0.0f;
			bool ok = template_info->Get_Float(ITEM_INFO_BUILD_VALUE, &base);














			G_ASSERT(ok);
			float actual = base;
			int level = 1;
			if (info->Has_Field(ITEM_INFO_BUILD_VALUE) != false) {
				ok = info->Get_Float(ITEM_INFO_BUILD_VALUE, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 0;
				} else if (actual > base) {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributeFloatClass::Create(7, "Build Value", "levels", "Improvement in Build/Refine ability when used.", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		case ITEM_INFO_CRITICAL: {
			float base = 0.0f;
			bool ok = template_info->Get_Float(ITEM_INFO_CRITICAL, &base);



			G_ASSERT(ok);
			int level = 1;
			float actual = base;
			if (info->Has_Field(ITEM_INFO_CRITICAL) != false) {
				ok = info->Get_Float(ITEM_INFO_CRITICAL, &actual);

				G_ASSERT(ok);
				if (actual < base) {
					level = 0;
				} else if (actual > base) {
					level = 2;
				}
			}
			RefCountPtr<ClientItemPropertyClass> property(ClientItemPropertyAttributePercentClass::Create(8, "Critical", "Improvement in chances for a Critical Success when used.", 0, base, actual, level));  // NAME 2 builder: Route argument
			router.Route(property);
			break;
		}
		}
	}
}


// 0x527F40
void ClientItemPropertyBuilderClass::Build_Effect_Properties(UIItemExaminationPropertyRouterBaseClass &router)
{
	const RefCountPtr<ItemInfoClass> &template_info = Item->Info;	// NAME 5 assert: the FAIL_IF '!template_info' (l.818)


	FAIL_IF(!template_info) return;
	ItemEffectDescriptionClass effects = template_info->Get_Activated_Effects();	// NAME 1 [effects, delta, effects2, delta2]: neutral
	std::string delta = Data->Unknown_688830()->Get_Activated_Effect_Info(Slot);
	if (!delta.empty()) {
		effects.Set_Summary(delta);
	}
	Unknown_528460(router, effects);
	ItemEffectDescriptionClass effects2 = template_info->Get_Equip_Effects();
	std::string delta2 = Data->Unknown_688830()->Get_Equip_Effect_Info(Slot);
	if (!delta2.empty()) {
		effects2.Set_Summary(delta2);
	}
	Unknown_528460(router, effects2);
}

void ClientItemPropertyBuilderClass::Unknown_528460(UIItemExaminationPropertyRouterBaseClass &router, const ItemEffectDescriptionClass &effects)
{
	// 0x528460 and both loops in 0x527F40 move the base pointer forward by 0x58 and reload the end.
	// VC6's reverse iterator postfix decrement keeps the conversions at 0x52803A and 0x528142 out of line.
	const std::vector<ItemEffectClass> &items = effects.Get_Effects();  // NAME 2 builder: the effects being routed
	for (std::vector<ItemEffectClass>::const_reverse_iterator it = items.rend(); it != items.rbegin(); it--) {  // NAME 2 builder [it]: base points to the current effect
		RefCountPtr<ClientItemPropertyClass> special = ClientItemPropertySpecialEffectClass::Create(*it.base());  // NAME 2 builder: special property for this effect
		router.Route(special);
	}
}


void ClientItemPropertyBuilderClass::Build_Flag_Properties(UIItemExaminationPropertyRouterBaseClass &router)
{
	ItemFlagsStruct flags = *(const ItemFlagsStruct *)&Item->Flags;	// NAME 1 [flags, special]: neutral
	if ((bool)flags.NotTradable) {
		RefCountPtr<ClientItemPropertyClass> special = ClientItemPropertySpecialFlagClass::Create(3, "Not Tradable", "This item cannot be traded or sold.", 0, true);
		router.Route(RefCountPtr<const ClientItemPropertyClass>(special));
	}
	if ((bool)flags.Temporary) {
		RefCountPtr<ClientItemPropertyClass> special = ClientItemPropertySpecialFlagClass::Create(3, "Temporary", "This item will disappear when player logs out.", 0, true);
		router.Route(RefCountPtr<const ClientItemPropertyClass>(special));
	}
	if ((bool)flags.Unique) {
		RefCountPtr<ClientItemPropertyClass> special = ClientItemPropertySpecialFlagClass::Create(3, "Unique", "Player cannot have more than one of this item.", 0, true);
		router.Route(RefCountPtr<const ClientItemPropertyClass>(special));
	}
	if ((bool)flags.NotStorable) {
		RefCountPtr<ClientItemPropertyClass> special = ClientItemPropertySpecialFlagClass::Create(3, "Not Storable", "This item cannot be placed in storage.", 0, true);
		router.Route(RefCountPtr<const ClientItemPropertyClass>(special));
	}
	if ((bool)flags.NotDestroyable) {
		RefCountPtr<ClientItemPropertyClass> special = ClientItemPropertySpecialFlagClass::Create(3, "Not Destroyable", "This item cannot be destroyed.", 0, true);
		router.Route(RefCountPtr<const ClientItemPropertyClass>(special));
	}
	if ((bool)flags.NotManufacturable) {
		RefCountPtr<ClientItemPropertyClass> special = ClientItemPropertySpecialFlagClass::Create(3, "Not Manufacturable", "This item cannot be analyzed or manufactured.", 0, true);
		router.Route(special);
	}
}

/*
**	Reconstruction notes (from the retail client.exe, SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\item\client_item_property_builder.cpp (its __FILE__: the FAIL_IFs
**	'!template_info' at lines 155 and 818, 0x522860 / 0x527F40).
**
**	IP1, run 2026-11-08d: the constructor 0x521B80, destructor 0x521BB0, Build 0x521BD0, the effects' loop 0x528460
**	(a member that never reads this: ret 8, inlined twice into 0x527F40) and the flags' specials 0x5285A0 exact (the
**	flag tests are bool conversions, (bool) casts since D9 2026-12-03 (the accessors held nothing): the client shifts each bit down and tests bit 0; a plain bitfield test or an
**	explicit shift / != 0 folds to a mask test); 0x521C10 (the name, id, icon, level, description, quality, structure and
**	maker properties; stack slots), 0x522860 (the template's attributes by id, each compared with the slot's delta
**	copy: level 0 worse, 1 unchanged, 2 better; the requirements; the asserts on the client's lines 155-796) and
**	0x527F40 (inline budget), all three exact now (0x522860 since B34, run 2026-11-27: see its comment). The callees in files the tree does not have yet are declared in
**	client_item_property_builder.h (interim, D137).
**	CIPB, run 2026-11-17b: 0x527F40 exact once 0x528460 takes the ItemEffectDescriptionClass (its vector at +0) and
**	reads Get_Effects() in the loop: the extra inline accessor layer is the budget that sends both strings' _Tidy
**	out of line and puts delta above delta2 in the frame. 0x521C10 0.70 -> 0.85: Get_Int through a template_info
**	reference (the client does not fold &Item->TemplateInfo), the maker properties through a named
**	RefCountPtr<ClientItemSpecialProperty> (the client converts into a local at 0x20, overlaying the structure
**	property: this one change put every string and RefCountPtr in the client's slots), the type branch's loads per branch.
**	FU3, run 2026-11-19b: 0x522860 masked residue 235 -> 66. Its 32 property locals are one type, RefCountPtr<ClientItemPropertyClass>
**	(the client's unwind table 0xAABB20-0xAAC133: 32 funclets jmp 0x529130, 32 jmp 0x529040; the Creates' results
**	convert into it through 0x529290 / 0x5292F0 / 0x529320, and each Route temporary from it through 0x5292C0), so
**	Route takes another instantiation: const RefCountPtr<const ClientItemPropertyClass> & (router.h). With that type
**	the earlier version used dead reads for the inlining of the nested assigns. The live race requirement pair,
**	direct property constructors and explicit level branches now preserve those calls together.
**	0x528460's effect local is the same type (0x527F40 calls 0x5292C0 / 0x529040 / 0x529130 too): with it the object
**	emits the client's RefCountPtr copies again (0x529160 / 0x529190 / 0x5291C0 credited).
**	CB, run 2026-11-20-night: 0x5285A0's and 0x521C10's property locals are the same RefCountPtr<ClientItemPropertyClass>
**	(the client's unwind funclets: 0x5285A0's 0xAAC3C0-0xAAC483 and 0x521C10's 0xAAB9B0-0xAABAC8 release them through
**	0x529130, their Route temporaries through 0x529040; the flags' Creates convert through 0x529380). The retype alone
**	frees inline budget (0x5285A0: the last Create temporary's destructor 0x529220 inlines, residue 20; 0x521C10: the
**	makers' string _Tidy inlines, 8 -> 31); explicit RefCountPtr<const ClientItemPropertyClass>(property) Route
**	temporaries spend it back: 0x5285A0 exact with them on its first five Routes (an explicit one on the sixth pushes the
**	out-of-line converter's eax where the client re-takes the temporary's address), 0x521C10 back at 8 with them on the
**	quality / structure / maker Routes (the direct Create Routes take none: no effect).
*/
