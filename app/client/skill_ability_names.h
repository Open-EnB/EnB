// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location assumed: e:\build\beta\G\app\Client\skill_ability_names.h, from skill_ability_names.cpp's __FILE__
**	0xBA7A18; the client holds no string of this header.
**
**	The abilities of cskill_ability_t.ini / cskill_ability_ex_t.ini: all of them by index (_AllAbilities, the asserts' name),
**	those of each skill (_SkillAbilities, the asserts' name), and an index by name. Six methods identify SkillAbilityDatabase by
**	the thunk order. The order-fit names below describe their uses and reproduce the client's .bss layout.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __SKILL_ABILITY_NAMES_H
#define __SKILL_ABILITY_NAMES_H

#include <string>
#include <vector>
#include "vector3.h"
#include <hash_map.h>

class TextureClass;
class INIClass;

struct Unknown815320Struct	// NAME 1: neutral (D10)
{
	Unknown815320Struct(const std::string &name, unsigned int index, unsigned int skill, unsigned int min_level, bool activated, const Vector3 *color, int energy_cost, const std::string &description) :
		Name(name),
		Unknown10(index),
		Skill(skill),
		Unknown18(min_level),
		Unknown1C(activated),
		Color(1.0f, 1.0f, 1.0f),
		EnergyCost(energy_cost),
		Description(description)
	{
		if (color) {
			Color = *color;
		}
	}
	std::string Name;				// +0x00 the ini's section  // NAME 2: 0x6A6A80 writes it as the ability's name
	int Unknown10;					// +0x10 its index in _AllAbilities
	int Skill;					// +0x14 its skill	// NAME 3 agree qwen+sonnet; was Unknown14
	unsigned int Unknown18;		// +0x18 'MinLevel'
	bool Unknown1C;				// +0x1C from 'Activated Abilities'
	Vector3 Color;			// +0x20 'Color', or AbilityColors' Level_N	// NAME 3 agree qwen+sonnet; was Unknown20
	int EnergyCost;				// +0x2C 'Cost'  // NAME 3 agree qwen+sonnet: 0x815720's 'Energy cost'
	std::string Description;	// +0x30 'Desc'  // NAME 3 agree qwen+sonnet: the ini's key
	unsigned int Get_18() { return(Unknown18); }	// gd_attrb_skills.cpp's 0x6645A0 / 0x6647F0 read it through an accessor (it picks the registers)  // NAME 1: neutral (D10)
};

struct SkillAbilitiesStruct	// NAME 3 agree qwen+sonnet; was Unknown8155B0Struct: neutral (D10)
{
	std::vector<Unknown815320Struct *> Abilities;	// NAME 2 builder: skill_render.cpp's FAIL_IF
	int NumActivatable;										// +0x10  // NAME 2 builder: skill_render.cpp's FAIL_IF
	SkillAbilitiesStruct() : NumActivatable(0) {}		// 0x815640
};

class SkillAbilityDatabase	// NAME 5 thunk confirmed; was SkillAbilityNamesDatabase: Init, Shutdown, Max_Ability and Get_Ability_Index land together
{
public:
	static void Shutdown();								// 0x814430 (SpaceClientClass::Unload_INIs)  // NAME 5 thunk confirmed; was Unload
	static void Init(const char *ini_name, const char *ex_ini_name);		// 0x814620  // NAME 5 thunk confirmed [ini_name 2, ex_ini_name 2]; was Unknown_814620
	static int Max_Ability();							// 0x815230 (_AllAbilities size)  // NAME 5 thunk confirmed; was Unknown_815230
	static int Get_Ability_Index(const std::string &name);				// 0x815260 (an ability by name, or -1)	// NAME 5 thunk confirmed [name 2]; was Unknown_815260
	static int Get_Skill_Index(const std::string &name);				// 0x815300  // NAME 5 thunk confirmed [name 2]; was Unknown_815300
	static Unknown815320Struct *Get_Ability_Record(int ability_idx);		// 0x815320	// NAME 2 builder [ability_idx 2]; was Get_Ability: order-fit, returns the full ability record by index
	static const SkillAbilitiesStruct &Get_Skill_Abilities(unsigned int skill);	// 0x8155B0	// NAME 5 thunk confirmed [skill 2]; was Unknown_8155B0
	static TextureClass *Get_Ability_Icon(int ability_idx, Vector3 *color);		// 0x815690	// NAME 3 agree qwen+sonnet [ability_idx 2, color 2]; was Unknown_815690
	static void Unknown_815720(std::string *string, int ability_idx, bool below, unsigned int level);	// 0x815720	// NAME 1 neutral [string 2, ability_idx 2, below 2, level 2]: formats the ability tooltip, original name unknown

private:
	static void Unknown_814A30(INIClass &ini, const char *section, unsigned int &index, bool activated);	// 0x814A30  // NAME 1 neutral [ini 2, section 2, index 2, activated 2]: reads one ability section, original name unknown

	static std::vector<Unknown815320Struct *> _AllAbilities;					// 0xBE8DA8  // NAME 2 builder: its asserts
	static std::vector<SkillAbilitiesStruct> _SkillAbilities;					// 0xBE8DB8  // NAME 2 builder: its asserts
	static std::hash_map<std::string, unsigned int> _SkillAbilityNameLookup;			// 0xBE8DC8  // NAME 2 builder; was _AbilityIndex: order-fit, maps the INI section name to its ability index
	static int _NumActivated;															// 0xBE8DF8  // NAME 2: describes what it does
};

#endif //__SKILL_ABILITY_NAMES_H
