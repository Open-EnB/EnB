// Earth & Beyond client (reconstruction)
// PROVISIONAL file name (D10): the lip-sync phoneme converter (Unknown_791310Class, personality.h),
// client 0x791310-0x792040 after the personality manager's file. Notes at the end of the file.
#include "personality.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define IS_VOWEL(c)	((c) == 'a' || (c) == 'e' || (c) == 'i' || (c) == 'o' || (c) == 'u')

// 0xB9DAB8: the letter groups and their mouth shapes (-1: none), sorted by 0x791310
struct PhonemeGroupStruct	// NAME 3 agree qwen+sonnet; was Unknown_PhonemeGroupStruct: neutral (D10)
{
	const char *Text;
	char Shapes[2];
};

static PhonemeGroupStruct PhonemeGroups[0x23] = {	// NAME 3 agree qwen+sonnet; was Unknown_B9DAB8: neutral (D10)
	{ "air", { 2, -1 } },
	{ "ar", { 3, -1 } },
	{ "ch", { 8, -1 } },
	{ "ea", { 1, -1 } },
	{ "ee", { 1, -1 } },
	{ "er", { 15, -1 } },
	{ "oa", { 3, -1 } },
	{ "oo", { 4, -1 } },
	{ "ou", { 3, 4 } },
	{ "ow", { 4, 0 } },
	{ "qu", { 4, -1 } },
	{ "sch", { 14, 12 } },
	{ "sh", { 8, -1 } },
	{ "tch", { 8, -1 } },
	{ "th", { 10, -1 } },
	{ "gn", { 13, -1 } },
	{ "kn", { 13, -1 } },
	{ "eye", { 2, -1 } },
	{ "uy", { 2, -1 } },
	{ "ar", { 3, -1 } },
	{ "kw", { 4, -1 } },
	{ "and", { 13, 11 } },
	{ "ze", { 6, 1 } },
	{ "ro", { 4, 3 } },
	{ "one", { 4, 0 } },
	{ "two", { 1, 4 } },
	{ "thr", { 10, 6 } },
	{ "fou", { 7, 3 } },
	{ "ive", { 2, 7 } },
	{ "six", { 5, 2 } },
	{ "se", { 5, 1 } },
	{ "ven", { 7, 1 } },
	{ "eight", { 0, 1 } },
	{ "ni", { 10, 2 } },
	{ "ne", { 10, -1 } },
};

// 0xBE8570: the groups by first letter a-z
static PersonalityClass::IndexEntryStruct Unknown_BE8570[26];	// NAME 1 neutral [Unknown_BE8570]: provisional (D10)

// 0x7913B0
static int __cdecl Compare_Phoneme_Groups(const void *a, const void *b)	// NAME 3 agree qwen+sonnet; was Unknown_7913B0: neutral (D10)
{
	return(strcmp(((const PhonemeGroupStruct *)a)->Text, ((const PhonemeGroupStruct *)b)->Text));
}

// 0x791310
Unknown_791310Class::Unknown_791310Class()
{
	qsort(PhonemeGroups, 0x23, sizeof(PhonemeGroupStruct), Compare_Phoneme_Groups);
	memset(Unknown_BE8570, 0, sizeof(Unknown_BE8570));
	PhonemeGroupStruct *group = PhonemeGroups;	// NAME 3 agree qwen+sonnet: neutral
	for (int i = 0; i < 0x23; i++, group++) {
		int letter = tolower(*group->Text) - 'a';
		if (letter >= 0 && letter < 26) {
			int count = Unknown_BE8570[letter].Count;	// NAME 1 [count]: neutral
			if (count == 0) {
				Unknown_BE8570[letter].First = i;
			}
			Unknown_BE8570[letter].Count = count + 1;
		}
	}
}

// 0x791400
int Unknown_791310Class::Get_Phonemes(const char *text, int *phonemes, int max)
{
	char prev = '\0';
	char buffer[1024];
	int last = -1;
	int count = 0;
	memset(buffer, 0, sizeof(buffer));
	unsigned int len = strlen(text);
	if (len >= 0x3FF) {
		len = 0x3FF;
	}
	strncpy(buffer, text, len);
	_strlwr(buffer);
	const char *p = buffer;
	while (*p != '\0') {
		int shapes[2];
		int n = Unknown_7917B0(p, text, shapes);
		if (n == 0) {
			shapes[1] = -1;
			shapes[0] = 11;
			n = 1;
			switch (*p) {
				case 'a':
					n = Convert_A(p, prev, shapes);
					break;
				case 'd':
					shapes[0] = 11;
					break;
				case 'e':
					n = Convert_E(p, prev, shapes);
					break;
				case 'i':
					n = Convert_I(p, prev, shapes);
					break;
				case 'j':
					shapes[0] = 8;
					break;
				case 'l':
					shapes[0] = 10;
					break;
				case 'n':
					shapes[0] = 13;
					break;
				case 'o':
					n = Convert_O(p, prev, shapes);
					break;
				case 'b':
				case 'm':
				case 'p':
					shapes[0] = 9;
					break;
				case 'c':
					shapes[0] = 12;
					break;
				case 'g':
					shapes[0] = 12;
					break;
				case 'k':
					shapes[0] = 12;
					break;
				case 'q':
					shapes[0] = 12;
					break;
				case 'r':
					shapes[0] = 6;
					break;
				case 's':
					n = Convert_S(p, prev, shapes);
					break;
				case 't':
					n = 1;
					shapes[0] = 11;
					if (p[1] == 'c') {
						if (p[2] == 'h') {
							shapes[0] = 8;
							n = 3;
						}
					} else if (p[1] == 'h') {
						shapes[0] = 10;
						n = 2;
					}
					break;
				case 'u':
					n = Convert_U(p, prev, shapes);
					break;
				case 'f':
				case 'v':
					shapes[0] = 7;
					break;
				case 'w':
					shapes[0] = 4;
					break;
				case 'x':
					shapes[0] = 12;
					shapes[1] = 14;
					break;
				case 'z':
					shapes[0] = 14;
					break;
			}
		}
		for (int i = 0; i < 2; i++) {
			if (shapes[i] >= 0 && shapes[i] != last) {
				last = shapes[i];
				*phonemes++ = shapes[i];
				if (++count >= max) {
					return(count);
				}
			}
		}
		p += n;
		prev = p[-1];
	}
	return(count);
}

// 0x7917B0
int Unknown_791310Class::Unknown_7917B0(const char *text, const char *original, int *shapes)	// NAME 3 agree qwen+sonnet [original]: neutral; unused formal, pointer type inferred from client 0x791486 argument
{
	int letter = (char)tolower(*text) - 'a';
	if (letter >= 0 && letter < 26) {
		int first = Unknown_BE8570[letter].First;	// NAME 2 builder: first group for the letter at 0x7917D8
		PersonalityClass::IndexEntryStruct *index = &Unknown_BE8570[letter];	// NAME 2 builder: Count reloaded at 0x79181A
		PhonemeGroupStruct *group = &PhonemeGroups[first + index->Count - 1];	// NAME 3 agree qwen+sonnet
		for (int i = 0; i < index->Count; i++, group--) {	// NAME 1 neutral [i]: group counter
			int len = strlen(group->Text);
			if (strnicmp(text, group->Text, len) == 0) {
				shapes[0] = group->Shapes[0];
				shapes[1] = group->Shapes[1];
				return(len);
			}
		}
	}
	return(0);
}

// 0x791880
// (case u tests prev != 'g' first, the g shape in the else arm: VC6 then merges g, o and the second vowel's store into one tail as the client's 0x79192D, with 1 in edi; FX6 2026-12-01)
int Unknown_791310Class::Convert_A(const char *text, char prev, int *shapes)
{
	int n = 1;
	shapes[0] = 11;
	shapes[1] = -1;
	char c = text[1];
	if (c != '\0' && IS_VOWEL(c)) {
		n = 2;
		switch (c) {
			case 'u':
				if (prev != 'g') {
					if (prev == 'l') {
						shapes[0] = 0;
					} else if (prev == 's') {
						shapes[0] = 0;
						shapes[1] = 4;
					} else {
						shapes[0] = 0;
					}
				} else {
					shapes[1] = 1;
				}
				break;
			case 'o':
				shapes[1] = 1;
				break;
			case 'i':
				shapes[1] = 1;
				if (text[2] == 's') {
					shapes[0] = 0;
				}
				break;
		}
	} else {
		c = text[2];
		if (c != '\0' && IS_VOWEL(c)) {
			shapes[1] = 1;
		} else {
			shapes[0] = 0;
		}
	}
	return(n);
}

// 0x791970
int Unknown_791310Class::Convert_E(const char *text, char prev, int *shapes)
{
	int n = 1;
	shapes[1] = -1;
	shapes[0] = 1;
	char c = text[1];
	if (c == '\0' || !IS_VOWEL(c)) {
		if (prev != 'b' && c != '\0') {
			shapes[0] = 4;
		} else {
			shapes[0] = 1;
		}
	} else {
		n = 2;
		switch (c) {
			case 'a':
				if (text[2] == 'u') {
					n = 3;
					shapes[0] = 1;
					shapes[1] = 4;
				}
				break;
			case 'i':
				if (prev == 'h') {
					shapes[0] = 0;
					shapes[1] = 1;
				} else if (text[2] == 'g') {
					shapes[0] = 11;
					shapes[1] = 1;
				} else {
					shapes[0] = (text[2] != 'z') + 1;
				}
				break;
			case 'o':
				shapes[0] = (prev != 'p') ? 11 : 1;
				break;
			case 'u':
				shapes[0] = 4;
				break;
		}
	}
	return(n);
}

// 0x791B00
int Unknown_791310Class::Convert_I(const char *text, char prev, int *shapes)
{
	int n = 1;
	shapes[0] = 2;
	shapes[1] = -1;
	char c = text[1];
	if (c != '\0' && IS_VOWEL(c)) {
		shapes[0] = 11;
		shapes[1] = -1;
		n = 2;
		switch (text[1]) {
			case 'e':
				if (text[2] == '\0' && prev == 'l') {
					shapes[0] = 0;
					shapes[1] = 1;
				} else if (text[2] == 'u' || text[2] == 'w') {
					shapes[0] = 4;
					n = 3;
				} else {
					shapes[0] = 1;
				}
				break;
			case 'o':
				shapes[0] = 1;
				break;
		}
	} else {
		shapes[0] = 2;
		shapes[1] = -1;
	}
	return(n);
}

// 0x791BF0

int Unknown_791310Class::Convert_O(const char *text, char prev, int *shapes)
{
	int n = 1;
	shapes[0] = 3;
	shapes[1] = -1;
	char c = text[1];
	if (c != '\0' && IS_VOWEL(c)) {
		shapes[0] = 5;
		shapes[1] = -1;
		n = 2;
		switch (text[1]) {
			case 'a':
				if (text[-2] == 'b' && text[-1] == 'r') {
					shapes[0] = 5;
				} else {
					shapes[0] = 3;
					shapes[1] = 4;
				}
				break;
			case 'e':
				shapes[0] = 4;
				if (text[-1] == 'd' && text[2] == 's') {
					shapes[0] = 5;
				} else if (text[-2] == 'p' && text[-1] == 'h') {
					shapes[0] = 1;
				}
				break;
			case 'i':
				shapes[0] = 5;
				shapes[1] = 1;
				break;
			case 'o':
				shapes[0] = 4;
				break;
			case 'u':
				shapes[0] = 4;
				if (text[-2] == 't' && text[-1] == 'r') {
					shapes[0] = 5;
				} else if (text[-2] == 't' && text[-1] == 'h') {
					if (strncmp(text + 2, "ght", 3) == 0) {
						shapes[0] = 5;
						n = 5;
					}
				} else if (text[2] == 'r') {
					n = 3;
					shapes[0] = 11;
				}
				break;
		}
	} else if (text[1] != '\0') {
		char next = text[2];	// NAME 1 [next]: neutral
		if (next != '\0' && IS_VOWEL(next)) {
			shapes[0] = 4;
			shapes[1] = -1;
		} else {
			shapes[0] = 3;
			shapes[1] = -1;
		}
	}
	return(n);
}

// 0x791E50
int Unknown_791310Class::Convert_S(const char *text, char prev, int *shapes)
{
	int n = 1;
	shapes[0] = 14;
	shapes[1] = -1;
	char c = text[1];
	if (c == 'h' || c == 'u') {
		shapes[0] = 8;
	} else if (c == 'c') {
		if (text[2] == 'h') {
			shapes[0] = 8;
			shapes[1] = 11;
			n = 3;
		} else {
			shapes[0] = 11;
			n = 2;
		}
	} else if (strncmp(text + 1, "eou", 3) == 0) {
		shapes[0] = 8;
		n = 4;
	}
	return(n);
}

// 0x791F10
int Unknown_791310Class::Convert_T(const char *text, char prev, int *shapes)
{
	int n = 1;
	shapes[0] = 11;
	if (text[1] == 'c') {
		if (text[2] == 'h') {
			shapes[0] = 8;
			return(3);
		}
	} else if (text[1] == 'h') {
		shapes[0] = 10;
		n = 2;
	}
	return(n);
}

// 0x791F80
int Unknown_791310Class::Convert_U(const char *text, char prev, int *shapes)
{
	int n = 1;
	shapes[0] = 5;
	char c = text[1];
	if (c != '\0' && IS_VOWEL(c)) {
		n = 2;
		if (c == 'e' || c == 'i') {
			shapes[0] = 4;
			shapes[1] = -1;
		}
	} else {
		c = text[2];
		if (c != '\0' && !IS_VOWEL(c)) {
			shapes[0] = 5;
			shapes[1] = -1;
		}
	}
	return(n);
}

/*
**	Reconstruction notes
**
**	0x791400 passes its original input pointer to the group lookup's unused second argument
**	(0x79147A-0x791487); const char * is inferred from that caller value, not a callee read.
**	Separate c/g/k/q case bodies retain the client's shared 12 in EBX. Initializing last/count
**	before the buffer fill and advancing p before reading p[-1] reproduce the remaining bytes.
**	The matched group length and per-letter consumed lengths preserve the previous-character read.
**
**	0x791BF0 re-tests text[1] directly in the non-vowel branch, preserving the client's
**	redundant comparison and register allocation.
**	0x791400's 't' is inline in the client (0x791F10's code, which nothing calls). The 'o' rules read
**	text[-2] and text[-1] before the buffer's start, as the client does. 0x792040 on is another file's.
**	The letter rules 0x7917B0-0x791F80 are members, not static: each ends 'ret 0xc' with three
**	arguments (thiscall, this unused). Their exact forms keep the length in one local n (1, 2 for a vowel
**	after the letter) returned at one exit: VC6 keeps it in a register (0x791E50's edi) where early
**	returns of literals fold it away. The constructor walks the table with a pointer beside the index.
*/




