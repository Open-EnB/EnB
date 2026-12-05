// Earth & Beyond client (reconstruction): app\packets\pkspline.cpp. Notes at the end of the file.
#include "pkspline.h"
#include "..\shared\spln_db.h"
#include <stdio.h>

SplinePacketClass::SplinePacketClass(int count, SplineEntryClass **entries)
{
	Blocksize = SplineDatabaseClass::Get_Size(count, entries);
	Block = new char[Blocksize];
	SplineDatabaseClass::Pack(count, entries, Block);
}

SplinePacketClass::SplinePacketClass(PacketClass *raw)
{
	raw->Get_Data(&Blocksize, sizeof(Blocksize));
	Block = new char[Blocksize];
	raw->Get_Data(Block, Blocksize);
}

SplinePacketClass::~SplinePacketClass()
{
	delete [] Block;
}

PacketClass *SplinePacketClass::Encode()
{
	PacketClass *raw = new PacketClass(56, Get_Data_Size());
	raw->Add_Data(&Blocksize, sizeof(Blocksize));
	raw->Add_Data(Block, Blocksize);
	return(raw);
}

int SplinePacketClass::Get_Data_Size()
{
	return(Blocksize + sizeof(Blocksize));
}

int SplinePacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s {Blocksize=%d}", "Spline", Blocksize));
}


/*
**	Reconstruction notes (pkspline.cpp)
**
**	* Client 0x8A57A0-0x8A5A80 (0x8A5770 is the previous object's guarded static, 0xC416FC; this one's is 0x8A5A80):
**	  opcode 56, written by hand (builder P4, 2026-10-27). The value constructor comes first.
**	* The file name is provisional (no assert names it).
*/
