// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\wwudp\cordmgr.h (name assumed from cordmgr.cpp)
**
**	CordMgr: the EA-UDP connection manager (client 0x857590-0x85AED0). It owns the UDP sockets,
**	reads every datagram and dispatches on its first byte (Pump 0x857F20): 0 SYN1 0x85A3B0,
**	1 ACK1 0x85A430 (the server's RSA key: XMP), 2 SYN2 0x85AB30, 3 ACK2 0x85ABB0 (makes the
**	CordCon), 4 / 5 CORD data 0x85A000 (to CordCon::handlePacket), 6 go-away 0x8586D0; anything
**	else is logged ('Unexpected packet: ...') and answered with a 10-byte type-6 datagram.
**	Rebuilt: the constructors, Init, destructor, Set_Buffers, Listen, Unlisten, Wait, Pump,
**	Send_Go_Away, Process_Go_Away_Packet (NOT EXACT), Process_Zero_Read, Pump_Connections,
**	Connect, Find_Connection, Cancel_Connect, Release, Pending_Messages, Pump_Releases,
**	Get_Data_Socket, Find_Data_Socket, Process_CORD_Packet, Compute_Ticks, and the handshake
**	handlers (Process_SYN1_Packet / Process_ACK1_Packet / Process_SYN2_Packet / Process_ACK2_Packet).
**
**	Layout (the members the rebuilt code uses, at the client's offsets; the lists are WWOnline's
**	wlib ArrayList): +0x10 Pending_ (connections in the handshake;
**	Pump: 'We must have dropped an ack2 packet to the client!'), +0x34 Connections_, +0x40
**	DataSockets_ (16-byte records), +0x4C ListenSockets_ (12-byte records).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef CORDMGR_H  // NAME 2 d24 [cordmgr.h]: header name assumed from the client's cordmgr.cpp
#define CORDMGR_H

#include "cordcon.h"
#include "udp.h"
#include "..\common\unknown_rsakey.h"
#include "ffactory.h"		// file_auto_ptr (Init's key file)
#include <time.h>

// 0x8B4A90 (WWOnline's library, cdecl; libs\wwonline\wlib\unknown_8b45b0.cpp): SHA-1 of len bytes into
// digest[5]; returns true. A program that links CordMgr without wlib defines it (tests/udpreplay does).
bool Cord_SHA(const void *data, int len, unsigned int *digest);	// NAME 3 agree qwen+sonnet: placeholder

// Handshake wire packets (big-endian; CordMgr::Pump_Connections 0x858A60,
// Process_ACK1_Packet 0x85A430, Process_ACK2_Packet 0x85ABB0).
#pragma pack(push, 1)
struct CordSyn1Packet	// NAME 2 builder [CordSyn1Packet]: 4-byte SYN1 wire packet
{
	uint8	Type;		// NAME 2 builder: CORD_SYN1
	uint8	Protocol;	// NAME 2 builder: CordMgr::Protocol_ (0x14)
	uint16	Session;	// NAME 2 builder: client session id
};

struct CordAck1Header	// NAME 2 builder [CordAck1Header]: 16-byte fixed ACK1 wire header (followed by modulus, elen, exponent)
{
	uint8	Type;		// NAME 2 builder: CORD_ACK1
	uint8	Protocol;	// NAME 2 builder: CordMgr::Protocol_ (0x14)
	uint16	Session;	// NAME 2 builder: client session id
	uint32	Cookie1;	// NAME 2 builder: server handshake cookie word 1 (echoed in SYN2)
	uint32	Cookie2;	// NAME 2 builder: server handshake cookie word 2 (echoed in SYN2)
	uint32	ModulusLen;	// NAME 2 builder: byte length of RSA modulus following this header
};

struct CordSyn2Header	// NAME 2 builder [CordSyn2Header]: 20-byte fixed SYN2 wire header (followed by encrypted session key)
{
	uint8	Type;		// NAME 2 builder: CORD_SYN2
	uint8	Protocol;	// NAME 2 builder: CordMgr::Protocol_ (0x14)
	uint16	Session;	// NAME 2 builder: client session id
	uint32	Cookie1;	// NAME 2 builder: echoed from ACK1
	uint32	Cookie2;	// NAME 2 builder: echoed from ACK1
	uint32	MaxWindow;	// NAME 2 builder: client max congestion window (0x4000)
	uint32	KeyLen;		// NAME 2 builder: byte length of RSA-encrypted key following this header
};

struct CordAck2Packet	// NAME 2 builder [CordAck2Packet]: 12-byte ACK2 wire packet
{
	uint8	Type;		// NAME 2 builder: CORD_ACK2
	uint8	Protocol;	// NAME 2 builder: CordMgr::Protocol_ (0x14)
	uint16	Session;	// NAME 2 builder: client session id
	uint16	Unknown04;	// NAME 1 neutral: read and ignored in Process_ACK2_Packet
	uint16	DataPort;	// NAME 2 builder: server data port for the CordCon
	uint32	MaxWindow;	// NAME 2 builder: server max congestion window (passed to CordStatsClass)
};
#pragma pack(pop)

struct CordDataSocketClass		// NAME 2: a data socket's record (the +0x40 list, 16 bytes)
{
	UDP *Socket;
	int Unknown04;		// +0x04 (Pump_Releases takes one off for each connection on the socket it frees)
	int Unknown08;
	bool Unknown0C;		// +0x0C a byte (Connect takes no socket that has it set; Connect's new record copies the whole dword)
};

struct CordListenSocketClass	// NAME 2: a listening socket's record (the +0x4C list, 12 bytes)
{
	UDP *Socket;
	int Unknown04;
	int Unknown08;
};

// A released connection and when to free it (Release 0x8596F0: now + 30 s).
struct CordReleaseClass		// NAME 2: describes what it holds (the +0x1C list, 8 bytes)
{
	CordCon *Con;
	uint32 Time;		// NAME 2 builder: time_t
};

// A connection in the handshake (0x140 bytes; made by Connect 0x858EC0, kept in CordMgr's +0x10
// list until ACK2 makes its CordCon).
class CordConnectingClass	// NAME 2: describes what it is
{
public:
	enum STATE	// NAME 2 builder [STATE]: handshake state values (Connect, Process_ACK1_Packet, Process_ACK2_Packet)
	{
		STATE_ABORTED = 0,		// NAME 2 builder: ACK1 had zero cookie words
		STATE_SEND_SYN1 = 1,	// NAME 2 builder: sending SYN1 every 1 s
		STATE_RECV_SYN1 = 2,	// NAME 2 builder: server side (unused on client)
		STATE_SEND_SYN2 = 3,	// NAME 2 builder: ACK1 accepted, sending SYN2 every 1 s
		STATE_RECV_SYN2 = 4,	// NAME 2 builder: server side (unused on client)
		STATE_CONNECTED = 5		// NAME 2 builder: ACK2 accepted, CordCon created
	};

	uint32 Ip;						// NAME 2 builder: +0x00 the server's address (host order)
	uint16 Port;					// NAME 2 builder: +0x04 the server's handshake port
	int Session;					// +0x08 NAME 2: the session id SYN1 carries
	uint32 Ack1Word1;				// NAME 2 builder: +0x0C ACK1's bytes 4-7, sent back in SYN2
	uint32 Ack1Word2;				// NAME 2 builder: +0x10 ACK1's bytes 8-11, sent back in SYN2
	Xtime Created;					// +0x14 NAME 2: Connect's time; 60 s later Pump_Connections gives up
	Xtime LastSend;					// +0x1C NAME 2: SYN1 / SYN2 go again 1 s after it
	int Unknown24;					// +0x24
	UDP *Socket;					// +0x28 NAME 2: the data socket it was made on
	CordDataSocketClass *Record;	// +0x2C NAME 2: that socket's record
	int State;						// NAME 2 builder: +0x30 a CordConnectingClass::STATE
	BigInt EncryptedKey;			// +0x34 NAME 2: the session key, RSA-encrypted (WWLib's Int: its inline constructor is Connect's XMP_Init(+0x34, 0, 0x40))
	// +0x134: 4 bytes natural alignment padding before 8-byte aligned Key
	__int64 Key;					// +0x138 NAME 2: the session key (RC4)
};

class CordMgr
{
	friend struct CordHarness;	// tests/udpreplay: Process_CORD_Packet is private (the thunk order)
public:
	// Zeroes the members, then Init (inlined). 0x856970
	CordMgr();
	// The same, then Listen(ip, port) (both inlined). 0x856D80 (no caller)
	CordMgr(unsigned long ip, unsigned short port);  // NAME 5 thunk probable [ip 2 builder, port 2 builder]: uint32/unsigned long on order (Connect 0x858EC0)
	~CordMgr();
	// A new random word (+0x04) and session counter (random ^ time ^ 0x2121), and the server's key
	// pair loaded again from 'server_rsa_keyset.dat'. 0x8570C0 (no caller; inlined in the constructors)
	private: void Initialize(); public:  // NAME 5 thunk probable; was Init

	// Reads and dispatches every datagram waiting on the sockets. 0x857F20 (data path only)
	bit8 Pump();	// NAME 5 thunk confirmed: ?Pump@CordMgr@@QAEDXZ, bucket 1797 in the slot's window 1792-1798; bool (10917) is off the order, void (1798, the state's form) is refused by the client's mov al, 1
	CordDataSocketClass *Get_Data_Socket(int unknown);											// 0x859D50
	CordDataSocketClass *Find_Data_Socket(UDP *socket);											// 0x859F80
private:
	// A data datagram (type 4 or 5): to the connection with its session id and address. 0x85A000
	bit8 Process_CORD_Packet(uint8 *data, int len, sockaddr_in &from, UDP *socket, int unknown,
		uint8 type);	// NAME 5 thunk confirmed [data 2, len 2, from 2, socket 2, unknown 1, type 2]: 0x85A000, the six hit the thunk order together (Neon, checked)
	bit8 Process_SYN1_Packet(uint8 *data, int len, sockaddr_in &from, UDP *socket, int unknown);	// NAME 5 thunk confirmed [data 2, len 2, from 2, socket 2, unknown 1]: 0x85A3B0, the six hit the thunk order together (Neon, checked)
	bit8 Process_SYN2_Packet(uint8 *data, int len, sockaddr_in &from, UDP *socket, int unknown);	// NAME 5 thunk confirmed [data 2, len 2, from 2, socket 2, unknown 1]: 0x85AB30, the six hit the thunk order together (Neon, checked)
	bit8 Process_ACK1_Packet(uint8 *data, int len, sockaddr_in &from, UDP *socket, int unknown);	// NAME 5 thunk confirmed [data 2, len 2, from 2, socket 2, unknown 1]: 0x85A430, the six hit the thunk order together (Neon, checked)
	bit8 Process_ACK2_Packet(uint8 *data, int len, sockaddr_in &from, UDP *socket, int unknown);	// NAME 5 thunk confirmed [data 2, len 2, from 2, socket 2, unknown 1]: 0x85ABB0, the six hit the thunk order together (Neon, checked)
public:
	// Starts a connection to ip:port on a data socket with room (else a new one bound to 3755-3759, else any port)
	// and returns its session id. 0x858EC0
	int Connect(unsigned long ip, unsigned short port, bool encrypt);	// NAME 2: what it does
private:
	// Sends SYN1 / SYN2 for the connections in the handshake once a second; 60 s without an answer make a
	// closed connection of it. 0x858A60
	bit8 Pump_Connections();	// NAME 5 thunk confirmed: ?Pump_Connections@CordMgr@@AAEDXZ, bucket 5969, the only one the slot's two neighbours (5969, 5969) leave; public (4299) and bool (13589) are off the order, int const (the state's form) is refused by the client's mov al, 1 and its stores through this
	// A go-away (type 6) from the peer: the connection it names goes away. 0x8586D0
	// The five arguments of the other Process_* (ret 0x14); socket and unknown unused.
	bit8 Process_Go_Away_Packet(uint8 *data, int len, sockaddr_in &from, UDP *socket, int unknown);	// NAME 5 thunk confirmed [data 2, len 2, from 2, socket 2, unknown 1]: 0x8586D0, the six hit the thunk order together (Neon, checked)
public:
	// Sends a go-away (type 6) to ip:port on udp, answering a datagram of that type and session. 0x858640
	// (no caller; Pump has it inlined)
	void Send_Go_Away(UDP *udp, unsigned int ip, unsigned short port, unsigned char type, unsigned short session);	// NAME 3 agree qwen+sonnet: what it sends
	// A 0-byte read (the peer's port unreachable): every connection to that address goes away.
	// 0x858980
	void Process_Zero_Read(sockaddr_in *from);	// NAME 2: what it does
	// Closes a connection and frees it 30 s later (Pump_Releases). 0x8596F0
	bool Release(CordCon *con);	// NAME 3 agree qwen+sonnet: after Pump_Releases
	// CordCon::Pending_Messages summed over Connections_ (ClientTask::Run waits for 0). 0x8598F0
	int Pending_Messages();	// NAME 2: what it counts
	// Waits up to sec / usec for a datagram on any of the sockets (wnet's UDP::Wait on their set). 0x857DE0
	int Wait(int sec, int usec);	// NAME 2: what it does
	// The CordCon a handshake made, taken out of AllConnections_: a client's by its session id, or
	// (session 0) a server's by its port. 0x859440
	bool Find_Connection(CordCon **con, unsigned int port, int session);	// NAME 2: what it does
	// A listening socket on ip:port (0: any) for handshakes (32 KB buffers), and its removal
	// (0x857940 / 0x857C00)
	bool Listen(unsigned int ip, unsigned short port);		// NAME 2: what it does
	bool Unlisten(unsigned int ip, unsigned short port);	// NAME 2: what it does
	// udp's receive / send buffers for MaxPerSocket_ connections (8 when 0) of 16 KB, the limit lowered
	// until both can be had (Connect's loop; no caller). 0x8578C0
	void Set_Buffers(UDP *udp);	// NAME 2: what it does
	// Drops the connection with that session id: its CordCon (deleted), else its handshake record
	// (deleted, left in Pending_ as the client leaves it). 0x8595B0
	bool Cancel_Connect(int session);	// NAME 2: what it does
private:
	bit8 Pump_Releases();	// NAME 5 thunk probable: frees the released connections whose time has come, 0x859940; ?Pump_Releases@CordMgr@@AAEDXZ, bucket 741 in the slot's window 736-741 (public bool 8276, public bit8 757: off the order)
public:
	// A timed-out handshake becomes a closed CordCon in both lists, then its record is removed.
	// Keep the connection pointer's scope before deletion (same lifetime as ACK2, 0x85ABB0).
	void Add_Connection(CordConnectingClass *c, int i) { { CordCon *con = new CordCon(c->Ip, c->Port, c->Session, 0, false, NULL, 0, c->Key); AllConnections_.addTail(con); Connections_.addTail(con); } delete c; Pending_.remove(i); }	// device (D302): inline-member, holds 0x858A60 (unevidenced: no thunk, no string; written out in Pump_Connections the function goes to res 221, Neon b3)  // NAME 2 builder [c 2, i 2, con 2]: what it does
	// A hash of the six values and Unknown04 (WWOnline's SHA-1, the digest's words xored). 0x85A220 (no caller)
	unsigned int Compute_Ticks(unsigned short port1, unsigned int ip1, unsigned int ip2, unsigned short port2,
		unsigned int ip3, unsigned short port3);	// NAME 2: the parameters (the name is the client's profile string)

	uint8 Protocol_;									// NAME 2 builder: +0x00 the handshake's second byte (0x14 in the captures)
	int Unknown04;										// +0x04 (Init: a random word)
	uint16 NextSession_;								// NAME 2 builder: +0x08 the next session id (+0x1337 each time)
	int Unknown0C;										// +0x0C
	ArrayList<CordConnectingClass *> Pending_;		// +0x10 NAME 2: connections in the handshake
	ArrayList<CordReleaseClass> Releases_;			// NAME 2: +0x1C connections to free (Release, Pump_Releases)
	ArrayList<CordCon *> AllConnections_;			// +0x28 NAME 1: ACK2 adds the CordCon here too
	ArrayList<CordCon *> Connections_;				// +0x34 NAME 2: the open connections
	ArrayList<CordDataSocketClass> DataSockets_;	// +0x40 NAME 2: the sockets data arrives on
	ArrayList<CordListenSocketClass> ListenSockets_;	// +0x4C NAME 2: the sockets handshakes arrive on

	int MaxPerSocket_;									// +0x58 NAME 2: the connections one data socket takes (Connect: 8 at first, one less while the socket buffers of MaxPerSocket_ << 14 bytes can't be had)
	RSAKeyClass<MAX_UNIT_PRECISION> ServerKey;								// +0x5C the server's key pair (0x856D80 loads it: 0x85AFB0); 0x95C bytes in all  // NAME 3 agree qwen+sonnet; was KeyPair: what it holds
};

#endif
