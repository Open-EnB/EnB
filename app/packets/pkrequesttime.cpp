// Earth & Beyond client (reconstruction): app\packets\pkrequesttime.cpp. Notes at the end of the file.
#include "pkrequesttime.h"
#include "..\shared\auxdata\unknown_root_time.h"	// Get_Milliseconds, the aux-data clock 0x4A3B40; PLACEMENT: provisional (D137): the clock alone, not auxdata.h; the client's header for it is not shown
#include <stdio.h>

RequestTimePacketClass::RequestTimePacketClass()
{
	TimeReceived = 0;
	TimeSent = 0;
}

RequestTimePacketClass::RequestTimePacketClass(PacketClass *raw)
{
	raw->Get_Data(&TimeSent, sizeof(TimeSent));
	TimeReceived = Get_Milliseconds();
}

PacketClass *RequestTimePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(68, Get_Data_Size());
	TimeSent = Get_Milliseconds();
	raw->Add_Data(&TimeSent, sizeof(TimeSent));
	return(raw);
}

int RequestTimePacketClass::Get_Data_Size()
{
	return(sizeof(TimeSent));
}

int RequestTimePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {TimeSent=%u TimeReceived=%u}", "Request_Time", TimeSent, TimeReceived));
}

SetClientTimePacketClass::SetClientTimePacketClass(unsigned int client_sent, unsigned int server_received) :
	ClientSent(client_sent),
	ServerReceived(server_received),
	ServerSent(0),
	ClientReceived(0)
{
}

SetClientTimePacketClass::SetClientTimePacketClass(PacketClass *raw)
{
	raw->Get_Data(&ClientSent, sizeof(ClientSent));
	raw->Get_Data(&ServerReceived, sizeof(ServerReceived));
	raw->Get_Data(&ServerSent, sizeof(ServerSent));
	ClientReceived = Get_Milliseconds();
}

PacketClass *SetClientTimePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(52, Get_Data_Size());
	raw->Add_Data(&ClientSent, sizeof(ClientSent));
	raw->Add_Data(&ServerReceived, sizeof(ServerReceived));
	ServerSent = Get_Milliseconds();
	raw->Add_Data(&ServerSent, sizeof(ServerSent));
	return(raw);
}

int SetClientTimePacketClass::Get_Data_Size()
{
	return(sizeof(ClientSent) + sizeof(ServerReceived) + sizeof(ServerSent));
}

int SetClientTimePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {ClientSent=%u ServerReceived=%u ServerSent=%u ClientReceived=%u}", "Set_Client_Time",
		ClientSent, ServerReceived, ServerSent, ClientReceived));
}


/*
**	Reconstruction notes (pkrequesttime.cpp)
**
**	* Client 0x8AAD50-0x8AB27F (the object ends with the guarded static every <string> includer has,
**	  0xC416FC, atexit 0x42B320). MessageCount by hand (builder P4, 2026-10-26). REQUEST_TIME's destructor
**	  (0x733550) is a copy from an earlier object (COMDAT); CLIENT_SET_TIME's is this object's (0x8AB040).
**	* Both Builds stamp a field with the aux-data clock (Get_Milliseconds 0x4A3B40), so a rebuilt
**	  Build can't give the received message back: udpreplay.py compares opcodes 52 and 68 with that
**	  field masked.
**	* The file name is provisional (no assert names it).
*/
