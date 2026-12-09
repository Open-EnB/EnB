// Earth & Beyond client (reconstruction): app\shared\kv_tripl.cpp. Notes at the end of the file.
#include <string.h>
#include "kv_tripl.h"
#include "g_assert.h"

#include "unknown_4a1590.h"









KVTripleClass::KVTripleClass(const char *key, const char *value, const char *type)	// NAME 2 builder [key 2, value 2, type 2]
{
	Copy_Member(Key, sizeof(Key), key);
	Copy_Member(Value, sizeof(Value), value);
	Copy_Member(Type, sizeof(Type), type);
}
static inline void Copy_Field(KVTripleClass *t, char *m, unsigned int n, const char *v) { t->Copy_Member(m, n, v); }	// NAME 2 builder [t 2, m 2, n 2, v 2]: describes what it does (not in the client: a one-line layer, D272)	// device (D302): inline-helper, holds 0x4B8A20 (DV2 2026-12-09: Copy_Member called in place keeps 0x4B85F0 exact but loses the list's copy constructor 0x4B8A20, which inlines this constructor through operator=)
KVTripleClass::KVTripleClass(const KVTripleClass &src)	// NAME 2 builder [src 2]
{
	Copy_Field(this, Key, sizeof(Key), src.Key);
	Copy_Field(this, Value, sizeof(Value), src.Value);
	Copy_Field(this, Type, sizeof(Type), src.Type);
}


void KVTripleClass::Copy_Member(char *member, unsigned int member_size, const char *value)	// NAME 2 builder [member 2, member_size 2, value 2]
{
	if (value != 0) {
		G_ASSERT(strlen(value) < member_size);
		Safe_Strncpy(member, member_size, value);
	} else {
		member[0] = 0;
	}
}















KVTripleListClass::KVTripleListClass() {}
// 0x4B8A20: the triple's copy constructor inlined here with Copy_Member out of line, through the Copy_Field layer (D272)
KVTripleListClass::KVTripleListClass(const KVTripleListClass &src)
{
	*this = src;
}
// 0x4B8DC0: the dead V.size() after the members' construction sends the bucket vector's constructor 0x4BA530 out of line (D272)
KVTripleListClass::KVTripleListClass(const KVTripleListClass &src, const char *prefix)
{ V.size();	// device (D302): dead-read, holds 0x4B8DC0 0x4BA530 (DV2 2026-12-09: without it res 81; Get_Count() / Get(i) in the loop, an int index or a count local do not stand for it)
	char *match = new char[strlen(prefix) + 2];
	strcpy(match, prefix);
	strcat(match, ".");
	int len = strlen(match);
	for (unsigned int i = 0; i < src.V.size(); i++) {
		KVTripleClass *triple = src.V[i];
		G_ASSERT(triple);
		if (strncmp(match, triple->Key, len) == 0) {
			Add(new KVTripleClass(triple->Key + len, triple->Value, 0));
		}
	}
	delete [] match;
}
KVTripleListClass::~KVTripleListClass()
{
	Clear();
}









KVTripleListClass &KVTripleListClass::operator=(const KVTripleListClass &src)	// 0x4B9340 (the client's own, out of line: assert line 95)  // NAME 2 builder [src 2]
{
	Clear();
	for (unsigned int i = 0; i < src.V.size(); i++) {
		KVTripleClass *entry = src.Get(i);
		FAIL_IF(!entry) return *this;
		Add(new KVTripleClass(*entry));
	}
	return *this;
}




void KVTripleListClass::Add(KVTripleClass *item)
{
	G_ASSERT(item);
	Index[std::string(item->Key)] = item;

	V.push_back(item);
}

void KVTripleListClass::Clear()
{
	for (unsigned int i = 0; i < V.size(); i++) {
		delete V[i];
	}
	V.clear();
	Index.clear();
}




KVTripleClass *KVTripleListClass::Find(const char *key) const
{
	G_ASSERT(key);
	std::hash_map<std::string, KVTripleClass *>::const_iterator i = Index.find(key);
	if (i == Index.end()) return 0;
	return (*i).second;
}





bool KVTripleListClass::Set(const char *key, const char *value, const char *type)
{
	KVTripleClass *triple = Find(key);
	if (triple == 0) {
		return false;
	}
	triple->Copy_Member(triple->Value, sizeof(triple->Value), value);
	triple->Copy_Member(triple->Type, sizeof(triple->Type), type);
	return true;
}





const char *KVTripleListClass::Get_Type(const char *key) const
{
	G_ASSERT(key);
	KVTripleClass *triple = Find(key);
	if (triple != 0) return triple->Type;
	return 0;
}




const char *KVTripleListClass::Get_Value(const char *key) const
{
	G_ASSERT(key);
	KVTripleClass *triple = Find(key);
	if (triple != 0) return triple->Value;
	return 0;
}

/*
**	Reconstruction notes
**
**	client.exe 0x4B84C0-0x4B9BB0: KVTripleClass and KVTripleListClass (D24; the file follows
**	kv_pair_string.cpp, kv_util.cpp follows at 0x4BB0E0), then the index's instances to 0x4BAEB0. The
**	asserts sit on the client's lines (34 'strlen(value) < member_size', 70 'triple', 95 '!entry',
**	106 'item', 126 / 153 / 164 'key'; kv_tripl.h's 92 'index < V.size()', D25).
**	Copy_Member 0x4B8730 is a member that ignores this (ret 0xC); both triple constructors inline it.
**	The list is KVListClass's twin on a std::string key: the default constructor 0x4B87B0 (identical
**	bytes to KVListClass's 0x4B62B0), Add 0x4B9690 (`Index[std::string(item->Key)] = item`, the
**	temporary dying before the push_back), Find 0x4B9930 (`if (i == Index.end()) return 0;`),
**	Set / Get_Type / Get_Value. operator= 0x4B9340 holds the copy loop (Get's assert merged with the
**	loop's test); the copy constructor 0x4B8A20 is `*this = src`. The prefix constructor 0x4B8DC0
**	copies the triples whose key starts with "prefix." under the rest of the key (callers: kv_util.cpp
**	0x4BB3F0 uses the 3-argument constructor and Add; 0x814A30 the default constructor, Find and the
**	destructor). Two functions stay inexact, marked at their definitions (attempts.csv).
*/
