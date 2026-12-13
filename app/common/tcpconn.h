// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Common\tcpconn.cpp's header (the client's asserts name
**	the .cpp, l.119-731).
**
**	PARTIAL (docs/kernel-map.md 4, step 8): the TCP connection (vtable 0xB08838, 0x248 bytes), a
**	stream connection over WWOnline wnet's TCPCon with an RC4 stream each way, keyed by an RSA
**	exchange at connect time. The members are at the client's offsets (constructor 0x828DE0).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef TCPCONN_H  // NAME 2 d24 [tcpconn.h]: header name assumed from the client's tcpconn.cpp
#define TCPCONN_H

#include "connect.h"
#include "rc4.h"
#include "int.h"
#include "srandom.h"
#include "unknown_rsakey.h"
#include "wwfile.h"
#include "ffactory.h"
#include <string.h>
#include <set>
#include "..\..\libs\wwonline\wnet\tcpmgr.h"
#include "..\..\libs\wwonline\wnet\tcpcon.h"

class TCPConnectionClass : public StreamConnectionClass  // NAME 5 thunk confirmed
{
public:
	TCPConnectionClass(const char *host, unsigned short port, bool encrypt);	// 0x828C80
	TCPConnectionClass(SOCKET socket);										// 0x829C80: over an accepted socket, encrypted
	TCPConnectionClass(unsigned int ip, unsigned short port, bool encrypt);	// 0x828DE0
	virtual ~TCPConnectionClass();										// +0x00 0x828DB0 / 0x828EC0
	virtual unsigned long Get_Remote_IP();  // NAME 5 thunk probable (long, the TCP slot UAEKXZ); was unsigned int: +0x10 0x8299D0: the peer's address
	virtual bool Connect(bool wait);								// +0x14 0x828F90
	virtual bool Is_Connected();									// +0x18 0x829930
	virtual bool Close();										// +0x1C 0x829960  // NAME 5 thunk confirmed; was Disconnect
	virtual int Transport_Write(const void *data, int len);			// +0x34 0x829A30: RC4, then TCPCon::write
	virtual int Transport_Read(void *buffer, int len);				// +0x38 0x829BC0: TCPCon::read, then RC4

	private: bool Connect_Nonblocking(); public:												// 0x8290A0: Connect without waiting  // NAME 5 thunk probable; was Try_Connect
	bool Key_Exchange(bool wait, int *error);						// 0x829180: the RSA exchange, 'CONNECT RSA EXCH FAILED: %d : %d'  // NAME 2: what it does
	void Close_Connection();										// 0x829A10: Close through the vtable (uncalled)  // NAME 2 builder; was Close: the virtual +0x1C is Close on the thunk order; 210 candidate names for this slot missed
	void Set_Name_Unknown();										// 0x829E00 (no caller): Name = "unknown"  // NAME 1: what it does
	static TCPMgr TCPManager;										// 0xBE9180 (initialiser 0x828A40; its atexit 0x828A70 is guarded: a static member)  // NAME 2: what it is

	static TCPMgr *Get_Manager();									// 0x829E30 (no caller): the TCP manager 0xBE9180  // NAME 3 agree qwen+sonnet: what it returns

	TCPCon *Con;					// +0x24 NAME 4: as Renegade's TCPMgr calls a TCPCon (getOutgoingConnection's conn)
	uint32 Handle;					// +0x28 NAME 4: TCPMgr::connect's handle, while the connect is pending
	bool Encrypt;					// +0x2C (the constructors' third argument)  // NAME 3 agree qwen+sonnet: what it holds
	__int64 Key;					// +0x30 the session key; 0 sends in the clear  // NAME 2: what it holds
	RC4Class SendRC4;				// +0x38  // NAME 2: what it does
	RC4Class ReceiveRC4;			// +0x13A  // NAME 2: what it does
	char *Name;						// +0x23C the host name ("unknown" by address)  // NAME 2: what it holds
	unsigned int IP;				// +0x240 network order  // NAME 2: what it holds
	unsigned short Port;			// +0x244 network order  // NAME 2: what it holds
};

// The server's TCP listener (vtable 0xB08880, constructor 0x829E50, 0x918 bytes): a listening socket,
// the accepted connections still in the RSA key exchange, the server's key pair
class TCPListenerClass : public ConnectionSourceClass	// NAME 1: after the file tcpconn.cpp
{
public:
	TCPListenerClass();												// 0x829E50: loads 'server_rsa_keyset.dat'
	virtual ~TCPListenerClass();									// +0x00 0x82A2C0 / 0x82A2F0 (assert line 645)
	virtual bool Is_Listening() { return(PortNumber != 0); }								// +0x04 0x82A280  // NAME 2 builder
	virtual unsigned short Get_Port() { return(PortNumber); }								// +0x08 0x82A2A0  // NAME 2 builder
	virtual bool Listen(unsigned short port);						// +0x0C 0x82A470
	virtual bool Stop();											// +0x10 0x82A650
	virtual ConnectionClass *Accept();								// +0x14 0x82A6A0: Accept(true)
	ConnectionClass *Accept(bool pump);								// 0x82A6C0  // NAME 2: what it does
	ConnectionClass *Get_Completed_Connection();								// 0x82AA10: a connection whose exchange finished  // NAME 3 agree qwen+sonnet; was Pump_Pending: what it does
	unsigned int Send_Public_Key(TCPConnectionClass *connection);				// 0x82A830: the server's public key  // NAME 5 thunk probable [connection 2]: returns the last Transport_Write's eax, unsigned on order; was Send_Key
	static void Pump_All();										// 0x82A990 (no caller; inlined in 0x829180): Accept(false) on every listener  // NAME 2: what it does

	SOCKET Socket;							// +0x04 (S: the asserts)
	unsigned short PortNumber;				// +0x08 (S: the asserts)
	std::list<TCPConnectionClass *> PendingConnections;		// +0x0C  // NAME 3 agree qwen+sonnet; was Pending: what it holds
	RSAKeyClass<MAX_UNIT_PRECISION> KeyPair;					// +0x18 the server's key pair (constructor 0x829E50)  // NAME 2: what it holds
	static std::set<TCPListenerClass *> Listeners;					// 0xBE91A8 (initialiser 0x828AA0; atexit 0x828AE0 shares TCPManager's guard 0xBE95B8, the unit's one guard): declared after KeyPair, as the client emits set's instances after list's and RSAKeyClass's (0x82B0E0)  // NAME 2: what it holds
};

#endif
