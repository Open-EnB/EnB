// Earth & Beyond client (reconstruction): app\Client\galaxy_map_render.cpp (notes at the end)
#include <math.h>
#include <algorithm>
#include "galaxy_map_render.h"
#include "galaxy_map_client.h"
#include "fontdatabase.h"
#include "fontmanager.h"
#include "..\common\galaxy_map.h"
#include "..\..\wwlib\ini.h"
#include "..\..\ww3d2\scene.h"
#include "..\..\ww3d2\camera.h"
#include "..\..\ww3d2\assetmgr.h"
#include "..\..\ww3d2\coltest.h"
#include "colmath.h"
#include "lineseg.h"
#include "aabox.h"
#include "wwmath.h"
#include "matrix3d.h"


#include "..\shared\ro_funcs.h"


#include "shared/auxdata/unknown_root_time.h"	// Get_Milliseconds alone: the client's galaxy_map_render.obj has no _PermStringInit initialiser (auxdata.h's permstr.h)

static int SectorNameSortLevel = 9;	// .data 0xB9E934: the sector name's sort level  // NAME 3 agree qwen+sonnet; was Unknown_B9E934: neutral (D10)
static int Unknown_B9E938 = 9;			// .data 0xB9E938: a second 9, which nothing reads  // NAME 1 [Unknown_B9E938]: neutral (D10)
static float Unknown_B9E93C = 1.5f;	// .data 0xB9E93C: how near a gate line picks  // NAME 1: neutral (D10)

typedef std::hash_map<int, RefCountPtr<GalaxyMapRenderSystemClass> > RenderSystemsType;	// NAME 3 agree qwen+sonnet: what it holds
typedef std::hash_map<int, RefCountPtr<GalaxyMapRenderSectorClass> > RenderSectorsType;	// NAME 3 agree qwen+sonnet: what it holds
typedef std::hash_map<int, RefCountPtr<GalaxyMapRenderGateClass> > RenderGatesType;		// NAME 3 agree qwen+sonnet: what it holds
static GalaxyMapRenderSystemClass *New_Item(const RefCountPtr<GalaxyMapSystemClass> &data) { return(new GalaxyMapRenderSystemClass(data)); }	// 0x7A9370 (static: called without a thunk)  // NAME 3 agree qwen+sonnet [data 2]: what it does
static GalaxyMapRenderSectorClass *New_Item(const RefCountPtr<GalaxyMapSectorClass> &data) { return(new GalaxyMapRenderSectorClass(data)); }	// 0x7A93F0 (static)  // NAME 2 builder [data 2]: as the other overloads
static GalaxyMapRenderGateClass *New_Item(const RefCountPtr<GalaxyMapGateClass> &data) { return(new GalaxyMapRenderGateClass(data)); }	// for Create_Item 0x7B0E10 (inlined there)  // NAME 3 agree qwen+sonnet: as the other overloads


















































































template <class CONTAINER, class T>
static bool Find_Item(RefCountPtr<T> &result, CONTAINER &container, int id)	// NAME 3 agree qwen+sonnet: what it does
{
	CONTAINER::iterator it = container.find(id);
	if (it != container.end()) {
		result = (*it).second;
		FAIL_IF(!result) { return(false); }
		return(true);
	}	return(false);
}
// 0x7B0E10: Create_Item<GalaxyMapRenderGateClass> (0x7A8B70 calls it)
template <class CONTAINER, class T, class DATA>
static bool Create_Item(RefCountPtr<T> &result, CONTAINER &container, const RefCountPtr<DATA> &data, const RefCountPtr<SceneClass> &scene)	// NAME 3 agree qwen+sonnet: what it does
{
	int id = data->Get_Hash_ID();
	if (!Find_Item(result, container, id)) {
		result = Create_NEW(New_Item(data));
		container[id] = result;
		if (scene) { result->Add_To_Scene(scene); }
		return(true);
	}
	return(false);
}







template <class CONTAINER>
static void Remove_Item(CONTAINER &container, const RefCountPtr<GalaxyMapRenderItemClass> &item)	// NAME 3 agree qwen+sonnet: what it does
{
	CONTAINER::iterator it = container.find(item->Get_Data()->Get_Hash_ID());
	FAIL_IF(it == container.end()) { return; }
	item->Release_Item();
	container.erase(it);
}

template <class CONTAINER>
static void Clear_Items(CONTAINER &container)	// NAME 3 agree qwen+sonnet: what it does
{
	for (CONTAINER::iterator it = container.begin(); it != container.end(); ) {
		CONTAINER::iterator here = it;
		++it;
		(*here).second->Release_Item();
		container.erase(here);
	}
}

template <class CONTAINER>
static void Remove_Stale_Items(CONTAINER &container)	// NAME 3 agree qwen+sonnet: what it does
{
	for (CONTAINER::iterator it = container.begin(); it != container.end(); ) {
		RefCountPtr<GalaxyMapDataClass> data = (*it).second->Get_Data();
		if (data->Is_In_Galaxy_Map()) {
			++it;
		} else {
			CONTAINER::iterator here = it;
			++it;
			(*here).second->Release_Item();
			container.erase(here);
		}
	}
}







template <class CONTAINER>
static void Add_Items(CONTAINER &container, const RefCountPtr<SceneClass> &scene)	// NAME 3 agree qwen+sonnet: what it does
{

	FAIL_IF(!scene) { return; }
	for (CONTAINER::iterator it = container.begin(); it != container.end(); ++it) {
		(*it).second->Add_To_Scene(scene);
	}
}

template <class CONTAINER>
static void Remove_Items(CONTAINER &container)	// NAME 3 agree qwen+sonnet: what it does
{
	for (CONTAINER::iterator it = container.begin(); it != container.end(); ++it) {
		(*it).second->Remove_From_Scene();
	}
}

template <class T, class CONTAINER>
static void Find_Nearest(RefCountPtr<T> &result, CONTAINER &container, const LineSegClass &ray, const Vector3 &pos)	// NAME 3 agree qwen+sonnet: what it does
{
	float best = FLT_MAX;
	result = NULL;
	for (CONTAINER::iterator it = container.begin(); it != container.end(); ++it) {
		RefCountPtr<T> item = *it;
		Vector3 contact;
		if (item->Intersect(ray, &contact)) {
			float d = (contact - pos).Length2();
			if (best > d) { best = d; result = item; }
		}
	}
}

template <class T, class CONTAINER>
static void Find_Nearest_Second(RefCountPtr<T> &result, CONTAINER &container, const LineSegClass &ray, const Vector3 &pos)	// NAME 3 agree qwen+sonnet: what it does
{
	float best = FLT_MAX;
	result = NULL;
	for (CONTAINER::iterator it = container.begin(); it != container.end(); ++it) {
		RefCountPtr<T> item = (*it).second;
		Vector3 contact;
		if (item->Intersect(ray, &contact)) {
			float d = (contact - pos).Length2();
			if (best > d) { best = d; result = item; }
		}
	}
}


















GalaxyMapRendererClass::GalaxyMapRendererClass(GalaxyMapClient *map) :
	GalaxyMap(map), HomeSectorID(0), Unknown14(FLT_MAX, FLT_MAX), Unknown1C(-FLT_MAX, -FLT_MAX), Version(0), NextUpdateTime(0),
	Systems(100), Sectors(100), Gates(100), Point(0.0f, 0.0f, 0.0f), MaxSystemRadius(1.0f), SystemZoomMinRadius(10.0f)
{
	Unknown_BE67BC->Load("fc_radar.ini");



	G_ASSERT(GalaxyMap);
	HomeSectorRObj = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("sm_sector_home"));
	Load_Ini();
}

GalaxyMapRendererClass::~GalaxyMapRendererClass()
{
	Clear();
	Unknown_BE67BC->Unload("fc_radar.ini");
}

void GalaxyMapRendererClass::Clear()
{
	Unknown_7A9840();
	UpdateList.clear();
	Clear_Items(Gates);
	Clear_Items(Sectors);
	Clear_Items(Systems);
	Version = 0;
}

void GalaxyMapRendererClass::Load_Ini()
{
	INIClass ini("galaxy_map_c.ini");
	SystemZoomMinRadius = ini.Get_Float("Render", "SystemZoomMinRadius", SystemZoomMinRadius);
}

bool GalaxyMapRendererClass::Has_Pick()
{
	if (PickedSystem || PickedSector || PickedGate) { return(true); }
	return(false);
}



































void GalaxyMapRendererClass::Unknown_7A6AB0(const RefCountPtr<SceneClass> &scene, const RefCountPtr<CameraClass> &camera)
{




	FAIL_IF(!scene) { return; }
	FAIL_IF(!camera) { return; }
	Scene = scene;
	Camera = camera;
	Add_Items(Systems, Scene);
	Add_Items(Sectors, Scene);
	Add_Items(Gates, Scene);
}














void GalaxyMapRendererClass::Unknown_7A6DD0()
{
	FAIL_IF(!HomeSectorRObj) { return; }
	if (HomeSectorRObj->Peek_Scene()) { HomeSectorRObj->Remove(); }
	Unknown_7A7450();
	Remove_Items(Systems);
	Remove_Items(Sectors);
	Remove_Items(Gates);
	Scene = NULL;
	Camera = NULL;
}
















bool GalaxyMapRendererClass::Unknown_7A7070(bool arg)
{

	FAIL_IF(!GalaxyMap) { return(false); }
	if (arg) {
		Load_Ini();
		NextUpdateTime = 0;
		Version = 0;
	}
	int version = GalaxyMap->Version;
	if (version != Version && NextUpdateTime < Get_Milliseconds()) {
		Unknown_7A8B70();
		Version = version;
		NextUpdateTime = Get_Milliseconds() + 1000;
		Set_Home_Sector(HomeSectorID);
		Unknown_7A7D70(true);
		return(true);
	}
	for (std::vector<RefCountPtr<GalaxyMapRenderItemClass> >::iterator it = UpdateList.begin(); it != UpdateList.end(); ++it) {
		(*it)->Update();
	}
















	FAIL_IF(!HomeSectorRObj) { return(false); }
	Matrix3D tm = HomeSectorRObj->Get_Transform();
	tm.Rotate_Z(0.01f);
	HomeSectorRObj->Set_Transform(tm);
	return(false);
}
// 0x7A72C0 (t's first definition before the test and dz a double copy of dir.Z: the client keeps dz twice on the FPU, one copy popped by fdivrp and three pops on the near branch; attempts.py show 0x7A72C0)















void GalaxyMapRendererClass::Unknown_7A72C0(float x, float y)
{
	FAIL_IF(!Camera) { return; }
	Vector3 from;
	Vector3 to;
	Camera->Un_Project(to, Vector2((x + x) - 1.0f, -((y + y) - 1.0f)));
	Vector3 pos = Camera->Get_Position();
	Vector3 dir = to - pos; float t = -pos.Z; double dz = dir.Z;
	if (fabs(dz) < WWMATH_EPSILON) {
		Point = pos;
	} else {
		t /= dz;
		Point = pos + dir * t;
	}
	bool changed = Unknown_7A7560();
	Unknown_7A7D70(changed);
}

void GalaxyMapRendererClass::Unknown_7A7450()
{
	Unknown_7A7D70(Unknown_7A9840());
}


bool GalaxyMapRendererClass::Unknown_7A7560()
{
	bool changed = false;
	Matrix3D tm = Camera->Get_Transform();
	if (fabs(tm[2][3]) < 25.0f) {
		tm.Translate_Z(25.0f);
	}
	Vector3 from = tm.Get_Translation();
	Vector3 to = from; to += (Point - from) * 2.0f;
	LineSegClass ray(from, to);
	RefCountPtr<GalaxyMapRenderSystemClass> system;
	Find_Nearest_Second(system, Systems, ray, Point);
	if (system != PickedSystem) {
		Unknown_7A9840();
		PickedSystem = system;
		changed = true;
	}
	if (PickedSystem) {
		RefCountPtr<GalaxyMapRenderSectorClass> sector;
		PickedSystem->Find_Nearest_Sector(sector, ray, Point);
		if (sector != PickedSector) {
			changed = true;
			PickedSector = sector;
		}
	}
	if (PickedSystem) {
		PickedGate = NULL;
	} else {
		bool search = true;
		if (PickedGate) {
			float d = PickedGate->Distance_To_Point(Point);
			search = (d <= 0.0f || d >= Unknown_B9E93C);
		}
		if (search) {
			RefCountPtr<GalaxyMapRenderGateClass> gate;
			float nearest = Unknown_B9E93C;
			for (RenderGatesType::iterator g = Gates.begin(); g != Gates.end(); ++g) {
				const RefCountPtr<GalaxyMapRenderGateClass> &item = (*g).second;
				if (!item->Intra) {
					float dist = item->Distance_To_Point(Point);
					if (dist > 0.0f && dist < nearest) {
						nearest = dist;
						gate = item;
					}
				}
			}
			if (PickedGate != gate) {
				PickedGate = gate;
				changed = true;
				GateHoverPoint = Point;
			}
		}
	}
	return(changed);
}














void GalaxyMapRendererClass::Unknown_7A7D70(bool changed)
{
	if (changed) {
		bool show = true;
		if (PickedSector) {
			for (RenderSectorsType::iterator it = Sectors.begin(); it != Sectors.end(); ++it) {
				if ((*it).second != PickedSector) { (*it).second->Unknown_7AC130(false, false, false, false); }
			}
			PickedSector->Unknown_7AC130(true, true, true, true);
			show = false;
		} else if (PickedSystem) {
			for (RenderSectorsType::iterator it = Sectors.begin(); it != Sectors.end(); ++it) {
				(*it).second->Unknown_7AC130(true, false, false, false);
			}
			PickedSystem->Show_Sectors();
		} else if (PickedGate) {
			for (RenderSectorsType::iterator it = Sectors.begin(); it != Sectors.end(); ++it) {
				(*it).second->Unknown_7AC130(false, false, false, false);
			}
			PickedGate->Unknown_7AD850(Point);
		} else {
			for (RenderSectorsType::iterator it = Sectors.begin(); it != Sectors.end(); ++it) {
				(*it).second->Unknown_7AC130(true, true, false, false);
			}
		}
		for (RenderSystemsType::iterator s = Systems.begin(); s != Systems.end(); ++s) {
			(*s).second->Unknown_7AAED0(show);
		}
	} else if (PickedGate) {
		PickedGate->Update_Flip(Point, GateHoverPoint);
	}
}






















































































































































// 0x7A83D0
void GalaxyMapRendererClass::Unknown_7A83D0(SphereClass &sphere, bool arg)
{
	if (PickedSystem) {
		RenderObjClass *robj = PickedSystem->Peek_RObj();	// NAME 3 agree qwen+sonnet
		if (robj) {
			sphere = robj->Get_Bounding_Sphere();
		} else {

			G_ASSERT(false);
			sphere.Center = Point;
			sphere.Radius = MaxSystemRadius;
		}
		sphere.Radius = MAX(SystemZoomMinRadius, sphere.Radius);
		if (arg) { sphere.Radius = sphere.Radius + sphere.Radius; }
	} else if (GalaxyMapRenderGateClass *gate = PickedGate.Peek()) {
		if (arg) {
			Vector3 a;
			Vector3 b;
			gate->From->Get_Position(a);
			gate->To->Get_Position(b);
			Vector3 d = a - b;
			d *= 0.5f;
			sphere.Center = d + b;
			sphere.Radius = (a - b).Length() * 0.5f;
		} else {
			RenderObjClass *robj = PickedGate->Get_Near_Sector()->Peek_RObj();	// NAME 3 agree qwen+sonnet







			FAIL_IF(!robj) { return; }
			sphere = robj->Get_Bounding_Sphere();
			sphere.Radius = MaxSystemRadius;
		}
	} else if (arg) {
		sphere = Bounds;
	} else {
		sphere.Center = Point;
		sphere.Radius = MaxSystemRadius;
	}
	sphere.Radius = MAX(SystemZoomMinRadius, sphere.Radius);
}

























bool GalaxyMapRendererClass::Set_Home_Sector(int arg)
{
	HomeSectorID = arg;
	RefCountPtr<GalaxyMapRenderSectorClass> sector;
	Find_Item(sector, Sectors, arg);
	if (!sector) { return(false); }
	Vector3 pos;
	sector->Get_Position(pos);
	if (Scene) {
		FAIL_IF(!HomeSectorRObj) { return(false); }
		if (!HomeSectorRObj->Peek_Scene()) { HomeSectorRObj->Add(Scene.Peek()); }
		HomeSectorRObj->Set_Position(pos);
		Vector3 color; sector->Get_Color(color, true);
		Unknown_496110(HomeSectorRObj.Peek(), color.X, color.Y, color.Z);
	}
	return(true);
}

bool GalaxyMapRendererClass::Get_Home_Bounds(SphereClass &sphere)
{
	RefCountPtr<GalaxyMapRenderSectorClass> sector;
	Find_Item(sector, Sectors, HomeSectorID);
	if (sector) {
		const RefCountPtr<GalaxyMapRenderSystemClass> &saved = PickedSystem;
		PickedSystem = sector->System;
		Unknown_7A83D0(sphere, false);
		PickedSystem = saved;
		return(true);
	}
	sphere = Bounds;
	return(false);
}

// NOT EXACT: raw 48 (down from 189), regs-masked 10 (down from 23), masked 46, frame 0x60/0x60 exact, UNWIND 0 exact, 79/79 calls exact, 0 surplus thunks (sector insert converting ctor inlined at 0x7A9078, continue release inlined at 0x7A9047), 0-byte image extent delta (1623/1628 -> 0x660); no dead code (unused map local dropped): GalaxyMap*IteratorClass::Get_Current() inline accessors, sector const RefCountPtr<SceneClass> &scene = Scene, Remove_Item(Sectors, render), UpdateList.push_back(render); left: gate loop reuses edi from sector scene ref (~10 regs-masked rows), stale loops' eax/ecx/edx naming (15 rows; see attempts.csv)




































void GalaxyMapRendererClass::Unknown_7A8B70()
{


	
	FAIL_IF(!GalaxyMap) { return; }
	Unknown_7A9840();
	UpdateList.clear();
	Remove_Stale_Items(Sectors);
	Remove_Stale_Items(Systems);
	Remove_Stale_Items(Gates);
	GalaxyMapSystemIteratorClass systems(GalaxyMap);
	for (; systems.Get_Current(); systems.Next()) {
		RefCountPtr<GalaxyMapRenderSystemClass> render;
		if (!Create_Item(render, Systems, systems.Get_Current(), Scene)) {
			render->Clear_Sectors();
		}






	}
	GalaxyMapSectorIteratorClass sectors(GalaxyMap);
	const RefCountPtr<SceneClass> &scene = Scene;	// NAME 2 builder: sector loop's scene reference
	for (; sectors.Get_Current(); sectors.Next()) {
		RefCountPtr<GalaxyMapRenderSectorClass> render;
		if (!Create_Item(render, Sectors, sectors.Get_Current(), scene)) {
			render->Clear_Gates();
		}



		bool attached = render->Attach_To_System(Systems, GalaxyMap->Unknown_7A5400(sectors.Get_Current()));	// NAME 2 builder
		if (!attached) {
			Remove_Item(Sectors, render); continue;
		}
		if (render->Needs_Update()) {
			UpdateList.push_back(render);
		}


	}
	GalaxyMapGateIteratorClass gates(GalaxyMap);
	for (; gates.Get_Current(); gates.Next()) {
		RefCountPtr<GalaxyMapRenderGateClass> render;
		Create_Item(render, Gates, gates.Get_Current(), Scene);
		if (!render->Link_Sectors(Sectors)) {
			RefCountPtr<GalaxyMapRenderItemClass> item(render);	// NAME 2 builder
			Remove_Item(Gates, item);
		}
	}
	Unknown_7A9500();
}






























void GalaxyMapRendererClass::Unknown_7A9500()
{
	Unknown14.Set(FLT_MAX, FLT_MAX);
	Unknown1C.Set(-FLT_MAX, -FLT_MAX);
	MaxSystemRadius = 1.0f;
	for (RenderSystemsType::iterator it = Systems.begin(); it != Systems.end(); ++it) {


		GalaxyMapRenderSystemClass *sys_rend = (*it).second.Peek();
		FAIL_IF(!sys_rend) { continue; }
		const SphereClass &sphere = sys_rend->Unknown_7AAB60(GalaxyMap);
		Unknown_7A97A0(sphere);
		if (sphere.Radius > MaxSystemRadius) { MaxSystemRadius = sphere.Radius; }
	}
	float width = (Unknown1C.X - Unknown14.X) * 0.5f;
	float height = (Unknown1C.Y - Unknown14.Y) * 0.5f;
	float y = height + Unknown14.Y;
	float x = width + Unknown14.X;
	float radius = (width > height) ? width : height;
	Bounds.Center.Y = y; Bounds.Center.X = x;
	Bounds.Radius = radius; Bounds.Center.Z = 0.0f;
	INIClass ini("galaxy_map_c.ini");
	for (RenderGatesType::iterator g = Gates.begin(); g != Gates.end(); ++g) {
		(*g).second->Unknown_7ACEF0(ini);
	}
}

void GalaxyMapRendererClass::Unknown_7A97A0(const SphereClass &sphere)
{
	float v = (sphere.Center.X - sphere.Radius) - SystemZoomMinRadius;
	if (v < Unknown14.X) { Unknown14.X = v; }
	v = (sphere.Center.X + sphere.Radius); v += SystemZoomMinRadius;
	if (Unknown1C.X < v) { Unknown1C.X = v; }
	v = (sphere.Center.Y - sphere.Radius) - SystemZoomMinRadius;
	if (v < Unknown14.Y) { Unknown14.Y = v; }
	v = (sphere.Center.Y + sphere.Radius); v += SystemZoomMinRadius;
	if (Unknown1C.Y < v) { Unknown1C.Y = v; }
}

bool GalaxyMapRendererClass::Unknown_7A9840()
{
	bool result = false;
	if (PickedSystem) {
		PickedSystem->Clear_Highlight();
		PickedSystem = NULL;
		result = true;
	}
	if (PickedSector) {
		PickedSector = NULL;
		result = true;
	}
	if (PickedGate) {
		PickedGate = NULL;
		result = true;
	}
	return(result);
}





















































void GalaxyMapRenderItemClass::Release_Item() { Remove_From_Scene(); }	// 0x7A9920
bool GalaxyMapRenderItemClass::Add_To_Scene(const RefCountPtr<SceneClass> &scene)
{
	FAIL_IF(!scene) { return(false); }
	RenderObjClass *robj = Peek_RObj();	// NAME 3 agree qwen+sonnet
	if (robj && !robj->Peek_Scene()) {
		robj->Add(scene.Peek());
		return(true);
	}
	return(false);
}

SceneClass *GalaxyMapRenderItemClass::Remove_From_Scene()
{
	RenderObjClass *robj = Peek_RObj();	// NAME 3 agree qwen+sonnet
	if (robj) {
		SceneClass *scene = robj->Peek_Scene();
		if (scene) {
			robj->Remove();
			return(scene);
		}
	}
	return(NULL);
}

bool GalaxyMapRenderMeshClass::Intersect(const LineSegClass &ray, Vector3 *contact)
{
	RenderObjClass *robj = Peek_RObj();	// NAME 3 agree qwen+sonnet
	if (!robj) { return(false); }
	CastResultStruct sphere_result;
	if (CollisionMath::Collide(ray, robj->Get_Bounding_Sphere(), &sphere_result)) {
		CastResultStruct box_result;
		box_result.ComputeContactPoint = (contact != NULL);
		if (CollisionMath::Collide(ray, robj->Get_Bounding_Box(), &box_result)) {
			if (contact) {
				*contact = box_result.ContactPoint;
			}
			return(true);
		}
	}
	return(false);
}

GalaxyMapRenderMeshClass::GalaxyMapRenderMeshClass() :
	Scale(1.0f, 1.0f, 1.0f)
{
}
void GalaxyMapRenderMeshClass::Release_Item() { Remove_From_Scene(); RObj = NULL; }	// 0x7A9CE0  // NAME 1 neutral: what it does
bool GalaxyMapRenderMeshClass::Set_RObj(const char *name)
{
	RefCountPtr<RenderObjClass> robj;	// NAME 3 agree qwen+sonnet
	if (name && *name) {
		robj = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(name));
	}
	return(Set_RObj(robj));
}

bool GalaxyMapRenderMeshClass::Set_RObj(const RefCountPtr<RenderObjClass> &robj)
{
	SceneClass *scene = Remove_From_Scene();
	RObj = robj;
	Unknown_496AE0(RObj.Peek(), true);
	if (scene) { Add_To_Scene(Create_Peek(scene)); }
	return(true);
}






















void GalaxyMapRenderMeshClass::Set_Scale(const Vector3 &scale)
{
	FAIL_IF(!RObj) { return; }


	FAIL_IF(scale.X < WWMATH_EPSILON) { return; }
	FAIL_IF(scale.Y < WWMATH_EPSILON) { return; }
	FAIL_IF(scale.Z < WWMATH_EPSILON) { return; }
	if (Scale.X != scale.X || Scale.Y != scale.Y || Scale.Z != scale.Z) {
		Vector3 ratio = scale; ratio.X /= Scale.X; ratio.Y /= Scale.Y; ratio.Z /= Scale.Z;
		RObj->Scale(ratio.X, ratio.Y, ratio.Z);
		Scale = scale;
	}
}

void GalaxyMapRenderMeshClass::Set_Color(const Vector3 &color)
{
	Unknown_496110(RObj.Peek(), color.X, color.Y, color.Z);
}







void GalaxyMapRenderMeshClass::Get_Position(Vector3 &position)
{
	RenderObjClass *robj = Peek_RObj();	// NAME 3 agree qwen+sonnet
	FAIL_IF(!robj) { return; }
	position = robj->Get_Position();
}
GalaxyMapRenderLineClass::GalaxyMapRenderLineClass()
{
	Line = Create_NEW(new GalaxyMapLineRObj());
}
void GalaxyMapRenderLineClass::Release_Item() { Remove_From_Scene(); Line = NULL; }	// 0x7AA3C0  // NAME 1 neutral: what it does
RenderObjClass *GalaxyMapRenderLineClass::Peek_RObj() { return(Line.Peek()); }	// 0x7AA400  // NAME 2 builder: the base's
GalaxyMapRenderSystemClass::GalaxyMapRenderSystemClass(const RefCountPtr<GalaxyMapSystemClass> &data) :
	Data(data), Position(false)
{
	RefCountPtr<GalaxyMapSystemRObj> robj = Create_NEW(new GalaxyMapSystemRObj(Data));	// NAME 3 agree qwen+sonnet
	Set_RObj(robj);
}


GalaxyMapRenderSystemClass::~GalaxyMapRenderSystemClass()
{
	Release_Item();


}

inline void GalaxyMapRenderSystemClass::Release_Item()
{
	GalaxyMapRenderMeshClass::Release_Item();
	Clear_Sectors();
	Data = NULL;
}

void GalaxyMapRenderSystemClass::Clear_Sectors()
{
	Sectors.clear();
}

void GalaxyMapRenderSystemClass::Add_Sector(const RefCountPtr<GalaxyMapRenderSectorClass> &sector)
{
	Sectors.push_back(sector);
}





























const SphereClass &GalaxyMapRenderSystemClass::Unknown_7AAB60(GalaxyMapClient *map)
{
	static SphereClass sphere;
	RenderObjClass *robj = Peek_RObj();	// NAME 3 agree qwen+sonnet

	FAIL_IF(!robj) { return(sphere); }
	FAIL_IF(!map) { return(sphere); }
	Vector3 pos = Data->Position; pos *= Data->Scale;
	pos = map->Unknown_7A5470(pos);
	robj->Set_Position(pos);
	std::vector<Vector3> points;
	for (std::vector<RefCountPtr<GalaxyMapRenderSectorClass> >::iterator it = Sectors.begin(); it != Sectors.end(); ++it) {








		const RefCountPtr<GalaxyMapRenderSectorClass> &sector = *it;
		FAIL_IF(!sector) { continue; }
		Vector3 point;
		sector->Update_Position(map, pos, &point);
		points.push_back(point);
	}
	((GalaxyMapSystemRObj *)robj)->Unknown_7B3440(points);
	return(robj->Get_Bounding_Sphere());
}







void GalaxyMapRenderSystemClass::Show_Sectors()
{
	for (std::vector<RefCountPtr<GalaxyMapRenderSectorClass> >::iterator it = Sectors.begin(); it != Sectors.end(); ++it) {
		const RefCountPtr<GalaxyMapRenderSectorClass> &sector = *it;
		FAIL_IF(!sector) { continue; }
		sector->Unknown_7AC130(true, false, true, false);
	}
}



void GalaxyMapRenderSystemClass::Find_Nearest_Sector(RefCountPtr<GalaxyMapRenderSectorClass> &result, const LineSegClass &ray, const Vector3 &pos)
{
	RenderObjClass *robj = Peek_RObj();	// NAME 3 agree qwen+sonnet
	FAIL_IF(!robj) { return; }
	Find_Nearest(result, Sectors, ray, pos);
	((GalaxyMapSystemRObj *)robj)->Set_Highlight(true);
}


void GalaxyMapRenderSystemClass::Clear_Highlight()
{
	RenderObjClass *robj = Peek_RObj();	// NAME 3 agree qwen+sonnet
	FAIL_IF(!robj) { return; }
	((GalaxyMapSystemRObj *)robj)->Set_Highlight(false);
}

void GalaxyMapRenderSystemClass::Unknown_7AAED0(bool on)
{
	RenderObjClass *robj = Peek_RObj();	// NAME 3 agree qwen+sonnet
	FAIL_IF(!robj) { return; }
	((GalaxyMapSystemRObj *)robj)->Unknown_7B3700(on);
}



GalaxyMapRenderSectorClass::GalaxyMapRenderSectorClass(const RefCountPtr<GalaxyMapSectorClass> &data) :
	Data(data), IsPlanet(false), Explored(false)
{
	const char *name;
	bool big = false;
	switch (data->Type) {
		case GALAXY_MAP_SECTOR:
		case GALAXY_MAP_SECTOR_11:
			name = "sm_sector";
			break;
		case GALAXY_MAP_PLANET:
		case GALAXY_MAP_GAS_GIANT:
			name = "sm_planet";
			IsPlanet = true;
			big = true;
			break;
		default:











			G_ASSERT(false);
			return;
	}
	Set_RObj(name);
	if (big) { Set_Scale(Vector3(1.5f, 1.5f, 1.5f)); }
	Dot = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("sm_dot"));
	Dot->Scale(0.25f);
	Name = Create_NEW(new FontSys("GALAXY_MAP_SECTOR_NAME", 0, NULL));
	Name->Change_Text(Data->Name.c_str(), 0);
	Name->Set_Height(0.1f);
	Name->Set_Sort_Level(SectorNameSortLevel);
	Name->Unknown450 = 2;
	Name->Unknown_6D88F0(0xff000001, 0xffffff, 0xffffff, 0xff000001);
}

GalaxyMapRenderSectorClass::~GalaxyMapRenderSectorClass()
{
	Release_Item();
}

inline void GalaxyMapRenderSectorClass::Release_Item()
{
	GalaxyMapRenderMeshClass::Release_Item();
	Dot = NULL;
	Name = NULL;
	System = NULL;
	Clear_Gates();
	Data = NULL;
}

// 0x7AB6D0: the key through the sector's inline Get_System_ID and the early return give the client's find call and registers
bool GalaxyMapRenderSectorClass::Attach_To_System(RenderSystemsType &systems, bool explored)
{
	Explored = explored;
	RefCountPtr<GalaxyMapRenderSystemClass> system; Vector3 color;
	if (!Find_Item(system, systems, Data->Get_System_ID())) {
		return(false);
	}
	System = system;
	system->Sectors.push_back(Create_Peek(this));
	Set_Color(Get_Color(color, false));
	return(true);
}




















void GalaxyMapRenderSectorClass::Update_Position(GalaxyMapClient *map, const Vector3 &offset, Vector3 *position)
{
	RenderObjClass *robj = Peek_RObj();	// NAME 3 agree qwen+sonnet



	FAIL_IF(!robj) { return; }
	Vector3 pos = map->Unknown_7A54F0(Data->Position);	// NAME 2 builder
	if (position) { *position = pos; }
	pos += offset;
	Matrix3D tm(pos);
	tm.Rotate_Z(DEG_TO_RADF(15.0f));
	robj->Set_Transform(tm);
	Dot->Set_Position(pos);
	pos.Y += 1.0f;
	pos.Z = 2.0f;
	Name->Set_Position(pos);
}











Vector3 &GalaxyMapRenderSectorClass::Get_Color(Vector3 &color, bool invert)
{
	color.Set(0.35f, 0.35f, 0.35f);
	if (Explored && System) {
		GalaxyMapSystemClass *sys_data = System->Data.Peek();




		FAIL_IF(!sys_data) { return(color); }
		color = sys_data->Color;
		color.X = (1.0f - color.X) * 0.2f + color.X;
		color.Y = (1.0f - color.Y) * 0.2f + color.Y;
		color.Z = (1.0f - color.Z) * 0.2f + color.Z;
	}
	if (invert) {
		color.X = 1.0f - color.X;
		color.Y = 1.0f - color.Y;
		color.Z = 1.0f - color.Z;
	}
	return(color);
}

bool GalaxyMapRenderSectorClass::Add_To_Scene(const RefCountPtr<SceneClass> &scene)
{
	if (GalaxyMapRenderMeshClass::Add_To_Scene(scene)) {
		if (Dot) { Dot->Add(scene.Peek()); }
		return(true);
	}
	return(false);
}

SceneClass *GalaxyMapRenderSectorClass::Remove_From_Scene()
{
	SceneClass *scene = GalaxyMapRenderMeshClass::Remove_From_Scene();
	if (scene) {
		if (Dot) { Dot->Remove(); }
	}
	return(scene);
}








void GalaxyMapRenderSectorClass::Update()
{
	RenderObjClass *robj = Peek_RObj();	// NAME 3 agree qwen+sonnet


	FAIL_IF(!robj) { return; }
	Matrix3D tm = robj->Get_Transform();
	tm.Rotate_Z(0.01f);
	robj->Set_Transform(tm);
}

void GalaxyMapRenderSectorClass::Add_Gate(const RefCountPtr<GalaxyMapRenderGateClass> &gate)
{
	Gates.push_back(gate);
}

void GalaxyMapRenderSectorClass::Clear_Gates()
{
	Gates.clear();
}

void GalaxyMapRenderSectorClass::Update_Color(bool invert)
{
	Vector3 color;
	Set_Color(Get_Color(color, invert));
	Name->Change_Color(color);
}



void GalaxyMapRenderSectorClass::Unknown_7AC130(bool visible, bool show_inter, bool show_intra, bool place_name)
{
	RenderObjClass *robj = Peek_RObj();	// NAME 3 agree qwen+sonnet



	FAIL_IF(!robj) { return; }
	robj->Set_Hidden(!visible);
	Update_Color(place_name);


	std::vector<float> angles;
	for (std::vector<RefCountPtr<GalaxyMapRenderGateClass> >::iterator it = Gates.begin(); it != Gates.end(); ++it) {
		float angle = (*it)->Unknown_7AD090(show_inter, show_intra, place_name);
		if (place_name) { angles.push_back(angle); }
	}
	if (place_name) {
		Matrix3D tm(true);
		if (!angles.empty()) {
			std::sort(angles.begin(), angles.end());
			float first = angles.back(); first -= (2.0f * WWMATH_PI);
			float last = angles.front() + (2.0f * WWMATH_PI);
			angles.insert(angles.begin(), first);
			angles.push_back(last);
			float gap = 0.0f;
			float start = first;
			float prev = first;
			for (std::vector<float>::iterator f = angles.begin(); f != angles.end(); ++f) {
				float a = *f; float d = a - prev;
				if (gap < d) { gap = d; start = prev; }
				prev = a;
			}
			Matrix3D rot(true);
			float angle = gap * 0.5f + start;
			if (angle >= WWMATH_PI) { angle -= (2.0f * WWMATH_PI); }
			if (angle < -WWMATH_PI) { angle += (2.0f * WWMATH_PI); }
			angle = WWMath::Clamp(angle, -WWMATH_PI, WWMATH_PI);
			float dist = 2.0f;
			if (fabs(angle) > DEG_TO_RADF(90.0f)) {
				dist = -2.0f;
				rot.Rotate_Z(angle - WWMATH_PI);
				Name->Set_Justify(0, 4);
			} else {
				rot.Rotate_Z(angle);
				Name->Set_Justify(0, 3);
			}
			rot.Set_Translation(robj->Get_Position());
			rot.Translate_X(dist);
			Name->Set_Transform(rot);
		} else {
			tm.Set_Translation(robj->Get_Position());
			tm.Translate_Y(2.0f);
			Name->Set_Transform(tm);
			Name->Set_Justify(2, 0);
		}
		Name->Unknown_6CE7D0(0);
		if (!Name->Peek_Scene()) { Name->Add(robj->Peek_Scene()); }
	} else if (Name->Peek_Scene()) {
		Name->Unknown_6CE7D0(2);
	}
}

const RefCountPtr<GalaxyMapRenderGateClass> &GalaxyMapRenderSectorClass::Find_Gate_To(const RefCountPtr<GalaxyMapRenderSectorClass> &to)
{
	for (std::vector<RefCountPtr<GalaxyMapRenderGateClass> >::iterator it = Gates.begin(); it != Gates.end(); ++it) {
		if ((*it)->To == to) { return(*it); }
	}
	static RefCountPtr<GalaxyMapRenderGateClass> none;
	return(none);
}

GalaxyMapRenderGateClass::GalaxyMapRenderGateClass(const RefCountPtr<GalaxyMapGateClass> &data) :
	Data(data), Intra(false), Flipped(false)
{
}

void GalaxyMapRenderGateClass::Release_Item()
{
	Remove_From_Scene();
	Line = NULL;
	From = NULL;
	To = NULL;
	Data = NULL;
}

bool GalaxyMapRenderGateClass::Link_Sectors(RenderSectorsType &sectors)
{
	From = NULL;
	To = NULL;
	RefCountPtr<GalaxyMapRenderSectorClass> from;
	if (!Find_Item(from, sectors, Data->Get_From_Sector_ID())) { return(false); }
	RefCountPtr<GalaxyMapRenderSectorClass> to;
	if (!Find_Item(to, sectors, Data->Get_To_Sector_ID())) { return(false); }
	From = from;
	To = to;
	From->Gates.push_back(Create_Peek(this));
	return(true);
}








































































void GalaxyMapRenderGateClass::Unknown_7ACEF0(INIClass &ini)
{
	Vector3 color;
	FAIL_IF(!From) {
	} else FAIL_IF(!To) {
	} else {
		const char *name = "IntraGateLine";
		Intra = (From->Data->SystemID == To->Data->SystemID);
		if (!Intra) { name = "InterGateLine"; }
		((GalaxyMapLineRObj *)Get_Line().operator->())->Unknown_7B3F00(ini, name, To->Get_Color(color, Intra), Create_Peek(From->Peek_RObj()), Create_Peek(To->Peek_RObj()));
	}
}


RefCountPtr<GalaxyMapLineRObj> &GalaxyMapRenderLineClass::Get_Line()
{
	return(Line);
}

// NOT EXACT: masked 48, frame 0x64 against the client's 0x68 (47 and 0x68 with the client's Peek_RObj() call before line, removed under D302; attempts.py 0x7AD090); inline-budget (the named scene and colour results give the client's inline else Set_Justify, called Change_Color and cross-jumped 0x6CE7D0 tails; the client inlines name's ~RefCountPtr and so keeps the pointer in esi; ours calls it); the matrix (identity, Set_Translation, Rotate_Z(s, c)), the branch order and '!line' are the client's




float GalaxyMapRenderGateClass::Unknown_7AD090(bool show_inter, bool show_intra, bool place)
{
	float angle = 0.0f;
	GalaxyMapLineRObj *line = (GalaxyMapLineRObj *)Line.Peek();	// NAME 2 builder: the gate's line render object
	FAIL_IF(!line) { return(angle); }
	if (Intra) { line->Hidden = (show_intra == false); } else { line->Hidden = (show_inter == false); }

	RefCountPtr<FontSys> name = To->Name;
	if (place) {
		Vector3 a;
		Vector3 b;
		From->Get_Position(a);
		To->Get_Position(b);
		Vector3 d = b - a;
		d.Normalize();
		Matrix3D tm(true); tm.Set_Translation(a);
		tm.Rotate_Z(d.Y, d.X);
		angle = tm.Get_Z_Rotation();
		if (fabs(angle) > 1.5707964f) {
			tm.Rotate_Z(WWMATH_PI);
			tm.Translate_X(-2.0f);
			name->Set_Justify(0, 4);
		} else {
			tm.Translate_X(2.0f);
			name->Set_Justify(0, 3);
		}
		name->Set_Transform(tm);
		Vector3 color; const Vector3 &to_color = To->Get_Color(color, false); name->Change_Color(to_color);	// NAME 2 builder [color 2, to_color 2]: the far sector's colour
		if (!name->Peek_Scene()) { SceneClass *scene = Line->Peek_Scene(); name->Add(scene); }	// NAME 2 builder
		name->Unknown_6CE7D0(0);
	} else {
		name->Unknown_6CE7D0(2);
	}
	return(angle);
}


float GalaxyMapRenderGateClass::Distance_To_Point(const Vector3 &point)
{
	Vector3 a;
	Vector3 b;
	From->Get_Position(a);
	To->Get_Position(b);
	if (point.X - Unknown_B9E93C > WWMath::Max(a.X, b.X)) { return(-1.0f); }
	if (Unknown_B9E93C + point.X < WWMath::Min(a.X, b.X)) { return(-1.0f); }
	if (point.Y - Unknown_B9E93C > WWMath::Max(a.Y, b.Y)) { return(-1.0f); }
	if (Unknown_B9E93C + point.Y < WWMath::Min(a.Y, b.Y)) { return(-1.0f); }
	Vector2 b2(b.X, b.Y);
	Vector2 a2(a.X, a.Y);
	Vector2 p(point.X, point.Y);
	float dx = a2.X - b2.X; float dy = a2.Y - b2.Y;
	float len = Vector2::Distance(a2, b2);
	if (len < WWMATH_EPSILON) {
		return((p - a2).Length());
	}
	return(fabs(((p.X - b2.X) * dy - (p.Y - b2.Y) * dx) / len));
}














































































float Line_Side(const Vector2 &p, const Vector2 &a, const Vector2 &b);	// external: 0x7ADBC2 calls it through the thunk 0x414F51	// NAME 2 builder [p 2, a 2, b 2]; was Unknown_7ADF80
// The distance of p from the line a-b (the 2D cross product's side in *side), or from a when a == b
static inline float Distance_To_Line(const Vector2 &p, const Vector2 &a, const Vector2 &b, float *side)	// device (D302): inline-helper, holds 0x7AD850 0x7ADF80 0x577940 (written out at its one site, DV1)	// NAME 3 agree qwen+sonnet [p 2, a 2, b 2, side 2]; was Unknown_Distance: what it computes
{
	float dummy;	// the two lengths through Vector2s built from components: the client's inline state for 0x7AD850 (the (a - b) / (p - a) operator forms leave all inline)	// NAME 2 builder: *side's stand-in when the caller passes none
	if (side == NULL) { side = &dummy; }
	Vector2 ab(a.X - b.X, a.Y - b.Y); float len = ab.Length();	// NAME 2 builder [ab, len]
	if (len < 0.0001f) {
		*side = 0.0f;
		return(Vector2(p.X - a.X, p.Y - a.Y).Length());
	}
	*side = Line_Side(p, a, b);
	return(fabs(*side / len));
}

// line is Get_Line()'s reference (0x7AD070, inlined here; the FAIL_IF's '!line'): the client reads [esi+8] again at each use (0x7AD8FE, 0x7ADD8E, 0x7ADDC1). The side test is side <= 0.0f first, its second compare dead (0x7ADBE1)
void GalaxyMapRenderGateClass::Unknown_7AD850(const Vector3 &point)
{


	RefCountPtr<GalaxyMapLineRObj> &line = Get_Line();
	FAIL_IF(!line) return;
	From->Update_Color(Flipped);
	To->Update_Color(!Flipped);
	line->Hidden = false;
	const RefCountPtr<GalaxyMapRenderGateClass> &other = To->Find_Gate_To(From);
	if (other) { GalaxyMapLineRObj *l = other->Line.Peek(); if (l) l->Hidden = false; }
	Vector3 a;
	Vector3 b;
	From->Get_Position(a);
	To->Get_Position(b);
	Matrix3D tm(point);
	Vector3 d = b - a;
	d.Normalize();
	tm.Rotate_Z(d.Y, d.X);



	float side;
	float dist = Distance_To_Line(Vector2(point.X, point.Y), Vector2(a.X, a.Y), Vector2(b.X, b.Y), &side);
	tm.Translate_Y((side <= 0.0f) ? ((side < 0.0f) ? dist : dist) : -dist);




























	RefCountPtr<FontSys> to_name = To->Name;
	FAIL_IF(!to_name) return;

	RefCountPtr<FontSys> from_name = From->Name;
	FAIL_IF(!from_name) return;
	if (fabs(tm.Get_Z_Rotation()) > 1.5707964f) {
		tm.Rotate_Z(WWMATH_PI);
		to_name->Set_Justify(2, 4);
		from_name->Set_Justify(1, 3);
	} else {
		to_name->Set_Justify(1, 3);
		from_name->Set_Justify(2, 4);
	}
	to_name->Unknown_6CE7D0(0);
	to_name->Set_Transform(tm);
	if (!to_name->Peek_Scene()) to_name->Add(Line->Peek_Scene());
	from_name->Unknown_6CE7D0(0);
	from_name->Set_Transform(tm);
	if (!from_name->Peek_Scene()) from_name->Add(Line->Peek_Scene());
}

// 0x7ADF80: the 2D cross product of p - b and a - b (called, not inlined)
float Line_Side(const Vector2 &p, const Vector2 &a, const Vector2 &b)	// NAME 2 builder [p 2, a 2, b 2]; was Unknown_7ADF80: what it computes
{
	return((a.Y - b.Y) * (p.X - b.X) - (p.Y - b.Y) * (a.X - b.X));
}



















































void GalaxyMapRenderGateClass::Update_Flip(const Vector3 &a, const Vector3 &b)
{
	Vector3 pos;
	To->Get_Position(pos);
	bool flipped = Vector3::Distance(a, pos) > Vector3::Distance(b, pos);

	if (flipped != Flipped) {
		Flipped = flipped;
		To->Update_Color(!Flipped);
		From->Update_Color(Flipped);
	}
}

const RefCountPtr<GalaxyMapRenderSectorClass> &GalaxyMapRenderGateClass::Get_Near_Sector()
{
	return(Flipped ? From : To);
}

/*
**	Reconstruction notes
**
**	The object: __FILE__ 0xB9E970 (app\Client\galaxy_map_render.cpp), client 0x7A6020-0x7B2B30. It
**	starts with the constructor right after galaxy_map_focal_point.cpp's object and ends, after its
**	<string> initialiser 0x7B2500, with the late template members it needs (hashtable::resize
**	0x7B2530 / 0x7B2700 / 0x7B28D0 and std::_Construct 0x7B2AA0 / 0x7B2AD0 / 0x7B2B00, called only
**	from here); galaxy_map_robj.cpp starts at 0x7B2B30 (FAIL_IF '_name_scale < WWMATH_EPSILON',
**	line 65). The templates at the top are the FAIL_IFs on lines 124 ('!result'), 152
**	('it == container.end()') and 194 ('!scene') that the members inline.
**
**	Forms: iterators constructed in place, not assigned (an assigned one is kept in registers);
**	the update list holds plain RefCountPtrs (??_G 0x7B18A0, erase 0x7AF400 and _Destroy 0x7AF4A0 are
**	its instances); the destructors call Release_Item, which reaches Remove_From_Scene through
**	the table just stored; New_Item 0x7A9370 / 0x7A93F0 are static (called without a thunk);
**	0x7ABA70, 0x7A83D0 and 0x7A89A0 write their results through references (ret without eax).
**	What stays NOT EXACT (0x7A8B70 and others) is listed in docs/data/attempts.csv (inline budgets in the long members,
**	0x7A8B70 above all, and three order-only residues).
**	GalaxyMapRenderGateClass's constructor 0x7AC870 stays out of line in its one caller,
**	Create_Item<GalaxyMapRenderGateClass> 0x7B0E10 (`new T(data)`, non-null branch), without a pragma
**	(BD5: identical object without it); Create_Item returns false after the creating branch (the client's epilogue
**	for the found case comes last).
**	0x7A8B70's loops: Create_Item for systems and sectors as for gates (inlined there, so Find_Item
**	0x7B14A0 / 0x7B0D70, New_Item and operator[] stay calls, one level deeper), the found branch through
**	the uncalled members 0x7AA8C0 / 0x7ABFE0 (their clear stays a call), the remove branch first;
**	Create_Item calls New_Item; Find_Item tests it != end() first (the client's one return-false tail).
**	0x7A8B70 without dead code (F4, run 2026-12-03-night; residue 303 -> 39): the sector loop's Attach_To_System result
**	in a named bool before its test (one named result gives the function the inline budget the seven dead sums
**	gave: the remove branch and its item temporary inline as the client's), the gate loop's item a named local (the
**	client leas it again after 0x7B1060), the Needs_Update block in the client's polarity. Left: the insert's
**	converting constructor (inline in the client; ours is an out-of-line instance whose thunk the client's table lacks, stage 1's surplus 2026-12-11) and the sector render's release at the continue, the stale loops'
**	eax / ecx / edx naming; three named results reach the client's calls but a frame of 0x68 (attempts.csv).
**	GalaxyMapRenderMeshClass's constructor is a .cpp function: the
**	client keeps an uncalled copy at 0x7A9B20, its derived constructors inline it.
*/
