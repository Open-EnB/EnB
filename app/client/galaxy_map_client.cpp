// Earth & Beyond client (reconstruction): app\client\galaxy_map_client.cpp. Notes at the end of the file.
#include "galaxy_map_client.h"
#include "sclient.h"
#include "option.h"
#include "ini.h"
#include "..\packets\pkgalaxymap.h"
#include "shared/auxdata/linearbu.h"
#include "shared/auxdata/bitset.h"
#include "..\shared\g_assert.h"
// 0x7A4830
GalaxyMapClient::GalaxyMapClient() :
	Version(0),
	RequestCount(0),
	ExploredBits(NULL),
	Size(100),
	SystemPosScale(1.0f),
	SectorPosScale(1.0f),
	GalaxyShift(0, 0),
	ShowAll(false)
{
	ShowAll = OptionManagerClass::Instance->Get_Bool("Galaxymap_Show_All");
	Load_Ini();
}
// 0x7A49A0
GalaxyMapClient::~GalaxyMapClient()
{
	OptionBoolClass *option = OptionManagerClass::Instance->Find_Bool("Galaxymap_Show_All");  // NAME 2 builder
	if (option) option->Set_Value(ShowAll);
}
// 0x7A4B10
void GalaxyMapClient::Load_Ini()
{
	INIClass ini("galaxy_map_c.ini");
	Size = ini.Get_Int("GalaxyMap", "Size", Size);
	SystemPosScale = ini.Get_Float("GalaxyMap", "SystemPosScale", SystemPosScale);
	SectorPosScale = ini.Get_Float("GalaxyMap", "SectorPosScale", SectorPosScale);
	GalaxyShift.X = ini.Get_Float("GalaxyMap", "GalaxyShiftX", GalaxyShift.X);
	GalaxyShift.Y = ini.Get_Float("GalaxyMap", "GalaxyShiftY", GalaxyShift.Y);
}
#include "..\shared\auth_product.h"









































// 0x7A4C50
void GalaxyMapClient::Unknown_7A4C50(SpaceClientClass *client, LinearBuffer &buffer)  // NAME 1 neutral
{
	FAIL_IF(!client) return;

	int channel = 0;
	buffer.Read(&channel, 4);
	char *string = buffer.Read_String();
	SystemName = string;
	delete string;
	string = buffer.Read_String();
	SectorName = string;
	delete string;
	string = buffer.Read_String();
	StarbaseName = string;
	delete string;
	Read_Data(&buffer);

	int count = MaxDataObjects;
	BitSet bits(count);
	for (int i = 0; i < count; i++) {
		if (Get_Data(i)) {
			bits.Set(i);
		}
	}

	LinearBuffer request(0x400, 0x400);
	int size = bits.NumBytes;
	request.Write(&size, 4);
	request.Write(bits.Buffer, size);
	client->Send_Packet(&GalaxyMapInitPacketClass(GALAXY_MAP_REQUEST_DATA, request, channel, ShowAll));
	Version = 1;
	RequestCount++;
}
















// 0x7A4FC0
void GalaxyMapClient::Add_System(LinearBuffer &buffer)
{
	RefCountPtr<GalaxyMapClass::SystemData> system = GalaxyMapClass::SystemData::Create();  // NAME 2 builder
	system->Read(&buffer);
	GalaxyMapClass::Add_System(system);

	G_ASSERT(Version);
	Version++;
}
// 0x7A50A0
void GalaxyMapClient::Add_Sector(LinearBuffer &buffer)
{
	RefCountPtr<GalaxyMapClass::SectorData> sector = GalaxyMapClass::SectorData::Create();	// NAME 3 agree qwen+sonnet
	sector->Read(&buffer);
	GalaxyMapClass::Add_Sector(sector);

	G_ASSERT(Version);
	Version++;
}
// 0x7A5180
void GalaxyMapClient::Add_Gate(LinearBuffer &buffer)
{
	RefCountPtr<GalaxyMapClass::GateData> gate = GalaxyMapClass::GateData::Create();  // NAME 2 builder
	gate->Read(&buffer);
	GalaxyMapClass::Add_Gate(gate);

	G_ASSERT(Version);
	Version++;
}
// 0x7A5260
void GalaxyMapClient::Remove_Data(LinearBuffer &buffer)
{
	unsigned int count = buffer.Get_Size() / sizeof(unsigned int);
	while (count--) {
		unsigned int id;
		buffer.Read(&id, sizeof(id));
		GalaxyMapClass::Remove_Data(id);
	}

	G_ASSERT(Version);
	Version++;
}

// 0x7A52F0 (the NULL-initialised data local is the client's zero in ebp; Buffer is read after new's null test)
void GalaxyMapClient::Unknown_7A52F0(LinearBuffer &buffer)
{
	char *data = NULL;
	if (ExploredBits != NULL) {
		delete ExploredBits;
		ExploredBits = NULL;
	}
	ExploredBits = new BitSet(data = buffer.Get_Buffer(), buffer.Get_Size());
	buffer.Advance(buffer.Get_Size());



	G_ASSERT(Version);
	Version++;
}

// 0x7A5400
bool GalaxyMapClient::Unknown_7A5400(const RefCountPtr<GalaxyMapClass::SectorData> &sector)  // NAME 1 neutral: the use does not say what it is
{


	FAIL_IF(!sector) return(false);
	if (ExploredBits == NULL) return(false);
	return(ExploredBits->Is_Set(sector->Get_Galaxy_Map_ID()));
}

// 0x7A5470
Vector3 GalaxyMapClient::Unknown_7A5470(const Vector3 &position)
{
	Vector3 result = position;
	result.X *= SystemPosScale; result.Y *= SystemPosScale;
	result.X += GalaxyShift.X; result.Y += GalaxyShift.Y;
	return(result);
}

// 0x7A54F0
Vector3 GalaxyMapClient::Unknown_7A54F0(const Vector3 &position)
{
	Vector3 result = position;
	result.X = result.X * SectorPosScale;
	result.Y = result.Y * SectorPosScale;
	return(result);
}

// 0x7A5540
bool GalaxyMapClient::Toggle_Show_All(SpaceClientClass *client)
{
	FAIL_IF(!client) return(ShowAll);
	ShowAll = !ShowAll;
	LinearBuffer request(0x400, 0x400);
	int channel = client->Get_Player_ID();	// NAME 1: neutral (D10)
	client->Send_Packet(&GalaxyMapInitPacketClass(GALAXY_MAP_REQUEST_SHOW_ALL, request, channel, ShowAll));
	return(ShowAll);
}

/*
**	Reconstruction notes
**
**	client.exe 0x7A4830-0x7A56ED (__FILE__ 0xB9E8A0): the constructor, the deleting destructor
**	0x7A4970, the destructor, Load_Ini, the packet handlers cpacket.cpp's GalaxyMapPacketClass::
**	Process_Packet 0x73AC60 calls (types 2-9, 11), the explored-sector test 0x7A5400, the two
**	position scalers and the PIP's Show All toggle 0x7A5540. The object also holds
**	GalaxyMapInitPacketClass's implicit destructor 0x7A4FA0 (a jmp to the base's 0x871180) and
**	RefCountPtr<System / Sector / Gate>'s destructors 0x7A5670 / 0x7A56A0 / 0x7A56D0 (the unwind
**	funclets' and galaxy_map.cpp's callers). The asserts sit on the client's lines 85-224.
**	GalaxyShift is a Vector2: with two floats the constructor's stores come out of order. The
**	channel in 0x7A5540 is a local (the inline argument swaps eax / edx). Remove_Data counts with
**	'while (count--)' over Get_Size() / sizeof (the client's shr and dec / test).
*/
