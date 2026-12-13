// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\common\udpconn.h (name assumed from udpconn.cpp)
**
**	The game's connection over EA-UDP (docs/kernel-map.md 4): UDPConnectionClass (vtable 0xB088F4,
**	0xD0 bytes) sends packets on a CordCon's channels and receives whole messages from it, each
**	{s16 size, s16 opcode, payload} as CordCon::read delivers it; the one CordMgr of the process
**	is pumped by a kernel task every 100 ms ('CordMgr::Run'). PARTIAL: UDPConnectionManager
**	(0xB08934) and the UDP listener (0xB08958) are the server's side; 0x82E1D0 sits at udpconn.cpp's end.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UDPCONN_H  // NAME 2 d24 [udpconn.h]: header name assumed from the client's udpconn.cpp
#define UDPCONN_H

#include "connect.h"
#include "..\..\libs\wwonline\wlib\dictionary.h"
#include "unknown_rate.h"
#include "..\kernel\kernel.h"

class CordMgr;
class CordCon;
class CordConnectingClass;

#define UDP_DATABUFFER_SIZE	0x8000	// NAME 5: the assert 'packet->Header.Size > UDP_DATABUFFER_SIZE'

// A hashed channel's key (8 bytes): the packet's channel and its mode. Hash 0x82C5E0 (channel +
// reliable), compare 0x82D880.
struct UDPChannelKeyClass	// NAME 1: describes what it is
{
	int Channel;			// NAME 2: what it holds
	bool Reliable;			// NAME 3 agree qwen+sonnet: 3 reliable, 4 sequenced

	bool operator == (const UDPChannelKeyClass &other) const;	// 0x82D880
};

// A hashed channel (the dictionary's value, 8 bytes with the node's next at +0x0C).
struct UDPChannelClass		// NAME 1: describes what it is
{
	unsigned int Channel;	// NAME 2: the CordCon channel openc gave
};

// The connection (0xD0 bytes; constructors 0x82C680 by name, 0x82C980 by address, 0x82CBF0 over
// an accepted CordCon).
class CritSec;
class UDPConnectionClass : public ConnectionClass  // NAME 5 thunk confirmed
{
public:
	UDPConnectionClass(const char *host, unsigned short port, bool encrypt);	// 0x82C680
	UDPConnectionClass(unsigned int ip, unsigned short port, bool encrypt);	// 0x82C980 (host order)
	static CritSec Lock;	// 0xBE96A0 (atexit 0x82C630, guarded: a static member)  // NAME 2: what it guards
	UDPConnectionClass(CordCon *con, CordMgr *mgr);							// 0x82CBF0
	virtual ~UDPConnectionClass();											// +0x00 0x82C950 / 0x82CDC0
	virtual bool Send_Packet(VirtualPacketClass *source);						// +0x08 0x82DA20  // NAME 5 thunk confirmed [source 2]
	virtual bool Send_Packet(PacketClass *packet);					// +0x04 0x82D980  // NAME 5 thunk confirmed [packet 2]; was Send_Message
	virtual VirtualPacketClass *Receive_Packet();										// +0x0C 0x82DB30  // NAME 5 thunk confirmed; was Receive
	virtual unsigned long Get_Remote_IP();  // NAME 5 thunk probable (long, the TCP slot UAEKXZ); was unsigned int: +0x10 0x82D190: the CordCon's address
	virtual bool Connect(bool wait);									// +0x14 0x82D1B0
	virtual bool Is_Connected();										// +0x18 0x82D320
	virtual bool Close();											// +0x1C 0x82D3B0  // NAME 5 thunk confirmed; was Disconnect
	virtual bool Is_Dead();												// +0x20 0x82D390
	virtual bool Get_Stats(float *out_rate, float *in_rate, float *round_trip, float *window, float *in_flight, float *quality, int *idle);	// +0x2C 0x82D060

	private: bool Connect_Nonblocking(); public:													// 0x82D240: one step of the handshake  // NAME 5 thunk probable; was Try_Connect
	// The send core: Buffer's message (len bytes) on the channel channel names (0x82D420).
	private: bool Send(int len, int channel, int priority, bool reliable, bool close); public:  // NAME 5 thunk probable [len 2, channel 2, priority 2, reliable 2, close 2] ; was Send_Data
	void Open_Fixed_Channel(int channel);								// 0x82D8C0 (channel -2 .. -15)  // NAME 3 agree qwen+sonnet: what it does
	bool Is_Fixed_Channel(unsigned int channel);						// 0x82D940: the default or one of the 16  // NAME 3 agree qwen+sonnet: what it does
	void Unknown_82DCB0();											// 0x82DCB0: no caller (Name = "unknown")  // NAME 1 [Unknown_82DCB0]: no caller, no string

	Dictionary<UDPChannelKeyClass, UDPChannelClass> Channels;	// +0x08 NAME 2: the hashed channels
	RateClass InRate;		// +0x40  // NAME 2 builder: the bytes in (Receive_Packet's samples)
	RateClass OutRate;		// +0x54 NAME 2: the bytes out

	int LastOut;					// +0x68 NAME 2: the CordCon's BytesSent_ at the last sample
	int LastIn;						// +0x6C NAME 2: the CordCon's BytesRead_ at the last sample
	bool Encrypt;					// +0x70 NAME 2: CordMgr::Connect's third argument
	CordMgr *Mgr;					// +0x74 NAME 2: what it holds
	CordCon *Con;					// +0x78 NAME 2: what it holds
	int Pending;					// +0x7C NAME 2: the session id of the handshake in progress (0: none)
	unsigned int Fixed[16];			// +0x80 NAME 2: channels -1 .. -16 (-1: Default)
	unsigned int Default;			// +0xC0 NAME 2: the default channel (openc mode 3)
	char *Name;						// +0xC4 NAME 2: the host name ('unknown')
	unsigned int Address;			// +0xC8 NAME 2: network order
	unsigned short Port;			// +0xCC NAME 2: network order
};

// The manager of a UDP server's connections (vtable 0xB08934, constructor 0x82E040): the CordMgr's
// task made on first use
class UDPConnectionManagerClass : public ConnectionManagerClass	// NAME 3 agree qwen+sonnet: after the file udpconn.cpp
{
public:
	UDPConnectionManagerClass();									// 0x82E040	// NAME 3 agree qwen+sonnet
	virtual ~UDPConnectionManagerClass();							// +0x00 0x82E180 / 0x82E1B0
};

int Unknown_82E1D0();	// NAME 1 [Unknown_82E1D0]: the CordMgr's pending messages (ClientTask::Run; tsk_game.h)

// The UDP listener (vtable 0xB08958, constructor 0x82E200, 0x0C bytes): handshakes on a port
class UDPListenerClass : public ConnectionSourceClass	// NAME 3 agree qwen+sonnet: after the file udpconn.cpp
{
public:
	UDPListenerClass();												// 0x82E200	// NAME 3 agree qwen+sonnet
	virtual ~UDPListenerClass();									// +0x00 0x82E360 / 0x82E390
	virtual bool Is_Listening() { return(PortNumber != 0); }		// +0x04 0x82E320  // NAME 2 builder: what it returns
	virtual unsigned short Get_Port() { return(PortNumber); }		// +0x08 0x82E340  // NAME 2 builder: what it returns
	virtual bool Listen(unsigned short port);						// +0x0C 0x82E470
	virtual bool Stop();											// +0x10 0x82E530
	virtual ConnectionClass *Accept();								// +0x14 0x82E5B0

	CordMgr *Mgr;					// +0x04  // NAME 2: what it holds
	unsigned short PortNumber;		// +0x08 (S: the asserts)
};

// The task that pumps the CordMgr (12 bytes, vtable 0xB0889C; constructor 0x82DCE0).
class CordMgrTask : public KernelTaskClass  // NAME 5 thunk confirmed
{
public:
	private: CordMgrTask();					// 0x82DCE0: makes the CordMgr  // NAME 5 thunk confirmed
	virtual ~CordMgrTask(); public:		// +0x04 0x82DD70 / 0x82DDA0: deletes it  // NAME 5 thunk confirmed
	virtual void Run();					// +0x30 0x82DF90 ('CordMgr::Run')
	virtual int Get_Interval();			// +0x34 0x82E020 (100 ms)	// NAME 5 thunk confirmed; was Get_Run_Interval
	virtual bool Should_Delete();	// +0x44 0x82DE30 (false)	// NAME 5 thunk confirmed; was Delete_On_Remove

	static CordMgrTask *Get_Instance();	// 0x82DE50: the task (added to the kernel) and the CordMgr, once  // NAME 5 thunk probable; was Init
	static CordMgr *Get_Mgr();			// 0x82DF40  // NAME 3 agree qwen+sonnet: what it returns
	static void Shutdown_Instance();		// 0x82DF60: deletes the task  // NAME 5 thunk probable; was Shutdown_Task

	static CordMgrTask *Task;		// 0xBF16C4  // NAME 2: what it holds
	static CordMgr *Mgr;				// 0xBF16C0  // NAME 2: what it holds
};

#endif
