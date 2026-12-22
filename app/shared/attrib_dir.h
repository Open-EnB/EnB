// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\attrib_dir.h (name assumed from attrib_dir.cpp,
**	whose __FILE__ is 'e:\build\beta\G\app\shared\attrib_dir.cpp')
**
**	A directory of named attributes (the client's AttributeDirectory, AttributeInfo): each attribute has a
**	list of mods (raise or lower the base's bounds, add, add a percentage, raise or lower the
**	result's bounds), a value computed from them, callbacks told when the value changes and other
**	attributes recalculated with it. Names are kept upper-case in an SGI hash_map (libs/sgistl,
**	D87). The client names AttributeDirectory's methods ('AttributeDirectory::Attach_Mod', ...) and
**	AttributeInfo::Apply_Mod through its strings; the rest is named by what it does.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __ATTRIB_DIR_H  // NAME 2 d24 [attrib_dir.h]: header name assumed from the client's attrib_dir.cpp
#define __ATTRIB_DIR_H

#include <float.h>
#include <string>
#include <list>
#include <vector>
#include "active_iterators.h"
#include <hash_map.h>

class AttributeInfo;
class AttribShadowClass;
class AttribIterator;

// The directory (0x18 bytes)
class AttributeDirectory  // NAME 5 thunk confirmed
{
public:
	// Defined below (the thunk order: nested in the directory)
	class Mod;			// NAME 5 thunk confirmed; was AttribModClass
	class Callback;		// NAME 5 thunk confirmed; was AttribCallbackClass
	class ModIterator;	// NAME 5 thunk confirmed; was AttribModIterator

	typedef std::hash_map<std::string, AttributeInfo *> AttributeMap;  // NAME 2 builder

	AttributeDirectory();																		// 0x4D42C0  // NAME 5 thunk confirmed
	~AttributeDirectory();																		// 0x4D4490  // NAME 5 thunk confirmed

	bool Attach_Mod(const char *name, Mod *mod);				// 0x4D4810  // NAME 2 builder [name 2, mod 2]
	bool Detach_Mod(const char *name, Mod *mod);				// 0x4D4A10  // NAME 2 builder [name 2, mod 2]
	bool Attach_Callback(const char *name, Callback *cb);		// 0x4D4EA0  // NAME 2 builder [name 2, cb 2]
	bool Detach_Callback(const char *name, Callback *cb);		// 0x4D5000  // NAME 2 builder [name 2, cb 2]
	bool Attach_Update(const char *src, const char *dst);					// 0x4D51D0  // NAME 5 thunk confirmed [src 2, dst 2]
	bool Detach_Update(const char *src, const char *dst);					// 0x4D5380  // NAME 5 thunk confirmed [src 2, dst 2]
	bool Recalculate(const char *name);											// 0x4D55D0  // NAME 5 thunk confirmed [name 2]
	float Get_Value(const char *name) const;									// 0x4D57E0  // NAME 5 thunk confirmed [name 2]
	float Get_Base(const char *name) const;									// 0x4D5950  // NAME 5 thunk confirmed [name 2]
	AttribShadowClass Get_Shadow(const char *name);							// 0x4D5B00  // NAME 2 builder [name 2]
	AttribIterator Get_Attributes();										// 0x4D5BE0 (no caller)  // NAME 2: what it returns

	ModIterator Detach_Mod(ModIterator &iter);				// 0x4D4BD0: returns the next  // NAME 2 [iter 2]: as the other Detach_Mod
	ModIterator Get_All_Mods();												// 0x4D77D0  // NAME 2: what it returns
	ModIterator Get_Mods(const char *name);								// 0x4D7A20  // NAME 2 [name 2]: what it returns

	private: AttributeInfo *Get_Info(const char *name); public:								// 0x4D5C50: made when missing  // NAME 5 thunk confirmed [name 2]
	private: AttributeInfo *Find_Info(const char *name); public:								// 0x4D5F10  // NAME 5 thunk probable [name 2]: what it does
	AttributeInfo *Find_Info(const char *name) const;						// 0x4D6070  // NAME 3 agree qwen+sonnet: what it does
	std::string Make_Key(const char *name) const;							// 0x4D61D0: upper case  // NAME 2 [name 2]: what it does

	AttributeMap Attributes;														// +0x00  // NAME 3 agree qwen+sonnet: what it holds
};

// A mod of an attribute's value (vtable 0xAEC1D4)
class AttributeDirectory::Mod  // NAME 5 thunk confirmed; was AttribModClass
{
public:
	virtual ~Mod() {}												// 0x4D7680  // NAME 5 thunk confirmed
	virtual int Get_Type() = 0;													// slot 1: 0-5, AttributeInfo::Apply_Mod  // NAME 2: what it returns
	virtual float Get_Value() = 0;												// slot 2  // NAME 2: what it returns
	virtual void *Get_Owner() { return 0; }									// slot 3, 0x4D76A0  // NAME 2: what it returns
};

// A mod with its values (vtable 0xAEC1C0, 0x10 bytes)
class AttribModValueClass : public AttributeDirectory::Mod  // NAME 2: what it is
{
public:
	AttribModValueClass(int type, float value, void *owner);										// 0x4D7620
	virtual int Get_Type();									// 0x4D76F0  // NAME 2 builder
	virtual float Get_Value();								// 0x4D7710  // NAME 2 builder
	virtual void *Get_Owner();								// 0x4D7730  // NAME 2 builder

	int Type;																			// +0x04  // NAME 2: what it holds
	float Value;																		// +0x08  // NAME 2: what it holds
	void *Owner;																		// +0x0C  // NAME 3 agree qwen+sonnet: what it holds
};

// Told when an attribute's value changes
class AttributeDirectory::Callback  // NAME 5 thunk confirmed; was AttribCallbackClass
{
public:
	virtual void Value_Changed(const char *name, float value) = 0;		// slot 0  // NAME 2: what it is told
};

const float MIN_FLOAT = -FLT_MAX;										// 0xAEC1A0  // NAME 3 agree qwen+sonnet; was ATTRIB_MIN_VALUE: what it holds
const float MAX_FLOAT = FLT_MAX;										// 0xAEC1A4  // NAME 3 agree qwen+sonnet; was ATTRIB_MAX_VALUE: what it holds

// The sums of an attribute's mods (0x18 bytes)
struct AttribModValuesStruct  // NAME 2: what it holds
{
	AttribModValuesStruct();																		// 0x4D74D0

	float BaseMin;																		// +0x00 type 0: the largest  // NAME 3 agree qwen+sonnet: what it holds
	float BaseMax;																		// +0x04 type 1: the smallest  // NAME 3 agree qwen+sonnet: what it holds
	float Add;																			// +0x08 type 2: the sum  // NAME 2: what it holds
	float Percent;																		// +0x0C type 3: the sum  // NAME 2: what it holds
	float Min;																			// +0x10 type 4: the largest  // NAME 2: what it holds
	float Max;																			// +0x14 type 5: the smallest  // NAME 2: what it holds
};

struct AttributeInfoHash  // NAME 2: what it does
{
	size_t operator()(AttributeInfo *info) const { return (size_t)info; }
};

// One attribute (0x7C bytes)
class AttributeInfo
{
public:
	typedef std::list<AttributeDirectory::Mod *> ModList;	typedef ModList::iterator ModIterator;	// NAME 2 builder [ModList, ModIterator]: the mods and a position in them
	typedef std::list<AttributeDirectory::Callback *> CallbackList;	typedef CallbackList::iterator CallbackIterator;	// NAME 2 builder [CallbackList, CallbackIterator]: the callbacks and a position in them

	AttributeInfo(const char *name);												// 0x4D6360
	~AttributeInfo();																	// 0x4D6620

	bool Attach_Mod(AttributeDirectory::Mod *mod);										// 0x4D6820  // NAME 2 builder [mod 2]: as AttributeDirectory's
	bool Detach_Mod(AttributeDirectory::Mod *mod);										// 0x4D6960  // NAME 2 builder [mod 2]: as AttributeDirectory's
	bool Attach_Callback(AttributeDirectory::Callback *cb);							// 0x4D6B30  // NAME 2 builder [cb 2]: as AttributeDirectory's
	bool Detach_Callback(AttributeDirectory::Callback *cb);							// 0x4D6BA0  // NAME 2 builder [cb 2]: as AttributeDirectory's
	bool Attach_Update(AttributeInfo *dst);									// 0x4D6C40  // NAME 2: as AttributeDirectory's
	bool Detach_Update(AttributeInfo *dst);									// 0x4D6D10  // NAME 2: as AttributeDirectory's
	void Apply_Mod(AttributeDirectory::Mod *mod);										// 0x4D6DF0  // NAME 2 builder [mod 2]
	float Get_Base();																	// 0x4D6F70  // NAME 2: as AttributeDirectory's
	private: float Compute_Value(); public:																// 0x4D6FC0  // NAME 5 thunk probable; was Calculate
	int Recalculate();																// 0x4D7060  // NAME 2: as AttributeDirectory's
	void Notify();																		// 0x4D71D0  // NAME 2: what it does


	std::string Name;																	// +0x00  // NAME 2: what it holds
	AttribModValuesStruct Sums;													// +0x10  // NAME 3 agree qwen+sonnet; was Values: what it holds
	ModList Mods;																		// +0x28  // NAME 2: what it holds
	ActiveIteratorsClass<ModList> ActiveModIterators;				// +0x34  // NAME 3 agree qwen+sonnet; was ModIterators: what it holds
	CallbackList Callbacks;															// +0x44  // NAME 3 agree qwen+sonnet: what it holds
	ActiveIteratorsClass<CallbackList> ActiveCallbackIterators;	// +0x50  // NAME 3 agree qwen+sonnet; was CallbackIterators: what it holds
	std::hash_map<AttributeInfo *, int, AttributeInfoHash> Updates;		// +0x60: recalculated after this one, with a count  // NAME 2: what it holds
	float Value;																		// +0x78  // NAME 2: what it holds
};

// What AttributeDirectory::Get_Shadow returns: an attribute to read (4 bytes)
class AttribShadowClass  // NAME 2: from AttributeDirectory::Get_Shadow
{
public:
	AttribShadowClass();																				// 0x4D7510
	AttribShadowClass(AttributeInfo *info);																// 0x4D7530

	float Get_Value();																// 0x4D7550  // NAME 2: as AttributeDirectory's
	float Get_Base();																	// 0x4D7590  // NAME 2: as AttributeDirectory's

	AttributeInfo *Info;																// +0x00 (the FAIL_IF's '!Info')
};

// Walks mods (vtable 0xAEC20C: every slot pure, no destructor)
class AttribModIteratorClass  // NAME 2: what it does
{
public:
	virtual AttributeDirectory::Mod *Get_Mod() = 0;											// slot 0  // NAME 2: what it returns
	virtual const char *Get_Name() = 0;												// slot 1: the mod's attribute  // NAME 2: what it returns
	virtual bool Is_Done() = 0;														// slot 2  // NAME 2: what it returns
	virtual AttribModIteratorClass *Clone() = 0;									// slot 3  // NAME 2: what it does
	virtual void Next() = 0;															// slot 4  // NAME 2: what it does
	virtual void Lock_Next() = 0;														// slot 5: steps on and registers with the attribute (Detach_Mod)  // NAME 2: what it does
	virtual void Unlock() = 0;															// slot 6  // NAME 2: what it does
};

// The mods of one attribute (vtable 0xAEC230, 0x10 bytes)
class AttribInfoModIteratorClass : public AttribModIteratorClass  // NAME 2: what it does
{
public:
	AttribInfoModIteratorClass(AttributeInfo *info);										// 0x4D7E20 (no caller: Get_Mods inlines it)
	virtual AttributeDirectory::Mod *Get_Mod() { return *Cur; }							// 0x4D7BB0  // NAME 2 builder
	virtual const char *Get_Name() { return Info->Name.c_str(); }				// 0x4D7BD0
	virtual bool Is_Done() { return Cur == End; }									// 0x4D7BF0
	virtual AttribModIteratorClass *Clone() { return new AttribInfoModIteratorClass(*this); }	// 0x4D7C20
	virtual void Next() { ++Cur; }													// 0x4D7C70
	virtual void Lock_Next();															// 0x4D7E60
	virtual void Unlock();																// 0x4D8090

	AttributeInfo::ModList::iterator Cur;										// +0x04  // NAME 2: what it holds
	AttributeInfo::ModList::iterator End;										// +0x08  // NAME 2: what it holds
	AttributeInfo *Info;																// +0x0C  // NAME 2: what it holds
};

// The mods of every attribute of a directory (vtable 0xAEC1E8, 0x1C bytes)
class AttribDirModIteratorClass : public AttribModIteratorClass  // NAME 2: what it does
{
public:
	AttribDirModIteratorClass(AttributeDirectory *dir);										// 0x4D8120
	virtual AttributeDirectory::Mod *Get_Mod() { return *ModCur; }						// 0x4D7930  // NAME 2 builder
	virtual const char *Get_Name() { return (*MapCur).first.c_str(); }		// 0x4D7950
	virtual bool Is_Done() { return ModCur == ModEnd && MapCur == MapEnd; }	// 0x4D7980
	virtual AttribModIteratorClass *Clone() { return new AttribDirModIteratorClass(*this); }	// 0x4D79B0
	virtual void Next();																	// 0x4D8240
	virtual void Lock_Next();															// 0x4D8430
	virtual void Unlock();																// 0x4D8690

	void Skip_Empty();																	// 0x4D8370  // NAME 2: what it does

	std::hash_map<std::string, AttributeInfo *>::iterator MapCur;			// +0x04 (the FAIL_IFs' MapCur)
	std::hash_map<std::string, AttributeInfo *>::iterator MapEnd;			// +0x0C (the FAIL_IFs' MapEnd)
	AttributeInfo::ModList::iterator ModCur;									// +0x14  // NAME 3 agree qwen+sonnet: as MapCur
	AttributeInfo::ModList::iterator ModEnd;									// +0x18  // NAME 3 agree qwen+sonnet: as MapEnd
};

// What AttributeDirectory's mod walks return: owns an iterator (4 bytes)
class AttributeDirectory::ModIterator  // NAME 5 thunk confirmed; was AttribModIterator
{
public:
	ModIterator();																	// 0x4D7C90  // NAME 5 thunk confirmed
	ModIterator(AttribModIteratorClass *iterator);						// 0x4D7CB0  // NAME 5 thunk confirmed [iterator 2]
	ModIterator(const AttributeDirectory::ModIterator &src);								// 0x4D7CD0  // NAME 5 thunk confirmed [src 2]
	~ModIterator();																// 0x4D7D20  // NAME 5 thunk confirmed
	AttributeDirectory::ModIterator &operator=(const AttributeDirectory::ModIterator &src);				// 0x4D7D50

	AttributeDirectory::Mod *Get_Mod();															// 0x4D7DA0  // NAME 2: as the iterator's
	const char *Get_Name();																// 0x4D7DC0  // NAME 2: as the iterator's
	bool Is_Done();																		// 0x4D7DE0 (the FAIL_IF's 'iter.Is_Done()')
	void Next();																			// 0x4D7E00  // NAME 2: as the iterator's
	void Lock_Next() { Iterator->Lock_Next(); }								// inline only (AttributeDirectory::Detach_Mod by iterator)  // NAME 2: as the iterator's

	AttribModIteratorClass *Iterator;												// +0x00  // NAME 3 agree qwen+sonnet: what it holds
};

// Walks the attributes (0x10 bytes; its members out of line with no callers, AttributeDirectory::Get_Attributes 0x4D5BE0)
class AttribIterator  // NAME 2: what it does
{
public:
	AttribIterator(std::hash_map<std::string, AttributeInfo *>::iterator cur, std::hash_map<std::string, AttributeInfo *>::iterator end);	// 0x4D7750
	const char *Get_Name();															// 0x4D7780: the attribute's  // NAME 2: as AttributeDirectory::ModIterator's
	float Get_Value();																// 0x4D77B0  // NAME 2: as AttributeDirectory's

	std::hash_map<std::string, AttributeInfo *>::iterator Cur;			// +0x00  // NAME 2: as AttribDirModIteratorClass's MapCur
	std::hash_map<std::string, AttributeInfo *>::iterator End;			// +0x08  // NAME 2: as AttribDirModIteratorClass's MapEnd
};

#endif //__ATTRIB_DIR_H
