// Earth & Beyond client (reconstruction): app\client\ui_petition_stuck.cpp, the petition's 'stuck' page over the
// entry window (ui_petition_entry.cpp). The client's asserts name the file; they sit on the client's lines (D25).
#include <string>
#include "ui_petition_stuck.h"
#include "client.h"
#include "..\packets\pkpetitionstuck.h"
#include "..\shared\g_assert.h"

// 0x5D7370
PetitionStuckInterface::PetitionStuckInterface(SpaceClientClass *client, int unknown0B4) :
	PetitionEntryInterface(client),
	Unknown0B4(unknown0B4)
{
}

// 0x5D73F0
PetitionStuckInterface::~PetitionStuckInterface()
{
}























// 0x5D7420
bool PetitionStuckInterface::Unknown_A0()
{
	FAIL_IF(!Get_Client()) return(false);
	std::string subject;
	std::string details;
	Get_Message(subject, details);
	(Get_Client())->Send_Packet(&PetitionPacketClass((Get_Client())->Get_Ship_ID(), Unknown0B4, subject.c_str(), details.c_str(), 0)); // NAME 3 agree qwen+sonnet: neutral (D10)
	return(true);
}

/*
**	Notes.
**	Object 0x5D7370-0x5D762F: the adjustor thunks 0x5D7610 / 0x5D7620 of the second and third tables close it;
**	PingInterface's constructor 0x5D7630 follows. ui_petition.cpp makes the page.
**	0x5D7420 is exact with the ship ID read through ClientClass::Get_Ship_ID() at the packet argument (its
**	inline spends what the dead ship_id store did; DV3 2026-12-09, D302).
**	The 2002 build agrees (0x5B33E0): with its virtual Get_Client() put back, VC6 calls _Tidy for the first string and
**	inlines it for the second (152 of the 152 left) as that body has, and only with Get_Ship_ID() as an inline
**	(inlinetrace.py, 2027-01-01).
*/
