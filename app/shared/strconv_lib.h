// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\strconv_lib.h (name assumed from strconv_lib.cpp)
**
**	Value <-> text conversions for the key/value pairs (kv_pair.h). The client's are in two objects:
**	one without an assert or __FILE__ (unknown_strconv.cpp, interim: 0x4A30A0-0x4A3640, one pair per
**	type: bool "true"/"false", parsing true/on/yes/1 and false/off/no/0; float and double "%f" / atof;
**	char, unsigned char, int, short, long, unsigned long, unsigned int through sprintf / sscanf;
**	std::string) and strconv_lib.cpp's (0x4A3750-0x4A3AB0: Vector3, Matrix3D, __int64).
**	Only the ones the key/value pairs share are declared here; the others where they are used (a new
**	declaration here moves aux_roots.cpp's SYMBOL_PAD window, workflow.md 3.3). The names are
**	guesses (D10).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __STRCONV_LIB_H  // NAME 2 d24 [strconv_lib.h]: header name assumed from the client's strconv_lib.cpp (D57)
#define __STRCONV_LIB_H

char *Value_To_String(char *buf, int size, bool value);					// 0x4A30A0 ("true" / "false")  // NAME 2: describes what it does
bool String_To_Value(const char *text, bool *value);						// 0x4A30F0 (true/on/yes/1, false/off/no/0)
char *Value_To_String(char *buf, int size, int value);					// 0x4A3410 ("%d")
bool String_To_Value(const char *text, int *value);						// 0x4A3440 (sscanf "%d")
char *Value_To_String(char *buf, int size, float value);					// 0x4A3200 ("%f")  // NAME 2: describes what it does
bool String_To_Value(const char *text, float *value);						// 0x4A3240 (atof)  // NAME 2: describes what it does
char *Value_To_String(char *buf, int size, unsigned int value);			// 0x4A3590 ("%u")
bool String_To_Value(const char *text, unsigned int *value);			// 0x4A35C0 (sscanf "%u")

// Vector3's reader (sscanf "%f,%f,%f"), which the effect and relationship tables call
class Vector3;
bool String_To_Value(const char *text, Vector3 *value);					// 0x4A3810  // NAME 2 [text 2 builder, value 2 builder]: as the pairs'

// The money pair's are MoneyClass's own (money.cpp: 0x4F0AB0, 0x4F0BE0, 0x4F0640, called from the pair
// 0x4A7600-0x4A7670 with the value pushed: 0x4F0BE0 takes the address of its stack argument as this)
class MoneyClass;
const char *Type_Name(MoneyClass);  // NAME 2: describes what it does
char *Value_To_String(char *buf, int size, MoneyClass value);
bool String_To_Value(const char *text, MoneyClass *value);

// The pairs' type names (KVPairTemplateClass<T>::Get_Type_Name: float 0x448580, unsigned int 0x4A8830)
inline const char *Type_Name(int *) { return "int"; }
inline const char *Type_Name(bool *) { return "bool"; }
inline const char *Type_Name(float *) { return "float"; }
inline const char *Type_Name(unsigned int *) { return "unsigned int"; }

#endif //__STRCONV_LIB_H
