// Earth & Beyond client (reconstruction): app\Client\co_player_relationship.cpp. Notes at the end of the file.
#include "sclient.h"
#include "co.h"
#include "..\packets\pk_player_object_relationship.h"
#include "..\shared\g_assert.h"
#include "..\shared\auxdata\auxdata.h"
#include "aux_group.h"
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


// Not the client's source (its sgistl form is unknown: P-L21-1, attempts row 0x71DCE0): the hashtable constructor flat gives the client's out-of-line hash_map() 0x70CE50 (reserve's size() inlined: the B form)
namespace std {
template<> inline hashtable<pair<std::string const, GutterColorsClass >, std::string, hash<std::string >, select1st<pair<std::string const, GutterColorsClass > >, equal_to<std::string >, allocator<GutterColorsClass > >::hashtable(size_type __n, const hasher &__hf, const key_equal &__eql) : _M_hash(__hf), _M_equals(__eql), _M_get_key(select1st<pair<std::string const, GutterColorsClass > >()), _M_buckets(), _M_num_elements(0) { const size_type __n_buckets = next_size(__n); _M_buckets.reserve(__n_buckets); _M_buckets.insert(_M_buckets.end(), __n_buckets, (_Node *)0); _M_num_elements = 0; }	// device (D302): inline-helper, holds 0x70CE50  // NAME 2 builder [hashtable, __n_buckets]: the SGI STL hashtable constructor's own names (libs/sgistl)
}
















std::hash_map<std::string, GutterColorsClass> GutterColorMap;	// 0xBE70E8 (constructor 0x70CE50, destructor 0x709F40) by ini section  // NAME 3 agree qwen+sonnet; was GutterColors: what it holds

GutterColorsClass::GutterColorsClass(INISection *section)
{
	Read_Color(section, std::string("Target"), Target);
	Read_Color(section, std::string("Mouse"), Mouse);
	Read_Color(section, std::string("NotTarget"), NotTarget);
	Read_Color(section, std::string("JumpStart"), JumpStart);
}


void GutterColorsClass::Read_Color(INISection *section, const std::string &name, GutterColorStruct &color)
{
	std::string color_1_name = name + "1";
	std::string color_2_name = name + "2";
	INIEntry *color_1_entry = section->Find_Entry(color_1_name.c_str());
	INIEntry *color_2_entry = section->Find_Entry(color_2_name.c_str());
	if (color_2_entry == NULL) {
		color_2_entry = color_1_entry;
	}
	FAIL_IF(!color_1_entry) {
		color.Color1.Set(0.66f, 0.66f, 0.66f);
		color.Color2.Set(0.66f, 0.66f, 0.66f);
		return;
	}

	Vector3 color_1;
	Vector3 color_2;
	bool color_1_result = String_To_Value(color_1_entry->Value, &color_1);
	bool color_2_result = String_To_Value(color_2_entry->Value, &color_2);

	G_ASSERT(color_1_result && color_2_result);
	color = GutterColorStruct(color_1, color_2);
}

GutterColorsClass Unknown_70A540()	// NAME 1 [Unknown_70A540]: the default colours by value
{
	static GutterColorsClass default_colors;	// 0xBE6D10 (guard 0xBE7100)  // NAME 3 agree qwen+sonnet; was defaults: what it holds
	return(default_colors);
}

GutterColorsClass::GutterColorsClass() : Target(Vector3(0.66f, 0.66f, 0.66f), Vector3(0.66f, 0.66f, 0.66f)), Mouse(Vector3(0.66f, 0.66f, 0.66f), Vector3(0.66f, 0.66f, 0.66f)),
	NotTarget(Vector3(0.66f, 0.66f, 0.66f), Vector3(0.66f, 0.66f, 0.66f)) {}






void Unknown_70A7E0(const std::string &filename)
{
	INIClass ini;

	FAIL_IF(!ini.Load(filename.c_str())) {
		Message_Error("", "Relationship", __FILE__, __LINE__, "Failed to load gutter color ini (%s)", filename.c_str());
		return;
	}

	for (INISection *section = ini.Get_Section_List().First_Valid(); section != 0; section = section->Next_Valid()) {
		GutterColorsClass colors(section);
		std::string name = section->Section;
		GutterColorMap[name] = colors;
	}
}


void Unknown_70AD70()	// NAME 1 [Unknown_70AD70]: sclient.cpp's name (it empties the table)
{
	GutterColorMap.clear();
}
GutterColorsClass Unknown_70ADF0(const std::string &name)	// NAME 1 [Unknown_70ADF0]: the colours of an ini section (no direct caller; inlined by the relationship lookups)
{
	std::hash_map<std::string, GutterColorsClass>::iterator it = GutterColorMap.find(name);
	if (it == GutterColorMap.end()) {
		Message_Error("", "Relationship", __FILE__, __LINE__, "Failed to lookup gutter color %s", name.c_str());
		return(Unknown_70A540());
	} return((*it).second);
}


bool Unknown_70B450(SpaceClientClass *client, ClientObjectClass *object, GutterColorsClass &colors);
bool Unknown_70B790(SpaceClientClass *client, ClientObjectClass *object, GutterColorsClass &colors);
bool Unknown_70BC30(SpaceClientClass *client, ClientObjectClass *object, GutterColorsClass &colors);	// 0x70BC30 'Group'  // NAME 1 [Unknown_70BC30]: neutral
bool Unknown_70BF90(SpaceClientClass *client, ClientObjectClass *object, GutterColorsClass &colors);
bool Unknown_70C2A0(SpaceClientClass *client, ClientObjectClass *object, GutterColorsClass &colors);
void Unknown_70C5D0(SpaceClientClass *client, ClientObjectClass *object, GutterColorsClass &colors);	// 0x70C5D0 by reaction: 'KOS', 'Shun', 'Friendly', 'Adore' (not rebuilt)  // NAME 1 [Unknown_70C5D0]: neutral

GutterColorsClass Unknown_70B0A0(SpaceClientClass *client, ClientObjectClass *object)	// NAME 1 [Unknown_70B0A0]: the gutter colours of an object (radar_data.cpp's callers)
{
	GutterColorsClass colors;
	if (Unknown_70B450(client, object, colors)) return(colors);
	if (Unknown_70B790(client, object, colors)) return(colors);
	if (Unknown_70BC30(client, object, colors)) return(colors);
	if (Unknown_70BF90(client, object, colors)) return(colors);
	if (Unknown_70C2A0(client, object, colors)) return(colors);
	Unknown_70C5D0(client, object, colors);
	return(colors);
}

bool Unknown_70B3D0(ClientObjectClass *object)	// NAME 1 [Unknown_70B3D0]: false for the seven object types Neutral skips (0x7C4940's caller)
{
	switch (object->Type) { case 0: case 1: case 2: case 11: case 12: case 28: case 33: return(false); }
	return(true);
}


// NOT EXACT: inline budget (the client calls the name string's assign and the copies out of line; attempts.py show 0x70B450)
bool Unknown_70B450(SpaceClientClass *client, ClientObjectClass *object, GutterColorsClass &colors)	// NAME 1 [Unknown_70B450]: 'Neutral' unless the object's type is one of seven
{
	if (!Unknown_70B3D0(object)) {
		return(false);
	}

	static GutterColorsClass neutral = Unknown_70ADF0(std::string("Neutral"));	// 0xBE6E30 (guard 0xBE7101)  // NAME 2: what it holds
	colors = neutral;
	return(true);
}

bool Unknown_70B790(SpaceClientClass *client, ClientObjectClass *object, GutterColorsClass &colors)	// NAME 1 [Unknown_70B790]: 'Attacking' while the relationship says so
{
	if (!object->Relationship.IsAttacking) return(false);
	static GutterColorsClass attacking = Unknown_70ADF0(std::string("Attacking"));	// NAME 3 agree qwen+sonnet: what it holds
	colors = attacking;
	return(true);
}





























// A field under root that is set (+0x70), else NULL: a wrapper over auxdata.h's lookup; the four dead size() reads spend the inline budget so rtti.h's cast stays out of line (0x598D80), as the client's (three are too few, six push the lookup out too)
template<class C> inline C *Unknown_Relationship_Find_Set_Field(DeltaContainer *root, const AuxDataName &name)	// NAME 1: neutral (D10)
{
	root->Children.size(); root->Children.size(); root->Children.size(); root->Children.size(); C *t = Unknown_Find_Field<C>(root, name);	// device (D302): dead-read x4, holds 0x70BAC0 (rtti.h's Cast 0x598D80 out of line; the shared set find in one call inlines it, res 5: B1 r1-r4)	// NAME 1 neutral [t 1]: the found field
	return((t && t->Is_Valid()) ? t : NULL);
}
bool Unknown_70BAC0(SpaceClientClass *client, ClientObjectClass *object)	// NAME 1 [Unknown_70BAC0]: the object is a player in the client's group (GroupInfo.Members' game ids)
{
	if (object->Type == 1) {
		DeltaContainer *aux_data = (DeltaContainer *)client->AuxData;	// NAME 5 assert: 0x70BAC0's FAIL_IF '!aux_data'
		FAIL_IF(!aux_data) return(false);
		DeltaGroupContainer *group_data = (DeltaGroupContainer *)Unknown_Relationship_Find_Set_Field<DeltaContainer>(aux_data, "GroupInfo");  // NAME 2 builder

		FAIL_IF(!group_data) return(false);
		int count = group_data->Members.Children.size();
		for (int i = 0; i < count; i++) {
			if (((DeltaGroupMember *)group_data->Members.Children[i])->GameID.Value == object->GameID) return(true);
		}
	}
	return(false);
}
bool Unknown_70BC30(SpaceClientClass *client, ClientObjectClass *object, GutterColorsClass &colors)	// NAME 1 [Unknown_70BC30]: 'Group' for a member of the client's group
{
	if (Unknown_70BAC0(client, object)) {
		static GutterColorsClass group = Unknown_70ADF0(std::string("Group"));	// NAME 3 agree qwen+sonnet: what it holds
		colors = group;
		return(true);
	} return(false);
}
bool Unknown_70BF60(SpaceClientClass *client, ClientObjectClass *object)	// NAME 1 [Unknown_70BF60]: type 1 and SpaceClientClass's PvP test 0x74D780 (no direct caller; inlined by 0x70BF90)
{
	if (object->Type != 1) return(false);
	return(client->Is_PVP_Attackable(object));
}
bool Unknown_70BF90(SpaceClientClass *client, ClientObjectClass *object, GutterColorsClass &colors)	// NAME 1 [Unknown_70BF90]: 'PVPAttackable' when 0x70BF60 says so
{
	if (Unknown_70BF60(client, object)) {
		static GutterColorsClass pvp_attackable = Unknown_70ADF0(std::string("PVPAttackable"));	// NAME 3 agree qwen+sonnet: what it holds
		colors = pvp_attackable;
		return(true);
	} return(false);
}

bool Unknown_70C2A0(SpaceClientClass *client, ClientObjectClass *object, GutterColorsClass &colors)	// NAME 1 [Unknown_70C2A0]: 'Player' for type 1
{
	if (object->Type != 1) return(false);
	static GutterColorsClass player = Unknown_70ADF0(std::string("Player"));	// NAME 3 agree qwen+sonnet; was player_colors: what it holds
	colors = player;
	return(true);
}





































void Unknown_70C5D0(SpaceClientClass *client, ClientObjectClass *object, GutterColorsClass &colors)
{
	static GutterColorsClass kos = Unknown_70ADF0(std::string("KOS"));	// 0xBE7018  // NAME 2: what it holds
	static GutterColorsClass shun = Unknown_70ADF0(std::string("Shun"));	// 0xBE6DD0  // NAME 2: what it holds
	static GutterColorsClass friendly = Unknown_70ADF0(std::string("Friendly"));	// 0xBE6D70  // NAME 3 agree qwen+sonnet: what it holds
	static GutterColorsClass adore = Unknown_70ADF0(std::string("Adore"));	// 0xBE6E90  // NAME 3 agree qwen+sonnet: what it holds
	switch (object->Relationship.Reaction) {
		case 0:
			colors = kos;
			break;
		case 2:
			colors = friendly;
			break;
		case 3:
			colors = adore;
			break;
		default:
			G_ASSERT(0);
		case 1:
			colors = shun;
			break;
	}
}
void Unknown_70CC40(SpaceClientClass *sclient, PlayerObjectRelationshipPacket *packet)
{
	ClientObjectClass *object = sclient->Find_Object(packet->ObjectID);
	FAIL_IF(!object) return;
	object->Unknown_6FEEE0(packet->Relationship);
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
		object->Unknown_6FEEE0(relationship);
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
		object->Unknown_6FEEE0(relationship);
	}
	delete it;
}

/*
**	Reconstruction notes
**
**	The object 0x709EA0-0x70DC00 (asserts' __FILE__ 'e:\build\beta\G\app\Client\co_player_relationship.cpp'):
**	the static initialisers 0x709EA0 (permstr.h's PermStringInit at 0xBE7078, through auxdata.h's name.h)
**	and 0x709EF0 (GutterColorMap, constructor 0x70CE50, destructor 0x709F40); gutter_color.ini's colour sets
**	(0x70A010 / 0x70A2E0, the loader 0x70A7E0 sclient.cpp calls, the lookup 0x70ADF0); the dispatcher 0x70B0A0
**	(radar_data.cpp's callers) over the checks Neutral (NOT EXACT 0x70B450), Attacking 0x70B790, Group 0x70BC30
**	(through 0x70BAC0, the GroupInfo aux-data test with asserts on lines 207 / 210 on SpaceClientClass's AuxData
**	+0x12C0; rtti.h's DeltaContainer cast 0x598D80 out of line), PVPAttackable 0x70BF90 (through 0x70BF60),
**	Player 0x70C2A0 and the reaction colours 0x70C5D0;
**	the three packet handlers cpacket.cpp calls (0x70CC40, 0x70CC90, 0x70CD50) and the table's out-of-line
**	helpers (0x70CDF0-0x70DBC0); Neutral's type test 0x70B3D0 out of line (0x7C4940 calls it). Not counted: GutterColorsClass's operator= 0x70CAF0 (the client's window
**	runs on over the four statics' empty atexit destructors 0x70CBC0-0x70CC20), the copies 0x70AC60 / 0x70ACA0
**	and 0x70B390 (ambiguous: GutterColorStruct's copy, identical to 0x70AC60); the static initialisers (`_$E`, D94); GutterColorMap' destructor
**	0x709F40 and the finds 0x70D030 / 0x70D150 (exact, but 25 / 36 copies D80 can't tell apart); its constructor
**	0x70CE50 (the client inlines vector::size() in the buckets' reserve: inline budget, attempts.py show 0x70CE50).
**	Forms that mattered: GutterColorMap is a global (a file static's [8] reference was not matched); the set has
**	no destructor (a declared one gave the loader's local an EH state); the lookup tests the miss first with a
**	plain iterator and no dead read; PVPAttackable shares its `return false` tail. The handlers and checks read
**	the object's relationship at +0x12C / +0x130 (co.h's Relationship) through a cast, as co.cpp's 0x6FEEE0 does.
**	GutterColorsClass's default constructor 0x70A790 is defined after Unknown_70A540, where the client has it (PS, run
**	2026-11-18): defined first it led the object order, so permstr.h's static 0x709EA0 (CRT entry 550) had no exact
**	neighbour before the hash_map initialiser 0x709EF0, which it also fullmatches, and the CRT credit stayed open.
*/
// 0x70CBC0: the first of the four statics' empty atexit destructors (compiler-generated `_$E`, a lone ret; exact, objmatch USE_HELD_ORDER)
// 0x70CBE0: the second statics' empty atexit destructor (compiler-generated `_$E`; exact, objmatch USE_HELD_ORDER)
// 0x70CC00: the third statics' empty atexit destructor (compiler-generated `_$E`; exact, objmatch USE_HELD_ORDER)
// 0x70CC20: the fourth statics' empty atexit destructor (compiler-generated `_$E`; exact, objmatch USE_HELD_ORDER)
