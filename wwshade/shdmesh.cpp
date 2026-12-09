/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**	Modified for the Earth & Beyond client reconstruction: each change is recorded at the end of this file.
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : WWShade                                                      *
 *                                                                                             *
 *                     $Archive:: wwshade/shdmesh.cpp														$*
 *                                                                                             *
 *                   Org Author:: Jani P                                               *
 *                                                                                             *
 *                       Author : Kenny Mitchell                                               * 
 *                                                                                             * 
 *                     $Modtime:: 07/12/02 10:31a                                              $*
 *                                                                                             *
 *                    $Revision:: 1                                                           $*
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 *---------------------------------------------------------------------------------------------*/

#include "shdmesh.h"
#include "shdsubmesh.h"
#include "shdrenderer.h"
#include "rinfo.h"
#include "camera.h"
#include "dx8wrapper.h"
#include "wwdebug.h"
#include "wwprofile.h"
#include "mesh.h"
#include "meshmdl.h"

ShdMeshClass::ShdMeshClass() 
: 	Name("UnNamed"),
	LightEnvironment(NULL),
	Applying_Shadow_Map(false)
{
}

ShdMeshClass::ShdMeshClass(const ShdMeshClass & src) 
:	RenderObjClass(src),	
	Name(src.Name),
	LightEnvironment(NULL),
	Applying_Shadow_Map(false)
{
	Free();
	SubMeshes.Resize(src.SubMeshes.Length());
	for (int i=0;i<SubMeshes.Length();++i) 
	{
		SubMeshes[i].Mesh=NULL;
		SubMeshes[i].Renderer=NULL;
		REF_PTR_SET(SubMeshes[i].Mesh,src.SubMeshes[i].Mesh);
	}
}

ShdMeshClass::~ShdMeshClass()
{
	Free();
	// TODO TODO TODO!!!!!
}

RenderObjClass * ShdMeshClass::Clone() const
{
	return new ShdMeshClass(*this);
}

const char * ShdMeshClass::Get_Name() const
{
	return Name;
}

void ShdMeshClass::Set_Name(const char * name)
{
	Name = name;
}

/***********************************************************************************************
 * ShdMeshClass::Free -- Releases all memory/assets in use by this mesh                           *
 *                                                                                             *
 * INPUT:                                                                                      *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   1/6/98     GTH : Created.                                                                 *
 *=============================================================================================*/
void ShdMeshClass::Free()
{
	for (int i=0;i<SubMeshes.Length();++i)
	{
		REF_PTR_RELEASE(SubMeshes[i].Mesh);
		if (SubMeshes[i].Renderer) 
		{
			delete SubMeshes[i].Renderer;
			SubMeshes[i].Renderer=NULL;
		}
	}
}
 
int ShdMeshClass::Get_Num_Polys() const
{
	int count = 0;
	for (int i=0; i<SubMeshes.Length(); i++) 
	{
		count+= SubMeshes[i].Mesh->Get_Polygon_Count();
	}
	return count;
}












void ShdMeshClass::Render(RenderInfoClass& rinfo)
{
	WWPROFILE("ShdMeshClass::Render");
	if (Is_Not_Hidden_At_All() == false) 
	{
		return;
	}

//	DX8_RECORD_MESH_RENDER();

	// TODO: Static sort lists
	Set_Lighting_Environment(rinfo.light_environment);
	const FrustumClass & frustum=rinfo.Camera.Get_Frustum();

	// if rendering shadow remember camera info
	if ((rinfo.Current_Override_Flags()&RenderInfoClass::RINFO_OVERRIDE_SHADOW_RENDERING))
	{
		// is generating shadow map
		Set_Is_Self_Shadowed();

		// set texture projector
		Texture_Projector=rinfo.Texture_Projector;

		Unset_Is_Applying_Shadow_Map();
	}
	else if (Is_Self_Shadowed())
	{
		// is applying shadow map
		Set_Is_Applying_Shadow_Map();
		Unset_Is_Self_Shadowed();
	}
	else
	{
		Unset_Is_Applying_Shadow_Map();
	}


	// TODO: What to do with SKINS?
	if (1)//CollisionMath::Overlap_Test(frustum,Get_Bounding_Box())!=CollisionMath::OUTSIDE ) 
	{
//		bool rendered_something = false;

		// TODO: Override flags, decals and material passes (probably in the submesh rendering)
		for (int i=0;i<SubMeshes.Length();++i) 
		{
			if (!SubMeshes[i].Renderer) 
			{
				SubMeshes[i].Renderer=ShdRendererClass::Peek_Instance()->Register_Mesh(this,SubMeshes[i].Mesh);
			}

			SubMeshes[i].Renderer->Render(rinfo);
		}

		// TODO: RendererDebugger
	}


}

//void ShdMeshClass::Render_Material_Pass(MaterialPassClass * pass,IndexBufferClass * ib)
//{
//
//}

void ShdMeshClass::Special_Render(SpecialRenderInfoClass & rinfo)
{
}

/***********************************************************************************************
 * ShdMeshClass::Cast_Ray -- compute a ray intersection with this mesh                            *
 *                                                                                             *
 * INPUT:                                                                                      *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   6/17/98    GTH : Created.                                                                 *
 *=============================================================================================*/
bool ShdMeshClass::Cast_Ray(RayCollisionTestClass & raytest)
{
	if ((Get_Collision_Type() & raytest.CollisionType) == 0) return false;	
	if (raytest.IgnoreTranslucentMeshes && Is_Translucent()!=0) return false;
	if (Is_Animation_Hidden()) return false;
	if (raytest.Result->StartBad) return false;

	Matrix3D world_to_obj;
	Matrix3D world=Get_Transform();

	// if aligned or oriented rotate the mesh so that it's aligned to the ray
/*	if (Model->Get_Flag(MeshModelClass::ALIGNED)) {
			Vector3 mesh_position;
			world.Get_Translation(&mesh_position);
			world.Obj_Look_At(mesh_position,mesh_position - raytest.Ray.Get_Dir(),0.0f);
	} else if (Model->Get_Flag(MeshModelClass::ORIENTED)) {		
			Vector3 mesh_position;
			world.Get_Translation(&mesh_position);
			world.Obj_Look_At(mesh_position,raytest.Ray.Get_P0(),0.0f);
	}
*/
	world.Get_Orthogonal_Inverse(world_to_obj);
	RayCollisionTestClass objray(raytest,world_to_obj);

	for (int i=0;i<SubMeshes.Length();++i) {
		if (SubMeshes[i].Mesh->Cast_Ray(objray)) {
			// transform result back into original coordinate system
			raytest.CollidedRenderObj = this;
			Matrix3D::Rotate_Vector(world,raytest.Result->Normal, &(raytest.Result->Normal));
			if (raytest.Result->ComputeContactPoint) {
				Matrix3D::Transform_Vector(world,raytest.Result->ContactPoint, &(raytest.Result->ContactPoint));
			}
			return true;
		}
	}
	
	return false;
}

/***********************************************************************************************
 * ShdMeshClass::Cast_AABox -- cast an AABox against this mesh                                    *
 *                                                                                             *
 * INPUT:                                                                                      *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   6/17/98    GTH : Created.                                                                 *
 *=============================================================================================*/
bool ShdMeshClass::Cast_AABox(AABoxCollisionTestClass & boxtest)
{
	if ((Get_Collision_Type() & boxtest.CollisionType) == 0) return false;
	if (boxtest.Result->StartBad) return false;

	for (int i=0;i<SubMeshes.Length();++i) {
		// This function analyses the tranform to call optimized functions in certain cases
		if (SubMeshes[i].Mesh->Cast_World_Space_AABox(boxtest, Get_Transform())) {
			boxtest.CollidedRenderObj = this;
			return true;
		}
	}

	return false;
}

/***********************************************************************************************
 * Cast_OBBox -- Cast an obbox against this mesh                                               *
 *                                                                                             *
 * INPUT:                                                                                      *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   6/17/98    GTH : Created.                                                                 *
 *=============================================================================================*/
bool ShdMeshClass::Cast_OBBox(OBBoxCollisionTestClass & boxtest)
{
	if ((Get_Collision_Type() & boxtest.CollisionType) == 0) return false;
	if (boxtest.Result->StartBad) return false;

	/*
	** transform into the local coordinate system of the mesh.
	*/
	const Matrix3D & tm = Get_Transform();
	Matrix3D world_to_obj;
	tm.Get_Orthogonal_Inverse(world_to_obj);
	OBBoxCollisionTestClass localtest(boxtest,world_to_obj);

	for (int i=0;i<SubMeshes.Length();++i) {
		if (SubMeshes[i].Mesh->Cast_OBBox(localtest)) {

		/*
		** If we hit, transform the result of the test back to the original coordinate system.
		*/
			boxtest.CollidedRenderObj = this;
			Matrix3D::Rotate_Vector(tm,boxtest.Result->Normal, &(boxtest.Result->Normal));
			if (boxtest.Result->ComputeContactPoint) {
				Matrix3D::Transform_Vector(tm,boxtest.Result->ContactPoint, &(boxtest.Result->ContactPoint));
			}
			return true;
		}
	}

	return false;
}

/***********************************************************************************************
 * ShdMeshClass::Intersect_AABox -- test for intersection with given AABox                     *
 *                                                                                             *
 * The AAbox given is assumed to be in world space.  Since meshes aren't generally in world    *
 * space, the test must be transformed into our local coordinate system (which turns it into   *
 * an OBBox...)                                                                                *
 *                                                                                             *
 * INPUT:                                                                                      *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   1/19/00    gth : Created.                                                                 *
 *=============================================================================================*/
bool ShdMeshClass::Intersect_AABox(AABoxIntersectionTestClass & boxtest)
{
	if ((Get_Collision_Type() & boxtest.CollisionType) == 0) return false;

	Matrix3D inv_tm;
	Get_Transform().Get_Orthogonal_Inverse(inv_tm);
	OBBoxIntersectionTestClass local_test(boxtest,inv_tm);
	
	for (int i=0;i<SubMeshes.Length();++i) {
		if (SubMeshes[i].Mesh->Intersect_OBBox(local_test)) return true;
	}
	return false;
}

/***********************************************************************************************
 * ShdMeshClass::Intersect_OBBox -- test for intersection with the given OBBox                 *
 *                                                                                             *
 * The given OBBox is assumed to be in world space so we need to transform it into the mesh's  *
 * local coordinate system.                                                                    *
 *                                                                                             *
 * INPUT:                                                                                      *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   1/19/00    gth : Created.                                                                 *
 *=============================================================================================*/
bool ShdMeshClass::Intersect_OBBox(OBBoxIntersectionTestClass & boxtest)
{
	if ((Get_Collision_Type() & boxtest.CollisionType) == 0) return false;

	Matrix3D inv_tm;
	Get_Transform().Get_Orthogonal_Inverse(inv_tm);
	OBBoxIntersectionTestClass local_test(boxtest,inv_tm);

	for (int i=0;i<SubMeshes.Length();++i) {
		if (SubMeshes[i].Mesh->Intersect_OBBox(local_test)) return true;
	}
	return false;
}

/***********************************************************************************************
 * ShdMeshClass::Add_Dependencies_To_List -- Add dependent files to the list.                     *
 *                                                                                             *
 * INPUT:                                                                                      *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   3/18/99    PDS : Created.                                                                 *
 *   6/05/02	 KJM : Added dependency calculation for shader system
 *=============================================================================================*/
void ShdMeshClass::Add_Dependencies_To_List
(
	DynamicVectorClass<StringClass> &file_list,
	bool										textures_only
)
{
	// loop through sub meshes
	for (int i=0;i<SubMeshes.Length();i++) 
	{
		ShdInterfaceClass* shd=SubMeshes[i].Mesh->Peek_Shader();
			
		for (int tidx=0;tidx<shd->Get_Texture_Count();tidx++)
		{
			TextureClass* texture=shd->Peek_Texture(tidx);	
			if (texture)
			{
				file_list.Add(texture->Get_Full_Path());
			}
		}
	}

	RenderObjClass::Add_Dependencies_To_List (file_list, textures_only);
	return ;
}

/***********************************************************************************************
 * ShdMeshClass::Update_Cached_Bounding_Volumes -- default collision sphere.                      *
 *                                                                                             *
 * INPUT:                                                                                      *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   5/14/2001    NH : Created.                                                                *
 *=============================================================================================*/
void ShdMeshClass::Update_Cached_Bounding_Volumes(void) const
{
	Get_Obj_Space_Bounding_Sphere(CachedBoundingSphere);

	CachedBoundingSphere.Center = Get_Transform() * CachedBoundingSphere.Center;

	// If we are camera-aligned or -oriented, we don't know which way we are facing at this point,
	// so the box we return needs to contain the sphere. Otherewise do the normal computation.
/*	if (Model->Get_Flag(MeshModelClass::ALIGNED) || Model->Get_Flag(MeshModelClass::ORIENTED)) {
		CachedBoundingBox.Center = CachedBoundingSphere.Center;
		CachedBoundingBox.Extent.Set(CachedBoundingSphere.Radius, CachedBoundingSphere.Radius, CachedBoundingSphere.Radius);
	} else {
*/		Get_Obj_Space_Bounding_Box(CachedBoundingBox);
		CachedBoundingBox.Transform(Get_Transform());
//	}

	Validate_Cached_Bounding_Volumes();
}

/***********************************************************************************************
 * ShdMeshClass::Get_Obj_Space_Bounding_Sphere -- returns obj-space bounding sphere            *
 *                                                                                             *
 * INPUT:                                                                                      *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   1/19/00    gth : Created.                                                                 *
 *=============================================================================================*/
void ShdMeshClass::Get_Obj_Space_Bounding_Sphere(SphereClass & sphere) const
{
	if (SubMeshes.Length()) {
		SubMeshes[0].Mesh->Get_Bounding_Sphere(&sphere);
		// If there are more than one submesh, merge all bounding spheres
		for (int i=1;i<SubMeshes.Length();++i) {
			SphereClass tmp_s;
			SubMeshes[i].Mesh->Get_Bounding_Sphere(&tmp_s);
			sphere+=tmp_s;
		}
	}
	else {
		sphere.Center.Set(0,0,0);
		sphere.Radius = 1.0f;
	}
}

/***********************************************************************************************
 * ShdMeshClass::Get_Obj_Space_Bounding_Box -- returns the obj-space bounding box                 *
 *                                                                                             *
 * INPUT:                                                                                      *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   1/19/00    gth : Created.                                                                 *
 *=============================================================================================*/
void ShdMeshClass::Get_Obj_Space_Bounding_Box(AABoxClass & box) const
{
	if (SubMeshes.Length()) {
		SubMeshes[0].Mesh->Get_Bounding_Box(&box);
		// If there are more than one submesh, merge all bounding boxes
		for (int i=1;i<SubMeshes.Length();++i) {
			AABoxClass tmp_b;
			SubMeshes[i].Mesh->Get_Bounding_Box(&tmp_b);
			
			box.Add_Box(tmp_b);
		}
	}
	else {
		box.Init(Vector3(0,0,0),Vector3(1,1,1));
	}
}

/*********************************************************************************************** 
 * ShdMeshClass::Load -- creates a shader mesh out of a shader mesh chunk in a .w3d file       * 
 *                                                                                             * 
 * INPUT:                                                                                      * 
 * 																														  * 
 * OUTPUT:                                                                                     * 
 *                                                                                             * 
 * WARNINGS:                                                                                   * 
 *                                                                                             * 
 * HISTORY:                                                                                    * 
 *   05/21/2002 KM  : Created.                                                                 * 
 *=============================================================================================*/
WW3DErrorType ShdMeshClass::Load_W3D(ChunkLoadClass& cload)
{
	//	Open the first chunk, it should be the shader mesh name
	cload.Open_Chunk();
	
	if (cload.Cur_Chunk_ID()!=W3D_CHUNK_SHDMESH_NAME)
	{
		WWDEBUG_SAY(("Invalid format shader mesh.\n"));
		return WW3D_ERROR_LOAD_FAILED;
	}

	// read name
	char buf[MAX_PATH];
	cload.Read(buf,cload.Cur_Chunk_Length());
	cload.Close_Chunk();
	Name=buf;

	// open header
	W3dShdMeshHeaderStruct hdr;
	cload.Open_Chunk();
	if 
	(
		cload.Read
		(
			&hdr,
			sizeof(W3dShdMeshHeaderStruct)
		)!=sizeof(W3dShdMeshHeaderStruct)
	)
	{
		return WW3D_ERROR_LOAD_FAILED;
	}
	cload.Close_Chunk();

	// Process the header

	// Set Bounding Info
	Vector3 min(hdr.BoxMin.X,hdr.BoxMin.Y,hdr.BoxMin.Z);
	Vector3 max(hdr.BoxMax.X,hdr.BoxMax.Y,hdr.BoxMax.Z);

	CachedBoundingBox.Init_Min_Max(min,max);

	Vector3 cntr(hdr.SphCenter.X,hdr.SphCenter.Y,hdr.SphCenter.Z);
	CachedBoundingSphere.Init(cntr,hdr.SphRadius);

	// Flags (todo)

	// user text
	

	// next are the sub meshes
	Free();
	SubMeshes.Resize(hdr.NumSubMeshes);
	for (int i=0;i<SubMeshes.Length(); ) 
	{
		cload.Open_Chunk();

		if (cload.Cur_Chunk_ID()==W3D_CHUNK_SHDMESH_USER_TEXT)
		{
			// todo
			cload.Read(buf,cload.Cur_Chunk_Length());
		}
		else
		{
			ShdSubMeshClass* ssmesh=NEW_REF(ShdSubMeshClass,());
			if (ssmesh==NULL) 
			{
				WWDEBUG_SAY(("ShdMeshClass::Load_W3D - Failed to allocate sub mesh\r\n"));
				return WW3D_ERROR_LOAD_FAILED;
			}

			SubMeshes[i].Mesh=ssmesh;
			SubMeshes[i].Renderer=NULL;
			REF_PTR_SET(SubMeshes[i].Mesh,SubMeshes[i].Mesh);

			ssmesh->Load_W3D(cload);
			
			
			i++;
		}

		cload.Close_Chunk();
	}

	// Pull interesting stuff out of the w3d attributes bits
	int col_bits = (hdr.Attributes & W3D_MESH_FLAG_COLLISION_TYPE_MASK) >> W3D_MESH_FLAG_COLLISION_TYPE_SHIFT;
	Set_Collision_Type( col_bits << 1 );
	Set_Hidden(hdr.Attributes & W3D_MESH_FLAG_HIDDEN);

	return WW3D_ERROR_OK;
}













// Earth & Beyond client (reconstruction): changes to Zero Hour's shdmesh.cpp (frozen 2026-11-07 from importer.py)
// EnB: ShdMeshClass::Cast_Ray (line 222 at the freeze): ShdMeshClass::Cast_Ray as the client has it (0xA09580): tests
//       the ray's byte at +0x40 (Renegade's IgnoreTranslucentMeshes) before Is_Translucent; the client has no Zero Hour
//       CheckTranslucent
// EnB: ShdMeshClass::Update_Cached_Bounding_Volumes (line 442 at the freeze):
//       ShdMeshClass::Update_Cached_Bounding_Volumes 0xA09ED0 transforms the centre into temporaries with no aliasing
//       test: operator *, as MeshClass's (ww3d2/mesh.cpp), not Transform_Vector
// EnB: Line 515 at the freeze: ShdMeshClass::Load_W3D ends with the collision type and hidden bit (0xA0A380: no
//       cast-shadow or translucency loops); no Init_From_Legacy_Mesh
// EnB: ShdMeshClass::Load_W3D (line 542 at the freeze): ShdMeshClass::Load_W3D 0xA0A380 assigns the name inline
//       (StringClass::operator= at 0xA0A3E2), no virtual Set_Name call
// EnB: ShdMeshClass::Load_W3D (line 603 at the freeze): ShdMeshClass::Load_W3D 0xA0A380 does not name its sub-meshes:
//       ssmesh->Load_W3D (0xA0A60A) is followed by i++ (0xA0A60D); its frame is one StringClass smaller (0x16C)
// EnB: ShdMeshClass::Load_W3D (line 614 at the freeze): ShdMeshClass::Load_W3D ends with the collision type and hidden
//       bit (0xA0A380: no cast-shadow or translucency loops); no Init_From_Legacy_Mesh
// EnB: ShdMeshClass::ShdMeshClass (line 49 at the freeze): 0xA08F80: the client's StringClass(const TCHAR *)
//       calls _mbslen (wwshade built with _MBCS, docs/library-matching.md); exact with _MBCS and /YX
// EnB: ShdMeshClass::Get_Num_Vertices (line 128 on 2026-12-09): its lines blanked, not in the client: no caller, no copy
//       of its bytes in client.exe, and shdmesh.obj has no room for it (Get_Num_Polys 0xA09400 is followed directly by
//       Render 0xA09430); the declaration stays
// EnB: ShdMeshClass::Get_Sub_Mesh_Count (line 619 on 2026-12-09): its lines blanked, not in the client: no caller, no
//       copy of its bytes in client.exe, and shdmesh.obj has no room for it (Load_W3D 0xA0A380 is followed directly
//       by the SimpleVecClass<ShdSubMeshStruct> destructor 0xA0A670); the declaration stays
// EnB: ShdMeshClass::Peek_Sub_Mesh (line 624 on 2026-12-09): its lines blanked, as Get_Sub_Mesh_Count (no caller, no
//       copy of its bytes in client.exe, no room in shdmesh.obj); the declaration stays
