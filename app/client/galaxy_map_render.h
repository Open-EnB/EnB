// Earth & Beyond client (reconstruction): app\Client\galaxy_map_render.h (notes at the end)
/*
**	The galaxy map's renderer and the items it draws: one per system, sector and gate of the
**	map (galaxy_map.h's data objects), each holding its render object. galaxy_map_render.cpp's
**	classes; GalaxyMapSystemRObj and GalaxyMapLineRObj are galaxy_map_robj.cpp's, declared
**	in galaxy_map_robj.h.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __GALAXY_MAP_RENDER_H
#define __GALAXY_MAP_RENDER_H

#include <vector>
#include <hash_map.h>
#include "vector2.h"
#include "vector3.h"
#include "sphere.h"
#include "..\common\galaxy_map.h"
#include "..\..\wwlib\refcount.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\ww3d2\rendobj.h"
#include "..\..\ww3d2\segline.h"
#include "..\shared\g_assert.h"

class SceneClass;
class CameraClass;
class LineSegClass;
class FontSys;
class INIClass;
class GalaxyMapClient;
class GalaxyMapSystemIteratorClass;

#include "galaxy_map_robj.h"	// GalaxyMapRObjClass, GalaxyMapLineRObjClass (galaxy_map_robj.cpp's)





// The renderer (GalaxyMapPIPClass's, 0xC0 bytes)
class GalaxyMapRender  // NAME 5 thunk confirmed; was GalaxyMapRendererClass: (2 d24) / class-from-file (D24) for app\Client\galaxy_map_render.cpp
{
public:
	class BaseRender; class SystemRender; class SectorRender; class GateRender; class ObjectRender; class LineRender;	// NAME 5 thunk confirmed: 155 slots hit with these, BaseData and the unsigned keys; ObjectRender by 3 of 11 slots (19,800 names tried)
	GalaxyMapRender(GalaxyMapClient *map);	// 0x7A6020 (G_ASSERT 'GalaxyMap')  // NAME 2 [map]: the assert's
	~GalaxyMapRender();							// 0x7A64F0  // NAME 5 thunk confirmed

	void Clear();								// 0x7A6750	// NAME 3 agree qwen+sonnet; was Unknown_7A6750
	void Load_Ini();									// 0x7A69D0  // NAME 2: reads galaxy_map_c.ini's [Render]
	bool Has_Pick();								// 0x7A6A70	// NAME 3 agree qwen+sonnet; was Unknown_7A6A70
	void Unknown_7A6AB0(const RefCountPtr<SceneClass> &scene, const RefCountPtr<CameraClass> &camera);	// 0x7A6AB0  // NAME 1 [scene, camera]: what the caller passes
	void Unknown_7A6DD0();								// 0x7A6DD0
	bool Unknown_7A7070(bool arg);						// 0x7A7070 (FAIL_IF '!GalaxyMap')  // NAME 1 [arg]: neutral
	void Unknown_7A72C0(float x, float y);				// 0x7A72C0 (FAIL_IF '!Camera')  // NAME 1 [x, y]: neutral
	void Unknown_7A7450();								// 0x7A7450
	bool Unknown_7A7560();								// 0x7A7560
	void Unknown_7A7D70(bool changed);					// 0x7A7D70  // NAME 1 [changed]: what the callers pass
	void Unknown_7A83D0(SphereClass &sphere, bool arg);	// 0x7A83D0 (no return value: ret 8 without eax)  // NAME 1 [sphere, arg]: neutral
	bool Set_Home_Sector(int arg);						// 0x7A8770 (the aux data's SectorNum)  // NAME 3 agree qwen+sonnet [arg 1 neutral]; was Unknown_7A8770: what the caller passes
	bool Get_Home_Bounds(SphereClass &sphere);				// 0x7A89A0 (true with the home sector, else Bounds)  // NAME 3 agree qwen+sonnet [sphere 1 neutral]; was Unknown_7A89A0: neutral
	void Unknown_7A8B70();								// 0x7A8B70 (FAIL_IF '!GalaxyMap')
	void Unknown_7A9500();								// 0x7A9500 (FAIL_IF '!sys_rend')
	void Unknown_7A97A0(const SphereClass &sphere);		// 0x7A97A0  // NAME 1 [sphere]: what it reads
	bool Unknown_7A9840();								// 0x7A9840

	GalaxyMapClient *GalaxyMap;					// +0x00  // NAME 2 builder: the FAIL_IF's
	int HomeSectorID;										// +0x04  // NAME 3 agree qwen+sonnet; was SectorNum: the aux data's, 0x7A8770
	RefCountPtr<RenderObjClass> HomeSectorRObj;			// +0x08  // NAME 5 assert: galaxy_map_render.cpp l.360
	RefCountPtr<SceneClass> Scene;						// +0x0C  // NAME 3 agree qwen+sonnet: the FAIL_IF's '!scene'
	RefCountPtr<CameraClass> Camera;					// +0x10  // NAME 5 assert: galaxy_map_render.cpp l.446
	Vector2 Unknown14;									// +0x14 (0x53FD10)
	Vector2 Unknown1C;									// +0x1C (0x53FD10)
	int Version;										// +0x24  // NAME 1: GalaxyMapClient's Version, last seen
	unsigned int NextUpdateTime;								// +0x28: the time of the next update	// NAME 3 agree qwen+sonnet; was Unknown28
	std::hash_map<unsigned int, RefCountPtr<SystemRender> > Systems;	// +0x2C  // NAME 3 agree qwen+sonnet: what it holds
	std::hash_map<unsigned int, RefCountPtr<SectorRender> > Sectors;	// +0x44  // NAME 2: what it holds
	std::hash_map<unsigned int, RefCountPtr<GateRender> > Gates;		// +0x5C  // NAME 2: what it holds
	std::vector<RefCountPtr<BaseRender> > UpdateList;			// +0x74  // NAME 3 agree qwen+sonnet; was Updates: 0x7A7070 calls Update on them
	Vector3 Point;										// +0x84: the pointer on the map's plane
	RefCountPtr<SystemRender> PickedSystem;	// +0x90  // NAME 2: 0x7A7560
	RefCountPtr<SectorRender> PickedSector;	// +0x94  // NAME 2: 0x7A7560
	RefCountPtr<GateRender> PickedGate;		// +0x98  // NAME 2: 0x7A7560
	Vector3 GateHoverPoint;							// +0x9C  // NAME 3 agree qwen+sonnet; was PickedGatePoint: 0x7A7560
	SphereClass Bounds;									// +0xA8 (0x7A9500; 0x53FCA0 writes the radius)  // NAME 2: what 0x7A9500 stores
	float MaxSystemRadius;									// +0xB8 (1.0f; 0x7A9500: the largest system radius)	// NAME 3 agree qwen+sonnet; was UnknownB8
	float SystemZoomMinRadius;							// +0xBC (10.0f)  // NAME 2 builder: the ini's
};

// The base of the map's items (table 0xB0593C; 8 bytes; its destructor 0x7A9CC0 is implicit)
class GalaxyMapRender::BaseRender : public RefCountClass  // NAME 5 thunk confirmed; was GalaxyMapRenderItemClass: what it is
{
public:
	BaseRender() {}							// 0x7AB2D0  // NAME 2 builder
	virtual void Release_Item();							// +0x08 0x7A9920  // NAME 1: what it does
	virtual RenderObjClass *Peek_RObj() = 0;				// +0x0C  // NAME 2: 0x7A9940 adds it to the scene
	virtual RefCountPtr<GalaxyMapClass::BaseData> Get_Data() const = 0;	// +0x10  // NAME 2: 0x7B1090 reads its Get_Hash_ID
	virtual bool Needs_Update() { return(false); }			// +0x14 0x7A9B60  // NAME 1: 0x7A8B70 lists those that do






























































































	virtual void Update() { G_ASSERT(false); }				// +0x18 0x7A9B80  // NAME 1: 0x7A7070 calls it per frame
	virtual bool Add_To_Scene(const RefCountPtr<SceneClass> &scene);	// +0x1C 0x7A9940 (FAIL_IF '!scene')  // NAME 2: what it does
	virtual SceneClass *Remove_From_Scene();				// +0x20 0x7A99B0  // NAME 2: what it does
};

// An item with a mesh and a scale (table 0xB0588C; 0x18 bytes)
class GalaxyMapRender::ObjectRender : public GalaxyMapRender::BaseRender  // NAME 5 thunk probable; was GalaxyMapRenderMeshClass: what it is
{
public:
	ObjectRender();								// 0x7A9B20 (out of line: an uncalled copy)  // NAME 5 thunk confirmed
	virtual ~ObjectRender() { ObjectRender::Release_Item(); }	// 0x7A9C00 (deleting 0x7A9BD0)  // NAME 5 thunk confirmed
	virtual void Release_Item();							// +0x08 0x7A9CE0  // NAME 1 neutral: the base's
	virtual RenderObjClass *Peek_RObj() { return(RObj.Peek()); }	// +0x0C 0x7A9BB0

	bool Set_RObj(const char *name);						// 0x7A9D20
	bool Set_RObj(const RefCountPtr<RenderObjClass> &robj);	// 0x7A9EA0	// NAME 3 agree qwen+sonnet [robj]
	bool Intersect(const LineSegClass &ray, Vector3 *contact);	// 0x7A99F0  // NAME 2: CollisionMath::Collide
	void Set_Scale(const Vector3 &scale);					// 0x7A9F80  // NAME 3 agree qwen+sonnet: the asserts'
	void Set_Color(const Vector3 &color);					// 0x7AA110  // NAME 1: ro_funcs.cpp's 0x496110
	void Get_Position(Vector3 &position);					// 0x7AA140  // NAME 2: RenderObjClass::Get_Position

	RefCountPtr<RenderObjClass> RObj;						// +0x08  // NAME 2 builder: the FAIL_IF's '!RObj'
	Vector3 Scale;											// +0x0C  // NAME 3 agree qwen+sonnet: the asserts'
};



// A system (table 0xB058E4; 0x30 bytes)
class GalaxyMapRender::SystemRender : public GalaxyMapRender::ObjectRender  // NAME 5 thunk confirmed; was GalaxyMapRenderSystemClass: what it holds
{
public:
	SystemRender(const RefCountPtr<GalaxyMapClass::SystemData> &data);	// 0x7AA420  // NAME 2 builder [data 2]
	virtual ~SystemRender();					// 0x7AA660 (deleting 0x7AA630)  // NAME 5 thunk confirmed
	virtual void Release_Item();							// +0x08 0x7AA7E0
	virtual RefCountPtr<GalaxyMapClass::BaseData> Get_Data() const { return(Data); }	// +0x10 0x7AA600  // NAME 5 thunk confirmed

	void Clear_Sectors();									// 0x7AA8C0	// NAME 3 agree qwen+sonnet; was Unknown_7AA8C0
	void Add_Sector(const RefCountPtr<GalaxyMapRender::SectorRender> &sector);	// 0x7AA950  // NAME 3 agree qwen+sonnet [sector 1 neutral]; was Unknown_7AA950: what it stores
	const SphereClass &Update_Sector_Positions(GalaxyMapClient *map);	// 0x7AAB60 (FAIL_IF '!map')  // NAME 2 builder [map 2]; was Unknown_7AAB60: order-fit (D319); places the sectors and gives the system's new bounding sphere; about 20 names with 11 for the static tried, the thunk slot does not confirm it
	void Show_Sectors();									// 0x7AADA0	// NAME 3 agree qwen+sonnet; was Unknown_7AADA0
	void Find_Nearest_Sector(RefCountPtr<GalaxyMapRender::SectorRender> &result, const LineSegClass &ray, const Vector3 &pos);	// 0x7AAE10  // NAME 3 agree qwen+sonnet [result 1 neutral, ray 1 neutral, pos 1 neutral]; was Unknown_7AAE10: neutral
	void Clear_Highlight();									// 0x7AAE90	// NAME 3 agree qwen+sonnet; was Unknown_7AAE90
	void Unknown_7AAED0(bool on);							// 0x7AAED0  // NAME 1 [on]: neutral

	RefCountPtr<GalaxyMapClass::SystemData> Data;					// +0x18  // NAME 2: what it holds
	std::vector<RefCountPtr<GalaxyMapRender::SectorRender> > Sectors;	// +0x1C  // NAME 2: what it holds
	bool Position;											// +0x2C	// NAME 3 agree qwen+sonnet; was Unknown2C
};



// A sector (table 0xB05910; 0x3C bytes)
class GalaxyMapRender::SectorRender : public GalaxyMapRender::ObjectRender  // NAME 5 thunk confirmed; was GalaxyMapRenderSectorClass: what it holds
{
public:
	SectorRender(const RefCountPtr<GalaxyMapClass::SectorData> &data);	// 0x7AAF20  // NAME 2 builder [data 2]
	virtual ~SectorRender();					// 0x7AB3A0 (deleting 0x7AB370)  // NAME 5 thunk confirmed
	virtual void Release_Item();							// +0x08 0x7AB5B0
	virtual bool Needs_Update() { return(IsPlanet); }			// +0x14 0x7AB320
	virtual RefCountPtr<GalaxyMapClass::BaseData> Get_Data() const { return(Data); }	// +0x10 0x7AB340  // NAME 5 thunk confirmed
	virtual void Update();									// +0x18 0x7ABC60 (FAIL_IF '!robj')
	virtual bool Add_To_Scene(const RefCountPtr<SceneClass> &scene);	// +0x1C 0x7ABB80 (FAIL_IF '!scene')
	virtual SceneClass *Remove_From_Scene();				// +0x20 0x7ABC10

	bool Attach_To_System(std::hash_map<unsigned int, RefCountPtr<GalaxyMapRender::SystemRender> > &systems, bool explored);	// 0x7AB6D0  // NAME 2 builder [systems 2, explored 2]; was Unknown_7AB6D0: finds the sector's system, adds itself to its Sectors, sets its colour; explored is 0x7A5400's
	void Update_Position(GalaxyMapClient *map, const Vector3 &offset, Vector3 *position);	// 0x7AB8B0  // NAME 3 agree qwen+sonnet [map 1 neutral, offset 1 neutral, position 1 neutral]; was Unknown_7AB8B0: neutral
	Vector3 &Get_Color(Vector3 &color, bool invert);	// 0x7ABA70 (FAIL_IF '!sys_data': the colour)  // NAME 3 agree qwen+sonnet [invert 3 agree]; was Unknown_7ABA70: 1 - colour
	void Add_Gate(const RefCountPtr<GalaxyMapRender::GateRender> &gate);	// 0x7ABDD0  // NAME 3 agree qwen+sonnet [gate 1 neutral]; was Unknown_7ABDD0: what it stores
	void Clear_Gates();									// 0x7ABFE0	// NAME 3 agree qwen+sonnet; was Unknown_7ABFE0
	void Update_Color(bool invert);						// 0x7AC070  // NAME 3 agree qwen+sonnet [invert 3 agree]; was Unknown_7AC070: as 0x7ABA70's
	void Unknown_7AC130(bool visible, bool show_inter, bool show_intra, bool place_name);	// 0x7AC130 (FAIL_IF '!robj')  // NAME 1 [visible, place_name]: what it does with them; show_inter / show_intra are 0x7AD090's flags (the client passes its 2nd and 3rd arguments)
	const RefCountPtr<GalaxyMapRender::GateRender> &Get_Gate(const RefCountPtr<GalaxyMapRender::SectorRender> &to) const;	// 0x7AC7B0  // NAME 5 thunk probable [to 1 neutral]; was Find_Gate_To: const; its static and guard then lie in the client's .bss order; the gate to that sector, _null when there is none

	RefCountPtr<GalaxyMapClass::SectorData> Data;					// +0x18  // NAME 2: what it holds
	std::vector<RefCountPtr<GalaxyMapRender::GateRender> > Gates;	// +0x1C  // NAME 2: what it holds
	RefCountPtr<GalaxyMapRender::SystemRender> System;			// +0x2C  // NAME 1: 0x7AB6D0 looks it up by the sector's Unknown10
	RefCountPtr<FontSys> Name;								// +0x30 (GALAXY_MAP_SECTOR_NAME)  // NAME 2: the string template
	RefCountPtr<RenderObjClass> Dot;						// +0x34 (sm_dot)  // NAME 2: the asset's
	bool IsPlanet;											// +0x38 (the data's types 7, 8)  // NAME 3 agree qwen+sonnet; was Planet: sm_planet
	bool Explored;											// +0x39  // NAME 1: 0x7A5400's
};

// A line's base (table 0xB058B8; 0xC bytes)
class GalaxyMapRender::LineRender : public GalaxyMapRender::BaseRender  // NAME 5 thunk confirmed; was GalaxyMapRenderLineClass: what it is
{
public:
	LineRender();								// 0x7AA1B0  // NAME 5 thunk confirmed
	virtual ~LineRender() { LineRender::Release_Item(); }	// 0x7AA300 (deleting 0x7AA2D0)  // NAME 5 thunk confirmed
	virtual void Release_Item();							// +0x08 0x7AA3C0  // NAME 1 neutral: the base's
	virtual RenderObjClass *Peek_RObj();					// +0x0C 0x7AA400  // NAME 2 builder: the base's

	RefCountPtr<GalaxyMapLineRObj> Line;				// +0x08  // NAME 2 builder: the FAIL_IF's '!line'
	RefCountPtr<GalaxyMapLineRObj> &Get_Line();			// 0x7AD070 (out of line in the client)
};

// A gate (table 0xB05974; 0x1C bytes)
class GalaxyMapRender::GateRender : public GalaxyMapRender::LineRender  // NAME 5 thunk confirmed; was GalaxyMapRenderGateClass: what it holds
{
public:
	GateRender(const RefCountPtr<GalaxyMapClass::GateData> &data);	// 0x7AC870  // NAME 2 builder [data 2]
	virtual ~GateRender() {}					// 0x7ACA00 (deleting 0x7AC9D0)  // NAME 5 thunk confirmed
	virtual void Release_Item();							// +0x08 0x7ACB20
	virtual RefCountPtr<GalaxyMapClass::BaseData> Get_Data() const { return(Data); }	// +0x10 0x7AC9A0  // NAME 5 thunk confirmed

	bool Link_Sectors(std::hash_map<unsigned int, RefCountPtr<GalaxyMapRender::SectorRender> > &sectors);	// 0x7ACBB0  // NAME 3 agree qwen+sonnet [sectors 1 neutral]; was Unknown_7ACBB0: what it finds
	void Unknown_7ACEF0(INIClass &ini);						// 0x7ACEF0 (FAIL_IF '!From', '!To')  // NAME 1 [ini]: the caller's
	float Unknown_7AD090(bool show_inter, bool show_intra, bool place);	// 0x7AD090 (FAIL_IF '!line')  // NAME 1 [show_inter, show_intra, place]: what it does with them (the line is hidden when the flag for its kind, inter- or intra-system, is false)
	float Distance_To_Point(const Vector3 &point);				// 0x7AD5B0: the distance to the line, -1 off it  // NAME 3 agree qwen+sonnet [point 1 neutral]; was Unknown_7AD5B0: neutral
	void Unknown_7AD850(const Vector3 &point);				// 0x7AD850 (FAIL_IF '!line', '!to_name', '!from_name')  // NAME 2 builder [to_name, from_name]: the FAIL_IFs'
	void Update_Flip(const Vector3 &a, const Vector3 &b);	// 0x7ADFC0  // NAME 3 agree qwen+sonnet [a 1 neutral, b 1 neutral]; was Unknown_7ADFC0: neutral
	const RefCountPtr<GalaxyMapRender::SectorRender> &Get_Near_Sector();	// 0x7AE220 (no caller: a .cpp function)	// NAME 3 agree qwen+sonnet; was Unknown_7AE220

	RefCountPtr<GalaxyMapClass::GateData> Data;					// +0x0C  // NAME 2: what it holds
	RefCountPtr<GalaxyMapRender::SectorRender> From;			// +0x10  // NAME 5 assert: galaxy_map_render.cpp l.1683
	RefCountPtr<GalaxyMapRender::SectorRender> To;				// +0x14  // NAME 2 builder: the FAIL_IF's
	bool Intra;												// +0x18 (both sectors in one system)  // NAME 2: 'IntraGateLine'
	bool Flipped;											// +0x19  // NAME 1: which end is the near one
};

#endif // __GALAXY_MAP_RENDER_H

/*
**	Reconstruction notes
**
**	The client names this header (galaxy_map_render.h's __FILE__ 0xB9E9F4: G_ASSERT(false) on line 194,
**	the item base's Update 0x7A9B80). The classes' names are neutral (D10, D24) except
**	GalaxyMapRender (class-from-file); the layouts come from the constructors 0x7A6020,
**	0x7A9B20, 0x7AA1B0, 0x7AA420, 0x7AAF20, 0x7AC870 and the tables 0xB0593C (item base: Delete_This,
**	the deleting destructor, Release_Item, two pure slots, Needs_Update, Update, Add_To_Scene,
**	Remove_From_Scene), 0xB0588C (mesh), 0xB058B8 (line), 0xB058E4 (system), 0xB05910 (sector),
**	0xB05974 (gate). The item base's destructor 0x7A9CC0 stores only RefCountClass's table: implicit.
**	GalaxyMapSystemRObj / GalaxyMapLineRObj are galaxy_map_robj.h's (the line's include keeps the
**	lines of the stand-ins it replaced); the line is held as RefCountPtr<GalaxyMapLineRObj>
**	(Create_NEW 0x692680 and ~RefCountPtr 0x6926F0 are loadingview.cpp's +0x64 instance; segline_create.cpp's RefCountPtr<SegmentedLineClass> has its own, ~ 0x498BC0).
*/
