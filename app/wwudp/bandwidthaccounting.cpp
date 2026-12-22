// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\wwudp\bandwidthaccounting.cpp (client 0x84C720-0x84DFB0)
**
**	The bandwidth accounting: a kernel task (vtable 0xB08CF0, every 2 s) over per-address byte and
**	datagram counts that wnet's UDP feeds through its accounting callback (UDP::Write and Read call
**	Record with every datagram, 28 bytes of IP and UDP header added), printed on two of E&B's debug
**	windows ('Bandwidth Accounting', 'Bandwidth Accounting Per IP'). The client never constructs it
**	(no caller of the constructor 0x84C760) and never sets the switch Enabled (0xBF40A8): it is
**	linked, but idle. The per-address table is WWLib's DynamicVectorClass of 0x3C-byte entries.
**	The debug window calls sit on the client's lines (281-282, 310-361: D25).
*/



#include "..\kernel\kernel.h"
#include "udp.h"
#include "vector.h"
#include <stdlib.h>
#include <string.h>
#include <winsock.h>

// E&B's debug window print (0x4BC460, cdecl): the window, the sender (the client's pooled "" 0xBDA908, D81),
// the file and line, the column and row, then printf's. Not rebuilt: the program defines it.
// (This block keeps the six lines the stand-in class took: the calls sit on the client's lines, D25.)
//
#include "..\shared\message.h"	// Message_Stat: the client's WWPROFILE label (D198)


#include "..\shared\auxdata\unknown_root_time.h"	// Get_Milliseconds, the aux-data clock 0x4A3B40; PLACEMENT: provisional (D137): the clock alone, not auxdata.h; the client's header for it is not shown

class BandwidthAccountingClass : public KernelTaskClass	// NAME 3 agree qwen+sonnet: after its windows' titles
{
public:
	// One address's counts (0x3C bytes).
	struct BandwidthStatsStruct		// NAME 5 thunk confirmed: nested in BandwidthAccountingClass, 12 of 15 slots land (IM8 ccs.py, owner forced, 2e-30 expected false); was AddressStatsClass, BandwidthEntryClass
	{
		bool operator == (BandwidthStatsStruct const &other);	// 0x84D960 (not const: ??8...QAE by the thunk order) (defined after Compute_Rates: the client's copy)  // NAME 2 builder [other 2]
		bool operator != (BandwidthStatsStruct const &other);	// 0x84D990 (not const: ??9...QAE)  // NAME 2 builder [other 2]

		unsigned int Ip;			// NAME 2: +0x00 (host order)
		unsigned short Port;		// NAME 2: +0x04
		unsigned int BytesIn;		// NAME 3 agree qwen+sonnet: +0x08 since the last Run
		unsigned int BytesOut;		// NAME 3 agree qwen+sonnet: +0x0C
		unsigned int ExtraIn;		// NAME 1: +0x10 Record_In's third argument (0 from the callback)
		unsigned int ExtraOut;		// NAME 1: +0x14
		unsigned int BwIn;			// NAME 2: +0x18 bits per second
		unsigned int BwOut;			// NAME 3 agree qwen+sonnet: +0x1C
		unsigned int ExtraBwIn;		// NAME 1: +0x20
		unsigned int ExtraBwOut;	// NAME 1: +0x24
		unsigned int PacketsIn;		// NAME 3 agree qwen+sonnet: +0x28 since the last Run
		unsigned int PacketsOut;	// NAME 3 agree qwen+sonnet: +0x2C
		unsigned int PpsIn;			// NAME 2: +0x30 datagrams per second
		unsigned int PpsOut;		// NAME 2: +0x34
		int Idle;					// NAME 2: +0x38 runs without a datagram (dropped after 10)
	};

	BandwidthAccountingClass();							// 0x84C760	// NAME 3 agree qwen+sonnet
	virtual ~BandwidthAccountingClass();				// 0x84C830
	virtual void Run();									// 0x84C970
	virtual int Get_Interval();						// 0x84C950	// NAME 5 thunk confirmed; was Get_Run_Interval
	virtual bool Should_Delete() { return false; }	// 0x84C7E0	// NAME 5 thunk confirmed; was Delete_On_Remove

	static void Record(bool out, int len, unsigned int ip, unsigned short port);					// 0x84C8B0  // NAME 2: what it does
	static void Print_Address(int index, int row);												// 0x84CB80  // NAME 2: what it does
	static void Print();																		// 0x84CC50  // NAME 2: what it does
	static int Compare(void const *a, void const *b);											// 0x84D150  // NAME 2: what it does
	private: static void Sort_Stats(); public:																			// 0x84D180  // NAME 5 thunk probable; was Sort
	private: static void Reset_Stats(); public:																		// 0x84D1C0  // NAME 5 thunk probable; was Reset
	static int Find(unsigned int ip, unsigned short port, bool add);							// 0x84D240  // NAME 2: what it does
	static void Record_In(unsigned int ip, unsigned short port, int extra, unsigned int bytes);	// 0x84D380  // NAME 2: what it does
	static void Record_Out(unsigned int ip, unsigned short port, int extra, unsigned int bytes);	// 0x84D510  // NAME 2: what it does
	static void Compute_Rates(unsigned int msec);														// 0x84D730  // NAME 2: what it does

	private: static DynamicVectorClass<BandwidthStatsStruct> BandwidthList; public:	// NAME 2 builder: order-fit, provisional; was Entries: 0xBF4048, private as its Sort_Stats / Reset_Stats
	static unsigned int BytesOut;			// NAME 3 agree qwen+sonnet: 0xBF4060
	static unsigned int BytesIn;			// NAME 3 agree qwen+sonnet: 0xBF4064
	static unsigned int PacketsOut;			// NAME 3 agree qwen+sonnet: 0xBF4068
	static unsigned int PacketsIn;			// NAME 3 agree qwen+sonnet: 0xBF406C
	static unsigned int BwOut;				// NAME 3 agree qwen+sonnet: 0xBF4070
	static unsigned int BwIn;				// NAME 2: 0xBF4074
	static unsigned int PpsOut;				// NAME 2: 0xBF4078
	static unsigned int PpsIn;				// NAME 2: 0xBF407C
	static unsigned int LastRunTime;			// NAME 3 agree qwen+sonnet; was LastTime: 0xBF4080
	static int PeakBwOut;						// NAME 3 agree qwen+sonnet; was PeakOut: 0xBF4084
	static unsigned int PeakOutPerAddr;		// NAME 3 agree qwen+sonnet: 0xBF4088
	static int PeakBwIn;						// NAME 3 agree qwen+sonnet; was PeakIn: 0xBF408C
	static unsigned int PeakInPerAddr;		// NAME 3 agree qwen+sonnet: 0xBF4090
	static int Sizes[5];					// NAME 2: 0xBF4094 datagrams out by size: <= 50, < 100, < 250, < 576, larger
	static bool Enabled;					// NAME 3 agree qwen+sonnet: 0xBF40A8 (never set in the client)
	static unsigned int LastInIp;			// NAME 3 agree qwen+sonnet: 0xBF40AC
	static unsigned short LastInPort;		// NAME 3 agree qwen+sonnet: 0xBF40B0
	static unsigned int LastOutIp;			// NAME 3 agree qwen+sonnet: 0xBF40B4
	static unsigned short LastOutPort;		// NAME 3 agree qwen+sonnet: 0xBF40B8
	static bool InCacheInvalid;					// NAME 3 agree qwen+sonnet; was ForgetIn: 0xBB13E8 the cached index is stale
	static bool OutCacheInvalid;					// NAME 3 agree qwen+sonnet; was ForgetOut: 0xBB13E9
	static int SortCountdown;				// NAME 2: 0xBB13EC
	static int LastInIndex;					// NAME 3 agree qwen+sonnet: 0xBB13F0
	static int LastOutIndex;				// NAME 3 agree qwen+sonnet: 0xBB13F4
};

DynamicVectorClass<BandwidthAccountingClass::BandwidthStatsStruct> BandwidthAccountingClass::BandwidthList;	// NAME 2 builder: order-fit, provisional; was Entries
unsigned int BandwidthAccountingClass::BytesOut = 0;	// NAME 3 agree qwen+sonnet
unsigned int BandwidthAccountingClass::BytesIn = 0;	// NAME 3 agree qwen+sonnet
unsigned int BandwidthAccountingClass::PacketsOut = 0;	// NAME 3 agree qwen+sonnet
unsigned int BandwidthAccountingClass::PacketsIn = 0;	// NAME 3 agree qwen+sonnet
unsigned int BandwidthAccountingClass::BwOut = 0;	// NAME 3 agree qwen+sonnet
unsigned int BandwidthAccountingClass::BwIn = 0;
unsigned int BandwidthAccountingClass::PpsOut = 0;
unsigned int BandwidthAccountingClass::PpsIn = 0;
unsigned int BandwidthAccountingClass::LastRunTime = 0;
int BandwidthAccountingClass::PeakBwOut = 0;
unsigned int BandwidthAccountingClass::PeakOutPerAddr = 0;	// NAME 3 agree qwen+sonnet
int BandwidthAccountingClass::PeakBwIn = 0;
unsigned int BandwidthAccountingClass::PeakInPerAddr = 0;	// NAME 3 agree qwen+sonnet
int BandwidthAccountingClass::Sizes[5] = {0};
bool BandwidthAccountingClass::Enabled = false;	// NAME 3 agree qwen+sonnet
unsigned int BandwidthAccountingClass::LastInIp = 0;	// NAME 3 agree qwen+sonnet
unsigned short BandwidthAccountingClass::LastInPort = 0;	// NAME 3 agree qwen+sonnet
unsigned int BandwidthAccountingClass::LastOutIp = 0;	// NAME 3 agree qwen+sonnet
unsigned short BandwidthAccountingClass::LastOutPort = 0;	// NAME 3 agree qwen+sonnet
bool BandwidthAccountingClass::InCacheInvalid = true;
bool BandwidthAccountingClass::OutCacheInvalid = true;
int BandwidthAccountingClass::SortCountdown = 15;
int BandwidthAccountingClass::LastInIndex = -1;	// NAME 3 agree qwen+sonnet
int BandwidthAccountingClass::LastOutIndex = -1;	// NAME 3 agree qwen+sonnet

#define WINDOW "Bandwidth Accounting"
#define WINDOW_IP "Bandwidth Accounting Per IP"

// 0x84C760: counts from now on and runs as a background task.
BandwidthAccountingClass::BandwidthAccountingClass()
{
	UDP::Set_Accounting_Callback(Record);
	KernelClass::Get_Instance()->Add_Task(this);
}

// 0x84C830
BandwidthAccountingClass::~BandwidthAccountingClass()
{
	KernelClass::Get_Instance()->Remove_Task(this);
	UDP::Clear_Accounting_Callback();
}

// 0x84C8B0: UDP::Write (out) and Read call it with every datagram.
void BandwidthAccountingClass::Record(bool out, int len, unsigned int ip, unsigned short port)
{
	if (len == 0 || !Enabled) {
		return;
	}
	len += 28;
	if (out) {
		BytesOut += len;
		PacketsOut++;
		Record_Out(ip, port, 0, len);
	} else {
		BytesIn += len;
		PacketsIn++;
		Record_In(ip, port, 0, len);
	}
}

int BandwidthAccountingClass::Get_Interval() { return 2000; }

// 0x84C970: the rates since the last run, the windows; addresses idle for 10 runs are dropped.
void BandwidthAccountingClass::Run()
{
	unsigned int now = Get_Milliseconds();
	if (LastRunTime != 0) {
		unsigned int msec = now - LastRunTime;
		BwOut = BytesOut * 1000 / msec;
		BwIn = BytesIn * 1000 / msec;
		if (BwOut > (unsigned int)PeakBwOut) {
			PeakBwOut = BwOut;
		}
		if (BwIn > (unsigned int)PeakBwIn) {
			PeakBwIn = BwIn;
		}
		PpsOut = PacketsOut * 1000 / msec;
		PpsIn = PacketsIn * 1000 / msec;
		Compute_Rates(msec);
		Print();
	} else {
		Compute_Rates(2000);
		PeakOutPerAddr = 0;
		PeakInPerAddr = 0;
	}
	LastRunTime = now;
	PacketsOut = 0;
	PacketsIn = 0;
	BytesOut = 0;
	BytesIn = 0;
	Sizes[0] = 0;
	Sizes[1] = 0;
	Sizes[2] = 0;
	Sizes[3] = 0;
	Sizes[4] = 0;
	for (int i = BandwidthList.Count() - 1; i >= 0; i--) {	// NAME 2 builder: an index into the list
		BandwidthList[i].Idle++;
		if (BandwidthList[i].Idle > 10) {
			BandwidthList.Delete(i);
			InCacheInvalid = true;
			OutCacheInvalid = true;
		}
	}
}































































// 0x84CB80: one address's line on the per-address window.
void BandwidthAccountingClass::Print_Address(int index, int row)
{
	in_addr ip;
	ip.s_addr = htonl(BandwidthList[index].Ip);
	int port = BandwidthList[index].Port;	// NAME 2 builder: the entry's
	unsigned int bw_out = BandwidthList[index].BwOut;	// NAME 2 builder: the entry's
	unsigned int bw_in = BandwidthList[index].BwIn;	// NAME 2 builder: the entry's
	unsigned int pps_out = BandwidthList[index].PpsOut;	// NAME 2 builder: the entry's
	unsigned int pps_in = BandwidthList[index].PpsIn;	// NAME 2 builder: the entry's
	Message_Stat(WINDOW_IP, "", __FILE__, __LINE__, 0, row, "%s : %d      ", inet_ntoa(ip), port);
	Message_Stat(WINDOW_IP, "", __FILE__, __LINE__, 26, row, "%05d     %05d    %03d        %03d", bw_out, bw_in, pps_out, pps_in);
}





















// 0x84CC50: both windows; the table sorted by bandwidth every 4th time, the 8 busiest and the 8 quietest addresses.
void BandwidthAccountingClass::Print()
{
	int i;
	for (i = 0; i < 16; i++) {
		Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, i, "                                                                     ");
	}




	Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, 0, "BW Out  :  %d kbps      ", BwOut >> 7);
	Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, 1, "BW In   :  %d kbps      ", BwIn >> 7);
	Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, 2, "Pkts Out:  %d ps     ", PpsOut);
	Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, 3, "Pkts In :  %d ps     ", PpsIn);
	Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, 4, "Peak Out:  %d kbps     ", PeakBwOut >> 7);
	Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, 5, "Peak In :  %d kbps     ", PeakBwIn >> 7);
	Message_Stat(WINDOW, "", __FILE__, __LINE__, 30, 4, "Peak Out Per Addr : %d bps      ", PeakOutPerAddr);
	Message_Stat(WINDOW, "", __FILE__, __LINE__, 30, 5, " Peak In Per Addr : %d bps      ", PeakInPerAddr);

	Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, 6, "Total UDP addresses tracked : %d     ", BandwidthList.Count());
	if (PacketsOut != 0) {


		Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, 8, "Packets 1 - 50  bytes    :  %d %%      ", Sizes[0] * 100 / (int)PacketsOut);
		Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, 9, "Packets 51 - 100 bytes   :  %d %%      ", Sizes[1] * 100 / (int)PacketsOut);
		Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, 10, "Packets 101 - 250 bytes  :  %d %%      ", Sizes[2] * 100 / (int)PacketsOut);
		Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, 11, "Packets 251 - 576 bytes  :  %d %%      ", Sizes[3] * 100 / (int)PacketsOut);
		Message_Stat(WINDOW, "", __FILE__, __LINE__, 0, 12, "Packets > 576 bytes      :  %d %%      ", Sizes[4] * 100 / (int)PacketsOut);
	}
	if (SortCountdown-- <= 0) {
		Sort_Stats();
		SortCountdown = 3;
	}
	int rows = 8;
	if (BandwidthList.Count() < 16) {
		rows = BandwidthList.Count() / 2;
		if (BandwidthList.Count() == 1) {
			rows = 1;
		}
	}












	Message_Stat(WINDOW_IP, "", __FILE__, __LINE__, 0, 0, "Address                   Bw Out    Bw In    Pkts Out   Pkts In");
	for (i = 1; i < 17; i++) {

		Message_Stat(WINDOW_IP, "", __FILE__, __LINE__, 0, i, "                                                                   ");
	}
	for (i = 0; i < rows; i++) {
		Print_Address(i, i + 1);
	}
	if (rows > 1) {
		for (i = 0; i < rows; i++) {
			Print_Address(BandwidthList.Count() - i - 1, rows + 8 + i);
		}
	}
}

// 0x84D150: qsort's, the highest outgoing bandwidth first.
int BandwidthAccountingClass::Compare(void const *a, void const *b)
{
	unsigned int x = ((BandwidthStatsStruct const *)a)->BwOut;	// NAME 2 builder
	unsigned int y = ((BandwidthStatsStruct const *)b)->BwOut;	// NAME 2 builder
	if (x == y) {
		return 0;
	}
	return x < y ? 1 : -1;
}

// 0x84D180
void BandwidthAccountingClass::Sort_Stats()
{
	if (BandwidthList.Count() > 1) {
		qsort(&BandwidthList[0], BandwidthList.Count(), sizeof(BandwidthStatsStruct), Compare);
		InCacheInvalid = true;
		OutCacheInvalid = true;
	}
}

// 0x84D1C0
void BandwidthAccountingClass::Reset_Stats()
{
	int size = BandwidthList.Length();	// NAME 2 builder: the list's length, kept over the reset
	((VectorClass<BandwidthStatsStruct> &)BandwidthList).Clear();		// virtual calls in the client
	((VectorClass<BandwidthStatsStruct> &)BandwidthList).Resize(size);
	InCacheInvalid = true;
	OutCacheInvalid = true;
	LastRunTime = Get_Milliseconds();
	PacketsOut = 0;
	PacketsIn = 0;
	BytesOut = 0;
	BytesIn = 0;
}

// 0x84D240: the address's index; with add, a new entry when it has none (-1 without).
int BandwidthAccountingClass::Find(unsigned int ip, unsigned short port, bool add)
{
	for (int i = 0; i < BandwidthList.Count(); i++) {	// NAME 2 builder: an index into the list
		if (ip == BandwidthList[i].Ip && port == BandwidthList[i].Port) {
			return i;
		}
	}
	if (add) {
		BandwidthStatsStruct e;	// NAME 2 builder
		e.Ip = ip;
		e.Port = port;
		e.BytesIn = 0;
		e.BytesOut = 0;
		e.ExtraIn = 0;
		e.ExtraOut = 0;
		e.BwIn = 0;
		e.BwOut = 0;
		e.ExtraBwIn = 0;
		e.ExtraBwOut = 0;
		e.PacketsIn = 0;
		e.PacketsOut = 0;
		e.PpsIn = 0;
		e.PpsOut = 0;
		e.Idle = 0;
		BandwidthList.Add(e);
		return BandwidthList.Count() - 1;
	}
	return -1;
}

// 0x84D380: the last address's index is kept for the next datagram.
void BandwidthAccountingClass::Record_In(unsigned int ip, unsigned short port, int extra, unsigned int bytes)
{
	if (InCacheInvalid) {
		LastInIp = 0;
		LastInPort = 0;
		LastInIndex = -1;
		InCacheInvalid = false;
	} else if (LastInIndex != -1 && LastInIp == ip && LastInPort == port && BandwidthList.Count() != 0) {
		BandwidthList[LastInIndex].BytesIn += bytes;
		BandwidthList[LastInIndex].ExtraIn += extra;
		BandwidthList[LastInIndex].Idle = 0;
		BandwidthList[LastInIndex].PacketsIn++;
		return;
	}
	int i = Find(ip, port, true);
	if (i != -1) {
		BandwidthList[i].BytesIn += bytes;
		BandwidthList[i].ExtraIn += extra;
		BandwidthList[i].Idle = 0;
		BandwidthList[i].PacketsIn++;
		LastInIndex = i;
		LastInIp = ip;
		LastInPort = port;
	}
}

// 0x84D510: also counts the datagram's size.
void BandwidthAccountingClass::Record_Out(unsigned int ip, unsigned short port, int extra, unsigned int bytes)
{
	if (OutCacheInvalid) {
		LastOutIp = 0;
		LastOutPort = 0;
		LastOutIndex = -1;
		OutCacheInvalid = false;
	} else if (LastOutIndex != -1 && LastOutIp == ip && LastOutPort == port && BandwidthList.Count() != 0) {
		BandwidthList[LastOutIndex].BytesOut += bytes;
		BandwidthList[LastOutIndex].ExtraOut += extra;
		BandwidthList[LastOutIndex].Idle = 0;
		BandwidthList[LastOutIndex].PacketsOut++;
		goto sizes;
	}
	{
		int i = Find(ip, port, true);
		if (i != -1) {
			BandwidthList[i].BytesOut += bytes;
			BandwidthList[i].ExtraOut += extra;
			BandwidthList[i].Idle = 0;
			BandwidthList[i].PacketsOut++;
			LastOutIndex = i;
			LastOutIp = ip;
			LastOutPort = port;
		}
	}
sizes:
	if (bytes <= 50) {
		Sizes[0]++;
	} else if (bytes < 100) {
		Sizes[1]++;
	} else if (bytes < 250) {
		Sizes[2]++;
	} else if (bytes < 576) {
		Sizes[3]++;
	} else {
		Sizes[4]++;
	}
}

// 0x84D730: each address's bits and datagrams per second over msec.
void BandwidthAccountingClass::Compute_Rates(unsigned int msec)
{
	if (msec != 0) {
		for (int i = 0; i < BandwidthList.Count(); i++) {	// NAME 2 builder: an index into the list
			BandwidthStatsStruct &e = BandwidthList[i];	// NAME 2 builder
			if (e.ExtraOut != 0) {
				e.ExtraBwOut = (unsigned int)((float)(e.ExtraOut * 8000) / (float)msec);
			} else {
				e.ExtraBwOut = 0;
			}
			e.ExtraOut = 0;
			if (e.ExtraIn != 0) {
				e.ExtraBwIn = (unsigned int)((float)(e.ExtraIn * 8000) / (float)msec);
			} else {
				e.ExtraBwIn = 0;
			}
			e.ExtraIn = 0;
			if (e.BytesOut != 0) {
				e.BwOut = (unsigned int)((float)(e.BytesOut * 8000) / (float)msec);
			} else {
				e.BwOut = 0;
			}
			e.BytesOut = 0;
			if (e.BytesIn != 0) {
				e.BwIn = (unsigned int)((float)(e.BytesIn * 8000) / (float)msec);
			} else {
				e.BwIn = 0;
			}
			e.BytesIn = 0;
			if (e.PacketsOut != 0) {
				e.PpsOut = e.PacketsOut * 1000 / msec;
			} else {
				e.PpsOut = 0;
			}
			e.PacketsOut = 0;
			if (e.PacketsIn != 0) {
				e.PpsIn = e.PacketsIn * 1000 / msec;
			} else {
				e.PpsIn = 0;
			}
			e.PacketsIn = 0;
			if (e.BwOut + e.ExtraBwOut > PeakOutPerAddr) {
				PeakOutPerAddr = e.BwOut + e.ExtraBwOut;
			}
			if (e.ExtraBwIn + e.BwIn > PeakInPerAddr) {
				PeakInPerAddr = e.ExtraBwIn + e.BwIn;
			}
		}
	}
}

// 0x84D960 (VectorClass's operator == and ID compare entries with it; out of line here, uncalled in the client)
bool BandwidthAccountingClass::BandwidthStatsStruct::operator == (BandwidthStatsStruct const &other)	// NAME 2 builder [other 2]
{
	return(memcmp(this, &other, sizeof(*this)) == 0);
}

// 0x84D990
bool BandwidthAccountingClass::BandwidthStatsStruct::operator != (BandwidthStatsStruct const &other)	// NAME 2 builder [other 2]
{
	return(memcmp(this, &other, sizeof(*this)) != 0);
}
