// Earth & Beyond client (reconstruction): app\wwudp\unknown_85bf30.cpp, PROVISIONAL file name (D137). Notes at the end of the file.
#include "cordcon.h"	// CORD_FRAGMENT_SIZE
#include "unknown_85bf30.h"
#include <time.h>
#include <string>	// the client object ends with <string>'s guard 0x85C5C0 (CRT entry 794)

// ------------------------------------------------------------------------ CordStatsClass

// 0x85BF30
CordStatsClass::CordStatsClass(int max_window)
{
	RateLimit = 0xFFFFFFF;
	PeerWindow = 0xFFFFFFF;
	RoundTrip = 300;
	Window = CORD_FRAGMENT_SIZE;
	Threshold = MAX_SINT32;
	MaxWindow = max_window;
	BytesInFlight = 0;
	RoundStart.setDay(0);
	RoundStart.setMsec(0);
	Round = 0;
	LastPeak = 0;
	Peak = 0;
	LastSecondBytes = 0;
	SecondBytes = 0;
}

// 0x85C010
CordStatsClass::~CordStatsClass()
{
}

// 0x85C090
bool CordStatsClass::Can_Send() const
{
	if (Window - BytesInFlight >= CORD_FRAGMENT_SIZE && PeerWindow - BytesInFlight >= CORD_FRAGMENT_SIZE) {
		return true;
	}
	return false;
}

// 0x85C0D0
bool CordStatsClass::Update(const Xtime &now)
{
	Xtime rtt(now);
	rtt.setDay(0);
	rtt.setMsec(RoundTrip);
	if (RoundStart + rtt < now) {
		RoundStart.update();
		Round++;
	}
	return true;
}

// 0x85C1C0
bool CordStatsClass::Set_Rate_Limit(int bytes)
{
	RateLimit = bytes;
	return true;
}

// 0x85C1E0
void CordStatsClass::Get_Resend_Timeout(Xtime &out) const
{
	out.setDay(0);
	out.setMsec(RoundTrip * 2 + 50);
}

// 0x85C220
bool CordStatsClass::Add_In_Flight(int bytes)
{
	if (bytes != 0) {
		BytesInFlight += bytes;
	}
	if (BytesInFlight > Peak) {
		Peak = BytesInFlight;
	}
	return true;
}

// 0x85C250
bool CordStatsClass::On_Ack(int bytes)
{
	static int LastAckRound = -1;		// NAME 3 agree qwen+sonnet; was AckRound: 0xBB1DB4
	static int WindowGrowth;			// NAME 2 builder: order-fit (bssorder, 2 variables), 0xBF411C the window growth this round, all connections; was AckGrowth
	if (LastAckRound != Round) {
		WindowGrowth = 0;
		LastAckRound = Round;
	}
	BytesInFlight -= bytes;
	if (Window < Threshold) {
		Window += CORD_FRAGMENT_SIZE;
	} else {
		int grow = (CORD_FRAGMENT_SIZE * CORD_FRAGMENT_SIZE) / Window;	// NAME 2 builder: congestion-avoidance window increment
		if (grow <= 1) {
			grow = 1;
		}
		if (WindowGrowth + grow > CORD_FRAGMENT_SIZE) {
			grow = CORD_FRAGMENT_SIZE - WindowGrowth;
		}
		Window += grow;
		WindowGrowth += grow;
	}
	if (Window > MaxWindow) {
		Window = MaxWindow;
	}
	return true;
}

// 0x85C310
bool CordStatsClass::On_Round_Trip(int msec)
{
	static int RoundTripRound = -1;	// NAME 2 builder: 0xBB1DB8
	if (BytesInFlight > Peak) {
		Peak = BytesInFlight;
	}
	if (RoundTripRound == Round) {
		return false;
	}
	RoundTripRound = Round;
	LastPeak = Peak;
	Peak = 0;
	if (msec > 3000) {
		msec = 3000;
	} else if (msec < 10) {
		msec = 10;
	}
	RoundTrip = (msec + RoundTrip * 4) / 5;
	return true;
}

// 0x85C3A0
bool CordStatsClass::On_Loss(int bytes, bool timeout)
{
	static int LastLossRound = -1;		// NAME 3 agree qwen+sonnet; was LossRound: 0xBB1DBC
	if (LastLossRound == Round) {
		if (timeout) {
			int w = Threshold / 2;
			if (w <= CORD_FRAGMENT_SIZE * 2) {
				w = CORD_FRAGMENT_SIZE * 2;
			}
			Window = w;
		}
		return false;
	}
	LastLossRound = Round;
	Threshold = Window * 3 / 4;
	if (timeout) {
		int w = Threshold / 2;
		if (w <= CORD_FRAGMENT_SIZE * 2) {
			w = CORD_FRAGMENT_SIZE * 2;
		}
		Window = w;
	}
	return true;
}

// 0x85C430
bool CordStatsClass::Allow(int channel, unsigned int len, int send_count, const Xtime &now)
{
	static uint32 LastRateLimitTime;	// NAME 3 agree qwen+sonnet; was LimitedAt: 0xBF4120 when the rate limit last held a send back
	Xtime elapsed(now);
	elapsed -= RateWindowStart;
	if ((int)elapsed.getMsec() >= 1000) {
		SecondBytes = 0;
		RateWindowStart.update();
	}
	LastSecondBytes = SecondBytes;
	if (send_count == 0 && len != 0 && channel != 0) {
		if (SecondBytes > RateLimit) {
			if (now.getTime_t() != LastRateLimitTime) {
				LastRateLimitTime = now.getTime_t();
			}
			return false;
		}
		if ((unsigned int)(Window - BytesInFlight) < len || (unsigned int)(PeerWindow - BytesInFlight) < len) {
			return false;
		}
	}
	return true;
}

/*
**	Client 0x85BF30-0x85C5E0, an object of its own by the CRT initialiser table (SG, run 2026-11-18): the
**	connection's send window and statistics CordCon keeps at +0x68 (CordStatsClass, 0x4C bytes), then <string>'s
**	guarded initialiser 0x85C5C0 (entry 794); cordmsg.cpp's object (CordMessage) ends with its own
**	guard 0x85BF00 (entry 793). No assert or string names the file: PROVISIONAL (D137).
*/
