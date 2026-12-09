// Earth & Beyond client (reconstruction): app\Audio\musicmanager.cpp. Notes at the end of the file.
#include "musicmanager.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwaudio\AudibleSound.h"
#include "..\..\wwaudio\WWAudio.h"
#include "..\..\wwlib\random.h"
#include <stdio.h>
#include <string.h>
#include "..\..\wwlib\inisup.h"
#include "..\main\unknown_4441e0.h"
#include "..\shared\auxdata\unknown_root_time.h"	// Get_Milliseconds, the aux-data clock 0x4A3B40
#include "..\..\wwlib\argv.h"
#include <mmsystem.h>
#include <string>	// the client object ends with <string>'s guard 0x43BFA0 (CRT entry 8)














































// @0x439E40
MusicManagerClass::MusicManagerClass()
{
	PreviousMusicType = MUSIC_TYPE_NONE;
	SectorThemeSector = -1;
	Sector = -1;
	CurrentMusicType = MUSIC_TYPE_WANDER;
	Level = 0;
	SilenceMin = 10000;
	SilenceMax = 30000;
	SilenceEndTime = 0;
	IsLoaded = false;
	SectorMusic = NULL;
	MusicINI = NULL;
	Enabled = true;
	for (int type = 0; type < NUM_MUSIC_THEME_TYPES; type++) {
		Themes[type].clear();
		FadeIn[type] = 0;
		FadeOutTime[type] = 0;
	}
	MusicINI = new INIClass;
	G_ASSERT(MusicINI);
	MusicINI->Load("music.ini");
}













// @0x43A040
MusicManagerClass::~MusicManagerClass()
{
	for (int type = 0; type < NUM_MUSIC_THEME_TYPES; type++) {
		for (std::vector<MusicThemeClass *>::iterator itor = Themes[type].begin(); itor != Themes[type].end(); itor++) {
			delete *itor;
		}
		Themes[type].clear();
		MusicLists[type].Reset();
	}
	if (SectorMusic != NULL) {
		SectorMusic->Stop(true);
		SectorMusic->Release_Ref();
		SectorMusic = NULL;
	}
	G_ASSERT(MusicINI);
	delete MusicINI;
	MusicINI = NULL;
}



















// @0x43A1F0
// Budget devices (no bytes, D272; measured 2026-11-21): the two dead if (0) Is_Loaded calls before the push_back and the dead size() after it send push_back's _Ucopy / _Ufill / _Destroy (0x43BF20, 0x43BF60, 0x43BC60) and its last size() (0x43BC30) out of line as the client (residue 188 -> 6). The registers of this and the section name at the theme block's top (edi / ebp, 0x43A464) follow the spelling of Type_From_Name below, which is inlined here: its last test as an if with a default return (measured 2026-11-25: a conditional expression in that return exchanged the two, 6 rows)
void MusicManagerClass::Load_Themes(int race)
{
	G_ASSERT(MusicINI);
	G_ASSERT(MusicINI->Is_Loaded());
	for (int type = 0; type < NUM_MUSIC_THEME_TYPES; type++) {
		Themes[type].clear();
		FadeIn[type] = 6000;
		FadeOutTime[type] = 2000;
	}
	char section[32];
	_snprintf(section, sizeof(section), "Global", 6);
	if (MusicINI->Section_Present(section)) {
		FadeIn[MUSIC_TYPE_COMBAT] = (int)(MusicINI->Get_Float(section, "CombatFadeIn", 6.0f) * 1000.0f);
		FadeOutTime[MUSIC_TYPE_COMBAT] = (int)(MusicINI->Get_Float(section, "CombatFadeOut", 2.0f) * 1000.0f);
		FadeIn[MUSIC_TYPE_WANDER] = (int)(MusicINI->Get_Float(section, "WanderFadeIn", 6.0f) * 1000.0f);
		FadeOutTime[MUSIC_TYPE_WANDER] = (int)(MusicINI->Get_Float(section, "WanderFadeOut", 2.0f) * 1000.0f);
		FadeIn[MUSIC_TYPE_PLANET] = (int)(MusicINI->Get_Float(section, "PlanetFadeIn", 6.0f) * 1000.0f);
		FadeOutTime[MUSIC_TYPE_PLANET] = (int)(MusicINI->Get_Float(section, "PlanetFadeOut", 2.0f) * 1000.0f);
		SilenceMin = (int)(MusicINI->Get_Float(section, "SilenceMin", 0.0f) * 1000.0f);
		SilenceMax = (int)(MusicINI->Get_Float(section, "SilenceMax", 0.0f) * 1000.0f);
	}
	for (INISection *ini_section = MusicINI->Get_Section_List().First_Valid(); ini_section != NULL; ini_section = ini_section->Next_Valid()) {
		const char *name = ini_section->Section;
		if (strncmp(name, "MusicTheme", 10) == 0) {
			char temp[32];
			MusicINI->Get_String(name, "Race", "Other", temp, sizeof(temp));
			strupr(temp);
			int theme_race = Race_From_Name(temp);
			MusicINI->Get_String(name, "Type", "Wander", temp, sizeof(temp));
			strupr(temp);
			int theme_type = Type_From_Name(temp);
			if (theme_race == race || theme_race == 8 || theme_type == MUSIC_TYPE_STARBASE) {
				MusicThemeClass *theme = new MusicThemeClass;


















				G_ASSERT(theme);
				theme->Race = theme_race;
				theme->Sector = MusicINI->Get_Int(name, "Sector", -1);
				theme->LevelAvailable = MusicINI->Get_Int(name, "LevelAvailable", 0);
				int count = MusicINI->Get_Int(name, "ComponentCount", 0);
				for (int component = 0; component < count; component++) {
					char entry[32];
					_snprintf(entry, sizeof(entry), "Component-%02d", component);
					MusicINI->Get_String(name, entry, "None", temp, sizeof(temp));






					G_ASSERT(strcmp("None", temp) != 0);
					_snprintf(entry, sizeof(entry), "FadeIn-%02d", component);
					float fade_in = MusicINI->Get_Float(name, entry, 0.0f);
					float fade_out = MusicINI->Get_Float(name, entry, 0.0f);
					theme->Add_Component(temp, fade_in, fade_out);
				}
				if (0) { MusicINI->Is_Loaded(); } if (0) { MusicINI->Is_Loaded(); } Themes[theme_type].push_back(theme); Themes[theme_type].size();	// device (D302): dead-read x1, holds 0x43A1F0 0x43BC30 (DV2 2026-12-09: without the size() res 227; without all three res 188, the push_back through a vector reference the same)	// device (D302): dead-call x2, holds 0x43A1F0 (the two if (0) calls budgetdev does not scan, item 0b (c): without them res 54, one of them alone the same)
			}
		}
	}
	IsLoaded = true;
	for (type = 0; type < NUM_MUSIC_THEME_TYPES; type++) {
		Queue_Themes(type, 8);
	}
	SilenceEndTime = Get_Milliseconds() + 5000;
}

// @0x43ACE0
void MusicManagerClass::Set_Music_Type(int type)
{
	if (type != CurrentMusicType) {
		Enabled = true;
		PreviousMusicType = CurrentMusicType;
		CurrentMusicType = type;
		if (PreviousMusicType != MUSIC_TYPE_NONE) {
			MusicLists[PreviousMusicType].Fade_Out(FadeOutTime[PreviousMusicType]);
		}
		if (CurrentMusicType != MUSIC_TYPE_NONE) {
			MusicLists[CurrentMusicType].Fade_In(FadeIn[CurrentMusicType]);
		}
	}
}

// @0x43AD70
void MusicManagerClass::Stop()
{
	for (int type = 0; type < NUM_MUSIC_THEME_TYPES; type++) {
		MusicLists[type].Reset();
	}
	if (SectorMusic != NULL) {
		SectorMusic->Stop(true);
		SectorMusic->Release_Ref();
		SectorMusic = NULL;
	}
}

// @0x43ADF0
void MusicManagerClass::Fade_Out()
{
	if (CurrentMusicType != MUSIC_TYPE_NONE) {
		MusicLists[CurrentMusicType].Fade_Out(2000);
	}
}

// @0x43AE30
// (found set after the Sector store in Queue_Sector_Themes, which is inline here: -1 in ebx then found in bl, 0 in ebp as the client; the silence test as if (SilenceEndTime == 0) { switch } else, its code after the switch; cases 1, 2, 3 in order, so case 3 cross-jumps into case 2's tail)
void MusicManagerClass::Update(int type, int level, int race, int theme_race)
{
	if (SectorMusic != NULL) {
		if (SectorMusic->Is_Playing() == true) {
			return;
		}
		if (SectorMusic != NULL) {
			SectorMusic->Stop(true);
			SectorMusic->Release_Ref();
			SectorMusic = NULL;
		}
	}
	if (!IsLoaded) {
		Load_Themes(race);
	}
	Level = level;
	Set_Music_Type(type);
	ArgvClass argv;
	if (argv.Find("-NOMUSIC") != NULL) {
		return;
	}
	if (CurrentMusicType == MUSIC_TYPE_NONE) {
		return;
	}
	if (!Enabled) {
		return;
	}
	if (Sector != -1) {
		Queue_Sector_Themes();
	}
	if (SilenceEndTime == 0) {
	switch (MusicLists[CurrentMusicType].Update(FadeIn[CurrentMusicType])) {
		case 1:
			if (SectorThemeSector != -1) {
				if (!Queue_Sector_Theme(SectorThemeSector)) {
					Queue_Themes(CurrentMusicType, theme_race);
				}
			} else {
				Queue_Themes(CurrentMusicType, theme_race);
			}
			break;
		case 2:
			SilenceEndTime = TheRandom(SilenceMin, SilenceMax) + Get_Milliseconds();
			if (CurrentMusicType == MUSIC_TYPE_STARGATE) {
				Enabled = false;
			}
			break;
		case 3:
			if (SectorThemeSector != -1) {
				if (!Queue_Sector_Theme(SectorThemeSector)) {
					Queue_Themes(CurrentMusicType, theme_race);
				}
			} else {
				Queue_Themes(CurrentMusicType, theme_race);
			}
			SilenceEndTime = TheRandom(SilenceMin, SilenceMax) + Get_Milliseconds();
			if (CurrentMusicType == MUSIC_TYPE_STARGATE) {
				Enabled = false;
			}
			break;
	}
	} else if (timeGetTime() > SilenceEndTime) {
		SilenceEndTime = 0;
	}
}

// @0x43B190
const char *MusicManagerClass::Get_Current_Name()
{
	if (CurrentMusicType == MUSIC_TYPE_NONE) {
		return NULL;
	}
	return MusicLists[CurrentMusicType].Get_Current_Name();
}

// @0x43B1C0
// the dead themes.size() after the first erase (D272) sends its _Destroy 0x43BC60 out of line as the client's; the second erase inlines it
void MusicManagerClass::Queue_Themes(int type, int race)
{
	int count = Themes[type].size();
	if (count != 0) {
		std::vector<MusicThemeClass *> themes;
		MusicThemeClass *theme = NULL;
		for (int index = 0; index < count; index++) {
			theme = Themes[type][index];
			if (theme->LevelAvailable <= Level && theme->Sector == -1 && (type != MUSIC_TYPE_STARBASE || theme->Race == race)) {
				themes.push_back(theme);
			}
		}
		if (themes.size() > 1) {
			for (std::vector<MusicThemeClass *>::iterator itor = themes.begin(); itor != themes.end(); itor++) {
				if (MusicLists[type].LastTheme == *itor) {
					themes.erase(itor); themes.size();	// device (D302): dead-read, holds 0x43B1C0 (the register's measure)
					break;
				}
			}
		}
		while (themes.size() != 0) {
			int pick = TheRandom(0, themes.size() - 1);
			theme = themes[pick];
			MusicLists[type].Queue_Random_Component(theme);
			themes.erase(&themes[pick]);
		}
		MusicLists[type].LastTheme = theme;
		if (type == MUSIC_TYPE_COMBAT) {
			MusicLists[type].Looping = true;
		}
	}
}

// @0x43B430
int MusicManagerClass::Race_From_Name(const char *name)
{
	if (strcmp(name, "TERRAN") == 0) {
		return(0);
	}
	if (strcmp(name, "JENQUAI") == 0) {
		return(1);
	}
	if (strcmp(name, "OTHER") == 0) {
		return(8);
	}
	return((strcmp(name, "PROGEN") == 0) ? 2 : 8);
}

// @0x43B5A0
int MusicManagerClass::Type_From_Name(const char *name)
{
	if (strcmp(name, "WANDER") == 0) {
		return(MUSIC_TYPE_WANDER);
	}
	if (strcmp(name, "COMBAT") == 0) {
		return(MUSIC_TYPE_COMBAT);
	}
	if (strcmp(name, "PLANET") == 0) {
		return(MUSIC_TYPE_PLANET);
	}
	if (strcmp(name, "STARGATE") == 0) {
		return(MUSIC_TYPE_STARGATE);
	}
	if (strcmp(name, "STARBASE") == 0) { return(MUSIC_TYPE_STARBASE); } return(MUSIC_TYPE_WANDER);	// one line: the asserts below keep their lines. An if, not a conditional expression: Load_INI's inlined copy decides (0x43A1F0)
}

// @0x43B760
void MusicManagerClass::Set_Sector(unsigned sector)
{
	Sector = sector;
	if (SectorMusic != NULL) {
		SectorMusic->Stop(true);
		SectorMusic->Release_Ref();
		SectorMusic = NULL;
	}
}

// @0x43B7D0

void MusicManagerClass::Queue_Sector_Themes()
{
	int sector = Sector;
	Sector = -1;
	bool found = false;
	int type = CurrentMusicType;
	for (int index = 0; index < NUM_MUSIC_THEME_TYPES; index++) {
		CurrentMusicType = index;
		if (Queue_Sector_Theme(sector)) {
			SectorThemeSector = sector;
			found = true;
		}
	}
	CurrentMusicType = type;
	if (!found) {
		SectorThemeSector = -1;
	}
}






































































































































// @0x43B860
bool MusicManagerClass::Queue_Sector_Theme(int sector)
{
	FAIL_IF((CurrentMusicType >= NUM_MUSIC_THEME_TYPES) || (CurrentMusicType < 0)) {
		return(false);
	}
	int count = Themes[CurrentMusicType].size();
	if (count == 0) {
		return(false);
	}
	for (int index = 0; index < count; index++) {
		MusicThemeClass *theme = Themes[CurrentMusicType][index];





		G_ASSERT(theme);
		if (theme->Sector == sector) {
			MusicLists[CurrentMusicType].Reset();
			MusicLists[CurrentMusicType].Queue_Random_Component(theme);
			return(true);
		}
	}
	return(false);
}

// @0x43B970
void MusicManagerClass::Play_Music(int music_id)
{
	if (SectorMusic != NULL) {
		SectorMusic->Stop(true);
		SectorMusic->Release_Ref();
		SectorMusic = NULL;
	}
	if (music_id >= 0 && MusicINI != NULL && MusicINI->Is_Loaded()) {
		char section[32];
		char name[32];
		_snprintf(section, sizeof(section), "MusicTheme-%03d", music_id);
		if (MusicINI->Section_Present(section)) {
			MusicINI->Get_String(section, "Component-00", "None", name, sizeof(name));
			if (strcmp("None", name) != 0) {
				int loop_count = MusicINI->Get_Int(section, "LoopCount", 0);
				SectorMusic = WWAudioClass::Get_Instance()->Create_Sound_Effect(name);
				if (SectorMusic != NULL) {
					SectorMusic->Set_Type(AudibleSoundClass::TYPE_MUSIC);
					SectorMusic->Set_Loop_Count(loop_count);
					SectorMusic->Play(true);
					Set_Music_Type(MUSIC_TYPE_NONE);
				}
			}
		}
	}
}

// @0x43BBA0
void MusicManagerClass::Stop_Music_Sound()
{
	if (SectorMusic != NULL) {
		SectorMusic->Stop(true);
		SectorMusic->Release_Ref();
		SectorMusic = NULL;
	}
}





































































/*
Reconstruction notes:
musicmanager.cpp holds MusicManagerClass: the themes of music.ini by kind of music, a MusicListClass per kind and
the kind playing now. The object is 0x439E40-0x43BFD0 (after musiclist.cpp's deque instances, before
musictheme.cpp's 0x43C010). Update 0x43AE30 stands last in
the file, after the functions it calls (Queue_Sector_Themes 0x43B7D0 is inline in the client's), so no __LINE__
above it moves. Load_INI 0x43A1F0 is exact (inline budget:
the client keeps push_back's helpers out of line: two dead if (0) Is_Loaded calls before the push_back and one dead
size() after it reach the client's 720 rows; this and the section name stay in edi / ebp swapped). Get_Current_Name 0x43B190 is a plain tail call of MusicListClass's 0x438800
(no assert of its own: the musiclist.cpp lines 364 / 365 are 0x438800's). Stop_Music_Sound 0x43BBA0 has no caller:
the out-of-line copy of a member whose code the destructor, Stop and Play_Music hold inline.
*/
