// Earth & Beyond client (reconstruction): app\wwudp\unknown_85bf30.h, the send window and statistics of a CordCon, the
// class of unknown_85bf30.cpp (its own object in the client, after cordmsg.obj). A header of its own by the client's order of
// cordcon.obj: ArrayList<uint32> is complete there before CordChannel (emitorder.py: 2 functions misplaced without it, 0
// with it), and it is not in cordchannel.obj, which includes cordcon.h alone; CordCon holds a pointer.
// PLACEMENT: provisional (D137): the client holds no name for this header or its .cpp
#if defined(_MSC_VER)
#pragma once
#endif

#ifndef UNKNOWN_85BF30_H  // NAME 1 [unknown_85bf30.h]: named after unknown_85bf30.cpp, whose name is provisional
#define UNKNOWN_85BF30_H

#include <vector>	// first, as cordcon.h opens with it: after wlib's headers instead, handlePacket's ack loop is entered through a copy of its head (17 bytes more)
#include "mempool.h"
#include "..\..\libs\wwonline\wlib\arraylist.h"	// after mempool.h: WWLib's bittype.h first (wstypes.h)
#include "..\..\libs\wwonline\wlib\xtime.h"

// A connection's send window and statistics (0x4C bytes; constructor 0x85BF30 with the window
// limit ACK2 gives, CordCon +0x68): a TCP-like congestion window in bytes (slow start by 200 per
// ack, then 40000 / window per ack, at most 200 per round for all connections; three quarters at
// a loss, half of that at a timeout), the round-trip estimate (ms) behind the resend timeout, and a
// per-second byte count against a rate limit. The members in the client's order.
class CordStatsClass	// NAME 2: describes what it holds (the client's name not found)
{
public:
	CordStatsClass(int max_window);					// 0x85BF30  // NAME 2 builder [max_window 2]: what it does
	~CordStatsClass();								// 0x85C010  // NAME 2 builder: what it does

	bool Can_Send() const;							// 0x85C090: 200 bytes free in both windows  // NAME 2 builder: what it does
	bool Update(const Xtime &now);					// 0x85C0D0: a new round after a round trip  // NAME 2 builder [now 2]: what it does
	bool Set_Rate_Limit(int bytes);					// 0x85C1C0  // NAME 2 builder [bytes 2]: what it does
	void Get_Resend_Timeout(Xtime &out) const;		// 0x85C1E0: 2 round trips + 50 ms  // NAME 2 builder [out 2]: what it does
	bool Add_In_Flight(int bytes);					// 0x85C220  // NAME 2 builder [bytes 2]: what it does
	bool On_Ack(int bytes);							// 0x85C250  // NAME 2 builder [bytes 2]: what it does
	bool On_Round_Trip(int msec);					// 0x85C310: one sample per round  // NAME 2 builder [msec 2]: what it does
	bool On_Loss(int bytes, bool timeout);			// 0x85C3A0: once per round  // NAME 2 builder [bytes 2, timeout 2]: what it does
	bool Allow(int channel, unsigned int len, int send_count, const Xtime &now);	// 0x85C430  // NAME 2 builder [channel 2, len 2, send_count 2, now 2]: what it does

	int Window;							// NAME 2: +0x00 200 at first
	int PeerWindow;						// NAME 2: +0x04 0xFFFFFFF
	int Threshold;						// NAME 2: +0x08 0x7FFFFFFF: slow start below it
	int MaxWindow;						// NAME 2: +0x0C the constructor's argument
	int BytesInFlight;						// NAME 3 agree qwen+sonnet; was InFlight: +0x10 bytes sent, not acked
	int RateLimit;						// NAME 2: +0x14 bytes per second (0xFFFFFFF)
	Xtime RoundStart;					// NAME 2: +0x18
	int Round;							// NAME 2: +0x20
	int RoundTrip;						// NAME 2: +0x24 ms, 300 at first
	ArrayList<uint32> Unknown28;		// +0x28 (a wlib ArrayList: cleared and freed by the destructor only; the client's funclets destroy it with ArrayList<uint32>'s 0x84EE60)  // NAME 1 neutral: only cleared and freed
	int LastPeak;						// NAME 2: +0x34 the last round's BytesInFlight peak
	int Peak;							// NAME 2: +0x38
	Xtime RateWindowStart;					// NAME 3 agree qwen+sonnet; was SecondStart: +0x3C
	int LastSecondBytes;				// NAME 2: +0x44
	int SecondBytes;					// NAME 2: +0x48 bytes sent this second
};

#endif
