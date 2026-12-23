// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	CordCon's channel (CordChannel) and its pool: the client's object before cordcon.obj
**	(client 0x84DF30-0x84F640). The file's name is not in the client (no assert, no string): cordchannel.cpp by the object order
**	(alphabetical inside a folder: after bandwidthaccounting, before cordcon), NAME 2. Notes at the end.
*/

#include "cordcon.h"
#include <time.h>
// The channels come from a pool of 1024 (0xBF40D8; ObjectPoolClass::Allocate_Object_Memory 0x8563E0
// with blocks of 4 + 1024 x 0x78 bytes).
DEFINE_AUTO_POOL(CordChannel, 1024)

CordChannel::CordChannel()	// 0x84DFC0
{
	NextSeq = 0;
	Index = -1;
	reset();
}

// 0x84E170: the members' constructors, then the copy.
CordChannel::CordChannel(const CordChannel &other)
{
	*this = other;
}

// 0x84E230
CordChannel &CordChannel::operator=(const CordChannel &other)
{
	Copy(other);
	return *this;
}

// 0x84E260: member by member in the client's order (the arrays through wlib's operator=, the receive
// list through clear / getPointer / addTail, the vectors by clear / push_back, their erase / insert out of
// line as the client).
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
	CordMessage *p; int j; ReceiveList.clear();	// NAME 2 builder [p 2, j 2]: the node read and its position
	for (j = 0; j < from.ReceiveList.length(); j++) { from.ReceiveList.getPointer(&p, j); ReceiveList.addTail(*p); }
	unsigned int i;
	Queue.clear();
	for (i = 0; i < from.Queue.size(); i++) {
		Queue.push_back(from.Queue[i]);
	}
	Sent.clear();
	for (i = 0; i < from.Sent.size(); i++) {
		Sent.push_back(from.Sent[i]);
	}
	Index = from.Index;
}

// 0x84E570: reset only, as the client (the records' buffers are not freed: CordMessage's
// destructor leaves them; Free 0x85BEC0 is called where a record is dropped). Out of line, as
// ~CordCon 0x84F8C0 calls it.

CordChannel::~CordChannel()
{
	reset();
}


// 0x84E770: inlined in CordChannel's constructor and destructor. CordCon's constructor and openc call it.

void CordChannel::reset()
{
	Mode = MODE_UNUSED;
	IsClosed = true;
	LastWrite = (unsigned int)time(0);
	Priority = 0;
	MessageCount = 0;
	LastReceivedSeq = NextSequenced = Expected = Delivered = 0;
	Queue.clear();
	ReceiveList.clear();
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
**  - the template instantiations this code needs (vector<CordMessage> 0x84E8A0-0x84EDB0, LinkedList's
**    destructor 0x84EDF0, ArrayList<uint32>, std::copy / fill / copy_backward, CordMessage's
**    operator= 0x84F150, LinkedList::add 0x84F220, ArrayList::get / add 0x84F440 / 0x84F480) sit between
**    reset 0x84E770 and CordCon's constructor 0x84F640: VC6 emits a translation unit's instantiations after
**    its own functions (one cordcon.obj put them after CordCon's code, 0x855D20 in the all trial), so the
**    client's object ends at 0x84F640;
**  - the name sorts between bandwidthaccounting and cordcon in the client's folder order (binary.md §5.6).
*/
static int Unknown_BF40F0[8] = {0};  // NAME 1 neutral: unreferenced, nothing shows its use; client 0xBF40F0 in cordchannel.obj's .bss slot 0xBF40D8-0xBF411C (S 55-57). PLACEMENT: provisional (D137): cordchannel, cordcon, cordmgr or cordmsg (the objects before unknown_85bf30) could own it
