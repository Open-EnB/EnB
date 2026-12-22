// Earth & Beyond client (reconstruction): app\common\unknown_831cf0.cpp (PROVISIONAL name, D137). Notes at the end.
#include "color_common.h"
#include "ini.h"
#include <string>	// the client object ends with <string>'s guard 0x831E60 (CRT entry 756)

int Validate_Decal_Index(int index, bool special)	// NAME 3 agree qwen+sonnet [index 1, special 1]; was Unknown_831CF0
{
	static bool first = true;		// 0xBA9410  // NAME 3 agree qwen+sonnet: neutral (D10)
	static int textures = 0;			// 0xBF328C: decal_textures.ini's sections  // NAME 1: neutral (D10)
	static int secret = 0;				// 0xBF3290: secret_decal_textures.ini's sections  // NAME 1: neutral (D10)
	static int swatches = 0;			// 0xBF3294: decal_swatches.ini's sections  // NAME 1: neutral (D10)
	if (first) {
		INIClass textures_ini("decal_textures.ini");		// NAME 3 agree qwen+sonnet: neutral (D10)
		INIClass swatches_ini("decal_swatches.ini");		// NAME 3 agree qwen+sonnet: neutral (D10)
		INIClass secret_ini("secret_decal_textures.ini");	// NAME 3 agree qwen+sonnet: neutral (D10)
		textures = textures_ini.Section_Count();
		swatches = swatches_ini.Section_Count();
		secret = secret_ini.Section_Count();
		first = false;
	}
	if (special) {
		if (index < 0 && index >= -swatches) {
			return(index);
		}
		if (index >= 1000 && index < secret + 1000) {
			return(index);
		}
	}
	if (index >= 0 && index < textures) {
		return(index);
	}
	return(0x7FFFFFF);
}

/*
**	Notes.
**	0x831CF0-0x831E7F: an object of its own by the client's .data: Validate_Decal_Index's flag (0xBA9410) follows
**	color_common.obj's literals (its __FILE__ 0xBA93DC), so it is not that object's plain .data. Its ini file names
**	are literals of earlier objects.
*/
