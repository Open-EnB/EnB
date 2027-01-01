// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\auxdata\encode.h (name assumed from encode.cpp:
**	the root's codec select 0x4A3FA0, in another object, uses RecordCodec and Get_Tree_Codec, so
**	the client declared them in a header)
**
**	The aux-data encoders and decoders of encode.cpp: the two codecs (record form, tree form), the
**	field lists an update is collected into, and the record table the encoder writes from. The
**	client names only what its asserts show (Records, record, b); the rest are neutral (D10, D24).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __ENCODE_H  // NAME 2 [encode.h]: encode.cpp is the client's; header name assumed (D57)
#define __ENCODE_H

#include "mempool.h"
#include "delta.h"
#include "bitset.h"

class LinearBuffer;
class DurationClass;

// ------------------------------------------------------------------------- the field lists

// One entry of a field list (8 bytes, pooled: 0xBE3AE8, blocks of 256)
class ItemListNodeClass;

// A singly linked list of fields (0xC bytes), appended at the tail
class DeltaListClass  // NAME 2: describes what it does
{
public:
	DeltaListClass() : Head(0), Tail(&Head), Count(0) {}
	~DeltaListClass();													// 0x4AA710 (out of line)
	void Add(DeltaItem * const &delta);							// 0x4AA750  // NAME 2 builder [delta 2]: describes what it does

	ItemListNodeClass *Head;			// +0x00  // NAME 2: describes what it does
	ItemListNodeClass **Tail;			// +0x04 the last node's Next (or Head)  // NAME 2: describes what it does
	int Count;								// +0x08  // NAME 2: describes what it does
};

// The three lists of an update (updated, defaulted, cleared), as the record form writes them
class DeltaListSetClass  // NAME 2: describes what it does
{
public:
	DeltaListSetClass(DeltaListClass *updated, DeltaListClass *defaulted, DeltaListClass *cleared);	// 0x4A91B0
	LinearBuffer *Write(LinearBuffer *buf);			// 0x4A91E0 (0 on a short write)  // NAME 3 agree qwen+sonnet: describes what it does

	DeltaListClass *Lists[3];			// +0x00  // NAME 3 agree qwen+sonnet: describes what it does
};

// ------------------------------------------------------------------------- the update collector

class PolicyClass;
class DeltaChangeTableClass;

// What an update carries (vtable 0xAEB290, 0x30 bytes; AuxDataClass::Unknown_Encode 0x4A3D50
// has the root Accept one): per field the policy's action (policy.h) and the change table's
// counts (unknown_changes.h) give a list or none: INCLUDE sends a changed field as updated, a
// field never sent as defaulted, a compound whose leaves all changed as a whole; EXCLUDE clears
// what was sent.
class UpdateCollectorClass : public DeltaVisitorClass  // NAME 3 agree qwen+sonnet; was DeltaCollectorClass: describes what it does
{
public:
	UpdateCollectorClass(PolicyClass *policy, DeltaChangeTableClass *changes);	// 0x4A8AF0
	~UpdateCollectorClass();														// 0x4A8B40
	virtual void Visit(DeltaContainer *delta);							// 0x4A8CA0 (line 103)
	virtual void Visit(DeltaItem *delta);										// 0x4A8E60 (lines 164, 169)  // NAME 2 builder [delta 2]

	DeltaListClass Updated;				// +0x04  // NAME 2: describes what it does
	DeltaListClass Defaulted;			// +0x10  // NAME 2: describes what it does
	DeltaListClass Cleared;				// +0x1C  // NAME 2: describes what it does
	PolicyClass *Policy;					// +0x28  // NAME 3 agree qwen+sonnet: describes what it does
	DeltaChangeTableClass *Changes;			// +0x2C  // NAME 2: describes what it does
};

// ------------------------------------------------------------------------- the records

// The records of a tree's fields, indexed by their ids (DeltaItem::Unknown7C); size 8
class RecordTableClass  // NAME 3 agree qwen+sonnet: describes what it does
{
public:
	// One field's record (vtable 0xAEB2E4: the destructor and two pure slots)
	class RecordClass  // NAME 2 builder: after the asserts' Records (encode.cpp)
	{
	public:
		virtual ~RecordClass() {}	// NAME 2 builder: the class's name
		virtual int Unknown_04() = 0;										// the bytes the tree form needs  // NAME 1 neutral: a slot of the records, its name not testable
		virtual bool Unknown_08(LinearBuffer *buf) = 0;		// writes the tree form  // NAME 1 neutral [buf 2]: a slot of the records, its name not testable
	};

	// A leaf's record (vtable 0xAEB2C4, 0xC bytes, pooled: 0xBE3AD0, blocks of 128)
	class DeltaValueRecordClass : public RecordClass, public AutoPoolClass<DeltaValueRecordClass, 128>  // NAME 2 builder: order-fit, provisional; was DeltaItemRecordClass (the record of one field's value; encode.cpp's note)
	{
	public:
		DeltaValueRecordClass(DeltaItem *delta, bool updated) : Delta(delta), Updated(updated) {}  // NAME 2 builder [delta 2, updated 2]
		virtual int Unknown_04() { return 0; }										// 0x4AA0F0  // NAME 1 neutral: the base's slot
		virtual bool Unknown_08(LinearBuffer *buf) { if (Updated) { return Delta->Unknown_0C(*buf); } return true; }	// 0x4AA110  // NAME 1 neutral [buf 2]: writes the tree form

		DeltaItem *Delta;					// +0x04  // NAME 2: describes what it does
		bool Updated;							// +0x08 the value is written  // NAME 2: describes what it does
	};

	// A compound's record (vtable 0xAEB2D4, 0x30 bytes, pooled: 0xBE3AB8, blocks of 128): a bit per
	// child for each state, or the whole compound in one state
	class DeltaContainerRecordClass : public RecordClass, public AutoPoolClass<DeltaContainerRecordClass, 128>  // NAME 2 builder; was CompoundRecordClass: order-fit (D319); a DeltaContainer's record; encode.cpp's note
	{
	public:
		DeltaContainerRecordClass(DeltaContainer *compound, bool whole) :  // NAME 2 builder [compound 2, whole 2]
			Compound(compound),
			Updated(compound->Get_Size()),		// 0x4A9C30 calls this one size() out of line in its first record: one layer deeper than the other two
			Defaulted(compound->Items.size()),
			Cleared(compound->Items.size()),
			Whole(whole)
		{
		}
		// (the implicit destructor, 0x4AA210: VC6 stores no vtable in it)
		virtual int Unknown_04();															// 0x4AA290
		virtual bool Unknown_08(LinearBuffer *buf);						// 0x4AA320 (line 660)

		BitSet *Get_Bits(int list)  // NAME 3 agree qwen+sonnet [list 2]: describes what it does
		{
			BitSet *bits = 0;			// 0x4A9C30: zeroed before the switch (xor ebp, ebp), apart from the record's register  // NAME 2 builder
			switch (list) {
				case 0: bits = &Updated; break;
				case 1: bits = &Defaulted; break;
				case 2: bits = &Cleared; break;
			}
			return bits;
		}

		DeltaContainer *Compound;		// +0x04  // NAME 3 agree qwen+sonnet: describes what it does
		BitSet Updated;					// +0x08  // NAME 2: describes what it does
		BitSet Defaulted;				// +0x14  // NAME 2: describes what it does
		BitSet Cleared;					// +0x20  // NAME 2: describes what it does
		bool Whole;								// +0x2C the compound itself is in a list  // NAME 3 agree qwen+sonnet: describes what it does
	};

	RecordTableClass(int count, DeltaListClass *updated, DeltaListClass *defaulted, DeltaListClass *cleared);	// 0x4A9A70	// NAME 3 agree qwen+sonnet [count 2, updated 2, defaulted 2, cleared 2]: the lists as AuxDataClass::Encode passes them
	~RecordTableClass();															// 0x4A9B30  // NAME 2 builder: the class's name
	int Get_Total_Size();															// 0x4A9BA0 (the records' Unknown_04)	// NAME 3 agree qwen+sonnet; was Unknown_Sum
	LinearBuffer *Write_All(LinearBuffer *buf);			// 0x4A9BE0 (0 when a record's Unknown_08 fails)	// NAME 3 agree qwen+sonnet [buf 2]; was Unknown_All
	void Add(DeltaListClass *list, int kind);								// 0x4A9C30 (lines 568-597)  // NAME 2 [list 2, kind 2]: describes what it does

	RecordClass **Records;		// +0x00  // NAME 5 assert: Records[id] == 0
	int Count;						// +0x04  // NAME 2: describes what it does
};

class ItemListNodeClass : public AutoPoolClass<ItemListNodeClass, 256>  // NAME 2 builder; was DeltaListNodeClass: order-fit (D319); a DeltaListClass node: one DeltaItem; encode.cpp's note
{
public:
	ItemListNodeClass(DeltaItem *delta)  // NAME 2 builder [delta 2]
		: Delta(delta), Next(0)
	{
	}


	DeltaItem *Delta;					// +0x00  // NAME 2: describes what it does
	ItemListNodeClass *Next;			// +0x04  // NAME 2: describes what it does
};

// ------------------------------------------------------------------------- the codecs

// The decoders of an aux-data update. The root's decode (DeltaContainer::Decode, 0x4A3FA0)
// reads one byte and picks one: 0 the record form (RecordCodec), else the tree form
// (Get_Tree_Codec()). Neither codec's constructor stores a vtable for the common base, so it is
// declared novtable.
class __declspec(novtable) DeltaCodecClass  // NAME 2 [DeltaCodecClass]: describes what it does
{
public:
	virtual bool Decode(DeltaContainer *root, LinearBuffer &buf, const DurationClass &base) = 0;  // NAME 2: describes what it does
};

// The record form (vtable 0xAEB29C): three lists of field ids (updated, defaulted, cleared), each a
// count and the ids, 4 bytes each, an updated field's value after its id.
class RecordCodecClass : public DeltaCodecClass  // NAME 2: describes what it does
{
public:
	virtual bool Decode(DeltaContainer *root, LinearBuffer &buf, const DurationClass &base);	// 0x4A8FD0
};

// The tree form (vtable 0xAEB2AC, the visitor's 0xAEB2A0; size 0x18): from the root down, each
// compound starts with 4 header bits (all children in one state, then updated / defaulted /
// cleared), followed, when not all in one state, by one bit per child for each state present.
class TreeCodecClass : public DeltaCodecClass, public DeltaVisitorClass  // NAME 2: describes what it does
{
public:
	virtual bool Decode(DeltaContainer *root, LinearBuffer &buf, const DurationClass &base);	// 0x4A9350 (returns Error)
	virtual bool Read_Header(bool *whole, bool *updated, bool *defaulted, bool *cleared);		// 0x4A9710  // NAME 2: describes what it does
	virtual void Visit(DeltaContainer *delta);			// 0x4A9400
	virtual void Visit(DeltaItem *delta);						// 0x4A9390  // NAME 2 builder [delta 2]

	LinearBuffer *Buffer;			// +0x08  // NAME 3 agree qwen+sonnet: describes what it does
	const DurationClass *Base;			// +0x0C  // NAME 2: describes what it does
	bool Failed;								// +0x10  // NAME 3 agree qwen+sonnet; was Error: describes what it does
	int Mode;								// +0x14 for Visit(DeltaItem *): 0 updated, 1 defaulted, 2 cleared  // NAME 2: describes what it does
};

// Owns the tree codec (0xBE3AB0; the codec pointer is 0xBE3B00)
class TreeCodecHolderClass  // NAME 3 agree qwen+sonnet: describes what it does
{
public:
	TreeCodecHolderClass(TreeCodecClass *&codec);		// 0x4A99E0	// NAME 3 agree qwen+sonnet
	~TreeCodecHolderClass();									// 0x4A9A50
	static TreeCodecHolderClass TheInstance;						// 0xBE3AB0 (initialiser 0x4A9970; atexit 0x4A99A0 guarded, bit 4 of 0xBE3AFD after the pools': a static member)  // NAME 2 builder; was Holder: order-fit (D319); the one object of the class; encode.cpp's note

	TreeCodecClass *Codec;  // NAME 3 agree qwen+sonnet: describes what it does
};

extern RecordCodecClass RecordCodec;		// 0xBE3AB4  // NAME 2 builder; was TheRecordCodec: order-fit (D319); the one RecordCodecClass; encode.cpp's note
DeltaCodecClass *Get_Tree_Codec();			// 0x4A9B80  // NAME 3 agree qwen+sonnet: describes what it does

#endif //__ENCODE_H
