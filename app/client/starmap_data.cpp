// starmap_data.cpp: the icon and the top-view mesh a client object shows on the starmap (0x7BE600-0x7BF810); notes at the end
#include <string>
#include "starmap_data.h"
#include "radar_system_data_cache.h"
#include "navigation_data.h"
#include "client.h"
#include "co.h"
#include "assetmgr.h"
#include "rendobj.h"
#include "dynamesh.h"
#include "shader.h"
#include "matrix3d.h"
#include "sphere.h"
#include "vector2i.h"
#include "..\shared\g_assert.h"

extern int MeshPolygonCount;	// NAME 2 builder (0xB9F38C)
extern int MeshVertexCount;	// NAME 2 builder (0xB9F390)
#include "camera_manager.h"	// CameraManagerClass::Unknown_79B6B0 (0x79B6B0)
const char *Unknown_7BF4C0(ClientObjectClass *co);
float Unknown_7BF630();

#include "..\shared\robj2texture.h"

class StarmapRenderObject : public DynamicMeshClass  // NAME 5 thunk confirmed
{
public:
	StarmapRenderObject(int max_polys, int max_verts) : DynamicMeshClass(max_polys, max_verts) {}	// NAME 5 thunk confirmed [max_polys 2, max_verts 2]
	virtual bool Cast_Ray(RayCollisionTestClass &raytest) { return(false); }	// +0xD0 0x7BF450 (not hit by the mouse)  // NAME 5 thunk confirmed [raytest 2]
};






static Vector2i SmallTextureSize(0x80, 0x80);	// 0xBE8778  // NAME 2: what 0x7BEF50 uses it for
static Vector2i LargeTextureSize(0x100, 0x100);	// 0xBE8780  // NAME 2: what 0x7BEF50 uses it for
static float PCIconSize = 0.0f;					// 0xBE8788  // NAME 2: what it holds

// @0x7BE640
StarmapDataClass::StarmapDataClass(ClientObjectClass *co) :
	RadarIconDataClass(co, NULL),
	LastPosition(0.0f, 0.0f, 0.0f),
	Mesh(NULL),
	Texture(NULL),
	Radius(0.0f),
	LastSize(-1.0f),
	IsUnknownIcon(false)
{
	Set_Icon(Unknown_7BF4C0(co));
	Peek_Client()->Set_Objects_Changed(true);
}

// @0x7BE780
StarmapDataClass::~StarmapDataClass()
{
	Remove_From_Scene();
}

// @0x7BE860
void StarmapDataClass::Set_Icon(const char *icon_name)
{
	RadarIconDataClass::Set_Icon(icon_name);
	RefCountPtr<RenderObjClass> robj = Get_RObj();  // NAME 2 builder
	if (robj) {
		robj->Set_Sort_Level(3);
	}
}

// @0x7BE900
bool StarmapDataClass::Remove_From_Scene()
{
	if (Mesh && Mesh->Peek_Scene()) {
		Mesh->Remove();
	}
	return(RadarIconDataClass::Remove_From_Scene());
}

// @0x7BE940
RefCountPtr<RenderObjClass> StarmapDataClass::Get_RObj() const
{
	return(Mesh);
}

// @0x7BE970
bool StarmapDataClass::Update(RadarSystemDataCacheClass *cache, const Vector3 &pos, const RefCountPtr<SceneClass> &scene)
{
	bool changed = false;
	if (LastPosition != pos) {
		changed = true;
		LastPosition = pos;
	}
	ClientObjectClass *co = Peek_Client_Object();




















































	G_ASSERT(co);
	if (Add_To_Scene(scene)) {
		changed = true;
		Radius = co ? co->Get_Radius() : 0.0f;
	}
	NavigationDataClass *nav = cache->Get_Navigation_Data();
	if (nav) {
		if (nav->PlayerHasVisited) {
			if (IsUnknownIcon) {
				Set_Icon(Unknown_7BF4C0(co));
				Peek_Client()->Set_Objects_Changed(true);
				IsUnknownIcon = false;
			}
		} else if (!IsUnknownIcon) {
			Set_Icon("m_unknown");
			Peek_Client()->Set_Objects_Changed(true);
			IsUnknownIcon = true;
		}
	}
	Update_Icon_Color();
	return(changed);
}

// @0x7BEAD0
void StarmapDataClass::Set_Icon_Position(const Vector3 &pos, const Vector2 &position, float angle, float size, bool rotate_icon)  // NAME 5 thunk probable [pos 2, position 2, angle 2, size 2, rotate_icon 2]
{
	Matrix3D tm(pos);
	if (rotate_icon) {
		tm.Rotate_Z(angle);
	}
	Get_Icon_RObj()->Set_Transform(tm);
	Position = position;
	if (!IsUnknownIcon) {
		float s = size * Radius;
		s = s + s;
		if (Unknown_7BF630() < s) {
			if (Mesh == NULL)
				Create_Mesh();
			if (Mesh == NULL)
				return;
			if (Mesh->Peek_Scene() == NULL) {
				Mesh->Add(Peek_Scene());
			}
			if (size != LastSize) {
				float half = size * Radius;
				Mesh->Resize(MeshPolygonCount, MeshVertexCount);
				Mesh->Set_Texture(Texture.Peek());
				Mesh->Set_Shader(ShaderClass::_PresetAdditive2DShader);
				float neg = -half;
				Mesh->Begin_Tri_Strip();
				Mesh->Vertex(neg, neg, 0, 0.0f, 1.0f);
				Mesh->Vertex(half, neg, 0, 1.0f, 1.0f);
				Mesh->Vertex(neg, half, 0, 0.0f, 0.0f);
				Mesh->Vertex(half, half, 0, 1.0f, 0.0f);
				Mesh->End_Tri_Strip();
				LastSize = size;
			}
			if (!rotate_icon) {
				tm.Rotate_Z(angle);
			}
			Mesh->Set_Transform(tm);
			return;
		}
	}
	if (Mesh && Mesh->Peek_Scene()) {
		Mesh->Remove();
	}
}

// @0x7BEF20
Vector3 StarmapDataClass::Get_Icon_Position()
{
	return(Get_Icon_RObj()->Get_Position());
}











// @0x7BEF50
void StarmapDataClass::Create_Mesh()
{
	if (Mesh == NULL) {
	ClientObjectClass *co = Peek_Client_Object();



















	if (!co) { G_ASSERT(co); } else {
	RenderObjClass *robj = co->RenderObject;
	if (!robj) { G_ASSERT(robj); } else {
	bool is_ship = false;
	if (co->Unknown_6F5A40()) {
		is_ship = co->Unknown_7008B0();
	}
	Matrix3D old_tm = robj->Get_Transform();
	Matrix3D rotation(true);
	rotation.Rotate_Z(1.5707963705062866);
	robj->Set_Transform(rotation);
	SphereClass sphere;
	if (is_ship) {
		float radius = CameraManagerClass::Unknown_79B6B0();
		sphere.Center.Set(0, 0, 0);
		sphere.Radius = radius * 0.70710677f * 1.5;
	} else {
		sphere = robj->Get_Bounding_Sphere();
		sphere.Radius *= 0.70710677f;
	}
	NavigationDataClass *nav = Get_Navigation_Data(Peek_Client_Object(), false);
	const Vector2i &size = (nav && nav->IsHuge) ? LargeTextureSize : SmallTextureSize;  // NAME 2 builder
	RObj2Texture r2t(size, Vector2i(0, 0), Vector2i(0, 0));
	r2t.IsOrtho = true;
	r2t.Format = WW3D_FORMAT_R5G6B5;
	Texture = Create_Get(r2t.Render_TextureMap(robj, &sphere));
	Mesh = Create_NEW(new StarmapRenderObject(MeshPolygonCount, MeshVertexCount));
	Mesh->Disable_Sort();
	Mesh->Set_Sort_Level(4);
	LastSize = -1.0f;
	robj->Set_Transform(old_tm);
	}
	}
	}
}

// @0x7BF4C0
const char *Unknown_7BF4C0(ClientObjectClass *co)
{






















	FAIL_IF(!co) return("m_dead");
	switch (co->Type) {
		case OBJECT_TYPE_NPC: return("m_npc");
		case OBJECT_TYPE_PC: return("m_pc");
		case OBJECT_TYPE_CAPITAL: return("m_cap");
		case OBJECT_TYPE_PLANET: return("m_planet");
		case OBJECT_TYPE_MISSILE: return("m_misile");
		case OBJECT_TYPE_ITEM: return("m_item");
		case OBJECT_TYPE_NEBULA: return("m_nebula");
		case OBJECT_TYPE_RESOURCE:
		case OBJECT_TYPE_HARVESTABLE: return("m_resrce");
		case OBJECT_TYPE_GATE: return("m_gate");
		case OBJECT_TYPE_STARBASE: return("m_sbase");
		case OBJECT_TYPE_MINE: return("m_mine");
		case OBJECT_TYPE_DRONE: return("m_drone");
		case OBJECT_TYPE_DECO: return("m_deco");
		case OBJECT_TYPE_PLANET_STRUCTURE: return("m_build");
		case OBJECT_TYPE_HULK: break;
		default:






			G_ASSERT(false);
			break;
	}
	return("m_dead");
}

// @0x7BF630
float Unknown_7BF630()
{
	if (PCIconSize == 0.0f) {
		RefCountPtr<RenderObjClass> robj = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("m_pc"));

		FAIL_IF(!robj) return(0.0f);
		PCIconSize = robj->Get_Bounding_Sphere().Radius * 2.0f;
	}
	return(PCIconSize);
}

int MeshPolygonCount = 2;	// NAME 2 builder: the mesh's polygons; was Unknown_B9F38C
int MeshVertexCount = 4;	// NAME 2 builder: the mesh's vertices; was Unknown_B9F390

/*
**	Notes
**
**	The client's __FILE__ 0xB9F3A4. The object opens with the two Vector2i statics' initialisers at 0x7BE600 and
**	0x7BE620; 0x7BE5A0, before them, closes radar_system_data_cache.cpp (it numbers two locale facets from 0xBE3B44).
**	Create_Mesh wraps the new mesh with Create_NEW (no Add_Ref: the client's out-of-line copy 0x7BF770 stores the
**	pointer alone and the caller's operator= adds the one reference).
**	Mesh is a RefCountPtr<StarmapRenderObject>: the thunk order names ~RefCountPtr<StarmapRenderObject> 0x7BF7A0 (the
**	constructor's unwind of +0x28) and Create_NEW<StarmapRenderObject> 0x7BF770. The derived type's derived-to-base
**	conversions at every Mesh-> call grow Set_Icon_Position's inline budget by about two brace pairs: written with
**	braced Mesh == NULL guards, the 4th Vertex inlines its UV where the client calls 0x6B71E0; any two unbraced
**	one-statement ifs in the function give the client's code (SM1, run 2026-12-09). PLACEMENT: provisional (D137): which two guards the client leaves unbraced is not shown.
**	Update_Transform's shader is _PresetAdditive2DShader: 0x7BEC81 copies the preset at 0xC01180, whose bits
**	ShaderClass's initialiser 0x93B2B0 sets to 0x94037 (source and destination blend ONE: SC_ADD_2D; retail's draw
**	dump shows SRCBLEND=DESTBLEND=ONE). The picture is RObj2Texture's R5G6B5 texture, which has no alpha: drawn
**	additively its black background vanishes, with Alpha2D it was an opaque black square (gap 8).
*/
