// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown (PROVISIONAL: app\Client\sound_manager.h beside sound_manager.cpp, D137)
**
**	SoundManagerClass: sound_manager.cpp's per-channel sounds (0x340 bytes; WinMain 0x526DE0 makes it
**	into 0xBE82A4). NUM_CHANNELS from the asserts 'channel >= NUM_CHANNELS' (0x75AE30, 0x75B0D0) and the
**	constructor's 16-element arrays.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef SOUND_MANAGER_H  // NAME 2 builder [sound_manager.h]: beside the client's sound_manager.cpp
#define SOUND_MANAGER_H

#include <queue>

class AudibleSoundClass;
class SoundManagerClass;
extern SoundManagerClass *TheSoundManager;	// 0xBE82A4 (sound_manager.cpp)  // NAME 3 agree qwen+sonnet; was SoundManager: what it holds

#define NUM_CHANNELS	16	// the asserts' name; the constructor's array counts

// A queued sound (4 bytes, new'd by 0x75AE30): its name, nstrdup'd
class SoundInfoClass  // NAME 5 thunk confirmed: contained-type search (IM8 ccs.py), 6 of 6 slots as a class (dictionary, 1.8e6 names), 7e-11 expected false; was SoundManagerQueueEntryStruct
{ public:
	SoundInfoClass(const char *name);									// 0x75AAB0 (uncalled; inlined in 0x75AE30)  // NAME 2 builder [name 2]
	~SoundInfoClass();												// 0x75AAE0 (uncalled; inlined in 0x75AC50 / 0x75AB70)  // NAME 2 builder

	char *Name;																		// +0x00  // NAME 2: what 0x75AE30 stores (nstrdup of its name)
};

class SoundManagerClass	// NAME 2 d24: class-from-file (D24) for app\client\sound_manager.cpp
{
public:
	SoundManagerClass();															// 0x75AB10
	~SoundManagerClass();															// 0x75AC50
	static SoundManagerClass *Get_Instance() { return(TheSoundManager); }			// (inline at every member call but sclient.cpp's: 0x583DC0's budget shows the call)  // NAME 2 builder: option.h's and tutorial_manager.h's name	// device (D302): budget-other, holds 0x583DC0 0x584F90 (G1 2026-12-13: TheSoundManager read directly in 0x583DC0 res 55)
	void Unknown_75AE30(const char *name, int channel);								// 0x75AE30 (queued on the channel)  // NAME 3 agree qwen+sonnet [channel, name 1 neutral]: the assert's channel
	void Unknown_75B0D0(const char *name, int channel);								// 0x75B0D0 (the channel's sound stopped, name played)  // NAME 3 agree qwen+sonnet [channel, name 1 neutral]: the assert's channel
	void Unknown_75B170(int channel);												// 0x75B170  // NAME 3 agree qwen+sonnet [channel]: neutral
	void Stop_Sound(int channel);												// 0x75B2B0  // NAME 5 thunk probable [channel 2] ; was Unknown_75B2B0
	void Unknown_75B320();															// 0x75B320

	std::queue<SoundInfoClass *> Queues[NUM_CHANNELS];				// +0x000 (0x30 bytes each; 0x75AB50 / 0x75AB70: queue's closure and implicit destructor)  // NAME 2 builder: what they hold
	AudibleSoundClass *Sounds[NUM_CHANNELS];										// +0x300 (Play_2D_Sound's, 0x75B0D0)  // NAME 2: what they hold
};

#endif //SOUND_MANAGER_H
