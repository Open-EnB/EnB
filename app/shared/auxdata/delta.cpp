// Earth & Beyond client (reconstruction): app\shared\auxdata\delta.cpp. Notes at the end of the file.
#include "..\kv_encoder.h"	// delta.h and KVEncoderClass
#include "lookup.h"
#include "..\g_assert.h"
int DeltaUnknownGlobal = DeltaTypeCounter++; int DeltaContainer::UnknownGlobal = DeltaTypeCounter++;
DeltaItem::DeltaItem(const char *name) :  // NAME 2 builder [name 2]
	Name(name),
	FullName(name),
	ChangeState(DELTA_UNSET),
	Parent(0),
	Unknown78(0),
	Unknown7C(0),
	EncoderMask(0x3FF)
{
	Unknown04 = DeltaUnknownGlobal;
}


void DeltaItem::Validate()  // NAME 5 thunk confirmed; was Unknown_18
{
	ChangeState = DELTA_CHANGED;
	On_Validate(this);
}


void DeltaItem::Invalidate()  // NAME 5 thunk confirmed; was Unknown_1C
{
	ChangeState = DELTA_UNSET;
	On_Invalidate(this);
}


void DeltaItem::Clear_Changed()  // NAME 1 neutral: Clear_Changed hits this slot but misses DeltaContainer's
{
	if (Is_Changed()) {
		ChangeState = DELTA_APPLIED;
	}
}

void DeltaItem::Add_Pairs(KVEncoderClass *)  // NAME 5 thunk probable; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
{
}

DeltaContainer *DeltaItem::As_Container()
{
	return 0;
}

bool DeltaItem::Peek_Inv_Data(LinearBuffer &buf, const DurationClass &base)  // NAME 2 builder [buf, base]
{
	if (!Read(buf, base)) {
		return false;
	}
	On_Decode(this);
	return true;
}


bool DeltaItem::Unknown_0C(LinearBuffer &buf)  // NAME 1 neutral [buf 2]
{
	On_Encode(this);
	if (Write(buf)) {
		return true;
	}
	return false;
}


void DeltaItem::On_Change(DeltaItem *delta)  // NAME 5 thunk probable [delta 2]; was Unknown_34
{
	ChangeState++;
	if (Parent) {
		Parent->On_Change(delta);
	}
}


void DeltaItem::On_Decode(DeltaItem *delta)  // NAME 2 builder [delta 2]; was Unknown_3C
{
	ChangeState = DELTA_CHANGED;
	if (Parent) {
		Parent->On_Decode(delta);
	}
}


void DeltaItem::On_Validate(DeltaItem *delta)  // NAME 5 thunk probable [delta 2]; was Unknown_40
{
	ChangeState = DELTA_CHANGED;
	if (Parent) {
		Parent->On_Validate(delta);
	}
}


void DeltaItem::On_Invalidate(DeltaItem *delta)  // NAME 5 thunk probable [delta 2]; was Unknown_44
{
	if (Parent) {
		Parent->On_Invalidate(delta);
	}
}


void DeltaItem::On_Encode(DeltaItem *delta)  // NAME 2 builder [delta 2]; was Unknown_38
{
	if (Parent) {
		Parent->On_Encode(delta);
	}
}


void DeltaItem::Accept(DeltaVisitorClass &visitor)  // NAME 2 builder [visitor]
{
	visitor.Visit(this);
}


void DeltaItem::Set_Parent(DeltaItem *parent, int slot, int &index)  // NAME 2 builder [parent, slot, index]
{
	Parent = parent;
	Unknown78 = slot;
	Unknown7C = index++;
	if (parent) {
		FullName = parent->FullName;
		FullName.Append(Name);
	}
}


DeltaContainer::~DeltaContainer()
{
	if (Lookup != 0) {
		delete Lookup;
	}
}


void DeltaContainer::Initialize()
{
	int index = 0;
	Set_Parent(0, 0, index);
}


void DeltaContainer::Set_Parent(DeltaItem *parent, int slot, int &index)  // NAME 2 builder [parent 2, slot 2, index 2]
{
	int start = index;
	DeltaItem::Set_Parent(parent, slot, index);
	int count = Items.size();	// NAME 2 builder
	for (int i = 0; i < count; i++) {
		Items[i]->Set_Parent(this, i, index);
	}
	Unknown98 = index - start;
}


bool DeltaContainer::Unknown_0C(LinearBuffer &buf)
{
	if (!DeltaItem::Unknown_0C(buf)) {
		return false;
	}
	int count = Items.size();	// NAME 2 builder
	for (int i = 0; i < count; i++) {
		if (!Items[i]->Unknown_0C(buf)) {
			return false;
		}
	}
	return true;
}


bool DeltaContainer::Peek_Inv_Data(LinearBuffer &buf, const DurationClass &base)
{
	if (!DeltaItem::Peek_Inv_Data(buf, base)) {
		return false;
	}
	int count = Items.size();	// NAME 2 builder
	for (int i = 0; i < count; i++) {
		if (!Items[i]->Peek_Inv_Data(buf, base)) {
			return false;
		}
	}
	return true;
}


void DeltaContainer::Clear_Changed()  // NAME 2 builder
{
	if (Is_Changed()) {
		int count = Items.size();	// NAME 2 builder
		for (int i = 0; i < count; i++) {
			Items[i]->Clear_Changed();
		}
	}
	DeltaItem::Clear_Changed();
}


void DeltaContainer::Validate()
{
	if (!Is_Valid()) {
		int count = Items.size();	// NAME 2 builder
		for (int i = 0; i < count; i++) {
			Items[i]->Validate();
		}
	}
	DeltaItem::Validate();
}


void DeltaContainer::Invalidate()
{
	if (Is_Valid()) {
		int count = Items.size();	// NAME 2 builder
		for (int i = 0; i < count; i++) {
			Items[i]->Invalidate();
		}
	}
	DeltaItem::Invalidate();
}


DeltaLookup *DeltaContainer::Get_Lookup()
{
	if (Lookup == 0) {
		Lookup = new DeltaLookup(this);
		G_ASSERT(Lookup);
	}
	return Lookup;
}


void DeltaContainer::Add_Pairs(KVEncoderClass *visitor)  // NAME 5 thunk probable [visitor 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
{
	int count = Items.size();	// NAME 2 builder
	for (int i = 0; i < count; i++) {
		visitor->Add_Child(EncoderMask, Name.Get_String(), Items[i]);
	}
}


void DeltaContainer::Accept(DeltaVisitorClass &visitor)
{
	visitor.Visit(this);
}


void DeltaContainer::Add_Child(DeltaItem *child)  // NAME 2 builder [child]
{
	int index = Items.size();	// NAME 2 builder
	Items.push_back(child);
}


/*
**	Reconstruction notes
**
**	client.exe 0x4A4D40-0x4A6040 (the object between bitset.cpp and delta_interpolator.cpp; its
**	only __FILE__ use is Get_Lookup's assert, on the client's line 227). The functions are in the
**	client's order; ~DeltaItem (0x4A5150) is inline in delta.h, so VC6 emits it after
**	~DeltaContainer, its first user, as the client has it. 0x4A5880-0x4A6040 are the std::vector
**	and std::map instances these functions need (D11).
**
**	DeltaContainer::Clear_Changed (0x4A53A0) calls DeltaItem::Clear_Changed after the if, not inside
**	it: inside, VC6 saves esi/edi in the branch where the client saves them first.
**
**	DeltaContainer::Add_Child (0x4A5670): the unused `index` is what makes it exact. Its inlined
**	size() is dead code, but it spends VC6's inline budget, so the last size() of the inlined
**	insert is called out of line (0x4A58C0) as in the client; without it VC6 inlines that one too
**	(D40; `Items.capacity();` or a dead `if` on size() do the same, `end()`/`begin()` don't).
**
**	The per-class globals are numbered at start-up from the counter DeltaTypeCounter (0xBE3B44): the
**	client's CRT table lists this object's initialisers 0x4A4CE0 (DeltaUnknownGlobal 0xBE3A78) and 0x4A4D10
**	(DeltaContainer::UnknownGlobal 0xBE3A74), `mov eax,[0xBE3B44]; mov [g],eax; inc eax; mov [0xBE3B44],eax`,
**	after the header's _PermStringInit pair and before the constructor 0x4A4D40. delta_money.cpp (0x4A7050),
**	delta_string.cpp (0x4A78C0) and delta_time.cpp (0x4A8120) number theirs the same way. The template
**	classes' globals (DeltaTemplate<T>, DeltaArray<T>, DeltaItemArrayClass<T>) are numbered the same
**	way in the client, one initialiser per object at its end (0x529580 numbers six), but here every
**	aux_roots.h includer would number all thirty of them: they stay zero-initialised until the headers are
**	split as the client's objects see them (XI, 2026-11-17).
*/
