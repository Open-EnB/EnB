// Earth & Beyond client (reconstruction): app\client\unknown_82f180.cpp (PROVISIONAL name, D137; 0x82F180-0x82F1F3). Notes at the end.
#include <string.h>
#include "unknown_82ecb0.h"
#include <hash_map.h>	// its __stl_prime_list copy, the client's 0xB08974 or 0xB089FC beside chartemplate's (owner among unknown_82ecb0 / unknown_82f180 / chat_defs / circbuff: interim, D137)
// 0xBA89C8: attenuation type names for String_To_Value / Value_To_String
static const char *LightAttenuationTypeNames[] = {	// NAME 3 agree qwen+sonnet; was Unknown_BA89C8: neutral (D10)
	"None", "3DSMAX", "OpenGLSimple", "OpenGLFull", NULL
};

// 0x82F180
bool String_To_Value(const char *text, WW3DLightAttenuationType *value)	// NAME 2 builder [text 2, value 2]: the converter family (strconv_lib.h)
{
	for (int i = 0; i < 4; i++) {	// NAME 2 builder
		if (stricmp(text, LightAttenuationTypeNames[i]) == 0) {
			*value = (WW3DLightAttenuationType)i;
			return true;
		}
	}
	return false;
}

// 0x82F1D0
char *Value_To_String(char *buf, int size, WW3DLightAttenuationType value)	// NAME 2 builder [buf 2, size 2, value 2]: the converter family (strconv_lib.h)
{
	strncpy(buf, LightAttenuationTypeNames[value], size);
	return buf;
}

/*
**	Reconstruction notes (unknown_82f180.cpp)
**
**	String_To_Value / Value_To_String for WW3DLightAttenuationType (unknown_82ecb0.h) and their name table. An object of
**	their own by the client's .data: the table (0xBA89C8) follows the literals "TextureWrap" / "File" / "default.tga"
**	(0xBA89A0..0xBA89B8) of unknown_82ecb0.obj, so it is not that object's plain .data.
*/
