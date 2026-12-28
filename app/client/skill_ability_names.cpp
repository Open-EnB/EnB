// Earth & Beyond client (reconstruction): app\client\skill_ability_names.cpp, the abilities' ini tables
// (the client's file per its asserts, 'e:\build\beta\G\app\Client\skill_ability_names.cpp' at 0xBA7A18). Notes at the end.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <hash_map.h>
#include "skill_ability_names.h"
#include "point.h"
#include "ini.h"
#include "..\shared\g_assert.h"
#include "..\shared\kv_tripl.h"
#include "..\shared\split_string.h"
#include "..\shared\kv_util.h"	// Unknown_4BB3F0

#include "skillnam.h"	// SkillNamesDatabase
// (blank lines in place of the removed local declarations: the asserts below keep the client's __LINE__ values)





std::vector<Unknown815320Struct *> SkillAbilityDatabase::_AllAbilities;					// 0xBE8DA8  // NAME 2 builder: its asserts
std::vector<SkillAbilitiesStruct> SkillAbilityDatabase::_SkillAbilities;					// 0xBE8DB8  // NAME 2 builder: its asserts
std::hash_map<std::string, unsigned int> SkillAbilityDatabase::_SkillAbilityNameLookup;			// 0xBE8DC8  // NAME 2 builder; was _AbilityIndex: order-fit, lookup by ability name
int SkillAbilityDatabase::_NumActivated = 0;															// 0xBE8DF8  // NAME 2: describes what it does


// 0x814430
void SkillAbilityDatabase::Shutdown()
{
	std::vector<Unknown815320Struct *>::iterator it;
	for (it = _AllAbilities.begin(); it != _AllAbilities.end(); ++it) {
		Unknown815320Struct *ability = *it;
		delete ability;
	}
	_AllAbilities.clear();
	_SkillAbilityNameLookup.clear();
	_SkillAbilities.clear();
}

static bool Compare_Abilities(const Unknown815320Struct *a, const Unknown815320Struct *b)	// 0x8149C0  // NAME 2: describes what it does
{
	return(a->Unknown18 < b->Unknown18);
}




















// 0x814620
void SkillAbilityDatabase::Init(const char *ini_name, const char *ex_ini_name)
{
	INIClass ini;
	ini.Load(ini_name);
	ini.Load(ex_ini_name);


	FAIL_IF(!ini.Is_Loaded()) return;
	unsigned int count = SkillNamesDatabase::Max_Skill() + 1;
	SkillAbilitiesStruct blank;
	_SkillAbilities.resize(count, blank);
	unsigned int index = 0;
	Unknown_814A30(ini, "Activated Abilities", index, true);
	_NumActivated = index;
	Unknown_814A30(ini, "Passive Abilities", index, false);
	for (std::vector<SkillAbilitiesStruct>::iterator it = _SkillAbilities.begin(); it != _SkillAbilities.end(); ++it) {
		std::vector<Unknown815320Struct *> &abilities = it->Abilities;
		std::sort(abilities.begin(), abilities.end(), Compare_Abilities);
	}
}













// 0x814A30
void SkillAbilityDatabase::Unknown_814A30(INIClass &ini, const char *section, unsigned int &index, bool activated)
{
	KVTripleListClass entries;
	Unknown_4BB3F0(entries, ini, section);
	int count = entries.Get_Count(); unsigned int total = index + count;
	_AllAbilities.resize(total);
	TPoint3D<float> white(1.0f, 1.0f, 1.0f);
	for (; index < total; index++) {
		KVTripleClass *item;
		{ char key[4]; sprintf(key, "%d", index); item = entries.Find(key); }



		FAIL_IF(NULL == item) continue;

		G_ASSERT(index == (unsigned int)atol(item->Get_Key()));
		std::string name(item->Value);
		char buffer[0x1000];
		ini.Get_String(name.c_str(), "Skill", "", buffer, sizeof(buffer) - 1);
		std::string skill_name(buffer);



		FAIL_IF(skill_name.empty()) continue;
		int level = ini.Get_Int(name.c_str(), "MinLevel", 0);

		FAIL_IF(level < 1) continue;
		char level_key[32];
		sprintf(level_key, "Level_%d", level);
		TPoint3D<float> color = ini.Get_Point("AbilityColors", level_key, white);
		color = ini.Get_Point(name.c_str(), "Color", color);
		unsigned int skill_index = SkillNamesDatabase::Get_Skill_Index(skill_name);




		FAIL_IF(skill_index >= _SkillAbilities.size()) continue;
		float cost = ini.Get_Float(name.c_str(), "Cost", 0.0f);
		ini.Get_String(name.c_str(), "Desc", "", buffer, sizeof(buffer) - 1);
		std::string description(buffer);
		Unknown815320Struct *ability = new Unknown815320Struct(name, index, skill_index, level, activated, (const Vector3 *)&color, (int)cost, description);
		_AllAbilities[index] = ability;
		_SkillAbilityNameLookup[name] = index;
		SkillAbilitiesStruct &skill = _SkillAbilities[skill_index];
		skill.Abilities.push_back(ability);
		if (activated) {
			skill.NumActivatable++;
		}
	}
}

// 0x815230
int SkillAbilityDatabase::Max_Ability()
{
	return(_AllAbilities.size());
}

// 0x815260
int SkillAbilityDatabase::Get_Ability_Index(const std::string &name)
{
	if (_SkillAbilityNameLookup.find(name) == _SkillAbilityNameLookup.end()) {
		return(-1);
	}
	return(_SkillAbilityNameLookup[name]);
}

// 0x815300
int SkillAbilityDatabase::Get_Skill_Index(const std::string &name)
{
	return(SkillNamesDatabase::Get_Skill_Index(name));
}








// 0x815320
Unknown815320Struct *SkillAbilityDatabase::Get_Ability_Record(int ability_idx)
{
	static Unknown815320Struct null_entry("null", -1, -1, 0, false, NULL, 0, "");	// NAME 2 builder; was null_ability: order-fit, the "null" entry for a missing ability
	if ((unsigned int)ability_idx < _AllAbilities.size()) {
		Unknown815320Struct *ability = _AllAbilities[ability_idx];









		FAIL_IF(!ability) return(&null_entry);
		return(ability);
	}
	return(&null_entry);
}

// 0x8155B0
const SkillAbilitiesStruct &SkillAbilityDatabase::Get_Skill_Abilities(unsigned int skill)
{
	static SkillAbilitiesStruct empty_abilities;	// NAME 2 builder; was empty: order-fit, no abilities for an invalid skill
	if (skill >= _SkillAbilities.size()) {
		return(empty_abilities);
	}
	return(_SkillAbilities[skill]);
}

// 0x815690
TextureClass *SkillAbilityDatabase::Get_Ability_Icon(int ability_idx, Vector3 *color)
{
	FAIL_IF(ability_idx >= _AllAbilities.size()) return(NULL);
	Unknown815320Struct *ability = Get_Ability_Record(ability_idx);	// NAME 2 builder: ability at the requested index
	if (color) {
		*color = ability->Color;
	}
	return(SkillNamesDatabase::Get_Skill_Icon(ability->Skill));
}


// 0x815720
void SkillAbilityDatabase::Unknown_815720(std::string *string, int ability_idx, bool below, unsigned int level)
{



	FAIL_IF(ability_idx >= _AllAbilities.size()) {
		*string = "Error: Invalid skill index.";
		return;
	}
	Unknown815320Struct *ability = Get_Ability_Record(ability_idx);	// NAME 2 builder: ability at the requested index
	int range = SkillNamesDatabase::Get_Skill_Range(ability->Skill, level > ability->Unknown18 ? level : ability->Unknown18);
	char cost[64];
	if (ability->EnergyCost >= 0) {
		itoa(ability->EnergyCost, cost, 10);
	} else {
		strcpy(cost, "Variable");
	}
	char buffer[128];
	_snprintf(buffer, sizeof(buffer), "\n\nEnergy cost: %s\nRange: %0.2fk units\n\n", cost, range / 1000.0f);
	*string += ability->Name + buffer;
	SplitStringClass split(ability->Description.c_str(), 40.0f, 0);
	for (unsigned int i = 0; i < split.Count(); i++) {
		const char *line = split.Get(i);	// NAME 2 builder: the split line returned at 0x8158F2
		string->append(line, std::char_traits<char>::length(line));
		*string += "\n";
	}
	if (below) {
		_snprintf(buffer, sizeof(buffer), "\nRequires Level %d Skill Upgrade", ability->Unknown18);
		string->append(buffer);
	}
}

// 0xB0804C: 40, the skills gadget's tooltip width (gd_attrb_skills.cpp reads it, 0x664D5B, fild): this object's by
// position, right after its __stl_prime_list copy (0xB07FDC; shiputils's copy is 0xB07EBC, followed by 0) and before
// skillnam's copy 0xB08068. No code here reads it (this object splits its own tooltips at 40.0f).
extern const int TooltipWidth = 40;	// NAME 3 agree qwen+sonnet; was Unknown_B0804C (the vote of its declaration in gd_attrb_skills.cpp)

/*
**	Notes.
**	Object 0x814280-0x816xxx, after skill_ability_data_peek.cpp's <string> initialiser 0x814230: _AllAbilities 0x814280 (atexit
**	0x8142C0), _SkillAbilities 0x814310 (0x814350), the hash_map 0x8143D0 (0x814400). After 0x815720 come the templates:
**	0x815BF0 size, 0x815C20 size, 0x815C60 hash_map operator[], 0x815E70 insert, 0x816110 erase, 0x816160 / 0x816520 the 0x14-byte
**	elements' insert / erase, and on to std::sort's helpers.
*/
