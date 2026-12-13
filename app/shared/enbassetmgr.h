// Earth & Beyond client (reconstruction): app\Shared\enbassetmgr.h (no string names it; interim placement beside
// enbassetmgr.cpp, D137). E&B's asset manager, the object at *0xBDADC0.
#ifndef ENBASSETMGR_H
#define ENBASSETMGR_H

#include "assetmgr.h"

class MeshClass;
class VertexMaterialClass;
class Vector3;

// E&B's asset manager, 0x408C bytes (ENBAssetManager in the client's strings, table 0xAEA5C8; renamed from the
// stand-in UnknownBDADC0Class in P-MC-3, together with kernel.cpp's own declaration of AssetManager, whose
// mangled name carries the class name). Its own slots: +0x10 Release_Unused_Assets 0x48F2C0, +0x14 Create_Render_Obj 0x48B0F0,
// +0x38 Release_Unused_Textures 0x48F1A0, +0x78 0x48B220.
class ENBAssetManager : public WW3DAssetManager	// NAME 5: the client's profile string 'ENBAssetManager::Create_Render_Obj'
{
public:
	ENBAssetManager();
	virtual ~ENBAssetManager();

	virtual void Release_Unused_Assets(void);									// +0x10
	virtual RenderObjClass *Create_Render_Obj(const char *name);				// +0x14
	virtual void Release_Unused_Textures(void);									// +0x38
	virtual RenderObjClass *Create_Render_Obj(const char *name, float scale, const Vector3 &hsv_shift);	// +0x78  // NAME 5 thunk probable [name 2, scale 2, hsv_shift 2]


	private: void Post_Process(RenderObjClass *robj);										// NAME 3 agree qwen+sonnet: its profile string
	void Make_Mesh_Unique(RenderObjClass *robj, bool geometry, bool colors);	// NAME 5: EA hueshift enbassetmgr.h
	void Make_HLOD_Unique(RenderObjClass *robj, bool geometry, bool colors);	// NAME 5: EA hueshift enbassetmgr.h
	void Make_Unique(RenderObjClass *robj, bool geometry, bool colors);			// NAME 5: EA hueshift enbassetmgr.h
	void Recolor_Vertex_Material(VertexMaterialClass *vmat, const Vector3 &hsv_shift);	// NAME 5 thunk probable [vmat 2, hsv_shift 2]: EA's hueshift name; private and const Vector3 & by the thunk order (the float * / public form is off order)
	void Recolor_Vertices(unsigned int *color, int count, const Vector3 &hsv_shift);		// NAME 5 thunk probable [color 2, count 2, hsv_shift 2]: EA's hueshift name; private and const Vector3 & by the thunk order (the float * / public form is off order)
	TextureClass *Recolor_Texture_One_Time(TextureClass *texture, const Vector3 &hsv_shift);	// 0x48CB40: a recoloured copy made and hashed  // NAME 5 thunk probable [texture 2, hsv_shift 2]; was Recolor_Texture: EA's WW3DAssetManager name, private, by the thunk order
	public: TextureClass *Recolor_Texture(const char *name, const Vector3 &hsv_shift, MipCountType mip);	// 0x48B7B0 (mip goes to Get_Texture)  // NAME 2 builder [name 2, hsv_shift 2, mip 2]: what it does; the thunk order misses with this signature (Recolor_Texture / Get_Texture, with and without mip): the name or the last parameter is not the client's
	private: TextureClass *Find_Texture(const char *name, const Vector3 &hsv_shift);	// 0x48CF90: the cached recoloured copy of the named texture, else NULL  // NAME 5 thunk probable [name 2, hsv_shift 2]; was Unknown_48CF90
	TextureClass *Recolor_Texture(TextureClass *texture, const Vector3 &hsv_shift);	// 0x48CAF0: the cached copy (Find_Texture), else Recolor_Texture_One_Time  // NAME 2 builder [texture 2, hsv_shift 2]; was Unknown_48CAF0: EA's WW3DAssetManager member with this job; the thunk order: in the slot's wide window only
	void Recolor_Mesh(RenderObjClass *robj, const Vector3 &hsv_shift);	// NAME 5 thunk probable [robj 2, hsv_shift 2]: EA's hueshift name; private and const Vector3 & by the thunk order (the float * / public form is off order)
	void Recolor_HLOD(RenderObjClass *robj, const Vector3 &hsv_shift);	// NAME 5 thunk probable [robj 2, hsv_shift 2]: EA's hueshift name; private and const Vector3 & by the thunk order (the float * / public form is off order)
	void Recolor_ParticleEmitter(RenderObjClass *robj, const Vector3 &hsv_shift);	// NAME 5 thunk probable [robj 2, hsv_shift 2]: EA's hueshift name; private and const Vector3 & by the thunk order (the float * / public form is off order)
	void Recolor_Sphere(RenderObjClass *robj, const Vector3 &hsv_shift);	// NAME 5 thunk probable [robj 2, hsv_shift 2]: private and const Vector3 & by the thunk order (a 3 by two models before)
	void Recolor_Ring(RenderObjClass *robj, const Vector3 &hsv_shift);	// NAME 5 thunk probable [robj 2, hsv_shift 2]: private and const Vector3 & by the thunk order (a 3 by two models before)
	void Recolor_Asset(RenderObjClass *robj, const Vector3 &hsv_shift);	// NAME 5 thunk probable [robj 2, hsv_shift 2]: EA's hueshift name; private and const Vector3 & by the thunk order (the float * / public form is off order)
	private: void Remove_Textures(TextureClass **textures, unsigned count); public:  // NAME 5 thunk probable [textures 2, count 2] ; was Unknown_48ECA0
};
extern ENBAssetManager *AssetManager;	// NAME 2 builder [AssetManager]: 0xBDADC0, scriptedmovie.cpp's G_ASSERT 'AssetManager' (0x802D30)

#endif
