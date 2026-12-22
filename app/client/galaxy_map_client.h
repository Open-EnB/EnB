// Earth & Beyond client (reconstruction): app\client\galaxy_map_client.h. Notes at the end of the file.
/*
**	The client's galaxy map (SpaceClientClass +0x12A0, made by SpaceClientClass::Init 0x741180): galaxy_map.h's
**	GalaxyMapClass filled from the GALAXY_MAP packets (cpacket.cpp's 0x73AC60 hands each type
**	to one of the Unknown_ functions), the player's explored sectors and the galaxy_map_c.ini
**	scales the galaxy map's renderer reads.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __GALAXY_MAP_CLIENT_H  // NAME 2 d24 [galaxy_map_client.h]: header name assumed from the client's galaxy_map_client.cpp
#define __GALAXY_MAP_CLIENT_H

#include <string>
#include "vector2.h"
#include "vector3.h"
#include "..\common\galaxy_map.h"

class SpaceClientClass;
class LinearBuffer;
class BitSet;

// vtable 0xB057E8 (the deleting destructor 0x7A4970, GalaxyMapClass::Clear), 0xCC bytes
class GalaxyMapClient : public GalaxyMapClass  // NAME 5 thunk confirmed
{
public:
	GalaxyMapClient();																// 0x7A4830
	virtual ~GalaxyMapClient();													// 0x7A49A0

	void Load_Ini();																	// 0x7A4B10  // NAME 2: reads galaxy_map_c.ini's [GalaxyMap]
	void Unknown_7A4C50(SpaceClientClass *client, LinearBuffer &buffer);				// 0x7A4C50 (type 4)  // NAME 3 agree qwen+sonnet [buffer, client 5 assert, Unknown_7A4C50 3]: what the handler passes
	void Add_System(LinearBuffer &buffer);									// 0x7A4FC0 (type 5: a system)  // NAME 5 thunk [buffer 3 agree]: the packet's data / thunk order probable, binary.md 5.11
	void Add_Sector(LinearBuffer &buffer);									// 0x7A50A0 (types 6, 7, 8, 11: a sector)  // NAME 5 thunk [buffer 3 agree]: the packet's data / thunk order probable, binary.md 5.11
	void Add_Gate(LinearBuffer &buffer);									// 0x7A5180 (type 9: a gate)  // NAME 5 thunk [buffer 3 agree]: the packet's data / thunk order probable, binary.md 5.11
	void Remove_Data(LinearBuffer &buffer);									// 0x7A5260 (type 2: ids to remove)  // NAME 5 thunk [buffer 3 agree]: the packet's data / thunk order probable, binary.md 5.11
	void Unknown_7A52F0(LinearBuffer &buffer);									// 0x7A52F0 (type 3: the explored bits)  // NAME 3 agree qwen+sonnet [buffer]: the packet's data
	bool Unknown_7A5400(const RefCountPtr<GalaxyMapClass::SectorData> &sector);			// 0x7A5400 (0x7A8B70)  // NAME 3 agree qwen+sonnet [sector]: the assert's '!sector'
	Vector3 Unknown_7A5470(const Vector3 &position);								// 0x7A5470 (0x7AAB60: SystemPosScale, GalaxyShift)  // NAME 3 agree qwen+sonnet [position]: what it scales
	Vector3 Unknown_7A54F0(const Vector3 &position);								// 0x7A54F0 (SectorPosScale)  // NAME 3 agree qwen+sonnet [position]: what it scales
	bool Toggle_Show_All(SpaceClientClass *client);												// 0x7A5540 (galaxy_map_pip.cpp's 0x5408B0: toggles ShowAll)  // NAME 3 agree qwen+sonnet [client 3 agree]; was Unknown_7A5540: the assert's '!client'

	int Version;																		// +0x78
	int RequestCount;																		// +0x7C (0x7A4C50 counts its requests)	// NAME 3 agree qwen+sonnet; was Unknown7C
	BitSet *ExploredBits;																// +0x80 (0x7A52F0's bits; 0x7A5400 tests a sector's GalaxyMapID)	// NAME 3 agree qwen+sonnet; was Unknown80
	int Size;																			// +0x84 (100)  // NAME 2: the ini's 'Size'
	float SystemPosScale;																// +0x88 (1.0f)  // NAME 2: the ini's
	float SectorPosScale;																// +0x8C (1.0f)  // NAME 2: the ini's
	Vector2 GalaxyShift;																				// +0x90 (the constructor's inline Vector2(0, 0): float members leave its stores out of order)  // NAME 2: the ini's GalaxyShiftX / GalaxyShiftY
	bool ShowAll;																		// +0x98  // NAME 3 agree qwen+sonnet: the option 'Galaxymap_Show_All'
	std::string SystemName;																// +0x9C (0x7A4C50 reads it; ui_starmap.cpp's system label)  // NAME 2 builder: what ui_starmap.cpp shows it as (its stand-in's name); was Unknown9C
	std::string SectorName;																// +0xAC (0x7A4C50 reads it; ui_starmap.cpp's sector label)  // NAME 2 builder: what ui_starmap.cpp shows it as (its stand-in's name); was UnknownAC
	std::string StarbaseName;																// +0xBC (0x7A4C50 reads it; ui_starmap.cpp's starbase label)  // NAME 2 builder: what ui_starmap.cpp shows it as (its stand-in's name); was UnknownBC
};

#endif

/*
**	Reconstruction notes
**
**	The layout from the constructor 0x7A4830 (GalaxyMapClass's 0x835DD0, then +0x78..+0xC8, then its
**	vtable) and the destructor 0x7A49A0 (writes ShowAll back to the option, frees the three strings,
**	then GalaxyMapClass's 0x836240; Unknown80 isn't freed). The client's header name isn't known.
*/
