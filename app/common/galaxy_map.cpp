// Earth & Beyond client (reconstruction): app\common\galaxy_map.cpp. Notes at the end of the file.
#include "galaxy_map.h"
#include "..\shared\auxdata\linearbu.h"
#include "..\shared\unique_design_id_lookup.h"

// 0x835DD0
GalaxyMapClass::GalaxyMapClass() :
	MaxDataObjects(0)
{
}





// 0x836240
GalaxyMapClass::~GalaxyMapClass()
{
	Clear();
}

// 0x836590
void GalaxyMapClass::Write(LinearBuffer *buffer)
{
	buffer->Write(&MaxDataObjects, 4);
}

// 0x8365C0
void GalaxyMapClass::Read_Data(LinearBuffer *buffer)  // NAME 5 thunk probable [buffer 1]
{
	buffer->Read(&MaxDataObjects, 4);
	if ((int)AllData.size() < MaxDataObjects) {
		AllData.resize(MaxDataObjects);
	}
}

// 0x836740
void GalaxyMapClass::Clear()
{
	for (std::vector<RefCountPtr<GalaxyMapClass::BaseData> >::iterator it = AllData.begin(); it != AllData.end(); ++it) {  // NAME 2 builder
		if (*it) {
			(*it)->Remove_From_Galaxy_Map();
			*it = NULL;
		}
	}
	AllData.clear();
	Systems.clear();
	Sectors.clear();
	Gates.clear();
	Starbases.clear();
}






































// 0x836960
void GalaxyMapClass::Add_Data(const RefCountPtr<GalaxyMapClass::BaseData> &data)
{
	unsigned int id = data->GalaxyMapID;
	if (id == GalaxyMapClass::BaseData::NOT_IN_GALAXY_MAP) {
		id = MaxDataObjects++;
		data->Set_Galaxy_Map_ID(id);
	}
	FAIL_IF((int)id >= MaxDataObjects) {
		MaxDataObjects = id + 1;
	}

	if (AllData.size() <= id) {
		AllData.resize(id * 2 + 2);
	}

	G_ASSERT(AllData[id] == 0);
	AllData[id] = data;
}
// 0x836B70
void GalaxyMapClass::Remove_Data(unsigned int id)
{
	FAIL_IF(id >= AllData.size()) return;
	RefCountPtr<GalaxyMapClass::BaseData> data = AllData[id];  // NAME 2 builder

	FAIL_IF(!data) return;

	GalaxyMapClass::SystemData *system = data->As_System();  // NAME 2 builder
	if (system != NULL) {
		std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::SystemData> >::iterator sys_it = Systems.find(system->Get_Hash_ID());  // NAME 2 builder
		FAIL_IF(sys_it == Systems.end()) return;
		Systems.erase(sys_it);
	} else {
		GalaxyMapClass::SectorData *sector = data->As_Sector();  // NAME 2 builder
		if (sector != NULL) {
			std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::SectorData> >::iterator sect_it = Sectors.find(sector->Get_Hash_ID());  // NAME 2 builder


			FAIL_IF(sect_it == Sectors.end()) return;
			Sectors.erase(sect_it);
		} else if (data->As_Gate() != NULL) {
			std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::GateData> >::iterator gate_it = Gates.find(data->Get_Hash_ID());  // NAME 2 builder




			FAIL_IF(gate_it == Gates.end()) return;
			Gates.erase(gate_it);
		} else if (data->As_Starbase() != NULL) {
			std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::StarbaseData> >::iterator starbase_it = Starbases.find(data->Get_Hash_ID());  // NAME 2 builder




			FAIL_IF(starbase_it == Starbases.end()) return;
			Starbases.erase(starbase_it);
		}
	}
	AllData[id] = NULL;
	data->Remove_From_Galaxy_Map();
}





// 0x836F30
void GalaxyMapClass::Add_System(const RefCountPtr<GalaxyMapClass::SystemData> &system)  // NAME 2 builder [system 2]
{
	FAIL_IF(!system) return;
	FAIL_IF(Systems.find(system->Get_Hash_ID()) != Systems.end()) return;
	Add_Data(system);
	Systems[system->Get_Hash_ID()] = system;
}


// 0x837190
void GalaxyMapClass::Add_Sector(const RefCountPtr<GalaxyMapClass::SectorData> &sector)  // NAME 2 builder [sector 2]
{
	FAIL_IF(!sector) return;
	FAIL_IF(Sectors.find(sector->Get_Hash_ID()) != Sectors.end()) return;
	Add_Data(sector);
	Sectors[sector->Get_Hash_ID()] = sector;
}


// 0x8373F0
void GalaxyMapClass::Add_Gate(const RefCountPtr<GalaxyMapClass::GateData> &gate)  // NAME 2 builder [gate 2]
{
	FAIL_IF(!gate) return;
	FAIL_IF(Gates.find(gate->Get_Hash_ID()) != Gates.end()) return;
	Add_Data(gate);
	Gates[gate->Get_Hash_ID()] = gate;
}


// 0x837650
void GalaxyMapClass::Add_Starbase(const RefCountPtr<GalaxyMapClass::StarbaseData> &starbase)  // NAME 2 builder [starbase 2]
{
	FAIL_IF(!starbase) return;
	FAIL_IF(Starbases.find(starbase->Get_Hash_ID()) != Starbases.end()) return;
	Add_Data(starbase);
	Starbases[starbase->Get_Hash_ID()] = starbase;
}

// 0x8378B0
const RefCountPtr<GalaxyMapClass::BaseData> &GalaxyMapClass::Get_Data(unsigned int id) const
{
	if (id >= AllData.size()) {
		static RefCountPtr<GalaxyMapClass::BaseData> _null;  // NAME 2 builder; was null_data: order-fit (D319); one name for the four statics, 702 forms tried, 3 order all eight variables
		return(_null);
	}
	return(AllData[id]);
}

// 0x837970
const RefCountPtr<GalaxyMapClass::SystemData> &GalaxyMapClass::Get_System(unsigned int hash_id) const  // NAME 2 builder [hash_id 2]
{
	static RefCountPtr<GalaxyMapClass::SystemData> _null;  // NAME 2 builder; was null_system: order-fit (D319); one name for the four statics, 702 forms tried, 3 order all eight variables
	std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::SystemData> >::const_iterator sys_it = Systems.find(hash_id);  // NAME 2 builder
	if (sys_it == Systems.end()) {
		return(_null);
	}
	return((*sys_it).second);
}

// 0x837A50
const RefCountPtr<GalaxyMapClass::SectorData> &GalaxyMapClass::Get_Sector(unsigned int hash_id) const  // NAME 2 builder [hash_id 2]
{
	static RefCountPtr<GalaxyMapClass::SectorData> _null;  // NAME 2 builder; was null_sector: order-fit (D319); one name for the four statics, 702 forms tried, 3 order all eight variables
	std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::SectorData> >::const_iterator sect_it = Sectors.find(hash_id);  // NAME 2 builder
	if (sect_it == Sectors.end()) {
		return(_null);
	}
	return((*sect_it).second);
}

// 0x837B30
const RefCountPtr<GalaxyMapClass::StarbaseData> &GalaxyMapClass::Get_Starbase(unsigned int hash_id) const  // NAME 2 builder [hash_id 2]
{
	static RefCountPtr<GalaxyMapClass::StarbaseData> _null;  // NAME 2 builder; was null_starbase: order-fit (D319); one name for the four statics, 702 forms tried, 3 order all eight variables
	std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::StarbaseData> >::const_iterator starbase_it = Starbases.find(hash_id);  // NAME 2 builder
	if (starbase_it == Starbases.end()) {
		return(_null);
	}
	return((*starbase_it).second);
}

// 0x837C10
void GalaxyMapClass::BaseData::Read(LinearBuffer *buffer)
{
	buffer->Read(&GalaxyMapID, 4);
}

// 0x837C40
void GalaxyMapClass::BaseData::Write(LinearBuffer *buffer)
{
	buffer->Write(&GalaxyMapID, 4);
}

// 0x837C70
RefCountPtr<GalaxyMapClass::SystemData> GalaxyMapClass::SystemData::Create()
{
	return Create_NEW(new GalaxyMapClass::SystemData);
}

// 0x837F00
unsigned int GalaxyMapClass::SystemData::Get_Hash_ID() const { return(HashID); }
int GalaxyMapClass::SystemData::Get_Type() { return(GALAXY_MAP_SYSTEM); }
GalaxyMapClass::SystemData *GalaxyMapClass::SystemData::As_System() { return(this); }
GalaxyMapClass::SystemData::SystemData() :
	HashID(-1),
	Scale(1.0f),
	NamePlacement(NAME_BELOW)
{
}
GalaxyMapClass::SystemData::~SystemData() {}

// 0x838050
void GalaxyMapClass::SystemData::Set(int hash_id, const std::string &name, const Vector3 &color, const Vector3 &position, float scale, int name_placement)
{
	HashID = hash_id;
	Name = name;
	Color = color;
	Position = position;
	Scale = scale;
	NamePlacement = name_placement;
}

// 0x8381B0
void GalaxyMapClass::SystemData::Read(LinearBuffer *buffer)  // NAME 2 builder [buffer 2]
{
	buffer->Read(&GalaxyMapID, 4);
	buffer->Read(&HashID, 4);
	char *name = buffer->Read_String();
	Name = name;
	delete name;
	buffer->Read(&Color, 12);
	buffer->Read(&Position, 12);
	buffer->Read(&Scale, 4);
	buffer->Read(&NamePlacement, 4);
}

// 0x838320
void GalaxyMapClass::SystemData::Write(LinearBuffer *buffer)  // NAME 2 builder [buffer 2]
{
	buffer->Write(&GalaxyMapID, 4);
	buffer->Write(&HashID, 4);
	buffer->Write_Str(Name.c_str());
	buffer->Write(&Color, 12);
	buffer->Write(&Position, 12);
	buffer->Write(&Scale, 4);
	buffer->Write(&NamePlacement, 4);
}

// 0x8383B0
RefCountPtr<GalaxyMapClass::SectorData> GalaxyMapClass::SectorData::Create()
{
	return Create_NEW(new GalaxyMapClass::SectorData);
}

// 0x8384A0
GalaxyMapClass::SectorData *GalaxyMapClass::SectorData::As_Sector() { return(this); }
unsigned int GalaxyMapClass::SectorData::Get_Hash_ID() const { return(HashID); }
int GalaxyMapClass::SectorData::Get_Type() { return(Type); }
GalaxyMapClass::SectorData::SectorData() :
	HashID(-1),
	SystemID(-1),
	Type(-1)
{
}
GalaxyMapClass::SectorData::~SectorData() {}

// 0x8385F0
void GalaxyMapClass::SectorData::Set(int hash_id, int system_id, const std::string &name, int type, const Vector3 &position, int unused)
{
	HashID = hash_id;
	SystemID = system_id;
	Name = name;
	Type = type;
	Position = position;
}

// 0x838780
void GalaxyMapClass::SectorData::Read(LinearBuffer *buffer)  // NAME 2 builder [buffer 2]
{
	buffer->Read(&GalaxyMapID, 4);
	buffer->Read(&HashID, 4);
	buffer->Read(&SystemID, 4);
	char *name = buffer->Read_String();
	Name = name;
	delete name;
	buffer->Read(&Type, 4);
	buffer->Read(&Position, 12);
}

// 0x8388E0
void GalaxyMapClass::SectorData::Write(LinearBuffer *buffer)  // NAME 2 builder [buffer 2]
{
	buffer->Write(&GalaxyMapID, 4);
	buffer->Write(&HashID, 4);
	buffer->Write(&SystemID, 4);
	buffer->Write_Str(Name.c_str());
	buffer->Write(&Type, 4);
	buffer->Write(&Position, 12);
}

// 0x838970
RefCountPtr<GalaxyMapClass::GateData> GalaxyMapClass::GateData::Create()
{
	return Create_NEW(new GalaxyMapClass::GateData);
}

// 0x838A60
GalaxyMapClass::GateData *GalaxyMapClass::GateData::As_Gate() { return(this); }
unsigned int GalaxyMapClass::GateData::Get_Hash_ID() const { return(GalaxyMapID); }
int GalaxyMapClass::GateData::Get_Type() { return(GALAXY_MAP_GATE); }
GalaxyMapClass::GateData::GateData() :
	FromSectorID(0),
	ToSectorID(0),
	Unknown14(Unknown_AECC44[0])
{
}

// 0x838B50
void GalaxyMapClass::GateData::Set(int from_sector_id, int to_sector_id, int unknown14)
{
	FromSectorID = from_sector_id;
	ToSectorID = to_sector_id;
	Unknown14 = unknown14;
}

// 0x838B80
void GalaxyMapClass::GateData::Read(LinearBuffer *buffer)  // NAME 2 builder [buffer 2]
{
	buffer->Read(&GalaxyMapID, 4);
	buffer->Read(&FromSectorID, 4);
	buffer->Read(&ToSectorID, 4);
	Unknown14 = Unknown_AECC44[0];
}

// 0x838BD0
void GalaxyMapClass::GateData::Write(LinearBuffer *buffer)  // NAME 2 builder [buffer 2]
{
	buffer->Write(&GalaxyMapID, 4);
	buffer->Write(&FromSectorID, 4);
	buffer->Write(&ToSectorID, 4);
}

// 0x838C20
RefCountPtr<GalaxyMapClass::StarbaseData> GalaxyMapClass::StarbaseData::Create()
{
	return Create_NEW(new GalaxyMapClass::StarbaseData);
}

// 0x838D10
GalaxyMapClass::StarbaseData *GalaxyMapClass::StarbaseData::As_Starbase() { return(this); }
unsigned int GalaxyMapClass::StarbaseData::Get_Hash_ID() const { return(HashID); }
int GalaxyMapClass::StarbaseData::Get_Type() { return(GALAXY_MAP_STARBASE); }
GalaxyMapClass::StarbaseData::StarbaseData() :
	Unknown10(0)
{
}
GalaxyMapClass::StarbaseData::~StarbaseData() {}

// 0x838E50
void GalaxyMapClass::StarbaseData::Set(int hash_id, int unknown10, const char *name, int unknown24)  // NAME 1 neutral [unknown10 1, unknown24 1]
{
	HashID = hash_id;
	Name = name;
	Unknown10 = unknown10;
	Unknown24 = unknown24;
}

// 0x838F80
void GalaxyMapClass::StarbaseData::Read(LinearBuffer *buffer)  // NAME 2 builder [buffer 2]
{
	buffer->Read(&GalaxyMapID, 4);
	buffer->Read(&HashID, 4);
	char *name = buffer->Read_String();
	Name = name;
	delete name;
	buffer->Read(&Unknown10, 4);
	buffer->Read(&Unknown24, 4);
}

// 0x8390C0
void GalaxyMapClass::StarbaseData::Write(LinearBuffer *buffer)  // NAME 2 builder [buffer 2]
{
	buffer->Write(&GalaxyMapID, 4);
	buffer->Write(&HashID, 4);
	buffer->Write_Str(Name.c_str());
	buffer->Write(&Unknown10, 4);
	buffer->Write(&Unknown24, 4);
}

// 0x839140
GalaxyMapSystemIteratorClass::GalaxyMapSystemIteratorClass(GalaxyMapClass *map) :
	Map(map)
{
	Reset();
}

// 0x839220
bool GalaxyMapSystemIteratorClass::Next()
{
	if (It == Map->Systems.end()) {
		return(false);
	}
	if (++It == Map->Systems.end()) {
		Current = NULL;
		return(false);
	}
	Current = (*It).second;
	return(true);
}



// 0x839310
void GalaxyMapSystemIteratorClass::First()
{
	It = Map->Systems.begin();
	if (It == Map->Systems.end()) {
		Current = NULL;
	} else {
		Current = (*It).second;
	}
}

// 0x8393D0
GalaxyMapSectorIteratorClass::GalaxyMapSectorIteratorClass(GalaxyMapClass *map) :
	Map(map)
{
	Reset();
}

// 0x8394B0
bool GalaxyMapSectorIteratorClass::Next()
{
	const std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::SectorData> > &table = Map->Sectors;  // NAME 2 builder
	if (It == table.end()) {
		return(false);
	}
	if (++It == table.end()) {
		Current = NULL;
		return(false);
	}
	Current = (*It).second;
	return(true);
}


// 0x8395A0
void GalaxyMapSectorIteratorClass::First()
{
	It = Map->Sectors.begin();
	if (It == Map->Sectors.end()) {
		Current = NULL;
	} else {
		Current = (*It).second;
	}
}

// 0x839660
GalaxyMapGateIteratorClass::GalaxyMapGateIteratorClass(GalaxyMapClass *map) :
	Map(map)
{
	Reset();
}

// 0x839740
bool GalaxyMapGateIteratorClass::Next()
{
	const std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::GateData> > &table = Map->Gates;  // NAME 2 builder
	if (It == table.end()) {
		return(false);
	}
	if (++It == table.end()) {
		Current = NULL;
		return(false);
	}
	const RefCountPtr<GalaxyMapClass::GateData> *value = &(*It).second;  // NAME 2 builder
	Current = *value;
	return(true);
}

// 0x839830
void GalaxyMapGateIteratorClass::First()
{
	It = Map->Gates.begin();
	if (It == Map->Gates.end()) {
		Current = NULL;
	} else {
		Current = (*It).second;
	}
}

// 0x8398F0
GalaxyMapStarbaseIteratorClass::GalaxyMapStarbaseIteratorClass(GalaxyMapClass *map) :
	Map(map)
{
	Reset();
}

// 0x8399D0
bool GalaxyMapStarbaseIteratorClass::Next()
{
	const std::hash_map<unsigned int, RefCountPtr<GalaxyMapClass::StarbaseData> > &table = Map->Starbases;  // NAME 2 builder
	if (It == table.end()) {
		return(false);
	}
	if (++It == table.end()) {
		Current = NULL;
		return(false);
	}
	const RefCountPtr<GalaxyMapClass::StarbaseData> *value = &(*It).second;  // NAME 2 builder
	Current = *value;
	return(true);
}

// 0x839AC0
void GalaxyMapStarbaseIteratorClass::First()
{
	It = Map->Starbases.begin();
	if (It == Map->Starbases.end()) {
		Current = NULL;
	} else {
		Current = (*It).second;
	}
}

/*
**	Reconstruction notes
**
**	client.exe: galaxy_map.cpp's object starts with the map's constructor 0x835DD0 (galaxy_map_client.cpp's
**	0x7A4830 calls it; the compiler's deleting destructor 0x835FA0 and the hash maps' destructors for its
**	unwinding, 0x835FD0 / 0x8360A0 / 0x836170, follow it; the Starbases one, 0x8364C0, follows the
**	destructor) and runs to 0x8390C0 (__FILE__ 0xBA97D4; the data classes' part below). The
**	constructor leaves the hash maps to their default constructors (SGI's 100 buckets):
**	writing Systems(100) ... inlines initialize_buckets into Starbases instead of the client's Gates.
**	The destructor calls Clear (vtable 0xB08B38's second slot), which the client inlines there with
**	AllData.clear() and the maps' clear() out of line (inlined in Clear 0x836740 itself). Write / Read
**	0x836590 / 0x8365C0 carry MaxDataObjects only; Read grows AllData to it.
**
**	Add_Data 0x836960: an object not in the map yet gets the next id (galaxy_map.h's line-180 assert in
**	Set_Galaxy_Map_ID), FAIL_IF on line 98, AllData grown to id * 2 + 2, the assert on line 106. Its
**	shared epilogue (and Remove_Data's 0x836B70, FAIL_IFs on 112 / 115 / 120 / 128 / 136 / 144) came
**	with the constructor, destructor, Read / Write and Clear above it: with them missing both
**	functions repeated the epilogue after each exit (0.67 / 0.74; TK16, GM1). The size test is
**	written 'AllData.size() <= id' (cmp size, id; ja).
**
**	The lookups 0x8378B0-0x837B30 (AllData[id], Systems / Sectors / Starbases find; each returns a
**	function-local static null RefCountPtr when absent, the static declared inside the AllData branch,
**	at the top in the hash lookups: the client's block order), the base's Read / Write (out of line:
**	they precede the factory, the header's inline virtuals follow it) and the system's factory
**	0x837C70 (galaxy_map_client.cpp's 0x7A4FC0 reads the new system and adds it through Add_System
**	0x836F30, whose FAIL_IFs sit on the client's lines 159 / 160; the blank lines above it hold that
**	layout); Add_Sector / Add_Gate / Add_Starbase 0x837190 / 0x8373F0 / 0x837650 the same, FAIL_IFs on
**	169 / 170, 179 / 180, 189 / 190.
**
**	After the map, each data class in turn (GM1): Create, the constructor (inlined into Create,
**	which precedes it, yet kept: no caller), Set (no caller) and Read / Write, the class's inline
**	virtuals emitted between them: the system 0x837C70-0x838320, the sector 0x8383B0-0x8388E0, the
**	gate 0x838970-0x838BD0 and the starbase 0x838C20-0x8390C0; galaxy_map.cpp's own functions run
**	to 0x8390C0. The gate's Unknown14 starts as Unknown_AECC44[0] (0xAECC44, read
**	from memory: hence that header); the sector's Set takes a sixth argument it never reads.
**
**	After the starbase, the four iterators (GM2): for Systems / Sectors / Gates / Starbases a
**	constructor, Next and First (no caller), 0x839140-0x839AC0; 0x7A8B70 (galaxy map rendering)
**	walks the maps with them. It is a const_iterator: with an iterator both the constructor and
**	First inline the whole begin(); the conversion makes the client's inlining: the constructor
**	(through the inline Reset) calls hashtable::begin out of line (0x83A290 ...), First inlines
**	begin but calls the bucket vector's size(). Next's end tests go through a const reference to
**	the table (end() const, no conversion); it is exact (once the client recomputed the value's
**	address after the end test).
*/
