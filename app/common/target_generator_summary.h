// Earth & Beyond client (reconstruction): app\common\target_generator_summary.h, the summary flags type of
// target_generator_summary.cpp (INTERIM file name, D137: named after the .cpp, whose name is interim). One
// declaration of the type and its converters (audit 2026-11-29, item #2; aux_roots_types.h held a copy).
#ifndef TARGET_GENERATOR_SUMMARY_H  // NAME 1 [target_generator_summary.h]: named after target_generator_summary.cpp
#define TARGET_GENERATOR_SUMMARY_H

// NAME 5: the client's Get_Type_Name string 'TargetGeneratorSummaryBF' (KVPair vtable 0xB01984, 0x707D10, Type_Name 0x84BE40), leaf vtable 0xB0189C
enum TargetGeneratorSummaryBF { UNKNOWN_B0189C_0 };	// vtable 0xB0189C, 4 bytes
const char *Type_Name(TargetGeneratorSummaryBF value);	// 0x84BE40 ('TargetGeneratorSummaryBF')
bool String_To_Value(const char *text, TargetGeneratorSummaryBF *value);	// 0x84BE60
char *Value_To_String(char *buf, int size, TargetGeneratorSummaryBF value);	// 0x84C060

#endif // TARGET_GENERATOR_SUMMARY_H
