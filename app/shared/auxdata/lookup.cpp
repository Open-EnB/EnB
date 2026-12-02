// Earth & Beyond client (reconstruction): app\shared\auxdata\lookup.cpp. Notes at the end of the file.
#include "lookup.h"
#include "delta.h"
#include "..\g_assert.h"

// (the client's file has no assert before line 67)

// Fills a LookupClass from a tree (vtable 0xAEB318; a local of the constructor): every field in
// visiting order, so a field's index is its position in the walk, and each by its name below the
// root (AuxDataName::Get_Rest of its FullName). The name is a guess (D10).
class LookupBuilderClass : public DeltaVisitorClass  // NAME 2: describes what it does
{
public:
	LookupBuilderClass(LookupClass *lookup, std::map<const char *, DeltaItem *> &map) :  // NAME 2 builder [lookup 2, map 2]
		Lookup(lookup),
		Map(&map)
	{
	}
	virtual void Visit(DeltaContainer *delta);		// 0x4AC560
	virtual void Visit(DeltaItem *delta);					// 0x4AC3B0  // NAME 2 builder [delta 2]

	LookupClass *Lookup;										// +0x04  // NAME 2: describes what it does
	std::map<const char *, DeltaItem *> *Map;			// +0x08  // NAME 2 [Map]: describes what it does
};

LookupClass::LookupClass(DeltaContainer *owner)
{
	LookupBuilderClass builder(this, Unknown10);
	owner->Accept(builder);
}

void LookupBuilderClass::Visit(DeltaItem *delta)  // NAME 2 builder [delta 2]
{
	Lookup->Entries.push_back(delta);
	(*Map)[delta->FullName.Get_Rest().Get_String()] = delta;
}

void LookupBuilderClass::Visit(DeltaContainer *delta)
{
	Lookup->Entries.push_back(delta);
	(*Map)[delta->FullName.Get_Rest().Get_String()] = delta;
	Visit_Children(delta);
}





















DeltaItem *LookupClass::Get_Delta(int index) const  // NAME 2 builder [index]
{
	G_ASSERT(Is_Valid_Index(index));
	if (!Is_Valid_Index(index)) {
		return 0;
	}
	return Entries[index];
}



bool LookupClass::Is_Set(int index) const
{
	G_ASSERT(Is_Valid_Index(index));
	if (!Is_Valid_Index(index)) {
		return false;
	}
	return Entries[index]->ChangeState != DELTA_UNSET;
}




bool LookupClass::Is_Changed(int index) const
{
	G_ASSERT(Is_Valid_Index(index));
	if (!Is_Valid_Index(index)) {
		return false;
	}
	return Entries[index]->ChangeState > DELTA_APPLIED;
}






DeltaItem *LookupClass::Find(const AuxDataName &name)  // NAME 2 builder [name]
{
	G_ASSERT(!name.Is_Wildcard());
	std::map<const char *, DeltaItem *>::iterator i = Unknown10.find(name.Get_String());  // NAME 1 neutral [i]
	if (i == Unknown10.end()) return 0;
	return (*i).second;
}
bool LookupClass::Is_Set(const AuxDataName &name) const
{
	G_ASSERT(!name.Is_Wildcard());
	const DeltaItem *d = Find_Entry(name.Get_String()); Unknown10.size();	// a dead size() (D272, notes)  // NAME 2 builder [d]
	if (d == 0) {
		return false;
	}
	return d->ChangeState != DELTA_UNSET;
}
bool LookupClass::Is_Changed(const AuxDataName &name) const
{
	G_ASSERT(!name.Is_Wildcard());
	const DeltaItem *d = Find_Entry(name.Get_String()); Unknown10.size();	// a dead size() (D272, notes)  // NAME 2 builder [d]
	if (d == 0) {
		return false;
	}
	return d->ChangeState > DELTA_APPLIED;
}



/*
**	Reconstruction notes
**
**	client.exe: LookupClass's index accessors 0x4AC850, 0x4AC8D0 and 0x4AC960, asserts on the
**	client's lines 67, 78 and 90 (D25). The constructor 0x4AC250 walks the tree with a local
**	LookupBuilderClass (vtable 0xAEB318: Visit(leaf) 0x4AC3B0, Visit(compound) 0x4AC560, which
**	adds the compound itself before its children: DeltaVisitorClass::Visit_Children 0x4B0860);
**	`map[key] = delta` brings the map's _Insert 0x4ACF30 (exact) and vector insert 0x4ACC60,
**	begin 0x4ACBB0, the pair constructor 0x4ACF00 and _Dec 0x4AD280 (copies elsewhere: not
**	counted). Not rebuilt yet: 0x4AC720 (name.cpp/permstr.cpp callers). The name tests 0x4ACA90 and
**	0x4ACB20 (lines 111 and 120) call the map's const find 0x4ACBD0 out of line (its lower bound
**	inlined): exact (N2, run 2026-12-02) through the inline const member Find_Entry (lookup.h; one layer
**	above the find, this kept in esi: a file-static helper over the map moved the map into esi) with one
**	dead Unknown10.size() after each site (D272, a budget device, no bytes: without it the find inlines,
**	with two or more in Is_Set alone the same code). Tried 2026-10-25 without the dead read: const or not,
**	a local key, a wrapper, an inline helper, the find's address taken earlier, four more inlined finds
**	before them: all inline it. Find
**	0x4AC9F0 (line 104): the map is keyed by the interned name pointer (_Lbound 0x4AD240).
*/
