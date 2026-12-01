// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\auxdata\delta.h (name assumed from delta.cpp)
**
**	The aux-data field model: a tree of named fields. DeltaItem is one field (leaf types derive
**	from it: float 0xAEAEB0, string 0xAEB0E4, time 0xAEB1EC...), DeltaContainer a field with
**	children. The client names neither class (D24); the roles follow earlier research notes
**	(earlier protocol research: DeltaBase, DeltaCompound), checked against the code here.
**	Virtuals whose purpose isn't known are named after their vtable offset (D10).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __DELTA_H  // NAME 2 d24 [delta.h]: header name assumed from the client's delta.cpp
#define __DELTA_H

#include <vector>
#include "name.h"

class LinearBuffer;
class DurationClass;

class DeltaItem;
class DeltaInterfaceClass;
class Vector3;
class DeltaContainer;
class LookupClass;
class KVEncoderClass;

// Double dispatch (DeltaItem::Accept 0x4A4FE0 calls slot 0, DeltaContainer::Accept 0x4A5650
// slot 1). VC6 lays out overloaded virtuals in reverse declaration order, so this order gives
// Visit(DeltaItem *) slot 0.
class DeltaVisitorClass  // NAME 2: describes what it does
{
public:
	virtual void Visit(DeltaContainer *delta) = 0;		// +0x04  // NAME 3 agree qwen+sonnet: describes what it does
	virtual void Visit(DeltaItem *delta) = 0;				// +0x00	// NAME 3 agree qwen+sonnet [delta 2]

	// 0x4B0860 (in an object not attributed yet; called from encode.cpp, lookup.cpp and
	// 0x4AB7D0/0x4ABA70): each child's Accept(*this), in order
	void Visit_Children(DeltaContainer *delta);  // NAME 3 agree qwen+sonnet: describes what it does
};

// KVEncoderClass, the argument of DeltaItem's slot 0, is kv_encoder.h's: this header does not reach <string>
// (the client's objects of unknown_root, encode, unknown_changes, lookup, policy and delta_visitor have no
// ctype<unsigned short> initialiser).

// The base DeltaItem's constructor stores first (vtable 0xAEADC8: one slot, _purecall).
#include "unknown_aeadc8.h"	// DeltaInterfaceClass





// Per-class globals stored at +0x04 (E&B's own type information, rtti.h?): DeltaItem 0xBE3A78,
// DeltaContainer 0xBE3A74 (its static UnknownGlobal: rtti.h's cast 0x598D80 compares it).
extern int DeltaUnknownGlobal; extern int DeltaTypeCounter;  // NAME 3 agree qwen+sonnet [DeltaTypeCounter, DeltaUnknownGlobal 1 neutral]; was DeltaUnknownCounter: neutral (D10); the counter (0xBE3B44) numbers them

// vtable 0xAEAD70, size 0x84
class DeltaItem : public DeltaInterfaceClass  // NAME 5 thunk A: binary.md 5.11
{
public:
	DeltaItem(const char *name);														// 0x4A4D40  // NAME 2 builder [name 2]
	virtual void Unknown_00(KVEncoderClass *visitor);					// +0x00 0x4A4E10
	virtual ~DeltaItem() {}															// +0x04 0x4A5150  // NAME 2 builder
	virtual void Accept(DeltaVisitorClass &visitor);								// +0x08 0x4A4FE0  // NAME 2: describes what it does
	virtual bool Unknown_0C(LinearBuffer &buf);							// +0x0C 0x4A4EC0, Unknown_38 then Write
	virtual bool Peek_Inv_Data(LinearBuffer &buf, const DurationClass &base);	// +0x10 0x4A4E80, Read then Unknown_3C	// NAME 5 thunk probable; was Unknown_10: override of the slot the rows name (0x40AC77)
	virtual void Set_Parent(DeltaItem *parent, int slot, int &index);		// +0x14 0x4A5000  // NAME 2 builder [parent 2, slot 2, index 2]: describes what it does
	virtual void Unknown_18();															// +0x18 0x4A4DB0
	virtual void Unknown_1C();															// +0x1C 0x4A4DD0
	virtual void Unknown_20();															// +0x20 0x4A4DF0
	virtual DeltaItem *As_Delta() { return this; }								// +0x24 0x4A3C50  // NAME 2: describes what it does
	virtual DeltaContainer *As_Container();									// +0x28 0x4A4E30	// NAME 5 thunk probable; was As_Compound: override of the slot the rows name (0x417EE5)
	virtual bool Read(LinearBuffer &, const DurationClass &) { return true; }	// +0x2C 0x4A3C70 (the leaves read their value;
																								// the time field subtracts the 8-byte base from its value, 0x4A81D0)
	virtual bool Write(LinearBuffer &) { return true; }				// +0x30 0x4A3C90 (the leaves write it)  // NAME 3 agree qwen+sonnet: describes what it does
	virtual void Unknown_34(DeltaItem *delta);									// +0x34 0x4A4EF0  // NAME 1 neutral [delta 2]
	virtual void Unknown_38(DeltaItem *delta);									// +0x38 0x4A4FB0  // NAME 1 neutral [delta 2]
	virtual void Unknown_3C(DeltaItem *delta);									// +0x3C 0x4A4F20  // NAME 1 neutral [delta 2]
	virtual void Unknown_40(DeltaItem *delta);									// +0x40 0x4A4F50  // NAME 1 neutral [delta 2]
	virtual void Unknown_44(DeltaItem *delta);									// +0x44 0x4A4F80  // NAME 1 neutral [delta 2]

	int Unknown04;					// +0x04 the class's global (see above)
	AuxDataName Name;					// +0x08 the constructor's name  // NAME 2: describes what it does
	AuxDataName FullName;				// +0x3C the parent's FullName, then Name (Set_Parent)  // NAME 3 agree qwen+sonnet: describes what it does
	unsigned int Unknown70;		// +0x70 0, 1 or 2 (Unknown_18 sets 2, Unknown_1C 0, Unknown_20 caps at 1)
	DeltaItem *Parent;				// +0x74  // NAME 3 agree qwen+sonnet: describes what it does
	int Unknown78;					// +0x78 the position in the parent's Children
	int Unknown7C;					// +0x7C a running index over the tree (Set_Parent)
	int Unknown80;					// +0x80 0x3FF
};

// vtable 0xAEABE4, size 0x9C
class DeltaContainer : public DeltaItem  // NAME 5: thunk order A, binary.md 5.11
{
public:
	DeltaContainer(const char *name) : DeltaItem(name), Lookup(0), Unknown98(0)  // NAME 2 builder [name 2]
	{
		Unknown04 = UnknownGlobal;
	}
	static int UnknownGlobal;	// the per-class global at +0x04 (0xBE3A74)
	virtual void Unknown_00(KVEncoderClass *visitor);					// +0x00 0x4A55D0
	virtual ~DeltaContainer();													// +0x04 0x4A5070
	virtual void Accept(DeltaVisitorClass &visitor);								// +0x08 0x4A5650
	virtual bool Unknown_0C(LinearBuffer &buf);							// +0x0C 0x4A5270
	virtual bool Peek_Inv_Data(LinearBuffer &buf, const DurationClass &base);	// +0x10 0x4A5300	// NAME 5 thunk probable; was Unknown_10
	virtual void Set_Parent(DeltaItem *parent, int slot, int &index);		// +0x14 0x4A51A0  // NAME 2 builder [parent 2, slot 2, index 2]
	virtual void Unknown_18();															// +0x18 0x4A5410
	virtual void Unknown_1C();															// +0x1C 0x4A5490
	virtual void Unknown_20();															// +0x20 0x4A53A0
	virtual DeltaContainer *As_Container() { return this; }				// +0x28 0x4A3CB0	// NAME 5 thunk probable; was As_Compound
	virtual void Initialize();															// +0x48 0x4A5170  // NAME 5: thunk order probable, binary.md 5.11

	void Add(DeltaItem *child);														// 0x4A5670  // NAME 2 builder [child 2]: describes what it does
	LookupClass *Get_Lookup();															// 0x4A5510  // NAME 3 agree qwen+sonnet: after the asserts' Lookup
	// 0x4A3FA0: one byte picks the decoder (0 the record form, else the tree form, encode.cpp).
	// Defined in the root's object 0x4A3B40-0x4A4780 (unknown_root.cpp, UnknownRootClass's, derived
	// from this one); which class the client declared it in isn't known
	bool Decode(LinearBuffer &buf, const DurationClass &base);  // NAME 3 agree qwen+sonnet: describes what it does
	unsigned int Get_Size() const { return Children.size(); }	// the client's FAIL_IF texts 0xB784AC, 0xB95290 (on item arrays)

	std::vector<DeltaItem *> Children;		// +0x84  // NAME 3 agree qwen+sonnet: describes what it does
	LookupClass *Lookup;							// +0x94 (assert name), made on first use
	int Unknown98;								// +0x98 the number of indices Set_Parent gave the subtree
};

#endif //__DELTA_H
