// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\client.h (name assumed from client.cpp)
**
**	ClientClass, the client base both clients derive from: SpaceClientClass (sclient.cpp) and the movie
**	script's client (mclient.cpp). 0x1150 bytes, constructor 0x726100, destructor 0x726C60, vtable
**	0xB02D7C (23 slots). No RTTI or string names it (docs/kernel-map-step9.md 2.1). It holds the
**	sector's objects in four wwlib hash lists keyed by game id (the client's own name: the assert
**	'ObjectList.Find(object->Get_Game_ID())'), the connection to the sector server (+0x1124) and the
**	debug state the DEBUG packet (opcode 26) carries.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef CLIENT_H  // NAME 2 d24 [client.h]: header name assumed from the client's client.cpp
#define CLIENT_H

#include "hashlist.h"
#include "refcount.h"
#include "ref_ptr.h"
#include <string>
#include "..\shared\g_assert.h"
#include "matrix3d.h"
#include "..\shared\duration.h"
class KernelClass;
class HeightMapClass;
class RenderObjClass;
class SubPartsPacket;
class UnknownPacketBaseClass;
class ConnectionClass;
class SplineDatabaseClass;
class ClientClass;
class ItemInfoClass;

#include "co.h"

#ifndef EFF_O_H	// eff_o.cpp's effect object as far as the lists need it (eff_o.h, included first, declares it all)
class EffectClass  // NAME 5: thunk order A, binary.md 5.11
{
public:
	virtual ~EffectClass();						// +0x00
	void Unknown_6E74B0(int arg);						// 0x6E74B0 (eff_o.cpp)
	void Unknown_6E6ED0(int arg);						// 0x6E6ED0 (eff_o.cpp)
	void Unknown_6E6E30();								// 0x6E6E30 (eff_o.cpp; cpacket.cpp's REMOVE_EFFECT 15)
	bool Unknown_6E6AD0();								// 0x6E6AD0 (eff_o.cpp; SpaceClientClass::Process_AI removes the effect when it is false)

	HashNodeClass<EffectClass *> Node;			// +0x04 ClientClass::EffectList's node  // NAME 2: what it is
	char Unknown20[0x30 - 0x20];						// +0x20
	unsigned ID;										// +0x30 the list's key  // NAME 2: what it is
};
#endif
#ifndef EFF_O_H	// eff_o.h, included first, declares it
// An object watcher: the base with only a virtual destructor (vtable 0xAF0DD0, its deleting destructor 0x57DBC0 first emitted
// in ui_cpit.cpp; influence.h's record has the same base)
class UnknownAF0DD0Class	// NAME 1: neutral (D10)
{
public:
	virtual ~UnknownAF0DD0Class() {}
	void Unknown_73FDB0(DataNode<UnknownAF0DD0Class *> *node, ClientObjectClass *object);	// 0x73FDB0 (the node out of its list, then into the object's (0x6F5090) with this as its value)  // NAME 1 [node, object]: what the effects pass
};
#endif

// The objects of ClientClass's third list: influence.cpp's base (vtable 0xB07730, 0x28 bytes; NebulaInfluenceClass in influence.h
// derives from it through UnknownObjectInfluenceClass)
class Unknown86CRecordClass : public UnknownAF0DD0Class	// NAME 1: neutral (D10)
{
public:
	Unknown86CRecordClass(ClientClass *client, unsigned id);	// 0x7E81B0 (influence.cpp; inlined by its subclasses)  // NAME 1 [client, id]: what CREATE passes
	virtual ~Unknown86CRecordClass();					// +0x00 0x7E8270 (ClientClass's destructor deletes through it)
	virtual void Unknown_04(int arg);					// +0x04 0x7E8200 (empty: the watcher's notice)  // NAME 1 [arg]: eff_o.h's
	virtual bool Unknown_08(const Vector3 &position) = 0;	// +0x08 (SpaceClientClass::Process_AI passes the main view camera's position; false: the record goes)  // NAME 3 agree qwen+sonnet [position]: what it gets
	virtual class UnknownObjectInfluenceClass *Unknown_0C();	// +0x0C 0x7E8220 (NULL; the object's influence returns itself)

	HashNodeClass<Unknown86CRecordClass *> Node;		// +0x04 the list's node  // NAME 2: what it is
	ClientClass *Client;								// +0x20  // NAME 3 agree qwen+sonnet: what it holds
	unsigned ID;										// +0x24 the list's key  // NAME 2: what it is
};

// The 0x60-byte objects of ClientClass's fourth list (constructor 0x831340, destructor 0x8316D0, after
// circbuff.cpp; the constructor makes one named 'Null Item'): the item templates (ui_manu.cpp's FAIL_IF '!item_template'
// on 0x8318B0's result); rebuilt in app\common\item_template.cpp (PROVISIONAL file name, D137)
class ItemTemplateClass	// NAME 3 agree qwen+sonnet; was Unknown831340Class: neutral (D10)
{
public:
	ItemTemplateClass(int a, int b, int c, const RefCountPtr<ItemInfoClass> &d, int e, int f, int g, int h, int i, int j, int k, int l,
		const std::string &name, const std::string &m, const std::string &n);	// 0x831340  // NAME 3 agree qwen+sonnet [name, a..n 1 neutral]: the arguments are unknown / 'Null Item'
	~ItemTemplateClass();								// 0x8316D0 (not virtual: delete calls it directly)

	int Get_Item_Type() { return(ItemType); }			// (cpacket.cpp: ITEM_BASE 37's G_ASSERT 'ItemType == inode->Get()->Get_Item_Type()', l.1234)  // NAME 2 builder: the assert's
	const std::string &Get_Name() { return(Name); }		// (ITEM_BASE 37's G_ASSERT 'Name == inode->Get()->Get_Name()', l.1235)  // NAME 3 agree qwen+sonnet: the assert's

	class TextureClass *Get_Icon_Texture();				// 0x831840 (item_template.cpp): the icon's texture, else BLANK.TGA (inv_render.cpp's slot icons)	// NAME 3 agree qwen+sonnet; was Unknown_831840

	int ItemTemplateID;									// +0x00 the constructor's a (ITEM_BASE 37's ItemTemplateID; ClientClass's list key)  // NAME 2 builder: the packet's Print text
	int Category;										// +0x04 b  // NAME 3 agree qwen+sonnet: ITEM_BASE 37's Print text 'Category='
	int Subcategory;									// +0x08 c  // NAME 3 agree qwen+sonnet: ITEM_BASE 37's Print text 'Subcategory='
	int ItemType;										// +0x0C the constructor's g (ITEM_BASE 37 passes its ItemType)  // NAME 2 builder: Get_Item_Type's
	RenderObjClass *Icon;								// +0x10 a Bitmap2DObjClass of basset.ini's BASE-<f> 'Icon' (0 when f is -1)  // NAME 2: what it holds
	std::string Name;									// +0x14 the constructor's name  // NAME 2 builder: Get_Name's
	std::string Unknown24;								// +0x24 m (ITEM_BASE 37's Unknown30)
	std::string Unknown34;								// +0x34 n (ITEM_BASE 37's Unknown40)
	int GameBasset;										// +0x44 e  // NAME 3 agree qwen+sonnet: ITEM_BASE 37's Print text 'GameBasset='
	int TechLevel;										// +0x48 h  // NAME 3 agree qwen+sonnet: ITEM_BASE 37's Print text 'TechLevel='
	int Cost;											// +0x4C i  // NAME 2 builder: ITEM_BASE 37's Print text 'Cost='
	int MaxStack;										// +0x50 j  // NAME 3 agree qwen+sonnet: ITEM_BASE 37's Print text 'MaxStack='
	unsigned int EffectUsage;							// +0x54 k  // NAME 3 agree qwen+sonnet: ITEM_BASE 37's Print text 'EffectUsage='
	int Flags;											// +0x58 l  // NAME 3 agree qwen+sonnet: ITEM_BASE 37's Print text 'Flags='
	RefCountPtr<ItemInfoClass> Info;				// +0x5C d (a new one when d is empty)  // NAME 2 builder: ITEM_BASE 37's FAIL_IF '!Info'
};

// px.cpp's PxList (0x34 bytes, constructor 0x44BE90, destructor 0x44BF00; app\shared\px.h)
class PxList;

// px_process.cpp's list (0x0C bytes, constructor 0x455A90, destructor 0x455AB0; app\shared\px_process.h)
#include "..\shared\px_process.h"

// The 0x10-byte object at ClientClass +0x18 (constructor 0x763E00, destructor 0x763E30: between
// proj_decal_manager.cpp and tsk_game.cpp; file unknown)
class RSLRegistryClass	// NAME 2 d24: ClientClass +0x18 holds it, named RSLRegistry by mclient.cpp's G_ASSERT 'RSLRegistry' (l.83); class name by D24 (P-M1b-1)
{
public:
	RSLRegistryClass();								// 0x763E00
	void Unknown_763E70(const char *ini);				// 0x763E70: SpaceClientClass::Init passes 'rs.ini'	// NAME 3 agree qwen+sonnet [ini_name]
	void *Unknown_764030(int rslid); class RenderStateListClass *Unknown_764060(const char *name);	// 0x764060: the render state list of that name (ui_mesh.cpp's 0x5B8330 asserts 'list')  // NAME 3 agree qwen+sonnet [name, rslid]: neutral; 0x764030 (co.cpp's model loader: the render state list of a base asset's RSLID) / the INI key it is read from
	void Shutdown();								// 0x763FF0 (SpaceClientClass::Shutdown, before the delete)  // NAME 5: thunk order probable, binary.md 5.11
	~RSLRegistryClass();								// 0x763E30

	char Unknown00[0x10];
};

#pragma pack(push, 4)		// the client's layout: the vtable pointer isn't padded for ServerTimeOffset (as tsk_game.h)
class ClientClass		// NAME 2 d24: class-from-file (D24) for client.cpp; the client names no class
{
public:
	ClientClass();										// 0x726100
	~ClientClass();										// 0x726C60 (not virtual: ClientTaskClass deletes SpaceClientClass through its own destructor)

	// The six slots every client fills (0x9CCD10 in this vtable); the names are SpaceClientClass's (sclient.h)
	virtual void Init() = 0;							// +0x00: ClientTaskClass::Init calls it once Kernel is set  // NAME 2: what SpaceClientClass's does
	virtual void Shutdown() = 0;						// +0x04: ClientTaskClass::Shutdown  // NAME 2: what SpaceClientClass's does
	virtual void Unknown_08() = 0;						// +0x08
	virtual void Process_Packets() = 0;					// +0x0C (SpaceClientClass: 'SpaceClientClass::Process_Packets')  // NAME 3 agree qwen+sonnet: SpaceClientClass's string names its override
	virtual void Process_Messages() = 0;						// +0x10  // NAME 2 d24: override of the NAME 5 virtual
	virtual int Do_Frame(bool focused) = 0;				// +0x14: ClientTaskClass::Sector, 0 .. 5  // NAME 2: what SpaceClientClass's does  // NAME 1 [focused]: Is_Focused()
	virtual int As_Space_Client() { return(0); }			// +0x18 0x7268E0  // NAME 5: the client's FAIL_IF '!client->As_Space_Client()' (0xBA78A0; P-G2-1)
	virtual int Unknown_1C() { return(0); }				// +0x1C 0x726900
	virtual int Unknown_20() { return(0); }				// +0x20 0x726920
	unsigned Get_Avatar_ID() { return(AvatarID); }	// (inlined: verbmanager.cpp 0x81F560 / 0x81F610 / 0x81F6A0's eax)  // NAME 3 agree qwen+sonnet: what it does
	int Get_Unknown1138() { return(PlayerID); }		// (inlined: SpaceClientClass 0x74EDB0 loads it into eax after the name's c_str() in ecx)  // NAME 1: neutral (D10): the member it returns
	virtual unsigned Set_Avatar_ID(unsigned id);		// +0x24 0x728010: returns the previous id  // NAME 2: what it does (D131: sets AvatarID, D123; sends the DEBUG packet)
	virtual ClientObjectClass *Get_Avatar() { return(Find_Object(AvatarID)); }	// +0x28 0x726940 (D123)  // NAME 2: what it does
	virtual unsigned Set_Ship_ID(unsigned id) { unsigned old = ShipID; ShipID = id; return(old); }	// +0x2C 0x726A00  // NAME 3 agree qwen+sonnet: what it does (Get_Ship's id)
	virtual ClientObjectClass *Get_Ship() { return(Find_Object(ShipID)); }	// +0x30 0x726A30  // NAME 2: client.cpp's FAIL_IF '!ship' on its result
	virtual bool Handle_Command(const char *text);			// +0x34 0x7281F0: false (SpaceClientClass 0x74ABC0: the chat line's commands)  // NAME 5 thunk [text 3 agree]: SpaceClientClass's / thunk order probable, binary.md 5.11
	virtual bool Toggle_Debug_Mode(int unused);			// +0x38 0x728210 (ret 4: an argument it ignores)  // NAME 2: what it does  // NAME 1 [unused]: never read
	virtual void Set_Debug_Mode(bool on);				// +0x3C 0x728240 (SpaceClientClass's override logs 'Debug mode turned %s.')  // NAME 2: what it does
	virtual void Add_Object(ClientObjectClass *object);	// +0x40 0x7274D0 (the assert names 'object')  // NAME 2: what it does
	virtual ClientObjectClass *Remove_Object(unsigned id);	// +0x44 0x727600  // NAME 2: what it does
	virtual void Add_Effect(EffectClass *effect, int a, int b);	// +0x48 0x727780  // NAME 2: what it does  // NAME 1 [a, b]: handed to the effect
	virtual EffectClass *Remove_Effect(unsigned id);	// +0x4C 0x7278F0: every one with the id; returns the last	// NAME 5 thunk probable; was Remove_Effects
	virtual EffectClass *Get_Effect(unsigned id);	// +0x50 0x727AD0  // NAME 2: what it does
	virtual void Add_Unknown86C(Unknown86CRecordClass *record);	// +0x54 0x727B40
	virtual Unknown86CRecordClass *Remove_Unknown86C(unsigned id);	// +0x58 0x727CA0

	int Next_Local_ID() { return(--LocalIDCounter); }		// (inline: camctrl_land.cpp / camctrl_pland.cpp's starts keep the value in a register)  // NAME 3 agree qwen+sonnet: what it does
	ClientObjectClass *Find_Object(unsigned id);		// 0x727070: the hash, then a check of the whole list (assert l.165)  // NAME 2: what it does
	ClientObjectClass *Find_Object(const char *name);	// 0x727130  // NAME 2 builder [name 3 agree]: what it does
	EffectClass *Find_Effect(unsigned id);		// 0x7273F0  // NAME 2: what it does
	Unknown86CRecordClass *Find_Unknown86C(unsigned id);	// 0x727460
	void Connect();								// 0x727E10: network.ini's SectorServer (no caller in the client)	// NAME 5 thunk probable; was Open_Connection
	void Connect(unsigned long ip, unsigned short port);	// 0x727F00: ClientTaskClass's redirect	// NAME 5 thunk probable; was Open_Connection
	bool Get_Stats(float *a, float *b, float *c, float *d, float *e, float *f, int *g);	// 0x728100: the connection's  // NAME 2: what it does
	bool Send_Packet(UnknownPacketBaseClass *packet);				// 0x728150  // NAME 2: what it does
	void Unknown_728180();								// 0x728180
	void Debug_Dump_Texture_Data();						// 0x7281D0 (S: 'Debug_Dump_Texture_Data - not yet implemented')
	bool Unknown_728300();								// 0x728300: Get_Ship()'s 0x6FFE90
	int Unknown_728330();								// 0x728330: Get_Ship()'s 0x6FFF00 (FAIL_IF l.419)
	int Unknown_728370();								// 0x728370: Get_Ship()'s 0x6FFF50 (FAIL_IF l.427)
	int Unknown_7283B0();								// 0x7283B0: Get_Ship()'s aux data +0x39C4 (FAIL_IF l.435)
	bool Unknown_7283F0();								// 0x7283F0: Get_Ship()'s 0x700400 (FAIL_IF l.443)
	bool Get_Objects_Changed();							// 0x728430: reads and clears ObjectsChanged  // NAME 2: what it does

	int Unknown04;										// +0x04 (the constructor leaves it)
	PxList *Px;											// +0x08  // NAME 2 builder: px.cpp's
	PxProcessList *PxProcess;							// +0x0C  // NAME 2 builder: px_process.cpp's
	bool DebugMode;										// +0x10 (slots +0x38 / +0x3C, the DEBUG packet's user data)  // NAME 3 agree qwen+sonnet: what it holds
	bool Unknown11;										// +0x11 (Set_Avatar_ID's DEBUG packet's user data)
	KernelClass *Kernel;								// +0x14 ClientTaskClass::Init sets it  // NAME 3 agree qwen+sonnet: what it holds
	RSLRegistryClass *RSLRegistry;					// +0x18  // NAME 3 agree qwen+sonnet: mclient.cpp's G_ASSERT 'RSLRegistry' (l.83)
	HashListClass<ClientObjectClass *> ObjectList;		// +0x1C (the assert's name)
	HashListClass<EffectClass *> EffectList;		// +0x444  // NAME 3 agree qwen+sonnet: what it holds
	HashListClass<Unknown86CRecordClass *> InfluenceList;	// +0x86C	// NAME 3 agree qwen+sonnet; was Unknown86CList
	HashListClass<ItemTemplateClass *> ItemTemplateList;	// +0xC94 (the constructor adds the 'Null Item')	// NAME 3 agree qwen+sonnet; was Unknown831340List
	unsigned int CurrentTime;								// +0x10BC (unsigned: 0x6A6550 / 0x6A6840 zero-extend it)	// NAME 3 agree qwen+sonnet; was Unknown10BC
	DurationClass ServerTimeOffset;							// +0x10C0 the server clock's offset (the packets' TimeStamp minus it; 0x728180 takes LagAccumulator / Unknown10CC from it)	// NAME 3 agree qwen+sonnet; was Unknown10C0
	float LagAccumulator;									// +0x10C8	// NAME 3 agree qwen+sonnet; was Unknown10C8
	int Unknown10CC;									// +0x10CC (32)
	int Unknown10D0;									// +0x10D0
	Vector2 ZBand;								// +0x10D4 (-2500, 2500: the Z band: cpacket.cpp stores a packet minimum in .X, the maximum in .Y); a Vector2 built by Vector2(x, y): only that form gives the constructor 0x726100 its store order	// NAME 3 agree qwen+sonnet; was Unknown10D4
										// +0x10D8 is ZBand.Y
	Vector2 MinBounds;								// +0x10DC (-1e6, -1e6: the X / Y minimum (cpacket.cpp stores the packets' Vector2 Min)); a Vector2 built by Vector2(x, y): only that form gives the constructor 0x726100 its store order	// NAME 3 agree qwen+sonnet; was Unknown10DC
										// +0x10E0 is MinBounds.Y
	Vector2 MaxBounds;								// +0x10E4 (1e6, 1e6: the X / Y maximum (cpacket.cpp stores the packets' Vector2 Max)); a Vector2 built by Vector2(x, y): only that form gives the constructor 0x726100 its store order	// NAME 3 agree qwen+sonnet; was Unknown10E4
										// +0x10E8 is MaxBounds.Y
	float FogNear;									// +0x10EC (SERVER_PARAMETERS 66: FogNear)	// NAME 3 agree qwen+sonnet; was Unknown10EC
	float FogFar;									// +0x10F0 (SERVER_PARAMETERS 66: FogFar)	// NAME 3 agree qwen+sonnet; was Unknown10F0
	int DebrisMode;									// +0x10F4 (SERVER_PARAMETERS 66: DebrisMode)	// NAME 3 agree qwen+sonnet; was Unknown10F4
	bool LightBackdrop;									// +0x10F8	// NAME 3 agree qwen+sonnet; was Unknown10F8
	bool Unknown10F9;									// +0x10F9
	bool SwapBackdrop;									// +0x10FA	// NAME 3 agree qwen+sonnet; was Unknown10FA
	float BackdropFogNear;									// +0x10FC (10000)	// NAME 3 agree qwen+sonnet; was Unknown10FC
	float BackdropFogFar;									// +0x1100 (10000)	// NAME 3 agree qwen+sonnet; was Unknown1100
	float MaxTilt;									// +0x1104 (1.2217: 70 degrees in radians)	// NAME 3 agree qwen+sonnet; was Unknown1104
	bool AutoLevel;									// +0x1108 (true)	// NAME 3 agree qwen+sonnet; was Unknown1108
	float ImpulseRate;									// +0x110C (SERVER_PARAMETERS 66: ImpulseRate)	// NAME 3 agree qwen+sonnet; was Unknown110C
	Vector2 DecayRates;								// +0x1110 (1.0, 1.0: cpacket.cpp stores a packet DecayVelocity in .X, DecaySpin in .Y); a Vector2 built by Vector2(x, y): only that form gives the constructor 0x726100 its store order	// NAME 3 agree qwen+sonnet; was Unknown1110
										// +0x1114 is DecayRates.Y
	int Unknown1118[3];									// +0x1118 (the constructor leaves them)
	ConnectionClass *Connection;						// +0x1124 (the asserts 'Connection')
	int Unknown1128;									// +0x1128
	unsigned AvatarID;									// +0x112C slots +0x24 / +0x28 (D123: CLIENT_AVATAR 55 sets it from the packet's AvatarID)  // NAME 3 agree qwen+sonnet: what it holds
	unsigned ShipID;									// +0x1130 slots +0x2C / +0x30  // NAME 3 agree qwen+sonnet: what it holds
	int TradePartnerID;									// +0x1134	// NAME 3 agree qwen+sonnet; was Unknown1134
	int PlayerID;									// +0x1138 rand() after srand(timeGetTime())	// NAME 3 agree qwen+sonnet; was Unknown1138
	int LocalIDCounter;									// +0x113C (counted down: the client's own ids, Next_Local_ID)	// NAME 3 agree qwen+sonnet; was Unknown113C
	bool ObjectsChanged;								// +0x1140 set by Add_Object / Remove_Object  // NAME 2: what it holds
	HeightMapClass *HeightMap;						// +0x1144: the land's height field (SERVER_PARAMETERS 66 copies LandClass +0x90)	// NAME 3 agree qwen+sonnet; was Unknown1144
	SplineDatabaseClass *SplineDatabase;						// +0x1148 splines.wsd  // NAME 3 agree qwen+sonnet; was Splines: what it holds
	int Unknown114C;									// +0x114C
};
#pragma pack(pop)

#endif
