// Earth & Beyond client (reconstruction): app\audio\sound_ini.h, the sound code's INI file class (its own vtable
// 0xAE7500, destructor only). One definition, the copy soundlib.cpp and surfacetypes.cpp each held (audit 2026-11-29,
// item #2).
#ifndef SOUND_INI_H  // NAME 2 builder [sound_ini.h]: named after its class, the sound code's INI file
#define SOUND_INI_H

#include "..\..\wwlib\ini.h"

class FileClass;

class SoundINIClass : public INIClass		// NAME 3 agree qwen+sonnet: an INIClass with its own vtable 0xAE7500 (destructor only)
{
public:
	SoundINIClass(FileClass &file) : INIClass(file) {}	// NAME 2 builder [file, SoundINIClass 2 builder]: INIClass's
};

#endif // SOUND_INI_H
