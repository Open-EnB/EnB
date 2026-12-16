// Earth & Beyond client (reconstruction): app\shared\auxdata\permstr.cpp. Notes at the end of the file.
#include <string.h>
#include "permstr.h"
#include "..\g_assert.h"
#include "..\..\..\wwlib\nstrdup.h"

// app\dbgmgr\dbgmgr.cpp's formatted debug output (0x509DC0; its header is not rebuilt yet)
#include "..\..\dbgmgr\dbgmgr.h"

// One interned string: the table's slots chain these (size 0xC)
class PermStringEntryClass  // NAME 3 agree qwen+sonnet: describes what it does
{
public:
	PermStringEntryClass(const char *string, unsigned int hash, PermStringEntryClass *next);	// NAME 3 agree qwen+sonnet
	~PermStringEntryClass();

	char *String;						// +0x00 (the assert's name)	// NAME 3 agree qwen+sonnet
	unsigned int Hash;					// +0x04  // NAME 2: describes what it does
	PermStringEntryClass *Next;		// +0x08  // NAME 2: describes what it does
};

static PermStringEntryClass **s_Table = NULL;		// 0xBE3B30 (the asserts' name)  // NAME 5 assert
static int s_Table_Size = 0;							// 0xBE3B34 the first prime from 1500 (1511)  // NAME 3 agree qwen+sonnet; was s_Size: after the asserts' s_Table
static int s_Init_Count = 0;							// 0xBE3B38 the PermStringInit objects alive  // NAME 3 agree qwen+sonnet; was s_Count: after the asserts' s_Table

static bool Is_Prime(int number)  // device (D302): inline-helper, holds 0x4ADC50 0x4ADD40 (written out with a flag local 0x4AE1E0 stays exact but the unit's two $E initialisers are lost in the verify; with a break and test 0x4AE1E0 residue 2; DV5)  // NAME 3 agree qwen+sonnet [number 2]: describes what it does
{
	for (int i = 2; i < number; i++) {
		if (number % i == 0) {
			return false;
		}
	}
	return true;
}

























static void Create_Table()	// NAME 2 builder: makes the table on the first PermStringInit (the asserts on lines 63 / 76); inlined, no thunk
{
	if (s_Init_Count++ == 0) {
		G_ASSERT(s_Table == 0);
		if (s_Table == 0) {
			int size = 1500;
			while (!Is_Prime(size)) {
				size++;
			}
			s_Table_Size = size;
			s_Table = new PermStringEntryClass *[s_Table_Size];





			G_ASSERT(s_Table);
			memset(s_Table, 0, s_Table_Size * sizeof(PermStringEntryClass *));
		}
	}
}

static void Destroy_Table()	// NAME 2 builder: frees the table on the last PermStringInit (the assert on line 85); inlined, no thunk
{
	if (--s_Init_Count == 0) {
		G_ASSERT(s_Table != 0);
		if (s_Table != 0) {
			for (int i = 0; i < s_Table_Size; i++) {
				PermStringEntryClass *entry = s_Table[i];
				while (entry != 0) {
					PermStringEntryClass *next = entry->Next;
					delete entry;
					entry = next;
				}
			}
			delete [] s_Table;
			s_Table = 0;
			s_Table_Size = 0;
		}
	}
}

























const char *PermString::Find(const char *string)
{
	G_ASSERT(s_Table != 0);
	if (s_Table == 0) {
		return string;
	}
	unsigned int hash = 0;
	const char *p = string;
	while (*p != 0) {
		hash += *p++;
		hash += (hash << 10);
		hash ^= (hash >> 6);
	}
	unsigned int slot = hash % s_Table_Size;
	PermStringEntryClass *entry = s_Table[slot];
	while (entry != 0) {
		if (entry->Hash == hash && strcmp(string, entry->String) == 0) {
			return entry->String;
		}
		entry = entry->Next;
	}
	entry = new PermStringEntryClass(string, hash, s_Table[slot]);
	s_Table[slot] = entry;
	return entry->String;
}

void PermString::Print_Statistics()
{
	int entries = 0;
	int occupied = 0;
	int max_chain = 0;
	for (int i = 0; i < s_Table_Size; i++) {
		PermStringEntryClass *entry = s_Table[i];
		if (entry != 0) {
			occupied++;
		}
		int chain = 0;
		for (; entry != 0; entry = entry->Next) {
			chain++;
		}
		entries += chain;
		if (chain > max_chain) {
			max_chain = chain;
		}
	}
	Unknown_Debug_Printf("PermString: %d slots, %d entries, %d occupied, %d max chain.\n", s_Table_Size, entries, occupied, max_chain);
}

PermString &PermString::operator+=(const PermString &that)
{
	int length = strlen(String);
	int that_length = strlen(that.String);
	char *buffer = new char[length + that_length + 1];
	memcpy(buffer, String, length);
	memcpy(buffer + length, that.String, that_length);
	buffer[length + that_length] = 0;
	String = Find(buffer);
	delete [] buffer;
	return *this;
}






















PermStringEntryClass::PermStringEntryClass(const char *string, unsigned int hash, PermStringEntryClass *next) :
	Hash(hash),
	Next(next)
{
	String = nstrdup(string);
	G_ASSERT(String);
}

PermStringEntryClass::~PermStringEntryClass()
{
	delete [] String;
	String = 0;
}

PermStringInit::PermStringInit()	// NAME 5 thunk confirmed (permstr.h)
{
	Create_Table();
}

PermStringInit::~PermStringInit()	// NAME 5 thunk confirmed (permstr.h)
{
	Destroy_Table();
}

// no file-scope PermStringInit of its own: the client's object has one CRT entry (0x4ADC50,
// the header's); 0x4AE3B0 (0xBE3B40) is policy.obj's header initialiser, past the int3 padding

/*
**	Reconstruction notes
**
**	client.exe 0x4ADC50-0x4AE371: PermString's table (Jenkins' one-at-a-time hash without the
**	final mix, chained slots). Rebuilt: PermStringInit's constructor 0x4AE1E0 (asserts on the
**	client's lines 63 and 76; the prime search is an inlined helper, Is_Prime here) and destructor
**	0x4AE2D0 (line 85), Find 0x4ADE20 (line 128; the entry's constructor, line 213, inlined),
**	Print_Statistics 0x4ADFF0, operator+= 0x4AE070, PermStringEntryClass's constructor 0x4AE140 and
**	destructor 0x4AE1B0. The table code (asserts on lines 63, 76, 85) is in two file-static helpers that
**	/Ob2 inlines; PermStringInit's constructor / destructor are defined last, so VC6 emits them after
**	~PermStringEntryClass as the client has them (defined at the helpers' place they come right after
**	the initialiser's atexit, IM4). The header's initialiser is this object's first (0x4ADC50, with both
**	PermStringInit functions inlined, and its atexit 0x4ADD40).
**	0x4ADBB0 (the part of a name after its first dot, as a PermString) lies between name.cpp's last
**	function and 0x4ADC50: probably name.cpp's, not rebuilt yet.
*/
