// Earth & Beyond client (reconstruction): app\shared\px.cpp. Notes at the end of the file.
#define ENABLE_WWPROFILE
#include "px.h"
#include "..\shared\g_assert.h"
#include "wwprofile.h"
#include <stdio.h>
#include <string.h>
#include <vector>
#include <algorithm>



















































































































// 0x44B760
PxEnd::PxEnd(PxBox *box, EndType type) :	// NAME 2 builder [box 2, type 2]: the header's
	Box(box),
	Pos(0.0f, 0.0f, 0.0f),
	Type(type)
{
	memset(Next, 0, sizeof(Next));
	memset(Prev, 0, sizeof(Prev));
}

// 0x44B7B0
PxEnd::~PxEnd()  // NAME 2 builder: the class's
{
}

// 0x44B7D0
PxBox::PxBox(void *owner) :	// NAME 2 builder [owner 2]: the header's
	List(NULL),
	Owner(owner),
	High(NULL),
	Low(NULL),
	Self(0),
	Test(-1),
	Mask(0)
{
	High = new PxEnd(this, PxEnd::HIGH);
	Low = new PxEnd(this, PxEnd::LOW);
}

// 0x44B930
PxBox::PxBox(void *owner, const PxBox &src) :	// NAME 2 builder [owner 2, src 2]: the header's
	List(NULL),
	Owner(owner),
	High(NULL),
	Low(NULL),
	Self(src.Self),
	Test(src.Test),
	Mask(src.Mask)
{
	High = new PxEnd(this, PxEnd::HIGH);
	Low = new PxEnd(this, PxEnd::LOW);
}

// 0x44BA20
PxBox::~PxBox()  // NAME 2 builder: the class's
{
	delete High;
	delete Low;
	Low = NULL;
	High = NULL;
}

// 0x44BA70
void PxBox::Get_Corners(Vector3 *low, Vector3 *high) const
{
	FAIL_IF(!(low && high)) return;
	*low = Low->Pos;
	*high = High->Pos;
}

// 0x44BAF0
void PxBox::On_Enter(PxBox *b)
{
	printf("PxBox::On_Enter(this=%p, b=%p)\n", this, b);
}

// 0x44BB20
void PxBox::On_Exit(PxBox *b)
{
	printf("PxBox::On_Exit (this=%p, b=%p)\n", this, b);
}

// 0x44BB50
void PxBox::Remove()
{
	FAIL_IF(!List) return;
	List->Remove(this);
}

// 0x44BB90
void PxBox::Set_Self(int self)
{
	if (List) List->Set_Self(this, self);
	else Self = self;
}

// 0x44BBD0
// Delegates to the inlined Set_Test_Mask: the client reads Mask before testing List, and the
// else branch's Mask = Mask stores nothing (the client stores Test only).
void PxBox::Set_Test(int test)
{
	Set_Test_Mask(test, Mask);
}

// 0x44BC10
// Delegates to the inlined Set_Test_Mask: the client reads Test before testing List, and the
// else branch's Test = Test stores nothing (the client stores Mask only).
void PxBox::Set_Interest(int mask)  // NAME 5 thunk probable [mask 2]
{
	Set_Test_Mask(Test, mask);
}

// 0x44BC50
void PxBox::Set_Test_Mask(int test, int mask)
{
	if (List) List->Set_Test_Mask(this, test, mask);
	else { Test = test; Mask = mask; }
}








// 0x44BC90
void PxBox::Set_Corners(const Vector3 &low, const Vector3 &high)
{
	FAIL_IF(!low.Is_Valid()) return;
	FAIL_IF(!high.Is_Valid()) return;

	Vector3 new_low = low;
	Vector3 new_high = high;
	for (int i = 0; i < 3; i++) {


		FAIL_IF(new_low[i] > new_high[i]) {
			float temp = new_low[i];
			new_low[i] = new_high[i];
			new_high[i] = temp;
		}
	}

	if (List) {
		List->Set_Corners(this, new_low, new_high);
	} else {
		Vector3 &lp = Low->Pos; lp.X = new_low.X; lp.Y = new_low.Y; lp.Z = new_low.Z;
		Vector3 &hp = High->Pos; hp.X = new_high.X; hp.Y = new_high.Y; hp.Z = new_high.Z;
	}
}

static bool Overlap(PxBox *a, PxBox *b)  // NAME 2: what it tests
{
	for (int i = 0; i < 3; i++) {
		if (b->High->Pos[i] < a->Low->Pos[i] || a->High->Pos[i] < b->Low->Pos[i]) {
			return(false);
		}
	}
	return(true);
}

// 0x44BE90
PxList::PxList() :
	PxEnd(NULL, LOW),
	Unknown2C(0),
	Updating(false)
{
	for (int i = 0; i < 3; i++) {
		Next[i] = this;
		Prev[i] = this;
	}
}

// 0x44BF00
PxList::~PxList()
{
	FAIL_IF(!Is_Empty()) {
		Remove_All();
	}
	for (int i = 0; i < 3; i++) {
		Prev[i] = NULL;
		Next[i] = NULL;
	}
}


// 0x44BFC0
void PxList::Insert(PxBox *box)
{
	WWPROFILE("PxList::Insert");
	FAIL_IF(!box) return;


	FAIL_IF(box->List) return;

	Updating = true;
	for (int i = 0; i < 3; i++) {
		PxEnd *low = box->Low;
		PxEnd *end = Next[i];
		float pos = low->Pos[i];
		while (end != this && end->Pos[i] < pos) {
			end = end->Next[i];
		}
		low->Prev[i] = end->Prev[i];
		low->Next[i] = end;
		end->Prev[i]->Next[i] = low;
		end->Prev[i] = low;

		PxEnd *high = box->High;
		pos = high->Pos[i];
		while (end != this && end->Pos[i] <= pos) {
			end = end->Next[i];
		}
		high->Prev[i] = end->Prev[i];
		high->Next[i] = end;
		end->Prev[i]->Next[i] = high;
		end->Prev[i] = high;
	}
	box->List = this;

	for (PxEnd *end = Next[0]; end != box->High; end = end->Next[0]) {
		if (end->Type == LOW) {
			PxBox *other = end->Box;
			if (other != box) {
				bool box_wants = box->Wants(other);
				bool other_wants = other->Wants(box);
				if (box_wants || other_wants) {
					if (Overlap(box, other)) {
						if (box_wants) box->On_Enter(other);
						if (other_wants) other->On_Enter(box);
					}
				}
			}
		}
	}
	Updating = false;
}





















































// 0x44C2E0
// (exact: the overlap test's registers came right with the file's later helpers, no change of its own)
void PxList::Remove(PxBox *box)
{
	FAIL_IF(!box) return;


	FAIL_IF(box->List != this) return;

	Updating = true;
	for (PxEnd *end = box->High->Prev[0]; end != this; end = end->Prev[0]) {
		if (end->Type == LOW) {
			PxBox *other = end->Box;
			if (box != other) {
				bool box_wants = box->Wants(other);
				bool other_wants = other->Wants(box);
				if (box_wants || other_wants) {
					if (Overlap(box, other)) {
						if (box_wants) box->On_Exit(other);
						if (other_wants) other->On_Exit(box);
					}
				}
			}
		}
	}

	for (int i = 0; i < 3; i++) {
		PxEnd *low = box->Low;
		low->Prev[i]->Next[i] = low->Next[i];
		low->Next[i]->Prev[i] = low->Prev[i];
		low->Prev[i] = NULL;
		low->Next[i] = NULL;
		PxEnd *high = box->High;
		high->Prev[i]->Next[i] = high->Next[i];
		high->Next[i]->Prev[i] = high->Prev[i];
		high->Prev[i] = NULL;
		high->Next[i] = NULL;
	}
	box->List = NULL;
	Updating = false;
}

// 0x44C4E0
void PxList::Remove_All()
{
	Updating = true;
	while (Next[0] != this) {
		Remove(Next[0]->Box);
	}
	Updating = false;
}





























// 0x44C520
// (exact: the overlap test's registers came right with the file's later helpers, no change of its own)
void PxList::Set_Self(PxBox *box, int self)
{
	FAIL_IF(!box) return;
	if (box->Self == self) return;

	Updating = true;
	int old_self = box->Self;
	for (PxEnd *end = box->High->Prev[0]; end != this; end = end->Prev[0]) {
		if (end->Type == LOW) {
			PxBox *other = end->Box;
			if (other != box) {
				bool wanted = (old_self & other->Mask) == other->Test;
				bool now_wanted = (self & other->Mask) == other->Test;
				if (wanted != now_wanted) {
					if (Overlap(box, other)) {
						if (wanted) {
							other->On_Exit(box);
						} else {
							box->Self = self;
							other->On_Enter(box);
							box->Self = old_self;
						}
					}
				}
			}
		}
	}
	box->Self = self;
	Updating = false;
}










































// 0x44C690
// (exact: the overlap test's registers came right with the file's later helpers, no change of its own)
void PxList::Set_Test_Mask(PxBox *box, int test, int mask)
{
	FAIL_IF(!box) return;
	if (box->Test == test && box->Mask == mask) return;

	Updating = true;
	int old_test = box->Test;
	int old_mask = box->Mask;
	for (PxEnd *end = box->High->Prev[0]; end != this; end = end->Prev[0]) {
		if (end->Type == LOW) {
			PxBox *other = end->Box;
			if (other != box) {
				bool wanted = (other->Self & old_mask) == old_test;
				bool now_wanted = (other->Self & mask) == test;
				if (wanted != now_wanted) {
					if (Overlap(box, other)) {
						if (wanted) {
							box->On_Exit(other);
						} else {
							box->Test = test;
							box->Mask = mask;
							box->On_Enter(other);
							box->Test = old_test;
							box->Mask = old_mask;
						}
					}
				}
			}
		}
	}
	box->Test = test;
	box->Mask = mask;
	Updating = false;
}

static bool Overlap(const Vector3 &alow, const Vector3 &ahigh, const Vector3 &blow, const Vector3 &bhigh)  // NAME 2: Overlap(a, b) over corners
{
	for (int i = 0; i < 3; i++) {
		bool overlaps;  // NAME 2 builder [overlaps]: the intervals intersect on this axis
		const bool before = bhigh[i] < alow[i];  // NAME 2 builder [before]: the second interval ends before the first
		if (before != false) {
			overlaps = false;
		} else {
			const bool after = ahigh[i] < blow[i];  // NAME 2 builder [after]: the second interval starts after the first
			if (after != false) {
				overlaps = false;
			} else {
				overlaps = true;
			}
		}
		if (overlaps) {
			continue;
		} else {
			return false;
		}
	}
	return(true);
}

static void Move(PxEnd *&corner, PxEnd *next, int i, const float &value)  // NAME 2 builder [Move 2, corner 2, next 2, i 2, value 2]: relink the moving end before next and set its coordinate
{
	PxEnd *const e = corner;  // NAME 2 builder [e]: the end being unlinked
	e->Prev[i]->Next[i] = e->Next[i];
	e->Next[i]->Prev[i] = e->Prev[i];
	e->Prev[i] = next->Prev[i];
	e->Next[i] = next;
	next->Prev[i]->Next[i] = e;
	next->Prev[i] = e;
	corner->Pos[i] = value;
}

inline void PxBoxAccess::Enter(PxBox *box, PxBox *other, bool box_wants, bool other_wants)  // NAME 3 agree qwen+sonnet [box 2, other 2, box_wants 2, other_wants 2]: the On_Enter pair
{
	if (box_wants != false) {
		box->On_Enter(other);
	}
	if (other_wants == false) {
		return;
	} else {
		other->On_Enter(box);
	}
}

inline void PxBoxAccess::Exit(PxBox *box, PxBox *other, bool box_wants, bool other_wants)  // NAME 2 builder [box 2, other 2, box_wants 2, other_wants 2]: the On_Exit pair
{
	if (box_wants != false) {
		box->On_Exit(other);
	}
	if (other_wants == false) {
		return;
	} else {
		other->On_Exit(box);
	}
}

static struct NotifiedList : public std::vector<PxBox *> {} Notified;  // NAME 3 agree qwen+sonnet; was PxBoxVector: the boxes a corner change has already reported; the wrapper's name too (notes)

static bool Notify_Once(PxBox *b)  // NAME 2: what it does (the five lower_bound + insert sites)
{
	const std::vector<PxBox *>::iterator first = Notified.begin();  // NAME 2 builder [first]: start of the sorted range
	const std::vector<PxBox *>::iterator it = std::lower_bound(first, Notified.end(), b);  // NAME 2 builder [it]: first position at which b can appear
	bool insert;  // NAME 2 builder [insert]: not yet reported
	const std::vector<PxBox *>::iterator last = Notified.end();  // NAME 2 builder [last]: the end tested after lower_bound
	if (it == last) {
		insert = true;
	} else {
		if (*it == b) {
			insert = false;
		} else {
			insert = true;
		}
	}
	if (insert != false) {
		Notified.insert(it, b);
		return true;
	} else {
		return false;
	}
}

// 0x44C900
void PxList::Set_Corners(PxBox *box, const Vector3 &low, const Vector3 &high)
{
	WWPROFILE("PxList::Set_Corners");
	Updating = true;
	Vector3 old_low = box->Low->Pos;
	Vector3 old_high = box->High->Pos;
	Notify_Once(box);

	for (int i = 0; i < 3; i++) {
		PxEnd *end;
		if (low[i] < old_low[i]) {
			PxEnd *neighbor = box->Low->Prev[i];  // NAME 2 builder [neighbor]: the adjacent end for the crossing test
			if (!(neighbor == this || neighbor->Pos[i] < low[i])) {
				for (end = box->Low->Prev[i]; end != this && end->Pos[i] >= low[i]; end = end->Prev[i]) {
					if (end->Type != HIGH) continue;
					PxBox *other = end->Box;  // NAME 2 builder [other]: owner of the crossed end
					bool other_wants = other->Wants(box);  // NAME 2 builder [other_wants]: its mask test
					bool box_wants = box->Wants(other);  // NAME 2 builder [box_wants]: moving box mask test
					if ((other_wants || box_wants) && Overlap(other->Low->Pos, other->High->Pos, low, high) && Notify_Once(other))
						PxBoxAccess::Enter(box, other, box_wants, other_wants);
				}
				Move(box->Low, end->Next[i], i, low[i]);
			} else
				box->Low->Pos[i] = low[i];
		} else {
			PxEnd *neighbor = box->Low->Next[i];  // NAME 2 builder [neighbor]: the adjacent end for the crossing test
			if (!(neighbor == this || neighbor->Pos[i] >= low[i])) {
				float value = low[i];  // NAME 2 builder [value]: position held during the walk
				for (end = box->Low->Next[i]; end != this && end->Pos[i] < value; end = end->Next[i]) {
					if (end->Type != HIGH) continue;
					PxBox *other = end->Box;  // NAME 2 builder [other]: owner of the crossed end
					bool other_wants = other->Wants(box);  // NAME 2 builder [other_wants]: its mask test
					bool box_wants = box->Wants(other);  // NAME 2 builder [box_wants]: moving box mask test
					if ((other_wants || box_wants) && Overlap(old_low, old_high, other->Low->Pos, other->High->Pos) && Notify_Once(other))
						PxBoxAccess::Exit(box, other, box_wants, other_wants);
				}
				Move(box->Low, end, i, value);
			} else
				box->Low->Pos[i] = low[i];
		}
		if (high[i] < old_high[i]) {
			PxEnd *neighbor = box->High->Prev[i];  // NAME 2 builder [neighbor]: the adjacent end for the crossing test
			if (neighbor == this || neighbor->Pos[i] <= high[i])
				box->High->Pos[i] = high[i];
			else {
				float value = high[i];  // NAME 2 builder [value]: position held during the walk
				for (end = box->High->Prev[i]; end != this && end->Pos[i] > value; end = end->Prev[i]) {
					if (end->Type != LOW) continue;
					PxBox *other = end->Box;  // NAME 2 builder [other]: owner of the crossed end
					bool other_wants = other->Wants(box);  // NAME 2 builder [other_wants]: its mask test
					bool box_wants = box->Wants(other);  // NAME 2 builder [box_wants]: moving box mask test
					if ((other_wants || box_wants) && Overlap(old_low, old_high, other->Low->Pos, other->High->Pos) && Notify_Once(other))
						PxBoxAccess::Exit(box, other, box_wants, other_wants);
				}
				Move(box->High, end->Next[i], i, value);
			}
		} else {
			PxEnd *neighbor = box->High->Next[i];  // NAME 2 builder [neighbor]: the adjacent end for the crossing test
			if (neighbor == this || neighbor->Pos[i] > high[i])
				box->High->Pos[i] = high[i];
			else {
				for (end = box->High->Next[i]; end != this && end->Pos[i] <= high[i]; end = end->Next[i]) {
					if (end->Type != LOW) continue;
					PxBox *other = end->Box;  // NAME 2 builder [other]: owner of the crossed end
					bool other_wants = other->Wants(box);  // NAME 2 builder [other_wants]: its mask test
					bool box_wants = box->Wants(other);  // NAME 2 builder [box_wants]: moving box mask test
					if ((other_wants || box_wants) && Overlap(other->Low->Pos, other->High->Pos, low, high) && Notify_Once(other))
						PxBoxAccess::Enter(box, other, box_wants, other_wants);
				}
				Move(box->High, end, i, high[i]);
			}
		}
	}
	Notified.clear();
	Updating = false;
}






// 0x44D210
void PxList::Dump()
{
	for (int i = 0; i < 3; i++) {
		printf("Axis %d\n", i);
		for (PxEnd *end = Next[i]; end != this; end = end->Next[i]) {
			printf("  Type  = %s\n", (end->Type == HIGH) ? "HIGH" : "LOW");
			printf("  Box   = %p\n", end->Box);
			printf("  Self  = %d\n", end->Box->Self);
			printf("  Test  = %d\n", end->Box->Test);
			printf("  Mask  = %d\n", end->Box->Mask);
			printf("  Pos   = %f\n", end->Pos[i]);
			printf("\n");
		}
	}
}

// 0x44D320
bool PxList::Is_Sorted()
{
	for (int i = 0; i < 3; i++) {
		for (PxEnd *end = Next[i]; end != this; end = end->Next[i]) {
			PxEnd *next = end->Next[i];
			if (next != this && next->Pos[i] < end->Pos[i]) {
				return(false);
			}
		}
	}
	return(true);
}

/*
** Notes
**
** px.cpp is client 0x44B760-0x44D740, after dynamic_obj.cpp and before px_box_list.cpp (0x44D740 on). Its __FILE__
** is pushed by every FAIL_IF here (asserts.txt files the first one, '!(low && high)' 0x44BA70, under
** dynamic_obj.cpp). The class names PxBox and PxList are the client's (their profile and debug strings); PxEnd, the
** member names other than List and the header name are provisional (the dump's labels name Box, Self, Test, Mask,
** Pos and the LOW / HIGH type).
**
** The file creates its own .pch (/YX), and its first five functions stand at lines 126-176, right ahead of the first
** asserted one (line 180), not at the top: line numbers from 128 on take two bytes more of IL each, and only with
** them is WWMath::Is_Valid_Float 0x44C2B0 (wwmath.h) parsed ahead of PxList::Remove 0x44C2E0, as in the client
** (tools/vc6/emitorder.py: 38 bytes to spare; 82 short with the functions at lines 11-61). What filled lines 1-125 is not known.
** A sweep and prune: PxList is the sentinel of three sorted, doubly linked lists of box ends (one per axis). Insert
** links a box's two ends into each axis, then reports every overlapping box along x; Remove reports the overlaps
** ending and unlinks it. Set_Corners moves each end past its neighbours one axis at a time: a low end moving down
** or a high end moving up can start an overlap (On_Enter), the opposite moves can end one (On_Exit); the static
** Notified vector keeps each other box to one report per call. Set_Self / Set_Test_Mask report the overlaps whose
** filter result changes. A box reports b only when (b->Self & Mask) == Test.
**
** Notified's initialiser 0x44C840 calls a no-argument constructor 0x44C8D0 out of line and its atexit stub
** 0x44C870 tail-jumps to the destructor 0x44C890 (both emitted right after the stub): the implicit constructor and
** destructor of a class over the vector (NotifiedList, its name provisional), which VC6 keeps out of a $E where a
** bare vector's inline. The vector<PxBox *> members 0x44D370-0x44D6D0 (insert, lower_bound, clear and their helpers) are this file's
** instances. 0x44D040, between Set_Corners and Dump, is not px.cpp's (PX2): it is the implicit copy constructor of
** a 0x5C-byte structure (std::strings at +0x00, +0x10, +0x24, +0x34, ints at +0x20, +0x44, +0x48, a bool at +0x4C,
** a vector of 4-byte elements at +0x50), called only from 0x4708F0 (a template instance in the no-file stretch
** after rs_track.cpp), whose callers 0x5FA0B0, 0x5FA5F0 and 0x600000 are ui_registration.cpp's. Both carry an
** unusual tail of padding (0x94 bytes after 0x44D040, 0x25C after 0x4708F0, against px.cpp's usual 0x0E): the
** incremental linker (the client's thunks show /INCREMENTAL) put them in free space left by a relink.
*/
