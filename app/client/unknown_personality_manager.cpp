// Earth & Beyond client (reconstruction)
// PROVISIONAL file name (D10): the personality manager (0xBE856C), client 0x790560-0x7912E0 with its
// std::vector instances (personality.h). The phoneme converter from 0x791310 is another file's.
#include "personality.h"
#include "ini.h"
#include "nstrdup.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

PersonalityManagerClass *ThePersonalityManager;

// 0x790560
PersonalityManagerClass::PersonalityManagerClass()
{
	Load_Personalities();
}

// 0x790870
PersonalityManagerClass::~PersonalityManagerClass()
{
	for (std::vector<PersonalityEntry *>::iterator it = Personalities.begin(); it != Personalities.end(); it++) {  // NAME 2 builder
		if (*it) {
			delete *it;
		}
	}
	Personalities.erase(Personalities.begin(), Personalities.end());
}

// 0x790940
void Unknown_790940(PersonalityManagerClass *manager)
{
	ThePersonalityManager = manager;
}

// 0x790960
void PersonalityManagerClass::Load_Personalities()
{
	int i = 0;
	while (true) {
		char name[256];
		_snprintf(name, sizeof(name), "%sPersonality%02d.ini", "personalities\\", i);
		INIClass ini(name);
		if (!ini.Is_Loaded()) {
			return;
		}
		Add_Personality(name);
		i++;
	}
}

// 0x790C70
void PersonalityManagerClass::Unknown_790C70()
{
	for (std::vector<PersonalityEntry *>::iterator it = Personalities.begin(); it != Personalities.end(); it++) {  // NAME 2 builder
		if (*it) {
			delete *it;
		}
	}
	Personalities.erase(Personalities.begin(), Personalities.end());
}

// 0x790D00
PersonalityEntry *PersonalityManagerClass::Get_Entry(int index)  // NAME 2 builder [index 2]
{
	if (index < (int)Personalities.size() && index >= 0) {
		return(Personalities[index]);
	}
	return(NULL);
}

// 0x790D40
PersonalityClass *PersonalityManagerClass::Get_Personality(int index)
{
	PersonalityEntry *personality = Get_Entry(index);  // NAME 2 builder
	if (personality == NULL) {
		return(NULL);
	}
	return(personality->Get_Data());
}

// 0x790D90
const char *PersonalityManagerClass::Get_Personality_Name(int index)
{
	PersonalityEntry *personality = Get_Entry(index);  // NAME 2 builder
	if (personality == NULL) {
		return(NULL);
	}
	return(personality->Name);
}

// 0x790DE0
PersonalityEntry *PersonalityManagerClass::Unknown_790DE0(int index)  // NAME 2 builder [index 2]
{
	if (index >= (int)Personalities.size() || index < 0 || Personalities[index] == NULL) {
		return(NULL);
	}
	return(Personalities[index]);
}

// 0x790E20
const char *PersonalityManagerClass::Get_Personality_Description(int index)
{
	PersonalityEntry *personality = Get_Entry(index);  // NAME 2 builder
	if (personality == NULL) {
		return(NULL);
	}
	return(personality->Description);
}

// 0x790E70
int PersonalityManagerClass::Find_Personality_Index(const char *filename)
{
	for (int i = 0; i < (int)Personalities.size(); i++) {
		if (_stricmp(Personalities[i]->Filename, filename) == 0) {
			return(i);
		}
	}
	return(-1);
}


// 0x790EE0
bool PersonalityManagerClass::Add_Personality(const char *filename)
{
	PersonalityEntry *personality = new PersonalityEntry(filename);  // NAME 2 builder
	if (personality != NULL) {
		Personalities.push_back(personality);
		return(true);
	}
	return(false);
}

