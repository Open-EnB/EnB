// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\strconv_lib.h (name assumed from strconv_lib.cpp)
**
**	Value <-> text conversions for the key/value pairs (kv_pair.h). The client's are in two objects:
**	one without an assert or __FILE__ (unknown_strconv.cpp, interim: 0x4A30A0-0x4A3640, one pair per
**	type: bool "true"/"false", parsing true/on/yes/1 and false/off/no/0; float and double "%f" / atof;
**	char, unsigned char, int, short, long, unsigned long, unsigned int through sprintf / sscanf;
**	std::string) and strconv_lib.cpp's (0x4A3750-0x4A3B10: Vector3, Matrix3D, __int64, unsigned __int64).
**	The overload set is declared here in the order of the definitions in the two objects (the client's
**	address order; run 2026-12-06 H1, which moved the long / __int64 ones from unknown_packetdata.h's
**	retired UNKNOWN_PACKETDATA_BODIES guard), all but the std::string pair: this header does not include
**	<string> (the client's strconv_lib.obj has no <string> initializer, the guarded ctype<unsigned short>::id
**	atexit every object including it ends with, e.g. unknown_strconv.cpp's 0x4A3720). The names are
**	guesses (D10).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __STRCONV_LIB_H  // NAME 2 d24 [strconv_lib.h]: header name assumed from the client's strconv_lib.cpp (D57)
#define __STRCONV_LIB_H

// unknown_strconv.cpp's (0x4A30A0-0x4A3640; its std::string pair 0x4A35F0 / 0x4A3640 has no caller)
char *Value_To_String(char *buf, int size, bool value);					// 0x4A30A0 ("true" / "false")  // NAME 2: describes what it does
bool String_To_Value(const char *text, bool *value);						// 0x4A30F0 (true/on/yes/1, false/off/no/0)
char *Value_To_String(char *buf, int size, float value);					// 0x4A3200 ("%f")  // NAME 2: describes what it does
bool String_To_Value(const char *text, float *value);						// 0x4A3240 (atof)  // NAME 2: describes what it does
char *Value_To_String(char *buf, int size, double value);				// 0x4A3270 ("%f", an 8-byte argument)  // NAME 2 builder [buf 2, size 2, value 1]: as the pairs'
bool String_To_Value(const char *text, double *value);					// 0x4A32B0 (atof, fstp qword)  // NAME 2 builder [text 2, value 1]: as the pairs'
char *Value_To_String(char *buf, int size, char value);					// 0x4A32E0 ("%d")  // NAME 2 builder [buf 2, size 2, value 1]: as the pairs'
bool String_To_Value(const char *text, char *value);						// 0x4A3310 (sscanf "%d", -128..127)  // NAME 2 builder [text 2, value 1]: as the pairs'
char *Value_To_String(char *buf, int size, unsigned char value);		// 0x4A3380 ("%u", and 0xff)  // NAME 2 builder [buf 2, size 2, value 1]: as the pairs'
bool String_To_Value(const char *text, unsigned char *value);			// 0x4A33C0 (sscanf "%u", <= 255)  // NAME 2 builder [text 2, value 1]: as the pairs'
char *Value_To_String(char *buf, int size, int value);					// 0x4A3410 ("%d")
bool String_To_Value(const char *text, int *value);						// 0x4A3440 (sscanf "%d")
char *Value_To_String(char *buf, int size, short value);					// 0x4A3470 ("%d", movsx word)  // NAME 2 builder [buf 2, size 2, value 1]: as the pairs'
bool String_To_Value(const char *text, short *value);					// 0x4A34A0 (sscanf "%hd")  // NAME 2 builder [text 2, value 1]: as the pairs'
char *Value_To_String(char *buf, int size, long value);					// 0x4A34D0 (the "long" pairs)  // NAME 2 builder [buf 2, size 2, value 1]: as the pairs'
bool String_To_Value(const char *text, long *value);					// 0x4A3500  // NAME 2 builder [text 2, value 1]: as the pairs'
char *Value_To_String(char *buf, int size, unsigned long value);		// 0x4A3530 ("%lu")  // NAME 2 builder [buf 2, size 2, value 1]: as the pairs'
bool String_To_Value(const char *text, unsigned long *value);			// 0x4A3560 (sscanf "%lu")  // NAME 2 builder [text 2, value 1]: as the pairs'
char *Value_To_String(char *buf, int size, unsigned int value);			// 0x4A3590 ("%u")
bool String_To_Value(const char *text, unsigned int *value);			// 0x4A35C0 (sscanf "%u")

// strconv_lib.cpp's (0x4A3750-0x4A3B10)
class Vector3;
class Matrix3D;
char *Value_To_String(char *buf, int size, const Vector3 &value);		// 0x4A3750  // NAME 2 builder [buf 2, size 2, value 1]: as the pairs'
bool String_To_Value(const char *text, Vector3 *value);					// 0x4A3810 (sscanf "%f,%f,%f")  // NAME 2 [text 2 builder, value 2 builder]: as the pairs'
char *Value_To_String(char *buf, int size, const Matrix3D &value);		// 0x4A3850  // NAME 2 builder [buf 2, size 2, value 1]: as the pairs'
bool String_To_Value(const char *text, Matrix3D *value);					// 0x4A3990  // NAME 2 builder [text 2, value 1]: as the pairs'
char *Value_To_String(char *buf, int size, __int64 value);				// 0x4A3A80 (the "quad" pairs)  // NAME 2 builder [buf 2, size 2, value 1]: as the pairs'
bool String_To_Value(const char *text, __int64 *value);					// 0x4A3AB0  // NAME 2 builder [text 2, value 1]: as the pairs'
char *Value_To_String(char *buf, int size, unsigned __int64 value);		// 0x4A3AE0 (uncalled: the type by the pairs' order)  // NAME 2 builder [buf 2, size 2, value 1]: as the pairs'
bool String_To_Value(const char *text, unsigned __int64 *value);		// 0x4A3B10 (uncalled)  // NAME 2 builder [text 2, value 1]: as the pairs'

// The money pair's are MoneyType's own (money.cpp: 0x4F0AB0, 0x4F0BE0, 0x4F0640, called from the pair
// 0x4A7600-0x4A7670 with the value pushed: 0x4F0BE0 takes the address of its stack argument as this)
class MoneyType;
const char *Type_Name(MoneyType);  // NAME 2: describes what it does
char *Value_To_String(char *buf, int size, MoneyType value);	// NAME 2 builder
bool String_To_Value(const char *text, MoneyType *value);	// NAME 2 builder

// The pairs' type names (KVPairTemplateClass<T>::Get_Type_Name: float 0x448580, char 0x4C3F00, long 0x8C1190,
// unsigned int 0x4A8830, __int64 0x8C0F70)
inline const char *Type_Name(bool) { return "bool"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)
inline const char *Type_Name(float) { return "float"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)
inline const char *Type_Name(char) { return "char"; }					// 0x4C3F00 (avatar_desc.cpp's pairs)  // NAME 2 builder: the pairs' type-name overload
inline const char *Type_Name(int) { return "int"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)
inline const char *Type_Name(long) { return "long"; }					// 0x8C1190  // NAME 2 builder: the pairs' type-name overload
inline const char *Type_Name(unsigned int) { return "unsigned int"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)
inline const char *Type_Name(__int64) { return "quad"; }				// 0x8C0F70  // NAME 2 builder: the pairs' type-name overload
#endif //__STRCONV_LIB_H
