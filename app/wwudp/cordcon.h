// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\wwudp\cordcon.h (name assumed from cordcon.cpp)
**
**	CordCon: one EA-UDP connection (the client's "CORD" data connection after the SYN1/ACK1/
**	SYN2/ACK2 handshake that CordMgr runs). The class and method names are the client's
**	(profile labels 'CordCon::handlePacket' ..., the assert 'Udp_ == NULL'); member names other
**	than Udp_ are descriptive.
**
**	The datagram on the wire (CordCon::buildHeader 0x8551F0, examinePacket 0x8514D0):
**	  0     type: 4 from the server, 5 from the client (CordMgr::Pump dispatches 0..6 on it)
**	  1-2   session id (big-endian)
**	  3-4   the sender's datagram counter (big-endian; CordCon +0x8C): part of the RC4 key
**	  5-8   CRC-32 (0x8B3EC0: reflected table 0xEDB88320, init 0xFFFFFFFF, no final xor) of the
**	        whole datagram with this field zero; big-endian
**	  9     flags: bit 0 an ack list follows, bit 1 closing
**	  10    (bit 0) the number of ack entries
**	  then  one header byte (< 0x65; CordCon +0x90 out, +0x94 in), the ack entries
**	        {kind (0 ack, 1 resend request, 2 everything up to), channel, seq}, then blocks to
**	        the end: {size, channel, seq, type (channel mode | flags << 4), [fragment index]}.
**	        size and channel take 1 byte below 0x80, else 2 (top bit set); seq 2 bytes below
**	        0x8000, else 4 (top bit set). Fragments are 200 bytes.
**	Bytes 5 to the end are RC4-encrypted (PACKET_ENCRYPTION_OFFSET 5) with a fresh key per datagram:
**	the session key (8 bytes), the encrypted length (4), the datagram counter (2), 0 (2)
**	(CordCon::Encrypt_Data 0x854D00, WWLib's RC4Class).
**
**	Layout: the client's, member for member (CordCon 0xC0 bytes, constructor 0x84F640; the channel
**	0x78, constructor 0x84DFC0; the message records 0x30), from the constructors and the code
**	that uses them. The client's lists are WWOnline's wlib LinkedList / ArrayList, inlined
**	(the bounds-checked get with a cached cursor); the arrays are wlib's ArrayList (D73), CordListClass
**	below is a stand-in for LinkedList with its layout.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef CORDCON_H  // NAME 2 d24 [cordcon.h]: header name assumed from the client's cordcon.cpp
#define CORDCON_H

#include <vector>
#include <string.h>
#include "mempool.h"
#include "..\..\libs\wwonline\wlib\arraylist.h"	// after mempool.h: WWLib's bittype.h first (wstypes.h)
#include "..\..\libs\wwonline\wlib\xtime.h"

class UDP;

#define PACKET_ENCRYPTION_OFFSET	5		// the client's assert 'datalen < PACKET_ENCRYPTION_OFFSET'
#define CORD_FRAGMENT_SIZE			200	// NAME 2 [CORD_FRAGMENT_SIZE]: the fragment size in write 0x850C70 / examinePacket
// The datagram header (10 bytes, big-endian; the layout above), read and written through a packed
// struct as Westwood's wire headers are (Generals' TransportMessageHeader): handlePacket 0x851AE0's
// counter read through it gives the client's registers, where the cast offset does not.
#pragma pack(push, 1)
struct CordHeader	// NAME 2 [CordHeader]: what it is (the client has no name)
{
	uint8	Type;		// NAME 2: 4 from the server, 5 from the client
	uint16	Session;	// NAME 2: the session id
	uint16	Counter;	// NAME 2: the sender's datagram counter
	uint32	CRC;		// NAME 2: CRC-32 of the datagram with this field 0
	uint8	Flags;		// NAME 2: bit 0 an ack list follows, bit 1 closing
};
#pragma pack(pop)

// The datagram's first byte. SYN1 .. ACK2 and GO_AWAY are named by the client's profile labels
// (CordMgr::Process_SYN1_Packet ... Process_Go_Away_Packet), dispatched on 0..6 in CordMgr::Pump.
enum CORD_PACKET_TYPE	// NAME 2 [CORD_PACKET_TYPE]: what it is (the client has no name)
{
	CORD_SYN1 = 0,
	CORD_ACK1 = 1,
	CORD_SYN2 = 2,
	CORD_ACK2 = 3,
	CORD_FROM_SERVER = 4,	// NAME 2: a connection's datagram from the server (Process_CORD_Packet)
	CORD_FROM_CLIENT = 5,	// NAME 2: a connection's datagram from the client (Process_CORD_Packet)
	CORD_GO_AWAY = 6
};

// CordHeader::Flags.
enum CORD_HEADER_FLAGS	// NAME 2 [CORD_HEADER_FLAGS]: what it is
{
	CORD_FLAG_ACKS = 1,		// NAME 2: an ack list follows
	CORD_FLAG_CLOSING = 2	// NAME 2: the sender is closing
};

// An ack entry's kind (buildHeader writes them, handlePacket reads them).
enum CORD_ACK_KIND	// NAME 2 [CORD_ACK_KIND]: what it is
{
	CORD_ACK = 0,			// NAME 2: that sequence number arrived
	CORD_RESEND = 1,		// NAME 2: send that sequence number again
	CORD_ACK_THROUGH = 2	// NAME 2: everything up to that sequence number arrived
};

// The struct of the go-away packet (CordMgr::Send_Go_Away 0x858640, Process_Go_Away_Packet
// 0x8586D0): 10 bytes, big-endian.
#pragma pack(push, 1)
struct CordGoAwayPacket	// NAME 2 [CordGoAwayPacket]: what it is
{
	uint8	Type;		// NAME 2: CORD_GO_AWAY
	uint32	Ip;			// NAME 2: the address it is about
	uint16	Port;		// NAME 2: the port it is about
	uint8	Answers;	// NAME 2: the packet type it answers
	uint16	Session;	// NAME 2: the session it is about
};
#pragma pack(pop)

#define CORD_MAX_PACKET				500	// NAME 2 [CORD_MAX_PACKET]: pumpInternal's datagram limit (examinePacket: < 0x1F5)

// Stand-ins with the layout of WWOnline's wlib LinkedList<T> (0x14 bytes: Entries, Head, Tail,
// Current, CurIndex; nodes {T, Next, Prev}) and ArrayList<T> (0xC: Entries_, Slots_, Vector_),
// whose inlined code the client has (EA's copy: Generals Tools\matchbot\wlib). Not EA's code:
// only what CordCon needs, with the same field order and the cursor lookup of getPointer.
template <class T> class CordListClass		// NAME 1 [CordListClass]: stand-in for wlib's LinkedList<T>
{
public:
	struct NodeType { T Node; NodeType *Next; NodeType *Prev; };
	// wlib's order (the client's stores: Entries, Current, Tail, Head, then CurIndex; 0x84E170)
	CordListClass() { Entries = 0; Head = Tail = Current = 0; CurIndex = -1; }
	// wlib's operator= (no caller: Copy 0x84E260 writes the Clear / getPointer / Add loop itself)
	CordListClass<T> &operator=(const CordListClass<T> &other)
	{
		CordListClass<T> &from = (CordListClass<T> &)other;
		Clear();
		for (int i = 0; i < from.Entries; i++) {
			Add_Tail(*from.Get(i));
		}
		return *this;
	}
	~CordListClass() { Clear(); }
	void Clear()
	{
		NodeType *temp = Head;
		while (temp) {
			NodeType *del = temp;
			temp = temp->Next;
			delete del;
		}
		Entries = 0;
		CurIndex = -1;
		Head = Tail = Current = 0;
	}
	int Length() const { return Entries; }
	T *Get(int pos)
	{
		if (Entries == 0 || pos < 0 || pos >= Entries) {
			return 0;
		}
		if (pos == 0) {
			return &Head->Node;
		}
		if (pos == Entries - 1) {
			return &Tail->Node;
		}
		if (pos == CurIndex) {
			return &Current->Node;
		}
		if (pos == CurIndex + 1) {
			CurIndex++;
			Current = Current->Next;
			return &Current->Node;
		}
		if (pos == CurIndex - 1) {
			CurIndex--;
			Current = Current->Prev;
			return &Current->Node;
		}
		NodeType *n = Head->Next;
		for (int i = 1; i < pos; i++) {
			n = n->Next;
		}
		Current = n;
		CurIndex = pos;
		return &n->Node;
	}
	// wlib's addTail: add at the end (inline, as wlib's; the client calls add 0x84F220).
	bool getPointer(T **node, int pos)
	{
		if ((node == 0) || (Entries == 0))
			return false;
		NodeType *item;
		if (pos < 0)
			return false;
		if (pos >= Entries)
			return false;
		if (pos == 0) {
			*node = &(Head->Node);
			return true;
		} else if (pos == Entries - 1) {
			*node = &(Tail->Node);
			return true;
		}
		if (pos == CurIndex) {
			*node = &(Current->Node);
			return true;
		} else if (pos == CurIndex + 1) {
			*node = &(Current->Next->Node);
			CurIndex++;
			Current = Current->Next;
			return true;
		} else if (pos == CurIndex - 1) {
			*node = &(Current->Prev->Node);
			CurIndex--;
			Current = Current->Prev;
			return true;
		}
		item = Head->Next;
		for (int i = 1; i < pos; i++) {
			item = item->Next;
		}
		*node = &(item->Node);
		CurIndex = pos;
		Current = item;
		return true;
	}
	bool Add_Tail(const T &v, T **newnodeptr = 0)
	{
		return Add(v, Entries, newnodeptr);
	}
	bool Add(const T &node, int pos, T **newnodeptr = 0);
	bool Remove(T &node, int pos);
	// wlib's remove(pos): a temporary T for remove(node, pos) (inline: read 0x850FD0 constructs it,
	// calls 0x856500 and destroys it)
	bool Remove(int pos)
	{
		T temp_node;
		return Remove(temp_node, pos);
	}
public:
	int Entries;			// +0x00 NAME 4: wlib's name (EA's Generals Tools matchbot wlib)
	NodeType *Head;			// +0x04 NAME 4: wlib's name (EA's Generals Tools matchbot wlib)
	NodeType *Tail;			// +0x08 NAME 4: wlib's name (EA's Generals Tools matchbot wlib)
	NodeType *Current;		// +0x0C NAME 4: wlib's name (EA's Generals Tools matchbot wlib)
	int CurIndex;			// +0x10 NAME 4: wlib's name (EA's Generals Tools matchbot wlib)
};

// 0x84F220: wlib's LinkedList<T>::add (EA's Generals Tools\matchbot\wlib\linkedlist.h), out of line
// in the client: the new node goes at the zero-based slot pos, the others move down one.
template <class T>
bool CordListClass<T>::Add(const T &node, int pos, T **newnodeptr)
{
	NodeType *temp;
	NodeType *item;

	if (pos < 0)
		pos = 0;
	if (pos > Entries)
		pos = Entries;

	item = (NodeType *)new NodeType;
	item->Node = node;
	item->Prev = 0;
	item->Next = 0;

	if (newnodeptr)
		*newnodeptr = &(item->Node);

	if ((pos == 0) || (pos == Entries)) {
		if (pos == 0) {
			item->Next = Head;
			if (Head)
				Head->Prev = item;
			Head = item;
		}
		if (pos == Entries) {
			item->Prev = Tail;
			if (Tail)
				Tail->Next = item;
			Tail = item;
		}
		Entries++;
		Current = item;
		CurIndex = pos;
		return true;
	}

	if (pos == CurIndex) {
		item->Next = Current;
		item->Prev = Current->Prev;
		Current->Prev = item;
		item->Prev->Next = item;
		Current = item;
		Entries++;
		return true;
	}
	if (pos == CurIndex + 1) {
		item->Next = Current->Next;
		item->Prev = Current;
		Current->Next = item;
		item->Next->Prev = item;
		Current = item;
		CurIndex++;
		Entries++;
		return true;
	}

	temp = Head->Next;
	for (int i = 1; i < pos; i++) {
		temp = temp->Next;
	}
	item->Next = temp;
	item->Prev = temp->Prev;
	temp->Prev = item;
	item->Prev->Next = item;
	Current = item;
	CurIndex = pos;
	Entries++;

	return true;
}

// 0x856500: wlib's LinkedList<T>::remove(node, pos) (EA's Generals Tools\matchbot\wlib\linkedlist.h),
// out of line in the client: the node at the zero-based slot pos (clamped) is copied to node and
// freed, the cursor left on its neighbour.
template <class T>
bool CordListClass<T>::Remove(T &node, int pos)
{
	NodeType *item;

	if (Entries == 0)
		return false;

	if (pos < 0)
		pos = 0;
	if (pos >= Entries)
		pos = Entries - 1;

	if ((pos == 0) || (pos == Entries - 1)) {	// Both can be true for a 1 item list
		if (pos == 0) {
			item = Head;
			if (item->Next)
				item->Next->Prev = 0;
			Head = item->Next;
			node = item->Node;
			Current = Head;
			CurIndex = 0;
		}
		if (pos == Entries - 1) {
			item = Tail;
			if (item->Prev)
				item->Prev->Next = 0;
			Tail = item->Prev;
			node = item->Node;
			Current = Tail;
			CurIndex = Entries - 2;
		}
		delete (item);
		Entries--;
		return true;
	}

	if (pos == CurIndex) {
		item = Current;
		item->Prev->Next = item->Next;
		item->Next->Prev = item->Prev;
		Current = item->Next;
		node = item->Node;
		delete (item);
		Entries--;
		return true;
	}

	if (pos == CurIndex + 1) {
		item = Current->Next;
		item->Prev->Next = item->Next;
		item->Next->Prev = item->Prev;
		Current = item->Next;
		CurIndex++;
		node = item->Node;
		delete (item);
		Entries--;
		return true;
	}

	item = Head->Next;	// Can start at node '1' because head was special cased
	for (int i = 1; i < pos; i++) {
		item = item->Next;
	}

	item->Prev->Next = item->Next;
	item->Next->Prev = item->Prev;
	Current = item->Next;
	CurIndex = pos;
	node = item->Node;
	delete (item);
	Entries--;

	return true;
}

// One message, sent or received (0x30 bytes in the client: the records of a channel's send queue
// and sent list, and the nodes of its receive list; write 0x850C70, handlePacket 0x851AE0).
class CordMessage  // NAME 5: thunk order A, binary.md 5.11
{
public:
	CordMessage();				// 0x85BE00 (another object, 0x85AEC0-0x85C600: unknown_cordmsg.cpp)
	~CordMessage();			// 0x85BEA0
	void Free();					// 0x85BEC0: deletes Data and Fragments

	Xtime SendTime;					// NAME 3 agree qwen+sonnet; was SentTime: +0x00 the last send (day 0 = never, or a resend asked for)
	int SendCount;					// NAME 3 agree qwen+sonnet: +0x08 0 = never sent
	unsigned int Length;			// NAME 2: +0x0C this record's bytes (a fragment's)
	unsigned int TotalLength;		// NAME 2: +0x10 the whole message's
	int Priority;					// NAME 2: +0x14
	unsigned int Seq;				// NAME 2: +0x18
	unsigned char *Data;			// NAME 2: +0x1C
	unsigned char *Fragments;		// NAME 2: +0x20 received: one flag per fragment
	unsigned int Time;				// NAME 2: +0x24 received: when complete (0 = not yet)
	int FragmentIndex;					// NAME 3 agree qwen+sonnet; was FragIndex: +0x28 sent
	int Flags;						// NAME 3 agree qwen+sonnet: +0x2C bit 0 fragmented, bit 1 first on the channel (block flag 0x20)
};

// One channel of a connection (0x78 bytes; constructor 0x84DFC0, made 8 or 2 at a time when a
// datagram names a channel the connection doesn't have yet).
class CordChannel : public AutoPoolClass<CordChannel, 1024>  // NAME 5: thunk order A, binary.md 5.11
{
public:
	CordChannel();
	CordChannel(const CordChannel &other);			// 0x84E170 (no caller in the client)
	~CordChannel();
	CordChannel &operator=(const CordChannel &other);	// 0x84E230 (no caller in the client)
	void Copy(const CordChannel &other);					// 0x84E260 NAME 2: what it does (the client has no name)
	void Reset();								// 0x84E770 (inlined in the constructor): unused, everything dropped

	int Mode;									// NAME 2: +0x00 0 unused, 3 reliable ordered, 4 sequenced, 1, 5 (channel 0)
	unsigned int LastWrite;						// NAME 2: +0x04
	unsigned int NextSeq;						// NAME 2: +0x08 the next sequence number to send
	int Priority;								// NAME 2: +0x0C
	std::vector<CordMessage> Queue;		// NAME 2: +0x10 written, not sent
	std::vector<CordMessage> Sent;			// NAME 2: +0x20 sent, waiting for an ack
	int MessageCount;								// NAME 3 agree qwen+sonnet; was Written: +0x30
	unsigned int Delivered;						// NAME 2: +0x34 mode 3: the next sequence number read() delivers
	unsigned int Expected;						// NAME 2: +0x38 mode 3: the first sequence number not received in order
	unsigned int NextSequenced;					// NAME 2: +0x3C mode 4: older ones are dropped
	unsigned int LastReceivedSeq;						// NAME 3 agree qwen+sonnet; was LastSeq: +0x40
	CordListClass<CordMessage> ReceiveList;	// NAME 3 agree qwen+sonnet; was Incoming: +0x44 received, not read
	ArrayList<unsigned int> ToAck;			// NAME 2: +0x58
	ArrayList<unsigned int> ResendRequests;		// NAME 3 agree qwen+sonnet; was Missing: +0x64 resend requests to send
	int Index;									// NAME 2: +0x70
	bool IsClosed;								// +0x74 NAME 2: write() refuses while set; the constructor sets it, openc clears it
};

// A connection's send window and statistics (0x4C bytes; constructor 0x85BF30 with the window
// limit ACK2 gives, CordCon +0x68): a TCP-like congestion window in bytes (slow start by 200 per
// ack, then 40000 / window per ack, at most 200 per round for all connections; three quarters at
// a loss, half of that at a timeout), the round-trip estimate (ms) behind the resend timeout, and a
// per-second byte count against a rate limit. The members in the client's order.
class CordStatsClass	// NAME 2: describes what it holds (the client's name not found)
{
public:
	CordStatsClass(int max_window);					// 0x85BF30
	~CordStatsClass();								// 0x85C010

	bool Can_Send() const;							// 0x85C090: 200 bytes free in both windows
	bool Update(const Xtime &now);					// 0x85C0D0: a new round after a round trip
	bool Set_Rate_Limit(int bytes);					// 0x85C1C0
	void Get_Resend_Timeout(Xtime &out) const;		// 0x85C1E0: 2 round trips + 50 ms
	bool Add_In_Flight(int bytes);					// 0x85C220
	bool On_Ack(int bytes);							// 0x85C250
	bool On_Round_Trip(int msec);					// 0x85C310: one sample per round
	bool On_Loss(int bytes, bool timeout);			// 0x85C3A0: once per round
	bool Allow(int channel, unsigned int len, int send_count, const Xtime &now);	// 0x85C430

	int Window;							// NAME 2: +0x00 200 at first
	int PeerWindow;						// NAME 2: +0x04 0xFFFFFFF
	int Threshold;						// NAME 2: +0x08 0x7FFFFFFF: slow start below it
	int MaxWindow;						// NAME 2: +0x0C the constructor's argument
	int BytesInFlight;						// NAME 3 agree qwen+sonnet; was InFlight: +0x10 bytes sent, not acked
	int RateLimit;						// NAME 2: +0x14 bytes per second (0xFFFFFFF)
	Xtime RoundStart;					// NAME 2: +0x18
	int Round;							// NAME 2: +0x20
	int RoundTrip;						// NAME 2: +0x24 ms, 300 at first
	ArrayList<unsigned int> Unknown28;		// +0x28 (a wlib ArrayList: cleared and freed by the destructor only; unsigned int: the client's funclets destroy it with ArrayList<unsigned int>'s 0x84EE60)  // NAME 1 neutral: only cleared and freed
	int LastPeak;						// NAME 2: +0x34 the last round's BytesInFlight peak
	int Peak;							// NAME 2: +0x38
	Xtime RateWindowStart;					// NAME 3 agree qwen+sonnet; was SecondStart: +0x3C
	int LastSecondBytes;				// NAME 2: +0x44
	int SecondBytes;					// NAME 2: +0x48 bytes sent this second
};

// CordCon, 0xC0 bytes in the client (constructor 0x84F640: 8 arguments, the key one __int64; Key_ aligns the
// whole to 8): the members in its order.
class CordCon
{
public:
	CordCon(unsigned int ip, unsigned short port, int session, unsigned short unknown0c, bool is_server,
		UDP *udp, int stats_arg, __int64 key);
	private: friend class CordMgr; friend struct CordHarness; ~CordCon(); public:	// private (the thunk order, IM3 / N1): CordMgr deletes it; CordHarness: udpreplay's encryption

	// Queues a message on an open channel, in 200-byte records. 0x850C70
	bool write(int channel, unsigned int len, const void *data, int priority);
	// Opens a free channel (the client odd ones, the server even ones). 0x84FF70
	bool openc(unsigned int *channel, int mode, int priority);
	// The next message received, in the order the client reads them. 0x850FD0
	bool read(int *channel, int *len, void *buf, bool peek);
	// A received datagram (the whole wire datagram, decrypted in place). 0x851AE0
	bool handlePacket(unsigned char *data, int datalen);
	// Closes ('CordCon:close' 0x850870): now drops everything queued, unacked and due first; then
	// state 3 (the peer closed) becomes 4, state 0 becomes 1 and pumpClose 0x850260 sends "CLOSE".
	bool close(bool now = false);
	// The peer said go away (a type-6 datagram, or a 0-byte read): nothing more is sent, and the
	// idle close follows within 10 s. 0x850220
	void Go_Away();	// NAME 2: what it does (called from CordMgr::Process_Go_Away_Packet)
	bool pumpClose();
	// Sends what is queued, and the acks due on an empty channel-0 message; the keep-alive, the
	// idle close, dropping closed channels. 0x853560
	bool pump(Xtime &now);
	// Sends by priority within the send window: resends first when their timer is up, drops
	// expired unreliable records. 0x853A30
	bool pumpInternal(Xtime &now);
	// The record to send next: its channel, its place in the channel's list, the record. 0x854890
	bool getHighestPriorityMessage(int *channel, int *index, Xtime &threshold, CordMessage **msg, Xtime &now);

	private: void Encrypt_Data(unsigned char *data, int len, unsigned short counter);			// 0x854D00
	void Decrypt_Data(unsigned char *data, int len, unsigned short counter);			// 0x854ED0 NAME 2: Encrypt_Data's other half (RC4: the same call; no caller in the client)
	void Set_Header_CRC(unsigned char *data, int len);								// 0x854F00 (its profile string; inlined in pumpInternal, no caller)
	public: void Queue_Empty_Message();														// 0x855100 NAME 2: what it does (inlined in pump, no caller)
	int Get_Max_Packet_Size();															// 0x84FA80 (D10: returns 500, CORD_MAX_PACKET; no caller)	// NAME 3 agree qwen+sonnet; was Unknown_84FA80
	bool examinePacket(unsigned char *data, int datalen);								// 0x8514D0
	bool buildHeader(unsigned char *out, int *len, unsigned short *counter);			// 0x8551F0
	bool buildMsgHeader(unsigned char *out, int *len, int size, int channel, unsigned int seq,
		int frag, int flags);												// 0x854FC0 (frag, flags: ints, pumpInternal 0x853A30 pushes FragmentIndex / Flags as dwords)

	CordChannel *Get_Channel(int channel);	// NAME 3 agree qwen+sonnet: grows Channels_ as the client does
	// The messages the active channels hold (queued or awaiting an ack). 0x84FED0
	int Pending_Messages();	// NAME 2: what it counts
	// The counts the game's connection reads (UDPConnectionClass::Receive / Get_Stats). 0x84FDE0
	void getStats(int *messages_sent, int *packets_in, int *bytes_sent, int *bytes_read, int *resends,
		int *dup_acks, unsigned int *window, unsigned int *in_flight, unsigned int *round_trip, unsigned int *quality, int *idle);	// NAME 1 neutral [idle 3 agree]: after openc / read
	// Marks a channel closed (pump drops it); returns false. 0x8501A0
	bool closec(int channel);	// NAME 1: after openc
	// No socket, or state 4. 0x8501D0
	bool Is_Closed();	// NAME 3 agree qwen+sonnet: what it returns
	bool Unknown_850200();	// 0x850200 (D10: always false, no caller: inlined and folded at each use; pumpInternal 0x853A30 tests it after each Write, the unwind map keeps the folded objects' states)  // NAME 1: neutral

	unsigned int Ip_;							// NAME 2: +0x00 (host order)
	unsigned short Port_;						// NAME 3 agree qwen+sonnet: +0x04
	int Session_;								// NAME 2: +0x08
	unsigned short Unknown0C;					// +0x0C (the constructor's 4th argument)
	UDP *Udp_;									// +0x10
	int Unknown14;								// +0x14
	int Unknown18;								// +0x18
	int Unknown1C;								// +0x1C
	__int64 Key_;								// NAME 2: +0x20 the RC4 session key (Encrypt_Data tests it as one 64-bit value)
	int OpenChannelCount;							// NAME 3 agree qwen+sonnet; was OpenChannels_: +0x28
	std::vector<CordChannel *> Channels_;	// NAME 2: +0x2C
	std::vector<CordChannel *> Active_;	// NAME 2: +0x3C channels in use, in first-use order
	std::vector<CordChannel *> Ready_;		// NAME 2: +0x4C channels with received messages, in arrival order
	int QueuedMessageCount;								// NAME 3 agree qwen+sonnet; was Queued_: +0x5C
	int PendingAcks;							// NAME 3 agree qwen+sonnet; was AcksPending_: +0x60
	int ResendsPending_;						// NAME 2: +0x64
	CordStatsClass *Stats_;						// NAME 3 agree qwen+sonnet: +0x68 (constructor 0x85BF30)
	int BytesSent_;								// NAME 3 agree qwen+sonnet: +0x6C
	int BytesResent_;							// NAME 3 agree qwen+sonnet: +0x70
	int BytesRead_;								// NAME 3 agree qwen+sonnet: +0x74
	int BytesAcked_;							// NAME 3 agree qwen+sonnet: +0x78
	int Resends_;								// NAME 3 agree qwen+sonnet: +0x7C
	int DupAcks_;								// NAME 3 agree qwen+sonnet: +0x80
	int MessagesSent_;							// NAME 3 agree qwen+sonnet: +0x84
	int PacketsIn_;								// NAME 3 agree qwen+sonnet: +0x88
	int DatagramCounter;							// NAME 3 agree qwen+sonnet; was PacketsOut_: +0x8C the datagram counter (the wire's bytes 3-4)
	int Quality_;								// NAME 2: +0x90 sent as the header byte: the running percentage of reliable sends that were resends (pumpInternal)
	int HeaderIn_;								// NAME 2: +0x94 the peer's header byte
	int Unknown98;								// +0x98
	int ExpireCountdown_;						// NAME 2: +0x9C pumpInternal drops expired unreliable records every 8 calls
	unsigned int LastSendTime;						// NAME 3 agree qwen+sonnet; was LastSend_: +0xA0 time_t of the last datagram (pump: the keep-alive after 5 s)
	unsigned int LastReceive_;					// NAME 2: +0xA4 time_t (pump: the idle close after 90 s)
	unsigned int LastPumpTime;						// NAME 3 agree qwen+sonnet; was LastPump_: +0xA8 time_t (pump: a gap over 45 s resets LastReceive_)
	bool GoneAway_;								// NAME 2: +0xAC set by Go_Away: pump sends nothing
	enum CLOSE_STATE	// NAME 2 [CLOSE_STATE]: State's values
	{
		OPEN = 0,			// NAME 2
		CLOSE_ASKED = 1,	// NAME 2: close() called
		CLOSE_SENT = 2,		// NAME 2: "CLOSE" sent, waiting for its ack
		PEER_CLOSING = 3,	// NAME 2: the peer's datagram had CORD_FLAG_CLOSING
		CLOSED = 4			// NAME 2
	};
	int State;							// NAME 3 agree qwen+sonnet; was CloseState_: +0xB0 a CLOSE_STATE
	unsigned int CloseSeq_;						// NAME 3 agree qwen+sonnet: +0xB4
	bool IsServer_;								// NAME 3 agree qwen+sonnet: +0xB8

private:
	void Add_Channels(int count);
};

unsigned int Cord_CRC(const unsigned char *data, int len, unsigned int crc);	// 0x8B3EC0 (wwonline)

#endif
