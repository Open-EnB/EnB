// Earth & Beyond client (reconstruction): an unnamed audio object at 0x431E30 (PROVISIONAL). Notes at the end of the file.
#include <stdio.h>
#include "..\..\wwlib\ini.h"
#include "..\..\wwaudio\WWAudio.h"
#include "..\client\option.h"
#include "unknown_431e30.h"
#include "..\..\wwaudio\AudibleSound.h"
#include "..\..\wwlib\argv.h"

AmbientSoundClass *AmbientSoundClass::_Instance = NULL;

// @0x431E30
AmbientSoundClass::AmbientSoundClass() :
	Sound(NULL),
	Track(0),
	State(1),
	CurrentTrack(1),
	Paused(false),
	Sector(0)
{
	Load_INI();
	Is_Active();	// the client's own: Is_Active() inlined here, its result unused (the _Instance test and store at 0x431F61; inline in 0x432080 / 0x432610 / 0x4327D0 / 0x4328B0)
}

// @0x432080
AmbientSoundClass::~AmbientSoundClass()
{
	Stop();
	if (_Instance == this) {
		_Instance = NULL;
	}
	Tracks.clear();
	SectorMusicMap.clear();
}

// @0x4322B0
void AmbientSoundClass::Load_INI()
{
	char entry[32];
	char section[32];
	char name[128];
	INIClass ini;
	ini.Load("ambient.ini");
	Tracks.clear();
	for (int index = 0; ; index++) {
		_snprintf(entry, sizeof(entry), "SOUND_%d", index);
		if (!ini.Is_Present("General", entry)) {
			break;
		}
		ini.Get_String("General", entry, "Destination.MP3", name, sizeof(name));
		Tracks.push_back(std::string(name));
	}
	SectorMusicMap.clear();
	int music = 0;
	while (true) {
		_snprintf(section, sizeof(section), "Music-%03d", music);
		if (!ini.Section_Present(section)) {
			break;
		}
		int sector = ini.Get_Int(section, "Sector", 0);
		int track = ini.Get_Int(section, "DefaultMusic", 1);
		SectorMusicMap[sector] = track;
		music++;
	}
	float volume = OptionManagerClass::Get_Instance()->Get_Float("Sound_Music") / 100.0f;	// NAME 2 builder
	WWAudioClass::Get_Instance()->Set_Music_Volume(volume);
}

// @0x4325F0
void AmbientSoundClass::Set_Paused(bool paused)	// NAME 2 builder [paused 2]
{
	Paused = paused;
}

// @0x432610
void AmbientSoundClass::Play(int track, bool loop)	// NAME 2 builder [track 2, loop 2]
{
	ArgvClass args(false, false);
	if (args.Find("-NOMUSIC") == NULL && Is_Active()) {
		Stop();
		if (track < Tracks.size()) {
			float volume = OptionManagerClass::Instance->Get_Float("Sound_Music") / 100.0f;	// NAME 2 builder
			WWAudioClass::Get_Instance()->Set_Music_Volume(volume);
			Track = track;
			Sound = WWAudioClass::Get_Instance()->Create_Sound_Effect(Tracks[track].c_str());
			if (Sound != NULL) {
				Sound->Set_Type(AudibleSoundClass::TYPE_MUSIC);
				if (loop) {
					Sound->Set_Loop_Count(0);
				}
				Sound->Play(true);
			}
		}
	}
}

// @0x4327D0
void AmbientSoundClass::Stop()
{
	if (Sound != NULL) {
		if (Is_Active()) {
			Sound->Stop(true);
		}
		Sound->Release_Ref();
		Sound = NULL;
		CurrentTrack = 0;
	}
}

// @0x432840
void AmbientSoundClass::Resume()
{
	if (Sound != NULL && !Sound->Is_Playing()) {
		Sound->Play(true);
	}
}

// @0x432880
int AmbientSoundClass::Is_Playing()
{
	if (Sound != NULL && Sound->Is_Playing()) {
		return 1;
	}
	return 0;
}

// @0x4328B0
// The jump at 0x4328C8 takes the unpaused path. Its sector lookup converts end() out of line at 0x4329F8.
void AmbientSoundClass::Update(bool flag)
{
	float volume = WWAudioClass::Get_Instance()->Get_Music_Volume();	// NAME 2 builder
	switch (Paused) {
		case false:
			if (State != CurrentTrack) {
				if (volume > 0.05) {
					WWAudioClass::Get_Instance()->Set_Music_Volume(volume - 0.02);
					return;
				}
				Stop();
				if (State != 0) {
					int track = State;	// NAME 2 builder
					if (State == MUSIC_SECTOR) {
						track = Get_Default_Music(flag);
					}
					Play(track, true);
				}
				CurrentTrack = State;
			} else {
				volume = WWAudioClass::Get_Instance()->Get_Sound_Effects_Volume();
				float target = OptionManagerClass::Get_Instance()->Get_Float("Sound_Music") / 100.0f;	// NAME 2 builder
				if (volume != target) {
					WWAudioClass::Get_Instance()->Set_Music_Volume(target);
				}
			}
			break;

		default:
			if (volume > 0.05) {
				WWAudioClass::Get_Instance()->Set_Music_Volume(volume - 0.04);
				return;
			}
			if (Sound != NULL) {
				Stop();
				CurrentTrack = MUSIC_PAUSED;
			}
			break;
	}
}

// @0x432B00
int AmbientSoundClass::Get_Default_Music(bool flag)	// NAME 2 builder [flag 2]
{
	std::hash_map<int, int>::const_iterator it = SectorMusicMap.find(Sector);
	if (it == SectorMusicMap.end()) {
		return flag ? 2 : 1;
	}
	return (*it).second;
}

/*
Reconstruction notes:
The object 0x431E30-0x433CE0 (after w32window.cpp, before ambientsoundmanager.cpp; its SGI hash_map<int, int> and
vector<string> instances follow its functions, to the _Construct 0x433C80 and the <string> initialiser 0x433CB0) holds a music player no code constructs: ambient.ini's tracks, a sector's
DefaultMusic, fades through WWAudio's music volume. It names no file (no assert); the class and file names are
provisional. Update compares WWAudio's +0x14 with the option (read here as Get_Sound_Effects_Volume: the field
after m_MusicVolume).
Compiled with /YX (libdefs.APP_YX_EXTRA, IM1 2026-12-11): the client has __stl_next_prime 0x4334D0 behind the
instances' find_or_insert and ~ArgvClass 0x433CE0 last, the lag of a PCH-creating unit's header inlines; argv.h last
and option.h (vector3.h first) ahead of this unit's header give that; AudibleSound.h ahead of this unit's header puts
__stl_next_prime nine functions late (emitorder.py: 0 of 35 bodies elsewhere).
*/
