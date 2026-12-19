// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\wwudp\cordmgr.cpp (client 0x856970-0x85AED0)
**
**	Pump, Process_CORD_Packet, Process_SYN1_Packet, Process_SYN2_Packet and Find_Data_Socket follow the
**	client's code. The client's log calls
**	(E&B's log 0x4BC130 with __FILE__ / __LINE__, category "UDP") sit on their lines, 592 and 1272, INFMSG on 1120
**	(D25): the blank stretches below hold the place of the functions not rebuilt. Notes at the end.
*/

// E&B built its own code with WWLib's profiler on (WWProfileManager::Start_Profile 0x9EA930).
#define ENABLE_WWPROFILE
#include "cordmgr.h"
#include "wwprofile.h"
#include "mpmath.h"
#include "srandom.h"
#include <string.h>
#include "..\..\libs\wwonline\wlib\wdebug.h"	// E&B's INFMSG (MsgManager::infoStream 0x8B5B90)
// E&B's message reporter 0x4BC130 (cdecl, printf-style; message.cpp's 0x4BC260 is its sibling): the
// sender, the category, the file and line, a format (D81: the client pushes its pooled "" 0xBDA908 as the
// sender, as dbgmgr.cpp does). Not rebuilt: a program that links CordMgr defines it
// (tests/udpreplay does). The asserts and these calls sit on the client's lines (D25), so
// this block keeps the eight lines the stand-in class took.
//
#include "..\shared\message.h"	// Message_Warn / Message_Info: the client's WWPROFILE labels (D198)

#include <string>	// the client object ends with <string>'s guard 0x85BC50 (CRT entry 792)
// 0x8B3EC0 (Cord_CRC) moved to its client object libs\wwonline\wlib\unknown_8b3e70.cpp (D25: blank lines keep log lines).

// 0x856970: the members zeroed (+0x04 left to Init), then Init inlined.
static inline void Cord_Put_Short(unsigned char *p, unsigned short value) { *(unsigned short *)p = htons(value); }	// device (D302): inline-helper, holds 0x85A220 0x858A60 (a packed struct or cast stores through one pointer: res 15-23, cm1 b6; Pump_Connections' direct htons / htonl stores lose 0x858A60, 2026-12-16 PR #728)  // NAME 2 builder [p 2, value 2]: what it does
static inline void Cord_Put_Long(unsigned char *p, unsigned long value) { *(unsigned long *)p = htonl(value); }	// device (D302): inline-helper, holds 0x85A220 0x858A60 (a packed struct or cast stores through one pointer: res 15-23, cm1 b6; Pump_Connections' direct htons / htonl stores lose 0x858A60, 2026-12-16 PR #728)  // NAME 2 builder [p 2, value 2]: what it does
CordMgr::CordMgr() :
	Protocol_(0x14),
	NextSession_(0),
	Unknown0C(0),
	MaxPerSocket_(0)
{
	Initialize();
}

// 0x856D80 (no caller): the constructor's, then a listening socket on ip:port.
CordMgr::CordMgr(unsigned long ip, unsigned short port) :  // NAME 2 builder [CordMgr, ip, port]: listening ctor
	Protocol_(0x14),
	NextSession_(0),
	Unknown0C(0),
	MaxPerSocket_(0)
{
	Initialize();
	Listen(ip, port);
}


// 0x8570C0 (no caller; in the client after the constructors)
void CordMgr::Initialize()
{
	SecureRandomClass random;	// NAME 2 builder
	Unknown04 = random.Randval();
	NextSession_ = (unsigned short)random.Randval() ^ (unsigned short)time(NULL) ^ 0x2121;
	ServerKey.Load(file_auto_ptr(_TheFileFactory, "server_rsa_keyset.dat"));
}

// 0x857590: the listening sockets closed, then the connections, the handshakes and the data sockets
// deleted from the front of their lists. The client calls the destructor of Connections_ (+0x34)
// out of line; exact since wlib's getPointer NULLs its pointer on a miss itself (NW6), the call-site
// NULL below kept (identical code either way).
CordMgr::~CordMgr()
{
	Unlisten(0, 0);
	while (Connections_.length() != 0) {
		CordCon *con = NULL;	// NAME 2 builder
		Connections_.get(con, 0);
		delete con;
		Connections_.remove(0);
	}
	while (Pending_.length() != 0) {
		CordConnectingClass *d = NULL;	// NAME 2 builder
		Pending_.get(d, 0);
		delete d;
		Pending_.remove(0);
	}
	Releases_.clear();
	while (DataSockets_.length() != 0) {
		CordDataSocketClass *ds;	// NAME 2 builder
		if (!DataSockets_.getPointer(&ds, 0)) {
			ds = NULL;
		}
		delete ds->Socket;
		DataSockets_.remove(0);
	}
}

// 0x8578C0 (no caller; in the client after the destructor): Connect's buffer loop on its own: MaxPerSocket_
// (8 when 0) x 16 KB, one connection less while SetInputBuffer / SetOutputBuffer can't have it.
void CordMgr::Set_Buffers(UDP *udp)
{
	if (MaxPerSocket_ == 0) {
		MaxPerSocket_ = 8;
	}
	while (MaxPerSocket_ > 1) {
		int bytes = MaxPerSocket_ << 14;
		int ok = 1 & udp->SetInputBuffer(bytes);
		ok &= udp->SetOutputBuffer(bytes);
		if (ok == 1) {
			break;
		}
		MaxPerSocket_--;
	}
}

// 0x857940 (in the client after the destructor): a socket with 32 KB buffers bound to ip:port, kept
// in ListenSockets_; deleted when Bind fails. The record is made before Bind (the client widens the
// port then).
bool CordMgr::Listen(unsigned int ip, unsigned short port)
{
	UDP *udp = new UDP;
	udp->SetInputBuffer(0x8000);
	udp->SetOutputBuffer(0x8000);
	CordListenSocketClass record = { udp, ip, port };
	if (udp->Bind(ip, port) != 0) {
		delete udp;
		return(false);
	}
	ListenSockets_.addTail(record);
	return(true);
}

// 0x857C00: closes the listening sockets on ip / port (0: any) and drops their records; true when it
// closed one. The record pointer is NULL past the end, as the client's (it then reads through it).
bool CordMgr::Unlisten(unsigned int ip, unsigned short port)
{
	int index = 0;
	int removed = 0;
	for (int n = 0; n < ListenSockets_.length(); n++) {
		CordListenSocketClass *ls;
		if (!ListenSockets_.getPointer(&ls, index)) {
			ls = NULL;
		}
		if ((ls->Unknown04 == ip || ip == 0) && (ls->Unknown08 == port || port == 0)) {
			delete ls->Socket;
			ListenSockets_.remove(index);
			removed++;
		} else {
			index++;
		}
	}
	if (removed != 0) {
		return(true);
	}
	return(false);
}

// 0x857DE0: the set of every data and listening socket, then wnet's UDP::Wait on the last one (FD_SET before
// the udp store keeps this in ecx and the socket in eax, as the client's).
int CordMgr::Wait(int sec, int usec)
{
	fd_set given;
	int count = DataSockets_.length();
	UDP *udp = 0;
	FD_ZERO(&given);
	int i;
	for (i = 0; i < count; i++) {
		CordDataSocketClass record;
		DataSockets_.get(record, i);
		FD_SET((unsigned int)record.Socket->getFD(), &given);
		udp = record.Socket;
	}
	for (i = 0; i < ListenSockets_.length(); i++) {
		CordListenSocketClass record;
		ListenSockets_.get(record, i);
		FD_SET((unsigned int)record.Socket->getFD(), &given);
		udp = record.Socket;
	}
	if (udp) {
		fd_set ready;
		return udp->Wait(sec, usec, given, ready);
	}
	return 0;
}










































































































































#include <stdio.h>
#include <ctype.h>

// 0x857F20. Every data socket, then every
// listening one, until Read says nothing more (< 0); SYN1 / SYN2 only on a listening socket, the data only on a data
// socket. A datagram nobody takes is logged (line 592) and answered with a go-away (Send_Go_Away, inlined) unless it
// is an ACK1 / ACK2 or the ACK2 of a connection still in the handshake (line 618). Then every connection's pump.
bit8 CordMgr::Pump()
{
	WWPROFILE("CordMgr::Pump");
	CordCon *con = NULL;
	unsigned char buf[0x400];
	sockaddr_in from;
	int data_count = DataSockets_.length(); int i = 0;	// NAME 2 builder [data_count, i]
	int total = ListenSockets_.length() + data_count;
	for (; i < total; i++) {
		bool listening;
		UDP *socket;
		int unknown;
		int logged;
		if (i < DataSockets_.length()) {
			CordDataSocketClass d;
			if (!DataSockets_.get(d, i)) {
				continue;
			}
			listening = false;
			unknown = 0;
			socket = d.Socket;
			logged = d.Unknown08;
		} else {
			CordListenSocketClass l;
			if (!ListenSockets_.get(l, i - data_count)) {
				continue;
			}
			listening = true;
			logged = 0;
			socket = l.Socket;
			unknown = l.Unknown08;
		}
		int len;
		while ((len = socket->Read(buf, 0x400, &from)) >= 0) {
			if (len == 0) {
				Process_Zero_Read(&from);
				continue;
			}
			if (len < 4) {
				continue;
			}
			unsigned char type = buf[0];	// NAME 2 builder: the datagram's first byte
			bit8 taken = FALSE;	// NAME 2 builder: a Process_* took the datagram
			if (type == CORD_SYN1) {
				if (listening == true) {
					taken = Process_SYN1_Packet(buf, len, from, socket, unknown);
				}
			} else if (type == CORD_ACK1) {
				taken = Process_ACK1_Packet(buf, len, from, socket, unknown);
			} else if (type == CORD_SYN2) {
				if (listening == true) {
					taken = Process_SYN2_Packet(buf, len, from, socket, unknown);
				}
			} else if (type == CORD_ACK2) {
				taken = Process_ACK2_Packet(buf, len, from, socket, unknown);
			} else if ((type == CORD_FROM_SERVER || type == CORD_FROM_CLIENT) && !listening) {
				taken = Process_CORD_Packet(buf, len, from, socket, unknown, type);
			} else if (type == CORD_GO_AWAY) {
				Process_Go_Away_Packet(buf, len, from, socket, unknown);
				continue;
			}
			if (taken) {
				continue;
			}
			uint32 lip = 0;
			unsigned short lport = 0;
			socket->getLocalAddr(lip, lport); in_addr local; local.s_addr = lip;	// NAME 2 builder [local]: the socket's own address
			char from_text[0x80];
			char local_text[0x80];
			char bytes[0x80];
			sprintf(from_text, "%s", inet_ntoa(from.sin_addr));
			sprintf(local_text, "%s", inet_ntoa(local));
			memset(bytes, 0, sizeof(bytes));
			for (int k = 0; k < (len > 16 ? 16 : len); k++) {
				if (isgraph(buf[k])) {
					sprintf(bytes + strlen(bytes), "'%c'", buf[k]);
				} else {
					sprintf(bytes + strlen(bytes), "%d ", buf[k]);
				}
			}


























































































































































































				Message_Warn("", "UDP", __FILE__, __LINE__, "Unexpected packet: (%d) (%s : %d) -> (%d [%d]) (%s)",
					len, from_text, from.sin_port, lport, logged, bytes);
			unsigned short session = 0;
			if ((type == CORD_FROM_SERVER || type == CORD_FROM_CLIENT) && len >= 3) {
				session = ntohs(((CordHeader *)buf)->Session);
			}
			bool reply = true;
			if (type == CORD_ACK1 || type == CORD_ACK2) {
				reply = false;
			}
			if (type == CORD_FROM_SERVER) {
				CordConnectingClass *c = NULL;
				for (int p = 0; p < Pending_.length(); p++) {
					Pending_.get(c, p);
					if (c->Ip == ntohl(from.sin_addr.s_addr) && c->Session == session) {











						Message_Info("", "UDP", __FILE__, __LINE__, "We must have dropped an ack2 packet to the client!: %d", session);
						goto next;
					}
				}
			}
			if (reply) {
				int answered = type; Send_Go_Away(socket, ntohl(from.sin_addr.s_addr), ntohs(from.sin_port), answered, session);	// NAME 2 builder [answered]: the type the go-away answers
			}
next:
			;
		}
	}
	Xtime now;
	for (int c = 0; c < Connections_.length(); c++) {
		Connections_.get(con, c);
		con->pump(now);
	}
	Pump_Connections();
	Pump_Releases();
	return true;
}

// 0x858640 (between Pump and Process_Go_Away_Packet in the client; inlined in Pump, no caller): a go-away
// (type 6) to ip:port on udp: the address and port again, the type it answers, the session.
void CordMgr::Send_Go_Away(UDP *udp, unsigned int ip, unsigned short port, unsigned char type, unsigned short session)
{
	unsigned char buf[0x100];
	CordGoAwayPacket *packet = (CordGoAwayPacket *)buf;
	packet->Type = CORD_GO_AWAY;
	packet->Ip = htonl(ip);
	packet->Port = htons(port);
	packet->Answers = type;
	packet->Session = htons(session);
	udp->Write(buf, 10, ip, port);
}















// 0x8586D0: 06, the address (4 bytes), the port (2), the type it answers, the session (2). Types 4 / 5: the connection on a socket bound to that port, to the sender's address and port, with that session, goes away. Types 0 / 2 (a refused handshake): every connecting record on such a socket to that address dates from 1970, so Pump_Connections gives up. Each field is read, then swapped in place (Kettler's idiom, ip too: its value is not used), and each of the connection's three values is read into a local before its compare, with the same load order as Process_Zero_Read.
bit8 CordMgr::Process_Go_Away_Packet(uint8 *data, int len, sockaddr_in &from, UDP *socket, int unknown)
{
	WWPROFILE("CordMgr::Process_Go_Away_Packet");
	if (len != sizeof(CordGoAwayPacket)) {
		return false;
	}
	CordGoAwayPacket *pkt = (CordGoAwayPacket *)data;	// NAME 2 builder
	uint32 ip = pkt->Ip;	// NAME 2 builder
	ip = ntohl(ip);
	uint16 port = pkt->Port;	// NAME 2 builder
	port = ntohs(port);
	uint8 type = pkt->Answers;	// NAME 2 builder
	uint16 session = pkt->Session;	// NAME 2 builder
	session = ntohs(session);
	switch (type) {
		case CORD_FROM_SERVER:
		case CORD_FROM_CLIENT:
		{
			CordCon *con = NULL;	// NAME 2 builder: the connection being checked
			for (int i = 0; i < Connections_.length(); i++) {
				Connections_.get(con, i);
				uint32 lip = 0;
				unsigned short lport = 0;
				con->Udp_->getLocalAddr(lip, lport);
				if (lport == port) {
					unsigned int cip = con->getIP();	// NAME 2 builder: peer address in host order
					unsigned int sender = ntohl(from.sin_addr.s_addr);	// NAME 2 builder: the sender's address in host order
					if (sender == cip) {
						unsigned short cport = con->getPort();	// NAME 2 builder: peer port in host order
						if (ntohs(from.sin_port) == cport) {
							int csession = con->Session_;	// NAME 2 builder: the connection's session id
							if (csession == session) {
								con->Go_Away();
								return true;
							}
						}
					}
				}
			}
			break;
		}
		case CORD_SYN1:
		case CORD_SYN2:
		{
			CordConnectingClass *c = NULL; for (int p = 0; p < Pending_.length(); p++) {
				Pending_.get(c, p);
				uint32 lip = 0;
				unsigned short lport = 0;
				c->Socket->getLocalAddr(lip, lport);
				if (lport == port && ntohl(from.sin_addr.s_addr) == c->Ip && ntohs(from.sin_port) == c->Port) {
					c->Created = 1;
				}
			}
			break;
		}
	}
	return false;
}

// 0x858980: the connections to that address and port go away; the connecting records to it age 5 s.
void CordMgr::Process_Zero_Read(sockaddr_in *from)
{
	CordCon *con = NULL;
	for (int i = 0; i < Connections_.length(); i++) {
		Connections_.get(con, i);
		if (con->getIP() == ntohl(from->sin_addr.s_addr)) {
			if (con->getPort() == ntohs(from->sin_port)) {
				con->Go_Away();
			}
		}
	}

	// The pending record reads its fields after conversion (0x858A02 and 0x858A10).
	CordConnectingClass *c;
	for (int p = 0; p < Pending_.length(); p++) {
		Pending_.get(c, p);
		if (c->Ip == ntohl(from->sin_addr.s_addr) && c->Port == ntohs(from->sin_port)) {
			c->Created.addSeconds(-5);
		}
	}
}

// 0x858A60: resend handshake packets once per second; timeouts become closed connections.
// The timeout path uses the same connection scope before deletion as ACK2 at 0x85ABB0.
bit8 CordMgr::Pump_Connections()
{
	WWPROFILE("CordMgr::Pump_Connections");
	unsigned char buf[0x200];
	unsigned char key[0x200];
	Xtime now;
	Xtime resend;
	Xtime timeout;
	resend.addSeconds(-1);
	timeout.addSeconds(-60);
	int count = Pending_.length();
	int i = 0;
	CordConnectingClass *c;
	for (int k = 0; k < count; k++) {
		Pending_.get(c, i);
		if (c->Created < timeout) {
			{
				CordCon *con = new CordCon(c->Ip, c->Port, c->Session, 0, false, NULL, 0, c->Key);	// NAME 2 builder: timeout connection at 0x858B75
				AllConnections_.addTail(con);
				Connections_.addTail(con);
			}
			delete c;
			Pending_.remove(i);
			i--;
		}

		// SYN1 and SYN2 both store the session in network order at offset 2 (0x858C6A, 0x858CCB).
		if (c->State == CordConnectingClass::STATE_SEND_SYN1) {
			if (resend > c->LastSend) {
				CordSyn1Packet *syn1 = (CordSyn1Packet *)buf;	// NAME 2 builder
				syn1->Type = CORD_SYN1;
				syn1->Protocol = Protocol_;
				Cord_Put_Short((uint8 *)&syn1->Session, (uint16)c->Session);
				uint16 port = c->Port;	// NAME 2 builder
				c->Socket->Write(buf, sizeof(CordSyn1Packet), c->Ip, port);
				c->LastSend = now;
			}
		} else if (c->State == CordConnectingClass::STATE_SEND_SYN2 && resend > c->LastSend) {
			CordSyn2Header *syn2 = (CordSyn2Header *)buf;	// NAME 2 builder
			syn2->Type = CORD_SYN2;
			uint8 protocol = Protocol_;	// NAME 2 builder
			syn2->Protocol = protocol;
			Cord_Put_Short((uint8 *)&syn2->Session, (uint16)c->Session);
			// SYN2 echoes the two cookie words at 0x858CD9 and 0x858CEB.
			Cord_Put_Long((uint8 *)&syn2->Cookie1, c->Ack1Word1);
			Cord_Put_Long((uint8 *)&syn2->Cookie2, c->Ack1Word2);
			Cord_Put_Long((uint8 *)&syn2->MaxWindow, 0x4000);
			const digit *encrypted = c->EncryptedKey;	// NAME 2 builder
			unsigned int n = XMP_Encode(key, encrypted, 0x40);	// NAME 2 builder
			Cord_Put_Long((uint8 *)&syn2->KeyLen, n);
			memcpy(buf + sizeof(CordSyn2Header), key, n);
			c->Socket->Write(buf, n + sizeof(CordSyn2Header), c->Ip, c->Port);
			c->LastSend = now;
		}
		i++;
	}
	return true;
}

// 0x858EC0: a data socket with fewer than MaxPerSocket_ connections, else a new one (ports 3755-3759, else
// any) with the largest buffers it can get; the session id is the manager's counter (+0x1337 each time), the
// key Randval() << 24 ^ Randval() (SecureRandomClass) when the connection is encrypted.
int CordMgr::Connect(unsigned long ip, unsigned short port, bool encrypt)
{
	int index = -1;
	CordDataSocketClass *record;
	for (int i = 0; i < DataSockets_.length(); i++) {
		if (!DataSockets_.getPointer(&record, i)) {
			record = NULL;
		}
		if (record->Unknown04 < MaxPerSocket_ && !record->Unknown0C) {
			index = i;
			break;
		}
	}
	if (index == -1) {
		UDP *udp = new UDP;
		int result;
		for (int j = 0; j < 5; j++) {
			result = udp->Bind((unsigned int)0, (unsigned short)(3755 + j));
			if (result == 0) {
				break;
			}
		}
		if (result != 0) {
			udp->Bind((unsigned int)0, 0);
		}
		Set_Buffers(udp);











		CordDataSocketClass rec;
		rec.Socket = udp;
		rec.Unknown04 = 0;
		rec.Unknown08 = 0;
		rec.Unknown0C = false;
		DataSockets_.addTail(rec);
		if (!DataSockets_.getPointer(&record, DataSockets_.length() - 1)) {
			record = NULL;
		}
	}
	record->Unknown04++;
	CordConnectingClass *c = new CordConnectingClass;
	c->Ip = ip;
	c->Port = port;
	c->Session = NextSession_;
	NextSession_ += 0x1337;
	c->Socket = record->Socket;
	c->Record = record;
	c->State = CordConnectingClass::STATE_SEND_SYN1;
	c->Ack1Word2 = 0;
	c->Ack1Word1 = 0;
	c->Unknown24 = 0;
	c->LastSend.setDay(0);
	c->Created.update();
	if (encrypt) {
		SecureRandomClass random;
		c->Key = random.Randval();
		c->Key <<= 24;
		c->Key ^= random.Randval();
	} else {
		c->Key = 0;
	}
	Pending_.addTail(c);
	return(c->Session);
}

// 0x859440: wlib ArrayList's remove inlined once, as the client's.
bool CordMgr::Find_Connection(CordCon **con, unsigned int port, int session)
{
	int i;
	bool found = false;
	for (i = 0; i < AllConnections_.length(); i++) {
		AllConnections_.get(*con, i);
		CordCon *c = *con;
		if (session == 0 ? (c->IsServer_ && port == c->Unknown0C) : (!c->IsServer_ && session == c->Session_)) {
			found = true;
			break;
		}
	}
	if (!found) {
		return false;
	}
	AllConnections_.remove(i);
	return true;

}

// 0x8595B0: as 0x859440 (the shrink out of line, 0x85B8B0). A handshake record is deleted but
// left in Pending_, as the client leaves it.
bool CordMgr::Cancel_Connect(int session)
{
	int i;
	CordCon *con;
	for (i = 0; i < AllConnections_.length(); i++) {
		AllConnections_.get(con, i);
		if (con->Session_ == session && !con->IsServer_) {
			AllConnections_.remove(i);
			delete con;
			return true;
		}
	}
	CordConnectingClass *c;
	for (i = 0; i < Pending_.length(); i++) {
		Pending_.get(c, i);
		if (c->Session == session) {
			delete c;
			return true;
		}
	}
	return false;
}

// 0x8596F0: called by the game's connection (app\common, 0x82CDC0 / 0x82D1B0 / 0x82D3B0).
bool CordMgr::Release(CordCon *con)
{
	con->close(false);
	CordReleaseClass r;
	r.Con = con;
	r.Time = (unsigned int)time(0) + 30;
	Releases_.addTail(r);
	return true;
}

// 0x8598F0 (via the game's 0x82E1D0; after Release 0x8596F0 in the client, here last so the log
// calls keep their lines)
int CordMgr::Pending_Messages()
{
	CordCon *con = 0;
	int total = 0;
	for (int i = 0; i < Connections_.length(); i++) {
		Connections_.get(con, i);
		total += con->Pending_Messages();
	}
	return total;
}








































































































































// 0x859940: as many entries as the list holds while it shrinks; a due one
// leaves the list, and its connection, when still open, leaves Connections_, its socket's count
// and memory (INFMSG on the client's line 1120).
bit8 CordMgr::Pump_Releases()
{
	WWPROFILE("CordMgr::Pump_Releases");
	CordCon *con = NULL;
	int at = 0;
	for (int k = 0; k < Releases_.length(); k++) {
		CordReleaseClass r;
		Releases_.get(r, at);
		if ((int)r.Time > (int)time(0)) {
			at++;
			continue;
		}
		for (int i = 0; i < Connections_.length(); i++) {
			Connections_.get(con, i);
			if (con != r.Con) {
				continue;
			}
			Connections_.remove(i);
			for (int d = 0; d < DataSockets_.length(); d++) {
				CordDataSocketClass *ds; DataSockets_.getPointer(&ds, d); if (ds->Socket == con->Udp_) {
					ds->Unknown04--;
				}
			}
			delete con;
			INFMSG(Connections_.length() << " UDP connections managed");
			break;
		}
		Releases_.remove(at);
	}
	return true;
}

// @0x859D50
CordDataSocketClass *CordMgr::Get_Data_Socket(int unknown)
{
	WWPROFILE("CordMgr::Get_Data_Socket");
	int index = -1;
	CordDataSocketClass *record = NULL;
	for (int i = 0; i < DataSockets_.length(); i++) {
		if (!DataSockets_.getPointer(&record, i)) {
			record = NULL;
		}
		if (record->Unknown04 < MaxPerSocket_ && record->Unknown08 == unknown && record->Unknown0C) {
			index = i;
			break;
		}
	}
	if (index == -1) {
		CordDataSocketClass rec;
		rec.Socket = new UDP;
		do {
			if (Unknown0C == 0) {
				Unknown0C = rand() % 500 + 3000;
			}
			Unknown0C++;
			if (Unknown0C == 3500) {
				Unknown0C = 3000;
			}
		} while (rec.Socket->Bind((unsigned int)0, (unsigned short)Unknown0C) != 0);
		Set_Buffers(rec.Socket);
		rec.Unknown04 = 0;
		rec.Unknown08 = unknown;
		rec.Unknown0C = true;
		DataSockets_.addTail(rec);
		index = DataSockets_.length() - 1;
		DataSockets_.getPointer(&record, index);
	}
	return record;
}

// 0x859F80: the record of a data socket.
CordDataSocketClass *CordMgr::Find_Data_Socket(UDP *socket)
{
	WWPROFILE("CordMgr::Find_Data_Socket");
	CordDataSocketClass *s = NULL;
	int count = DataSockets_.length();
	for (int i = 0; i < count; i++) {
		DataSockets_.getPointer(&s, i);
		if (s->Socket == socket) {
			break;
		}
	}
	return s;
}

// @0x85A000
bit8 CordMgr::Process_CORD_Packet(uint8 *data, int len, sockaddr_in &from, UDP *socket, int unknown,
	uint8 type)
{
	WWPROFILE("CordMgr::Process_CORD_Packet");
	CordCon *con = NULL;
	bool handled = false;
	unsigned short id;
	if (len < 12) {
		return false;
	}
	for (int i = 0; i < Connections_.length(); i++) {
		Connections_.get(con, i);
		unsigned long ip = con->getIP();	// NAME 2 builder: peer address in host order
		int session = con->Session_;
		id = ntohs(((CordHeader *)data)->Session);
		unsigned long address = from.sin_addr.s_addr;	// NAME 2 builder
		address = ntohl(address);
		if (ip == address && (unsigned short)session == id) {
			if ((type == CORD_FROM_SERVER && con->IsServer_ == false) || (type == CORD_FROM_CLIENT && con->IsServer_ == true)) {
				handled = true;
				if (con->handlePacket(data, len)) {
					con->Port_ = ntohs(from.sin_port);
					break;
				}

































































				__int64 key = con->Key_;
				Message_Warn("", "UDP", __FILE__, __LINE__, "Packet failed validation (%p : %d (key=%d))",
					ntohl(from.sin_addr.s_addr), ntohs(from.sin_port), key);
			}
		}
	}
	return handled;
}

// 0x85A220 (no caller; in the client after Process_CORD_Packet): the six values in network order, then
// Unknown04 (Init's random word), 22 bytes in a zeroed 512-byte block, hashed by WWOnline's SHA-1 0x8B4A90;
// the digest's five words xored.
unsigned int CordMgr::Compute_Ticks(unsigned short port1, unsigned int ip1, unsigned int ip2, unsigned short port2,
	unsigned int ip3, unsigned short port3)
{
	WWPROFILE("CordMgr::Compute_Ticks");
	unsigned char buf[0x200];
	memset(buf, 0, sizeof(buf));
	Cord_Put_Short(buf + 0, port1);
	Cord_Put_Long(buf + 2, ip1);
	Cord_Put_Long(buf + 6, ip2);
	Cord_Put_Short(buf + 10, port2);
	Cord_Put_Long(buf + 12, ip3);
	Cord_Put_Short(buf + 16, port3);
	Cord_Put_Long(buf + 18, Unknown04);
	unsigned int digest[5];
	memset(digest, 0, sizeof(digest));
	Cord_SHA(buf, 0x16, digest);
	unsigned int ticks = 0;
	for (int i = 0; i < 5; i++) {
		ticks ^= digest[i];
	}
	return ticks;
}

// 0x85A3B0 / 0x85AB30: the client takes no SYN (the server's side of the handshake): a record known to be null,
// its block compiled out (the client's EH frame keeps the profile sample only). The dead block (its body not evidence:
// any body the optimiser drops) keeps Pump from inlining them, as the client's Pump calls both. The unwind maps are
// the evidence for the rest: the sample's funclet reads [ebp-0x42C] in SYN1 and [ebp-0x150] in SYN2, so 0x424 / 0x148
// bytes of function-scope locals of the dropped block sit above it (reply stands in for them), and only SYN2 has the
// NULL-action state 1 that the delete of the record gives (U2, run 2026-12-03-day).
bit8 CordMgr::Process_SYN1_Packet(uint8 *data, int len, sockaddr_in &from, UDP *socket, int unknown)
{
	WWPROFILE("CordMgr::Process_SYN1_Packet");
	CordConnectingClass *c = NULL;
	unsigned char reply[0x424];	// NAME 2 builder: reply: a stand-in for the dropped block's locals (the sample's funclet offset)
	if (c != NULL) {
		memcpy(reply, data, len);
		c->Ip = ntohl(from.sin_addr.s_addr);
		c->Port = ntohs(from.sin_port);
		CordSyn1Packet *syn1 = (CordSyn1Packet *)data;	// NAME 2 builder
		c->Session = ntohs(syn1->Session);
		c->Socket = socket;
		c->Unknown24 = unknown;
		c->State = CordConnectingClass::STATE_RECV_SYN1;
		Pending_.addTail(c);
		return true;
	}
	return false;
}

// 0x85A430: ACK1 (1, protocol, session, two words, modulus/exponent lengths and big-endian data; each check has its own return).
// for a connection in state 1: the session key in the low 64 bits of a random number below the modulus, encrypted with
// an RSAKeyClass of the two (Key_Exchange 0x829180's form); a zero modulus or exponent: the key's low word. State 3.
bit8 CordMgr::Process_ACK1_Packet(uint8 *data, int len, sockaddr_in &from, UDP *socket, int unknown)
{
	WWPROFILE("CordMgr::Process_ACK1_Packet");
	if (len < 0x14) {
		return false;
	}
	CordAck1Header *hdr = (CordAck1Header *)data;	// NAME 2 builder
	uint8 type = hdr->Type;	// NAME 2 builder
	uint8 protocol = hdr->Protocol;	// NAME 2 builder
	uint16 session = hdr->Session;	// NAME 2 builder
	session = ntohs(session);
	uint32 word1 = hdr->Cookie1;	// NAME 2 builder
	word1 = ntohl(word1);
	uint32 word2 = hdr->Cookie2;	// NAME 2 builder
	word2 = ntohl(word2);
	BigInt n;
	BigInt e;
	uint32 mlen = hdr->ModulusLen;	// NAME 2 builder
	mlen = ntohl(mlen);
	uint32 offset = mlen + sizeof(CordAck1Header);	// NAME 2 builder
	if (offset > (unsigned long)len) {
		return false;
	}
	if (mlen == 0) {
		return false;
	}
	n.Unsigned_Decode(data + sizeof(CordAck1Header), mlen);
	uint32 elen = *(uint32 *)(data + offset);	// NAME 2 builder
	elen = ntohl(elen);
	offset += 4;
	if (elen + offset > (unsigned long)len) {
		return false;
	}
	if (elen == 0) {
		return false;
	}
	e.Unsigned_Decode(data + offset, elen);
	if (protocol != Protocol_ || type != CORD_ACK1) {
		return false;
	}
	CordConnectingClass *c = NULL;
	for (int i = 0; i < Pending_.length(); i++) {
		Pending_.get(c, i);
		if (c->Ip == ntohl(from.sin_addr.s_addr) && c->Port == ntohs(from.sin_port)
			&& c->Session == session && c->State == CordConnectingClass::STATE_SEND_SYN1) {
			if (word1 == 0 && word2 == 0) {
				c->State = CordConnectingClass::STATE_ABORTED;		// both cookie words 0 (0x85A64F): refused; no more SYN2, the 60 s time-out closes it (a zero key takes the else-if below)
				break;
			}
			BigInt zero;
			if (n != zero && e != zero && c->Key != 0) {
				RSAKeyClass<MAX_UNIT_PRECISION> key;  // NAME 2 builder
				key.Modulus = n;
				key.Exponent = e;
				BigInt m;
				unsigned __int64 mask = 1;
				for (unsigned int bit = 0; bit < 64; bit++) {
					if (c->Key & mask) {
						m.Set_Bit(bit);
					}
					mask <<= 1;
				}
				SecureRandomClass random;
				for (bit = 64; bit < (unsigned int)(n.BitCount() - 1); bit++) {
					if (random.Randval() & 1) {
						m.Set_Bit(bit);
					}
				}
				BigInt cipher;
				cipher = key.Encrypt(m);
				c->EncryptedKey = cipher;
			} else if (n == zero || e == zero) {
				c->EncryptedKey = BigInt((unsigned long)c->Key);
			}
			c->State = CordConnectingClass::STATE_SEND_SYN2;
			c->LastSend.set(0, 0);
			c->Ack1Word1 = word1;
			c->Ack1Word2 = word2;
			return true;
		}
	}
	return false;
}

bit8 CordMgr::Process_SYN2_Packet(uint8 *data, int len, sockaddr_in &from, UDP *socket, int unknown)
{
	WWPROFILE("CordMgr::Process_SYN2_Packet");
	CordConnectingClass *c = NULL;
	unsigned char reply[0x148];	// NAME 2 builder: reply: a stand-in for the dropped block's locals (the sample's funclet offset)
	if (c != NULL) {
		memcpy(reply, data, len);
		c->Ip = ntohl(from.sin_addr.s_addr);
		c->Port = ntohs(from.sin_port);
		CordSyn2Header *syn2 = (CordSyn2Header *)data;	// NAME 2 builder
		c->Session = ntohs(syn2->Session);
		c->Socket = socket;
		c->Unknown24 = unknown;
		c->State = CordConnectingClass::STATE_RECV_SYN2;
		Pending_.addTail(c);
		return true;
	}
	delete c;
	return false;
}


// 0x85ABB0: ACK2 (3, protocol, session, 2 bytes, the data port, a word) for a
// connection in the handshake: its CordCon (the word is the constructor's 7th argument), in
// both connection lists; the handshake record goes.
bit8 CordMgr::Process_ACK2_Packet(uint8 *data, int len, sockaddr_in &from, UDP *socket, int unknown)
{
	WWPROFILE("CordMgr::Process_ACK2_Packet");
	if (len != sizeof(CordAck2Packet)) {
		return false;
	}
	CordAck2Packet *ack2 = (CordAck2Packet *)data;	// NAME 2 builder
	uint8 type = ack2->Type;	// NAME 2 builder
	uint8 protocol = ack2->Protocol;	// NAME 2 builder
	uint16 session = ack2->Session;	// NAME 2 builder
	session = ntohs(session);
	uint16 ignored = ack2->Unknown04;	// NAME 1 neutral: CordAck2Packet::Unknown04, read, swapped and dropped
	ignored = ntohs(ignored);
	uint16 port = ack2->DataPort;	// NAME 2 builder
	port = ntohs(port);
	uint32 word = ack2->MaxWindow;	// NAME 2 builder
	word = ntohl(word);
	if (protocol != Protocol_ || type != CORD_ACK2) {
		return false;
	}
	CordConnectingClass *c = NULL;
	for (int i = 0; i < Pending_.length(); i++) {
		Pending_.get(c, i);
		if (c->Ip != ntohl(from.sin_addr.s_addr) || c->Port != ntohs(from.sin_port)
			|| c->Session != session) {
			continue;
		}
		c->State = CordConnectingClass::STATE_CONNECTED;
		{
			CordCon *con = new CordCon(c->Ip, port, session, 0, false, c->Socket, (int)word,
				c->Key);
			AllConnections_.addTail(con);
			Connections_.addTail(con);
		}
		delete c;
		Pending_.remove(i);
		return true;
	}
	return false;
}



































































































































// Compute_Ticks' field writes (inlined): through a pointer, so VC6 keeps every store in source order (written
// straight into the array, the digest's zero stores move above the last field's).





















/*
**	Reconstruction notes
**
**	* The client's functions in this file, in order: the constructors 0x856970 / 0x856D80, Init
**	  0x8570C0, the destructor 0x857590, 0x8578C0, Listen 0x857940, Unlisten, Wait, Pump 0x857F20 (logs on lines 592 and 618), 0x858640,
**	  Process_Go_Away_Packet 0x8586D0, 0x858980, Pump_Connections 0x858A60 (XMP_Encode: the SYN2
**	  key), 0x858EC0 (XMP_Init, SecureRandomClass: the session key), 0x859440-0x8598F0,
**	  Pump_Releases 0x859940, Get_Data_Socket 0x859D50, Find_Data_Socket 0x859F80,
**	  Process_CORD_Packet 0x85A000 (log on line 1272), Compute_Ticks 0x85A220 (here near the end), Process_SYN1_Packet
**	  0x85A3B0, Process_ACK1_Packet 0x85A430 (XMP_Unsigned_Decode, XMP_Exponent_Mod: the server's
**	  RSA key), Process_SYN2_Packet 0x85AB30, Process_ACK2_Packet 0x85ABB0 (the CordCon).
**	* The handshake on the wire (earlier protocol research on the EA captures): SYN1 00 14 <session>, ACK1
**	  01 14 <session> <8 bytes> <modulus> <exponent>, SYN2 02 14 <session> ... <the session key,
**	  RSA-encrypted>, ACK2 03 14 <session> <2 bytes> <the data port> <4 bytes>.
*/
