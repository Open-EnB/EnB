// Earth & Beyond client (reconstruction): app\client\sbase_info.cpp (the client's __FILE__
// 'e:\build\beta\G\app\Client\sbase_info.cpp', 0x6974F0-0x69ABC0). Notes at the end.
#include "sbase_info.h"
#include "..\shared\g_assert.h"
#include "..\shared\message.h"
#include "..\packets\pkloungenpc.h"
const char *FacilityNames[13] = { "Refining", "Analyze", "Manufacturing", "Jobs", "Intergalactic Net", "Customize Ship", "Customize Avatar", "Training", "SolSec", "Bank", "Bar", "Pool Table", "Dressing Room" }; const char *FacilityIcons[13] = { "ico_refinery", "ico_analyze", "ico_manufacture", "ico_jobs", "ico_browser", "ico_ship_con", "ico_ava_con", "ico_encyclo", "ico_encyclo", "ico_encyclo", "ico_encyclo", "ico_encyclo", "ico_encyclo" }; int Unknown_B90C60[13] = { 5, 6, 7, 8, 9, 13, 14, -1, -1, -1, -1, -1, -1 };	// the facilities' tables (client .data 0xB90BF8 / 0xB90C2C / 0xB90C60), ui_starbase.cpp's readers: this object's by the client's literals; NAME 2 builder: tags per name in sbase_info.h
// @0x006974F0 (no retail caller or reference, kept by the incremental link. The optional copy terminates at [ecx + eax], 0x69763A.)
StarbaseNPCClass::StarbaseNPCClass(int slot, int unknown04, int booth, int unknown1c, const AvatarDescriptionClass &desc, const char *name) :
	Slot(slot),
	Unknown04(unknown04),
	Name(""),
	Booth(booth),
	Unknown1C(unknown1c),
	Desc(desc)
{
	if (const char *const &text = name) {  // NAME 2 builder [text]: the optional NPC text at 0x69759D
		Name = text;
	}
}

// @0x006976C0
int StarbaseNPCClass::Get_Booth_Index()
{
	if (Booth >= BOOTH_WEAPON && Booth <= BOOTH_BLACKMKT) {
		return(Booth - BOOTH_WEAPON);
	}
	return(-1);
}

// @0x006976F0
StarbaseFacilityClass::StarbaseFacilityClass(int terminal, int type, int unknown08) :
	Terminal(terminal),
	Type(type),
	Unknown08(unknown08)
{
}

// @0x00697720
StarbaseRoomClass::StarbaseRoomClass(int type) :
	Type(type),
	Unknown04(false),
	Unknown05(false),
	HasBar(false),
	HasTables(false),
	Unknown08(false),
	Unknown09(false),
	Unknown0A(false),
	Unknown0B(false),
	Unknown0C(false),
	FogStart(0),
	FogEnd(0),
	Unknown18(0.0f, 0.0f, 0.0f),
	Facilities(0),
	NPCs(0)
{
}

// @0x00697AA0
StarbaseRoomClass::~StarbaseRoomClass()
{
	std::hash_map<unsigned int, StarbaseFacilityClass *>::iterator facility;
	for (facility = Facilities.begin(); facility != Facilities.end(); ++facility) {
		delete facility->second;
	}
	Facilities.clear();

	std::hash_map<unsigned int, StarbaseNPCClass *>::iterator npc;
	for (npc = NPCs.begin(); npc != NPCs.end(); ++npc) {
		delete npc->second;
	}
	NPCs.clear();
}






















































































// @0x00697E00
void StarbaseRoomClass::Add_Facility(StarbaseFacilityClass *facility)
{
	FAIL_IF(!facility) return;

	if (Find_Facility(facility->Terminal) != NULL) {
		Message_Info("", "Starbase Info", __FILE__, __LINE__, "Duplicate facility type definition encountered");
	} else {
		Facilities[facility->Terminal] = facility;
	}
}

// @0x00697F70
void StarbaseRoomClass::Add_NPC(StarbaseNPCClass *npc)
{
	FAIL_IF(!npc) return;

	if (Find_NPC(npc->Slot) != NULL) {
		Message_Info("", "Starbase Info", __FILE__, __LINE__, "Duplicate npc slot definition encountered");
	} else {
		NPCs[npc->Slot] = npc;
	}
}

// @0x006980E0
StarbaseFacilityClass *StarbaseRoomClass::Find_Facility(unsigned int terminal)
{
	std::hash_map<unsigned int, StarbaseFacilityClass *>::iterator facility = Facilities.find(terminal);
	if (facility == Facilities.end()) {
		return(NULL);
	}
	return(facility->second);
}

// @0x00698150
StarbaseNPCClass *StarbaseRoomClass::Find_NPC(unsigned int slot)
{
	std::hash_map<unsigned int, StarbaseNPCClass *>::iterator npc = NPCs.find(slot);
	if (npc == NPCs.end()) {
		return(NULL);
	}
	return(npc->second);
}

// @0x006981C0
StarbaseInfoClass::StarbaseInfoClass(int style) :
	Rooms(0),
	Style(style)
{
}

// @0x00698370
StarbaseInfoClass::~StarbaseInfoClass()
{
	std::hash_map<unsigned int, StarbaseRoomClass *>::iterator room;
	for (room = Rooms.begin(); room != Rooms.end(); ++room) {
		delete room->second;
	}
	Rooms.clear();
}












// @0x006985C0
void StarbaseInfoClass::Add_Room(StarbaseRoomClass *room)
{
	FAIL_IF(!room) return;

	if (Find_Room(room->Type) != NULL) {
		Message_Info("", "Starbase Info", __FILE__, __LINE__, "Duplicate room type definition encountered");
	} else {
		Rooms[room->Type] = room;
	}
}

// @0x00698730
StarbaseRoomClass *StarbaseInfoClass::Find_Room(unsigned int type)
{
	std::hash_map<unsigned int, StarbaseRoomClass *>::iterator room = Rooms.find(type);
	if (room == Rooms.end()) {
		return(NULL);
	}
	return(room->second);
}

// LOUNGE_NPC's room types as StarbaseRoomClass's (its 2 and 3 change places)
static inline int Convert_Room_Type(int type)	// NAME 3 agree qwen+sonnet: what it does
{
	int room_type;	// NAME 2 builder: the three room translations in 0x6987A0
	switch (type) {
		case 0: {
			room_type = StarbaseRoomClass::HANGAR;
			break;
		}
		case 1: {
			room_type = StarbaseRoomClass::MAIN_DECK;
			break;
		}
		case 2: {
			room_type = StarbaseRoomClass::MERCHANTS;
			break;
		}
		case 3: {
			room_type = StarbaseRoomClass::NPC_LOUNGE;
			break;
		}
		case 4: {
			room_type = StarbaseRoomClass::LOUNGE;
			break;
		}
		default: {
			room_type = StarbaseRoomClass::NOT_ACTIVE;
			break;
		}
	}
	return(room_type);
}









// A word at 0x69885C supplies nine bit tests. Each skips a single true store
// at room offsets +4 through +0x0C (0x698864-0x6988A9). Like pkflag.cpp's
// Is_Flag_Set, a bit number counts from the low end of the word.
// The two branches give VC6 the immediate 1 in every store. A comparison assigned
// directly to enabled produces shifts and stores from CL and AL.
// Bit 8 enables the fog at 0x636B2A. The values are copied in either case.
static inline void Apply_Room_Flag(const unsigned int &flags, int bit, bool &flag)	// NAME 2 builder [flags 2, bit 2, flag 2]: set one room attribute if present in the packet
{
	unsigned int mask = 1U;	// NAME 2 builder: the tested bit
	mask = mask << bit;
	bool enabled;	// NAME 2 builder: the packet's value for this bit

	if ((flags & mask) != 0) {
		enabled = true;
	} else {
		enabled = false;
	}

	if (enabled == false) {
		return;
	} else {
		flag = enabled;
	}
}
















// @0x006987A0
// The rooms by type first (a local table), then each room's facilities and NPCs, then the starbase with the rooms
StarbaseInfoClass *StarbaseInfoClass::Create_From_Packet(LoungeNPCPacketClass *packet)
{
	std::hash_map<unsigned int, StarbaseRoomClass *> rooms;



	for (std::vector<LoungeNPCRoomStruct>::iterator room_entry = packet->Rooms.begin(); room_entry != packet->Rooms.end(); ++room_entry) {
		unsigned int room_type = Convert_Room_Type(room_entry->RoomType);	// NAME 5 assert: room_type at 0xB90EF8
		FAIL_IF(room_type == StarbaseRoomClass::NOT_ACTIVE) continue;
		StarbaseRoomClass *room = new StarbaseRoomClass(room_type);	// NAME 2 builder: the room for this packet entry
		const unsigned int flags = room_entry->Flags;	// NAME 2 builder: the one room flag word at 0x69885C
		Apply_Room_Flag(flags, 0, room->Unknown04);	Apply_Room_Flag(flags, 1, room->Unknown05);	Apply_Room_Flag(flags, 2, room->HasBar);
		Apply_Room_Flag(flags, 3, room->HasTables);	Apply_Room_Flag(flags, 4, room->Unknown08);	Apply_Room_Flag(flags, 5, room->Unknown09);
		Apply_Room_Flag(flags, 6, room->Unknown0A);	Apply_Room_Flag(flags, 7, room->Unknown0B);	Apply_Room_Flag(flags, 8, room->Unknown0C);
		room->FogStart = room_entry->FogStart; room->FogEnd = room_entry->FogEnd; room->Unknown18 = room_entry->Unknown10;
		rooms[room_type] = room; }
	for (std::vector<LoungeNPCFacilityStruct>::iterator facility_entry = packet->Facilities.begin(); facility_entry != packet->Facilities.end(); ++facility_entry) {
		int facility_type; switch (facility_entry->FacilityType) {	// NAME 5 assert: facility_type at 0xB90EBC
			case 0: facility_type = StarbaseFacilityClass::REFINERY; break;         case 1: facility_type = StarbaseFacilityClass::ANALYZE; break;
			case 2: facility_type = StarbaseFacilityClass::MANUFACTURE; break;      case 3: facility_type = StarbaseFacilityClass::JOBS; break;
			case 4: facility_type = StarbaseFacilityClass::BROWSER; break;          case 5: facility_type = StarbaseFacilityClass::SHIP_CUSTOMIZE; break;
			case 6: facility_type = StarbaseFacilityClass::AVATAR_CUSTOMIZE; break; case 7: facility_type = StarbaseFacilityClass::ENCYCLOPEDIA; break;
			case 9: facility_type = StarbaseFacilityClass::UNKNOWN_9; break;        default: facility_type = StarbaseFacilityClass::INVALID; break; }
		FAIL_IF(facility_type == StarbaseFacilityClass::INVALID) continue;

		unsigned int room_type = Convert_Room_Type(facility_entry->RoomType);	// NAME 5 assert: room_type at 0xB90EF8
		FAIL_IF(room_type == StarbaseRoomClass::NOT_ACTIVE) continue;

		StarbaseRoomClass *room = rooms[room_type];
		FAIL_IF(room == 0) continue;
		room->Add_Facility(new StarbaseFacilityClass(facility_entry->Index, facility_type, 0));
	}
	for (std::vector<LoungeNPCNPCStruct>::iterator npc_entry = packet->NPCs.begin(); npc_entry != packet->NPCs.end(); ++npc_entry) {
		int booth, ambient_type;	// NAME 2 builder [booth, ambient_type]: booth table at 0x698E74, 0x642A0D passes the latter to AvatarAmbientClass (was unknown1c)
		switch (npc_entry->Booth) { case 0: booth = StarbaseNPCClass::BOOTH_WEAPON; break;
			case 1: booth = StarbaseNPCClass::BOOTH_SYSTEM; break;       case 2: booth = StarbaseNPCClass::BOOTH_CORE; break;
			case 3: booth = StarbaseNPCClass::BOOTH_CONSUMABLE; break;   case 4: booth = StarbaseNPCClass::BOOTH_JUNK; break;
			case 5: booth = StarbaseNPCClass::BOOTH_COMPONENT; break;    case 6: booth = StarbaseNPCClass::BOOTH_RESOURCE; break;
			case 7: booth = StarbaseNPCClass::BOOTH_BLACKMKT; break;     default: booth = StarbaseNPCClass::NO_BOOTH; break; }
		switch (npc_entry->Unknown10) { case 0: ambient_type = 0; break; case 1: ambient_type = 1; break;
			case 2: ambient_type = 2; break; case 3: ambient_type = 3; break; default: ambient_type = 0; break; }
		unsigned int room_type = Convert_Room_Type(npc_entry->RoomType);	// NAME 5 assert: room_type at 0xB90EF8
		FAIL_IF(room_type == StarbaseRoomClass::NOT_ACTIVE) continue;

		StarbaseRoomClass *room = rooms[room_type];
		FAIL_IF(room == 0) continue;

		room->Add_NPC(new StarbaseNPCClass(npc_entry->Slot, npc_entry->Unknown08, booth, ambient_type, npc_entry->Desc, npc_entry->Text.c_str()));
	}

	StarbaseInfoClass *info = new StarbaseInfoClass(packet->Style);
	for (std::hash_map<unsigned int, StarbaseRoomClass *>::iterator room = rooms.begin(); room != rooms.end(); ++room) {
		info->Add_Room(room->second);
	}
	return(info);
}

// Notes (reconstruction):
// - One object, 0x6974F0-0x69ABC0: the functions above in the client's order (0x6974F0-0x698EB7), then the SGI hash_map /
//   hashtable / vector instances of the three tables (0x699090-0x69AB9F) and the guarded <string> static (0x69ABA0); the
//   static pair at 0x69ABD0 / 0x69AC00 opens the next object.
// - The asserts sit on the client's lines (163-382); the three Add_ functions are also inlined in 0x6987A0, with their lines.
// - Both destructors declare the iterator before the loop: VC6 then keeps it in registers, as the client does (a
//   declaration in the for statement builds begin()'s result in place, in memory).
// - The lookups test 'not found' first (the client's block order).
// - The facility switch at 0x698916 passes 0..7 and 9 through. Slot 8 jumps to the same FAIL_IF
//   as the out-of-range guard (0x69896E). Two cases per line fit the switch between the room
//   check at line 345 and the facility check at line 360.
// - The booth switch at 0x698ABA maps 0..7 to 2..9, the reverse of Get_Booth_Index. Other values select NO_BOOTH.
//   The two switches share the gap between the room checks at lines 366 and 379.
// - The ambient type switch at 0x698B03 has four table entries. Case 0 and default both reach 0x698B28.
