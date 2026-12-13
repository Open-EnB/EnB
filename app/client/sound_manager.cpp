// Earth & Beyond client (reconstruction): app\Client\sound_manager.cpp (__FILE__ 0xB9AE38). Notes at the end of the file.
#include <string.h>
#include "sound_manager.h"
#include "..\audio\soundlib.h"
#include "..\..\wwaudio\AudibleSound.h"
#include "..\..\wwlib\nstrdup.h"
#include "..\shared\g_assert.h"

// 0x75AAB0
SoundManagerQueueEntryStruct::SoundManagerQueueEntryStruct(const char *name) :
	Name(nstrdup(name))
{
}

// @0x75AAE0
SoundManagerQueueEntryStruct::~SoundManagerQueueEntryStruct()
{
	if (Name) {
		delete [] Name;
		Name = NULL;
	}
}

// 0x75AB10
SoundManagerClass::SoundManagerClass()
{
	for (int i = 0; i < NUM_CHANNELS; i++) {
		Sounds[i] = NULL;
	}
}

// 0x75AC50
SoundManagerClass::~SoundManagerClass()
{
	for (int i = 0; i < NUM_CHANNELS; i++) {
		if (Sounds[i]) {
			Sounds[i]->Stop(true);
			Sounds[i]->Release_Ref(); Sounds[i] = NULL;
		}
		while (!Queues[i].empty()) {
			delete Queues[i].front();
			Queues[i].pop();
		}
	}
}











// 0x75AE30
void SoundManagerClass::Unknown_75AE30(const char *name, int channel)
{
	FAIL_IF(channel >= NUM_CHANNELS) return;
	Queues[channel].push(new SoundManagerQueueEntryStruct(name));
}




// 0x75B0D0
void SoundManagerClass::Unknown_75B0D0(const char *name, int channel)
{
	FAIL_IF(channel >= NUM_CHANNELS) return;
	if (Sounds[channel]) {
		Sounds[channel]->Stop(true);
		Sounds[channel]->Release_Ref(); Sounds[channel] = NULL;
	}
	Sounds[channel] = SoundLibrary::Play_2D_Sound(name, 1);
}

// 0x75B170
void SoundManagerClass::Unknown_75B170(int channel)
{
	while (!Queues[channel].empty()) {
		delete Queues[channel].front();
		Queues[channel].pop();
	}
}

// 0x75B2B0
void SoundManagerClass::Stop_Sound(int channel)  // NAME 5 thunk probable [channel 2]
{
	if (Sounds[channel]) {
		Sounds[channel]->Stop(true);
		Sounds[channel]->Release_Ref(); Sounds[channel] = NULL;
	}
}

// 0x75B320
void SoundManagerClass::Unknown_75B320()
{
	for (int i = 0; i < NUM_CHANNELS; i++) {
		if (Sounds[i] && !Sounds[i]->Is_Playing()) {
			Sounds[i]->Release_Ref(); Sounds[i] = NULL;
		}
		if (Sounds[i] == NULL && !Queues[i].empty()) {
			SoundManagerQueueEntryStruct *entry = Queues[i].front();
			Sounds[i] = SoundLibrary::Play_2D_Sound(entry->Name, 1);
			delete entry;
			Queues[i].pop();
		}
	}
}

/*
**	Reconstruction notes
**
**	client.exe: SoundManagerClass 0x75AB10-0x75B460 (its deque instances after it). The constructor runs
**	the eh vector constructor over Queues (0x75AB50 / 0x75AB70: std::queue's) and zeroes Sounds; the
**	destructor stops and releases each channel's sound and deletes its queued entries.
**	All seven byte-exact (appfile.py match): 0x75AB10, 0x75AC50, 0x75AE30, 0x75B0D0, 0x75B170 (the channel's
**	queue emptied), 0x75B2B0 (the channel's sound stopped), 0x75B320 (finished sounds released, the next
**	queued one played; AudibleSoundClass vtable +0xC4 is Is_Playing). File placement from the asserts'
**	__FILE__ (0xB9AE38); the header beside it is PROVISIONAL (D137). The other files' local declarations
**	(main_client.cpp, sclient.cpp, cpacket.cpp, ui_cpit.cpp: char Unknown00[0x340]) are left as they are.
**	The object starts with the queued entry's constructor 0x75AAB0 and destructor 0x75AAE0: out of line and
**	uncalled (soptions.cpp ends at 0x75AAB0), inlined in 0x75AE30 and 0x75AC50 / 0x75AB70.
**	Queues are std::queue: queue's implicit destructor 0x75AB70 follows its first user (the constructor's eh
**	vector constructor, after the closure 0x75AB50), where deque's own destructor, a template member, came with
**	the instances; the closure calls queue(const allocator &) 0x75B4B0 out of line (closure -> queue -> deque),
**	which an earlier deque form needed #pragma inline_depth(0) around 0x75AB10 for.
*/

// The sound manager WinMain makes (.bss 0xBE82A4, before enbdazzle.cpp's 0xBE82A8)
SoundManagerClass *TheSoundManager;  // NAME 3 agree qwen+sonnet; was SoundManager: what it holds
