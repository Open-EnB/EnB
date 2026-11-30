#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __BRIDGESOUNDS_H  // NAME 2: bridgesounds.cpp is the client's; header name assumed
#define __BRIDGESOUNDS_H

#include "ambientsoundmanager.h"

class INIClass;

class BridgeSoundManagerClass : public AmbientSoundManagerClass  // NAME 2 d24: class-from-file (D24) for audio/bridgesounds.cpp (P-L18-2)
{
public:
	BridgeSoundManagerClass();
	~BridgeSoundManagerClass();
	void Reset(int time);
	void Play_Sounds(int channel, int time);  // NAME 2: function name assumed
	void Update(int time);  // 0x436BD0: the base's Update 0x435AE0  // NAME 2: what it does
	void Unknown_437070();  // 0x437070: AmbientSoundManagerClass's 0x435FA0 with m_FadeOutTime (bridge_int.cpp: the bridge left its scene)
	void Load_INI();  // NAME 2: function name assumed
	void Load_Section(INIClass *ini, const char *section, int race);  // NAME 3 agree qwen+sonnet: function name assumed

	int m_FadeOutTime;     // 0x2c  // NAME 3 agree qwen+sonnet; was m_fade_out: from bridgesounds.ini "FadeOut"
	float m_DefaultMinDelay;  // 0x30  // NAME 3 agree qwen+sonnet; was m_min_delay: from bridgesounds.ini "DefaultMinDelay"
	float m_DefaultMaxDelay;  // 0x34  // NAME 3 agree qwen+sonnet; was m_max_delay: from bridgesounds.ini "DefaultMaxDelay"
	float m_DefaultMinPan;    // 0x38  // NAME 3 agree qwen+sonnet; was m_min_pan: from bridgesounds.ini "DefaultMinPan"
	float m_DefaultMaxPan;    // 0x3c  // NAME 3 agree qwen+sonnet; was m_max_pan: from bridgesounds.ini "DefaultMaxPan"
	int m_Race;      // 0x40  // NAME 3 agree qwen+sonnet; was m_channel: race / sound channel index
};

#endif // __BRIDGESOUNDS_H
