// Earth & Beyond client (reconstruction): app\client\unknown_fontsound.cpp (PROVISIONAL name). Notes at the end of the file.
#include <windows.h>
#include <mmsystem.h>
#include "unknown_fontsound.h"
#include "fontdatabase.h"
#include "..\..\wwaudio\WWAudio.h"
#include "..\..\wwaudio\AudibleSound.h"
#include <string.h>

Unknown_6BCFB0Class::Unknown_6BCFB0Class(void)
{
	Clear();	// inlined away on the empty vector; it leaves the client's EH frame without state stores (FuncInfo 0xB40210)
}

// Clear's loop as `while (--index >= 0)` (the client's dec / js), then the member's destructor (0x6BD060)
//
Unknown_6BCFB0Class::~Unknown_6BCFB0Class(void)
{
	int index = Sounds.Count();
	while (--index >= 0) {
		Remove_Sound(Sounds[index]);
	}
	Sounds.Reset_Active();
}

void Unknown_6BCFB0Class::Clear(void)
{
	for (int index = Sounds.Count() - 1; index >= 0; index--) {
		Remove_Sound(Sounds[index]);
	}
	Sounds.Reset_Active();
}

// The ini entry by value (FontSys's callers copy-construct a FontSoundStruct into the argument area, FN1); with the
// struct the Duration store and the Add branch fall where the client's do
void Unknown_6BCFB0Class::Play(FontSoundStruct entry)	// NAME 3 agree qwen+sonnet [entry]: what it holds
{
	if (strlen(entry.ID) != 0) {
		PlayingSoundStruct * sound = new PlayingSoundStruct;
		if (sound != NULL) {
			sound->Sound = WWAudioClass::Get_Instance()->Create_Sound_Effect(entry.ID);
			if (sound->Sound != NULL) {
				sound->Sound->Set_Priority(0.5f);
				sound->Sound->Set_Loop_Count(1);
				sound->Sound->Set_Volume(entry.Vol);
				sound->Sound->Play();
				sound->Duration = entry.Dur * 1000.0f;
				if (entry.Dur < 0.0f) {
					sound->Sound->Release_Ref();
					sound->Sound = NULL;
				} else {
					Sounds.Add(sound);
					sound->Time = timeGetTime();
					return;
				}
			}
			delete sound;
		}
	}
}

void Unknown_6BCFB0Class::Update(void)
{
	for (int index = Sounds.Count() - 1; index >= 0; index--) {
		PlayingSoundStruct * sound = Sounds[index];
		if (sound != NULL) {
			unsigned long now = timeGetTime();
			int elapsed = now - sound->Time;
			sound->Time = now;
			if (sound->Duration < 60000) {
				sound->Duration -= elapsed;
			}
			if (sound->Duration < 0) {
				Remove_Sound(sound);
			}
		}
	}
}

void Unknown_6BCFB0Class::Remove_Sound(PlayingSoundStruct * sound)
{
	if (sound != NULL) {
		if (sound->Sound != NULL) {
			sound->Sound->Stop();
			sound->Sound->Release_Ref();
			sound->Sound = NULL;
		}
		Sounds.Delete(sound);
		delete sound;
	}
}

/*
**	Reconstruction notes (unknown_fontsound.cpp)
**
**	The client's object 0x6BCFB0-0x6BDA3F between font32bit.cpp (asserts up to 0x6BCDE0, its inline members to
**	0x6BCFA0) and fontdatabase.cpp (0x6BDA40); no __FILE__, so the file name is provisional (FNT1). The
**	members, then DynamicVectorClass<PlayingSoundStruct *> / VectorClass<PlayingSoundStruct *>'s instances
**	0x6BD5F0-0x6BD9E0 (vtables 0xAFEA18 / 0xAFEA34) and the <string> guard 0x6BDA10.
*/

// FontSys's sounds WinMain makes (.bss 0xBE67B4, before fontdatabase.cpp's 0xBE67B8)
Unknown_6BCFB0Class *TheFontSoundManager;  // NAME 3 agree qwen+sonnet; was Unknown_BE67B4: neutral (D10)
