// Earth & Beyond client (reconstruction): app\Client\co_player_relationship.cpp. Notes at the end of the file.
#include "sclient.h"
#include "co.h"
#include "..\packets\pk_player_object_relationship.h"
#include "..\shared\g_assert.h"
#include "../shared/auxdata/auxdata.h"
#include "shared/auxdata/aux_group.h"
#include "..\..\wwlib\inisup.h"
#include "..\..\wwlib\ini.h"
#include <string>
#include <hash_map.h>
void Unknown_70CC40(SpaceClientClass *sclient, PlayerObjectRelationshipPacket *packet);	// NAME 1 [Unknown_70CC40, sclient, packet]: cpacket.cpp's RELATIONSHIP 137 handler
void Unknown_70CC90(SpaceClientClass *sclient, PlayerObjectReactionUpdatePacket *packet);	// NAME 1 [Unknown_70CC90, sclient, packet]: cpacket.cpp's 138 handler
void Unknown_70CD50(SpaceClientClass *sclient, PlayerObjectIsAttackingUpdatePacket *packet);	// NAME 1 [Unknown_70CD50, sclient, packet]: cpacket.cpp's ATTACKER_UPDATES 139 handler
void Unknown_70A7E0(const std::string &ini);	// NAME 1 [Unknown_70A7E0]: sclient.cpp's name ('gutter_color.ini')
#include "..\shared\message.h"
#include "..\shared\strconv_lib.h"
#include "..\shared\auth_product.h"
// One gutter colour: the ini's <name>1 and <name>2 entries (0.66 grey when missing; 0x18 bytes)
#include "co_player_relationship.h"






















std::hash_map<std::string, RelationshipColorData> GutterColors;	// 0xBE70E8 (constructor 0x70CE50, destructor 0x709F40) by ini section  // NAME 2 builder; was GutterColorMap: order-fit, 34 names tried; what it holds

RelationshipColorData::RelationshipColorData(const INISection &section)
{
	Read_Color(section, std::string("Target"), Target);
	Read_Color(section, std::string("Mouse"), Mouse);
	Read_Color(section, std::string("NotTarget"), NotTarget);
	Read_Color(section, std::string("JumpStart"), JumpStart);
}


void RelationshipColorData::Read_Color(const INISection &section, const std::string &name, GutterColorStruct &color)
{
	std::string color_1_name = name + "1";
	std::string color_2_name = name + "2";
	INIEntry *color_1_entry = section.Find_Entry(color_1_name.c_str());	// NAME 2 builder
	INIEntry *color_2_entry = section.Find_Entry(color_2_name.c_str());	// NAME 2 builder
	if (color_2_entry == NULL) {
		color_2_entry = color_1_entry;
	}
	FAIL_IF(!color_1_entry) {
		color.first.Set(0.66f, 0.66f, 0.66f);
		color.second.Set(0.66f, 0.66f, 0.66f);
		return;
	}

	Vector3 color_1;
	Vector3 color_2;
	bool color_1_result = String_To_Value(color_1_entry->Value, &color_1);
	bool color_2_result = String_To_Value(color_2_entry->Value, &color_2);

	G_ASSERT(color_1_result && color_2_result);
	color = GutterColorStruct(color_1, color_2);
}

RelationshipColorData RelationshipColorData::Get_Default_Color()
{
	static RelationshipColorData relationship_color;	// 0xBE6D10 (guard 0xBE7100)  // NAME 2 builder; was default_colors: order-fit, 33 names tried; the colour set a failed lookup gets
	return(relationship_color);
}

RelationshipColorData::RelationshipColorData() : Target(Vector3(0.66f, 0.66f, 0.66f), Vector3(0.66f, 0.66f, 0.66f)), Mouse(Vector3(0.66f, 0.66f, 0.66f), Vector3(0.66f, 0.66f, 0.66f)),
	NotTarget(Vector3(0.66f, 0.66f, 0.66f), Vector3(0.66f, 0.66f, 0.66f)) {}






void Unknown_70A7E0(const std::string &filename)
{
	INIClass ini;

	FAIL_IF(!ini.Load(filename.c_str())) {
		Message_Error("", "Relationship", __FILE__, __LINE__, "Failed to load gutter color ini (%s)", filename.c_str());
		return;
	}

	for (INISection *section = ini.Get_Section_List().First_Valid(); section != 0; section = section->Next_Valid()) {
		RelationshipColorData colors(*section);	// NAME 2 builder
		std::string name = section->Section;
		GutterColors[name] = colors;
	}
}


void Unknown_70AD70()	// NAME 1 [Unknown_70AD70]: sclient.cpp's name (it empties the table)
{
	GutterColors.clear();
}
RelationshipColorData Unknown_70ADF0(const std::string &name)	// NAME 2 builder [Unknown_70ADF0 1 neutral, name 2]: the colours of an ini section (no direct caller; inlined by the relationship lookups)
{
	std::hash_map<std::string, RelationshipColorData>::iterator it = GutterColors.find(name);	// NAME 2 builder
	if (it == GutterColors.end()) {
		Message_Error("", "Relationship", __FILE__, __LINE__, "Failed to lookup gutter color %s", name.c_str());
		return(RelationshipColorData::Get_Default_Color());
	} return((*it).second);
}


bool Pick_Neutral_Relationship_Data(SpaceClientClass *client, ClientObjectClass *object, RelationshipColorData &colors);	// NAME 2 builder [client 2, object 2, colors 2]; was Unknown_70B450: order-fit
bool Pick_Attacking_Relationship_Data(SpaceClientClass *client, ClientObjectClass *object, RelationshipColorData &colors);	// NAME 2 builder [client 2, object 2, colors 2]; was Unknown_70B790: order-fit
bool Pick_Group_Relationship_Data(SpaceClientClass *client, ClientObjectClass *object, RelationshipColorData &colors);	// 0x70BC30 'Group'  // NAME 2 builder [client 2, object 2, colors 2]; was Unknown_70BC30: order-fit
bool Pick_PVP_Enemy_Relationship_Data(SpaceClientClass *client, ClientObjectClass *object, RelationshipColorData &colors);	// NAME 2 builder [client 2, object 2, colors 2]; was Unknown_70BF90: order-fit
bool Pick_Player_Relationship_Data(SpaceClientClass *client, ClientObjectClass *object, RelationshipColorData &colors);	// NAME 2 builder [client 2, object 2, colors 2]; was Unknown_70C2A0: order-fit
void Pick_By_Reaction(SpaceClientClass *client, ClientObjectClass *object, RelationshipColorData &colors);	// 0x70C5D0 by reaction: 'KOS', 'Shun', 'Friendly', 'Adore'  // NAME 2 builder [client 2, object 2, colors 2]; was Unknown_70C5D0: order-fit

RelationshipColorData Unknown_70B0A0(SpaceClientClass *client, ClientObjectClass *object)	// NAME 1 [Unknown_70B0A0]: the gutter colours of an object (radar_data.cpp's callers)
{
	RelationshipColorData colors;	// NAME 2 builder
	if (Pick_Neutral_Relationship_Data(client, object, colors)) return(colors);
	if (Pick_Attacking_Relationship_Data(client, object, colors)) return(colors);
	if (Pick_Group_Relationship_Data(client, object, colors)) return(colors);
	if (Pick_PVP_Enemy_Relationship_Data(client, object, colors)) return(colors);
	if (Pick_Player_Relationship_Data(client, object, colors)) return(colors);
	Pick_By_Reaction(client, object, colors);
	return(colors);
}

bool Unknown_70B3D0(ClientObjectClass *object)	// NAME 1 [Unknown_70B3D0]: false for the seven object types Neutral skips (0x7C4940's caller)
{
	bool result;	// NAME 2 builder
	switch (object->Type) { case OBJECT_TYPE_NPC: case OBJECT_TYPE_PC: case OBJECT_TYPE_CAPITAL: case OBJECT_TYPE_GATE: case OBJECT_TYPE_STARBASE: case OBJECT_TYPE_TURRET: case OBJECT_TYPE_UNKNOWN_33: result = false; break; default: result = true; break; }
	return(result);
}

// 0x70B450 (the client calls the name string's assign out of line and copies the colours inline: 0x70B3D0's switch, inlined, spends before it)
bool Pick_Neutral_Relationship_Data(SpaceClientClass *client, ClientObjectClass *object, RelationshipColorData &colors)	// NAME 2 builder: order-fit, about 60,000 verb and noun patterns over the six checks; 'Neutral' unless the object's type is one of seven
{
	if (!Unknown_70B3D0(object)) return(false);



	static RelationshipColorData neutral = Unknown_70ADF0(std::string("Neutral"));	// 0xBE6E30 (guard 0xBE7101)  // NAME 2 builder: order-fit, 11 names tried; what it holds
	colors = neutral;
	return(true);
}

bool Pick_Attacking_Relationship_Data(SpaceClientClass *client, ClientObjectClass *object, RelationshipColorData &colors)	// NAME 2 builder: order-fit, about 60,000 verb and noun patterns over the six checks; 'Attacking' while the relationship says so
{
	if (!object->Relationship.IsAttacking) return(false);
	static RelationshipColorData attacking_gutter_colors = Unknown_70ADF0(std::string("Attacking"));	// NAME 2 builder; was attacking: order-fit, 11 names tried; what it holds
	colors = attacking_gutter_colors;
	return(true);
}






























// 0x70BAC0: GroupInfo through auxdata.h's set find typed DeltaGroupContainer (its Cast is 0x598D80, out of line), the ids read through Get_Value() / Get_Game_ID()




bool Unknown_70BAC0(SpaceClientClass *client, ClientObjectClass *object)	// NAME 1 [Unknown_70BAC0]: the object is a player in the client's group (GroupInfo.Members' game ids)
{
	if (object->Type == OBJECT_TYPE_PC) {
		AuxDataClass *aux_data = (AuxDataClass *)client->AuxData;	// NAME 5 assert: 0x70BAC0's FAIL_IF '!aux_data'
		FAIL_IF(!aux_data) return(false);
		const DeltaGroupContainer *group_data = Find_Valid<DeltaGroupContainer>(aux_data, "GroupInfo");  // NAME 2 builder

		FAIL_IF(!group_data) return(false);
		int count = group_data->Members.Items.size();	// NAME 2 builder
		for (int i = 0; i < count; i++) {
			if (((DeltaGroupMember *)group_data->Members.Items[i])->GameID.Get_Value() == object->Get_Game_ID()) return(true);
		}
	}
	return(false);
}
bool Pick_Group_Relationship_Data(SpaceClientClass *client, ClientObjectClass *object, RelationshipColorData &colors)	// NAME 2 builder: order-fit, about 60,000 verb and noun patterns over the six checks; 'Group' for a member of the client's group
{
	if (Unknown_70BAC0(client, object)) {
		static RelationshipColorData group = Unknown_70ADF0(std::string("Group"));	// NAME 3 agree qwen+sonnet: what it holds
		colors = group;
		return(true);
	} return(false);
}
bool Unknown_70BF60(SpaceClientClass *client, ClientObjectClass *object)	// NAME 1 [Unknown_70BF60]: type 1 and SpaceClientClass's PvP test 0x74D780 (no direct caller; inlined by 0x70BF90)
{
	if (object->Type != OBJECT_TYPE_PC) return(false);
	return(client->Is_PVP_Attackable(object));
}
bool Pick_PVP_Enemy_Relationship_Data(SpaceClientClass *client, ClientObjectClass *object, RelationshipColorData &colors)	// NAME 2 builder: order-fit, about 60,000 verb and noun patterns over the six checks; 'PVPAttackable' when 0x70BF60 says so
{
	if (Unknown_70BF60(client, object)) {
		static RelationshipColorData pvp_relationship_data = Unknown_70ADF0(std::string("PVPAttackable"));	// NAME 2 builder; was pvp_attackable: order-fit, 11 names tried; what it holds
		colors = pvp_relationship_data;
		return(true);
	} return(false);
}

bool Pick_Player_Relationship_Data(SpaceClientClass *client, ClientObjectClass *object, RelationshipColorData &colors)	// NAME 2 builder: order-fit, about 60,000 verb and noun patterns over the six checks; 'Player' for type 1
{
	if (object->Type != OBJECT_TYPE_PC) { return(false); }
	static RelationshipColorData player_colors = Unknown_70ADF0(std::string("Player"));	// NAME 2 builder; was player: order-fit, 11 names tried; what it holds
	colors = player_colors;
	return(true);
}





































void Pick_By_Reaction(SpaceClientClass *client, ClientObjectClass *object, RelationshipColorData &colors)	// NAME 2 builder: order-fit, 22 names tried; the colours of the object's reaction
{
	static RelationshipColorData kos = Unknown_70ADF0(std::string("KOS"));	// 0xBE7018  // NAME 2: what it holds
	static RelationshipColorData shun_color_data = Unknown_70ADF0(std::string("Shun"));	// 0xBE6DD0  // NAME 2 builder; was shun: order-fit, 11 names tried; what it holds
	static RelationshipColorData friendly_color_data = Unknown_70ADF0(std::string("Friendly"));	// 0xBE6D70  // NAME 2 builder; was friendly: order-fit, 11 names tried; what it holds
	static RelationshipColorData adore_color = Unknown_70ADF0(std::string("Adore"));	// 0xBE6E90  // NAME 2 builder; was adore: order-fit, 11 names tried; what it holds
	switch (object->Relationship.Reaction) {
		case 0:
			colors = kos;
			break;
		case 2:
			colors = friendly_color_data;
			break;
		case 3:
			colors = adore_color;
			break;
		default:
			G_ASSERT(0);
		case 1:
			colors = shun_color_data;
			break;
	}
}
void Unknown_70CC40(SpaceClientClass *sclient, PlayerObjectRelationshipPacket *packet)
{
	ClientObjectClass *object = sclient->Find_Object(packet->ObjectID);
	FAIL_IF(!object) return;
	object->Set_Relationship(packet->Relationship);
}

void Unknown_70CC90(SpaceClientClass *sclient, PlayerObjectReactionUpdatePacket *packet)
{
	ReactionUpdateIteratorClass *it = packet->Get_Iterator();
	while (!it->Is_Done()) {
		ReactionUpdateStruct update = it->Get();
		it->Next();
		ClientObjectClass *object = sclient->Find_Object(update.ObjectID);
		if (object == NULL) return;
		RelationshipClass relationship = object->Relationship;
		relationship.Reaction = update.Reaction;
		object->Set_Relationship(relationship);
	}
	delete it;
}

void Unknown_70CD50(SpaceClientClass *sclient, PlayerObjectIsAttackingUpdatePacket *packet)
{
	AttackerUpdateIteratorClass *it = packet->Get_Iterator();
	while (!it->Is_Done()) {
		int id = it->Get();
		it->Next();
		ClientObjectClass *object = sclient->Find_Object(id);
		if (object == NULL) return;
		RelationshipClass relationship = object->Relationship;
		relationship.IsAttacking = packet->Attacking;
		object->Set_Relationship(relationship);
	}
	delete it;
}

/*
**	Reconstruction notes
**
**	The object 0x709EA0-0x70DC00 (asserts' __FILE__ 'e:\build\beta\G\app\Client\co_player_relationship.cpp'):
**	the static initialisers 0x709EA0 (permstr.h's PermStringInit at 0xBE7078, through auxdata.h's name.h)
**	and 0x709EF0 (GutterColors, constructor 0x70CE50, destructor 0x709F40); gutter_color.ini's colour sets
**	(0x70A010 / 0x70A2E0, the loader 0x70A7E0 sclient.cpp calls, the lookup 0x70ADF0); the dispatcher 0x70B0A0
**	(radar_data.cpp's callers) over the checks Neutral (0x70B450), Attacking 0x70B790, Group 0x70BC30
**	(through 0x70BAC0, the GroupInfo aux-data test with asserts on lines 207 / 210 on SpaceClientClass's AuxData
**	+0x12C0; rtti.h's DeltaGroupContainer cast 0x598D80 out of line), PVPAttackable 0x70BF90 (through 0x70BF60),
**	Player 0x70C2A0 and the reaction colours 0x70C5D0;
**	the three packet handlers cpacket.cpp calls (0x70CC40, 0x70CC90, 0x70CD50) and the table's out-of-line
**	helpers (0x70CDF0-0x70DBC0); Neutral's type test 0x70B3D0 out of line (0x7C4940 calls it). Not counted: RelationshipColorData's operator= 0x70CAF0 (the client's window
**	runs on over the four statics' empty atexit destructors 0x70CBC0-0x70CC20), the copies 0x70AC60 / 0x70ACA0
**	and 0x70B390 (ambiguous: GutterColorStruct's copy, identical to 0x70AC60); the static initialisers (`_$E`, D94); GutterColors' destructor
**	0x709F40 and the finds 0x70D030 / 0x70D150 (exact, but 25 / 36 copies D80 can't tell apart); its constructor
**	0x70CE50 (the client inlines vector::size() in the buckets' reserve: inline budget, attempts.py show 0x70CE50).
**	Forms that mattered: GutterColors is a global (a file static's [8] reference was not matched); the set has
**	no destructor (a declared one gave the loader's local an EH state); the lookup tests the miss first with a
**	plain iterator and no dead read; PVPAttackable shares its `return false` tail. The handlers and checks read
**	the object's relationship at +0x12C / +0x130 (co.h's Relationship) through a cast, as co.cpp's 0x6FEEE0 does.
**	RelationshipColorData's default constructor 0x70A790 is defined after Get_Default_Color, where the client has it (PS, run
**	2026-11-18): defined first it led the object order, so permstr.h's static 0x709EA0 (CRT entry 550) had no exact
**	neighbour before the hash_map initialiser 0x709EF0, which it also fullmatches, and the CRT credit stayed open.
*/
// 0x70CBC0: the first of the four statics' empty atexit destructors (compiler-generated `_$E`, a lone ret; exact, objmatch USE_HELD_ORDER)
// 0x70CBE0: the second statics' empty atexit destructor (compiler-generated `_$E`; exact, objmatch USE_HELD_ORDER)
// 0x70CC00: the third statics' empty atexit destructor (compiler-generated `_$E`; exact, objmatch USE_HELD_ORDER)
// 0x70CC20: the fourth statics' empty atexit destructor (compiler-generated `_$E`; exact, objmatch USE_HELD_ORDER)
