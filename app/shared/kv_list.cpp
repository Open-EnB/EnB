// Earth & Beyond client (reconstruction): app\shared\kv_list.cpp. Notes at the end of the file.
#include <hash_set.h>
#include "kv_list.h"
#include "kv_pair.h"
#include "g_assert.h"
#include "kv_pair_value.h"
KVListClass::KVListClass()
{
}
// 0x4B6520
KVListClass::~KVListClass()
{
	for (unsigned int i = 0; i < Pairs.size(); i++) {
		delete Pairs[i];
	}
	Pairs.clear();
	Index.clear();
}


void KVListClass::Add(KVPairClass *item)
{
	G_ASSERT(item);
	if (item == 0) {
		return;
	}
	KVPairClass *old = Index[item->Key.Get_String()];

	if (old != 0) {

		for (unsigned int n = 0; n < Pairs.size(); n++) {
			if (Pairs[n] == old) {
				Pairs[n] = item;
				break;
			}
		}

		Index[item->Key.Get_String()] = item;
		delete old;
		return;
	}
	Index[item->Key.Get_String()] = item;
	Pairs.push_back(item);
}



KVPairClass *KVListClass::Find(const char *key) const
{
	if (key == 0) {
		G_ASSERT(key);
		return 0;
	}
	std::hash_map<const char *, KVPairClass *, std::hash<const char *>, KeyEqual>::const_iterator i = Index.find(key);
	if (i == Index.end()) {
		return 0;
	}
	return (*i).second;
}





const char *KVListClass::Get_Type(const char *key) const
{
	if (key == 0) {
		G_ASSERT(key);
		return 0;
	}
	KVPairClass *pair = Find(key);
	if (pair != 0) return pair->Get_Type_Name();
	return 0;
}


// 0x4B6B60: the hashtable's find 0x4B7030 out of line as the client's (with no read after Find: BD3, measured)
const char *KVListClass::Get_Value_String(const char *key)
{

	if (key == 0) {
		G_ASSERT(key);
		return 0;
	}
	KVPairClass *pair = Find(key);	// NAME 2 builder
	return pair != 0 ? Pair_Value_String(pair) : 0;
}







char *KVListClass::Get_Value_String(const char *key, char *buf, int size)
{
	G_ASSERT(key && buf);
	if (key == 0 || buf == 0) {
		return 0;
	}
	KVPairClass *pair = Find(key);
	if (pair != 0) return pair->Get_Value(buf, size);
	return 0;
}






bool KVListClass::Set_Value_String(const char *key, const char *value)
{
	G_ASSERT(key && value);
	if (key == 0 || value == 0) {
		return false;
	}
	KVPairClass *pair = Find(key);
	if (pair != 0) return pair->Set_Value(value);
	return false;
}

void KVListClass::Keep_Only(std::hash_set<std::string> &keys)
{
	std::vector<KVPairClass *>::iterator i = Pairs.begin();
	while (i != Pairs.end()) {
		KVPairClass *pair = *i;
		const char *key = pair->Key.Get_String();
		if (keys.find(key) == keys.end()) {
			Index.erase(key);
			Pairs.erase(i);
			delete pair;
		} else {
			i++;
		}
	}
}

char Pair_Value_Buffer[0x1000];  // NAME 2 builder: kv_pair_value.h's shared conversion buffer (0xBE3B60, this object's .bss)

/*
**	Reconstruction notes
**
**	client.exe 0x4B62B0-0x4B6D90: KVListClass (D24; milestones.md 2.2, M1.2). The asserts sit on the
**	client's lines (23 'item', 51 / 68 / 82 'key', 97 'key && buf', 113 'key && value', D25). Add
**	0x4B6760 replaces a pair with the same key in place and deletes the old one, otherwise appends
**	(the vector insert 0x4B7130); the index is SGI STL's hash_map (libs/sgistl, D87): find_or_insert
**	0x4B7870, resize 0x4B7B80, find 0x4B7030, __stl_hash_string 0x4B6970; the one-argument
**	Get_Value_String uses kv_pair_value.h's shared 0x1000-byte buffer Pair_Value_Buffer (0xBE3B60), defined here: it opens this object's .bss run before its PermStringInit 0xBE4B60, and the run's pad (0x1001 / 5) fills 0xBE4B64-0xBE4E94, so it is no inline function's static (those go to <common> at .bss's end). Forms: the lookups return
**	through `if (pair != 0) return ...; return 0;` (one shared failure tail, no shrink-wrapped prologue).
**	Keep_Only 0x4B6DC0 (no caller in the client) takes a hash_set<std::string> of keys (or a
**	hash_map<std::string, ...>: the client only looks keys up in it) and erases the others (the
**	index's erase 0x4B79A0, then the vector's, then deletes the pair).
**	Two functions stay inexact, marked at their definitions (inline budget, attempts.csv).
*/
