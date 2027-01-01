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

// LOUNGE_NPC's numbers as the starbase's. The four translations are functions of their own: from EA's 2002 build to
// retail the lines between Add_Room's last assert and Create_From_Packet's first grow by 15 (the ambient table came with
// that build), the lines of the NPC loop by one (the call), and the gap between the asserts at 345 and 360 stays 15
// although the facility table got another case. EA's 2002 build (0x6523B0) comes out of the same source with its own tables
// and NPC constructor, byte for byte but for the size of the packet's entries.

// The room types (its 2 and 3 change places)
static inline int Convert_Room_Type(int type)	// NAME 3 agree qwen+sonnet [type 2]: what it does
{
	switch (type) {
		case 0:	return(StarbaseRoomClass::HANGAR);
		case 1:	return(StarbaseRoomClass::MAIN_DECK);
		case 2:	return(StarbaseRoomClass::MERCHANTS);
		case 3:	return(StarbaseRoomClass::NPC_LOUNGE);
		case 4:	return(StarbaseRoomClass::LOUNGE);
	}
	return(StarbaseRoomClass::NOT_ACTIVE);
}

// The facility types (the same numbers; 8 is none)
static inline int Convert_Facility_Type(int type)	// NAME 3 agree qwen+sonnet [type 2]: what it does
{
	switch (type) {
		case 0:	return(StarbaseFacilityClass::REFINERY);
		case 1:	return(StarbaseFacilityClass::ANALYZE);
		case 2:	return(StarbaseFacilityClass::MANUFACTURE);
		case 3:	return(StarbaseFacilityClass::JOBS);
		case 4:	return(StarbaseFacilityClass::BROWSER);
		case 5:	return(StarbaseFacilityClass::SHIP_CUSTOMIZE);
		case 6:	return(StarbaseFacilityClass::AVATAR_CUSTOMIZE);
		case 7:	return(StarbaseFacilityClass::ENCYCLOPEDIA);
		case 9:	return(StarbaseFacilityClass::UNKNOWN_9);
	}
	return(StarbaseFacilityClass::INVALID);
}

// The booth types (two higher; anything else is no booth)
static inline int Convert_Booth_Type(int booth)	// NAME 3 agree qwen+sonnet [booth 2]: what it does
{
	switch (booth) {
		case 0:	return(StarbaseNPCClass::BOOTH_WEAPON);
		case 1:	return(StarbaseNPCClass::BOOTH_SYSTEM);
		case 2:	return(StarbaseNPCClass::BOOTH_CORE);
		case 3:	return(StarbaseNPCClass::BOOTH_CONSUMABLE);
		case 4:	return(StarbaseNPCClass::BOOTH_JUNK);
		case 5:	return(StarbaseNPCClass::BOOTH_COMPONENT);
		case 6:	return(StarbaseNPCClass::BOOTH_RESOURCE);
		case 7:	return(StarbaseNPCClass::BOOTH_BLACKMKT);
	}
	return(StarbaseNPCClass::NO_BOOTH);
}

// The ambient avatar types (1..3, anything else 0; not in the 2002 build)
static inline int Convert_Ambient_Type(int type)	// NAME 2 builder [type 2]; was Convert_NPC_Type: 0x642A0D passes the result to AvatarAmbientClass
{
	switch (type) {
		case 0:	return(0);
		case 1:	return(1);
		case 2:	return(2);
		case 3:	return(3);
	}
	return(0);
}

// The room's flags, a bit each; the ninth enables the fog (0x636B2A). One call for all nine: fourteen lines between the
// asserts at 345 and 360 do not hold nine tests beside the rest. That it takes nine results and not the room is inferred
// from VC6's inline budget: of the forms tried only this one gives the client's calls behind it in both builds (0x6987A0
// here, 0x6523B0 in the 2002 build).
static inline void Convert_Room_Flags(int flags, bool *unknown04, bool *unknown05, bool *has_bar, bool *has_tables,
	bool *unknown08, bool *unknown09, bool *unknown0a, bool *unknown0b, bool *unknown0c)	// NAME 2 builder [flags 2, unknown04 1, unknown05 1, has_bar 2, has_tables 2, unknown08 1, unknown09 1, unknown0a 1, unknown0b 1, unknown0c 1]: what it does, its results by the room's members
{
	if (flags & 0x001) *unknown04 = true;
	if (flags & 0x002) *unknown05 = true;
	if (flags & 0x004) *has_bar = true;
	if (flags & 0x008) *has_tables = true;
	if (flags & 0x010) *unknown08 = true;
	if (flags & 0x020) *unknown09 = true;
	if (flags & 0x040) *unknown0a = true;
	if (flags & 0x080) *unknown0b = true;
	if (flags & 0x100) *unknown0c = true;
}

// @0x006987A0
// The rooms by type first (a local table), then each room's facilities and NPCs, then the starbase with the rooms
StarbaseInfoClass *StarbaseInfoClass::Create_From_Packet(LoungeNPCPacketClass *packet)
{
	std::hash_map<unsigned int, StarbaseRoomClass *> rooms;

	// The rooms
	for (std::vector<LoungeNPCRoomStruct>::iterator room_entry = packet->Rooms.begin(); room_entry != packet->Rooms.end(); ++room_entry) {
		int room_type = Convert_Room_Type(room_entry->RoomType);	// NAME 5 assert: room_type at 0xB90EF8
		FAIL_IF(room_type == StarbaseRoomClass::NOT_ACTIVE) continue;

		StarbaseRoomClass *room = new StarbaseRoomClass(room_type);	// NAME 5 assert: room at 0xB90EB0
		Convert_Room_Flags(room_entry->Flags, &room->Unknown04, &room->Unknown05, &room->HasBar, &room->HasTables,
			&room->Unknown08, &room->Unknown09, &room->Unknown0A, &room->Unknown0B, &room->Unknown0C);
		room->FogStart = room_entry->FogStart;
		room->FogEnd = room_entry->FogEnd;
		room->Unknown18 = room_entry->Unknown10;

		rooms[room_type] = room;
	}

	// The facilities, each into its room
	for (std::vector<LoungeNPCFacilityStruct>::iterator facility_entry = packet->Facilities.begin(); facility_entry != packet->Facilities.end(); ++facility_entry) {
		int facility_type = Convert_Facility_Type(facility_entry->FacilityType);	// NAME 5 assert: facility_type at 0xB90EBC
		FAIL_IF(facility_type == StarbaseFacilityClass::INVALID) continue;

		int room_type = Convert_Room_Type(facility_entry->RoomType);	// NAME 5 assert: room_type at 0xB90EF8
		FAIL_IF(room_type == StarbaseRoomClass::NOT_ACTIVE) continue;

		StarbaseRoomClass *room = rooms[room_type];	// NAME 5 assert: room at 0xB90EB0
		FAIL_IF(room == 0) continue;

		room->Add_Facility(new StarbaseFacilityClass(facility_entry->Index, facility_type, 0));
	}

	// The NPCs, each into its room. The two room checks stand 13 lines behind the facilities', in the 2002 build 12: it has
	// no ambient type.

	for (std::vector<LoungeNPCNPCStruct>::iterator npc_entry = packet->NPCs.begin(); npc_entry != packet->NPCs.end(); ++npc_entry) {
		int booth = Convert_Booth_Type(npc_entry->Booth);	// NAME 2 builder: the NPC's booth
		int ambient_type = Convert_Ambient_Type(npc_entry->Unknown10);	// NAME 2 builder: 0x642A0D passes it to AvatarAmbientClass; was unknown1c

		int room_type = Convert_Room_Type(npc_entry->RoomType);	// NAME 5 assert: room_type at 0xB90EF8
		FAIL_IF(room_type == StarbaseRoomClass::NOT_ACTIVE) continue;

		StarbaseRoomClass *room = rooms[room_type];	// NAME 5 assert: room at 0xB90EB0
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
// - 0x698916's table passes 0..7 and 9 through: slot 8 jumps to the same FAIL_IF as the out-of-range guard (0x69896E).
//   0x698ABA's maps 0..7 to 2..9, the reverse of Get_Booth_Index. 0x698B03's has four entries: case 0 and the values past
//   it both reach 0x698B28.
// - VC6's inline budget (tools/vc6/inlinetrace.py) fits both builds only with the four translations as functions: with the
//   switches in the body, retail needs 491..540 units spent at the nine flags and the 2002 build 382 or 383.
