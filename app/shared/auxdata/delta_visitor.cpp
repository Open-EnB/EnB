// Earth & Beyond client (reconstruction): notes at the end of the file
#include "delta.h"
#include <queue>

int DeltaTypeCounter;	// 0xBE3B44 (delta.h)  // NAME 2 builder: the counter the Delta classes' type numbers come from

// PLACEMENT: provisional (D137): no vtable, caller or string names it; a client string or a caller would place it.
class DeltaQueueVisitorClass : public DeltaVisitorClass	// NAME 3 agree qwen+sonnet: neutral, what it does (D10)
{
public:
	void Visit_Breadth_First(DeltaContainer *delta);	// 0x4B0680  // NAME 2: what it does

	std::queue<DeltaItem *> Queue;							// +0x04  // NAME 2: what it holds
};

// @0x4B0680
void DeltaQueueVisitorClass::Visit_Breadth_First(DeltaContainer *delta)
{
	int count = delta->Items.size();	// NAME 2 builder
	for (int i = 0; i < count; i++) {
		DeltaItem *child = delta->Items[i];  // NAME 2 builder [child]
		Queue.push(child);
	}
	while (!Queue.empty()) {
		DeltaItem *child = Queue.front();  // NAME 2 builder [child]
		Queue.pop();
		child->Accept(*this);
	}
}

// @0x4B0860
void DeltaVisitorClass::Visit_Children(DeltaContainer *delta)  // NAME 3 agree qwen+sonnet [delta 2]: as delta.h
{
	int count = delta->Items.size();	// NAME 2 builder
	for (int i = 0; i < count; i++) {  // NAME 2 builder
		delta->Items[i]->Accept(*this);
	}
}

/*
**	Reconstruction notes
**
**	client.exe 0x4B0680-0x4B0A29 (no assert, no __FILE__, no string, no <string> initialiser: the file name is
**	provisional, D137). policy.cpp's object ends with its static initialiser at 0x4B0660; kv_acc.cpp follows at
**	0x4B0A90. In order:
**	* 0x4B0680, a breadth-first walk: the compound's children go into a std::queue (the deque at +0x04, its size at
**	  +0x30), then each is popped and visited. No caller and no vtable refers to it. std::queue, not a bare deque:
**	  its extra inline layer is what leaves two of push_back's three _Construct calls out of line (0x4A6040).
**	* DeltaVisitorClass::Visit_Children 0x4B0860 (delta.h declares it), between the walk and the queue's instance.
**	* deque<DeltaItem *>::_Buyback 0x4B08D0, the queue's instance.
**
**	DeltaTypeCounter (0xBE3B44, delta.h), the counter the Delta classes' per-class globals are numbered from, is
**	this object's: the client's .bss has policy.obj's _PermStringInit at 0xBE3B40 (its initialiser 0x4AE3B0 opens
**	policy's code), this object's at 0xBE3B48 (0x4B0630 opens this code) and kv_encoder.obj's at 0xBE3B4C. By
**	the link's slot rule policy.obj holding both variables would take 0xC bytes, so 0xBE3B44 is here: the
**	counter first, then _PermStringInit, 5 bytes in an 8-byte slot (until 2026-12-16 it was defined in policy.cpp).
*/
