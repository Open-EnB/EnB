// Earth & Beyond client (reconstruction): app\shared\auxdata\encode.cpp. Notes at the end of the file.
#include <string.h>
#include "encode.h"
#include "lookup.h"
#include "linearbu.h"
#include "policy.h"
#include "unknown_changes.h"
#include "..\g_assert.h"

// The pools (mempool.h): the list nodes' 0xBE3AE8 (0x4A8A60), the records' 0xBE3AD0 and 0xBE3AB8
// (0x4A9850, 0x4A98E0)
DEFINE_AUTO_POOL(ItemListNodeClass, 256)  // NAME 2 builder: the pool of the class

UpdateCollectorClass::UpdateCollectorClass(PolicyClass *policy, DeltaChangeTableClass *changes) : Policy(policy), Changes(changes)
{
}

UpdateCollectorClass::~UpdateCollectorClass()
{
}











































// 0x4A8CA0
void UpdateCollectorClass::Visit(DeltaContainer *delta)
{
	unsigned int value = 0;
	int action = Policy->Get_Action(delta->Get_ID(), (int *)&value);	// NAME 2 builder: policy action for delta
	int id = delta->Get_ID();	// NAME 2 builder: delta field index
	switch (action) {
		case 1:
			if (Changes->Is_Sent(id)) {
				Cleared.Add(delta);
				Changes->Clear_Sent(id);
			}
			Changes->Exclude(id);
			return;

		case 3:
		case 4:
		{
			bool changed = Changes->Has_Changed(id);	// NAME 2 builder [changed 2]
			if (Changes->All_Sent(id) && !changed) {
				return;
			}
			if (!Changes->Is_Sent(id) && !changed) {
				Defaulted.Add(delta);
				Changes->Mark_Sent(delta);
				return;
			}
			if (Changes->All_Changed(id, value)) {
				Updated.Add(delta);
				Changes->Mark_Sent(delta);
				return;
			}
		}

		case 2:
			Visit_Children(delta);
			return;

		default:
			G_ASSERT(0);
	}
}





















// 0x4A8E60
void UpdateCollectorClass::Visit(DeltaItem *delta)  // NAME 2 builder [delta 2]
{
	unsigned int value = 0;
	int id = delta->Unknown7C;
	switch (Policy->Get_Action(id, (int *)&value)) {
		case 1:
			if (Changes->Entries[id].Sent > 0) {
				Cleared.Add(delta);
				Changes->Clear_Sent(id);
			}
			Changes->Exclude(id);
			return;

		case 3:
		case 4:
		{
			DeltaChangeTableClass *changes = Changes;
			unsigned int last = delta->ChangeState;	// NAME 2 builder [last 2]
			bool sent = Changes->Entries[id].Sent > 0;	// NAME 2 builder
			bool changed = last != Changes->Entries[id].Stamp;	// NAME 2 builder
			if (sent || changed) {
				if (sent && (!changed || changes->Time - changes->Entries[id].First < value)) {
					return;
				}
				Updated.Add(delta);
				Changes->Mark_Sent(id, delta->ChangeState);
				return;
			}
			Defaulted.Add(delta);
			Changes->Mark_Sent(id, delta->ChangeState);
			return;
		}



		case 2:
			G_ASSERT(0);
			break;


		default:
			G_ASSERT(0);
	}
}



bool RecordCodecClass::Decode(DeltaContainer *root, LinearBuffer &buf, const DurationClass &base)
{
	DeltaLookup *lookup = root->Get_Lookup();	// NAME 2 builder
	int updated = 0;
	if (buf.Read(&updated, 4) != 4) {
		return false;
	}
	for (int i = 0; i < updated; i++) {
		int id = 0;
		if (buf.Read(&id, 4) != 4) {
			return false;
		}
		if (!lookup->Get_Delta(id)->Peek_Inv_Data(buf, base)) {
			return false;
		}
	}
	int defaulted = 0;
	if (buf.Read(&defaulted, 4) != 4) {
		return false;
	}
	for (i = 0; i < defaulted; i++) {
		int id = 0;
		if (buf.Read(&id, 4) != 4) {
			return false;
		}
		lookup->Get_Delta(id)->Validate();
	}
	int cleared = 0;
	if (buf.Read(&cleared, 4) != 4) {
		return false;
	}
	for (i = 0; i < cleared; i++) {
		int id = 0;
		if (buf.Read(&id, 4) != 4) {
			return false;
		}
		lookup->Get_Delta(id)->Invalidate();
	}
	return true;
}

RecordCodecClass RecordCodec;		// 0xBE3AB4 (constructed by 0x4A9190)  // NAME 2 builder


DeltaListSetClass::DeltaListSetClass(DeltaListClass *updated, DeltaListClass *defaulted, DeltaListClass *cleared)
{
	Lists[0] = updated;
	Lists[1] = defaulted;
	Lists[2] = cleared;
}

LinearBuffer *DeltaListSetClass::Write(LinearBuffer *buf)
{
	int count = Lists[0]->Count;
	if (buf->Write(&count, 4) != 4) {
		return 0;
	}
	int id;
	for (ItemListNodeClass *node = Lists[0]->Head; node != 0; node = node->Next) {  // NAME 2 builder
		DeltaItem *delta = node->Delta;  // NAME 2 builder [delta]
		id = delta->Unknown7C;
		if (buf->Write(&id, 4) != 4) {
			return 0;
		}
		if (!delta->Unknown_0C(*buf)) {
			return 0;
		}
	}
	id = Lists[1]->Count;
	if (buf->Write(&id, 4) != 4) {
		return 0;
	}
	for (node = Lists[1]->Head; node != 0; node = node->Next) {
		id = node->Delta->Unknown7C;
		if (buf->Write(&id, 4) != 4) {
			return 0;
		}
	}
	id = Lists[2]->Count;
	if (buf->Write(&id, 4) != 4) {
		return 0;
	}
	for (node = Lists[2]->Head; node != 0; node = node->Next) {
		id = node->Delta->Unknown7C;
		if (buf->Write(&id, 4) != 4) {
			return 0;
		}
	}
	return buf;
}

bool TreeCodecClass::Decode(DeltaContainer *root, LinearBuffer &buf, const DurationClass &base)
{
	Buffer = &buf;
	Base = &base;
	Failed = false;
	root->Accept(*this);
	return Failed;
}

void TreeCodecClass::Visit(DeltaItem *delta)  // NAME 2 builder [delta 2]
{
	switch (Mode) {
		case 0:
			Failed = !static_cast<DeltaItem *>(delta)->Peek_Inv_Data(*Buffer, *Base);
			break;
		case 1:
			delta->Validate();
			break;
		case 2:
			delta->Invalidate();
			break;
	}
}




























































































// The client's form (0x4A9400): early returns; the mode chosen inside "any state"
void TreeCodecClass::Visit(DeltaContainer *delta)
{
	int count = delta->Items.size();	// NAME 2 builder
	bool whole;
	bool updated;
	bool defaulted;
	bool cleared;
	if (!Read_Header(&whole, &updated, &defaulted, &cleared)) {
		Failed = true;
		return;
	}
	if (whole) {
		if (updated) {
			Failed = !static_cast<DeltaItem *>(delta)->Peek_Inv_Data(*Buffer, *Base);
		} else if (defaulted) {
			delta->Validate();
		} else if (cleared) {
			delta->Invalidate();
		} else {
			G_ASSERT(false);
		}
		return;
	}
	int updated_pos = 0;
	int defaulted_pos = 0;
	int cleared_pos = 0;
	int bit_count = 4;
	if (updated) {
		updated_pos = bit_count;
		bit_count += count;
	}
	if (defaulted) {
		defaulted_pos = bit_count;
		bit_count += count;
	}
	if (cleared) {
		cleared_pos = bit_count;
		bit_count += count;
	}
	BitSet bits(bit_count);
	int size = bits.NumBytes;
	if (Buffer->Read(bits.Buffer, size) != size) {
		Failed = true;
		return;
	}
	for (int i = 0; i < count; i++) {
		bool is_updated = updated && bits.Is_Set(updated_pos + i);
		bool is_defaulted = defaulted && bits.Is_Set(defaulted_pos + i);
		bool is_cleared = cleared && bits.Is_Set(cleared_pos + i);
		if (is_updated || is_defaulted || is_cleared) {
			if (is_updated) {
				Mode = 0;
			} else if (is_defaulted) {
				Mode = 1;
			} else {
				Mode = 2;
			}
			delta->Items[i]->Accept(*this);
		}
		if (Failed) {
			return;
		}
	}
}

bool TreeCodecClass::Read_Header(bool *whole, bool *updated, bool *defaulted, bool *cleared)
{
	int pos = Buffer->Get_Position();  // NAME 2 builder
	BitSet bits(4);
	int size = bits.NumBytes;
	if (Buffer->Read(bits.Buffer, size) != size) {
		return false;
	}
	*whole = bits.Is_Set(0);
	*updated = bits.Is_Set(1);
	*defaulted = bits.Is_Set(2);
	*cleared = bits.Is_Set(3);
	if (!*whole) {
		Buffer->Set_Position(pos);
	}
	return true;
}

DEFINE_AUTO_POOL(RecordTableClass::DeltaValueRecordClass, 128)  // NAME 2 builder [DeltaValueRecordClass 2]: the pool of the class
DEFINE_AUTO_POOL(RecordTableClass::DeltaContainerRecordClass, 128)

TreeCodecClass *TreeCodec = NULL;										// 0xBE3B00  // NAME 2: describes what it does
TreeCodecHolderClass TreeCodecHolderClass::TheInstance(TreeCodec);	// 0xBE3AB0 (0x4A9970)	// NAME 2 builder; was Holder: order-fit (D319)

TreeCodecHolderClass::TreeCodecHolderClass(TreeCodecClass *&codec)
{
	Codec = codec = new TreeCodecClass;
}

TreeCodecHolderClass::~TreeCodecHolderClass()
{
	delete Codec;
}



























RecordTableClass::RecordTableClass(int count, DeltaListClass *updated, DeltaListClass *defaulted, DeltaListClass *cleared) :
	Records(0),
	Count(0)
{
	Records = new RecordClass *[count];
	G_ASSERT(Records);
	Count = count;
	memset(Records, 0, count * sizeof(RecordClass *));
	Add(updated, 0);
	Add(defaulted, 1);
	Add(cleared, 2);
}

RecordTableClass::~RecordTableClass()
{
	for (int i = 0; i < Count; i++) {
		if (Records[i] != 0) {
			delete Records[i];
		}
	}
	delete [] Records;
}

DeltaCodecClass *Get_Tree_Codec()
{
	return TreeCodec;
}

int RecordTableClass::Get_Total_Size()
{
	int total = 0;
	for (int i = 0; i < Count; i++) {
		if (Records[i] != 0) {
			total += Records[i]->Unknown_04();
		}
	}
	return total;
}

LinearBuffer *RecordTableClass::Write_All(LinearBuffer *buf)
{
	for (int i = 0; i < Count; i++) {
		if (Records[i] != 0 && !Records[i]->Unknown_08(buf)) {
			return 0;
		}
	}
	return buf;
}







// 0x4A9C30
void RecordTableClass::Add(DeltaListClass *list, int kind)	// NAME 1: which of the three lists (0 updated, 1 defaulted, 2 cleared); the client's asserts name the record index id
{
	for (ItemListNodeClass *node = list->Head; node != 0; node = node->Next) {  // NAME 2 builder
		DeltaItem *delta = node->Delta;  // NAME 2 builder [delta]
		int id = delta->Get_ID();	// NAME 5 assert: Records[id] == 0
		G_ASSERT(Records[id] == 0);
		if (delta->As_Container() != 0) {
			DeltaContainerRecordClass *record = new DeltaContainerRecordClass(delta->As_Container(), true);  // NAME 2 builder
			switch (kind) {
				case 0:
					record->Get_Bits(kind)->Set_All();
					break;
				case 1:
					record->Defaulted.Set_All();
					break;
				case 2:
					record->Cleared.Set_All();
					break;
			}
			Records[id] = record;
		} else {
			Records[id] = new DeltaValueRecordClass(delta, kind == 0);
		}

		G_ASSERT(Records[id]);
		DeltaItem *parent = delta->Parent; int bit = delta->Unknown78;  // NAME 2 builder [parent, bit]
		for (; parent != 0; parent = parent->Parent) {
			int parent_index = parent->Get_ID();	// NAME 2 builder [parent_index]: parent record index
			DeltaContainerRecordClass *record = (DeltaContainerRecordClass *)Records[parent_index];  // NAME 2 builder
			if (record == 0) {
				record = new DeltaContainerRecordClass((DeltaContainer *)parent, false);
				Records[parent_index] = record;


				G_ASSERT(record);
			}
			BitSet *bits = record->Get_Bits(kind);
			if (bits->Is_Set(bit)) {
				break;
			}
			bits->Set(bit);
			bit = parent->Unknown78;
		}
	}
}









int RecordTableClass::DeltaContainerRecordClass::Unknown_04()  // NAME 1 neutral
{
	if (Whole) {
		return 1;
	}
	int bits = 4;
	if (Updated.Any()) {
		bits += Updated.NumBits;
	}
	if (Defaulted.Any()) {
		bits += Defaulted.NumBits;
	}
	if (Cleared.Any()) {
		bits += Cleared.NumBits;
	}
	return bits / 8 + (bits % 8 != 0);
}












bool RecordTableClass::DeltaContainerRecordClass::Unknown_08(LinearBuffer *buf)  // NAME 1 neutral [buf 2]
{
	if (Whole) {
		BitSet b(4);
		b.Set(0);
		if (Updated.Any()) {
			b.Set(1);
		}
		if (Defaulted.Any()) {
			b.Set(2);
		}
		if (Cleared.Any()) {
			b.Set(3);
		}
		G_ASSERT(( (b[1] && b[2]) || (b[2] && b[3]) || (b[1] && b[3] ) ) == false);
		int size = b.NumBytes;
		if (buf->Write(b.Buffer, size) != size) {
			return false;
		}
		if (b[1]) {
			return Compound->Unknown_0C(*buf);
		}
		return true;
	}
	int count = Updated.NumBits;
	int bit_count = 4;
	int updated_pos = 0;
	int defaulted_pos = 0;
	int cleared_pos = 0;
	if (Updated.Any()) {
		updated_pos = bit_count;
		bit_count += count;
	}
	if (Defaulted.Any()) {
		defaulted_pos = bit_count;
		bit_count += count;
	}
	if (Cleared.Any()) {
		cleared_pos = bit_count;
		bit_count += count;
	}
	BitSet b(bit_count);
	if (Updated.Any()) {
		b.Set(1);
		for (int i = 0; i < count; i++) {
			if (Updated.Is_Set(i)) {
				b.Set(updated_pos + i);
			}
		}
	}
	if (Defaulted.Any()) {
		b.Set(2);
		for (int i = 0; i < count; i++) {
			if (Defaulted.Is_Set(i)) {
				b.Set(defaulted_pos + i);
			}
		}
	}
	if (Cleared.Any()) {
		b.Set(3);
		for (int i = 0; i < count; i++) {
			if (Cleared.Is_Set(i)) {
				b.Set(cleared_pos + i);
			}
		}
	}
	int size = b.NumBytes;
	if (buf->Write(b.Buffer, size) != size) {
		return false;
	}
	return true;
}

DeltaListClass::~DeltaListClass()
{
	ItemListNodeClass *node = Head;  // NAME 2 builder
	while (node != 0) {
		ItemListNodeClass *next = node->Next;  // NAME 2 builder
		delete node;
		node = next;
	}
}

// (the node constructor stores Delta before Next: with Next first the tail registers turn by one
// and Count loads after the Tail store)
void DeltaListClass::Add(DeltaItem * const &delta)  // NAME 2 builder [delta]
{
	ItemListNodeClass *node = new ItemListNodeClass(delta);  // NAME 2 builder
	*Tail = node;
	Tail = &(*Tail)->Next;
	Count++;
}

/*
**	Reconstruction notes
**
**	client.exe 0x4A8FD0-0x4AA8C3. The decoders (milestones.md 2.3):
**	* RecordCodecClass::Decode 0x4A8FD0 (vtable 0xAEB29C, the global 0xBE3AB4 made by 0x4A9190):
**	  updated ids (each field's Unknown_10 reads its value), defaulted ids (Validate), cleared
**	  ids (Invalidate), the ids resolved through the root's DeltaLookup.
**	* TreeCodecClass 0x4A9350-0x4A9800 (vtables 0xAEB2AC and, for the DeltaVisitorClass base,
**	  0xAEB2A0; 0x18 bytes, made by TreeCodecHolderClass 0x4A99E0 at start-up, 0x4A9970). Decode
**	  sets Buffer/Base, clears Error and has the root Accept the codec; it returns Error (the record
**	  form returns success: the client's caller 0x4A3FA0 passes either on). Visit(compound) 0x4A9400
**	  reads the 4 header bits (Read_Header 0x4A9710 peeks at them and seeks back unless "whole"),
**	  then either applies one state to the whole compound or reads a bitset of 4 + count bits per
**	  state present and sets Mode before each child's Accept; Visit(leaf) 0x4A9390 applies Mode.
**	* Get_Tree_Codec 0x4A9B80.
**	The encoder's side:
**	* DeltaListSetClass 0x4A91B0 and its record-form writer 0x4A91E0 (the decoder's format).
**	* RecordTableClass (D24; the asserts name Records), size 8: the constructor 0x4A9A70 (line 512:
**	  Records allocated and zeroed, then Add for the three lists with ids 0, 1, 2), the destructor
**	  0x4A9B30, Get_Total_Size 0x4A9BA0 and Write_All 0x4A9BE0 (loops over the records' slots 4
**	  and 8), Add 0x4A9C30 (lines 568, 587, 597): a record per listed field (a compound's whole,
**	  in the list's state), then up the parents a compound record each with the child's bit set,
**	  until a bit is already set.
**	* The records 0x4AA0D0-0x4AA634 (vtables 0xAEB2E4, 0xAEB2C4, 0xAEB2D4) and their pools
**	  (mempool.h's AutoPoolClass: operator new 0x4AA8E0 / 0x4AAA00, Free 0x4AA9C0 / 0x4AAAE0),
**	  the tree-form writer 0x4AA320 (line 660: the assert's bitset is `b`).
**	* DeltaListClass: Add 0x4AA750, the destructor 0x4AA710 (pool 0xBE3AE8, Free 0x4AAB20).
**	Not rebuilt yet: 0x4A8990-0x4A8FC0 (the update collector: vtable 0xAEB290, its constructor
**	0x4A8AF0 and destructor 0x4A8B40, the visits 0x4A8CA0 / 0x4A8E60 with asserts on lines 103 and
**	169, which ask the policy and a per-field change table, 0x4AB660-0x4ABCD0).
**
**	* Order-fit names (D319): TheInstance, RecordCodec, DeltaContainerRecordClass, DeltaValueRecordClass and
**	  ItemListNodeClass put the object's .bss in the client's order together. The container's record takes the client's
**	  name of the field it holds (DeltaContainer); the other is the record of one field's value.
**	  Tried: 342 and 360 names for them (before the nesting), 154 for the node, 28 for the codec, 96 for the static member. The thunk slots of the classes confirm none of them.
**	  The record classes are nested in RecordTableClass since 2027-01-01: the client emits their in-class bodies, then
**	  their deleting destructors, then the implicit destructors (0x4AA140, 0x4AA1F0), as VC6 does for classes of
**	  one outer class. That the outer class is the table is inferred (it owns the records); the .bss order holds with
**	  it. ItemListNodeClass stands behind the table, or its pool's Free (0x4AAB20) comes ahead of the records' pools.
**	  The size is then 0x54 where the client's spacing shows 0x58..0x5A: 4 to 6 bytes behind TreeCodec (from 0xBE3B04)
**	  that no fixup of the client reaches: Unknown_BE3B04 below, nothing shows what it is.
*/
static int Unknown_BE3B04 = 0;  // NAME 1 neutral: unreferenced, nothing shows its use; client 0xBE3B04 in encode.obj's .bss slot 0xBE3AB0-0xBE3B1C (S 88-90). PLACEMENT: provisional (D137): encode or an object without .bss of ours before unknown_changes could own it
