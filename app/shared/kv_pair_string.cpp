// Earth & Beyond client (reconstruction): app\shared\kv_pair_string.cpp. Notes at the end of the file.
#include <string.h>
#include <stdlib.h>
#include <string>
#include "kv_pair_string.h"
#include "g_assert.h"










KVStringPairClass::KVStringPairClass(const char *key, KVStringAccessorClass *accessor, bool even, bool odd) :  // NAME 2 builder [key 2, accessor 2, even 2, odd 2]
	KVPairClass(key, even, odd),
	Accessor(accessor),
	Unknown10(NULL)
{
	G_ASSERT(key && accessor);
	const char *value = Accessor->Get();
	if (value == NULL) {
		value = "";
	}
	Unknown10 = strdup(value);
}





KVStringPairClass::~KVStringPairClass()
{
	delete Accessor;
	free(Unknown10);
}
// the client passes the two flags through byte temporaries (stored, then pushed as dwords)
static inline bool KV_Flag(bool value) { return value; }	// device (D302): inline-helper, holds 0x4B8170 0x4B8250 (written out (the members, or Get_Even / Get_Odd): the copy constructor residue 13, Clone lost; DV5)	// NAME 2 builder [value 2]: what it does
KVStringPairClass::KVStringPairClass(const KVStringPairClass &that) : KVPairClass(that.Key.Get_String(), KV_Flag(that.Unknown08), KV_Flag(that.Unknown09)), Accessor(NULL), Unknown10(NULL)
{
	Accessor = that.Accessor->Clone();
	G_ASSERT(Accessor);
	Unknown10 = strdup(that.Unknown10);	// the OLDNAMES spelling: LIBCMT pulls strdup.obj at its first direct reference (client 0xA2BA1C: after calloc.obj, ww3d2's _strdup)
}

KVPairClass *KVStringPairClass::Clone() const
{
	return new KVStringPairClass(*this);
}

char *KVStringPairClass::Get_Value(char *buf, int size) const  // NAME 5 thunk probable [buf 1, size 2]
{
	const char *value = Accessor->Get();
	if (value == NULL) {
		value = "";
	}
	strncpy(buf, value, size);
	return buf;
}

bool KVStringPairClass::Set_Value(const char *text)
{
	Accessor->Set(text);
	return true;
}

bool KVStringPairClass::Is_Changed() const
{
	const char *value = Accessor->Get();
	if (value == NULL) {
		value = "";
	}
	return strcmp(value, Unknown10) != 0;
}

void KVStringPairClass::Update_Saved()
{
	free(Unknown10);
	const char *value = Accessor->Get();
	if (value == NULL) {
		value = "";
	}
	Unknown10 = strdup(value);
}

/*
**	Reconstruction notes
**
**	client.exe 0x4B7FC0-0x4B84A0: KVStringPairClass (D24), vtable 0xAEB810, size 0x14: the string
**	field's key/value pair. The constructor 0x4B7FC0 (assert on the client's line 22, D25) keeps a
**	strdup copy of the value ("" for none); the copy constructor 0x4B8170 (line 44) clones the
**	accessor, and Clone 0x4B8250 inlines it. The slots (kv_pair.h): Get_Type_Name 0x4B8090 ("char *"),
**	Get_Value 0x4B8360 (strncpy), Set_Value_String 0x4B83A0, Is_Changed 0x4B83D0 (strcmp
**	with the copy), Update_Saved 0x4B8450 (a new copy); the destructor 0x4B80E0 deletes the accessor.
**	The file's last initialiser 0x4B8490 (CRT table entry 93, after Update_Saved and before kv_tripl's
**	0x4B84C0) is std::ctype<unsigned short>::id's guarded atexit, which every file that includes the
**	STL locale headers emits at its end (kv_list's 0x4B7DB0, kv_tripl's 0x4BB060): the client's file
**	included one. <string> is the provisional choice (any <xlocale> includer gives the same bytes).
*/
