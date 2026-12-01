// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\kv_encoder_base.h (name assumed from
**	kv_encoder_base.cpp; no assert names it)
**
**	The base of the key/value encoders the Delta fields hand themselves to (DeltaClass's slot 0):
**	a stack of name prefixes and a stack of flag words, and the list the encoded pairs go to. The
**	client doesn't name the classes (D24: named after the file).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __KV_ENCODER_BASE_H  // NAME 2 d24 [kv_encoder_base.h]: header name assumed from the client's kv_encoder_base.cpp
#define __KV_ENCODER_BASE_H

#include <list>
#include <string>
#include "kv_list_core.h"
#include "kv_pair.h"

class KVStringAccessorClass;
class Vector3;
class Matrix3D;
class AccelClass;

// (D104: the login objects' accessor; aux_roots.cpp's symbol pad keeps its constructors in place, workflow.md 3.3)
// A pair's accessor over a member (the character slot's: vtables 0xB0C594 quad, 0xB0C5CC long)
template<class T> class KVPointerAccessorClass : public KVAccessorClass<T>	// NAME 3 agree qwen+sonnet: what it does
{
public:
	KVPointerAccessorClass(T *value) : Value(value) {}
	virtual const T &Get() { return *Value; }
	virtual void Set(const T &value) { *Value = value; }
	virtual KVAccessorClass<T> *Clone() const { return new KVPointerAccessorClass<T>(Value); }

	T *Value;
};


// The encoder's state (0x3C bytes, the asserts' Data; its destructor 0x4B3C00 is the compiler's)
class KVEncoderDataClass  // NAME 2: after the asserts' Data
{
public:
	std::list<std::string> PrefixList;	// +0x00
	std::list<int> FlagList;				// +0x0C the saved Flags (Push_Flags)
	int Flags;									// +0x18  // NAME 3 agree qwen+sonnet: after the asserts' FlagList
	std::string Unknown1C;				// +0x1C the prefixes joined (Pop_Prefix rebuilds it)
	std::string Unknown2C;				// +0x2C
};

// vtable 0xAEB62C (the destructor only), size 0x0C
class KVEncoderBaseClass  // NAME 3 agree qwen+sonnet: (2 d24) / by convention (D24) from the client's file kv_encoder_base.cpp
{
public:
	KVEncoderBaseClass(KVListClass &list, int flags, const char *prefix);	// 0x4B3850	// NAME 3 agree qwen+sonnet
	virtual ~KVEncoderBaseClass();												// +0x00 0x4B3B90 (deleting 0x4B3B10)

	protected: const char *Make_Key(const char *name);									// 0x4B3D60 the prefixes, then name  // NAME 2: describes what it does
	public: void Push_Prefix(const char *name);											// 0x4B40F0  // NAME 2: describes what it does
	void Pop_Prefix();																// 0x4B4300  // NAME 3 agree qwen+sonnet: describes what it does
	void Set_Prefix(const char *prefix);										// 0x4B45B0 (the constructor inlines it)  // NAME 3 agree qwen+sonnet: describes what it does
	int Get_Flags() const;															// 0x4B3F30  // NAME 3 agree qwen+sonnet: describes what it does
	void Set_Flags(int flags);														// 0x4B3F70  // NAME 3 agree qwen+sonnet: describes what it does
	void Push_Flags();																// 0x4B3FC0  // NAME 3 agree qwen+sonnet: describes what it does
	void Pop_Flags();																	// 0x4B4050  // NAME 3 agree qwen+sonnet: describes what it does
	// the two bit classes of mask that Flags has (even bits 0x155, odd bits 0x2AA)
	void Unknown_Test(int mask, bool &even, bool &odd);						// 0x4B4820
	// hands value to a new pair if mask has either bit class (deletes it otherwise)
	void Add_String(int mask, const char *name, KVStringAccessorClass *value);	// 0x4B48A0  // NAME 2 builder [mask 2]: describes what it does (D38)
	// the same for a typed accessor (inlined for float in 0x4A6930; probably the time field's 0x4A8630)
	template<class T> void Add_Accessor(int mask, const char *name, KVAccessorClass<T> *accessor)	// NAME 5 thunk probable; was Add_Value
	{
		bool even;
		bool odd;
		Unknown_Test(mask, even, odd);
		if (!even && !odd) {
			delete accessor;
			return;
		}
		List->Add(new KVPairTemplateClass<T>(Make_Key(name), accessor, even, odd));
	}
	// (any member declared here moves aux_roots.cpp's VC6 symbol count: its pad absorbs these,
	// workflow.md 3.3)
	// The typed adds the login objects' visitors call (D104: they were unknown_packetdata.h's
	// LoginKVVisitorClass): a pair over a pointer to the member, kept when the mask has either bit class
	void Add(int mask, const char *name, int *value);					// 0x4C2EB0 (in avatar_desc.cpp's run)
	void Add(int mask, const char *name, char *buffer, int size);		// 0x4B4A70 (kv_encoder_base.cpp)
	void Add(int mask, const char *name, char *value);					// 0x4C2FE0 (in avatar_desc.cpp's run)
	void Add(int mask, const char *name, Vector3 *value);				// 0x4B2BB0 (kv_encoder.cpp)
	void Add(int mask, const char *name, Matrix3D *value);				// 0x4B2CF0 (kv_encoder.cpp)
	void Add(int mask, const char *name, AccelClass *value);				// 0x4B2E80 (kv_encoder.cpp)
	void Add(int mask, const char *name, float *value);					// 0x448260 (the float pair's object, not in the tree)
	template<class T> void Add_Typed(int mask, const char *name, T *value);	// the other typed adds (shipcust_desc.cpp's bool one)
	// The adds over a pointer accessor (the character slot's 0x8C0C40 quad, 0x8C0D80 long; shipcust_desc.cpp's
	// profession 0x4F6A80, race 0x4F6BB0, metal 0x4F6CE0)
	template<class T> void Add_Pointer(int mask, const char *name, T *value)	// NAME 3 agree qwen+sonnet: what it does
	{
		bool even;
		bool odd;
		Unknown_Test(mask, even, odd);
		if (even || odd) {
			List->Add(new KVPairTemplateClass<T>(Make_Key(name), new KVPointerAccessorClass<T>(value), even, odd));
		}
	}


	KVEncoderDataClass *Data;		// +0x04
	KVListClass *List;				// +0x08 where the pairs go (kv_list.cpp's 0x4B6760 adds one)  // NAME 2: describes what it does
};

#endif //__KV_ENCODER_BASE_H
