// Earth & Beyond client (reconstruction): app\packets\pkmessagechatstream.cpp. Notes at the end of the file.
#include "pkmessagechatstream.h"
#include <stdio.h>

MessageChatstreamPacketClass::MessageChatstreamPacketClass(unsigned char color, char *chat_string, short chatsize, int ship_id) :
	ShipID(ship_id),
	Color(color),
	Owned(false)
{
	Chatsize = chatsize;
	ChatString = chat_string;
}

MessageChatstreamPacketClass::MessageChatstreamPacketClass(PacketClass *raw) :
	Owned(true)
{
	raw->Get_Data(&Chatsize, sizeof(Chatsize));
	raw->Get_Data(&Color, sizeof(Color));
	raw->Get_Data(&ShipID, sizeof(ShipID));
	ChatString = new char[Chatsize];
	raw->Get_Data(ChatString, Chatsize);
}

MessageChatstreamPacketClass::~MessageChatstreamPacketClass()
{
	if (Owned && ChatString != 0) {
		delete [] ChatString;
	}
}

PacketClass *MessageChatstreamPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(95, Get_Data_Size());
	raw->Add_Data(&Chatsize, sizeof(Chatsize));
	raw->Add_Data(&Color, sizeof(Color));
	raw->Add_Data(&ShipID, sizeof(ShipID));
	raw->Add_Data(ChatString, Chatsize);
	return(raw);
}

int MessageChatstreamPacketClass::Get_Data_Size()
{
	return(sizeof(Chatsize) + sizeof(Color) + sizeof(ShipID) + Chatsize);
}

int MessageChatstreamPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	ChatEditStream stream(ChatString, Chatsize);  // NAME 2 builder
	char text[512] = "";
	stream.Get_Text(text);
	return(sprintf(buffer, "%s {Chatsize=%hd ChatString=%s ShipID=%d Color=%d}", "Message_String", Chatsize, text, ShipID, Color));
}

/*
**	Reconstruction notes (pkmessagechatstream.cpp)
**
**	* Client 0x89D310-0x89D740 (the object ends with the guarded static every <string> includer has,
**	  0xC416FC): opcode 95, written by hand (builder P5, 2026-10-27), the value constructor first; the
**	  shape of MessageStringPacketClass's (opcode 29) with a ShipID. Print decodes the stream through
**	  the chat-stream class 0x4C4360 (not rebuilt; udpreplay's stubs give it).
**	* The file name is provisional (no assert names it).
*/
