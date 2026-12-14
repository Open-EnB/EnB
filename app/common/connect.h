// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\common\connect.h (the client's asserts name it, l.74)
**
**	PARTIAL (docs/kernel-map.md 4): the connection base (vtable 0xB0850C), the forwarding and peek
**	wrappers (0xB08590, 0xB0854C), the stream connection (vtable 0xB085F4: the {size, opcode,
**	payload} framing over a byte transport, the TCP connection's base) and ConnectionManager. The
**	logging and statistics wrappers are dbgconn.cpp's (dbgconn.h); the factories are at the end.
**	No class here has RTTI or a string naming it: the names are descriptive.
*/


#if defined(_MSC_VER)
#pragma once
#endif

#ifndef CONNECT_H
#define CONNECT_H
#include "..\shared\g_assert.h"
#include "circbuff.h"
#include "network_ini.h"
#include <vector>
#include <list>
class VirtualPacketClass;
class PacketClass;

// The connection base class (constructor 0x820F90, destructor 0x820FE0, 0x08 bytes). The inline
// slots' bodies are the client's (emitted in client.cpp, 0x726AF0-0x726BF0).
class ConnectionClass	// NAME 1: describes what it is (the client's name not found)
{
public:
	ConnectionClass();												// 0x820F90
	virtual ~ConnectionClass();										// +0x00 0x820FB0 / 0x820FE0
	virtual bool Send_Packet(VirtualPacketClass *packet) = 0;				// +0x08 (Build, then +0x04)  // NAME 5 thunk confirmed [packet 2]
	virtual bool Send_Packet(PacketClass *packet) = 0;			// +0x04  // NAME 5 thunk confirmed [packet 2]; was Send_Message
	virtual VirtualPacketClass *Receive_Packet() = 0;								// +0x0C: the next whole message as a packet, or NULL  // NAME 5 thunk confirmed; was Receive
	virtual unsigned long Get_Remote_IP() { return(0); }				// +0x10 0x726AF0 (UDP: the CordCon's address)  // NAME 5 thunk probable; was Get_Address
	virtual bool Connect(bool wait) { return(true); }				// +0x14 0x726B10  // NAME 2: what UDP's does
	virtual bool Is_Connected() { return(true); }					// +0x18 0x726B30  // NAME 2: what UDP's does
	virtual bool Close() { return(true); }						// +0x1C 0x726B50  // NAME 5 thunk confirmed; was Disconnect
	virtual bool Is_Dead() { return(false); }						// +0x20 0x726B70: closed, nothing left to read  // NAME 2: what the stream's does
	virtual void Set_Unknown04(bool on) { Unknown04 = on; }			// +0x24 0x726B90
	private: virtual bool Get_Channel_Routing() { return(Unknown04); } friend class UDPConnectionClass; friend class ConnectionAdapter; public:				// +0x28 0x726BB0 (UDP: false sends on fixed channel -4)  // NAME 5 thunk probable; was Get_Unknown04
	virtual bool Get_Stats(float *a, float *b, float *c, float *d, float *e, float *f, int *g) { return(false); }	// +0x2C 0x726BD0  // NAME 2: what UDP's does
	virtual bool Unknown_30(int option, int *data) { return(false); }	// +0x30 0x726BF0 (memconn's: an option get / set)

	bool Unknown04;		// +0x04 (1 from the constructor)
};

// The forwarding wrapper (vtable 0xB08590, 0x0C bytes; slots in connect.cpp): passes every slot to
// the connection it wraps and owns (+0x08); the peek connection and dbgconn.cpp's wrappers derive
class ConnectionAdapter : public ConnectionClass	// NAME 5 thunk confirmed: combosearch 9 of 10 sure slots, 3e-22 expected false; was ForwardingConnectionClass
{
public:
	virtual ~ConnectionAdapter() { delete Connection; Connection = 0; }	// +0x00 0x821E40 / 0x821E70 (inline: dbgconn.cpp's destructors inline it, 0x825170 / 0x8251A0)  // NAME 2 builder
	virtual VirtualPacketClass *Receive_Packet();									// +0x0C 0x821BB0: the packet's connection is the wrapper  // NAME 5 thunk confirmed; was Receive
	virtual bool Get_Stats(float *a, float *b, float *c, float *d, float *e, float *f, int *g);	// +0x2C 0x821BE0
	virtual bool Send_Packet(PacketClass *packet) { return(Connection->Send_Packet(packet)); }				// +0x04 0x821CD0  // NAME 5 thunk confirmed [packet 2]; was Send_Message
	virtual bool Send_Packet(VirtualPacketClass *packet) { return(Connection->Send_Packet(packet)); }					// +0x08 0x821CF0  // NAME 5 thunk confirmed [packet 2]
	virtual unsigned long Get_Remote_IP() { if (Connection != 0) return(Connection->Get_Remote_IP()); return(0); }								// +0x10 0x821D10  // NAME 5 thunk probable; was Get_Address
	virtual void Set_Unknown04(bool on) { if (Connection != 0) Connection->Set_Unknown04(on); }							// +0x24 0x821D30  // NAME 1 neutral [on 2]: forwarded, the base's +0x04 flag
	virtual bool Get_Channel_Routing() { if (Connection != 0) return(Connection->Get_Channel_Routing()); return(false); }									// +0x28 0x821D60  // NAME 5 thunk probable; was Get_Unknown04
	virtual bool Connect(bool wait) { if (Connection != 0) return(Connection->Connect(wait)); return(false); }								// +0x14 0x821D80  // NAME 2 builder [wait 2]: the base's
	virtual bool Is_Connected() { if (Connection != 0) return(Connection->Is_Connected()); return(false); }									// +0x18 0x821DB0  // NAME 2 builder: the base's
	virtual bool Close() { if (Connection != 0) return(Connection->Close()); return(true); }										// +0x1C 0x821DD0  // NAME 5 thunk confirmed; was Disconnect
	virtual bool Is_Dead() { if (Connection != 0) return(Connection->Is_Dead()); return(true); }											// +0x20 0x821DF0  // NAME 2 builder: the base's
	virtual bool Unknown_30(int option, int *data) { if (Connection != 0) return(Connection->Unknown_30(option, data)); return(false); }					// +0x30 0x821E10  // NAME 1 neutral [option 2, data 1]: forwarded

	ConnectionClass *Connection;	// +0x08 the wrapped connection  // NAME 2: what it holds (the assert names the argument)

	ConnectionAdapter(ConnectionClass *connection)			// inlined in every wrapper's constructor (assert l.74)  // NAME 2 builder [connection 2]
	{
		G_ASSERT(connection);
		Connection = connection;
	}
};

// The stream connection (constructor 0x823320, 0x24 bytes): messages framed as {s16 size with the
// 4-byte header, s16 opcode, payload} on a byte transport (slots +0x34 / +0x38, the derived
// class's: TCP's RC4 over wnet's TCPCon), read through a 100,000-byte ring.
class StreamConnectionClass : public ConnectionClass	// NAME 1: describes what it is
{
public:
	StreamConnectionClass();										// 0x823320
	virtual ~StreamConnectionClass();								// +0x00 0x8233B0 / 0x8233E0
	virtual bool Send_Packet(VirtualPacketClass *packet);					// +0x08 0x8234D0  // NAME 5 thunk confirmed [packet 2]
	virtual bool Send_Packet(PacketClass *packet);				// +0x04 0x823570  // NAME 5 thunk confirmed [packet 2]; was Send_Message
	virtual VirtualPacketClass *Receive_Packet();									// +0x0C 0x8236D0  // NAME 5 thunk confirmed; was Receive
	virtual bool Is_Dead();											// +0x20 0x8238C0
	virtual int Transport_Write(const void *data, int len) = 0;		// +0x34: the bytes written  // NAME 2: what TCP's does
	virtual int Transport_Read(void *buffer, int len) = 0;			// +0x38: the bytes read  // NAME 2: what TCP's does

	bool Write_Message(PacketClass *packet);						// 0x823460 (inlined in +0x04 / +0x08)  // NAME 2: what it does
	bool Message_Ready();											// 0x8235E0 (inlined in Is_Dead): a whole message is in the ring  // NAME 2: what it does
	void Fill();													// 0x823840 (inlined): the transport into the ring  // NAME 2: what it does

	CircularBufferClass Ring;		// +0x08 100,000 bytes  // NAME 2: what it is
	char *ReadBuffer;		// +0x20 0x1000 bytes: Transport_Read's  // NAME 3 agree qwen+sonnet: what it holds
};

// The peek connection (vtable 0xB0854C, 0x10 bytes; connect.cpp): the manager's wrapper round each
// connection (Add_Connection 0x822CC0). +0x34 gives the next message without taking it (the
// manager's Peek_Packet 0x8223D0 and Mark 0x8225C0 call it; Receive_Packet 0x822490 then takes it with +0x0C)
class BufferedConnectionClass : public ConnectionAdapter  // NAME 5 thunk confirmed
{
public:
	BufferedConnectionClass(ConnectionClass *connection);				// 0x821C30
	virtual ~BufferedConnectionClass();									// +0x00 0x821EF0 / 0x821F20
	virtual VirtualPacketClass *Receive_Packet();									// +0x0C 0x821FF0: Peek_Packet, then clear  // NAME 5 thunk confirmed; was Receive
	virtual bool Is_Dead();											// +0x20 0x822040
	virtual VirtualPacketClass *Peek_Packet();									// +0x34 0x821FB0  // NAME 5 thunk probable; was Peek

	VirtualPacketClass *Last_Packet;	// +0x0C (the assert l.470 names it)  // NAME 5 assert: connect.cpp l.470
};

// The do-nothing connection (vtable 0xB02D3C, emitted in client.cpp, 0x08 bytes): what the client
// base's constructor (client.cpp 0x726100) talks to until the redirect; sends succeed, nothing arrives
class NullConnectionClass : public ConnectionClass	// NAME 3 agree qwen+sonnet: what it does
{
public:
	virtual bool Send_Packet(VirtualPacketClass *packet);					// +0x08 0x8232C0: true  // NAME 5 thunk confirmed [packet 2]
	virtual bool Send_Packet(PacketClass *packet);				// +0x04 0x8232E0: true  // NAME 5 thunk confirmed [packet 2]; was Send_Message
	virtual VirtualPacketClass *Receive_Packet();									// +0x0C 0x823300: NULL  // NAME 5 thunk confirmed; was Receive
};

// The manager's listener (+0x24; the destructor 0x8220E0 stops it, 0x822200 asks its port)
class ConnectionSourceClass  // NAME 5 thunk confirmed
{
public:
	virtual ~ConnectionSourceClass() {}							// +0x00
	virtual bool Is_Listening() = 0;								// +0x04  // NAME 2: what it does
	virtual unsigned short Get_Port() = 0;							// +0x08  // NAME 2: what it does
	virtual bool Listen(unsigned short port) = 0;					// +0x0C (UDP 0x82E470)  // NAME 2: what it does
	virtual bool Stop() = 0;										// +0x10 (memconn's returns whether it was registered)  // NAME 2: what it does
	virtual ConnectionClass *Accept() = 0;							// +0x14 (UDP 0x82E5B0): a new connection, or NULL  // NAME 2: what it does
};

// The listener the manager factory 0x822F10 gives a manager (S: '%s is using composite manager'):
// vtable 0xB0844C, constructor 0x820B30, 0x10 bytes: a TCP, a UDP and a memory listener on one port
// (unknown_listener.cpp, PROVISIONAL file name).
class CompositeListenerClass : public ConnectionSourceClass	// NAME 3 agree qwen+sonnet: the client's log string
{
public:
	CompositeListenerClass();										// 0x820B30
	virtual ~CompositeListenerClass();								// +0x00 0x820CA0 / 0x820CD0
	virtual bool Is_Listening();									// +0x04 0x820D70
	virtual unsigned short Get_Port();								// +0x08 0x820DC0
	virtual bool Listen(unsigned short port);						// +0x0C 0x820DE0
	virtual bool Stop();											// +0x10 0x820E70
	virtual ConnectionClass *Accept();								// +0x14 0x820EC0

	ConnectionSourceClass *TCP;		// +0x04 a TCPListenerClass (tcpconn.h)  // NAME 2: what it holds
	ConnectionSourceClass *UDP;		// +0x08 a UDPListenerClass (udpconn.h)  // NAME 2: what it holds
	ConnectionSourceClass *Memory;	// +0x0C a MemoryListenerClass (memconn.h)  // NAME 3 agree qwen+sonnet: what it holds
};

// One managed connection (8 bytes): Mark sets the flag, Clear_Marks 0x822630 clears them all
struct ConnectionEntryClass	// NAME 1: describes what it is
{
	BufferedConnectionClass *Connection;	// +0x00  // NAME 2: what it holds
	bool Marked;						// +0x04  // NAME 2: what it holds
	bool Unknown05;						// +0x05 (Set_Unknown05 0x822660)
	ConnectionEntryClass(BufferedConnectionClass *connection) : Connection(connection), Marked(false), Unknown05(false) {}
};

// The connection manager (S: 'ConnectionManager: probing port %hd...'; vtable 0xB085D0, constructor
// 0x822070, 0x28 bytes): connections polled round robin, a listener (docs/kernel-map.md 4)
class ConnectionManagerClass	// NAME 1 [ConnectionManager]: the client's log string
{
public:
	ConnectionManagerClass();										// 0x822070
	virtual ~ConnectionManagerClass();								// +0x00 0x8220B0 / 0x8220E0
	virtual VirtualPacketClass *Peek_Packet(bool next);							// +0x04 0x8223D0  // NAME 5 thunk probable [next 2]; was Peek
	virtual VirtualPacketClass *Receive_Packet(bool next);						// +0x08 0x822490  // NAME 5 thunk probable [next 2]; was Get_Packet
	virtual VirtualPacketClass *Receive();									// +0x0C 0x822500  // NAME 2: what it does
	virtual int Send_Packet_To_All(VirtualPacketClass *packet);						// +0x10 0x822550  // NAME 5 thunk probable [packet 2]; was Broadcast
	virtual bool Mark(VirtualPacketClass *packet);							// +0x14 0x8225C0  // NAME 2 builder [packet 2]: what it does
	virtual void Clear_Marks();										// +0x18 0x822630  // NAME 3 agree qwen+sonnet: what it does

	unsigned short Get_Port();										// 0x822200: the listener's  // NAME 2: what it does
	void Set_Name(const char *name);								// 0x822220  // NAME 3 agree qwen+sonnet: what it does
	void Set_Source(ConnectionSourceClass *listener);			// 0x822290 (inlined in the destructor with 0)  // NAME 5 thunk probable [listener 2] ; was Set_Listener
	void Accept_Connections(std::list<ConnectionClass *> *accepted);		// 0x822300: adds the listener's new connections	// NAME 5 thunk probable; was Accept_New
	bool Set_Unknown05(ConnectionClass *connection, bool on);		// 0x822660: returns the old value
	bool Detach_Connection(ConnectionClass *connection);			// 0x8226D0  // NAME 5 thunk probable [connection 2] ; was Remove_Connection
	bool Add_Unwrapped(BufferedConnectionClass *connection);			// 0x822790: adds it as it is (no caller)  // NAME 2: what it does
	bool Close_Connection(ConnectionClass *connection);			// 0x822A00: removes, disconnects and deletes it  // NAME 5 thunk probable [connection 2] ; was Destroy_Connection
	bool Destroy_All_Connections();											// 0x822AD0 (inlined in the destructor)  // NAME 5 thunk probable; was Destroy_All
	bool Remove_Dead_Connections(std::list<ConnectionClass *> *removed);		// 0x822B50: deletes the dead connections (not flagged +0x05)	// NAME 5 thunk probable; was Remove_Dead
	bool Is_Member(ConnectionClass *connection);					// 0x822C80  // NAME 5 thunk probable [connection 2]; was Is_Managed
	bool Add_Connection(ConnectionClass *connection);				// 0x822CC0: wraps it (peek, and logging or statistics)  // NAME 3 agree qwen+sonnet: what it does

	std::vector<ConnectionEntryClass> Connections;	// +0x04  // NAME 3 agree qwen+sonnet: what it holds
	int LastIndex;						// +0x14 the last connection read  // NAME 3 agree qwen+sonnet; was RoundRobin: what it holds
	BufferedConnectionClass *CurrentConnection;		// +0x18 the connection Receive_Packet read  // NAME 3 agree qwen+sonnet; was Current: what it holds
	bool Unknown1C;						// +0x1C
	char *Name;							// +0x20  // NAME 2: what it holds
	ConnectionSourceClass *Listener;	// +0x24  // NAME 3 agree qwen+sonnet: what it holds
};

// The factories (connect.cpp): by network.ini's server type 0x821000 (ClientTask's MODE_JOIN, LoginTask,
// client.cpp's SectorServer), by name 0x821450, by address 0x821400
ConnectionClass *Create_Connection(const char *server_type, bool connect);		// 0x821000  // NAME 3 agree qwen+sonnet: what it does
ConnectionClass *Create_Connection(const char *name, unsigned short port, bool encrypt, bool log, const char *server_type, bool connect);	// 0x821450  // NAME 3 agree qwen+sonnet: what it does
ConnectionClass *Create_Connection(unsigned long ip, unsigned short port, bool encrypt, bool connect);	// 0x821400  // NAME 3 agree qwen+sonnet: what it does
ConnectionManagerClass *Create_Connection_Manager(const char *server_type);	// 0x822F10: listening on network.ini's port, or the first free one from 3500  // NAME 2: what it does

// This host (connect.cpp). External in the client: the first two are kept out of line there with no caller, and
// Get_Local_IP, the first of them, inlines Get_Host_Name, which follows it: declared before both
unsigned long Get_Local_IP();		// 0x821890: this host's address, asked once (host order)  // NAME 2 builder: what it does
const char *Get_Host_Name();		// 0x821900: this host's name, asked once  // NAME 3 agree qwen+sonnet: what it does
bool Is_Local(const char *name);	// 0x821930: whether name is this host: its address, its name, localhost or 127.0.0.1  // NAME 2 builder [name 2]: what it does

#endif
