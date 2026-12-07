// Earth & Beyond client (reconstruction): app\common\target_generator_summary.h, the summary flags type of
// target_generator_summary.cpp (INTERIM file name, D137: named after the .cpp, whose name is interim). One
// declaration of the type and its converters (audit 2026-11-29, item #2; aux_roots_types.h held a copy).
#ifndef TARGET_GENERATOR_SUMMARY_H  // NAME 1 [target_generator_summary.h]: named after target_generator_summary.cpp
#define TARGET_GENERATOR_SUMMARY_H

// NAME 5: the client's Get_Type_Name string 'TargetGeneratorSummaryBF' (KVPair vtable 0xB01984, 0x707D10, Type_Name 0x84BE40), leaf vtable 0xB0189C
enum TargetGeneratorSummaryBF	// vtable 0xB0189C, 4 bytes  // NAME 5 string: the client's Get_Type_Name string
{
	TARGET_SUMMARY_NONE = 0,	// NAME 2 builder: 'none' of 0xBF3F90
	TARGET_SUMMARY_SELF = 1,	// NAME 2 builder: 'self' of 0xBF3F90
	TARGET_SUMMARY_GROUP = 2,	// NAME 2 builder: 'group' of 0xBF3F90
	TARGET_SUMMARY_AOE = 4,	// NAME 2 builder: 'aoe' of 0xBF3F90
	TARGET_SUMMARY_POINTBLANK = 8,	// NAME 2 builder: 'pointblank' of 0xBF3F90
	TARGET_SUMMARY_FRIEND = 0x10,	// NAME 2 builder: 'friend' of 0xBF3F90
	TARGET_SUMMARY_ENEMY = 0x20	// NAME 2 builder: 'enemy' of 0xBF3F90, which gives it pointblank's 8; 0x84B360 reads 0x20
};
const char *Type_Name(TargetGeneratorSummaryBF value);	// 0x84BE40 ('TargetGeneratorSummaryBF')  // NAME 2 builder [value 1 neutral]: as strconv_lib.h's overloads
bool String_To_Value(const char *text, TargetGeneratorSummaryBF *value);	// 0x84BE60  // NAME 2 builder [text 2 builder, value 1 neutral]: as strconv_lib.h's overloads
char *Value_To_String(char *buf, int size, TargetGeneratorSummaryBF value);	// 0x84C060  // NAME 2 builder [buf 2 builder, size 2 builder, value 1 neutral]: as strconv_lib.h's overloads

#endif // TARGET_GENERATOR_SUMMARY_H
