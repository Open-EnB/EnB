// Earth & Beyond client (reconstruction): app\common\galaxy_map.h. Notes at the end of the file.
/*
**	The galaxy map's data objects (systems, sectors, gates, starbases), reference counted and
**	written to / read from a LinearBuffer, and the map holding them (AllData and the Systems /
**	Sectors / Gates / Starbases hash maps of galaxy_map.cpp's asserts). Each data class has a
**	Create factory and a Set; galaxy_map_client.cpp (0x7A4830-0x7A5260) builds and fills the map.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __GALAXY_MAP_H
#define __GALAXY_MAP_H

#include <string>
#include <vector>
#include <hash_map.h>
#include "vector3.h"
#include "..\..\wwlib\refcount.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\shared\g_assert.h"
#include "..\shared\auxdata\linearbu.h"

class LinearBuffer;





// The galaxy map's message types, GalaxyMapPacketClass's Type on the wire: 0 and 1 in a request (GalaxyMapClient's
// 0x7A4C50 and 0x7A5540), 2..9 and 11 in the server's answer (GalaxyMapPacketClass::Process_Packet's switch
// 0x73AC60). A data object is sent under its own Get_Type: the system's 5, the gate's 9, the starbase's 10; a
// sector's is its Type, which picks its model (GalaxyMapRenderSectorClass's constructor's switch). One numbering at
// all of these sites; the names are ours. Each value says what its message carries or asks for
enum GalaxyMapMessageType	// NAME 2 builder: what it holds
{
	GALAXY_MAP_REQUEST_DATA = 0,	// the objects the client has, as bits: asks for the others  // NAME 2 builder: what 0x7A4C50 sends
	GALAXY_MAP_REQUEST_SHOW_ALL,	// Show All switched (Toggle_Show_All 0x7A5540)  // NAME 2 builder: what sends it
	GALAXY_MAP_REMOVE_DATA,			// the ids to remove  // NAME 2 builder: its handler Remove_Data
	GALAXY_MAP_EXPLORED,			// the explored sectors' bits (0x7A52F0)  // NAME 2 builder: what it carries
	GALAXY_MAP_LOCATION,			// the player's system, sector and starbase names, the map's size (0x7A4C50)  // NAME 2 builder: what it carries
	GALAXY_MAP_SYSTEM,				// NAME 2 builder: the system's Get_Type
	GALAXY_MAP_SECTOR,				// a sector in space ("sm_sector")  // NAME 2 builder: what it draws
	GALAXY_MAP_PLANET,				// a planet ("sm_planet"; Net-7's GalaxyMap.dat: Jagerstadt, Porvenir Mons)  // NAME 2 builder: what carries it; the client's sector type name 'SectorPlanet'
	GALAXY_MAP_GAS_GIANT,			// a gas giant ("sm_planet"; GalaxyMap.dat: Ishuan Gas Giant)  // NAME 2 builder: as GALAXY_MAP_PLANET ('SectorGasGiant')
	GALAXY_MAP_GATE,				// NAME 2 builder: the gate's Get_Type
	GALAXY_MAP_STARBASE,			// (the client has no handler for it)  // NAME 2 builder: the starbase's Get_Type
	GALAXY_MAP_SECTOR_11			// drawn as a sector in space; none in GalaxyMap.dat  // NAME 1 neutral: what tells it from 6 not found
};































































// The map (vtable 0xB08B38: the deleting destructor 0x835FA0, Clear 0x836740; 0x78 bytes)
class GalaxyMapClass	// NAME 2: holds AllData and the Systems / Sectors / Gates / Starbases of galaxy_map.cpp's asserts
{
public:
	class BaseData;		// NAME 5 thunk confirmed; was GalaxyMapDataClass
	class SystemData;	// NAME 5 thunk confirmed; was GalaxyMapSystemClass
	class SectorData;	// NAME 5 thunk confirmed; was GalaxyMapSectorClass
	class GateData;		// NAME 5 thunk confirmed; was GalaxyMapGateClass
	class StarbaseData;	// NAME 5 thunk confirmed; was GalaxyMapStarbaseClass

	GalaxyMapClass();																// 0x835DD0 (galaxy_map_client.cpp's 0x7A4830)
	virtual ~GalaxyMapClass();														// 0x836240 (calls Clear: the client inlines it)  // NAME 5 thunk confirmed
	virtual void Clear();															// +0x04 0x836740  // NAME 1: empties AllData and the four maps

	void Write(LinearBuffer *buffer);											// 0x836590  // NAME 2 builder [buffer 2]: LinearBuffer::Write of MaxDataObjects, as the data's Write
	void Read_Data(LinearBuffer *buffer);											// 0x8365C0 (galaxy_map_client.cpp's 0x7A4C50)  // NAME 5 thunk probable [buffer 1] ; was Read

	void Add_System(const RefCountPtr<SystemData> &system);				// 0x836F30 (galaxy_map_client.cpp's 0x7A4FC0)  // NAME 3 agree qwen+sonnet [system 2]: FAIL_IF 'Systems.find(system->Get_Hash_ID()) != Systems.end()'
	void Add_Sector(const RefCountPtr<SectorData> &sector);				// 0x837190  // NAME 3 agree qwen+sonnet [sector 2]: FAIL_IF 'Sectors.find(sector->Get_Hash_ID()) != Sectors.end()'
	void Add_Gate(const RefCountPtr<GateData> &gate);						// 0x8373F0  // NAME 3 agree qwen+sonnet [gate 2]: FAIL_IF 'Gates.find(gate->Get_Hash_ID()) != Gates.end()'
	void Add_Starbase(const RefCountPtr<StarbaseData> &starbase);			// 0x837650  // NAME 3 agree qwen+sonnet [starbase 2]: FAIL_IF 'Starbases.find(starbase->Get_Hash_ID()) != Starbases.end()'
	void Remove_Data(unsigned int id);											// 0x836B70 (galaxy_map_client.cpp's 0x7A5260)  // NAME 2 builder [id 2]: FAIL_IF 'id >= AllData.size()', then the four maps' erase
private:	void Add_Data(const RefCountPtr<BaseData> &data);						// 0x836960  // NAME 5 thunk confirmed [data 2]: private by its slot; Add_System's first call, before Systems[]

public:	const RefCountPtr<BaseData> &Get_Data(unsigned int id) const;				// 0x8378B0 (galaxy_map_client.cpp's 0x7A4C50)  // NAME 5 thunk confirmed [id 2]: const by its slot; returns AllData[id]
	const RefCountPtr<SystemData> &Get_System(unsigned int hash_id) const;				// 0x837970  // NAME 5 thunk confirmed [hash_id 2]: unsigned and const by the three slots; Systems.find
	const RefCountPtr<SectorData> &Get_Sector(unsigned int hash_id) const;				// 0x837A50  // NAME 5 thunk confirmed [hash_id 2]: unsigned and const by the three slots; Sectors.find
	const RefCountPtr<StarbaseData> &Get_Starbase(unsigned int hash_id) const;			// 0x837B30  // NAME 5 thunk confirmed [hash_id 2]: unsigned and const by the three slots; Starbases.find

	std::vector<RefCountPtr<BaseData> > AllData;							// +0x04  // NAME 5 assert: galaxy_map.cpp l.106
	std::hash_map<unsigned int, RefCountPtr<SystemData> > Systems;					// +0x14  // NAME 2 builder: the asserts'
	std::hash_map<unsigned int, RefCountPtr<SectorData> > Sectors;					// +0x2C  // NAME 2 builder: the asserts'
	std::hash_map<unsigned int, RefCountPtr<GateData> > Gates;						// +0x44  // NAME 2 builder: the asserts'
	std::hash_map<unsigned int, RefCountPtr<StarbaseData> > Starbases;				// +0x5C  // NAME 2 builder: the asserts'
	int MaxDataObjects;																// +0x74  // NAME 5 assert: galaxy_map.cpp l.98
};


// The base of the map's data objects (vtable 0xB08B74; destructor 0x837D50, deleting 0x837E70)
class GalaxyMapClass::BaseData : public RefCountClass	// NAME 5 thunk confirmed; was GalaxyMapDataClass: 11 slots at once out of 152,000 names tried; the map's 'AllData' holds them
{
public:
	enum { NOT_IN_GALAXY_MAP = -1 };	// NAME 2 builder: the asserts' 'GalaxyMapID != NOT_IN_GALAXY_MAP'

	BaseData() : GalaxyMapID(NOT_IN_GALAXY_MAP) {}	// (inline: 0x837C70)  // NAME 5 thunk confirmed
	virtual ~BaseData()  // NAME 5 thunk confirmed
	{
		G_ASSERT(!Is_In_Galaxy_Map());
	}
	virtual int Get_Type() { return(-1); }										// +0x08 0x837DD0  // NAME 1: what it returns (the system's 5)
	virtual void Read(LinearBuffer *buffer);								// +0x0C 0x837C10  // NAME 2 [Read, buffer]: LinearBuffer::Read of GalaxyMapID
	virtual void Write(LinearBuffer *buffer);								// +0x10 0x837C40  // NAME 2 [Write, buffer]: LinearBuffer::Write of GalaxyMapID
	virtual GalaxyMapClass::SystemData *As_System() { return(NULL); }				// +0x14 0x837DF0 (the system's 0x837EE0 returns this)  // NAME 2: the system's override
	virtual GalaxyMapClass::SectorData *As_Sector() { return(NULL); }				// +0x18 0x837E10  // NAME 2: Remove_Data 0x836B70 calls the sector's Get_Hash_ID through it (Sectors)
	virtual GalaxyMapClass::GateData *As_Gate() { return(NULL); }					// +0x1C 0x837E30  // NAME 2: Remove_Data's Gates branch
	virtual GalaxyMapClass::StarbaseData *As_Starbase() { return(NULL); }			// +0x20 0x837E50  // NAME 2: Remove_Data's Starbases branch
	virtual unsigned int Get_Hash_ID() const = 0;												// +0x24 _purecall  // NAME 5 assert: galaxy_map.cpp's 'Systems.find(system->Get_Hash_ID())'; unsigned and const by the thunk order (0x838CD0, 0x838A20)

	bool Is_In_Galaxy_Map() { return(GalaxyMapID != NOT_IN_GALAXY_MAP); }	// NAME 2 builder: the destructor's G_ASSERT

	int GalaxyMapID;															// +0x08  // NAME 2 builder: the asserts'

	int Get_Galaxy_Map_ID() { return(GalaxyMapID); }	// inline: 0x7A5400 reads the sector's id through it (eax, the client's; a direct read takes edx)  // NAME 2 builder: what it returns



	void Set_Galaxy_Map_ID(int id) { G_ASSERT(GalaxyMapID == NOT_IN_GALAXY_MAP); GalaxyMapID = id; }	// NAME 2: the assert's (line 180; Add_Data 0x836960)




	void Remove_From_Galaxy_Map() { G_ASSERT(GalaxyMapID != NOT_IN_GALAXY_MAP); GalaxyMapID = NOT_IN_GALAXY_MAP; }	// NAME 2 builder: the assert's (line 185; Remove_Data, the map's destructor)
};

// A system (vtable 0xB08B44, 0x40 bytes; destructor 0x837F80, deleting 0x837F50)
class GalaxyMapClass::SystemData : public GalaxyMapClass::BaseData	// NAME 5 thunk confirmed; was GalaxyMapSystemClass: 0x7A4FC0 hands it to the map's Add_System 0x836F30 (FAIL_IF '!system')
{
public:
	// Where the system's name stands beside its quad: GalaxyMapSystemRObj's two switches (0x7B2B30 justifies, 0x7B3770 offsets)
	enum NamePlacementType {	// NAME 2 builder: what it holds
		NAME_LEFT = 0,			// at min X, centred  // NAME 2 builder: 0x7B3770's offset
		NAME_RIGHT,				// at max X, centred  // NAME 2 builder: as NAME_LEFT
		NAME_ABOVE,				// at max Y, centred  // NAME 2 builder: as NAME_LEFT
		NAME_BELOW				// at min Y, centred (the constructor's)  // NAME 2 builder: as NAME_LEFT
	};

private:	SystemData();	// 0x837F00  // NAME 2: galaxy_map
	virtual ~SystemData();	// (private by its slot, as the constructor) 0x837F80  // NAME 2: galaxy_map
public:	virtual int Get_Type();										// +0x08 0x837EC0  // NAME 1: the base's
	virtual void Read(LinearBuffer *buffer);								// +0x0C 0x8381B0
	virtual void Write(LinearBuffer *buffer);								// +0x10 0x838320
	virtual GalaxyMapClass::SystemData *As_System();				// +0x14 0x837EE0  // NAME 2: what it returns
	virtual unsigned int Get_Hash_ID() const;								// +0x24 0x837EA0  // NAME 2: what it returns
	int Get_Name_Placement() { return(NamePlacement); }									// inline: GalaxyMapSystemRObj's constructor 0x7B2B30 reads it (the client's eax)  // NAME 2 builder: what it returns; was Get_Unknown3C

	void Set(int hash_id, const std::string &name, const Vector3 &color, const Vector3 &position, float scale, int name_placement);	// 0x838050 (no caller)  // NAME 1 [Set, hash_id, name, color, position, scale, name_placement]: stores the members Read carries
	static RefCountPtr<GalaxyMapClass::SystemData> Create();						// 0x837C70 (galaxy_map_client.cpp's 0x7A4FC0)  // NAME 2: what it does

	int HashID;																	// +0x0C  // NAME 2: Get_Hash_ID's
	std::string Name;															// +0x10  // NAME 1 [Name]: a string on the wire (Read_String)
	Vector3 Color;															// +0x20	// NAME 3 agree qwen+sonnet; was Unknown20
	Vector3 Position;															// +0x2C	// NAME 3 agree qwen+sonnet; was Unknown2C
	float Scale;															// +0x38 (1.0f)	// NAME 3 agree qwen+sonnet; was Unknown38
	int NamePlacement;															// +0x3C (NAME_BELOW)  // NAME 2 builder: GalaxyMapSystemRObj's Placement; was Unknown3C
};

// A sector (vtable 0xB08BA4, 0x34 bytes; destructor 0x838520, deleting 0x8384F0)
class GalaxyMapClass::SectorData : public GalaxyMapClass::BaseData	// NAME 5 thunk confirmed; was GalaxyMapSectorClass: galaxy_map.cpp's 'Sectors.find(sector->Get_Hash_ID())'
{
public:
private:	SectorData();	// 0x8384A0  // NAME 2: galaxy_map
	virtual ~SectorData();	// (private by its slot, as the constructor) 0x838520  // NAME 2: galaxy_map
public:	virtual int Get_Type();								// +0x08 0x838480  // NAME 1: the base's
	virtual void Read(LinearBuffer *buffer);								// +0x0C 0x838780
	virtual void Write(LinearBuffer *buffer);								// +0x10 0x8388E0
	virtual GalaxyMapClass::SectorData *As_Sector();				// +0x18 0x838440  // NAME 2: what it returns
	virtual unsigned int Get_Hash_ID() const;								// +0x24 0x838460  // NAME 2: what it returns
	int Get_System_ID() { return(SystemID); }									// inline: 0x7AB6D0 finds the sector's system by it (the find's key copy is the client's only with the accessor)  // NAME 2 builder: the key into the render map's systems
	void Set(int hash_id, int system_id, const std::string &name, int type, const Vector3 &position, int unused);	// 0x8385F0 (no caller; ret 0x18: a sixth argument it never reads)  // NAME 1 [Set, hash_id, system_id, name, type, position, unused]: as the system's
	static RefCountPtr<GalaxyMapClass::SectorData> Create();						// 0x8383B0 (galaxy_map_client.cpp's 0x7A50A0)  // NAME 2: as the system's

	int HashID;																	// +0x0C (-1)  // NAME 2: Get_Hash_ID's
	int SystemID;																// +0x10 (-1)  // NAME 2 builder: Get_System_ID's; was Unknown10
	std::string Name;															// +0x14  // NAME 1 [Name]: a string on the wire, as the system's
	int Type;																	// +0x24 (-1; Get_Type returns it): a GalaxyMapMessageType  // NAME 2 builder: Get_Type's; was Unknown24
	Vector3 Position;															// +0x28: in its system (Update_Position 0x7AB8B0 adds the system's)  // NAME 2 builder: what it holds; was NextUpdateTime
};

// A gate (vtable 0xB08BD4, 0x18 bytes; destructor 0x838AD0 (implicit), deleting 0x838AA0)
class GalaxyMapClass::GateData : public GalaxyMapClass::BaseData	// NAME 5 thunk confirmed; was GalaxyMapGateClass: galaxy_map.cpp's 'Gates.find(gate->Get_Hash_ID())'
{
public:
private:	GateData();														// 0x838A60 (galaxy_map.cpp; Create 0x838970 inlines it)  // NAME 5 thunk confirmed
public:	virtual int Get_Type();										// +0x08 0x838A40  // NAME 1: the base's
	virtual void Read(LinearBuffer *buffer);								// +0x0C 0x838B80
	virtual void Write(LinearBuffer *buffer);								// +0x10 0x838BD0
	virtual GalaxyMapClass::GateData *As_Gate();					// +0x1C 0x838A00  // NAME 2: what it returns
	virtual unsigned int Get_Hash_ID() const;							// +0x24 0x838A20 (the map id: a gate has no hash id of its own)  // NAME 2: what it returns

	int Get_From_Sector_ID() { return(FromSectorID); }							// inline: Link_Sectors finds the two sectors by them, as Attach_To_System the system by Get_System_ID  // NAME 2 builder: the key of the gate's From
	int Get_To_Sector_ID() { return(ToSectorID); }								// inline, as Get_From_Sector_ID  // NAME 2 builder: the key of the gate's To
	void Set(int from_sector_id, int to_sector_id, int unknown14);				// 0x838B50 (no caller)  // NAME 1 [Set, from_sector_id, to_sector_id, unknown14]: as the system's
	static RefCountPtr<GalaxyMapClass::GateData> Create();							// 0x838970  // NAME 2: as the system's

	int FromSectorID;															// +0x0C (0)  // NAME 2 builder: Link_Sectors finds From by it; was Unknown0C
	int ToSectorID;																// +0x10 (0)  // NAME 2 builder: Link_Sectors finds To by it; was Unknown10
	int Unknown14;																// +0x14 (Unknown_AECC44[0], 0xAECC44: the constructor and Read set it, Write doesn't carry it)  // NAME 1 neutral: a design id, its meaning not shown
};

// A starbase (vtable 0xB08C04, 0x28 bytes; destructor 0x838D80, deleting 0x838D50)
class GalaxyMapClass::StarbaseData : public GalaxyMapClass::BaseData	// NAME 5 thunk confirmed; was GalaxyMapStarbaseClass: galaxy_map.cpp's 'starbase_it == Starbases.end()'
{
public:
private:	StarbaseData();	// 0x838D10  // NAME 2: galaxy_map
	virtual ~StarbaseData();	// (private by its slot, as the constructor) 0x838D80  // NAME 2: galaxy_map
public:	virtual int Get_Type();										// +0x08 0x838CF0  // NAME 1: the base's
	virtual void Read(LinearBuffer *buffer);								// +0x0C 0x838F80
	virtual void Write(LinearBuffer *buffer);								// +0x10 0x8390C0
	virtual GalaxyMapClass::StarbaseData *As_Starbase();			// +0x20 0x838CB0  // NAME 2: what it returns
	virtual unsigned int Get_Hash_ID() const;								// +0x24 0x838CD0  // NAME 2: what it returns

	void Set(int hash_id, int unknown10, const char *name, int unknown24);		// 0x838E50 (no caller)  // NAME 1 [Set, hash_id, name]: as the system's
	static RefCountPtr<GalaxyMapClass::StarbaseData> Create();						// 0x838C20  // NAME 2: as the system's

	int HashID;																	// +0x0C (not initialised)  // NAME 2: Get_Hash_ID's
	int Unknown10;																// +0x10 (0)
	std::string Name;															// +0x14  // NAME 1 [Name]: a string on the wire, as the system's
	int Unknown24;																// +0x24 (not initialised)
};
































// The map's Systems in turn (galaxy_map.cpp 0x839140-0x839310; 0x10 bytes)
class GalaxyMapSystemIteratorClass	// NAME 3 agree qwen+sonnet: an iterator over GalaxyMapClass's Systems
{
public:
	GalaxyMapSystemIteratorClass(GalaxyMapClass *map);											// 0x839140  // NAME 3 agree qwen+sonnet [map 1 neutral]: what it walks
	bool Next();																		// 0x839220 (false at the end)  // NAME 2: what it does
	void First();																		// 0x839310 (no caller)  // NAME 2: what it does
	void Reset() { It = Map->Systems.begin(); if (It == Map->Systems.end()) { Current = NULL; } else { Current = (*It).second; } }	// (the constructor's: inline, it calls begin out of line)  // NAME 2: what it does
	const RefCountPtr<GalaxyMapClass::SystemData> &Get_Current() const { return(Current); }	// NAME 2 builder: iterator's current item accessor
	GalaxyMapClass *Map;																// +0x00  // NAME 2: what it walks
	std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::SystemData> >::const_iterator It;				// +0x04  // NAME 1: the position
	RefCountPtr<GalaxyMapClass::SystemData> Current;										// +0x0C  // NAME 1: the entry at It, NULL at the end
};

// The map's Sectors in turn (galaxy_map.cpp 0x8393D0-0x8395A0; 0x10 bytes)
class GalaxyMapSectorIteratorClass	// NAME 3 agree qwen+sonnet: an iterator over GalaxyMapClass's Sectors
{
public:
	GalaxyMapSectorIteratorClass(GalaxyMapClass *map);											// 0x8393D0  // NAME 3 agree qwen+sonnet [map 1 neutral]: what it walks
	bool Next();																		// 0x8394B0 (false at the end)  // NAME 2: what it does
	void First();																		// 0x8395A0 (no caller)  // NAME 2: what it does
	void Reset() { It = Map->Sectors.begin(); if (It == Map->Sectors.end()) { Current = NULL; } else { Current = (*It).second; } }	// (the constructor's: inline, it calls begin out of line)  // NAME 2: what it does
	const RefCountPtr<GalaxyMapClass::SectorData> &Get_Current() const { return(Current); }	// NAME 2 builder: iterator's current item accessor
	GalaxyMapClass *Map;																// +0x00  // NAME 2: what it walks
	std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::SectorData> >::const_iterator It;				// +0x04  // NAME 1: the position
	RefCountPtr<GalaxyMapClass::SectorData> Current;										// +0x0C  // NAME 1: the entry at It, NULL at the end
};

// The map's Gates in turn (galaxy_map.cpp 0x839660-0x839830; 0x10 bytes)
class GalaxyMapGateIteratorClass	// NAME 3 agree qwen+sonnet: an iterator over GalaxyMapClass's Gates
{
public:
	GalaxyMapGateIteratorClass(GalaxyMapClass *map);											// 0x839660  // NAME 3 agree qwen+sonnet [map 1 neutral]: what it walks
	bool Next();																		// 0x839740 (false at the end)  // NAME 2: what it does
	void First();																		// 0x839830 (no caller)  // NAME 2: what it does
	void Reset() { It = Map->Gates.begin(); if (It == Map->Gates.end()) { Current = NULL; } else { Current = (*It).second; } }	// (the constructor's: inline, it calls begin out of line)  // NAME 2: what it does
	const RefCountPtr<GalaxyMapClass::GateData> &Get_Current() const { return(Current); }	// NAME 2 builder: iterator's current item accessor
	GalaxyMapClass *Map;																// +0x00  // NAME 2: what it walks
	std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::GateData> >::const_iterator It;				// +0x04  // NAME 1: the position
	RefCountPtr<GalaxyMapClass::GateData> Current;										// +0x0C  // NAME 1: the entry at It, NULL at the end
};

// The map's Starbases in turn (galaxy_map.cpp 0x8398F0-0x839AC0; 0x10 bytes)
class GalaxyMapStarbaseIteratorClass	// NAME 3 agree qwen+sonnet: an iterator over GalaxyMapClass's Starbases
{
public:
	GalaxyMapStarbaseIteratorClass(GalaxyMapClass *map);											// 0x8398F0  // NAME 3 agree qwen+sonnet [map 1 neutral]: what it walks
	bool Next();																		// 0x8399D0 (false at the end)  // NAME 2: what it does
	void First();																		// 0x839AC0 (no caller)  // NAME 2: what it does
	void Reset() { It = Map->Starbases.begin(); if (It == Map->Starbases.end()) { Current = NULL; } else { Current = (*It).second; } }	// (the constructor's: inline, it calls begin out of line)  // NAME 2: what it does

	GalaxyMapClass *Map;																// +0x00  // NAME 2: what it walks
	std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::StarbaseData> >::const_iterator It;				// +0x04  // NAME 1: the position
	RefCountPtr<GalaxyMapClass::StarbaseData> Current;										// +0x0C  // NAME 1: the entry at It, NULL at the end
};

#endif

/*
**	Reconstruction notes
**
**	client.exe: the base's destructor 0x837D50 asserts '!Is_In_Galaxy_Map()' on galaxy_map.h's line 161
**	(0xA1), the system's 0x837F80 inlines it. The base's vtable 0xB08B74: Delete_This, the deleting
**	destructor, Get_Type (-1), Read / Write (GalaxyMapID only; galaxy_map.cpp's 0x837C10 / 0x837C40),
**	four slots returning NULL (the system overrides the first with 'return this') and _purecall
**	(Get_Hash_ID). The system's Read / Write 0x8381B0 / 0x838320 (galaxy_map.cpp's, after Set)
**	carry GalaxyMapID, HashID, the string, two 12-byte members and two 4-byte ones; Read deletes the
**	Read_String buffer with scalar delete (operator delete, as the client). The system's destructor
**	0x837F80 stores its own vtable first: declared, not implicit; so do the sector's and the
**	starbase's (0x838520 / 0x838D80); the gate's 0x838AD0 doesn't (implicit). Each class's
**	constructor, Set, Read and Write are galaxy_map.cpp's (GM1); its other virtuals are inline here.
**
**	The map (TK16, GM1): its layout from the lookups 0x8378B0-0x837B30, its constructor 0x835DD0 and
**	Add_Data 0x836960 (vtable 0xB08B38 at +0x00; AllData's vector at +0x04; four SGI hash_maps of 0x18
**	bytes, bucket vectors' _First at +0x1C / +0x34 / +0x4C / +0x64, in the asserts' order;
**	MaxDataObjects at +0x74, zeroed by the constructor). Set_Galaxy_Map_ID (line 180) and
**	Remove_From_Galaxy_Map (line 185) are the data object's inlines that Add_Data, Remove_Data and
**	Clear expand. The class sits before the data objects, as in the client's header: they are nested
**	in it (GalaxyMapClass::SystemData ...).
*/
