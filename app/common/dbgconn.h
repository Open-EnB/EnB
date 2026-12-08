// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\common\dbgconn.h (assumed: dbgconn.cpp's asserts name
**	the .cpp, l.298)
**
**	PARTIAL: dbgconn.cpp's debugging wrappers (0x823F70-0x826470), which
**	ConnectionManagerClass::Add_Connection 0x822CC0 and the factory 0x821450 put round a connection
**	(docs/kernel-map.md 4): the packet logs (rebuilt) and the statistics wrapper (declared).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef DBGCONN_H
#define DBGCONN_H	// NAME 2 d24: a .h paired with the client's dbgconn.cpp (D24)

#include "connect.h"
#include "average.h"
#include <stdio.h>
#include <string>
#include <hash_map.h>

// The statistics wrapper's counts per packet name (the node's value at +0x18 / +0x20 / +0x28 / +0x2C)
struct PacketStatsStruct	// NAME 3 agree qwen+sonnet: what it holds
{
	PacketStatsStruct() : ReceivedBytes(0), SentBytes(0), ReceivedCount(0), SentCount(0) {}

	__int64 ReceivedBytes;	// NAME 3 agree qwen+sonnet: what it holds
	__int64 SentBytes;		// NAME 3 agree qwen+sonnet: what it holds
	int ReceivedCount;		// NAME 3 agree qwen+sonnet: what it holds
	int SentCount;			// NAME 3 agree qwen+sonnet: what it holds
};
typedef std::hash_map<std::string, PacketStatsStruct>
	PacketStatsMap;	// NAME 3 agree qwen+sonnet: what it holds

// The log directory: network.ini's [Network] LogPath with the first free 3-digit suffix (0x824450)
const char *Get_Log_Directory();	// NAME 3 agree qwen+sonnet: what it does

// The packet log ('netlog': a 'Sent' / 'Received' line per message into <LogPath>nnn\<name>-nnn.log;
// vtable 0xB086C4, constructor 0x823F70, 0x14 bytes)
class DebugConnection : public ForwardingConnectionClass	// NAME 5 thunk confirmed; was LogConnectionClass: 6 of its 8 slots land, alone among 1.86M dictionary names (9e-14 expected by chance; run 2026-12-04 TA)
{
public:
	DebugConnection(ConnectionClass *connection, const char *name);	// 0x823F70  // NAME 5 thunk confirmed [connection 2, name 2]
	virtual ~DebugConnection();									// +0x00 0x824180 / 0x8241B0  // NAME 5 thunk confirmed
	virtual bool Send_Packet(VirtualPacketClass *packet);					// +0x08 0x8242E0  // NAME 5 thunk confirmed [packet 2]
	virtual bool Send_Packet(PacketClass *packet);				// +0x04 0x824270  // NAME 5 thunk confirmed [packet 2]; was Send_Message
	virtual VirtualPacketClass *Receive_Packet();									// +0x0C 0x824350  // NAME 5 thunk confirmed; was Receive
	virtual int Describe(VirtualPacketClass *packet, const char *label);	// +0x38 0x8243C0: the line into Buffer (overloads: slots in reverse order)  // NAME 2 builder [packet 2, label 2]: what it does
	virtual int Describe(PacketClass *packet, const char *label);	// +0x34 0x824410  // NAME 2: what it does

	FILE *File;		// +0x0C  // NAME 2: what it holds
	char *Buffer;	// +0x10 0x800 bytes: the line  // NAME 2: what it holds
};

// The packet log with the time since it opened (vtable 0xB0870C, constructor 0x824540, 0x18 bytes):
// the manager's wrapper when its +0x1C flag is set
class TimedLogConnectionClass : public DebugConnection	// NAME 2: what it does
{
public:
	TimedLogConnectionClass(ConnectionClass *connection, const char *name);	// 0x824540
	virtual int Describe(VirtualPacketClass *packet, const char *label);	// +0x38 0x824860  // NAME 2 builder [packet 2, label 2]
	virtual int Describe(PacketClass *packet, const char *label);	// +0x34 0x824950

	int Format_Time(char *buffer, unsigned int ms);				// 0x824A20: mm:ss.mmm  // NAME 3 agree qwen+sonnet [buffer 2, ms 2]: what it does

	unsigned int StartTime;	// +0x14 (Get_Milliseconds at construction)  // NAME 3 agree qwen+sonnet; was Start: what it holds
};

// The rate wrapper (vtable 0xB08754, constructor 0x824A90, 0x34 bytes): the bytes in and out per second,
// averaged over 4 s, for Get_Stats (client.cpp's server connections 0x727E10 / 0x727F00)
struct RateCounterStruct	// NAME 2: what it holds
{
	RateCounterStruct(int count) : Average(count) {}

	int Current;			// +0x00 this second's total  // NAME 2: what it holds
	unsigned int Time;		// +0x04 the start of this second (Get_Milliseconds)  // NAME 2: what it holds
	AverageClass Average;	// +0x08  // NAME 2: what it holds
};

class RateConnectionClass : public ForwardingConnectionClass	// NAME 3 agree qwen+sonnet: what it does
{
public:
	RateConnectionClass(ConnectionClass *connection);					// 0x824A90	// NAME 3 agree qwen+sonnet
	// +0x00 0x824C00 / 0x824C50: the implicit destructor (no vtable store of its own)
	virtual bool Send_Packet(VirtualPacketClass *packet);						// +0x08 0x824D90  // NAME 5 thunk confirmed [packet 2]
	virtual bool Send_Packet(PacketClass *packet);					// +0x04 0x824CF0  // NAME 5 thunk confirmed [packet 2]; was Send_Message
	virtual VirtualPacketClass *Receive_Packet();										// +0x0C 0x824E20  // NAME 5 thunk confirmed; was Receive
	virtual bool Get_Stats(float *out_rate, float *in_rate, float *c, float *d, float *e, float *f, int *g);	// +0x2C 0x824F50: the averages when the connection has none

	void Count(int bytes, RateCounterStruct &counter);					// 0x824EC0 (inlined in the slots)  // NAME 2: what it does

	RateCounterStruct In;	// +0x0C  // NAME 2: what it holds
	RateCounterStruct Out;	// +0x20  // NAME 2: what it holds
};

// The statistics wrapper (vtable 0xB08794, constructor 0x8250B0, 0x0C bytes): with -PACKET_STATS
class PacketStatsConnection : public ForwardingConnectionClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	PacketStatsConnection(ConnectionClass *connection);					// 0x8250B0
	virtual ~PacketStatsConnection();									// +0x00 0x825170 / 0x8251A0
	virtual bool Send_Packet(VirtualPacketClass *packet);						// +0x08 0x825260  // NAME 5 thunk confirmed [packet 2]
	virtual bool Send_Packet(PacketClass *packet);					// +0x04 0x825220 (asserts: not counted)  // NAME 5 thunk confirmed [packet 2]; was Send_Message
	virtual VirtualPacketClass *Receive_Packet();										// +0x0C 0x825300  // NAME 5 thunk confirmed; was Receive

	static PacketStatsMap Packet_Stats;									// 0xBE9008, guard 0xBE9020 (the guarded atexit stub 0x823E70: a class static member)  // NAME 2: what it holds
};

#endif
