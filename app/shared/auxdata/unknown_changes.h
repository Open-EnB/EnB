// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	// NAME 1 [unknown_changes.h]: provisional file name, the object has no __FILE__
**	Original location: unknown (PROVISIONAL name, M1.3: the object 0x4AB580-0x4AC250 between
**	linearbu.cpp and lookup.cpp holds no assert and no __FILE__)
**
**	The change table of a root that sends its fields (UnknownSendRootClass +0xA8, made by its
**	Unknown_48 0x4A40B0): one entry per field id, linked as the tree is, that remembers what was
**	last sent of each field (its ChangeState then, when) and counts, per compound, the leaves below
**	that were sent and that changed since. The update collector (encode.cpp) decides from it what
**	an update carries. The client names none of it (D10, D24).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __UNKNOWN_CHANGES_H
#define __UNKNOWN_CHANGES_H

#include <vector>

class DeltaItem;
class DeltaContainer;

// One field's entry (0x28 bytes). A compound's counts are over the leaves below it.
class ChangeEntryClass  // NAME 2: describes what it does
{
public:
	ChangeEntryClass() :
		Parent(0),
		Next(0),
		FirstChild(0),
		Stamp(0),
		First(0),
		Last(0),
		Size(1),
		Sent(0),
		Changed(0),
		Is_Leaf(true),
		Included(true),
		Dirty(false)
	{
	}

	ChangeEntryClass *Parent;			// +0x00  // NAME 3 agree qwen+sonnet: describes what it does
	ChangeEntryClass *Next;				// +0x04 the next sibling  // NAME 2: describes what it does
	ChangeEntryClass *FirstChild;			// +0x08 the first child  // NAME 3 agree qwen+sonnet; was Child: describes what it does
	unsigned int Stamp;					// +0x0C the field's ChangeState when it was last sent (or scanned)  // NAME 2: describes what it does
	unsigned int First;					// +0x10 when it was sent (a compound: the earliest of its changed children)  // NAME 2: describes what it does
	unsigned int Last;					// +0x14 when it was sent (a compound: the latest of its changed children)  // NAME 2: describes what it does
	unsigned int Size;					// +0x18 the leaves (a leaf: 1)  // NAME 2: describes what it does
	unsigned int Sent;					// +0x1C the leaves sent  // NAME 2: describes what it does
	unsigned int Changed;				// +0x20 the leaves changed since they were sent  // NAME 2: describes what it does
	bool Is_Leaf;							// +0x24  // NAME 2: describes what it does
	bool Included;							// +0x25 counted in its parent's Changed  // NAME 3 agree qwen+sonnet: describes what it does
	bool Dirty;								// +0x26 Changed below it moved: Scan sums it again  // NAME 2: describes what it does
};

// size 0x1C
class DeltaChangeTableClass  // NAME 3 agree qwen+sonnet; was ChangeTableClass: describes what it does
{
public:
	DeltaChangeTableClass(DeltaContainer *root);							// 0x4AB910
	~DeltaChangeTableClass();														// 0x4ABB00

	void Unsent_Parents(ChangeEntryClass *entry);						// 0x4AB5F0 (inlined in its callers)  // NAME 2: describes what it does
	void Mark_Sent(int id, unsigned int stamp);							// 0x4AB660  // NAME 3 agree qwen+sonnet; was Set_Sent: describes what it does
	void Mark_Sent(DeltaItem *delta);										// 0x4AB6F0 (the field and the fields below)  // NAME 3 agree qwen+sonnet [delta 2]; was Set_Sent: describes what it does
	ChangeEntryClass *Set_Entry_Sent(int id, unsigned int stamp);		// (inline) the field as sent now  // NAME 2: describes what it does
	void Clear_Sent(int id);													// 0x4AB840  // NAME 3 agree qwen+sonnet; was Set_Unsent: describes what it does
	void Clear_Sent(ChangeEntryClass *entry);							// 0x4AB8C0  // NAME 3 agree qwen+sonnet; was Set_Unsent: describes what it does
	void Scan();																	// 0x4ABB40 (fields whose ChangeState moved count as changed)  // NAME 2: describes what it does
	void Exclude(int id);														// 0x4ABCD0  // NAME 2: describes what it does
	void Include_All();														// 0x4ABD20 (no caller in the client)  // NAME 2: describes what it does
	void Include(ChangeEntryClass *entry);								// 0x4ABD90 (the entry and its next siblings)  // NAME 2: describes what it does
	bool Has_Changed(int id) const { return Entries[id].Changed > 0; }	// NAME 2 builder [id 2]: any changed leaf under id (0x4A8CA0)
	bool Is_Sent(int id) const { return Entries[id].Sent > 0; }	// NAME 2 builder [id 2]: any sent leaf under id (0x4A8CA0)
	bool All_Sent(int id) const { return Entries[id].Sent == Entries[id].Size; }	// NAME 2 builder [id 2]: all leaves under id sent (0x4A8CA0)
	bool All_Changed(int id, unsigned int delay) const { const ChangeEntryClass &entry = Entries[id]; return entry.Changed == entry.Size && Time - entry.Last >= delay; }	// NAME 2 builder [id 2, delay 2, entry 2]: all leaves changed and ready (0x4A8CA0)

	std::vector<ChangeEntryClass> Entries;		// +0x00 by field id (DeltaItem::Unknown7C)  // NAME 3 agree qwen+sonnet: describes what it does
	ChangeEntryClass *Root;							// +0x10 the root's entry  // NAME 2: describes what it does
	unsigned int Time;								// +0x14 now (UnknownSendRootClass::Unknown_Encode sets it)  // NAME 2: describes what it does
	DeltaContainer *Delta;						// +0x18 the root  // NAME 2: describes what it does
};

#endif //__UNKNOWN_CHANGES_H
