// Earth & Beyond client (reconstruction): app\common\dbgconn.cpp (PARTIAL). Notes at the end of the file.
#include "dbgconn.h"
#include "..\packets\pk.h"
#include "..\shared\g_assert.h"
#include "..\shared\auxdata\unknown_root_time.h"	// Get_Milliseconds, the aux-data clock 0x4A3B40
#include "..\..\wwlib\ini.h"
#include <string.h>
#include <direct.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
namespace std { template<> inline hashtable<pair<std::string const, PacketStatsStruct >, std::string, hash<std::string >, select1st<pair<std::string const, PacketStatsStruct > >, equal_to<std::string >, allocator<PacketStatsStruct > >::hashtable(size_type __n, const hasher &__hf, const key_equal &__eql) : _M_hash(__hf), _M_equals(__eql), _M_get_key(select1st<pair<std::string const, PacketStatsStruct > >()), _M_buckets(), _M_num_elements(0) { const size_type __n_buckets = next_size(__n); _M_buckets.reserve(__n_buckets); _M_buckets.insert(_M_buckets.end(), __n_buckets, (_Node *)0); _M_num_elements = 0; } }  // Not the client's source (its sgistl form is unknown: P-L21-1, attempts row 0x71DCE0): the hashtable constructor flat gives the client's out-of-line hash_map() 0x8257D0 (reserve's size() inlined: the B form)

PacketStatsMap PacketStatsConnection::Packet_Stats;	// 0xBE9008 (a class static: its atexit stub 0x823E70 tests the guard 0xBE9020)
static char Log_Directory[256];	// 0xBE9024  // NAME 3 agree qwen+sonnet: what it holds

static FILE *Open_Log(const char *name)	// NAME 1: what it does (no client copy: inlined at its one call)
{
	const char *directory = Get_Log_Directory();
	char path[256];
	struct stat info;
	for (int i = 0; i < 1000; i++) {
		sprintf(path, "%s\\%s-%03d.%s", directory, name, i, "log");
		if (stat(path, &info) == -1) {
			break;
		}
	}
	return(fopen(path, "w"));
}

// DebugConnection (vtable 0xB086C4)
DebugConnection::DebugConnection(ConnectionClass *connection, const char *name) :
	ForwardingConnectionClass(connection),
	File(0),
	Buffer(0)
{
	Buffer = new char[0x800];
	if (name == 0) {
		name = "netlog";
	}
	File = Open_Log(name);
}

DebugConnection::~DebugConnection()
{
	if (File != 0) {
		fclose(File);
	}
	if (Buffer != 0) {
		delete [] Buffer;
	}
}

bool DebugConnection::Send_Packet(PacketClass *packet)
{
	if (File != 0) {
		Describe(packet, "Sent");
		fprintf(File, "%s\n", Buffer);
		fflush(File);
	}
	return(Connection->Send_Packet(packet));
}

bool DebugConnection::Send_Packet(VirtualPacketClass *packet)
{
	if (File != 0) {
		Describe(packet, "Sent");
		fprintf(File, "%s\n", Buffer);
		fflush(File);
	}
	return(Connection->Send_Packet(packet));
}

VirtualPacketClass *DebugConnection::Receive_Packet()
{
	VirtualPacketClass *packet = ForwardingConnectionClass::Receive_Packet();  // NAME 2 builder
	if (packet != 0 && File != 0) {
		Describe(packet, "Received");
		fprintf(File, "%s\n", Buffer);
		fflush(File);
	}
	return(packet);
}

int DebugConnection::Describe(VirtualPacketClass *packet, const char *label)
{
	int len = sprintf(Buffer, "%8s\t", label);
	return(len + packet->Get_Debug_String(Buffer + len, 0x800 - len));
}

int DebugConnection::Describe(PacketClass *packet, const char *label)
{
	return(sprintf(Buffer, "%8s\t%s", label, packet->Unknown2A));
}

const char *Get_Log_Directory()
{
	if (Log_Directory[0] == 0) {
		char path[256];
		NetworkINIClass::Get_Network_INI().Get_String("Network", "LogPath", "c:\\temp\\glog", path, 255);
		for (int i = 0; i < 1000; i++) {
			sprintf(Log_Directory, "%s%03d", path, i);
			if (_mkdir(Log_Directory) == 0) goto done;
			if (errno == ENOENT) break;
		}
		strcpy(Log_Directory, "c:\\temp");
	}
done:
	return(Log_Directory);
}

// TimedLogConnectionClass (vtable 0xB0870C)
TimedLogConnectionClass::TimedLogConnectionClass(ConnectionClass *connection, const char *name) :
	DebugConnection(connection, name)
{
	StartTime = Get_Milliseconds();
}

int TimedLogConnectionClass::Describe(VirtualPacketClass *packet, const char *label)
{
	unsigned int now = Get_Milliseconds();	// NAME 2 builder
	int len = Format_Time(Buffer, now - StartTime);	// NAME 2 builder
	len += sprintf(Buffer + len, "\t%8s\t%8u\t%4d\t", label, packet->Serial, packet->Get_Data_Size() + 4);
	len += packet->Get_Debug_String(Buffer + len, 0x800 - len);
	return(len + sprintf(Buffer + len, "\t time=%u", now));
}

int TimedLogConnectionClass::Describe(PacketClass *packet, const char *label)
{
	unsigned int now = Get_Milliseconds();	// NAME 2 builder
	int size = packet->Header.Size;	// NAME 2 builder
	int len = Format_Time(Buffer, now - StartTime);	// NAME 2 builder
	return(len + sprintf(Buffer + len, "\t%8s\t%8u\t%4d\t%s\t time=%u", label, 0, size, packet->Unknown2A, now));
}

// mm:ss.mmm (0x824A20)
int TimedLogConnectionClass::Format_Time(char *buffer, unsigned int ms)	// NAME 2 [buffer 2, ms 2]
{
	unsigned int minutes = ms / 60000; ms %= 60000; return(sprintf(buffer, "%02u:%02u.%03u", minutes, ms / 1000, ms % 1000));	// NAME 2 builder
}

// RateConnectionClass (vtable 0xB08754)
RateConnectionClass::RateConnectionClass(ConnectionClass *connection) :
	ForwardingConnectionClass(connection),
	In(4),
	Out(4)
{
	unsigned int now = Get_Milliseconds();
	In.Time = now;
	In.Current = 0;
	Out.Time = now;
	Out.Current = 0;
}







bool RateConnectionClass::Send_Packet(PacketClass *packet)
{
	Count(packet->Header.Size, Out);
	return(Connection->Send_Packet(packet));
}

bool RateConnectionClass::Send_Packet(VirtualPacketClass *packet)
{
	Count(packet->Get_Data_Size() + 4, Out);
	return(Connection->Send_Packet(packet));
}

VirtualPacketClass *RateConnectionClass::Receive_Packet()
{
	VirtualPacketClass *packet = ForwardingConnectionClass::Receive_Packet();  // NAME 2 builder
	if (packet == 0) {
		return(0);
	}
	Count(packet->Get_Data_Size() + 4, In);
	return(packet);
}

// bytes into this second's total, after rolling each finished second into the samples (the sample
// goes in through AverageClass's own Add: its `this` keeps VC6 from moving Current's store and the
// Time load above the Index store, as the client; Current = 0 stays after it, Time += 1000 last:
// either moved costs the order)
void RateConnectionClass::Count(int bytes, RateCounterStruct &counter)
{
	unsigned int now = Get_Milliseconds();
	while (counter.Time < now - 1000) {
		counter.Average.Add(counter.Current);
		counter.Current = 0;
		counter.Time += 1000;
	}
	counter.Current += bytes;
}

bool RateConnectionClass::Get_Stats(float *out_rate, float *in_rate, float *c, float *d, float *e, float *f, int *g)
{
	if (ForwardingConnectionClass::Get_Stats(out_rate, in_rate, c, d, e, f, g)) {
		return(true);
	}
	Count(0, Out);
	Count(0, In);
	*out_rate = (float)Out.Average.Get_Average();
	*in_rate = (float)In.Average.Get_Average();
	return(true);
}

// PacketStatsConnection (vtable 0xB08794): -PACKET_STATS; counts by the packet's printed name
void Record_Sent(const char *name, int bytes);		// 0x8255B0  // NAME 2: what it does
void Record_Received(const char *name, int bytes);	// 0x825390  // NAME 2: what it does

PacketStatsConnection::PacketStatsConnection(ConnectionClass *connection) :
	ForwardingConnectionClass(connection)
{

















































































	G_ASSERT(connection);
}

PacketStatsConnection::~PacketStatsConnection()
{
}

bool PacketStatsConnection::Send_Packet(PacketClass *packet)
{

	G_ASSERT(0);
	return(Connection->Send_Packet(packet));
}

bool PacketStatsConnection::Send_Packet(VirtualPacketClass *packet)
{
	if (packet != 0) {
		char text[0x800];
		text[0] = 0;
		packet->Get_Debug_String(text, 0x7FF);
		text[0x7FF] = 0;
		char *name = strtok(text, "{");
		Record_Sent(name, packet->Get_Data_Size() + 4);
	}
	return(Connection->Send_Packet(packet));
}

VirtualPacketClass *PacketStatsConnection::Receive_Packet()
{
	VirtualPacketClass *packet = ForwardingConnectionClass::Receive_Packet();  // NAME 2 builder
	if (packet == 0) {
		return(0);
	}
	char text[0x800];
	text[0] = 0;
	packet->Get_Debug_String(text, 0x7FF);
	text[0x7FF] = 0;
	char *name = strtok(text, "{");
	Record_Received(name, packet->Get_Data_Size() + 4);
	return(packet);
}

void Record_Received(const char *name, int bytes)
{
	if (name != 0) {
		std::string key(name);
		PacketStatsMap::iterator i = PacketStatsConnection::Packet_Stats.find(key);  // NAME 2 builder: the entry found
		if (i == PacketStatsConnection::Packet_Stats.end()) {
			PacketStatsStruct stats;
			stats.ReceivedBytes = bytes;
			stats.ReceivedCount = 1;
			PacketStatsConnection::Packet_Stats[key] = stats;
		} else {
			(*i).second.ReceivedBytes += bytes;
			(*i).second.ReceivedCount++;
		}
	}
}

void Record_Sent(const char *name, int bytes)
{
	if (name != 0) {
		std::string key(name);
		PacketStatsMap::iterator i = PacketStatsConnection::Packet_Stats.find(key);  // NAME 2 builder: the entry found
		if (i == PacketStatsConnection::Packet_Stats.end()) {
			PacketStatsStruct stats;
			stats.SentBytes = bytes;
			stats.SentCount = 1;
			PacketStatsConnection::Packet_Stats[key] = stats;
		} else {
			(*i).second.SentBytes += bytes;
			(*i).second.SentCount++;
		}
	}
}

/*
**	Reconstruction notes (dbgconn.cpp, PARTIAL; docs/kernel-map.md 4, step 8)
**
**	* The client's functions, in order: the packet log 0x823F70-0x824450 (constructor, destructors,
**	  slots +0x04 / +0x08 / +0x0C, the two Describe overloads at +0x38 / +0x34, Get_Log_Directory),
**	  the timed packet log 0x824540-0x824A20 (Format_Time last, a member: `ret 8`), the rate wrapper
**	  0x824A90-0x825050 (two RateCounterStruct, each with average.h's AverageClass of samples);
**	  the statistics wrapper's constructor (line 298), Send_Packet (line 308), Send_Packet and
**	  Receive_Packet 0x8250B0-0x825300; its counters Record_Received 0x825390 / Record_Sent 0x8255B0 (by the
**	  packet's printed name up to '{', in one SGI hash_map keyed by std::string, 0xBE9008, D87: its
**	  initializer 0x823E40 and destructor 0x823EA0, the table's instances 0x8257D0-0x826470, the
**	  string hash 0x42DB00). PacketStatsStruct's zeroing constructor is what makes the client's
**	  operator[] temporary zero-filled.
**	* The log file is opened through a static helper (Open_Log, inlined, no client copy): VC6 /Ob2
**	  auto-inlines the constructor into TimedLogConnectionClass's 0x824540 only when its own source
**	  holds no sprintf / stat calls (2026-11-21 trybatch diagnostics: a loop without calls, or the
**	  calls moved into a helper, inline; a call-only loop, straight-line sprintf + stat, 8 extra caller
**	  statements, smaller locals, while / goto loops do not), and 0x823F70 keeps its bytes.
**	* Forms: Get_Log_Directory's success leaves through a goto to the one return; Format_Time
**	  takes `ms %= 60000` after the minutes; the timed Describe adds the text's length to len
**	  before the last sprintf; the raw one reads Header.Size first.
**	* The destructors 0x8241B0 / 0x8247A0 have the same bytes (the client inlines
**	  ~ForwardingConnectionClass in both: it is inline in the client's connect.h, ours is in
**	  connect.cpp: moving it there makes dbgconn.cpp's copy take 0x8251A0's twin and costs connect's
**	  0x821E40), so they count as ambiguous either way.
*/
