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
class DeltaLookup;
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
// (the client's objects of auxdata, encode, unknown_changes, lookup, policy and delta_visitor have no
// ctype<unsigned short> initialiser).

// The base DeltaItem's constructor stores first (vtable 0xAEADC8: one slot, _purecall).
#include "unknown_aeadc8.h"	// DeltaInterfaceClass




// Per-class globals stored at +0x04 (E&B's own type information, rtti.h?): DeltaItem 0xBE3A78,
// DeltaContainer 0xBE3A74 (its static TypeID: rtti.h's cast 0x598D80 compares it).
extern int DeltaItemID; extern int Delta_Type_Counter;  // NAME 2 builder [DeltaItemID 2, Delta_Type_Counter 2]; was DeltaUnknownGlobal, DeltaUnknownCounter (then DeltaTypeCounter: order-fit, policy.obj's .bss has it after _PermStringInit, 0xBE3B44): DeltaItem's type number, order-fit (bssorder: delta.obj's 3 variables in the client's order 0xBE3A74 / 0xBE3A78 / 0xBE3A7C, a weak tiebreak); the counter (0xBE3B44) numbers them

// A field's ChangeState (+0x70), a change state, not a version (the user's call, 2026-12-01): the frame step resets it
// to DELTA_APPLIED every frame and Invalidate to DELTA_UNSET (the client's assert text !AuxData->Is_Valid() tests it);
// an update's data sets DELTA_CHANGED; local edits (On_Change's ++) count on past it, which the send side's change
// table compares with its Stamp. Above DELTA_APPLIED is "a new value not yet taken up".
enum DeltaChangeStateType  // NAME 2 builder: the user's names (no client string names them); reset every frame, not monotonic
{
	DELTA_UNSET = 0,		// no value (the constructor, Invalidate(): the update's cleared list)  // NAME 2 builder: the user's name; set by the constructor and Invalidate
	DELTA_APPLIED = 1,		// a value the client has taken up (the frame step: Clear_Changed, from sclient.cpp's per-frame call and ClientObjectClass's slot +0x1C 0x6F5120)  // NAME 2 builder: the user's name; set by the per-frame step
	DELTA_CHANGED = 2		// a new value not yet taken up (On_Decode, Validate: the update's data and defaulted lists); On_Change's ++ counts on past it  // NAME 2 builder: the user's name; set when an update brings the field
};

// vtable 0xAEAD70, size 0x84
class DeltaItem : public DeltaInterfaceClass  // NAME 5 thunk A: binary.md 5.11
{
public:
	DeltaItem(const char *name);														// 0x4A4D40  // NAME 2 builder [name 2]
	virtual ~DeltaItem() {}															// +0x04 0x4A5150  // NAME 2 builder
	virtual void Accept(DeltaVisitorClass &visitor);								// +0x08 0x4A4FE0  // NAME 2: describes what it does
	virtual bool Unknown_0C(LinearBuffer &buf);							// +0x0C 0x4A4EC0, On_Encode then Write
	virtual bool Peek_Inv_Data(LinearBuffer &buf, const DurationClass &base);	// +0x10 0x4A4E80, Read then On_Decode	// NAME 5 thunk probable; was Unknown_10: override of the slot the rows name (0x40AC77)
	virtual void Set_Parent(DeltaItem *parent, int slot, int &index);		// +0x14 0x4A5000  // NAME 2 builder [parent 2, slot 2, index 2]: describes what it does
	virtual void Validate() { ChangeState = DELTA_CHANGED; On_Validate(this); }		// +0x18 0x4A4DB0 ChangeState = DELTA_CHANGED  // NAME 5 thunk confirmed
	virtual void Invalidate() { ChangeState = DELTA_UNSET; On_Invalidate(this); }	// +0x1C 0x4A4DD0 ChangeState = DELTA_UNSET  // NAME 5 thunk confirmed
	virtual void Clear_Changed() { if (Is_Changed()) ChangeState = DELTA_APPLIED; }	// +0x20 0x4A4DF0 ChangeState back to DELTA_APPLIED  // NAME 5 thunk probable
	virtual void Add_Pairs(KVEncoderClass *visitor) {}								// +0x00 0x4A4E10  // NAME 5 thunk probable [visitor 2]
	virtual DeltaItem *As_Item() { return this; }								// +0x24 0x4A3C50  // NAME 5 thunk probable; was As_Delta
	virtual DeltaContainer *As_Container() { return 0; }							// +0x28 0x4A4E30  // NAME 5 thunk probable; was As_Compound
	virtual bool Read(LinearBuffer &, const DurationClass &) { return true; }	// +0x2C 0x4A3C70 (the leaves read their value;
																								// the time field subtracts the 8-byte base from its value, 0x4A81D0)
protected:
	virtual bool Write(LinearBuffer *) const { return true; }		// +0x30 0x4A3C90 (the leaves write it)  // NAME 5 thunk confirmed [buf 2]: protected, const, LinearBuffer * by the thunk order
	// each one up the parents: delta is the field the notice started at
	virtual void On_Change(DeltaItem *delta);									// +0x34 0x4A4EF0 ChangeState++, a local edit counted on past DELTA_CHANGED (the leaves' Set_Value)  // NAME 5 thunk probable [delta 2]; was Unknown_34: protected (MAE)
	virtual void On_Encode(DeltaItem *delta);									// +0x38 0x4A4FB0 before Write (Unknown_0C)  // NAME 5 thunk probable [delta 2]; was On_Write
	virtual void On_Decode(DeltaItem *delta);									// +0x3C 0x4A4F20 ChangeState = DELTA_CHANGED after Read, the update's data (Peek_Inv_Data)  // NAME 5 thunk probable [delta 2]; was On_Read
	virtual void On_Validate(DeltaItem *delta);									// +0x40 0x4A4F50 ChangeState = DELTA_CHANGED, a new value not yet taken up (Validate)  // NAME 5 thunk probable [delta 2]; was Unknown_40: protected (MAE)
	virtual void On_Invalidate(DeltaItem *delta);									// +0x44 0x4A4F80 (Invalidate: ChangeState = DELTA_UNSET)  // NAME 5 thunk probable [delta 2]; was Unknown_44: protected (MAE)
public:
	bool Is_Valid() const { return ChangeState != DELTA_UNSET; }		// a value is set (not DELTA_UNSET); inline everywhere: the client has no out-of-line copy  // NAME 5 assert: the client's !AuxData->Is_Valid() (client_lego_root.cpp, 0xB95268)
	bool Is_Changed() const { return ChangeState > DELTA_APPLIED; }	// a new value not yet taken up (above DELTA_APPLIED); inline everywhere, no thunk to test  // NAME 2 builder: as DeltaLookup::Is_Changed and the slot Clear_Changed (thunk probable on DeltaItem's +0x20); Is_Dirty untestable
	int Get_ID() const { return Unknown7C; }	// NAME 2 builder: inline getter for Unknown7C (0x4A8CAB eax load before Get_Action)

	int Unknown04;					// +0x04 the class's global (see above)
	AuxDataName Name;					// +0x08 the constructor's name  // NAME 2: describes what it does
	AuxDataName FullName;				// +0x3C the parent's FullName, then Name (Set_Parent)  // NAME 3 agree qwen+sonnet: describes what it does
	unsigned int ChangeState;		// +0x70 a DeltaChangeStateType value, or above DELTA_CHANGED once On_Change counts local edits  // NAME 2 builder; was Version: the user's name (2026-12-01; no client string names it): reset to DELTA_APPLIED every frame, to DELTA_UNSET by Invalidate, so a change state, not a version; Unknown70
	DeltaItem *Parent;				// +0x74  // NAME 3 agree qwen+sonnet: describes what it does
	int Unknown78;					// +0x78 the position in the parent's Items  // NAME 1 neutral: an index its parent sets, no text names it
	int Unknown7C;					// +0x7C a running index over the tree (Set_Parent)
	int EncoderMask;					// +0x80 0x3FF: the mask Unknown_00 hands KVEncoderClass's adds (KVEncoderBaseClass::Unknown_Test's even 0x155 / odd 0x2AA bits); 0xCF for Equipped / Cargo  // NAME 2 builder; was Unknown80
};

// vtable 0xAEABE4, size 0x9C
class DeltaContainer : public DeltaItem  // NAME 5 thunk confirmed
{
public:
	DeltaContainer(const char *name) : DeltaItem(name), Lookup(0), Unknown98(0)  // NAME 2 builder [name 2]
	{
		Unknown04 = TypeID;
	}
	static int TypeID;	// the per-class global at +0x04 (0xBE3A74)  // NAME 2 builder; was UnknownGlobal: each class's type number from Delta_Type_Counter (rtti.h's cast compares it), order-fit (bssorder: delta.obj and delta_money.obj take the client's .bss order with it; 2-3 variables, a weak tiebreak)
	virtual void Add_Pairs(KVEncoderClass *visitor);					// +0x00 0x4A55D0  // NAME 5 thunk probable [visitor 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
	virtual ~DeltaContainer();													// +0x04 0x4A5070
	virtual void Accept(DeltaVisitorClass &visitor);								// +0x08 0x4A5650
	virtual bool Unknown_0C(LinearBuffer &buf);							// +0x0C 0x4A5270
	private: virtual bool Peek_Inv_Data(LinearBuffer &buf, const DurationClass &base); public:	// +0x10 0x4A5300: private (?Peek_Inv_Data@DeltaContainer@@EAE...), called through DeltaItem	// NAME 5 thunk probable [buf 2, base 2]; was Unknown_10
	virtual void Set_Parent(DeltaItem *parent, int slot, int &index);		// +0x14 0x4A51A0  // NAME 2 builder [parent 2, slot 2, index 2]
	virtual void Validate();															// +0x18 0x4A5410	// NAME 5 thunk confirmed; was Unknown_18
	virtual void Invalidate();															// +0x1C 0x4A5490	// NAME 5 thunk confirmed; was Unknown_1C
	virtual void Clear_Changed();  // NAME 2 builder: +0x20 0x4A53A0
	virtual DeltaContainer *As_Container() { return this; }				// +0x28 0x4A3CB0	// NAME 5 thunk probable; was As_Compound
	virtual void Initialize();															// +0x48 0x4A5170  // NAME 5 thunk probable

	protected: void Add_Child(DeltaItem *child); public:														// 0x4A5670  // NAME 5 thunk probable [child 2]; was Add
	DeltaLookup *Get_Lookup();															// 0x4A5510  // NAME 3 agree qwen+sonnet: after the asserts' Lookup
	// 0x4A3FA0: one byte picks the decoder (0 the record form, else the tree form, encode.cpp).
	// Defined in the root's object 0x4A3B40-0x4A4780 (auxdata.cpp, AuxDataClass's, derived
	// from this one); which class the client declared it in isn't known
	bool Decode(LinearBuffer &buf, const DurationClass &base);  // NAME 3 agree qwen+sonnet: describes what it does
	unsigned int Get_Size() const { return Items.size(); }	// the client's FAIL_IF texts 0xB784AC, 0xB95290 (on item arrays)  // NAME 5 assert: `AuxData->Attachments.Get_Size()` (0xB95290)

	std::vector<DeltaItem *> Items;		// +0x84  // NAME 5 assert: 'index < Items.size()' (delta_array.h l.93); was Children
	DeltaLookup *Lookup;							// +0x94 (assert name), made on first use  // NAME 5 assert: delta.cpp's `Lookup`
	int Unknown98;								// +0x98 the number of indices Set_Parent gave the subtree
};

#endif //__DELTA_H
