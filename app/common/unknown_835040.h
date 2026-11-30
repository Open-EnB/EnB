// Earth & Beyond client (reconstruction): app\common\unknown_835040.h, the effect usage flags type of
// unknown_835040.cpp (PROVISIONAL file name, D137: named after the .cpp, whose name is provisional). One
// declaration of the type and its converters (audit 2026-11-29, item #2; aux_roots_types.h held a copy).
#ifndef UNKNOWN_835040_H  // NAME 1 [unknown_835040.h]: named after unknown_835040.cpp, whose name is provisional
#define UNKNOWN_835040_H

// NAME 5: the client's Get_Type_Name string 'EffectGeneratorUsageBF' (KVPair vtable 0xB0194C, 0x707BA0, Type_Name 0x835370), leaf vtable 0xB01844
enum EffectGeneratorUsageBF { UNKNOWN_B01844_0 };	// vtable 0xB01844, 4 bytes  // NAME 5 string [UNKNOWN_B01844_0 1 neutral]: the client's Get_Type_Name string; the constant is a filler (no value name in the client)
const char *Type_Name(EffectGeneratorUsageBF value);	// 0x835370 ('EffectGeneratorUsageBF')  // NAME 2 builder [value 1 neutral]: as strconv_lib.h's overloads
bool String_To_Value(const char *text, EffectGeneratorUsageBF *value);	// 0x835390  // NAME 2 builder [text 2 builder, value 1 neutral]: as strconv_lib.h's overloads
char *Value_To_String(char *buf, int size, EffectGeneratorUsageBF value);	// 0x835590  // NAME 2 builder [buf 2 builder, size 2 builder, value 1 neutral]: as strconv_lib.h's overloads

#endif // UNKNOWN_835040_H
