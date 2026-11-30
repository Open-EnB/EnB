// Earth & Beyond client (reconstruction)
// PROVISIONAL file name (D10): the personality manager (0xBE856C), client 0x790560-0x7912E0 with its
// std::vector instances (personality.h). The phoneme converter from 0x791310 is another file's.
#include "personality.h"
#include "ini.h"
#include "nstrdup.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

Unknown_790560Class *ThePersonalityManager;

// 0x790560
Unknown_790560Class::Unknown_790560Class()
{
	Load_Personalities();
}

// 0x790870
Unknown_790560Class::~Unknown_790560Class()
{
	for (std::vector<PersonalityEntryClass *>::iterator it = Personalities.begin(); it != Personalities.end(); it++) {
		if (*it) {
			delete *it;
		}
	}
	Personalities.erase(Personalities.begin(), Personalities.end());
}

// 0x790940
void Unknown_790940(Unknown_790560Class *manager)
{
	ThePersonalityManager = manager;
}

// 0x790960
void Unknown_790560Class::Load_Personalities()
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
void Unknown_790560Class::Unknown_790C70()
{
	for (std::vector<PersonalityEntryClass *>::iterator it = Personalities.begin(); it != Personalities.end(); it++) {
		if (*it) {
			delete *it;
		}
	}
	Personalities.erase(Personalities.begin(), Personalities.end());
}

// 0x790D00
PersonalityEntryClass *Unknown_790560Class::Get_Entry(int index)
{
	if (index < (int)Personalities.size() && index >= 0) {
		return(Personalities[index]);
	}
	return(NULL);
}

// 0x790D40
PersonalityClass *Unknown_790560Class::Get_Personality(int index)
{
	PersonalityEntryClass *personality = Get_Entry(index);
	if (personality == NULL) {
		return(NULL);
	}
	return(personality->Get_Data());
}

// 0x790D90
const char *Unknown_790560Class::Get_Personality_Name(int index)
{
	PersonalityEntryClass *personality = Get_Entry(index);
	if (personality == NULL) {
		return(NULL);
	}
	return(personality->Name);
}

// 0x790DE0
PersonalityEntryClass *Unknown_790560Class::Unknown_790DE0(int index)
{
	if (index >= (int)Personalities.size() || index < 0 || Personalities[index] == NULL) {
		return(NULL);
	}
	return(Personalities[index]);
}

// 0x790E20
const char *Unknown_790560Class::Get_Personality_Description(int index)
{
	PersonalityEntryClass *personality = Get_Entry(index);
	if (personality == NULL) {
		return(NULL);
	}
	return(personality->Description);
}

// 0x790E70
int Unknown_790560Class::Find_Personality_Index(const char *filename)
{
	for (int i = 0; i < (int)Personalities.size(); i++) {
		if (_stricmp(Personalities[i]->Filename, filename) == 0) {
			return(i);
		}
	}
	return(-1);
}


// 0x790EE0
bool Unknown_790560Class::Add_Personality(const char *filename)
{
	PersonalityEntryClass *personality = new PersonalityEntryClass(filename);
	if (personality != NULL) {
		Personalities.push_back(personality);
		return(true);
	}
	return(false);
}

