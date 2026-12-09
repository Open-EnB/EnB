// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	PROVISIONAL file name (D10, D86): the RSA key class of tcpconn.cpp and cordmgr.cpp. Both use it
**	inline (cordmgr.obj keeps Load out of line at 0x85AFB0, tcpconn.obj Read_Number 0x82C260 and
**	Compute 0x82C330), so it lives in a header both include; no string names it.
**	A template (over the numbers' precision, PROVISIONAL): tcpconn.obj emits ~RSAKeyClass 0x82B0C0 between std::list's and
**	std::set's instances and the other two behind Int<64>'s, where only template instances stand. The members are defined
**	out of the class: Int<64>'s instances stand behind std::set's later ones (0x82C0B0-0x82C220).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UNKNOWN_RSAKEY_H  // NAME 1 [unknown_rsakey.h]: provisional, no evidence of the original header
#define UNKNOWN_RSAKEY_H

#include "int.h"
#include "wwfile.h"
#include <string.h>
#include <winsock.h>

// An RSA key (0x900 bytes, nine 2048-bit numbers): the TCP listener's key pair (+0x18, read from
// 'server_rsa_keyset.dat', an SSH1 private key file) and CordMgr's (+0x5C, loaded by 0x856D80); the
// client builds one from the server's public key in Key_Exchange 0x829180. Its destructor is empty (the client's unwind states count it).
#define SSH1_KEY_HEADER "SSH PRIVATE KEY FILE FORMAT 1.1\n"	// NAME 2: what it is

template <int PRECISION> class RSAKeyClass	// NAME 3 agree qwen+sonnet: what it holds
{
public:
	~RSAKeyClass() {}
	Int<PRECISION> Encrypt(Int<PRECISION> m) const;	// NAME 2 [m 2]: what it does
	// m = c^d mod n by the Chinese remainder theorem (p, q, d mod (p-1), d mod (q-1) and the two
	// factors from Compute); inlined in Get_Completed_Connection 0x82AA10, its callees out of line there (0x82C0B0-0x82C220)
	void Decrypt(Int<PRECISION> &m, const Int<PRECISION> &c) const;	// NAME 2 [m 2, c 2]: what it does

	// The key file: an SSH1 private key file ('SSH PRIVATE KEY FILE FORMAT 1.1\n', no cipher): n, e,
	// the comment, the check bytes, d, u (not kept), p, q. Inlined in the listener's constructor.
	bool Load(FileClass *file);	// NAME 2 [file 2]: what it does

	// One SSH1 number: u16 bits, then the bytes, big-endian (0x82C260; ignores this)
	bool Read_Number(FileClass *file, Int<PRECISION> &number);	// NAME 2 [Read_Number, file, number]: what it does













	// The private part's derived numbers (0x82C330): p > q, d mod (p - 1), d mod (q - 1), and
	// q^(p-1), p^(q-1) mod n
	void Compute();	// NAME 2 [Compute]: what it does


















	Int<PRECISION> Modulus;			// +0x000 n  // NAME 3 agree qwen+sonnet: what it holds
	Int<PRECISION> Exponent;		// +0x100 e  // NAME 2: what it holds
	Int<PRECISION> PrivateExponent;		// +0x200 the private part, the listener's (read from the key file)	// NAME 3 agree qwen+sonnet; was Unknown200
	Int<PRECISION> PrimeP;		// +0x300	// NAME 3 agree qwen+sonnet; was Unknown300
	Int<PRECISION> PrimeQ;		// +0x400	// NAME 3 agree qwen+sonnet; was Unknown400
	Int<PRECISION> Unknown500;		// +0x500 (computed: 0x82C330)  // NAME 1 neutral
	Int<PRECISION> Unknown600;		// +0x600  // NAME 1 neutral
	Int<PRECISION> Unknown700;		// +0x700  // NAME 1 neutral
	Int<PRECISION> Unknown800;		// +0x800  // NAME 1 neutral
};

template <int PRECISION>
Int<PRECISION> RSAKeyClass<PRECISION>::Encrypt(Int<PRECISION> m) const { return(m.exp_b_mod_c(Exponent, Modulus)); }	// inlined in 0x829180  // NAME 2 [m 2]: what it does

template <int PRECISION>
void RSAKeyClass<PRECISION>::Decrypt(Int<PRECISION> &m, const Int<PRECISION> &c) const	// NAME 2 [m 2, c 2]: what it does
{
	Int<PRECISION> quotient;  // NAME 2 builder
	Int<PRECISION> cp;  // NAME 2 builder
	Int<PRECISION> cq;  // NAME 2 builder
	Int<PRECISION>::Unsigned_Divide(cp, quotient, c, PrimeP);
	Int<PRECISION>::Unsigned_Divide(cq, quotient, c, PrimeQ);
	Int<PRECISION> mp;  // NAME 2 builder
	mp = cp.exp_b_mod_c(Unknown500, PrimeP);
	Int<PRECISION> mq;  // NAME 2 builder
	mq = cq.exp_b_mod_c(Unknown600, PrimeQ);
	Int<PRECISION> tp;  // NAME 2 builder
	Int<PRECISION> tq;  // NAME 2 builder
	XMP_Prepare_Modulus(Modulus, PRECISION);
	XMP_Mod_Mult(tp, mp, Unknown700, PRECISION);
	XMP_Mod_Mult(tq, mq, Unknown800, PRECISION);
	XMP_Mod_Mult_Clear(PRECISION);
	m = tp + tq;
	if (m >= Modulus) {
		m -= Modulus;
	}
}

template <int PRECISION>
bool RSAKeyClass<PRECISION>::Load(FileClass *file)	// NAME 2 [file 2]: what it does
{
	if (file == 0 || !file->Open(1)) {
		return(false);
	}
	unsigned char buffer[0x400];	// NAME 2 builder: what is read
	file->Read(buffer, strlen(SSH1_KEY_HEADER) + 1);
	buffer[strlen(SSH1_KEY_HEADER)] = 0;
	if (strcmp((char *)buffer, SSH1_KEY_HEADER) != 0) {
		return(false);
	}
	char cipher;	// NAME 2 builder: the key file's cipher type
	file->Read(&cipher, 1);
	if (cipher != 0) {
		return(false);
	}
	file->Read(buffer, 4);
	file->Read(buffer, 4);
	if (!Read_Number(file, Modulus)) {
		return(false);
	}
	if (!Read_Number(file, Exponent)) {
		return(false);
	}
	unsigned long length;	// NAME 2 builder: the comment's length
	file->Read(&length, 4);
	length = ntohl(length);
	file->Read(buffer, length);
	file->Read(buffer, 4);
	if (buffer[0] != buffer[2] || buffer[1] != buffer[3]) {
		return(false);
	}
	Int<PRECISION> u;  // NAME 2 builder
	if (!Read_Number(file, PrivateExponent)) {
		return(false);
	}
	if (!Read_Number(file, u)) {
		return(false);
	}
	if (!Read_Number(file, PrimeP)) {
		return(false);
	}
	if (!Read_Number(file, PrimeQ)) {
		return(false);
	}
	Compute();
	Modulus.MaxBitPrecision();	// D130: not the client's; keeps Compute()'s Unsigned_Divide out of line in 0x85AFB0
	return(true);
}

template <int PRECISION>
bool RSAKeyClass<PRECISION>::Read_Number(FileClass *file, Int<PRECISION> &number)	// NAME 2 [Read_Number, file, number]: out-of-class order
{
	unsigned short bits;  // NAME 2 builder: bit count
	unsigned char buffer[0x400];  // NAME 2 builder: read buffer
	if (file->Read(&bits, 2) != 2) {
		return(false);
	}
	bits = ntohs(bits);
	unsigned short bytes = (bits + 7) / 8;  // NAME 2 builder: byte count
	if (file->Read(buffer, bytes) != bytes) {
		return(false);
	}
	number.Unsigned_Decode(buffer, bytes);
	return(true);
}

template <int PRECISION>
void RSAKeyClass<PRECISION>::Compute()	// NAME 2 [Compute]: out-of-class order
{
	Int<PRECISION> t;  // NAME 2 builder [t]: swap temp
	if (PrimeP < PrimeQ) {
		t = PrimeP;
		PrimeP = PrimeQ;
		PrimeQ = t;
	}
	Int<PRECISION> p1 = PrimeP;  // NAME 2 builder [p1]: P - 1
	--p1;
	Int<PRECISION> q1 = PrimeQ;  // NAME 2 builder [q1]: Q - 1
	--q1;
	Int<PRECISION>::Unsigned_Divide(Unknown500, t, PrivateExponent, p1);
	Int<PRECISION>::Unsigned_Divide(Unknown600, t, PrivateExponent, q1);
	Unknown700 = PrimeQ.exp_b_mod_c(p1, Modulus);
	Unknown800 = PrimeP.exp_b_mod_c(q1, Modulus);
}

#endif
