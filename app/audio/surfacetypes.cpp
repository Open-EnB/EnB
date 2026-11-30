// Earth & Beyond client (reconstruction): app\Audio\surfacetypes.cpp. Notes at the end of the file.
#include <string.h>
#include "surfacetypes.h"
#include "soundlib.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\inisup.h"
#include "..\..\wwlib\ffactory.h"
#include "..\..\wwlib\nstrdup.h"
#include "..\..\ww3d2\w3d_file.h"
#include "..\..\wwmath\matrix3d.h"

class SoundINIClass : public INIClass		// NAME 3 agree qwen+sonnet: an INIClass with its own vtable 0xAE7500 (destructor only)
{
public:
	SoundINIClass(FileClass &file) : INIClass(file) {}
};

static char *SoundWalking[SURFACE_TYPE_MAX];	// 0xBDAC84  // NAME 2: what it holds
static char *SoundRunning[SURFACE_TYPE_MAX];	// 0xBDAD04  // NAME 2: what it holds

// @0x442650
void Unknown_442650()							// NAME 1 [Unknown_442650]: 0x442650, surfacetypes.cpp's loader
{
	memset(SoundRunning, 0, sizeof(SoundRunning));
	memset(SoundWalking, 0, sizeof(SoundWalking));

	file_auto_ptr file(_TheFileFactory, "footsteps.ini");
	INIClass *ini = new SoundINIClass(*file);
	int surfacetype = 0;































	for (INISection *section = ini->Get_Section_List().First_Valid(); section != NULL; section = section->Next_Valid(), surfacetype++) {
		const char *name = section->Section;
		if (name[0] != 0) {
			G_ASSERT(surfacetype < SURFACE_TYPE_MAX);
			char buffer[128];
			ini->Get_String(name, "SoundWalking", "", buffer, sizeof(buffer));
			if (buffer[0] != 0) {
				SoundWalking[surfacetype] = nstrdup(buffer);
			}
			ini->Get_String(name, "SoundRunning", "", buffer, sizeof(buffer));
			if (buffer[0] != 0) {
				SoundRunning[surfacetype] = nstrdup(buffer);
			}
		}



	}
	G_ASSERT(surfacetype == SURFACE_TYPE_MAX);
	delete ini;
}


// @0x442870
void Unknown_442870()							// NAME 1 [Unknown_442870]: 0x442870, surfacetypes.cpp's release
{
	for (int i = 0; i < SURFACE_TYPE_MAX; i++) {
		if (SoundRunning[i] != NULL) {
			delete [] SoundRunning[i];
			SoundRunning[i] = NULL;
		}
		if (SoundWalking[i] != NULL) {
			delete [] SoundWalking[i];
			SoundWalking[i] = NULL;
		}
	}
}


// @0x4428E0
void Play_Running_Sound(int surfacetype, const Matrix3D &tm)	// NAME 3 agree qwen+sonnet; was Unknown_4428E0: 0x4428E0
{
	if (surfacetype < 0 || surfacetype >= SURFACE_TYPE_MAX) {
		surfacetype = 0;
	}
	if (SoundRunning[surfacetype] == NULL) {
		surfacetype = 0;
	}
	if (SoundRunning[surfacetype] != NULL) {
		SoundLibrary::Play_3D_Sound(SoundRunning[surfacetype], tm, 2, 1.0f);
	}
}


// @0x442930
void Play_Walking_Sound(int surfacetype, const Matrix3D &tm)	// NAME 3 agree qwen+sonnet; was Unknown_442930: 0x442930
{
	if (surfacetype < 0 || surfacetype >= SURFACE_TYPE_MAX) {
		surfacetype = 0;
	}
	if (SoundWalking[surfacetype] == NULL) {
		surfacetype = 0;
	}
	if (SoundWalking[surfacetype] != NULL) {
		SoundLibrary::Play_3D_Sound(SoundWalking[surfacetype], tm, 2, 1.0f);
	}
}


// @0x442980
bool Unknown_442980(char **table, int &surfacetype)	// NAME 1 [Unknown_442980, table]: neutral (D10); 0x442980, no callers
{
	if (surfacetype < 0 || surfacetype >= SURFACE_TYPE_MAX) {
		surfacetype = 0;
	}
	if (table[surfacetype] == NULL) {
		surfacetype = 0;
	}
	return table[surfacetype] ? true : false;
}

/*
**	Reconstruction notes:
**	surfacetypes.cpp (0x442650-0x4429B0, its initialiser 0x4429D0) loads surface walking/running footstep sound effects
**	from footsteps.ini into two 32-entry tables indexed by surface type (SURFACE_TYPE_MAX = 32).
**	Asserts on lines 65 and 80 confirm the client file name e:\build\beta\G\app\Audio\surfacetypes.cpp.
**	0x442980 (no callers, nothing reads it) checks a surface type against a table passed in, the
**	same test 0x4428E0 / 0x442930 make: it lies between 0x442930 and this object's initialiser
**	0x4429D0, so it is this file's.
*/
