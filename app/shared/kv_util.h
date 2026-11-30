// Earth & Beyond client (reconstruction): app\shared\kv_util.h, the free functions of kv_util.cpp that other
// files call. The client holds no string of this header: its name follows the .cpp's (NAME 2). One declaration of
// each (audit 2026-11-29, item #2).
#ifndef KV_UTIL_H  // NAME 2 builder [kv_util.h]: named after kv_util.cpp, the file that defines it
#define KV_UTIL_H

class KVTripleListClass;
class INIClass;

bool Unknown_4BB3F0(KVTripleListClass &list, INIClass &ini, const char *section_base);	// 0x4BB3F0  // NAME 1 [Unknown_4BB3F0, list 2 builder, ini 2 builder, section_base 2 builder]: neutral (D10)

#endif // KV_UTIL_H
