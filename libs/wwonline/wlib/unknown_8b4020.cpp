// Earth & Beyond client (reconstruction): libs\wwonline\wlib\unknown_8b4020.cpp
// PLACEMENT: provisional (D137): one object 0x8B4020-0x8B42F0 between wlib's unknown_8b3e70.cpp and critsec.cpp
// in the client's link order; no __FILE__ string in client.exe. Split from unknown_8b3e70.cpp: the client's
// .bss puts this object's crc64_table at 0xBF48B8, after the CRC-32 object's padded .bss (0xBF43E4 + 0x4D0,
// aligned 8), and the next object's at 0xBF5258 = 0xBF48B8 + up4(0x801 + 0x801/5), aligned 8.

#include "unknown_8b3e70.h"
#include <string.h>

static unsigned __int64 crc64_table[256];	// NAME 3 agree qwen+sonnet: CRC-64 table at 0xBF48B8
static bool Crc64TableBuilt = false;	// NAME 3 agree qwen+sonnet; was crc64_made: CRC-64 init flag at 0xBF50B8

// 0x8B4020
void Build_CRC64_Table(void)	// NAME 3 agree qwen+sonnet; was Unknown_8B4020: neutral placeholder (D10)
{
	for (int i = 0; i < 256; i++) {
		unsigned __int64 c = i;
		for (int k = 8; k != 0; k--) {
			if (c & 1) {
				c = (c >> 1) ^ 0xC2DC3A07BB09D9FFui64;
			} else {
				c >>= 1;
			}
		}
		crc64_table[i] = c;
	}
	Crc64TableBuilt = true;
}

// 0x8B40A0
unsigned __int64 Unknown_8B40A0(const unsigned char *data, int len, unsigned __int64 crc)	// NAME 1: neutral placeholder (D10)
{
	unsigned __int64 val = crc;
	if (!Crc64TableBuilt) {
		Build_CRC64_Table();
	}
	for (int i = 0; i < len; i++) {
		val = (val >> 8) ^ crc64_table[(data[i] ^ val) & 0xFF];
	}
	return val;
}

// 0x8B41C0
unsigned __int64 Unknown_8B41C0(const char *str, unsigned __int64 crc)	// NAME 1: neutral placeholder (D10)
{
	unsigned __int64 val = crc;
	int len = strlen(str);
	if (!Crc64TableBuilt) {
		Build_CRC64_Table();
	}
	for (int i = 0; i < len; i++) {
		val = (val >> 8) ^ crc64_table[((unsigned char)str[i] ^ val) & 0xFF];
	}
	return val;
}
