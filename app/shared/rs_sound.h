#if defined(_MSC_VER)
#pragma once
#endif

#ifndef RS_SOUND_H
#define RS_SOUND_H

#include "rs_track.h"

class Sound3DClass;

// The 'sound' render state (vtable 0xAE821C, 0x3C bytes; rs.ini TYPE 'sound'): a message state that plays
// a 3D sound by name while it is active, moved along with the owner's transform; flag 3 keeps it looping.
class RenderStateSoundClass : public RenderStateMessageClass  // NAME 5 thunk confirmed
{
public:
	RenderStateSoundClass(const RenderStateListClass *list, int id, int link_id, unsigned int flags, const char *sound, int message);	// 0x45F390  // NAME 5 thunk [sound 3 agree]: thunk order confirmed, binary.md 5.11
	RenderStateSoundClass(const RenderStateListClass *list, const RenderStateSoundClass &source);	// 0x45F4D0  // NAME 5 thunk confirmed [list 2, source 2]
	virtual ~RenderStateSoundClass();									// 0x45F6C0 (deleting 0x45F4A0)
	virtual RenderStateClass *Clone(const RenderStateListClass *list) const;	// +0x04 0x45F5B0	// NAME 5 thunk confirmed [list 2]; was Unknown_04
	virtual void Release_Data();										// +0x0C 0x45FAA0 (stops the sound)	// NAME 5 thunk confirmed; was Unknown_0C
	virtual bool Unknown_10();										// +0x10 0x45FB10 (starts it: true when it plays)
	virtual void Set_Render_State(RenderStateTrackerClass *owner);					// +0x14 0x45F7D0	// NAME 5 thunk confirmed [owner 2]; was Unknown_14
	virtual void Reset_Render_State(RenderStateTrackerClass *owner);					// +0x18 0x45F810	// NAME 5 thunk confirmed [owner 2]; was Unknown_18
	virtual void Unknown_30(RenderStateTrackerClass *owner, float seconds);	// +0x30 0x45FC50	// NAME 1 neutral [owner 2, seconds 2]
	void Set_Sound(const char *sound);							// 0x45F890 (a new sound name, started)	// NAME 5 thunk probable [sound 3 agree]; was Unknown_45F890
	protected: void Set_Sound_Name(const char *sound); public:							// 0x45F960 (a new sound name)  // NAME 5 thunk probable [sound 3 agree]: protected on order; was Unknown_45F960
	void Unknown_45FA30();											// 0x45FA30 (stops and releases the sound)  // NAME 1: neutral (D10)
	void Unknown_45FB40();											// 0x45FB40 (plays it from the start)  // NAME 1: neutral (D10)

	char *SoundName;												// +0x30  // NAME 3 agree qwen+sonnet: rs.ini's SOUND
	Sound3DClass *Sound;											// +0x34  // NAME 3 agree qwen+sonnet: Play_3D_Sound's
	bool Unknown38;													// +0x38 (in the scene)  // NAME 1: neutral (D10)
};

#endif
