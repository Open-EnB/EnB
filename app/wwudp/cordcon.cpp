// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\wwudp\cordcon.cpp (client 0x84F640-0x8568A0)
**
**	Functional (NOT EXACT 0x851AE0, D42): the receive path (handlePacket, examinePacket, read) follows the
**	client's code statement by statement; the send path (write, openc, buildHeader,
**	buildMsgHeader, pump, pumpInternal with its resend timer and send window) too; getHighestPriorityMessage
**	is byte-exact. Time is wlib's Xtime (libs\wwonline\wlib, D73), as in the client. The client's
**	asserts sit on lines 521, 632 and 977 (D25); the functions are in the client's order.
**	Notes at the end.
*/

// E&B built its own code with WWLib's profiler on (every CordCon function opens a sample:
// WWProfileManager::Start_Profile 0x9EA930 under the flag 0xC40488).
#define ENABLE_WWPROFILE
#include "cordcon.h"
#include "udp.h"
#include "..\..\libs\wwonline\wlib\wdebug.h"	// E&B's INFMSG (MsgManager::infoStream 0x8B5B90)
#include "rc4.h"
#include "wwprofile.h"
#include "..\shared\g_assert.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include <string>	// the client object ends with <string>'s guard 0x856870 (CRT entry 791)
// CordChannel and its pool (0x84DF30-0x84F640) are the client's object before this one:
// cordchannel.cpp (its notes give the evidence).















































































































// ------------------------------------------------------------------------ CordCon

// 0x84F640: 64 channels; channel 0 is the connection's own (mode 5: the empty message that carries
// acks when nothing else is queued, the keep-alive, the close). The statistics object (0x4C bytes,
// constructor 0x85BF30) gets stats_arg, the window limit ACK2 carries. Unknown1C and Unknown98 stay
// unset, as in the client. The tail ends in a branch on Unknown_850200 (0x850200: false, no caller, inlined
// and folded, as in pumpInternal). The unwind map's sixth, NULL-action state (5 -> 2) is the same test after Stats_ = new: the body is
// unknown and the optimiser drops it; the string is a stand-in whose inlining keeps insert 0x855E40 out of line.
CordCon::CordCon(unsigned int ip, unsigned short port, int session, unsigned short unknown0c, bool is_server,
	UDP *udp, int stats_arg, __int64 key)
{





	Add_Channels(0x40);
	Key_ = key;
	Unknown14 = 0;
	Unknown18 = 0;
	Stats_ = new CordStatsClass(stats_arg); if (Unknown_850200()) { Xtime created; created.update(); }	// NAME 2: created: a stand-in for the folded object of the unwind map's state 5 (NULL action, 0x84F640's FuncInfo)
	Ip_ = ip;
	Port_ = port;
	Session_ = session;
	Unknown0C = unknown0c;
	Udp_ = udp;
	IsServer_ = is_server;
	OpenChannelCount = 0;
	PendingAcks = 0;
	ResendsPending_ = 0;
	QueuedMessageCount = 0;
	LastSendTime = 0;
	LastReceive_ = (unsigned int)time(0);
	LastPumpTime = (unsigned int)time(0);
	GoneAway_ = false;
	Resends_ = 0;
	DupAcks_ = 0;
	MessagesSent_ = 0;
	PacketsIn_ = 0;
	DatagramCounter = 0;
	Quality_ = 0;
	HeaderIn_ = 0;
	BytesSent_ = 0;
	BytesRead_ = 0;
	BytesResent_ = 0;
	BytesAcked_ = 0;
	ExpireCountdown_ = 0;
	State = OPEN;
	CloseSeq_ = 0;
	for (unsigned int i = 0; i < Channels_.size(); i++) {
		Channels_[i]->reset();
	}
	Channels_[0]->Mode = CordChannel::MODE_CONTROL;
	Active_.push_back(Channels_[0]);
	if (Unknown_850200()) { std::string s; }	// device (D302): budget-other, holds 0x84F640 0x855E40	// NAME 2: s: a stand-in for the folded body's object
}

// 0x84F8C0: the channels back to their pool; Active_ and Ready_ emptied with resize(0) (the
// client's size() / erase(F, L) calls and the default value's slot), the socket dropped, then the
// statistics.
CordCon::~CordCon()
{
	for (unsigned int i = 0; i < Channels_.size(); i++) {
		delete Channels_[i];
	}
	Active_.resize(0);
	Ready_.resize(0);
	Udp_ = NULL;
	delete Stats_;
}

// 0x84FA80
int CordCon::Get_Max_Packet_Size()
{
	return CORD_MAX_PACKET;
}

// 0x84FAA0 (out of line with no caller: inlined where it is used). c starts NULL outside the loop
// (the client's dead store to its slot).
void CordCon::Add_Channels(int count)
{
	CordChannel *c = NULL;
	for (int i = 0; i < count; i++) {
		c = new CordChannel;
		c->Index = (int)Channels_.size();
		Channels_.push_back(c);
	}
}

// CordCon::Get_Channel (declared in cordcon.h) is not defined here: the client calls no such function and has no
// room for it (Add_Channels 0x84FAA0's slot runs straight to getStats 0x84FDE0); udpreplay defines it for its own
// use (tests/udpreplay/udpreplay.cpp). The lines stay for the asserts' __LINE__.
//






// 0x84FDE0: the counts UDPConnectionClass reads (Receive, Get_Stats).
void CordCon::getStats(int *messages_sent, int *packets_in, int *bytes_sent, int *bytes_read, int *resends,
	int *dup_acks, unsigned int *window, unsigned int *in_flight, unsigned int *round_trip, unsigned int *quality, int *idle)
{
	*messages_sent = MessagesSent_;
	*packets_in = PacketsIn_;
	*bytes_sent = BytesSent_;
	*bytes_read = BytesRead_;
	*resends = Resends_;
	*dup_acks = DupAcks_;
	*window = MIN(Stats_->MaxWindow, MIN(Stats_->Window, Stats_->PeerWindow));
	*in_flight = Stats_->BytesInFlight;
	*round_trip = Stats_->RoundTrip;
	*quality = (unsigned int)(HeaderIn_ + Quality_) >> 1;
	*idle = time(0) - LastReceive_;
}

// 0x84FED0: the messages the active channels hold, written and not sent or sent and not acked
// (CordMgr::Pending_Messages 0x8598F0 sums it over the connections)
int CordCon::Pending_Messages()
{
	int total = 0;
	int count = Active_.size();
	for (int i = 0; i < count; i++) {
		CordChannel *channel = Active_[i];
		total += channel->Queue.size();
		total += channel->Sent.size();
	}
	return total;
}

// 0x84FF70, NOT EXACT (residue 45): the client opens odd channels, the server even ones: the unused one
// written least recently, the search going on from where it stopped after two more are made. The start code and dead test are the client's
// (two movs, sete / test cl, 1 threaded on IsServer_'s flags); left: the client loads the channel base after the loop guard, strides i*4.
bool CordCon::openc(unsigned int *channel, int mode, int priority)
{
	WWPROFILE("CordCon::openc");
	int start = 1; if (IsServer_) start = 2; if (!IsServer_ && ((start == 0) & 1)) start++;	// NAME 2 builder [start]: the first channel index searched (odd for the client, even for the server)
	int found = -1;
	for (;;) {
		int i;
		int size = Channels_.size();
		CordChannel **channels = Channels_.begin(); for (i = start; i < size; i += 2) {	// NAME 2 builder [channels]: the channel array
			if (channels[i]->Mode == CordChannel::MODE_UNUSED) {
				if (found <= -1 || (int)channels[i]->LastWrite < (int)channels[found]->LastWrite) {
					found = i;
				}
			}
		}
		if (found > -1) {
			break;
		}
		Add_Channels(2);
		start = i;
	}
	Channels_[found]->reset();
	Channels_[found]->Mode = mode;
	Channels_[found]->Priority = priority;
	Channels_[found]->IsClosed = false;
	*channel = found;
	OpenChannelCount++;
	Active_.push_back(Channels_[found]);
	return true;
}

// 0x8501A0: marks a channel closed (UDPConnectionClass::Send_Data after a close-channel send).
bool CordCon::closec(int channel)
{
	Channels_[channel]->IsClosed = true;
	return false;
}

// 0x8501D0 (`? true : false`: sete al without the xor)
bool CordCon::Is_Closed()
{
	if (Udp_ == NULL) {
		return true;
	}
	return (State == CLOSED) ? true : false;
}

// 0x850200: returns false; no caller and no string in the client (between Is_Closed and Go_Away).
bool CordCon::Unknown_850200()
{
	return false;
}

// 0x850220: the idle close (pump: 90 s without a datagram) 10 s from now at the latest.
void CordCon::Go_Away()
{
	unsigned int t = (unsigned int)time(0) - 80;
	if ((int)LastReceive_ > (int)t) {
		LastReceive_ = t;
	}
	GoneAway_ = true;
}

// 0x850260: state 1 (close asked), nothing queued or due: "CLOSE" on channel 0, state 2 until
// its ack (handlePacket: state 4). State 2 with channel 0 empty: logged, back to 1; still waiting
// 90 s after the last datagram, it gives up (state 4, false). Exact with the early return when
// anything is queued and the message at the function's level, right above INFMSG's timebuf.
bit8 CordCon::pumpClose()
{
	WWPROFILE("CordCon::pumpClose");
	if (State == CLOSE_SENT) {
		if (Channels_[0]->Queue.size() + Channels_[0]->Sent.size() == 0) {










			INFMSG("This isn't good... waiting for an ACK on a non-existant msg....");
			State = CLOSE_ASKED;
		}
		if (State == CLOSE_SENT && (int)(time(0) - LastReceive_) > 90) {
			State = CLOSED;
			return false;
		}
	}
	if (State != CLOSE_ASKED) {
		return false;
	}
	if (QueuedMessageCount != 0 || ResendsPending_ != 0 || PendingAcks != 0) {
		return true;
	}
	int count = Active_.size();
	for (int i = 0; i < count; i++) {
		if (Active_[i]->Queue.size() != 0) {
			return true;
		}
		if (Active_[i]->Sent.size() != 0) {
			return true;
		}
	}












	INFMSG("All data sent, queueing close packet.");
	CordMessage m;
	m.Data = new unsigned char[strlen("CLOSE")];
	memcpy(m.Data, "CLOSE", strlen("CLOSE"));
	m.Length = strlen("CLOSE");
	m.Priority = 0;
	m.SendCount = 0;
	m.TotalLength = m.Length;
	m.SendTime.setDay(0);
	m.SendTime.setMsec(0);
	m.Seq = Channels_[0]->NextSeq++;
	CloseSeq_ = m.Seq;
	Channels_[0]->Queue.push_back(m);
	Channels_[0]->LastWrite = time(0);
	Channels_[0]->MessageCount++;
	State = CLOSE_SENT;
	QueuedMessageCount++;
	return true;
}

// 0x850870 ('CordCon:close'): with now, every channel's queued and sent records are freed and its
// acks and resend requests dropped; then the state: 3 (the peer's close read) -> 4, 0 -> 1 and
// pumpClose (the "CLOSE" once nothing is queued or due). Nothing changes once closing or closed.
bool CordCon::close(bool now)
{
	WWPROFILE("CordCon:close");
	if (State == CLOSED) {
		return true;
	}
	if (now) {
		int count = Active_.size();
		for (int i = 0; i < count; i++) {
			CordChannel *c = Active_[i];
			std::vector<CordMessage>::iterator qit = c->Queue.begin();
			while (c->Queue.size() != 0) {
				(*qit).Free();
				if (qit->SendCount == 0) {
					QueuedMessageCount--;
				}
				c->Queue.erase(qit);
			}
			std::vector<CordMessage>::iterator sit = c->Sent.begin();
			while (c->Sent.size() != 0) {
				(*sit).Free();
				if (sit->SendCount == 0) {
					QueuedMessageCount--;
				}
				c->Sent.erase(sit);
			}
			while (c->ToAck.remove(0)) {
				PendingAcks--;
			}
			while (c->ResendRequests.remove(0)) {
				ResendsPending_--;
			}
		}
		QueuedMessageCount = 0;
		PendingAcks = 0;
		ResendsPending_ = 0;
	}
	if (State == PEER_CLOSING) {
		State = CLOSED;
		return true;
	}
	if (State == CLOSE_SENT || State == CLOSE_ASKED) {
		return true;
	}
	if (State != OPEN) {
		return true;
	}
	State = CLOSE_ASKED;
	pumpClose();
	return true;
}





















































// 0x850C70 NOT EXACT: frame (explain.py, 0x38 against 0x3C; behaviour the client's, FN 2026-12-04): the message in 200-byte records, one sequence number each.
bool CordCon::write(int channel, unsigned int len, const void *data, int priority)
{
	WWPROFILE("CordCon::write");
	FAIL_IF(Udp_ == NULL) return false;
	if (State != OPEN) {
		return false;
	}
	if (len > 0xC800) {
		return false;
	}
	CordChannel *c = Channels_[channel];
	if (c->IsClosed) {
		return false;
	}
	if (c->Mode == CordChannel::MODE_SEQUENCED) {
		// a sequenced channel drops what it hasn't sent yet
		std::vector<CordMessage>::iterator it = c->Queue.begin();
		while (it != c->Queue.end()) {
			if (it->SendCount == 0) {
				(*it).Free();
				it = c->Queue.erase(it);
				QueuedMessageCount--;
			} else {
				++it;
			}
		}
	}
	CordMessage m;
	int n = (len + CORD_FRAGMENT_SIZE - 1) / CORD_FRAGMENT_SIZE;
	// the source cursor is data + i * CORD_FRAGMENT_SIZE, strength-reduced: the client sets it in the loop's preheader (0x850DC7, after the zero-trip jle) and keeps it in a slot of its own, data's untouched
	for (int i = 0; i < n; i++) {
		m.Seq = c->NextSeq++;
		unsigned int part = len;
		if (n != 1 && (i != n - 1 || (part = len % CORD_FRAGMENT_SIZE) == 0)) {
			part = CORD_FRAGMENT_SIZE;
		}
		m.Data = new unsigned char[part];
		m.Length = part;
		m.TotalLength = len;
		m.Priority = priority;
		m.FragmentIndex = i;
		m.Flags = 0;
		if (n != 1) {
			m.Flags = CordMessage::FRAGMENTED;
		}
		if (c->MessageCount == 0) {
			m.Flags |= CordMessage::FIRST;
		}
		m.SendTime.setDay(0);
		m.SendTime.setMsec(0);
		m.SendCount = 0;
		memcpy(m.Data, (const char *)data + i * CORD_FRAGMENT_SIZE, part);
		c->Queue.push_back(m);
		c->MessageCount++;
		c->LastWrite = (unsigned int)time(0);

		QueuedMessageCount++;
	}
	return true;
}


















































// 0x850FD0: m through wlib's getPointer; two dead BytesRead_ sums at the end (D302 devices) keep both Ready_.erase expansions whole.
bool CordCon::read(int *channel, int *len, void *buf, bool peek)
{
	WWPROFILE("CordCon::read");
	FAIL_IF(Udp_ == NULL) return false;
	int count = (int)Ready_.size(); CordMessage *m;
	for (int r = 0; r < count; r++) {
		CordChannel *c = Ready_[r];
		int i = 0;
		bool removed = false;
		int n = (int)c->ReceiveList.length();	// NAME 2 builder: the receive list's count
		for (int k = 0; k < n; k++) {
			c->ReceiveList.getPointer(&m, i);
			if (c->Mode == CordChannel::MODE_RELIABLE_ORDERED) {
				if (m->Seq < c->Delivered) {
					m->Free();
					c->ReceiveList.remove(i);
					removed = true;
					continue;
				}
				if (m->Seq != c->Delivered) {
					i++;
					continue;
				}
			}
			bool incomplete = (m->Flags & CordMessage::FRAGMENTED) && m->Fragments != 0 && m->Length != 0	// NAME 2 builder: a fragmented message still missing a fragment
				&& memchr(m->Fragments, 0, (m->TotalLength + CORD_FRAGMENT_SIZE - 1) / CORD_FRAGMENT_SIZE) != 0;
			if (incomplete) {
				i++;
				continue;
			}
			if (c->Mode == CordChannel::MODE_RELIABLE_ORDERED && !peek) {
				c->Delivered++;
			}
			if (m->Length != 0) {
				if (buf != 0) {
					memcpy(buf, m->Data, m->Length);
				}
				*len = (int)m->Length;
				*channel = c->Index;
				if (!peek) {
					m->Free();
					c->ReceiveList.remove(i);
				}
				BytesRead_ += *len;
				if (c->ReceiveList.length() == 0) {
					Ready_.erase(Ready_.begin() + r);
				}
				return true;
			}
			c->ReceiveList.remove(i);
			removed = true;
			if (c->Mode == CordChannel::MODE_RELIABLE_ORDERED && peek == true) {
				c->Delivered++;
			}
		}
		if (removed && c->ReceiveList.length() == 0) {
			Ready_.erase(Ready_.begin() + r);
			r--;
			count--;
		}
	}
	if (State == PEER_CLOSING) {
		State = CLOSED;
	}
	(void)(BytesRead_ + 1); (void)(BytesRead_ + 1); return false;	// device (D302): dead-read x2, holds 0x850FD0
}

// CordCon::Cord_Get(const unsigned char *in, unsigned short *value): CordCon's static member (cordcon.h)
// CordCon::Cord_Get(const unsigned char *in, uint32 *value): CordCon's static member (cordcon.h)

// 0x8514D0: the checks a decrypted datagram must pass before handlePacket reads it, the fields read through the Cord_Get helpers (inlined, as the client's `mov eax, n` / `add edi, eax`).
// Each header field is read, then swapped in place (Kettler's wnet idiom: the ntohs / ntohl arguments in eax); the fragment bit is a bit8 of its own, so the flags byte stays in cl over the channel-adding loop.
bit8 CordCon::examinePacket(unsigned char *data, int datalen)
{
	WWPROFILE("CordCon::examinePacket");
	if (datalen > 500 || datalen < 14) {
		return false;
	}
	CordHeader *hdr = (CordHeader *)data;
	if (hdr->Type != CORD_FROM_SERVER && hdr->Type != CORD_FROM_CLIENT) {
		return false;
	}
	uint16 session = hdr->Session;
	session = ntohs(session);
	if (session != Session_) {
		return false;
	}
	uint16 counter = hdr->Counter;
	counter = ntohs(counter);
	uint32 crc = hdr->CRC;
	crc = ntohl(crc);
	hdr->CRC = htonl(0);
	unsigned long calc = Cord_CRC(data, datalen, 0xFFFFFFFF);
	hdr->CRC = htonl(crc);
	if (crc != calc) {
		return false;
	}
	int pos = 10;
	if (hdr->Flags > (CordHeader::FLAG_ACKS | CordHeader::FLAG_CLOSING)) {
		return false;
	}
	unsigned char acks = 0;
	if (hdr->Flags & CordHeader::FLAG_ACKS) {
		acks = data[10];
		pos = 11;
		if (acks > 40) {
			return false;
		}
	}
	unsigned char resends = data[pos++];
	if (resends > 100) {
		return false;
	}
	for (int i = 0; i < acks; i++) {
		if (pos > datalen) {
			return false;
		}
		unsigned char kind = data[pos++];
		unsigned short channel;
		pos += Cord_Get(data + pos, &channel);
		uint32 seq;	// NAME 2 builder: the entry's sequence number
		pos += Cord_Get(data + pos, &seq);
		if (kind > ACK_THROUGH) {
			return false;
		}
		if (channel >= Channels_.size()) {
			return false;
		}
		if (seq > Channels_[channel]->NextSeq) {
			return false;
		}
	}
	int total = 0;	// device (D302): dead-store, holds 0x8514D0 (the client's frame has its slot: without it frame 0x20 against 0x24, residue 0 -> 93, file -1; N9 2026-12-05)  // NAME 2 builder: the blocks' payload bytes summed
	unsigned char frag;
	while (pos < datalen) {
		unsigned short size;
		pos += Cord_Get(data + pos, &size);
		unsigned short channel;
		pos += Cord_Get(data + pos, &channel);
		uint32 seq;	// NAME 2 builder: the block's sequence number
		pos += Cord_Get(data + pos, &seq);
		unsigned char flags = data[pos++];
		unsigned char type = flags & 0x0F;
		flags >>= 4;
		if (type > 5) {
			return false;
		}
		while (channel >= Channels_.size()) {
			CordChannel *c = NULL;
			for (int k = 0; k < 8; k++) {
				c = new CordChannel;
				c->Index = Channels_.size();
				Channels_.push_back(c);
			}
		}
		bit8 isfrag = flags & 1;	// NAME 2 builder: the block is one fragment of a message (handlePacket's isfrag)
		if (isfrag) {
			frag = data[pos++];
		} else {
			frag = 0;
		}
		int len = size;
		if (len > CORD_FRAGMENT_SIZE) {
			if (size <= (frag + 1) * CORD_FRAGMENT_SIZE) {
				len -= frag * CORD_FRAGMENT_SIZE;
			} else {
				len = CORD_FRAGMENT_SIZE;
			}
		}
		total += len;
		if (len != size && !isfrag) {
			return false;
		}
		if ((frag - 1) * CORD_FRAGMENT_SIZE > size) {
			return false;
		}
		int d = seq - Channels_[channel]->LastReceivedSeq;
		if (d < -1000 || d > 1000) {
			return false;
		}
		pos += len;
	}
	if (pos != datalen) {
		return false;
	}
	return true;
}

// The harness's counters (D176): udpreplay.py build defines CORD_HARNESS_COUNT to count into udpreplay's
// side table (tests/udpreplay/cord_counters.h); the client has none, and here it is nothing.
#ifndef CORD_HARNESS_COUNT
#define CORD_HARNESS_COUNT(con, counter)
#endif

















































































































































inline int __stdcall CordCon::Cord_Put(unsigned char *out, unsigned char value) { *out = value; return 1; }	// device (D302): inline-helper, holds 0x8551F0 (no client address; without it residue 2 -> 31 written directly, 26 through a byte local or memcpy, either byte of the tail, N9 2026-12-05: attempts.py show 0x8551F0)  // NAME 2 builder [out 2, value 2]: placeholder, the writer of buildHeader 0x8551F0's quality byte
// The block's type and fragment-index bytes (handlePacket) are read by memcpy into their locals: the client's inline budget needs both reads to spend as a call does (only then does CordMessage's scalar deleting dtor 0x84F1D0 stay out of line after the resend erase; direct reads 11), and keeps the fragment index in memory as an address-taken local.
// The type and fragment-index bytes of handlePacket are read with memcpy into their locals, as wnet's PacketClass reads a field (packet.cpp: memcpy(field, curbuf, FIELD_HEADER_SIZE)); the byte Cord_Get (no client address, a D302 inline-helper device; was Read_Byte) is gone: residue 5 = 5 (N9, 2026-12-05).
// 0x851AE0 NOT EXACT: register (residue 5 with the Cord_* CordCon's static members (4 before the byte Cord_Put was added, 6 as free functions), the type and fragment-index bytes read by memcpy into their locals (5, as the byte Cord_Get it replaced, N9; 11 with every read direct; the client keeps the fragment index in memory, [esp+0x88], as an address-taken local), 14 before the counter was read through CordHeader and swapped in place: the ack-loop preheader; the ReceiveList loops read wlib's LinkedList length() (all five; 6 only with seq a uint32, as ArrayList<uint32>::addTail takes it); attempts.py show 0x851AE0; explain.py's relocation row is flush through its thunk 0x406B54; behaviour the client's, the file's notes)
bit8 CordCon::handlePacket(unsigned char *data, int datalen)
{
	WWPROFILE("CordCon::handlePacket");
	Xtime current;
	int acks = 0;	// NAME 2 builder: the ack entries that follow the header
	CordMessage *msg = NULL;	// NAME 2 builder: the ReceiveList entry the scans read through getPointer
	FAIL_IF(datalen < PACKET_ENCRYPTION_OFFSET) return false;
	CordHeader *hdr = (CordHeader *)data;
	uint16 counter = hdr->Counter;
	counter = ntohs(counter);
	Encrypt_Data(data + PACKET_ENCRYPTION_OFFSET, datalen - PACKET_ENCRYPTION_OFFSET, counter);
	if (!examinePacket(data, datalen)) {
		Encrypt_Data(data + PACKET_ENCRYPTION_OFFSET, datalen - PACKET_ENCRYPTION_OFFSET, counter);
		CORD_HARNESS_COUNT(this, Rejected);
		return false;
	}
	PacketsIn_++;
	LastReceive_ = current.getTime_t();
	GoneAway_ = false;
	int pos = 10;	// NAME 2 builder: the read offset into data, past the 10-byte CordHeader
	unsigned char flags = hdr->Flags;	// NAME 2 builder: the header flags byte (CordHeader::FLAGS)
	if (flags & CordHeader::FLAG_CLOSING) {
		if (State == CLOSE_ASKED || State == CLOSE_SENT) {
			State = CLOSED;
		} else {
			State = PEER_CLOSING;
		}
	}
	if (flags & CordHeader::FLAG_ACKS) {
		unsigned char ackcount = data[pos++];	// NAME 2 builder; was ab: the ack count byte as read
		acks = ackcount;
	}
	unsigned char resends = data[pos++];	// NAME 2 builder: the header byte kept in HeaderIn_
	HeaderIn_ = resends;

	// The ack list: 0 acks one message, 2 every message up to seq, 1 asks for a resend.
	for (int a = 0; a < acks; a++) {
		unsigned char kind = data[pos];
		unsigned short channel;
		uint32 seq;	// NAME 2 builder: the entry's sequence number
		pos++;
		pos += Cord_Get(data + pos, &channel);
		pos += Cord_Get(data + pos, &seq);
		if (State == CLOSE_SENT) {
			if ((kind == ACK && CloseSeq_ == seq) || (kind == ACK_THROUGH && CloseSeq_ <= seq)) {
				State = CLOSED;
			} else


















































				INFMSG("This is probably a bug! ACK for non-close message recvd");
		}
		CordChannel *c = Channels_[channel];
		if (kind == ACK || kind == ACK_THROUGH) {
			bool found = false;
			std::vector<CordMessage>::iterator it = c->Sent.begin();
			while (it != c->Sent.end()) {
				if (!((kind == ACK && it->Seq == seq) || (kind == ACK_THROUGH && it->Seq <= seq))) {
					++it;
					continue;
				}
				found = true;
				if (it->SendCount == 1 && kind == ACK) {
					Xtime rtt(0);
					rtt = current - it->SendTime;
					if (rtt.getDay() == 0) {
						Stats_->On_Round_Trip(rtt.getMsec());
					}
				}
				Stats_->On_Ack(it->Length);
				BytesAcked_ += it->Length;
				CORD_HARNESS_COUNT(this, AcksMatched);
				(*it).Free();
				it = c->Sent.erase(it);
				if (kind == ACK) {
					break;
				}
			}
			if (!found && kind == ACK) {
				Stats_->On_Loss(-1, false);
				Stats_->On_Round_Trip(Stats_->RoundTrip * 2);









































				DupAcks_++;
				INFMSG("Dup ack");

			}
		} else if (kind == RESEND) {
			for (std::vector<CordMessage>::iterator it = c->Sent.begin(); it != c->Sent.end(); ++it) {
				if (it->Seq == seq) {
					it->SendTime.setDay(0);
					it->SendTime.setMsec(0);
					CordMessage m = *it;
					c->Sent.erase(it);
					c->Sent.insert(c->Sent.begin(), m);
					CORD_HARNESS_COUNT(this, ResendRequests);
					break;
				}
			}
		}
	}

	// The blocks.
	CordMessage m;
	while (true) {
		if (pos != datalen) {
			if (pos >= datalen) {
				return false;
			}
		} else {
			return true;
		}
		unsigned short len, channel;
		uint32 seq;	// NAME 2 builder: the block's sequence number
		pos += Cord_Get(data + pos, &len);
		int size = len;	// NAME 2 builder: the block length as read, before the fragment cut
		pos += Cord_Get(data + pos, &channel);
		pos += Cord_Get(data + pos, &seq);
		unsigned int first = seq;	// NAME 2 builder: the first fragment's seq
		unsigned char type;
		memcpy(&type, data + pos, sizeof(type)); pos += sizeof(type);
		if (channel >= Channels_.size()) {
			Add_Channels((int)((channel - Channels_.size()) + 3) & ~1);
		}
		CordChannel *c = Channels_[channel];
		c->LastReceivedSeq = seq;
		int mode = type & 0x0F;
		type >>= 4;
		bool isfrag = (type & CordMessage::FRAGMENTED) != 0;	// NAME 2 builder: the block is one fragment of a message
		int frag;	// NAME 2 builder: the fragment index
		unsigned char fragindex;	// NAME 2 builder; was fb: the fragment index byte as read
		if (isfrag) {
			memcpy(&fragindex, data + pos, sizeof(fragindex)); pos += sizeof(fragindex);
			frag = fragindex;
			first = seq - frag;
			if (size <= (frag + 1) * CORD_FRAGMENT_SIZE) {
				len -= frag * CORD_FRAGMENT_SIZE;
			} else {
				len = CORD_FRAGMENT_SIZE;
			}
		}



		if (mode != c->Mode && c->Mode != CordChannel::MODE_UNUSED && mode == CordChannel::MODE_RELIABLE_ORDERED) {
			if ((type & CordMessage::FIRST) != 0) {
				c->Expected = seq;
				c->Delivered = seq;
			} else {
				pos += len;
				continue;
			}
		}
		if (mode != c->Mode && c->Mode == CordChannel::MODE_UNUSED) {
			Active_.push_back(c);
		}
		c->Mode = mode;
		if ((unsigned short)len != 0) {
			c->ToAck.addTail(seq);
			PendingAcks++;
		}
		int i;
		// A gap before seq: ask for the missing ones back to the first already held.
		if (c->Mode == CordChannel::MODE_RELIABLE_ORDERED && seq > 0) {
			for (uint32 s = seq - 1; (int)s > (int)(c->Expected - 1); s--) {	// NAME 2 builder [s 2]: a missing sequence number
				bool held = false;
				for (i = 0; i < c->ReceiveList.length(); i++) {
					c->ReceiveList.getPointer(&msg, i);
					if (msg->Seq == s) {
						held = true;
						break;
					}
				}
				if (held) {
					break;
				}
				c->ResendRequests.addTail(s);
				ResendsPending_++;
			}
		}
		bool found = false;
		for (i = 0; i < c->ReceiveList.length(); i++) {
			c->ReceiveList.getPointer(&msg, i);
			if (msg->Seq == seq) {
				found = true;
			}
		}
		while (true) {
			if (c->Mode != CordChannel::MODE_RELIABLE_ORDERED) break;
			if (seq == c->Expected) {
				c->Expected++;
			}
			bool next = false;
			for (i = 0; i < c->ReceiveList.length(); i++) {
				c->ReceiveList.getPointer(&msg, i);
				if (msg->Seq == c->Expected && msg->Time != 0) {
					next = true;
					break;
				}
			}
			if (!next) {
				break;
			}
			c->Expected++;
		}
		if (isfrag && found && first == seq) {
			for (i = 0; i < c->ReceiveList.length(); i++) {
				c->ReceiveList.getPointer(&msg, i);
				if (msg->Seq == first) {
					msg->Fragments[frag] = 1;
					memcpy(msg->Data + frag * CORD_FRAGMENT_SIZE, data + pos, len);
				}
			}
		}
		if (found) {
			pos += len;
			continue;
		}
		if (channel < 1) {
			pos += len;		// channel 0 carries no messages
			continue;
		}
		if (c->Mode == CordChannel::MODE_SEQUENCED && seq < c->NextSequenced) {
			pos += len;
			continue;
		}
		if (c->Mode == CordChannel::MODE_SEQUENCED && seq >= c->NextSequenced) {
			c->NextSequenced = seq + 1;
		}
		if ((unsigned short)len == 0) {
			continue;
		}
		if (isfrag) {
			int target = -1;
			for (i = 0; i < c->ReceiveList.length(); i++) {
				c->ReceiveList.getPointer(&msg, i);
				if (msg->Seq == first) {
					target = (int)i;
					break;
				}
			}
			if (target == -1) {
				if (first < c->Delivered) {
					pos += len;
					continue;
				}
				m.Data = new unsigned char[size];
				int n = ((int)size + CORD_FRAGMENT_SIZE - 1) / CORD_FRAGMENT_SIZE;
				m.Fragments = new unsigned char[n];
				memset(m.Fragments, 0, n);
				m.Length = size;
				m.TotalLength = size;
				m.Seq = first;
				m.Priority = 0;
				m.Time = 0;
				m.Flags = CordMessage::FRAGMENTED;
				c->ReceiveList.addTail(m);
				if (c->ReceiveList.length() == 1) {
					Ready_.push_back(c);
				}
				target = (int)c->ReceiveList.length() - 1;
				c->ReceiveList.getPointer(&msg, target);
			}
			CordMessage &t = *msg;
			t.Fragments[frag] = 1;
			memcpy(t.Data + frag * CORD_FRAGMENT_SIZE, data + pos, len);
			if (seq == first) {
				if (msg && t.Time == 0) {
					t.Time = current.getTime_t();
				}
			} else {
				// a place holder for the fragment's own sequence number (read() skips it)
				m.Data = NULL;
				m.Length = 0;
				m.TotalLength = 0;
				m.Fragments = NULL;
				m.Seq = seq;
				m.Time = current.getTime_t();
				m.Priority = 0;
				m.Flags = 0;
				c->ReceiveList.addTail(m);
				if (c->ReceiveList.length() == 1) {
					Ready_.push_back(c);
				}
			}
		} else {
			m.Data = new unsigned char[len];
			m.Length = len;
			m.TotalLength = len;
			m.Fragments = NULL;
			m.Seq = seq;
			m.Time = current.getTime_t();
			m.Priority = 0;
			m.Flags = 0;
			memcpy(m.Data, data + pos, len);
			c->ReceiveList.addTail(m);
			if (c->ReceiveList.length() == 1) {
				Ready_.push_back(c);
			}
		}
		pos += len;
	}






}

// 0x853560: pumpInternal,
// and while acks or resend requests are due with nothing queued, an empty message on channel 0
// to carry them; the keep-alive (an empty message after 5 s without a send, every second until
// something arrives), the idle close (90 s without a datagram), and the channels this side
// opened that are closed and empty leave the active list. The client's Ready_ search steps from r to
// i, not r + 1 (kept: it loops for good when Ready_[0] and Ready_[i] are other channels).
bit8 CordCon::pump(const Xtime &now)
{
	WWPROFILE("CordCon::pump");
	if (Udp_ == NULL) {
		return false;
	}
	unsigned int t = now.getTime_t();
	if ((int)(t - LastPumpTime) > 45) {
		LastReceive_ = t;
	}
	LastPumpTime = t;
	while (true) {
		if (GoneAway_) {
			pumpClose();
			break;
		}
		pumpInternal(now);
		if (QueuedMessageCount != 0 || (PendingAcks == 0 && ResendsPending_ == 0)) {
			break;
		}
		Queue_Empty_Message();
	}
	if (((int)(t - LastSendTime) > 5 || (t != LastSendTime && PacketsIn_ == 0)) && State != PEER_CLOSING && State != CLOSED) {
		Queue_Empty_Message();
		LastSendTime = t;
	}
	if ((int)(t - LastReceive_) > 90 && (State == OPEN || State == CLOSE_ASKED)) {
		close(true);
	}
	for (size_t i = 1; i < Active_.size(); i++) {
		CordChannel *c = Active_[i];
		if (!c->IsClosed || c->Queue.size() != 0 || c->Sent.size() != 0) {
			continue;
		}
		if (IsServer_ && (c->Index & 1)) {
			continue;		// the peer's channel
		}
		if (!IsServer_ && !(c->Index & 1)) {
			continue;
		}
		c->Mode = CordChannel::MODE_UNUSED;
		uint32 seq;	// NAME 2 builder: an acked sequence number
		while (c->ToAck.removeHead(seq)) {
			PendingAcks--;
		}
		if (c->ReceiveList.length() != 0) {
			for (size_t r = 0; r < Ready_.size(); r = i) {		// sic (the client's)
				if (Ready_[r] == c) {
					Ready_.erase(Ready_.begin() + r);
					break;
				}
			}
		}
		Active_.erase(Active_.begin() + i);
		i--;
		OpenChannelCount--;
	}
	return true;
}


// NOT EXACT: 0x853A30 (masked 25, raw 25 (27 before the class-scoped enums, a TU tie-break; 23 at 14afc6648 with handlePacket at 14); attempts.csv 0x853A30): the unwind map is the client's (FuncInfo 0xB56678: 14 states, NULL-action states 9 and 13 after each send block's Write profile) since each Write block is followed by a branch on Unknown_850200 (0x850200: returns false and has no caller in the client, so every use was inlined and folded): the optimiser drops the branch, its object's state number stays. What the branch held is not known: any object with a destructor alive across a call gives the state, the Xtime is a stand-in (the constructor 0x84F640 has the same state, 5, not reproduced yet). Left: the resend erase loads Channels_[channel] once (0x854337) and reads begin / end through it (r69 / r71), now is reloaded before pos at the two loop ends (r36 / r74); functional
// pumpClose; every 8 calls the unreliable (mode 1 / 4) sent records older than 6 round trips are
// dropped (the client logs 'Removing unreliable'); then the records by priority
// (getHighestPriorityMessage) while the send window allows (CordStatsClass::Allow), packed into
// datagrams of under 500 bytes. A first send counts in flight; a resend counts as a loss (a
// timeout unless the peer asked for it). Sent records wait at the end of the channel's sent list
// for their ack; 0-byte ones are dropped. The header byte (Quality_) follows the share of
// reliable sends that were resends.
bit8 CordCon::pumpInternal(const Xtime &now)
{
	WWPROFILE("CordCon::pumpInternal");
	unsigned char head[0x100];
	unsigned char buf[0x400];
	int pos = 0;
	int hlen = 0;
	Xtime threshold(now);
	Xtime timeout(now);
	Xtime expiry(now);
	Xtime current(now);	// NAME 2: the copy of now the expiry loop compares
	int channel = 0;
	int index = 0;
	int reliable = 0;
	int resent = 0;
	unsigned short counter = 0;
	CordMessage *m;
	pumpClose();
	expiry.setDay(0);
	expiry.setMsec(Stats_->RoundTrip * 6);
	Stats_->Update(now);
	Stats_->Get_Resend_Timeout(timeout);
	threshold -= timeout;
	if (--ExpireCountdown_ <= 0) {
		WWPROFILE("CordCon::pumpInternal RemoveExpired");
		ExpireCountdown_ = 8;
		int count = Active_.size();
		for (int i = 0; i < count; i++) {
			CordChannel *c = Active_[i];
			if (c->Mode == CordChannel::MODE_UNRELIABLE || c->Mode == CordChannel::MODE_SEQUENCED) {
				index = 0; std::vector<CordMessage>::iterator it = c->Sent.begin();
				while (it != c->Sent.end()) {
					if (it->SendCount != 0 && (current - it->SendTime) > expiry) {
						Stats_->BytesInFlight -= it->Length;
						Stats_->On_Loss(it->Length, true);
						(*it).Free();
						c->Sent.erase(it);














































































































































































































































































						INFMSG("Removing unreliable");
					} else {
						++it;
					}
				}
			}
		}
	}



	while (getHighestPriorityMessage(channel, index, threshold, &m, now)) {
		if (!Stats_->Allow(channel, m->Length, m->SendCount, now)) {
			break;
		}
		MessagesSent_++;
		BytesSent_ += m->Length;
		Stats_->SecondBytes += m->Length;
		if (m->SendCount == 0) {
			if (m->Length > 0 && Channels_[channel]->Mode == CordChannel::MODE_RELIABLE_ORDERED) {
				reliable++;
			}
			Stats_->Add_In_Flight(m->Length);
		} else {
			Resends_++;
			if (m->Length > 0 && Channels_[channel]->Mode == CordChannel::MODE_RELIABLE_ORDERED) {
				reliable++;
				resent++;
			}
			BytesResent_ += m->Length;
			if (m->SendTime.getDay() == 0) {
				Stats_->On_Loss(m->Length, false);
			} else {
				Stats_->On_Loss(m->Length, true);
			}
		}
		if (hlen == 0) {
			buildHeader(head, &hlen, &counter);
			{
				WWPROFILE("CordCon::pumpInternal memcpy");
				memcpy(buf, head, hlen);
			}
			pos = hlen;
		}
		if ((int)(m->Length + 10 + pos) < CORD_MAX_PACKET) {
			int mlen = 0;
			buildMsgHeader(buf + pos, &mlen, m->TotalLength, channel, m->Seq, m->FragmentIndex, m->Flags);
			pos += mlen;
			{
				WWPROFILE("CordCon::pumpInternal memcpy");
				memcpy(buf + pos, m->Data, m->Length);
			}
			pos += m->Length;
		} else {
			Set_Header_CRC(buf, pos);
			Encrypt_Data(buf + PACKET_ENCRYPTION_OFFSET, pos - PACKET_ENCRYPTION_OFFSET, counter);
			{
				WWPROFILE("CordCon::pumpInternal Udp_->Write");
				Udp_->Write(buf, pos, Ip_, Port_);
			}
			if (Unknown_850200()) { Xtime sent(now); sent.update(); } DatagramCounter++;	// NAME 2: sent: a stand-in for the folded object
			buildHeader(head, &hlen, &counter);
			{
				WWPROFILE("CordCon::pumpInternal memcpy");
				memcpy(buf, head, hlen);
			}
			pos = hlen;
			int mlen = 0;
			buildMsgHeader(buf + pos, &mlen, m->TotalLength, channel, m->Seq, m->FragmentIndex, m->Flags);
			pos += mlen;
			{
				WWPROFILE("CordCon::pumpInternal memcpy");
				memcpy(buf + pos, m->Data, m->Length);
			}
			pos += m->Length;
		}
		if (m->SendCount == 0) {
			QueuedMessageCount--;
		}
		if (m->Length == 0) {
			Channels_[channel]->Queue.erase(Channels_[channel]->Queue.begin() + index);
		} else {
			m->SendTime = now;
			m->SendCount++;
			if (m->SendCount == 1) {
				Channels_[channel]->Sent.push_back(*m);
				Channels_[channel]->Queue.erase(Channels_[channel]->Queue.begin() + index);
			} else if (m != &Channels_[channel]->Sent.back()) {
				CordMessage copy = *m;
				Channels_[channel]->Sent.erase(Channels_[channel]->Sent.begin() + index);
				Channels_[channel]->Sent.push_back(copy);
			}
		}
	}
	if (pos != 0) {
		Set_Header_CRC(buf, pos);
		Encrypt_Data(buf + PACKET_ENCRYPTION_OFFSET, pos - PACKET_ENCRYPTION_OFFSET, counter);
		{
			WWPROFILE("CordCon::pumpInternal Udp_->Write");
			Udp_->Write(buf, pos, Ip_, Port_);
		}
		if (Unknown_850200()) { Xtime sent(now); sent.update(); } DatagramCounter++;	// NAME 2: sent: a stand-in for the folded object
		LastSendTime = now.getTime_t();
	}
	if (reliable != 0) {
		int first = reliable - resent; int percent = 100 - (first * 100) / reliable;	// NAME 2: the share of first sends
		for (int i = reliable; i > 0; i--) {
			Quality_ = (int)((unsigned int)(Quality_ * 19 + percent) / 20);
		}
	}
	return true;
}

// 0x854890: two passes over the active channels, the sent records first
// (those whose last send is older than threshold: the resend timer, or a resend asked for), then
// the queued ones (only while Can_Send). Per channel: a reliable one offers its first eligible
// record at priority 0 + the channel's, a sequenced one its last, the others each record at the
// record's + the channel's priority (unreliable mode-1 records are never resent). The highest
// wins; when the window is full the first resend found does. Every channel looked at with
// records gets LastWrite = now.
bit8 CordCon::getHighestPriorityMessage(int &channel, int &index, const Xtime &threshold, CordMessage **msg, const Xtime &now)
{
	WWPROFILE("CordCon::getHighestPriorityMessage");
	int best = -999999;
	int best_channel = 0;
	int best_index = 0;
	bool can_send = false;
	if (Stats_->Can_Send()) {
		can_send = true;
	}
	for (int pass = 0; pass < 2; pass++) {
		if (!can_send && pass == 1) {
			continue;
		}
		int n = Active_.size();
		for (int i = 0; i < n; i++) {
			CordChannel *c = Active_[i];
			int count;
			if (pass == 0) {
				count = c->Sent.size();
			} else {
				count = c->Queue.size();
			}
			if (count != 0) {
				c->LastWrite = now.getTime_t();
			}
			for (int k = 0; k < count; k++) {
				if (c->Mode == CordChannel::MODE_SEQUENCED && k != count - 1) {
					continue;
				}
				CordMessage *m;
				if (pass == 0) {
					m = &c->Sent[k];
				} else {
					m = &c->Queue[k];
				}
				if (c->Mode == CordChannel::MODE_UNRELIABLE && pass == 0) {
					continue;
				}
				if (m->SendTime < threshold) {
					if (c->Mode == CordChannel::MODE_RELIABLE_ORDERED) {
						m->Priority = 0;
					}
					int p = m->Priority + c->Priority;
					if (p > best) {
						best = p;
						best_channel = c->Index;
						best_index = k;
						if (msg != 0) {
							*msg = m;
						}
					}
					if (c->Mode == CordChannel::MODE_RELIABLE_ORDERED) {
						break;
					}
				}
				if (pass == 0) {
					break;
				}
			}
			if (!can_send && best != -999999) {
				break;
			}
		}
		if (best != -999999) {
			channel = best_channel;
			index = best_index;
			return true;
		}
	}
	return false;
}

// 0x854B90-0x854C90: the message header's variable-length fields in network order, out of line
// and called by no one (buildMsgHeader 0x854FC0 and examinePacket 0x8514D0 have the same code
// inline). A size or channel takes 1 byte below 0x80, else 2 with the top bit set; a sequence
// number 2 bytes below 0x8000, else 4 with the top bit set. Each returns the bytes it wrote or
// read. __stdcall: the client's `ret 8`. CordCon's static members (cordcon.h): bytes as free
// functions (no `this`), handlePacket 0x851AE0 closer (residue 6 -> 4, 5 with the byte Cord_Put, cg1 2026-12-05); the thunk
// order does not tell free from member (.work/run-2026-12-04-evening/cg1/report.md).
int __stdcall CordCon::Cord_Put(unsigned char *out, unsigned short value)	// NAME 2 builder [out 2, value 2]; was Cord_Put_Small 0x854B90: placeholder; its overloading is thunk-evidenced (the put slots 0x4030F8 / 0x403107 and the get slots 0x41048D / 0x4104D3 pair up, ~1e-6 against coincidence: one overloaded put name and one get name), the name itself not found (220k candidates at chance)
{
	if (value < 0x80) {
		*out = (unsigned char)value;
		return 1;
	}
	*(unsigned short *)out = htons((unsigned short)(value | 0x8000));
	return 2;
}

int __stdcall CordCon::Cord_Put(unsigned char *out, uint32 value)	// NAME 2 builder [out 2, value 2]; was Cord_Put_Seq 0x854BD0: placeholder; its overloading is thunk-evidenced (the put slots 0x4030F8 / 0x403107 and the get slots 0x41048D / 0x4104D3 pair up, ~1e-6 against coincidence: one overloaded put name and one get name), the name itself not found (220k candidates at chance)
{
	if (value < 0x8000) {
		*(unsigned short *)out = htons((unsigned short)value);
		return 2;
	}
	*(unsigned long *)out = htonl(value | 0x80000000);
	return 4;
}

int __stdcall CordCon::Cord_Get(const unsigned char *in, unsigned short *value)	// NAME 2 builder [in 2, value 2]; was Cord_Get_Small 0x854C20: placeholder; its overloading is thunk-evidenced (the put slots 0x4030F8 / 0x403107 and the get slots 0x41048D / 0x4104D3 pair up, ~1e-6 against coincidence: one overloaded put name and one get name), the name itself not found (220k candidates at chance)
{
	if (*in < 0x80) {
		*value = *in;
		return 1;
	}
	*value = *(unsigned short *)in;
	*value = ntohs(*value) & 0x7FFF;
	return 2;
}

// NOT EXACT (0x854C90, 0.84, explain.py: order-only): the client loads `value` between the call and the 0xFFFF mask
// of the short branch, ours after the mask (12 forms tried: attempts.py show 0x854C90). DEAD in retail: nothing that runs in client.exe calls or references it (callcount run 2026-12-05); retail's /incremental link kept it, our client's link drops it.
int __stdcall CordCon::Cord_Get(const unsigned char *in, uint32 *value)	// NAME 2 builder [in 2, value 2]; was Cord_Get_Seq 0x854C90: placeholder; its overloading is thunk-evidenced (the put slots 0x4030F8 / 0x403107 and the get slots 0x41048D / 0x4104D3 pair up, ~1e-6 against coincidence: one overloaded put name and one get name), the name itself not found (220k candidates at chance)
{
	if (*in < 0x80) {
		unsigned short v = *(const unsigned short *)in; v = ntohs(v); *value = v;
		return 2;
	}
	*value = *(unsigned int *)in;
	*value = ntohl(*value) & 0x7FFFFFFF;
	return 4;
}

// 0x854D00: RC4 with a key per datagram: the session key, the length, the datagram counter, 0.
void CordCon::Encrypt_Data(unsigned char *data, int len, unsigned short counter)
{
	WWPROFILE("CordCon::Encrypt_Data");
	if (Key_ == 0) {
		return;
	}
	struct {
		__int64 Key;
		int Length;
		unsigned short Counter;
		unsigned short Zero;
	} key;
	memcpy(&key.Key, &Key_, sizeof(Key_));
	key.Length = len;
	key.Counter = counter;
	key.Zero = 0;
	RC4Class rc4;
	{
		WWPROFILE("rc4.Prepare_Key");
		rc4.Prepare_Key((unsigned char *)&key, 16);
	}
	{
		WWPROFILE("rc4.RC4");
		rc4.RC4(data, len);
	}
}

// 0x854ED0: RC4 both ways.
void CordCon::Decrypt_Data(unsigned char *data, int len, unsigned short counter)
{
	Encrypt_Data(data, len, counter);
}

// 0x854F00: the datagram's CRC at +5 (over the whole datagram, its own field 0).
void CordCon::Set_Header_CRC(unsigned char *data, int len)
{
	WWPROFILE("CordCon::Set_Header_CRC");
	CordHeader *hdr = (CordHeader *)data;	// NAME 2 builder: the datagram's header
	hdr->CRC = htonl(Cord_CRC(data, len, 0xFFFFFFFF));
}

// 0x854FC0
bool CordCon::buildMsgHeader(unsigned char *out, int *len, int size, int channel, unsigned int seq,
	int frag, int flags)
{
	WWPROFILE("CordCon::buildMsgHeader");
	int pos, n;
	if ((unsigned short)size < 0x80) {
		pos = 1;
		*out = (unsigned char)size;
	} else {
		*(unsigned short *)out = htons((unsigned short)size | 0x8000);
		pos = 2;
	}
	if ((unsigned short)channel < 0x80) {
		out[pos] = (unsigned char)channel;
		n = 1;
	} else {
		*(unsigned short *)(out + pos) = htons((unsigned short)channel | 0x8000);
		n = 2;
	}
	pos += n;
	if (seq < 0x8000) {
		*(unsigned short *)(out + pos) = htons((unsigned short)seq);
		n = 2;
	} else {
		*(unsigned long *)(out + pos) = htonl(seq | 0x80000000);
		n = 4;
	}
	pos += n;
	unsigned char type = (unsigned char)Channels_[channel]->Mode | (flags << 4);
	if (size > CORD_FRAGMENT_SIZE) {
		type |= 0x10;
	}
	out[pos++] = type;
	if (size > CORD_FRAGMENT_SIZE) {
		out[pos++] = frag;
	}
	*len = pos;
	return true;
}

// 0x855100: an empty message on channel 0 (pump: to carry acks, the keep-alive).
void CordCon::Queue_Empty_Message()
{
	CordMessage m;
	m.Length = 0;
	m.TotalLength = 0;
	m.Data = NULL;
	m.Priority = 0;
	m.SendCount = 0;
	m.SendTime.setDay(0);
	m.SendTime.setMsec(0);
	m.Seq = Channels_[0]->NextSeq++;
	Channels_[0]->Queue.push_back(m);
	Channels_[0]->MessageCount++;
	QueuedMessageCount++;
}

// 0x8551F0 NOT EXACT: order (masked residue 2, registers masked 0: after the inlined remove(k) the client reloads this before k; 31 with the quality byte written directly (`out[at++] = ...`), the client's inline budget then calls ArrayList::get out of line where ours inlines it; 49 before `bit8 any = FALSE;` after k and n, wlib's boolean). The quality byte goes through the byte Cord_Put (fb1's lead, 2026-12-04; a CordCon static member, cg1 2026-12-05). fb1's ten loop forms on the 2 rows: attempts.py show 0x8551F0
bool CordCon::buildHeader(unsigned char *out, int *len, unsigned short *counter)
{
	WWPROFILE("CordCon::buildHeader");
	CordHeader *hdr = (CordHeader *)out;
	unsigned char list[0x320];
	int pos = 0;
	hdr->Type = IsServer_ ? CORD_FROM_SERVER : CORD_FROM_CLIENT;
	int acks = 0;
	int resends = 0;
	int entries = 0;
	int last = 0;
	uint32 seq = 0;	// NAME 2 builder: the sequence number being acked
	uint16 session = (uint16)Session_;
	session = htons(session);
	hdr->Session = session;
	*counter = (uint16)DatagramCounter;
	hdr->Counter = htons(*counter);
	hdr->CRC = htonl(0);
	int count = Active_.size();
	int i;
	for (i = 0; i < count; i++) {
		if (acks >= 8) {
			break;
		}
		CordChannel *c = Active_[i];
		if (c->Mode == CordChannel::MODE_RELIABLE_ORDERED && c->ToAck.length() != 0 && c->Expected >= 2) {
			int k = 0;
			int n = c->ToAck.length();
			bit8 any = FALSE;	// NAME 2 builder: an ack was taken off the list
			for (int j = 0; j < n; j++) {
				c->ToAck.get(seq, k);
				if (seq <= c->Expected - 2) {
					c->ToAck.remove(k);
					PendingAcks--;
					any = TRUE;
				} else {
					k++;
				}
			}
			if (any) {
				list[pos++] = ACK_THROUGH;
				pos += Cord_Put(list + pos, (unsigned short)c->Index);
				pos += Cord_Put(list + pos, (uint32)(c->Expected - 2));
				acks++;
				entries++;
			}
		}
	}
	i = -1;
	do {
		i++;
		if (i == (int)Active_.size()) {
			if (entries == last) {
				break;
			}
			last = entries;
			i = 0;
		}
		if (acks < 8 && Active_[i]->ToAck.removeHead(seq)) {
			PendingAcks--;
			list[pos++] = ACK;
			pos += Cord_Put(list + pos, (unsigned short)Active_[i]->Index);
			pos += Cord_Put(list + pos, seq);
			acks++;
			entries++;
		}
		uint32 missing;	// NAME 2 builder: a resend request's sequence number
		if (resends < 0x20 && Active_[i]->ResendRequests.removeHead(missing)) {
			ResendsPending_--;
			list[pos++] = RESEND;
			pos += Cord_Put(list + pos, (unsigned short)Active_[i]->Index);
			pos += Cord_Put(list + pos, missing);
			resends++;
			entries++;
		}
	} while (acks != 8 || resends != 0x20);
	unsigned char flags = 0;
	if (State == CLOSE_SENT || State == CLOSED) {
		flags = CordHeader::FLAG_CLOSING;
	}
	if (entries != 0) {
		flags |= CordHeader::FLAG_ACKS;
	}
	hdr->Flags = flags;
	int at = sizeof(CordHeader);	// NAME 2 builder: the write position after the header
	if (entries != 0) {
		out[sizeof(CordHeader)] = (unsigned char)entries;
		at = sizeof(CordHeader) + 1;
	}
	at += Cord_Put(out + at, (unsigned char)Quality_);
	if (entries != 0) {
		memcpy(out + at, list, pos);
		at += pos;
	}
	*len = at;
	return true;
}

/*
**	Reconstruction notes
**
**	* The client's handlePacket holds a lock object for the whole call (0x8BA300 / 0x8BA4F0) and
**	  logs through WWOnline's debug macros ('INF ', the time, file and line: 'Dup ack', 'This is
**	  probably a bug! ACK for non-close message recvd'); neither is rebuilt.
**	* Acks: kind 0 removes the one sent record with that sequence number (none: 'Dup ack',
**	  +0x80), kind 2 every record up to it, kind 1 moves the record to the front of the sent list
**	  with its timer cleared (a resend request). An ack takes the record's bytes out of the send
**	  window (CordStatsClass::On_Ack); an ack for a record sent once, under a day old, is a
**	  round-trip sample; a dup ack counts as a loss and doubles the round-trip sample.
**	* Channel 0 carries the 0-byte mode-5 block that ends most datagrams (its sequence number counts
**	  the sender's datagrams); handlePacket acks nothing and stores nothing for it.
**	* buildHeader acks a reliable channel's in-order run with one kind-2 entry up to Expected - 2,
**	  then the rest one by one; the first datagram's ack therefore has the form [2 ch n][0 ch n+1].
*/
