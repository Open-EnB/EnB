// Earth & Beyond client (reconstruction)
// Can the client's shared code serve a server? A spawn made from nothing: the aux data roots, the policy, the
// encoder and the packet classes are app/'s; no captured message is an input. The packets are then read back
// as the client reads them (the factory 0x8696C0, the aux decode) and every field is compared.
//
//     auxspawn [-v]        (-v: the packets in hex)
//
// Part 1: the player and a target with hull and shields enter the world, then the target takes damage.
// Part 2: the same target code under the send policy EA's captures show (a base set for everyone, a second set
// for the viewer who targets the object): three of its messages must equal the captured EA ones byte for byte.
// One line per check, a summary, exit code 0 only when all pass.
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include "aux_roots.h"		// co.cpp's roots
#include "aux_roots_send.h"	// the Player root's tree (sclient.cpp's)
#include "aux_encoder.h"	// tests/auxreplay: the factory roots' policy and encode
#include "..\duration.h"
#include "stub_log.h"
#include "pkauxdata.h"	// (with app/packets/pk.h: a plain "pk.h" here is wwlib's)
#include "pkcreate.h"
#include "pkstart.h"
#include "pkship.h"
#include "pkavatar.h"
#include "pk_player_object_relationship.h"
#include "pk_sub_parts.h"
#include "pkcolorization.h"
#include "pkdecal.h"
#include "pksrvparameters.h"
#include "pkavatardesc.h"	// AVATAR_DESCRIPTION
#include "pkupdate.h"

// ------------------------------------------------------------------------- checks

static int Passed = 0;
static int Failed = 0;
static int Asserts = 0;			// any assert but the next one
static int ChannelAsserts = 0;	// VirtualPacketClass::Unknown_14: the server's channel hook, an assert in the client

static const int CHANNEL_HOOK_LINE = 1344;	// pk.cpp

void G_Assert_Report(const char *expr, const char *file, int line)
{
	if (line == CHANNEL_HOOK_LINE && strstr(file, "pk.cpp") != 0) {
		ChannelAsserts++;
		return;
	}
	Asserts++;
	printf("assert: %s (%s %d)\n", expr, file, line);
}

void Fail_If_Report(const char *expr, const char *file, int line)
{
	G_Assert_Report(expr, file, line);
}

static bool Check(bool ok, const char *what, const char *detail = "")
{
	printf("%s %s%s%s\n", ok ? "ok  " : "FAIL", what, *detail ? ": " : "", detail);
	if (ok) {
		Passed++;
	} else {
		Failed++;
	}
	return ok;
}

static std::string Hex(const void *data, int size)
{
	std::string out;
	for (int i = 0; i < size; i++) {
		char two[3];
		sprintf(two, "%02x", ((const unsigned char *)data)[i]);
		out += two;
	}
	return out;
}

// ------------------------------------------------------------------------- the wire

// What a server would hand its connection, in order: each message with its header
static std::vector<std::string> Wire;
static bool Verbose = false;

// The bytes the connection sends of a raw message (UDPConnectionClass: Header.Size of them, whatever Encode wrote).
// AVATAR_DESCRIPTION writes fewer than its Get_Data_Size says; the tail the client sends as it is, here zeros.
static std::string Message(VirtualPacketClass &packet)
{
	PacketClass *raw = packet.Encode();
	std::string message((const char *)&raw->Header, sizeof(raw->Header));
	message.append(raw->Data.Buffer, raw->Data.Size);
	message.resize(raw->Header.Size, 0);
	delete raw;
	return message;
}

static void Send(VirtualPacketClass &packet)
{
	Wire.push_back(Message(packet));
}

static void Send_Aux(int game_id, LinearBuffer *update)
{
	if (update != 0) {
		AuxDataPacketClass packet(game_id, update->Buffer, update->Size);
		Send(packet);
		delete update;
	}
}

static int Opcode(const std::string &message)
{
	return ((const PacketHeaderClass *)message.data())->Opcode;
}

static std::string Payload_Hex(const std::string &message)
{
	return Hex(message.data() + sizeof(PacketHeaderClass), message.size() - sizeof(PacketHeaderClass));
}

// A message read as the client reads it: the factory makes the packet with its raw constructor; what that packet
// encodes must be the message again.
static VirtualPacketClass *Receive(const std::string &message, const char *name)
{
	char what[128];
	sprintf(what, "packet 0x%04X %s decodes and re-encodes (%d bytes)", Opcode(message), name, message.size());
	if (Verbose) {
		printf("     %s\n", Payload_Hex(message).c_str());
	}
	VirtualPacketClass *packet = Unknown_Create_Packet((void *)message.data());
	if (packet == 0) {
		Check(false, what, "the factory made no packet");
		return 0;
	}
	Check(Message(*packet) == message, what);
	return packet;
}

// AuxDataPacketClass::Process_Packet's decode (0x7364C0), without its client
static bool Decode_Aux(const std::string &message, const char *name, int game_id, AuxDataClass *root, const DurationClass &base)
{
	AuxDataPacketClass *packet = (AuxDataPacketClass *)Receive(message, name);
	if (packet == 0 || packet->GameID != game_id) {
		return Check(false, name, "the packet's game id");
	}
	LinearBuffer buf(packet->Data, packet->Size, 0x400, false);
	int form = packet->Data[0];
	bool result = root->Decode(buf, base);
	bool ok = (form ? !result : result) && buf.Get_Position() == buf.Size;
	char detail[64];
	sprintf(detail, "%s form, %d of %d bytes read", form ? "tree" : "record", buf.Get_Position(), buf.Size);
	delete packet;
	return Check(ok, name, detail);
}

// ------------------------------------------------------------------------- trees

static void Leaves(DeltaItem *item, std::vector<DeltaItem *> &out)
{
	DeltaContainer *container = item->As_Container();
	if (container == 0) {
		out.push_back(item);
		return;
	}
	for (unsigned int i = 0; i < container->Get_Size(); i++) {
		Leaves(container->Items[i], out);
	}
}

static std::string Value(DeltaItem *leaf)
{
	LinearBuffer buf(0x100, 0x100);
	leaf->Write(buf);
	return Hex(buf.Buffer, buf.Size);
}

// Every leaf the server set is set in the client's tree with its value (one line each); every other one has the
// server's value too (its default; one line for all)
static void Compare(const char *name, AuxDataClass *server, AuxDataClass *client)
{
	std::vector<DeltaItem *> ours, theirs;
	Leaves(server, ours);
	Leaves(client, theirs);
	if (!Check(ours.size() == theirs.size(), name, "the trees have the same fields")) {
		return;
	}
	int others = 0, wrong = 0;
	for (size_t i = 0; i < ours.size(); i++) {
		std::string sent = Value(ours[i]), got = Value(theirs[i]);
		if (ours[i]->Is_Valid()) {
			std::string what = std::string(name) + " " + (strchr(ours[i]->FullName.Get_String(), '.') + 1);
			Check(theirs[i]->Is_Changed() && sent == got, what.c_str(), got.c_str());
		} else if (strstr(ours[i]->FullName.Get_String(), "GuildTagColor") == 0) {	// (a Vector3 field has no default: Vector3() sets nothing)
			others++;
			if (sent != got) {
				wrong++;
				printf("     %s: server %s, client %s\n", ours[i]->FullName.Get_String(), sent.c_str(), got.c_str());
			}
		}
	}
	char detail[96];
	sprintf(detail, "%d fields never set, %d differ from the server's default", others, wrong);
	Check(wrong == 0, name, detail);
}

// The fields a message carried: the client's frame step (Clear_Changed) first takes up what came before it
static std::string Changed_Fields(AuxDataClass *client)
{
	std::vector<DeltaItem *> leaves;
	Leaves(client, leaves);
	std::string out;
	for (size_t i = 0; i < leaves.size(); i++) {
		if (leaves[i]->Is_Changed()) {
			out += (out.empty() ? "" : " ") + std::string(strchr(leaves[i]->FullName.Get_String(), '.') + 1);
		}
	}
	return out;
}

// ------------------------------------------------------------------------- the server's side

// A factory root with what it takes to send it to one viewer
struct ServerObject
{
	ServerObject(int game_id, PolicyRuleSetClass *rules, PolicyRuleSetClass *more_rules = 0) : GameID(game_id), Root(game_id), Changes(&Root)
	{
		Policy.Add(rules);
		if (more_rules != 0) {
			Policy.Add(more_rules);
		}
		State = Policy.Create_State(0, 0);
		Policy.Bind(State, &Root);
	}
	~ServerObject() { delete State; }

	LinearBuffer *Encode(unsigned int time) { return ::Encode_Changes(&Root, &Policy, &Changes, time); }

	// After a condition of the policy moved: the sets' state again, the excluded fields back in the count, and
	// an encode that does not ask for a changed field (Encode_Changes does: a set switched off changes none)
	LinearBuffer *Encode_Policy_Change(unsigned int time)
	{
		Policy.Bind(State, &Root);
		Changes.Include_All();
		Changes.Time = time;
		Changes.Scan();
		return Root.Encode(&Policy, &Changes);
	}

	int GameID;
	ShipAuxDataClass Root;
	PolicyClass Policy;
	PolicyStateClass *State;
	DeltaChangeTableClass Changes;
};

static const int PLAYER_ID = 0x02EA2B82;
static const int TARGET_ID = 0xA0FD;
static const int SECTOR_NUM = 4505;
static const int SHIP_TYPE_MOB = 0;		// CREATE's types with a Ship root (0x6F6000)
static const int SHIP_TYPE_PLAYER = 1;

static void Fill_Player(PlayerAuxDataClass &player)
{
	player.Money.Set_Value(MoneyType(250000));
	player.XPDebt.Set_Value(1200);
	DeltaItemContainer *item = player.SecureInventory.Get_Item(0);
	item->ItemTemplateID.Set_Value(7745);
	item->StackCount.Set_Value(2);
	player.RPGInfo.Race.Set_Value((RaceType)1);
	player.RPGInfo.Profession.Set_Value((ProfessionType)1);
	player.RPGInfo.SkillPoints.Set_Value(2);
	player.RPGInfo.TotalSkillPoints.Set_Value(279);
	player.RPGInfo.CombatExp.Set_Value(0.25f);
	player.RPGInfo.CombatLevel.Set_Value(50);
	player.RPGInfo.TradeLevel.Set_Value(50);
	player.RPGInfo.ExploreLevel.Set_Value(47);
	DeltaFaction *faction = player.Reputation.Faction.Get_Item(0);
	faction->Name.Set("GC");
	faction->Reaction.Set_Value(11000.0f);
	faction->Order.Set_Value(17);
	player.RegistrationStarbase.Set("Mercury Station");
	player.SectorName.Set("Glory's Orbit (Beta Hydri System)");
	player.SectorNum.Set_Value(SECTOR_NUM);
	player.GroupInfo.AllowGroupInvite.Set_Value(true);
}

static void Fill_Ship(ShipAuxDataClass &ship, const char *name, float hull, float shield, float shield_percent, float recharge, int level, const DurationClass &time)
{
	ship.Name.Set(name);
	ship.HullPoints.Set_Value(hull);
	ship.MaxHullPoints.Set_Value(hull);
	ship.MaxShieldPower.Set_Value(shield);
	ship.ShieldPercent.Set(shield_percent, recharge, time);
	ship.CombatLevel.Set_Value(level);
}

static void Send_Position(int game_id, unsigned int time, const Vector3 &position, unsigned int movement_id)
{
	AdvancedPositionalUpdatePacketClass update(0, game_id, time, position, Quaternion(0.0f, 0.0f, 0.0f, 1.0f), 0.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 0.0f, Vector3(0.0f, 0.0f, 0.0f), 0.0f, 0.0f, 0.0f, movement_id, 500);
	Send(update);
}

static void Send_Create(int game_id, short base_asset, int type, float scale, int reaction)
{
	CreatePacketClass create(game_id, base_asset, type, scale, 0, Vector3(0.0f, 0.0f, 0.0f), -1);
	Send(create);
	if (type == SHIP_TYPE_PLAYER) {
		return;		// its relationship comes after its looks
	}
	RelationshipClass relationship;
	relationship.Reaction = (MOBReactionEnum)reaction;
	PlayerObjectRelationshipPacket packet(game_id, -1, relationship, 0);
	Send(packet);
}

// ------------------------------------------------------------------------- part 1

static void Spawn_And_Damage()
{
	printf("-- part 1: the player and a target enter the world\n");
	const unsigned int now = 600000;			// the server's clock, milliseconds
	const float recharge = 0.0001f;				// a shield's share per millisecond
	DurationClass time(now);
	PlayerAuxDataClass player;
	Fill_Player(player);
	ServerObject ship(PLAYER_ID, new HarnessIncludeFieldsClass);
	Fill_Ship(ship.Root, "Heidl", 12000.0f, 5000.0f, 1.0f, recharge, 50, time);
	ship.Root.Owner.Set("Heidl");
	ship.Root.MaxSpeed.Set_Value(400.0f);
	ServerObject target(TARGET_ID, new HarnessIncludeFieldsClass);
	Fill_Ship(target.Root, "Tour Boat", 1800.0f, 900.0f, 0.75f, recharge, 12, time);

	// EA's order (alex3, messages 237-895): the Player root, the own ship with its looks, the other objects, the
	// sector's parameters, START
	Send_Aux(0, player.Encode_Changes(now));
	Send_Create(PLAYER_ID, 0x0645, SHIP_TYPE_PLAYER, 1.0f, 3);
	{
		SubPartsPacket parts(PLAYER_ID);
		parts.Add_Sub_Part("~01", 1629);
		parts.Add_Sub_Part("~02", 1662);
		Send(parts);
		ClientAvatarPacketClass avatar(PLAYER_ID);
		Send(avatar);
		ClientShipPacketClass client_ship(PLAYER_ID);
		Send(client_ship);
		AvatarDescriptionClass looks;
		looks.Set_First_Name("Heidl", false);
		AvatarDescPacketClass description(PLAYER_ID, &looks);
		Send(description);
		ColorizationHalfStruct half;
		half.Unknown00 = -1;
		half.Unknown04 = Vector3(0.25f, 0.5f, 0.75f);
		std::vector<ColorizationRegionStruct> regions(2, ColorizationRegionStruct(half, half));
		ColorizationPacketClass colors(PLAYER_ID, regions);
		Send(colors);
		DecalPacketClass::DecalStruct decal;
		decal.Unknown00 = 1;
		decal.Unknown04 = 13;
		decal.Unknown08 = Vector4(1.0f, 1.0f, 1.0f, 1.0f);
		DecalPacketClass decals(PLAYER_ID, std::vector<DecalPacketClass::DecalStruct>(1, decal));
		Send(decals);
		NameDecalPacketClass name_decal(PLAYER_ID, "Heidl", Vector3(1.0f, 1.0f, 1.0f));
		Send(name_decal);
		RelationshipClass relationship;
		relationship.Reaction = (MOBReactionEnum)3;
		PlayerObjectRelationshipPacket packet(PLAYER_ID, -1, relationship, 0);
		Send(packet);
	}
	Send_Position(PLAYER_ID, now, Vector3(205000.0f, -43000.0f, -1.75f), 3);
	Send_Aux(PLAYER_ID, ship.Encode(now));
	Send_Create(TARGET_ID, 0x0404, SHIP_TYPE_MOB, 0.2f, 1);
	Send_Aux(TARGET_ID, target.Encode(now));
	Send_Position(TARGET_ID, now, Vector3(205500.0f, -43000.0f, 0.0f), 1);
	ServerParametersPacketClass parameters(-2500.0f, 2500.0f, Vector2(-125000.0f, -150000.0f), Vector2(250000.0f, 100000.0f), 100000.0f,
		100000.0f, 0, false, false, false, 0.0f, 0.0f, 1.2f, true, 0.0001f, 9.3f, 9.3f, 0x01A6, SECTOR_NUM);
	Send(parameters);
	StartPacketClass start(0, PLAYER_ID);
	Send(start);

	static const struct
	{
		int Opcode;
		const char *Name;
	} ORDER[] = {
		{0x1B, "AUX_DATA Player"}, {0x04, "CREATE ship"}, {0xB4, "SUBPARTS"}, {0x37, "CLIENT_AVATAR"}, {0x47, "CLIENT_SHIP"},
		{0x61, "AVATAR_DESCRIPTION"}, {0x11, "COLORIZATION"}, {0x10, "DECAL"}, {0xB2, "NAME_DECAL"}, {0x89, "RELATIONSHIP ship"},
		{0x3E, "ADVANCED_POSITIONAL_UPDATE ship"}, {0x1B, "AUX_DATA ship"}, {0x04, "CREATE target"}, {0x89, "RELATIONSHIP target"},
		{0x1B, "AUX_DATA target"}, {0x3E, "ADVANCED_POSITIONAL_UPDATE target"}, {0x42, "SERVER_PARAMETERS"}, {0x05, "START"}
	};
	const size_t count = sizeof(ORDER) / sizeof(ORDER[0]);
	bool order = Wire.size() == count;
	for (size_t i = 0; order && i < count; i++) {
		order = Opcode(Wire[i]) == ORDER[i].Opcode;
	}
	if (!Check(order, "the spawn's 18 packets, in EA's order")) {
		return;
	}

	// The client: fresh roots, its own clock behind the server's by the offset Process_Packet passes
	const int offset = 100000;
	PlayerAuxDataClass client_player;
	ShipAuxDataClass client_ship(PLAYER_ID);
	ShipAuxDataClass client_target(TARGET_ID);
	for (size_t k = 0; k < count; k++) {
		switch (k) {
			case 0:
				if (Decode_Aux(Wire[k], ORDER[k].Name, 0, &client_player, DurationClass(0))) {
					Compare("Player", &player, &client_player);
				}
				continue;
			case 11:
				if (Decode_Aux(Wire[k], ORDER[k].Name, PLAYER_ID, &client_ship, DurationClass(0))) {
					Compare("own ship", &ship.Root, &client_ship);
				}
				continue;
			case 14:
				if (Decode_Aux(Wire[k], ORDER[k].Name, TARGET_ID, &client_target, DurationClass(0))) {
					Compare("target", &target.Root, &client_target);
				}
				continue;
		}
		VirtualPacketClass *packet = Receive(Wire[k], ORDER[k].Name);
		if (packet == 0) {
			continue;
		}
		switch (k) {
			case 1:
			case 12:
			{
				CreatePacketClass *create = (CreatePacketClass *)packet;
				bool own = k == 1;
				Check(create->GameID == (own ? PLAYER_ID : TARGET_ID) && create->BaseAsset == (own ? 0x0645 : 0x0404)
					&& create->Type == (own ? SHIP_TYPE_PLAYER : SHIP_TYPE_MOB) && create->Scale == (own ? 1.0f : 0.2f)
					&& create->HSV == Vector3(0.0f, 0.0f, 0.0f), ORDER[k].Name, "its fields");
				break;
			}
			case 2:
			{
				SubPartsPacket *parts = (SubPartsPacket *)packet;
				Check(parts->GameID == PLAYER_ID && parts->Get_Count() == 2 && parts->Get(1).Name == "~02" && parts->Get(1).Value == 1662,
					ORDER[k].Name, "its fields");
				break;
			}
			case 3:
				Check(((ClientAvatarPacketClass *)packet)->AvatarID == PLAYER_ID, ORDER[k].Name, "its fields");
				break;
			case 4:
				Check(((ClientShipPacketClass *)packet)->ShipID == PLAYER_ID, ORDER[k].Name, "its fields");
				break;
			case 5:
			{
				AvatarDescPacketClass *description = (AvatarDescPacketClass *)packet;
				Check(description->GameID == PLAYER_ID && description->Desc.Get_Full_Name().substr(0, 5) == "Heidl", ORDER[k].Name, "its fields");
				break;
			}
			case 6:
			{
				ColorizationPacketClass *colors = (ColorizationPacketClass *)packet;
				Check(colors->GameID == PLAYER_ID && colors->Regions.size() == 2
					&& colors->Regions[1].Secondary.Unknown04 == Vector3(0.25f, 0.5f, 0.75f), ORDER[k].Name, "its fields");
				break;
			}
			case 7:
			{
				DecalPacketClass *decals = (DecalPacketClass *)packet;
				Check(decals->GameID == PLAYER_ID && decals->Decals.size() == 1 && decals->Decals[0].Unknown04 == 13, ORDER[k].Name, "its fields");
				break;
			}
			case 8:
			{
				NameDecalPacketClass *decal = (NameDecalPacketClass *)packet;
				Check(decal->GameID == PLAYER_ID && strcmp(decal->Name, "Heidl") == 0 && decal->ColorRGB == Vector3(1.0f, 1.0f, 1.0f),
					ORDER[k].Name, "its fields");
				break;
			}
			case 9:
			case 13:
			{
				PlayerObjectRelationshipPacket *relationship = (PlayerObjectRelationshipPacket *)packet;
				Check(relationship->ObjectID == (k == 9 ? PLAYER_ID : TARGET_ID) && relationship->Relationship.Reaction == (k == 9 ? 3 : 1)
					&& !relationship->Relationship.IsAttacking, ORDER[k].Name, "its fields");
				break;
			}
			case 10:
			case 15:
			{
				AdvancedPositionalUpdatePacketClass *update = (AdvancedPositionalUpdatePacketClass *)packet;
				Check(update->GameID == (k == 10 ? PLAYER_ID : TARGET_ID) && update->TimeStamp == now
					&& update->Position.X == (k == 10 ? 205000.0f : 205500.0f) && update->Position.Y == -43000.0f
					&& update->Orientation.W == 1.0f && update->CurrentSpeed == 0.0f && update->MovementID == (unsigned int)(k == 10 ? 3 : 1)
					&& update->UpdatePeriod == 500, ORDER[k].Name, "its fields");
				break;
			}
			case 16:
			{
				ServerParametersPacketClass *sector = (ServerParametersPacketClass *)packet;
				Check(sector->ZBandMin == -2500.0f && sector->Max.X == 250000.0f && sector->FogFar == 100000.0f && sector->AutoLevel
					&& sector->BackdropBaseAsset == 0x01A6 && sector->SectorNum == (unsigned int)SECTOR_NUM, ORDER[k].Name, "its fields");
				break;
			}
			case 17:
				Check(((StartPacketClass *)packet)->PlayerID == PLAYER_ID, ORDER[k].Name, "its fields");
				break;
		}
		delete packet;
	}

	// What the client's target window would show
	char detail[96];
	float shield = client_target.ShieldPercent.Get_Value(DurationClass(now + 1000));
	sprintf(detail, "hull %.0f / %.0f, shield %.2f of %.0f", client_target.HullPoints.Get_Value(), client_target.MaxHullPoints.Get_Value(),
		shield, client_target.MaxShieldPower.Get_Value());
	Check(shield > 0.849f && shield < 0.851f, "target a second later: 0.75 and a second's recharge", detail);

	// Nothing changed: nothing to send
	Check(target.Encode(now + 1000) == 0, "no change, no update");

	// Damage two seconds in: hull and shield
	const unsigned int hit = now + 2000;
	Wire.clear();
	target.Root.HullPoints.Set_Value(1650.0f);
	target.Root.ShieldPercent.Set(0.5f, DurationClass(hit));
	Send_Aux(TARGET_ID, target.Encode(hit));
	client_target.Clear_Changed();
	if (Check(Wire.size() == 1, "damage: one update") && Decode_Aux(Wire[0], "AUX_DATA damage", TARGET_ID, &client_target, DurationClass(offset))) {
		std::string changed = Changed_Fields(&client_target);
		Check(changed == "ShieldPercent.EndTime ShieldPercent.StartValue HullPoints", "damage: only the hull and the shield's moved fields", changed.c_str());
		Check(client_target.HullPoints.Get_Value() == 1650.0f && client_target.MaxHullPoints.Get_Value() == 1800.0f, "damage: the hull");
		sprintf(detail, "%.2f at the hit", client_target.ShieldPercent.Get_Value(DurationClass(hit - offset)));
		Check(client_target.ShieldPercent.Get_Value(DurationClass(hit - offset)) == 0.5f, "damage: the shield, on the client's clock", detail);
	}
}

// ------------------------------------------------------------------------- part 2

// What EA sends everyone of another ship (read off the captures' spawn updates: the fields they list)
class OtherShipRuleSetClass : public PolicyConditionalSetClass
{
public:
	OtherShipRuleSetClass() : PolicyConditionalSetClass(Create_NEW((AuxDataRuleContext *)new IncludeRuleSet::Context))
	{
		static const char *const FIELDS[] = {
			"*.Name", "*.Owner", "*.Title", "*.Rank", "*.HullPoints", "*.MaxHullPoints", "*.IsCloaked", "*.IsCountermeasureActive",
			"*.IsIncapacitated", "*.IsOrganic", "*.IsInPVP", "*.IsRescueBeaconActive", "*.CombatLevel", "*.GlobalWarpState",
			"*.VisibleQuadrantDamagePercent", "*.DamageSpot", "*.DamageLine", "*.DamageBlotch", "*.Legos", "*.EngineThrustState",
			"*.EngineTrailType", "*.GuildName", "*.GuildRank", "*.GuildRankName", "*.SameGuildTagColor", "*.OtherGuildTagColor"
		};
		for (int i = 0; i < sizeof(FIELDS) / sizeof(FIELDS[0]); i++) {
			Add_Rule(AuxDataName(FIELDS[i]), INCLUDE, -1);
		}
	}
};

// What it adds for the viewer who has the ship targeted, and clears when the target is dropped
class TargetedShipRuleSetClass : public PolicyConditionalSetClass
{
public:
	TargetedShipRuleSetClass(PolicySwitchClass *targeted) : PolicyConditionalSetClass(Create_NEW((AuxDataRuleContext *)targeted))
	{
		static const char *const FIELDS[] = {
			"*.ShieldPercent", "*.MaxShieldPower", "*.InterruptibleAbilityName", "*.InterruptState", "*.InterruptibleActivationTime",
			"*.InterruptProgress", "*.FactionIdentifier"
		};
		for (int i = 0; i < sizeof(FIELDS) / sizeof(FIELDS[0]); i++) {
			Add_Rule(AuxDataName(FIELDS[i]), INCLUDE, -1);
		}
	}
};

static void Expect(const char *what, const char *captured)
{
	if (Check(Wire.size() == 1, what, "one update")) {
		std::string payload = Payload_Hex(Wire[0]);
		Check(payload == captured, what, payload.c_str());
	}
	Wire.clear();
}

static void Policy_As_EA()
{
	printf("-- part 2: EA's send policy, its messages byte for byte\n");
	Wire.clear();
	{
		PolicySwitchClass *targeted = new PolicySwitchClass;
		ServerObject boat(TARGET_ID, new OtherShipRuleSetClass, new TargetedShipRuleSetClass(targeted));
		boat.Root.Name.Set("Tour Boat");
		boat.Root.HullPoints.Set_Value(18.0f);
		boat.Root.MaxHullPoints.Set_Value(18.0f);
		boat.Root.CombatLevel.Set_Value(1);
		boat.Root.EngineThrustState.Set_Value(1);
		// EA's message carries the value 0: set, but Set_Value reports no change to the value the field has
		boat.Root.EngineTrailType.Set_Value(1);
		boat.Root.EngineTrailType.Set_Value(0);
		boat.Root.MaxShieldPower.Set_Value(900.0f);		// must not go out: not targeted
		Send_Create(TARGET_ID, 0x0404, SHIP_TYPE_MOB, 0.2f, 1);
		std::string create = Payload_Hex(Wire[0]), relationship = Payload_Hex(Wire[1]);
		Check(create == "fda00000cdcc4c3e040400000000000000000000000000", "CREATE is EA's (alex3, Tour Boat)", create.c_str());
		Check(relationship == "0000a0fd0100000000", "RELATIONSHIP is EA's", relationship.c_str());
		Wire.clear();
		Send_Aux(TARGET_ID, boat.Encode(1));
		Expect("spawn update is EA's (alex3 AUX_DATA 183)",
			"fda000003400011630004000000c800300be40f8c0070900546f757220426f617400009041000090410100000005050505050100000000000000");
	}
	{
		const int game_id = 0x02EA584D;
		const DurationClass time(0x7FE52E30);
		float recharge, power;
		memcpy(&recharge, "\xd9\xbe\x52\x36", 4);		// 0.0000031 per millisecond
		memcpy(&power, "\x00\x71\xce\x47", 4);			// 105698
		PolicySwitchClass *targeted = new PolicySwitchClass;
		ServerObject ship(game_id, new OtherShipRuleSetClass, new TargetedShipRuleSetClass(targeted));
		ship.Root.Name.Set("Alliance Operative");
		ship.Root.ShieldPercent.Set(1.0f, recharge, time);
		ship.Root.MaxShieldPower.Set_Value(power);
		ship.Root.FactionIdentifier.Set("Alliance");
		Send_Aux(game_id, ship.Encode(1));
		Wire.clear();
		targeted->Set(true);
		Send_Aux(game_id, ship.Encode_Policy_Change(2));
		Expect("targeted: the shields' update is EA's (alex3 AUX_DATA 3303)",
			"4d58ea022b0001060c0000000000200000000000007803302ee57fd9be52360000803f0071ce470800416c6c69616e6365");
		targeted->Set(false);
		Send_Aux(0x02EA23CB, ship.Encode_Policy_Change(3));
		Expect("target dropped: the clearing update is EA's (alex3 AUX_DATA 395)", "cb23ea020a0001080c00000000003e09");
	}
}

int main(int argc, char **argv)
{
	setvbuf(stdout, 0, _IONBF, 0);
	Verbose = argc > 1 && strcmp(argv[1], "-v") == 0;
	Spawn_And_Damage();
	Policy_As_EA();
	Check(Asserts == 0, "no assert");
	printf("note: the packets' value constructors asked the channel hook (VirtualPacketClass::Unknown_14, pk.cpp %d: an assert in the client) %d times\n",
		CHANNEL_HOOK_LINE, ChannelAsserts);
	printf("auxspawn: %d checks passed, %d failed\n", Passed, Failed);
	return Failed ? 1 : 0;
}
