// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\starmap_data.h (name assumed from starmap_data.cpp)
**
**	A client object's starmap data (vtable 0xB06980, base radar_icon_data.cpp's 0x7BC040), bound to the
**	object through co_data.cpp; declared as far as co_data.cpp needs it (its constructor and size).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __STARMAP_DATA_H  // NAME 2 d24 [starmap_data.h]: header name assumed from the client's starmap_data.cpp
#define __STARMAP_DATA_H

#include "radar_icon_data.h"
#include "vector3.h"

class RadarSystemDataCacheClass;
class StarmapRenderObject;
class TextureClass;

class StarmapDataClass : public RadarIconDataClass  // NAME 5: the client's typeid name .PAVStarmapDataClass@@ (co_data.cpp's registry)
{
public:
	StarmapDataClass(ClientObjectClass *co);			// 0x7BE640 (starmap_data.cpp)
	virtual ~StarmapDataClass();						// +0x04 0x7BE750 (0x7BE780)

	virtual void Set_Icon(const char *icon_name);		// +0x08 0x7BE860
	virtual bool Remove_From_Scene();					// +0x10 0x7BE900
	virtual RefCountPtr<RenderObjClass> Get_RObj() const;	// +0x14 0x7BE940: the mesh  // NAME 5 thunk confirmed; was Get_Render_Obj

	bool Update(RadarSystemDataCacheClass *cache, const Vector3 &pos, const RefCountPtr<SceneClass> &scene);	// 0x7BE970 (0x7C0620)  // NAME 2 [Update, cache, pos, scene]: what it does, what 0x7C06D9 passes
	void Set_Icon_Position(const Vector3 &pos, const Vector2 &position, float angle, float size, bool rotate_icon);	// 0x7BEAD0 (0x7C0620)  // NAME 5 thunk probable [pos 2, position 2, angle 2, size 2, rotate_icon 2] ; was Update_Transform
	Vector3 Get_Icon_Position();								// 0x7BEF20 (0x7B9DC0, 0x7C3830)  // NAME 5 thunk probable; was Get_Position

	Vector3 LastPosition;								// +0x1C  // NAME 3 agree qwen+sonnet; was WorldPosition: what it holds
	RefCountPtr<StarmapRenderObject> Mesh;					// +0x28: the top-view mesh (thunk order: ~RefCountPtr<StarmapRenderObject> 0x7BF7A0)  // NAME 2 builder
	RefCountPtr<TextureClass> Texture;					// +0x2C  // NAME 3 agree qwen+sonnet: what it holds
	float Radius;										// +0x30  // NAME 2: the object's slot +0x30
	float LastSize;										// +0x34  // NAME 3 agree qwen+sonnet; was MeshSize: what it holds
	bool IsUnknownIcon;										// +0x38 the icon is 'm_unknown'	// NAME 3 agree qwen+sonnet; was Unknown38

private:
	void Create_Mesh();									// 0x7BEF50  // NAME 3 agree qwen+sonnet: what it does
};

float Unknown_7BF630();	// 0x7BF630: the PC icon size  // NAME 1 [Unknown_7BF630]: neutral (D10)

#endif //__STARMAP_DATA_H
