// Earth & Beyond client (reconstruction)
/*
**	PROVISIONAL file name (no assert or __FILE__ names it): the login ticket
**	(unknown_login_data.h), client 0x8C15F0-0x8C1B40, split from unknown_login_data.cpp
**	by COMDAT/object boundary (D66).
*/

#include "unknown_login_data.h"
#include "auxdata\linearbu.h"
#include <winsock.h>
#include "..\..\libs\wwonline\wlib\unknown_8b4560.h"

// 0x8C15F0
CharacterTicketClass::CharacterTicketClass(int unknown) :
	Unknown04(unknown), Unknown08(0), Unknown0C(0), Character_ID(0), Unknown18(0), Unknown1C(0),
	Unknown20(0), Unknown24(0), Unknown28(0), Unknown2C(0), Unknown44(false)
{
}

// 0x8C1690
CharacterTicketClass::CharacterTicketClass(const CharacterTicketClass &that)
{
	*this = that;
}

// 0x8C16D0
CharacterTicketClass::~CharacterTicketClass()
{
}

// 0x8C16F0
CharacterTicketClass &CharacterTicketClass::operator=(const CharacterTicketClass &that)
{
	if (this != &that) {
		Unknown04 = that.Unknown04;
		Unknown08 = that.Unknown08;
		Unknown0C = that.Unknown0C;
		Character_ID = that.Character_ID;
		Unknown18 = that.Unknown18;
		Unknown1C = that.Unknown1C;
		Unknown20 = that.Unknown20;
		Unknown24 = that.Unknown24;
		Unknown28 = that.Unknown28;
		Unknown2C = that.Unknown2C;
		Digest = that.Digest;
		Unknown44 = that.Unknown44;
	}
	return(*this);
}

// 0x8C1780
bool CharacterTicketClass::Write(LinearBuffer *buffer)
{
	int net;	// NAME 2 builder: network-order int buffer
	__int64 net64;	// NAME 2 builder: network-order __int64 buffer

	buffer->Get_Position();
	net = htonl(Unknown04);
	buffer->Write(&net, 4);
	net = htonl(Unknown08);
	buffer->Write(&net, 4);
	net = htonl(Unknown0C);
	buffer->Write(&net, 4);
	net64 = Unknown_8B4510(Character_ID);
	buffer->Write(&net64, 8);
	net = htonl(Unknown18);
	buffer->Write(&net, 4);
	net = htonl(Unknown1C);
	buffer->Write(&net, 4);
	net = htonl(Unknown20);
	buffer->Write(&net, 4);
	net = htonl(Unknown24);
	buffer->Write(&net, 4);
	net = htonl(Unknown28);
	buffer->Write(&net, 4);
	net = htonl(Unknown2C);
	buffer->Write(&net, 4);
	if (TicketDigestClass() == Digest) {
		buffer->Get_Position();
	}
	buffer->Write(&Digest, sizeof(Digest));
	return(true);
}

// 0x8C1960
bool CharacterTicketClass::Read(LinearBuffer *buffer)
{
	int net;	// NAME 2 builder: network-order int buffer

	buffer->Get_Position();
	buffer->Read(&net, 4);
	Unknown04 = ntohl(net);
	buffer->Read(&Unknown08, 4);
	Unknown08 = ntohl(Unknown08);
	buffer->Read(&net, 4);
	Unknown0C = ntohl(net);
	buffer->Read(&Character_ID, 8);
	Character_ID = Unknown_8B4560(Character_ID);
	buffer->Read(&Unknown18, 4);
	Unknown18 = ntohl(Unknown18);
	buffer->Read(&Unknown1C, 4);
	Unknown1C = ntohl(Unknown1C);
	buffer->Read(&Unknown20, 4);
	Unknown20 = ntohl(Unknown20);
	buffer->Read(&Unknown24, 4);
	Unknown24 = ntohl(Unknown24);
	buffer->Read(&Unknown28, 4);
	Unknown28 = ntohl(Unknown28);
	buffer->Read(&Unknown2C, 4);
	Unknown2C = ntohl(Unknown2C);
	buffer->Get_Position();
	TicketDigestClass zero;	// NAME 2 builder: zeroed digest for comparison
	buffer->Read(&Digest, sizeof(Digest));
	if (Digest == zero) {
		Unknown44 = true;
		return(true);
	}
	Unknown44 = false;
	return(true);
}

// 0x8C1B30
int CharacterTicketClass::Get_Encoded_Size()
{
	return(0x40);
}

/*
**	Reconstruction notes
**
**	Write's and Read's unused Get_Position calls are the client's (a debug output's argument left behind,
**	presumably).
*/
