// Earth & Beyond client (reconstruction): app\packets\pkgloballogin.cpp. Notes at the end of the file.
#include "pkgloballogin.h"
#include <stdio.h>

GlobalLoginPacketClass::GlobalLoginPacketClass(const LoginTicketInfoClass &info, bool referral_available, int total_referral_points, int spent_referral_points) :
	Ticket_Info(info),
	Referral_Available(referral_available),
	Total_Referral_Points(total_referral_points),
	Spent_Referral_Points(spent_referral_points)
{
}

GlobalLoginPacketClass::GlobalLoginPacketClass(PacketClass *raw)
{
	raw->Get_Data(&Ticket_Info.EA_Customer);
	raw->Get_Data(&Ticket_Info.EA_Ticket);
	raw->Get_Data((__int64 *)&Ticket_Info.Unknown20);
	raw->Get_Data(&Ticket_Info.Metrics_ID);
	raw->Get_Data(&Ticket_Info.Login_Key);
	raw->Get_Data(&Ticket_Info.EMail);
	raw->Get_Data(&Ticket_Info.Alias);
	raw->Get_Data(&Ticket_Info.Entitlement_Expiry);
	raw->Get_Data(&Ticket_Info.Approval_Code);
	raw->Get_Data(&Ticket_Info.Approval_Message);
	raw->Get_Data(&Ticket_Info.Create_Time);
	raw->Get_Data(&Referral_Available);
	raw->Get_Data(&Total_Referral_Points);
	raw->Get_Data(&Spent_Referral_Points);
}

GlobalLoginPacketClass::~GlobalLoginPacketClass()
{
}

PacketClass *GlobalLoginPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(118, Get_Data_Size());
	raw->Add_Data(Ticket_Info.EA_Customer);
	raw->Add_Data(Ticket_Info.EA_Ticket);
	raw->Add_Data(*(__int64 *)&Ticket_Info.Unknown20);
	raw->Add_Data(Ticket_Info.Metrics_ID);
	raw->Add_Data(Ticket_Info.Login_Key);
	raw->Add_Data(Ticket_Info.EMail);
	raw->Add_Data(Ticket_Info.Alias);
	raw->Add_Data(Ticket_Info.Entitlement_Expiry);
	raw->Add_Data(Ticket_Info.Approval_Code);
	raw->Add_Data(Ticket_Info.Approval_Message);
	raw->Add_Data(Ticket_Info.Create_Time);
	raw->Add_Data(Referral_Available);
	raw->Add_Data(Total_Referral_Points);
	raw->Add_Data(Spent_Referral_Points);
	return(raw);
}

int GlobalLoginPacketClass::Get_Data_Size()
{
	return(PacketClass::Get_Size(Ticket_Info.EA_Customer) + PacketClass::Get_Size(Ticket_Info.EA_Ticket) + sizeof(__int64) +
		PacketClass::Get_Size(Ticket_Info.Metrics_ID) + PacketClass::Get_Size(Ticket_Info.Login_Key) +
		PacketClass::Get_Size(Ticket_Info.EMail) + PacketClass::Get_Size(Ticket_Info.Alias) +
		PacketClass::Get_Size(Ticket_Info.Entitlement_Expiry) + PacketClass::Get_Size(Ticket_Info.Approval_Code) +
		PacketClass::Get_Size(Ticket_Info.Approval_Message) + sizeof(Ticket_Info.Create_Time) + sizeof(Referral_Available) +
		sizeof(Total_Referral_Points) + sizeof(Spent_Referral_Points));
}

int GlobalLoginPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s : EACustomer=%s  EATicket=%s  MetricsID=%s  LKey=%s  EMail=%s  Alias=%s  EntitlementExpiry=%s  "
		"CreateTime=%ld  ApprovalCode=%s  ApprovalMessage=%s  ReferralAvailable=%s  TotalReferralPoints=%d  SpentReferralPoints=%d",
		"Global Login", Ticket_Info.EA_Customer.c_str(), Ticket_Info.EA_Ticket.c_str(), Ticket_Info.Metrics_ID.c_str(),
		Ticket_Info.Login_Key.c_str(), Ticket_Info.EMail.c_str(), Ticket_Info.Alias.c_str(), Ticket_Info.Entitlement_Expiry.c_str(),
		Ticket_Info.Create_Time, Ticket_Info.Approval_Code.c_str(), Ticket_Info.Approval_Message.c_str(),
		Referral_Available ? "YES" : "NO", Total_Referral_Points, Spent_Referral_Points));
}


/*
**	Reconstruction notes (pkgloballogin.cpp)
**
**	* Client 0x865D60-0x866770 (each object ends with <string>'s guarded static 0xC416FC): opcode 118, written
**	  by hand (builder P9, 2026-10-27): the login ticket information (LoginTicketInfoClass, nine strings, an
**	  __int64 kept as two ints as tsk_login.cpp has it, the creation time) and the referral points.
**	  The destructor is declared (the client's 0x8662B0 stores the class's own vtable first). Process_Packet
**	  is tsk_login.cpp's (0x76B9C0).
**	* The file name is provisional (no assert names it).
*/
