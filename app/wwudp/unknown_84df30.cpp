// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	CordCon's channel (CordChannel) and its pool: the client's object before cordcon.obj
**	(client 0x84DF30-0x84F640). The file's name is not in the client (no assert, no string): provisional
**	(interim, D137). Notes at the end.
*/

#include "cordcon.h"
#include <time.h>
// The channels come from a pool of 1024 (0xBF40D8; ObjectPoolClass::Allocate_Object_Memory 0x8563E0
// with blocks of 4 + 1024 x 0x78 bytes).
DEFINE_AUTO_POOL(CordChannel, 1024)

// Reset's body, inlined into the constructor and the destructor as the client does (Reset itself is kept
// out of line below, where the CordCon constructor and openc call it).
static inline void Reset_Channel(CordChannel *c)	// NAME 2: Reset's body
{
	c->Mode = 0;
	c->IsClosed = true;
	c->LastWrite = (unsigned int)time(0);
	c->Priority = 0;
	c->MessageCount = 0;
	c->Delivered = 0;
	c->Expected = 0;
	c->NextSequenced = 0;
	c->LastReceivedSeq = 0;
	c->Queue.clear();
	c->ReceiveList.Clear();
	c->Sent.clear();
	c->ToAck.clear();
	c->ResendRequests.clear();
}

CordChannel::CordChannel()	// 0x84DFC0
{
	NextSeq = 0;
	Index = -1;
	Reset_Channel(this);
}

// 0x84E170: the members' constructors, then the copy.
CordChannel::CordChannel(const CordChannel &other)
{
	Copy(other);
}

// 0x84E230
CordChannel &CordChannel::operator=(const CordChannel &other)
{
	Copy(other);
	return *this;
}

// Sent's count in Copy, a layer over size(): the client calls vector::size() out of line there (both
// loop tests) and inlines Queue's.
static inline unsigned int Message_Count(const std::vector<CordMessage> &messages)	// device (D302): inline-helper, holds 0x84E260  // NAME 2 builder [messages 2]: what it returns
{
	return messages.size();
}

// 0x84E260: member by member in the client's order (the arrays through wlib's operator=, Incoming
// through Clear / getPointer / Add, the vectors by clear / push_back, their erase / insert out of line as
// the client); exact only with Sent's loop tests through Message_Count and one dead size() read after the
// loop (D302 devices: no real form found), which send its size() and push_back's insert out of line as the client.
void CordChannel::Copy(const CordChannel &other)
{
	if (this == &other) {
		return;
	}
	CordChannel &from = (CordChannel &)other;
	Mode = from.Mode;
	LastWrite = from.LastWrite;
	NextSeq = from.NextSeq;
	Priority = from.Priority;
	MessageCount = from.MessageCount;
	Delivered = from.Delivered;
	Expected = from.Expected;
	NextSequenced = from.NextSequenced;
	LastReceivedSeq = from.LastReceivedSeq;
	ToAck = from.ToAck;
	ResendRequests = from.ResendRequests;
	IsClosed = from.IsClosed;
	CordMessage *p; int j; ReceiveList.Clear();
	for (j = 0; j < from.ReceiveList.Entries; j++) { from.ReceiveList.getPointer(&p, j); ReceiveList.Add_Tail(*p); }
	unsigned int i;
	Queue.clear();
	for (i = 0; i < from.Queue.size(); i++) {
		Queue.push_back(from.Queue[i]);
	}
	Sent.clear();
	for (i = 0; i < Message_Count(from.Sent); i++) {
		Sent.push_back(from.Sent[i]);
	}
	(void)from.Sent.size();	// device (D302): dead-read, holds 0x84E260
	Index = from.Index;
}

// 0x84E570: Reset only, as the client (the records' buffers are not freed: CordMessage's
// destructor leaves them; Free 0x85BEC0 is called where a record is dropped). Out of line, as
// ~CordCon 0x84F8C0 calls it.

CordChannel::~CordChannel()
{
	Reset_Channel(this);
}


// 0x84E770: out of line in CordCon's constructor and openc, as the client calls it (CordChannel's
// constructor and destructor inline Reset_Channel).

void CordChannel::Reset()
{
	Mode = 0;
	IsClosed = true;
	LastWrite = (unsigned int)time(0);
	Priority = 0;
	MessageCount = 0;
	Delivered = 0;
	Expected = 0;
	NextSequenced = 0;
	LastReceivedSeq = 0;
	Queue.clear();
	ReceiveList.Clear();
	Sent.clear();
	ToAck.clear();
	ResendRequests.clear();
}


/*
** Notes.
**
** Why a file of its own (the client's evidence, image builder IM9, binary.md §5.7):
**  - the client's CRT table (.CRT$XCU) lists the pool's initialiser 0x84DF30 and <string>'s guard 0x856870
**    with no zero slot after them; the incremental link pads each object's contribution by S / 5 bytes
**    (rounded up to 4), so an 8-byte contribution (one object with both) gets one zero (nav_list_builder.obj's
**    allocator and guard, the same code forms, keep theirs at 0xB6CD10). Two 4-byte contributions get none:
**    two objects, the pool's and cordcon.cpp's (which ends with the guard);
**  - the template instantiations this code needs (vector<CordMessage> 0x84E8A0-0x84EDB0, CordListClass's
**    destructor 0x84EDF0, ArrayList<unsigned>, std::copy / fill / copy_backward, CordMessage's
**    operator= 0x84F150, CordListClass::Add 0x84F220, ArrayList::get / add 0x84F440 / 0x84F480) sit between
**    Reset 0x84E770 and CordCon's constructor 0x84F640: VC6 emits a translation unit's instantiations after
**    its own functions (one cordcon.obj put them after CordCon's code, 0x855D20 in the all trial), so the
**    client's object ends at 0x84F640;
**  - the name sorts between bandwidthaccounting and cordcon in the client's folder order (binary.md §5.6).
*/
