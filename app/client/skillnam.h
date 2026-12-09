// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location assumed: e:\build\beta\G\app\Client\skillnam.h, from skillnam.cpp's __FILE__ 0xBA7E00;
**	the client holds no string of this header.
**
**	The skills of cskill_t.ini / cskill_ex_t.ini. The class is named by 0x6A4F40's assert (Max_Skill); the functions read
**	_AllSkills unqualified in their asserts, and the vector has external linkage (a file static gives other code), so
**	they are its static members. Their callers' neutral names are kept where the client gives none.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __SKILLNAM_H
#define __SKILLNAM_H

#include <string>
#include <vector>
#include <hash_map.h>

class TextureClass;
class SkillNameClass;

class SkillNamesDatabase	// NAME 5: 0x6A4F40's assert
{
public:
	static void Unload();																// NAME 3 agree qwen+sonnet; was Unknown_816E60: neutral (D10)
	static void Init(const char *ini_name, const char *ex_ini_name);  // NAME 5 thunk probable [ini_name 2, ex_ini_name 2] ; was Unknown_817070
	static int Get_Skill_Index(const std::string &name);									// a skill's index by its name  // NAME 3 agree qwen+sonnet; was Unknown_818170: neutral (D10)
	static const char *Unknown_818200(int index);											// its name  // NAME 1: neutral (D10)
	static const char *Get_Description(int index);											// its description  // NAME 5 thunk probable [index 2] ; was Get_Skill_Description
	static const char *Unknown_8182A0(int index, int level);								// a level's description  // NAME 1: neutral (D10)
	static int Get_Skill_Range(int index, unsigned int idx);								// a range  // NAME 3 agree qwen+sonnet; was Unknown_818340: neutral (D10)
	static const char *Get_Icon_Name(int index);											// its icon's name  // NAME 5 thunk probable [index 2] ; was Unknown_8183E0
	static TextureClass *Get_Skill_Icon(int index);										// its icon  // NAME 3 agree qwen+sonnet; was Unknown_818430: neutral (D10)
	static const char *Get_Type(int index);											// its category  // NAME 5 thunk probable [skill 3 agree, index 2]; was Get_Category
	static int Get_Index(const char *name);											// a skill's index by its name  // NAME 5 thunk probable [name 2] ; was Find_Skill
	static int Max_Skill();																		// 0x818590  // NAME 5: 0x6A4F40's assert
	static unsigned int Unknown_8185C0(int index, int char_tmpl);						// a template's maximum  // NAME 1: neutral (D10)
	static const char *Unknown_818640(int index, int char_tmpl);						// a template's trainer  // NAME 1 neutral [skill 3 agree]: neutral (D10)

private:
	static std::vector<SkillNameClass *> _AllSkills;										// 0xBE8E28  // NAME 5: the assert 'index >= _AllSkills.size()'
	static std::hash_map<std::string, int> _SkillIndex;									// 0xBE8E38  // NAME 2: describes what it does
};

#endif
