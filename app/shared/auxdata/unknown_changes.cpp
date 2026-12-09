// Earth & Beyond client (reconstruction): the aux-data change table's object, PROVISIONAL file name
// (M1.3). Notes at the end of the file.
// NAME 1 [unknown_changes.cpp]: provisional file name: the object 0x4AB580-0x4AC250 has no assert and no __FILE__
#include "unknown_changes.h"
#include "delta.h"

// ------------------------------------------------------------------------- the visitors

// Mark_Sent(DeltaItem *)'s (vtable 0xAEB2F4): every field below as sent now
class MarkSentVisitorClass : public DeltaVisitorClass  // NAME 3 agree qwen+sonnet; was ChangeSentVisitorClass: describes what it does
{
public:
	MarkSentVisitorClass(DeltaChangeTableClass *table) : Table(table) {}
	virtual void Visit(DeltaContainer *delta);			// 0x4AB7D0
	virtual void Visit(DeltaItem *delta);						// 0x4AB780  // NAME 2 builder [delta 2]

	DeltaChangeTableClass *Table;			// +0x04  // NAME 3 agree qwen+sonnet: describes what it does
};

// the constructor's (vtable 0xAEB300): links the entries as the tree is and counts the leaves
class ChangeBuildVisitorClass : public DeltaVisitorClass  // NAME 2: describes what it does
{
public:
	ChangeBuildVisitorClass(DeltaChangeTableClass *table) : Parent(0), Link(&Head), LeafCount(0), Head(0), Table(table) {}
	virtual void Visit(DeltaContainer *delta);			// 0x4ABA70
	virtual void Visit(DeltaItem *delta);						// 0x4ABA30  // NAME 2 builder [delta 2]

	ChangeEntryClass *Parent;			// +0x04  // NAME 3 agree qwen+sonnet: describes what it does
	ChangeEntryClass **Link;			// +0x08 where the next entry is linked  // NAME 2: describes what it does
	unsigned int LeafCount;					// +0x0C the leaves so far  // NAME 3 agree qwen+sonnet; was Count: describes what it does
	ChangeEntryClass *Head;				// +0x10 the root's entry  // NAME 2: describes what it does
	DeltaChangeTableClass *Table;			// +0x14  // NAME 3 agree qwen+sonnet: describes what it does
};

// Scan's (vtable 0xAEB30C): walks the entries along with the tree
class ScanVisitorClass : public DeltaVisitorClass  // NAME 3 agree qwen+sonnet; was ChangeScanVisitorClass: describes what it does
{
public:
	ScanVisitorClass(ChangeEntryClass *entry) : Entry(entry) {}
	virtual void Visit(DeltaContainer *delta);			// 0x4ABB80  // NAME 2 builder [delta 2]: the visitor's slot for a container
	virtual void Visit(DeltaItem *delta);						// 0x4ABCA0

	ChangeEntryClass *Entry;			// +0x04 the visited field's  // NAME 2: describes what it does
};

// ------------------------------------------------------------------------- the table

void DeltaChangeTableClass::Unsent_Parents(ChangeEntryClass *entry)
{
	for (ChangeEntryClass *parent = entry->Parent; parent != 0; parent = parent->Parent) {
		if (entry->Changed) {
			parent->Changed -= entry->Changed;
			if (parent->Changed) {
				parent->Dirty = true;
			} else {
				parent->Dirty = false;
			}
		}
		if (!entry->Sent) {
			parent->Sent += entry->Size;
		}
	}
}

void DeltaChangeTableClass::Mark_Sent(int id, unsigned int stamp)
{
	ChangeEntryClass *entry = &Entries[id];
	Unsent_Parents(entry);
	entry->Changed = 0;
	entry->Sent = entry->Size;
	entry->First = Time;
	entry->Last = Time;
	entry->Stamp = stamp;
}

void DeltaChangeTableClass::Mark_Sent(DeltaItem *delta)  // NAME 2 builder [delta]
{
	Unsent_Parents(&Entries[delta->Unknown7C]);
	MarkSentVisitorClass visitor(this);
	delta->Accept(visitor);
}

void MarkSentVisitorClass::Visit(DeltaItem *delta)  // NAME 2 builder [delta 2]
{
	Table->Set_Entry_Sent(delta->Unknown7C, delta->ChangeState);
}

void MarkSentVisitorClass::Visit(DeltaContainer *delta)
{
	DeltaChangeTableClass *table = Table;
	ChangeEntryClass *entry = &table->Entries[delta->Unknown7C];
	unsigned int stamp = delta->ChangeState;	// NAME 2 builder [stamp 2]
	entry->Changed = 0;
	entry->Sent = entry->Size;
	entry->First = table->Time;
	entry->Last = table->Time;
	entry->Stamp = stamp;
	entry->Dirty = false;
	Visit_Children(delta);
}

inline ChangeEntryClass *DeltaChangeTableClass::Set_Entry_Sent(int id, unsigned int stamp)	// device (D302): inline-helper, holds 0x4AB780 (written out in the visitor: 0x4AB780 lost; DV5)	// NAME 2 builder [id 2, stamp 2]: what it does
{
	ChangeEntryClass *entry = &Entries[id];
	entry->Changed = 0;
	entry->Sent = entry->Size;
	entry->First = Time;
	entry->Last = Time;
	entry->Stamp = stamp;
	return entry;
}

void DeltaChangeTableClass::Clear_Sent(int id)
{
	ChangeEntryClass *entry = &Entries[id];
	unsigned int sent = entry->Sent;
	Clear_Sent(entry);
	for (ChangeEntryClass *parent = entry->Parent; parent != 0; parent = parent->Parent) {
		parent->Sent -= sent;
	}
}

void DeltaChangeTableClass::Clear_Sent(ChangeEntryClass *entry)
{
	for (ChangeEntryClass *child = entry->FirstChild; child != 0; child = child->Next) {
		if (child->Sent) {
			Clear_Sent(child);
		}
	}
	entry->Sent = 0;
}

DeltaChangeTableClass::DeltaChangeTableClass(DeltaContainer *root) : Root(0), Time(0), Delta(root)
{
	Entries.resize(root->Unknown98, ChangeEntryClass());
	ChangeBuildVisitorClass visitor(this);
	root->Accept(visitor);
	Root = visitor.Head;
}

void ChangeBuildVisitorClass::Visit(DeltaItem *delta)  // NAME 2 builder [delta 2]
{
	ChangeEntryClass *entry = &Table->Entries[delta->Unknown7C];
	entry->Parent = Parent;
	*Link = entry;
	Link = &entry->Next;
	LeafCount++;
}

void ChangeBuildVisitorClass::Visit(DeltaContainer *delta)
{
	ChangeEntryClass *entry = &Table->Entries[delta->Unknown7C];
	entry->Parent = Parent;
	*Link = entry;
	Link = &entry->Next;
	entry->Is_Leaf = false;
	ChangeEntryClass *parent = Parent;
	ChangeEntryClass **link = Link;
	unsigned int count = LeafCount;
	Parent = entry;
	Link = &entry->FirstChild;
	Visit_Children(delta);
	entry->Size = LeafCount - count;
	Parent = parent;
	Link = link;
}

DeltaChangeTableClass::~DeltaChangeTableClass()
{
}

void DeltaChangeTableClass::Scan()
{
	ScanVisitorClass visitor(Root);
	Delta->Accept(visitor);
}

void ScanVisitorClass::Visit(DeltaContainer *delta)
{
	ChangeEntryClass *entry = Entry;
	if (entry->Stamp != delta->ChangeState) {
		Entry = Entry->FirstChild;
		int count = delta->Items.size();	// NAME 2 builder
		for (int i = 0; i < count; i++) {
			if (Entry->Included) {
				delta->Items[i]->Accept(*this);
				entry->Dirty = true;
			}
			Entry = Entry->Next;
		}
		Entry = entry;
		Entry->Stamp = delta->ChangeState;
	}
	ChangeEntryClass *current = Entry;
	if (current->Dirty) {
		unsigned int changed = 0;
		unsigned int first = 0xFFFFFFFF;
		unsigned int last = 0;
		for (ChangeEntryClass *child = current->FirstChild; child != 0; child = child->Next) {
			if (child->Included && child->Changed) {
				changed += child->Changed;
				if (child->First < first) {
					first = child->First;
				}
				if (child->Last > last) {
					last = child->Last;
				}
			}
		}
		current->Changed = changed;
		Entry->First = first;
		Entry->Last = last;
		Entry->Dirty = false;
	}
}

void ScanVisitorClass::Visit(DeltaItem *delta)
{
	if (Entry->Stamp != delta->ChangeState) {
		Entry->Changed = 1;
	}
}

void DeltaChangeTableClass::Exclude(int id)
{
	ChangeEntryClass *entry = &Entries[id];
	if (entry->Included) {
		for (ChangeEntryClass *parent = entry->Parent; parent != 0; parent = parent->Parent) {
			parent->Changed -= entry->Changed;
			if (parent->Changed) {
				parent->Dirty = true;
			} else {
				parent->Dirty = false;
			}
		}
		entry->Included = false;
	}
}

void DeltaChangeTableClass::Include_All()
{
	Include(Root);
}

void DeltaChangeTableClass::Include(ChangeEntryClass *entry)
{
	if (entry == 0) {
		return;
	}
	if (!entry->Included) {
		entry->Included = true;
		for (ChangeEntryClass *parent = entry->Parent; parent != 0; parent = parent->Parent) {
			parent->Stamp = 0;
			parent->Dirty = true;
		}
	} else {
		Include(entry->FirstChild);
	}
	Include(entry->Next);
}

/*
**	Reconstruction notes
**
**	client.exe 0x4AB580-0x4AC250 (no assert, no __FILE__: the file name is provisional, as
**	auxdata.cpp; the user decides the name). The order of the functions is the client's. The
**	entries are kept by field id in a vector (its insert 0x4ABE40 is the STL instance, its
**	destructor's copy 0x4ABE00); the three visitors are local classes with the two Visit slots only.
**	How a field counts as changed: Scan compares each field's ChangeState with the entry's Stamp
**	(DeltaItem::On_Change counts it up on every change; a compound's moves with any field below,
**	so Scan skips a compound whose Stamp is current), and sums Changed, First and Last up the
**	compounds marked Dirty. Not rebuilt: 0x4AB580 (returns +0x0C less +0x08 of its object; no
**	caller found) and the file's PermStringInit static 0x4AB5A0 (permstr.h's, compiled with
**	the include).
*/
