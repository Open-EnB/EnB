// Earth & Beyond client (reconstruction): app\Audio\bridgesounds.cpp. Notes at the end of the file.
#include <stdio.h>
#include "bridgesounds.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\ini.h"

// @0x436A60
// the members set in declaration order, m_Race (0x40) last: the client's 0 then sits in ecx beside eax's 0.5
BridgeSoundManagerClass::BridgeSoundManagerClass() :
	AmbientSoundManagerClass(3)
{
	m_FadeOutTime = 500;
	m_DefaultMinDelay = 10.0f;
	m_DefaultMaxDelay = 20.0f;
	m_DefaultMinPan = 0.5f;
	m_DefaultMaxPan = 0.5f;
	m_Race = 0;
	Load_INI();
}

// @0x436AF0
BridgeSoundManagerClass::~BridgeSoundManagerClass()
{
	AmbientSoundManagerClass::Reset();
}

// @0x436B60
void BridgeSoundManagerClass::Reset(int time)
{
	AmbientSoundManagerClass::Reset();
	AmbientSoundManagerClass::Initialize(3);
	Load_INI();
	AmbientSoundManagerClass::Play_Ambient_Sounds(m_Race, m_FadeOutTime, time);
}

// @0x436BA0
void BridgeSoundManagerClass::Play_Sounds(int channel, int time)
{
	AmbientSoundManagerClass::Play_Ambient_Sounds(channel, m_FadeOutTime, time);
}

// @0x436BD0
void BridgeSoundManagerClass::Update(int time)
{
	AmbientSoundManagerClass::Update(time);
}

// @0x436BF0
void BridgeSoundManagerClass::Load_INI()
{
	INIClass ini;
	char filename[128];
	sprintf(filename, "bridgesounds.ini");
	ini.Load(filename);
	if (ini.Is_Loaded()) {
		if (ini.Section_Present("General")) {
			m_FadeOutTime = (int)(ini.Get_Float("General", "FadeOut", 0.5f) * 1000.0f);
			m_DefaultMinDelay = ini.Get_Float("General", "DefaultMinDelay", 10.0f);
			m_DefaultMaxDelay = ini.Get_Float("General", "DefaultMaxDelay", 20.0f);
			m_DefaultMinPan = ini.Get_Float("General", "DefaultMinPan", m_DefaultMinPan);
			m_DefaultMaxPan = ini.Get_Float("General", "DefaultMaxPan", m_DefaultMaxPan);
		}
		Load_Section(&ini, "Terran", 0);
		Load_Section(&ini, "Jenquai", 1);
		Load_Section(&ini, "Progen", 2);
	}
}













































































































































// @0x436DC0
void BridgeSoundManagerClass::Load_Section(INIClass *ini, const char *section, int race)
{
	FAIL_IF(ini == NULL) return;
	if (ini->Section_Present(section)) {
		for (int index = 1; index <= 16; index++) {
			char entry[128];
			char name[128];
			sprintf(entry, "LoopingAmbient%d", index);
			if (ini->Is_Present(section, entry)) {
				ini->Get_String(section, entry, "ERROR", name, sizeof(name));
				Add_Looping_Sound(race, name);
			}
			sprintf(entry, "NonLoopingAmbient%d", index);
			if (ini->Is_Present(section, entry)) {
				ini->Get_String(section, entry, "ERROR", name, sizeof(name));
				sprintf(entry, "MinDelay%d", index);
				int min_delay = (int)(ini->Get_Float(section, entry, m_DefaultMinDelay) * 1000.0f);
				sprintf(entry, "MaxDelay%d", index);
				int max_delay = (int)(ini->Get_Float(section, entry, m_DefaultMaxDelay) * 1000.0f);
				sprintf(entry, "MinPan%d", index);
				float min_pan = ini->Get_Float(section, entry, m_DefaultMinPan);
				sprintf(entry, "MaxPan%d", index);
				float max_pan = ini->Get_Float(section, entry, m_DefaultMaxPan);
				Add_Random_Sound(race, name, min_delay, max_delay, min_pan, max_pan, false);
			}
		}
	}
}

// @0x437070
void BridgeSoundManagerClass::Unknown_437070()
{
	Stop_Sounds(m_FadeOutTime);
}

/*
Reconstruction notes:
bridgesounds.cpp holds BridgeSoundManagerClass (derived from AmbientSoundManagerClass)
which loads bridgesounds.ini for bridge ambient audio loops and delays.
Confirmed object boundary 0x436A60-0x4370A0. 0x437070 is the base's Stop_Sounds with m_FadeOutTime (bridge_int.cpp's 0x53BBC0 calls it).
*/
