// Earth & Beyond client (reconstruction): app\common\tcpconn.cpp (PARTIAL). Notes at the end of the file.
#include "tcpconn.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\nstrdup.h"
#include <string.h>
#include <winsock.h>
#include <ctype.h>
// The one TCP manager (0xBE9180, constructed by the static initialiser 0x828A10) and the buffer
// small writes are encrypted in (0xBE91B8).
TCPMgr TCPConnectionClass::TCPManager;
std::set<TCPListenerClass *> TCPListenerClass::Listeners;	// 0xBE91A8 (initialiser 0x828AA0): every listener  // NAME 2: what it holds
static unsigned char WriteBuffer[0x400];	// NAME 2: what it holds
// E&B's message reporter 0x4BC000 (cdecl, printf-style: the sender (the pooled "" 0xBDA908), the
// category, the file and line, a format); not rebuilt
#include "..\shared\message.h"

#include <string>	// the client object ends with <string>'s guard 0x82C5B0 (CRT entry 747)
// 0x828C40 (no caller): TCPMgr::setBlocking's ioctlsocket as a free function
int Set_Blocking(SOCKET socket, bool block) { unsigned long flag = 1; if (block) flag = 0; return(ioctlsocket(socket, FIONBIO, &flag)); }	// NAME 3 agree qwen+sonnet: what it does (no caller)








































TCPConnectionClass::TCPConnectionClass(const char *host, unsigned short port, bool encrypt) :
	Con(0),
	Handle(0),
	Encrypt(encrypt),
	Key(0),
	Name(0),
	IP(0),
	Port(htons(port))
{
	if (isdigit(*host)) {
		IP = inet_addr(host);
		Name = nstrdup("unknown");
	} else {
		struct hostent *h = gethostbyname(host);
		G_ASSERT(h);
		IP = *(unsigned int *)h->h_addr_list[0];
		Name = nstrdup(h->h_name);
	}
}

TCPConnectionClass::TCPConnectionClass(unsigned int ip, unsigned short port, bool encrypt) :
	Con(0),
	Handle(0),
	Encrypt(encrypt),
	Key(0),
	Name(0),
	IP(htonl(ip)),
	Port(htons(port))
{
	Name = nstrdup("unknown");
}

TCPConnectionClass::~TCPConnectionClass()
{
	if (Handle != 0) {
		TCPManager.cancelConnect(Handle);
		Handle = 0;
	}
	if (Con != 0) {
		Con->pumpWrites();
		Con->close(true);
		delete Con;
		Con = 0;
	}
	if (Name != 0) {
		delete [] Name;
	}
}








bool TCPConnectionClass::Connect(bool wait)
{
	if (wait) {
		G_ASSERT(Con == 0);
		uint32 handle = 0;
		TCPManager.connect(ntohl(IP), ntohs(Port), &handle);
		if (!TCPManager.getOutgoingConnection(&Con, handle, 15)) {
			return(false);
		}
		if (Con == 0) {
			return(false);
		}
		TCPManager.setBufferedWrites(Con, true);
		Con->setInputDelay(0);
		Con->setOutputDelay(0);
		Key_Exchange(wait, 0);
		return(true);
	}
	return(Connect_Nonblocking());
}

// Each success returns from inside its own if-block (the client keeps the three `Handle = 0; return(true);` apart).
bool TCPConnectionClass::Connect_Nonblocking()
{
	if (Handle == 0) {
		if (Con == 0) {
			TCPManager.connect(ntohl(IP), ntohs(Port), &Handle);
			return(false);
		}
		return(true);
	}
	if (Con == 0) {
		if (TCPManager.getOutgoingConnection(&Con, Handle, 0)) {
			if (Con == 0) {
				Handle = 0;
				return(true);
			}
			if (Key_Exchange(false, 0)) {
				Handle = 0;
				return(true);
			}
		}
		return(false);
	}
	if (Key_Exchange(false, 0)) {
		Handle = 0;
		return(true);
	}
	return(false);
}












































































































// The client's half: the server's public key ({u32 n bytes, n, u32 e bytes, e}, network order, <= 0x200
// bytes each) in, the 64-bit session key (Encrypt; else 0) keys both RC4 streams and goes back
// RSA-encrypted in the clear ({u32 length, the number}). Waits only with wait (pumping the listeners).
// error: 0, -1 (closed), -2 (a bad key: closed). False: no key yet.
// The exchange stands inside the loop (the client moves each return behind it): so ++it's _Inc 0x82B590 is inlined there.
bool TCPConnectionClass::Key_Exchange(bool wait, int *error)  // NAME 2 builder [wait 2, error 2]: as declared
{
	if (error != 0) {
		*error = 0;
	}
	unsigned char *data;  // NAME 2 builder: the bytes received so far
	int nbytes;  // NAME 2 builder: n's bytes
	int ebytes;  // NAME 2 builder: e's bytes
	while (true) {
		Con->pumpReads();
		int available = Con->peekRead(&data);  // NAME 2 builder: how many bytes have come
		if (!Con->isConnected()) {
			if (error != 0) {
				*error = -1;
			}
			return(true);
		}
		nbytes = ebytes = 0;
		if (available > 4) {
			nbytes = *(int *)data; nbytes = ntohl(nbytes);
			if (nbytes <= 0x200 && available > nbytes + 8) {
				ebytes = *(int *)(data + nbytes + 4); ebytes = ntohl(ebytes);
				if (ebytes <= 0x200 && available >= nbytes + ebytes + 8) {
					unsigned char buffer[0x408];  // NAME 2 builder: the server's message, then the reply
					Con->read(buffer, ebytes + nbytes + 8, 0);
					BigInt n;  // NAME 2 builder: the server's modulus
					BigInt e;  // NAME 2 builder: the server's exponent
					int offset = 0;  // NAME 2 builder: where the next number is read
					int len = *(int *)(buffer + offset); len = ntohl(len); offset += 4;  // NAME 2 builder: the number's bytes
					n.Unsigned_Decode(buffer + offset, len); offset += len;
					len = *(int *)(buffer + offset); len = ntohl(len); offset += 4;
					e.Unsigned_Decode(buffer + offset, len);
					if (Encrypt) {
						SecureRandomClass random;  // NAME 2 builder: the random source
						Key = random.Randval();
						Key <<= 24;
						Key ^= random.Randval();
					} else {
						Key = 0;
					}
					SendRC4.Prepare_Key((unsigned char *)&Key, 8);
					ReceiveRC4.Prepare_Key((unsigned char *)&Key, 8);
					BigInt zero;  // NAME 2 builder: 0, to compare with
					BigInt c;  // NAME 2 builder: the encrypted session key (Decrypt's c)
					if (n != zero && e != zero) {
						RSAKeyClass<MAX_UNIT_PRECISION> key;  // NAME 2 builder
						key.Modulus = n;
						key.Exponent = e;
						BigInt m;  // NAME 2 builder: the message to encrypt: the session key, random bits above it
						unsigned __int64 mask = 1;  // NAME 2 builder: the key bit tested
						for (unsigned int bit = 0; bit < 64; bit++) {  // NAME 2 builder: the bit set in m
							if (Key & mask) {
								m.Set_Bit(bit);
							}
							mask <<= 1;
						}
						SecureRandomClass random;  // NAME 2 builder: the random source
						for (bit = 64; bit < (unsigned int)(n.BitCount() - 1); bit++) {
							if (random.Randval() & 1) {
								m.Set_Bit(bit);
							}
						}
						c = key.Encrypt(m);
					} else if (n == zero || e == zero) {
						c = BigInt((unsigned long)Key);
					}
					unsigned char encoded[0x200];  // NAME 2 builder: c as bytes
					int clen = c.Encode(encoded);  // NAME 2 builder: encoded's bytes
					*(unsigned long *)buffer = htonl(clen);
					memcpy(buffer + 4, encoded, clen);
					__int64 key = Key;  // NAME 2 builder: Key, kept while the reply goes out in the clear
					Key = 0;
					Transport_Write(buffer, clen + 4);
					Key = key;
					return(true);
				}
			}
			if (nbytes > 0x200 || ebytes > 0x200) {
				Con->close(true);
				Message_Info("", "TCP", __FILE__, __LINE__, "CONNECT RSA EXCH FAILED: %d : %d", nbytes, ebytes);
				if (error != 0) {
					*error = -2;
				}
				return(true);
			}
		}
		if (!wait) {
			break;
		}
		Sleep(10);
		for (std::set<TCPListenerClass *>::iterator it = TCPListenerClass::Listeners.begin(); it != TCPListenerClass::Listeners.end(); ++it) {  // NAME 2 builder: the loop iterator
			(*it)->Accept(false);
		}
	}
	return(false);
}


bool TCPConnectionClass::Is_Connected()
{
	if (Con != 0 && Handle == 0) {
		return(Con->isConnected() != 0);
	}
	return(false);
}

bool TCPConnectionClass::Close()
{
	if (Handle != 0) {
		TCPManager.cancelConnect(Handle);
		Handle = 0;
	}
	if (Con != 0) {
		Con->pumpWrites();
		Con->close(true);
		delete Con;
		Con = 0;
	}
	return(true);
}

unsigned long TCPConnectionClass::Get_Remote_IP()  // NAME 5 thunk probable (TCP slot 0x8299D0: UAEKXZ); was unsigned int
{
	if (Con == 0) {
		return(0);
	}
	uint32 ip;
	uint16 port;
	Con->getRemoteAddr(&ip, &port);
	return(ip);
}

void TCPConnectionClass::Close_Connection()
{
	Close();
}























int TCPConnectionClass::Transport_Write(const void *buf, int len)
{
	G_ASSERT(buf);
	if (Con == 0) {
		return(-1);
	}
	unsigned char *allocated = 0;
	unsigned char *out;
	if (len <= (int)sizeof(WriteBuffer)) {
		out = WriteBuffer;
	} else {
		out = allocated = new unsigned char[len];
	}
	memcpy(out, buf, len);
	RC4Class saved;
	if (Key != 0) {
		saved = SendRC4;
		SendRC4.RC4(out, len);
	}
	int written = Con->write(out, len, 0);
	if (written != len && Key != 0) {
		SendRC4 = saved;
		if (written > 0) {
			memcpy(out, buf, written);
			SendRC4.RC4(out, written);
		}
	}
	if (allocated != 0) {
		delete [] allocated;
	}
	return(written);
}














































int TCPConnectionClass::Transport_Read(void *buf, int len)
{
	G_ASSERT(buf);
	if (Con == 0) {
		return(-1);
	}
	Con->pumpWrites();
	int count = Con->read((uint8 *)buf, len, 0);
	if (Key != 0 && count > 0) {
		ReceiveRC4.RC4((unsigned char *)buf, count);
	}
	if (count == 0) {
		Close();
		return(-1);
	}
	return(count == -1 ? 0 : count);
}






















TCPConnectionClass::TCPConnectionClass(SOCKET socket) :
	Con(0),
	Handle(0),
	Encrypt(true),
	Key(0),
	Name(0),
	IP(0),
	Port(0)
{
	G_ASSERT(socket != INVALID_SOCKET);
	Con = new TCPCon(socket);
	Con->isConnected();
	TCPManager.setBufferedWrites(Con, true);
	Con->setInputDelay(0);
	Con->setOutputDelay(0);
	struct sockaddr_in addr;
	int addrlen = sizeof(addr);
	getpeername(socket, (sockaddr *)&addr, &addrlen);
	IP = addr.sin_addr.s_addr;
	Port = addr.sin_port;
	Name = nstrdup("unknown");
}
void TCPConnectionClass::Set_Name_Unknown() { Name = nstrdup("unknown"); }	// 0x829E00 (no caller)  // NAME 1: what it does
TCPMgr *TCPConnectionClass::Get_Manager() { return(&TCPManager); }	// 0x829E30 (no caller)  // NAME 3 agree qwen+sonnet: what it returns
// TCPListenerClass (vtable 0xB08880): the server's TCP listener; Get_Completed_Connection 0x82AA10 takes the key
// exchange's second step. The key pair comes from 'server_rsa_keyset.dat'; every listener is in Listeners.
TCPListenerClass::TCPListenerClass() :
	Socket(INVALID_SOCKET),
	PortNumber(0)
{
	KeyPair.Load(file_auto_ptr(_TheFileFactory, "server_rsa_keyset.dat"));
	
	TCPListenerClass::Listeners.insert(this);
}





















































// Stop (inlined) if still listening, out of the set of listeners; Pending and the key pair go with it
TCPListenerClass::~TCPListenerClass()
{
	FAIL_IF(PortNumber != 0) {
		Stop();
	}
	TCPListenerClass::Listeners.erase(this);
}











// The ioctlsocket result is a second `ret` in an inner block, read through a local SOCKET copy: the client's two failure tails stay apart and both FAIL_IFs push "ret == SOCKET_ERROR" (0xBA88D4).
bool TCPListenerClass::Listen(unsigned short port)
{
	FAIL_IF(port == 0) return(false);


	FAIL_IF(Socket != INVALID_SOCKET) return(false);

	Socket = socket(AF_INET, SOCK_STREAM, 0);



	FAIL_IF(Socket == INVALID_SOCKET) return(false);

	sockaddr_in address;
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = INADDR_ANY;
	address.sin_port = htons(port);
	if (bind(Socket, (sockaddr *)&address, sizeof(address)) == SOCKET_ERROR) {
		closesocket(Socket);
		Socket = INVALID_SOCKET;
		return(false);
	}

	int ret = listen(Socket, 256);




















	FAIL_IF(ret == SOCKET_ERROR) {
		closesocket(Socket);
		Socket = INVALID_SOCKET;
		return(false);
	}
	{
	unsigned long on = 1;
	SOCKET sock = Socket; int ret = ioctlsocket(sock, FIONBIO, &on);


	FAIL_IF(ret == SOCKET_ERROR) {
		closesocket(Socket);
		Socket = INVALID_SOCKET;
		return(false);
	} }
	PortNumber = port;
	return(true);
}

bool TCPListenerClass::Stop()
{




	FAIL_IF(Socket == INVALID_SOCKET) return(false);
	closesocket(Socket);
	Socket = INVALID_SOCKET;
	PortNumber = 0;
	return(true);
}

ConnectionClass *TCPListenerClass::Accept()
{
	return(Accept(true));
}

// A finished key exchange (pump), else a new socket: its connection starts the exchange (the
// server's key, Send_Public_Key) and waits in Pending
ConnectionClass *TCPListenerClass::Accept(bool pump)
{
	if (Socket == INVALID_SOCKET) {
		return(0);
	}
	if (pump) {
		ConnectionClass *connection = Get_Completed_Connection();
		if (connection != 0) {
			return(connection);
		}
	}
	SOCKET s = accept(Socket, 0, 0);
	if (s == INVALID_SOCKET) {
		return(0);
	}
	unsigned long on = 1;
	if (ioctlsocket(s, FIONBIO, &on) == SOCKET_ERROR) {
		closesocket(s);
		return(0);
	}
	TCPConnectionClass *new_connection = new TCPConnectionClass(s);














	FAIL_IF(!new_connection) return(0);
	PendingConnections.push_back(new_connection);
	Send_Public_Key(new_connection);
	return(0);
}

// The server's half, first step: its public key to a new connection, in the clear ({u32 n bytes, n,
// u32 e bytes, e}, network order); Get_Completed_Connection takes the session key that comes back
unsigned int TCPListenerClass::Send_Public_Key(TCPConnectionClass *connection)  // NAME 5 thunk probable [connection 2]
{
	BigInt n;
	BigInt e;
	const RSAKeyClass<MAX_UNIT_PRECISION> &key = KeyPair;  // NAME 2 builder
	n = key.Modulus;
	e = key.Exponent;
	unsigned char encoded[0x200];
	unsigned char buffer[0x408];
	int offset = 0;
	int len = n.Encode(encoded);
	*(unsigned long *)(buffer + offset) = htonl(len); offset += 4;
	memcpy(buffer + offset, encoded, len); offset += len;
	len = e.Encode(encoded);
	*(unsigned long *)(buffer + offset) = htonl(len); offset += 4;
	memcpy(buffer + offset, encoded, len); offset += len;
	return connection->Transport_Write(buffer, offset);
}

// Every listener's Accept(false) (the pending connections' exchanges and new sockets); Key_Exchange
// inlines it while it waits
void TCPListenerClass::Pump_All()
{
	for (std::set<TCPListenerClass *>::iterator it = TCPListenerClass::Listeners.begin(); it != TCPListenerClass::Listeners.end(); ++it) {  // NAME 2 builder: the loop iterator
		(*it)->Accept(false);
	}
}

// The server's half, second step: the first pending connection whose answer has come ({u32 bytes,
// the session key encrypted with the server's public key}) takes the key the private key decrypts
// (by the Chinese remainder theorem), leaves Pending and is returned; a closed connection or a bad
// answer is deleted. A zero key, or a key pair without n or e, takes the number as it came.
ConnectionClass *TCPListenerClass::Get_Completed_Connection()
{
	unsigned char *data = 0;
	ConnectionClass *retval = 0;
	std::list<TCPConnectionClass *>::iterator it;
	for (it = PendingConnections.begin(); it != PendingConnections.end(); ++it) {
		TCPConnectionClass *connection = *it;
		if (connection != 0) {
			connection->Con->pumpReads();
			int available = connection->Con->peekRead(&data);
			if (!connection->Con->isConnected()) {
				delete *it;
				*it = 0;
			} else if (available >= 4) {
				int len = *(int *)data;
				len = ntohl(len);
				if (len <= 0x200) {
					if (available >= len + 4) {
					BigInt c;
					len = *(int *)data;
					len = ntohl(len);
					c.Unsigned_Decode(data + 4, len);
					unsigned char buffer[0x204];
					(*it)->Con->read(buffer, len + 4, 0);
					__int64 key = 0;
					BigInt zero;
					if (c != zero) {
						BigInt n;
						BigInt e;
						BigInt none;
						const RSAKeyClass<MAX_UNIT_PRECISION> &pair = KeyPair;  // NAME 2 builder
						n = pair.Modulus;
						e = pair.Exponent;
						if (n != none && e != none) {
							BigInt m;
							pair.Decrypt(m, c);
							for (unsigned int bit = 0; bit < 64; bit++) {
								key |= (__int64)m[bit] << bit;
							}
						} else {
							for (unsigned int bit = 0; bit < 64; bit++) {
								key |= (__int64)c[bit] << bit;
							}
						}
					}
					(*it)->Key = key;
					(*it)->SendRC4.Prepare_Key((unsigned char *)&key, 8);
					(*it)->ReceiveRC4.Prepare_Key((unsigned char *)&key, 8);
					retval = *it;
					PendingConnections.erase(it);
					break;
					}
				} else {
					delete *it;
					*it = 0;
				}
			}
		}
	}
	for (it = PendingConnections.begin(); it != PendingConnections.end();) {
		if (*it == 0) {
			it = PendingConnections.erase(it);
		} else {
			++it;
		}
	}
	return(retval);
}


/*
**	Reconstruction notes (tcpconn.cpp, PARTIAL; docs/kernel-map.md 4, step 8)
**
**	* The client's functions, in order: the static initialiser 0x828A10 (TCPManager, 0xBE9180) and
**	  the set's destructor 0x828B10, Set_Blocking 0x828C40 (no caller), the constructor by host name 0x828C80 (assert line 74),
**	  the scalar destructor 0x828DB0, the constructor by address 0x828DE0, the destructor
**	  0x828EC0, Connect 0x828F90 (assert 'Con == 0', line 119), Connect_Nonblocking 0x8290A0, the RSA key
**	  exchange 0x829180 (assert 'TCP', line 358; 'CONNECT RSA EXCH FAILED: %d : %d'),
**	  Is_Connected 0x829930, Close 0x829960, Get_Address 0x8299D0, Close_Connection 0x829A10,
**	  Transport_Write 0x829A30 (line 440), Transport_Read 0x829BC0 (line 518), the constructor over an
**	  accepted socket 0x829C80 (line 564), two members with no caller 0x829E00 / 0x829E30; the listener 0x829E50-0x82AA10 (lines 645-780, the
**	  server's): the constructor 0x829E50 (the key file), destructor, Listen 0x82A470 (functional), Stop, Accept and
**	  Send_Public_Key 0x82A830, Pump_All 0x82A990, Get_Completed_Connection 0x82AA10 (the server's exchange: RSAKeyClass::Decrypt inlined, BigInt's
**	  -=, +, >=, exp_b_mod_c, Unsigned_Divide out of line after it, 0x82C0B0-0x82C220) rebuilt. The exchange 0x829180 is exact.
**	* The TCP layer is WWOnline wnet's TCPMgr / TCPCon (libs\wwonline\wnet, D73): E&B's TCPCon is an
**	  OutputDevice with a lock and tcpqueue.cpp's queues (wnet's tcpcon.cpp and tcpqueue.cpp),
**	  TCPMgr::cancelConnect 0x8BD940 is E&B's.
**	* Key (+0x30) is the session key from the exchange; while it is 0 the bytes go in the clear.
**	  Transport_Write encrypts a copy (in WriteBuffer up to 0x400 bytes) with SendRC4 and, when
**	  TCPCon::write takes fewer bytes, rewinds the RC4 state and encrypts only what went.
*/
