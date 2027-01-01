// Earth & Beyond client (reconstruction)
// Original location: e:\build\beta\G\app\client\client.cpp (client 0x726100-0x728450). ClientClass (client.h). The asserts sit on the client's lines (D25). Notes at the end.
#include <windows.h>
#include <mmsystem.h>
#include "client.h"
#include "..\common\connect.h"
#include "..\common\dbgconn.h"
#include "..\packets\pkdebug.h"
#include "..\shared\spln_db.h"
#include "..\shared\g_assert.h"
#include "wwaudio.h"
#include "rendobj.h"	// scene.h needs the class now that co.h no longer includes it
#include "rect.h"
#include "scene.h"
#include <stdlib.h>
#include "..\shared\px.h"
#include "..\dbgmgr\dbgmgr.h"
#include "..\packets\pkitemba.h"
#include <limits>

static const int SectorLimit = 1000000;	// NAME 2 [SectorLimit]: magnitude of the initial X and Y limits at +0x10DC through +0x10E8

// 0x726100
ClientClass::ClientClass() :
	Px(NULL),
	PxProcess(NULL),
	DebugMode(false),
	Unknown11(false),
	Kernel(NULL),
	CurrentTime(MillisecondsClass(0).Get()),
	ServerTimeOffset(MillisecondsClass(0).Get()),
	LagAccumulator((float)MillisecondsClass(0).Get()),
	Unknown10CC(32),
	Unknown10D0(0),
	ZBand(-2500.0f, 2500.0f),
	MinBounds(RectClass(-SectorLimit, -SectorLimit, SectorLimit, SectorLimit).Upper_Left()),
	MaxBounds(RectClass(-SectorLimit, -SectorLimit, SectorLimit, SectorLimit).Lower_Right()),
	FogNear(0),
	FogFar(0),
	DebrisMode(0),
	LightBackdrop(false),
	Unknown10F9(false),
	SwapBackdrop(false),
	BackdropFogNear(10000.0f),
	BackdropFogFar(10000.0f),
	MaxTilt(1.2217305f),
	AutoLevel(true),
	ImpulseRate(0),
	DecayRates(1.0f, 1.0f),
	Unknown1128(0),
	AvatarID(0),
	ShipID(0),
	TradePartnerID(0),
	PlayerID(0),
	LocalIDCounter(0),
	ObjectsChanged(false),
	HeightMap(0),
	SplineDatabase(NULL)
{
	srand(timeGetTime());
	PlayerID = rand();
	Connection = new BufferedConnectionClass(new NullConnectionClass);
	RSLRegistry = new RSLRegistryClass;
	Px = new PxList;
	PxProcess = new PxProcessList;
	SplineDatabase = new SplineDatabaseClass(NULL);
	SplineDatabase->Open_Database("splines.wsd");
	ItemTemplateList.Add(new CItemTemplateClass((int)std::numeric_limits<unsigned>::max(), -1, -1, RefCountPtr<ItemInfoClass>(),
		-1, -1, -1, 0, 0, 1, 0, 0, "Null Item", "", ""), std::numeric_limits<unsigned>::max());
}

// 0x726C60
ClientClass::~ClientClass()
{
	HashNodeClass<ClientObjectClass *> *node;
	while ((node = ObjectList.First_Valid()) != NULL) {
		ObjectList.Remove(node);
		ClientObjectClass *object = node->Get_Record();
		object->Detach_All_Children();
		delete object;
	}
	HashNodeClass<InfluenceRegionClass *> *record = InfluenceList.First_Valid();	// NAME 2 builder
	while (record) {
		HashNodeClass<InfluenceRegionClass *> *next = record->Next_Valid();	// NAME 2 builder
		InfluenceList.Remove(record);
		delete record->Get_Record();
		record = next;
	}
	HashNodeClass<CItemTemplateClass *> *item = ItemTemplateList.First_Valid();  // NAME 2 builder [item 2]
	while (item) {
		HashNodeClass<CItemTemplateClass *> *next = item->Next_Valid();  // NAME 2 builder [next 2]
		CItemTemplateClass *value = item->Get_Record();  // NAME 2 builder [value 2]
		ItemTemplateList.Remove(item);
		delete value;
		item = next;
	}
	delete Connection;
	delete RSLRegistry;
	delete SplineDatabase;
	delete PxProcess;
	delete Px;
	WWAudioClass::Get_Instance()->Free_Completed_Sounds();
}


// 0x727070
ClientObjectClass *ClientClass::Find_Object(unsigned id)
{
	HashNodeClass<ClientObjectClass *> *node = ObjectList.Find(id);
	if (!node) {
		HashNodeClass<ClientObjectClass *> *scan = ObjectList.First_Valid();
		while (scan) {
			if (scan->Get_Record()->Get_Game_ID() == id) {



















































				G_ASSERT(0);
			}
			scan = scan->Next_Valid();
		} }
	return(node ? node->Get_Record() : NULL);
}

// 0x727130
ClientObjectClass *ClientClass::Find_Object(const char *name)
{
	std::string target("");
	if (name) {
		target = name;
	}
	HashNodeClass<ClientObjectClass *> *node = ObjectList.First_Valid();
	while (node) {
		std::string object_name("");
		node->Get_Record()->Get_Name(object_name);
		if (target == object_name) {
			return(node->Get_Record());
		}
		node = node->Next_Valid();
	}
	return(NULL);
}

// 0x7273F0
EffectClass *ClientClass::Find_Effect(unsigned id)
{
	HashNodeClass<EffectClass *> *node = EffectList.Find(id);
	if (node) {
		return(node->Get_Record());
	}
	return(NULL);
}

// 0x727460
InfluenceRegionClass *ClientClass::Find_Unknown86C(unsigned id)	// NAME 1 neutral [id 2, id 2]: the placeholder kept (IM8 renamed only its type)
{
	HashNodeClass<InfluenceRegionClass *> *node = InfluenceList.Find(id);	// NAME 2 builder
	if (node) {
		return(node->Get_Record());
	}
	return(NULL);
}

// 0x7274D0
void ClientClass::Add_Object(ClientObjectClass *object)
{
	ObjectsChanged = true;
	object->Node.Set_Key(object->Get_Game_ID());
	ObjectList.Add(&object->Node);





	G_ASSERT(ObjectList.Find(object->Get_Game_ID()));
}


// 0x727600
ClientObjectClass *ClientClass::Remove_Object(unsigned id)
{
	HashNodeClass<ClientObjectClass *> *node = ObjectList.Find(id);
	if (node != NULL) {
		ObjectsChanged = true;
		ClientObjectClass *object = node->Get_Record();
		ObjectList.Remove(node);
		return(object);
	}
	return(NULL);
}

// 0x727780
void ClientClass::Add_Effect(EffectClass *effect, SimpleSceneClass *scene, CameraClass *camera)
{
	effect->Node.Set_Key(effect->ID);
	EffectList.Add(&effect->Node);
	effect->Set_Scene(scene);
	effect->Set_Camera(camera);
}

// 0x7278F0
EffectClass *ClientClass::Remove_Effect(unsigned id)
{
	EffectClass *effect = NULL;
	HashNodeClass<EffectClass *> *node = EffectList.Find(id);
	while (node) {
		effect = node->Get_Record();
		EffectList.Remove(node);
		node = EffectList.Find(id);
	}
	return(effect);
}

// 0x727AD0
EffectClass *ClientClass::Get_Effect(unsigned id)
{
	EffectClass *effect = NULL;
	HashNodeClass<EffectClass *> *node = EffectList.Find(id);
	if (node) {
		effect = node->Get_Record();
	}
	return(effect);
}

// 0x727B40
void ClientClass::Add_Unknown86C(InfluenceRegionClass *record)	// NAME 1 neutral [record 2, record 2]: the placeholder kept (IM8 renamed only its type)
{
	record->Node.Set_Key(record->ID);
	InfluenceList.Add(&record->Node);
}

// 0x727CA0
InfluenceRegionClass *ClientClass::Remove_Unknown86C(unsigned id)	// NAME 1 neutral [id 2, id 2]: the placeholder kept (IM8 renamed only its type)
{
	InfluenceRegionClass *record = NULL;	// NAME 2 builder
	HashNodeClass<InfluenceRegionClass *> *node = InfluenceList.Find(id);	// NAME 2 builder
	if (node) {
		record = node->Get_Record();
		InfluenceList.Remove(node);
	}
	return(record);
}

// 0x727E10
void ClientClass::Connect()
{
	ConnectionClass *connection = new BufferedConnectionClass(new RateConnectionClass(Create_Connection("SectorServer", true)));
	delete Connection;
	Connection = connection;
}

// 0x727F00
void ClientClass::Connect(unsigned long ip, unsigned short port)
{
	ConnectionClass *connection = new BufferedConnectionClass(new RateConnectionClass(Create_Connection(ip, port, true, true)));
	delete Connection;
	Connection = connection;
}


// 0x728010 (the packet's id through the inline Get_Avatar_ID: the client's flag in dl, id in eax)
int ClientClass::Set_Avatar_ID(int id)
{
	unsigned old = AvatarID;
	AvatarID = id;

















	G_ASSERT(Connection);
	Connection->Send_Packet(&DebugPacketClass(Get_Avatar_ID(), DEBUG_COMMAND_SET_SUPER_CLIENT, Unknown11 ? 1 : 0));
	return(old);
}

// 0x728100
bool ClientClass::Get_Stats(float *a, float *b, float *c, float *d, float *e, float *f, int *g)
{
	return(Connection->Get_Stats(a, b, c, d, e, f, g));
}

// 0x728150
bool ClientClass::Send_Packet(VirtualPacketClass *packet)
{
	return(Connection->Send_Packet(packet));
}

// 0x728180
void ClientClass::Unknown_728180()
{
	ServerTimeOffset.Time -= (__int64)(LagAccumulator / Unknown10CC);
	Unknown10D0 = 0;
	LagAccumulator = 0;
}

// 0x7281D0
void ClientClass::Debug_Dump_Texture_Data()
{
	Unknown_Debug_Printf("Debug_Dump_Texture_Data - not yet implemented");
}

// 0x7281F0
bool ClientClass::Handle_Command(const char *text)
{
	return(false);
}

// 0x728210
bool ClientClass::Toggle_Debug_Mode(int unused)
{
	Set_Debug_Mode(!DebugMode);
	return(true);
}


// 0x728240
void ClientClass::Set_Debug_Mode(bool on)
{
	if (DebugMode != on) {
		DebugMode = on;






















		G_ASSERT(Connection);
		long id = AvatarID;
		Connection->Send_Packet(&DebugPacketClass(id, DEBUG_COMMAND_SET_DEBUG_MODE, DebugMode));
	}
}
// 0x728300
bool ClientClass::Is_Guilded()
{
	ClientObjectClass *ship = Get_Ship();
	if (!ship) return(false);
	return(ship->Is_Guilded());
}
// 0x728330
const char *ClientClass::Get_Guild_Name()
{
	ClientObjectClass *ship = Get_Ship();

	FAIL_IF(!ship) {return(0);}
	return(ship->Get_Guild_Name());
}

// 0x728370
GuildRankType ClientClass::Get_Guild_Rank()
{
	ClientObjectClass *ship = Get_Ship();
	FAIL_IF(!ship) {return(GUILD_RANK_NONE);}
	return(ship->Get_Guild_Rank());
}
// (the client jumps to co.cpp's 0x6FFFA0)
// 0x7283B0
const char *ClientClass::Get_Guild_Rank_Name()
{
	ClientObjectClass *ship = Get_Ship();
	FAIL_IF(!ship) {return(0);}
	return(ship->Get_Guild_Rank_Name());
}

// 0x7283F0
bool ClientClass::Unknown_7283F0()
{
	ClientObjectClass *ship = Get_Ship();
	FAIL_IF(!ship) {return(false);}
	return(ship->Is_Guild_Info_Changed());
}

// 0x728430
bool ClientClass::Get_Objects_Changed()
{
	bool changed = ObjectsChanged;
	ObjectsChanged = false;
	return(changed);
}

/*
**	Reconstruction notes (client.cpp, 0x726100-0x728450; kernel-map-step9.md 2.1)
**
**	* The three times in 0x726100 start at zero milliseconds. The packet handlers at 0x733DC0 and
**	  0x734130 use that unit for the clock and accumulated lag. The X and Y limits are the two
**	  corners of a square centered on the origin. As in ITEM_BASE 37 (0x7371B0), the item ID and
**	  hash key are the same. For 'Null Item' both are all ones. With these forms VC6 inlines
**	  assign(ptr, n) and the destructor's _Tidy(true) for both empty strings and calls them
**	  for 'Null Item', as the client does.
**	* The lists are wwlib's HashListClass (hashlist.h, 257 values) as Renegade has it: the client's
**	  code is its inlined Find / Add / Remove, the node flags (FirstInTable 1, LastInTable 2, KeySet
**	  0x40, InList and NewInList 0x18, ListCreated 0x20). The objects carry their own node (co.cpp's at
**	  +0x60, eff_o.cpp's at +0x04); the fourth list makes its nodes (the constructor's 'Null Item').
**	  The out-of-line helpers after 0x728450 (Next_Valid, the lists' destructors, the node's
**	  constructor 0x729260, Add 0x729320, Remove 0x7290F0) are the template's instances.
**	* The class is packed to 4 (#pragma pack in client.h): the client doesn't pad the vtable
**	  pointer for the __int64 at +0x10C0.
**	* Inline in client.h and emitted after the constructor: slots +0x18 .. +0x30 (0x7268E0 ..
**	  0x726A30; +0x28 / +0x30 inline Find_Object), then connect.h's ConnectionClass slots and the
**	  do-nothing connection's implicit destructor (0x726AF0 .. 0x726C40; too short to count).
**	  0x727040 is PxList's scalar deleting destructor, 0x7280E0 DebugPacketClass's inline one.
**	* Forms: Find_Object(const char *) takes the next node before the name's destructor (a while
**	  loop); Get_Effect and Remove_Unknown86C return through a local set to NULL; Remove_Effects
**	  looks the id up again after each Remove; the DEBUG packets are temporaries.
**	* 0x727E10 (network.ini's SectorServer) has no caller in the client: the base's connection is the
**	  do-nothing one until ClientTaskClass's redirect calls 0x727F00.
*/
