// Earth & Beyond client (reconstruction): app\Client\dynamic_window_icon.cpp (__FILE__ 0xB76BA0). Notes at the end of the file.
#include "dynamic_window_icon.h"
#include "..\..\ww3d2\assetmgr.h"
#include "..\..\ww3d2\texture.h"
#include "..\..\ww3d2\textureloader.h"
#include "..\..\ww3d2\dynamesh.h"
#include "..\..\ww3d2\shader.h"
#include "..\shared\g_assert.h"

















RefCountPtr<IconDynamicWindow> IconDynamicWindow::Create(const std::string &texture_name, const Vector2 &size, unsigned int flags)  // NAME 2 builder [texture_name 2, size 2]
{
	FAIL_IF(texture_name.empty()) return NULL;
	FAIL_IF(size.X <= 0 || size.Y <= 0) return NULL;

	RefCountPtr<RenderObjClass> render_object = Create_Render_Object(texture_name, size);
	FAIL_IF(!render_object) return NULL;

	return Create_NEW(new IconDynamicWindow(render_object, size, flags));
}

RefCountPtr<IconDynamicWindow> IconDynamicWindow::Create(const RefCountPtr<TextureClass> &texture, const Vector2 &size, unsigned int flags)  // NAME 2 builder [texture 2, size 2]
{
	FAIL_IF(!texture) return NULL;
	FAIL_IF(size.X <= 0 || size.Y <= 0) return NULL;

	RefCountPtr<RenderObjClass> render_object = Create_Render_Object(texture, size);
	FAIL_IF(!render_object) return NULL;

	return Create_NEW(new IconDynamicWindow(render_object, size, flags));
}

IconDynamicWindow::IconDynamicWindow(const RefCountPtr<RenderObjClass> &render_object, const Vector2 &size, unsigned int flags) :
	RenderObjectDynamicWindow(flags),
	IconSize(size)
{
	Set_Render_Object(render_object);
}

IconDynamicWindow::~IconDynamicWindow()  // NAME 2 builder
{
}

void IconDynamicWindow::Set_Texture(const std::string &texture_name)  // NAME 2 builder [texture_name 2]
{
	RefCountPtr<RenderObjClass> render_object = Create_Render_Object(texture_name, IconSize);
	Set_Render_Object(render_object);
}

void IconDynamicWindow::Set_Texture(const RefCountPtr<TextureClass> &texture)  // NAME 2 builder [texture 2]
{
	RefCountPtr<RenderObjClass> render_object = Create_Render_Object(texture, IconSize);
	Replace_Render_Object(render_object);
}

RefCountPtr<RenderObjClass> IconDynamicWindow::Create_Render_Object(const std::string &texture_name, const Vector2 &size)  // NAME 2 builder [texture_name 2, size 2]
{
	RefCountPtr<TextureClass> texture = Create_NEW(WW3DAssetManager::Get_Instance()->Get_Texture(texture_name.c_str(), MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true));	// NAME 2 builder: the icon texture
	if (!texture) {
		return NULL;
	}
	return Create_Render_Object(texture, size);
}

RefCountPtr<RenderObjClass> IconDynamicWindow::Create_Render_Object(const RefCountPtr<TextureClass> &texture, const Vector2 &size)  // NAME 2 builder [texture 2, size 2]
{

	FAIL_IF(!texture) return NULL;

	if (!texture->Is_Initialized()) {
		TextureLoader::Request_Foreground_Loading(texture.Peek());
	}
	RefCountPtr<DynamicMeshClass> mesh = Create_NEW(new DynamicMeshClass(2, 4));
	mesh->Set_Texture(texture.Peek());
	mesh->Set_Shader(ShaderClass::_PresetAdditive2DShader);

	int width = size.X * 0.5f;
	int height = size.Y * 0.5f;
	mesh->Begin_Tri_Strip();
	mesh->Vertex(-width, -height, 0, 0, 1);
	mesh->Vertex(width, -height, 0, 1, 1);
	mesh->Vertex(-width, height, 0, 0, 0);
	mesh->Vertex(width, height, 0, 1, 0);
	mesh->End_Tri_Strip();
	return mesh;
}

/*
**	Reconstruction notes (O1, 2026-11-10)
**
**	Client 0x519A20-0x51A7AF (__FILE__ 0xB76BA0; FAIL_IFs on the client's lines 28-83, D25): the two Create
**	0x519A20 (a texture name) / 0x519C40 (a texture), both with the constructor inlined; the constructor 0x519E60,
**	the deleting destructor 0x519EF0, the destructor 0x519F20, the two Set_Texture 0x519F40 (a texture name, through
**	the base's Set_Render_Object slot) / 0x519FE0 (a texture, through Replace_Render_Object), the two
**	Create_Render_Object 0x51A080 / 0x51A190 (as dynamic_window_toggle.cpp's: a two-triangle strip of the texture,
**	size wide and high, centred), then the header and template instances: MeshMatDescClass::Get_UV_Array_By_Index
**	0x51A4F0, UVBufferClass's destructors 0x51A5E0 / 0x51A610, DynamicMeshModel's Set_Single_Shader 0x51A650,
**	Create_NEW<IconDynamicWindow> 0x51A690, Create_NEW<TextureClass> 0x51A6F0, Create_NEW<DynamicMeshClass>
**	0x51A720 and ShareBufferClass<Vector2>'s destructors to 0x51A7AF. The class name is the file's (D24; no RTTI).
**	The mesh's shader is _PresetAdditive2DShader (0x51A253 pushes 0xC01180: its initialiser 0x93B2B0 writes 0x94037),
**	not Alpha2D (0xC01138), which the client reads only in Bitmap2DObjClass's constructors (run 2026-11-21 PRESET).
*/
