#include <string.h>
#include "rs_sound.h"
#include "..\audio\soundlib.h"
#include "..\..\wwaudio\Sound3D.h"

RenderStateSoundClass::RenderStateSoundClass(const RenderStateListClass *list, int id, int link_id, unsigned int flags, const char *sound, int message) :
	RenderStateMessageClass(list, id, link_id, flags, message),
	SoundName(NULL),
	Sound(NULL),
	Unknown38(false)
{
	Flags |= 0x8000;
	if (sound != NULL) {
		SoundName = new char[strlen(sound) + 1];
		strcpy(SoundName, sound);
	}
}

RenderStateSoundClass::RenderStateSoundClass(const RenderStateListClass *list, const RenderStateSoundClass &source) :
	RenderStateMessageClass(list, source),
	SoundName(NULL),
	Sound(NULL),
	Unknown38(false)
{
	const char *sound = source.SoundName;	// NAME 3 agree qwen+sonnet
	if (sound != NULL) {
		SoundName = new char[strlen(sound) + 1];
		strcpy(SoundName, sound);
	}
}

RenderStateClass *RenderStateSoundClass::Clone(const RenderStateListClass *list) const
{
	return(new RenderStateSoundClass(list, *this));
}

RenderStateSoundClass::~RenderStateSoundClass()
{
	Unknown_45FA30();
	Release_Data();
	if (SoundName != NULL) {
		delete [] SoundName;
		SoundName = NULL;
	}
}

void RenderStateSoundClass::Set_Render_State(RenderStateTrackerClass *owner)
{
	Unknown_457E10();
	Unknown_45FB40();
	owner->Unknown_1D4(this, Message, Sound);
}

void RenderStateSoundClass::Reset_Render_State(RenderStateTrackerClass *owner)
{
	if (!Test_Flag(3)) {
		Unknown_45FA30();
		RenderStateClass::Reset_Render_State(owner);
	}
}

void RenderStateSoundClass::Set_Sound(const char *sound)
{
	Unknown_45FA30();
	if (SoundName != NULL) {
		delete [] SoundName;
		SoundName = NULL;
	}
	if (sound != NULL) {
		SoundName = new char[strlen(sound) + 1];
		strcpy(SoundName, sound);
		Unknown_45FB40();
	}
}

void RenderStateSoundClass::Set_Sound_Name(const char *sound)
{
	Unknown_45FA30();
	if (SoundName != NULL) {
		delete [] SoundName;
		SoundName = NULL;
	}
	if (sound != NULL) {
		SoundName = new char[strlen(sound) + 1];
		strcpy(SoundName, sound);
	}
}

void RenderStateSoundClass::Unknown_45FA30()
{
	if (Sound != NULL) {
		if (!Test_Flag(17)) {
			Sound->Stop(true);
			Sound->Remove_From_Scene();
		}
		Sound->Release_Ref();
		Sound = NULL;
	}
}

void RenderStateSoundClass::Release_Data()
{
	Unknown_45FA30();
}

bool RenderStateSoundClass::Unknown_10()
{
	Unknown_45FB40();
	return(Sound != NULL);
}

void RenderStateSoundClass::Unknown_45FB40()
{
	if (Sound == NULL) {
		if (Test_Flag(15)) {
			return;
		}
		Matrix3D tm(true);
		Sound = SoundLibrary::Play_3D_Sound(SoundName, tm, 0, 1.0f);
		if (Sound != NULL) {
			if (Test_Flag(18)) {
				Sound->Set_Loop_Count(1);
			} else {
				Sound->Set_Loop_Count(Test_Flag(3));
			}
		}
	} else {
		Sound->Seek(0);
	}
	Unknown38 = false;
}

void RenderStateSoundClass::Unknown_30(RenderStateTrackerClass *owner, float seconds)
{
	if (Sound != NULL) {
		if (!Unknown38) {
			Sound->Set_Transform(owner->Get_Transform());
			Sound->Add_To_Scene(true);
			Unknown38 = true;
		}
		if (!Sound->Is_Playing()) {
			if (Test_Flag(3)) {
				Flags |= 5;
				Unknown_4584B0(owner, 0, Link);
				Unknown_45FA30();
			} else {
				Delete_Render_State();
			}
		} else if (!Test_Flag(14)) {
			Sound->Set_Transform(owner->Get_Transform());
		}
	}
}


/*
** rs_sound.cpp: reconstruction notes
**
** The client's window 0x45F390-0x45FD9F, between rs_robj.cpp (ends 0x45F343) and rs_track.cpp (starts
** 0x45FDA0, RenderStateTrackerClass's constructor): the 'sound' render state, vtable 0xAE821C (slots +0x00 0x45F4A0,
** +0x04 0x45F5B0, +0x0C 0x45FAA0, +0x10 0x45FB10, +0x14 0x45F7D0, +0x18 0x45F810, +0x30 0x45FC50; +0x08 and
** the rest are RenderStateClass's). It derives from the message state (unknown_45d840.cpp: its constructors
** 0x45D840 / 0x45D8C0, its destructor 0x45D990) and hands RenderStateTrackerClass::Unknown_1D4 itself, the message and
** the sound when activated. No assert, no __FILE__ string: the directory is known (app\shared, between two
** of its files), the name is neutral (D10, D137); the alphabetical link order of app\shared puts it between
** rs_robj.cpp and rs_track.cpp (rs_sound.cpp would fit, unconfirmed). 0x45FA30 has no caller: inlined
** everywhere, emitted out of line.
*/
