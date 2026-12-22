// Earth & Beyond client (reconstruction): app\client\ui_mfdm.cpp (per the client's asserts), the display's items
#include "..\shared\g_assert.h"	// first: FAIL_IF defined before ref_ptr.h is read (its operator==(DummyPtrType *, RefCountPtr) inlines in 0x5C3900)
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "option.h"
#include "rendobj.h"
#include "scene.h"
#include "camera.h"
#include "light.h"
#include "mesh.h"
#include "matinfo.h"
#include "sphere.h"
#include "aabox.h"
#include "avatar_pip.h"
#include "shared/auxdata/auxdata.h"
#include "ui_mfd.h"
#include "ui_mfd_extended_context.h"
#include "..\shared\auth_product.h"
#include "..\shared\ro_funcs.h"

#include "..\shared\robj2texture.h"










static const char *MFD_Font_Names[] = {	// 0xB82554  // NAME 3 agree qwen+sonnet; was UIMFDDirectionNames: what it holds
	"MFD_X_DIRECTION", "MFD_X_VALUE", "MFD_Y_DIRECTION", "MFD_Y_VALUE", "MFD_Z_DIRECTION", "MFD_Z_VALUE", "MFD_HEADING", "MFD_PITCH"
};

// 0x5C1FE0
bool UIMFDItemClass::Unknown_14()
{
	return(false);
}

// 0x5C2000
UIMFDPIPItemClass::UIMFDPIPItemClass(MFDInterface *owner) :
	UIMFDItemClass(owner),
	CameraTransform(true),
	UnknownBool(false),
	PIPVP(NULL),
	Size(-1.0f, -1.0f),
	Light(new LightClass(LightClass::POINT))
{
	Scene = Create_NEW(new SimpleSceneClass());
	Scene->Set_Fog_Enable(false);
	Scene->Set_Ambient_Light(Vector3(0.2f, 0.2f, 0.2f));
	Camera = Create_NEW(new CameraClass());
	Camera->Set_Viewport(Vector2(0.3f, 0.68750006f), Vector2(0.46875f, 0.87500006f));
	Camera->Set_View_Plane(Vector2(-0.887f, -0.5f), Vector2(0.887f, 0.5f));
	Camera->Set_Clip_Planes(5.0f, 5000.0f);
	Light->Set_Intensity(1.0f);
	Light->Set_Force_Visible(true);
	Light->Set_Far_Attenuation_Range(1000000.0, 1000000.0);
	Light->Set_Ambient(Vector3(0.0f, 0.0f, 0.0f));
	Light->Set_Specular(Vector3(0.0f, 0.0f, 0.0f));
	Light->Set_Diffuse(Vector3(1.0f, 1.0f, 1.0f));
	Light->Set_Transform(Matrix3D::Identity);
	Light->Add(Scene.Peek());
	PIPVP = Owner->RObj->Get_Sub_Object_By_Name("scanner_click");
	AABoxClass box = PIPVP->Get_Bounding_Box();
	Size.X = box.Extent.X + box.Extent.X;
	Size.Y = box.Extent.Y + box.Extent.Y;
}
// 0x5C2470
UIMFDPIPItemClass::~UIMFDPIPItemClass()
{






























































	G_ASSERT(Light);
	if (Light) { Light->Release_Ref(); Light = NULL; }




	G_ASSERT(PIPVP);
	if (PIPVP) { PIPVP->Release_Ref(); PIPVP = NULL; }
}

// 0x5C25A0
bool UIMFDPIPItemClass::Unknown_14()
{
	return(Get_RObj() != NULL);
}

// 0x5C25C0
void UIMFDPIPItemClass::Unknown_08()
{
	RenderObjClass *robj = Get_RObj();
	if (robj == NULL) {
		Camera->Set_Clip_Planes(0.0001f, 0.099999994f);
		return;
	}
	if (robj->Peek_Scene() == NULL) {
		robj->Add(Scene.Peek());
	}
	int level = Owner->RObj->Get_Sort_Level();
	if (level == 0) {
		RenderObjClass *frame = Owner->RObj->Get_Sub_Object_By_Name("FRAME_SELECT");
		if (frame != NULL) {
			level = frame->Get_Sort_Level();
			frame->Release_Ref();
		}
		if (level == 0) {
			level = 9;
		}
	}
	int poly;
	if (OptionManagerClass::Instance->Get_Bool("Graphics_Default")) {
		poly = (int)((float)((Owner->Client)->As_Space_Client())->PolyBudget * 0.1f);
	} else {
		poly = (int)((float)(int)(8000.0f + (OptionManagerClass::Instance->Get_Float("Graphics_Space_Poly") / 100.0f) * (40000.0f - 8000.0f)) * 0.1f);
	}
	((UIViewClass *)Owner->View)->Add_PIP_Scene(Scene, Camera, poly, level);
	Vector3 pos = PIPVP->Get_Position();
	const float half_width = Size.X * 0.5f;  // NAME 2 builder: half the viewport width
	const float half_height = Size.Y * 0.5f;  // NAME 2 builder: half the viewport height
	Vector2 p(pos.X - half_width, pos.Y + half_height);  // NAME 2 builder: corner before screen conversion
	p.X = p.X + 320.0f;
	p.Y = 240.0f - p.Y;
	Camera->Set_Viewport(Vector2(p.X * (1.0f / 640.0f), p.Y * (1.0f / 480.0f)), Vector2((p.X + Size.X) * (1.0f / 640.0f), (p.Y + Size.Y) * (1.0f / 480.0f)));
	float a = (float)(0.5 / Size.Y * Size.X);  // NAME 2 builder: view plane half-width
	Camera->Set_View_Plane(Vector2(-a, -0.5f), Vector2(a, 0.5f));
	MainViewClass *view = Owner->Client->As_Space_Client()->MainView;  // NAME 2 builder: main view at +0x1354 (0x5C27BA)
	OrbitalManagerClass *orbitals = view->Orbitals;  // NAME 2 builder
	if (orbitals != NULL) {
		Vector4 color = orbitals->Get_Light_Color(0);
		Light->Set_Diffuse(Vector3(color.X, color.Y, color.Z));
		Light->Set_Intensity(color.W);
	}
}

// 0x5C28D0
void UIMFDPIPItemClass::Unknown_0C()
{
	RenderObjClass *robj = Get_RObj();
	if (robj != NULL) {
		if (robj->Peek_Scene() != NULL) {
			robj->Remove();
		}
	}
	((UIViewClass *)Owner->View)->Remove_PIP_Scene(Scene);
}

// 0x5C2920
void UIMFDPIPItemClass::Unknown_10()
{
	RenderObjClass *robj = Get_RObj();
	if (robj == NULL) {
		Camera->Set_Clip_Planes(0.0001f, 0.099999994f);
		return;
	}
	Matrix3D tm = robj->Get_Transform();
	Vector3 pos = tm.Get_Translation();
	SphereClass sphere = robj->Get_Bounding_Sphere();
	if (sphere.Radius <= 0.0f) {
		Unknown_496E90(&sphere, robj);
	}
	Matrix3D camera(true);
	if (UnknownBool) {
		camera = CameraTransform;
	} else {
		camera.Look_At(CameraTransform.Get_Translation(), sphere.Center, 0.0f);
		Vector3 z = camera.Get_Z_Vector();
		float d = sphere.Radius * 1.8;
		camera.Set_Translation(sphere.Center + z * d);
	}
	Camera->Set_Transform(camera);
	float dist = (camera.Get_Translation() - pos).Length();
	float diameter = sphere.Radius + sphere.Radius;
	float zfar = diameter + dist;
	if (fabs(Camera->Get_Depth() - zfar) > 0.0001f) {
		float znear = dist - diameter;
		Camera->Set_Clip_Planes(WWMath::Max(1.0f, znear), zfar);
	}
	Matrix3D light_tm = camera;
	Light->Set_Transform(light_tm);
}

// 0x5C2CD0
Unknown5C2CD0Class::Unknown5C2CD0Class(MFDInterface *owner) :
	UIMFDPIPItemClass(owner),
	Proxy(NULL)
{
	UnknownBool = false;
	Proxy = new ProxyRenderObjClass(true);
}

// 0x5C2DC0
Unknown5C2CD0Class::~Unknown5C2CD0Class()
{
	Proxy->Release_Ref();
}

// 0x5C2E40
RenderObjClass *Unknown5C2CD0Class::Get_RObj()
{
	return((Proxy->Proxied != NULL) ? Proxy : NULL);
}

// 0x5C2E60
void Unknown5C2CD0Class::Unknown_04(ClientObjectClass *object)
{
	if (object != NULL) {
		RenderObjClass *targ_robj = object->RenderObject;











































		G_ASSERT(targ_robj);
		Proxy->Set_Proxied_Object(targ_robj);
	} else {
		Proxy->Set_Proxied_Object(NULL);
	}
}

// 0x5C2ED0
void Unknown5C2CD0Class::Unknown_08()
{
	if (Get_RObj() != NULL) {
		UIMFDPIPItemClass::Unknown_08();
	}
}

// 0x5C2F00
void Unknown5C2CD0Class::Unknown_10()
{
	ClientObjectClass *object = Owner->Unknown_5BD520();
	if (object != NULL) {
		if (Proxy->Proxied != object->RenderObject) {
			Unknown_0C();
			Unknown_08();
		}
		Proxy->Set_Transform(object->Unknown_28(true));
		ClientObjectClass *source = Owner->Unknown_5BD500();
		if (source == NULL) {
			source = object;
		}
		CameraTransform = source->Unknown_28(true);
	} else if (Proxy->Proxied != NULL) {
		Unknown_0C();
		Unknown_08();
	}
	UIMFDPIPItemClass::Unknown_10();
}

// 0x5C3030
Unknown5C3030Class::Unknown5C3030Class(MFDInterface *owner) :
	UIMFDItemClass(owner),
	OriginalTexture(NULL)
{
}

// 0x5C30B0
Unknown5C3030Class::~Unknown5C3030Class()
{
	if (OriginalTexture != NULL) {
		OriginalTexture->Release_Ref();
	}
	OriginalTexture = NULL;
}

// 0x5C3130
bool Unknown5C3030Class::Unknown_14()
{
	return(Owner->Unknown_5BD520() != NULL);
}

// 0x5C3150
void Unknown5C3030Class::Unknown_08()
{
	ClientObjectClass *object = Owner->Unknown_5BD520();
	if (object == NULL) {
		return;
	}
	RenderObjClass *robj = object->RenderObject;
	Matrix3D saved = robj->Get_Transform();
	Matrix3D tm(true);
	tm.Rotate_Z(1.5707964f);
	robj->Set_Transform(tm);
	bool hidden = object->IsHidden;
	object->Unknown_6FCB20(false);
	RObj2Texture render(Vector2i(0x80, 0x80), Vector2i(0, 0), Vector2i(0, 0));
	TextureClass *texture = render.Render_TextureMap(robj);
	robj->Set_Transform(saved);
	object->Unknown_6FCB20(!hidden);
	MeshClass *mesh = (MeshClass *)Owner->RObj->Get_Sub_Object_By_Name("scanner_click");
	MaterialInfoClass *minfo = mesh->Get_Material_Info();




























































































































	G_ASSERT(minfo);
	TextureClass *tex = minfo->Peek_Texture(0);

	G_ASSERT(tex);
	if (OriginalTexture == NULL) {
		OriginalTexture = tex;
		OriginalTexture->Add_Ref();
	}
	mesh->Replace_Texture(tex, texture);
	minfo->Replace_Texture(0, texture);
	REF_PTR_RELEASE(texture);
	minfo->Release_Ref();
	mesh->Release_Ref();
}

// 0x5C34C0
void Unknown5C3030Class::Unknown_0C()
{
	MeshClass *mesh = (MeshClass *)Owner->RObj->Get_Sub_Object_By_Name("scanner_click");
	MaterialInfoClass *minfo = mesh->Get_Material_Info();







	G_ASSERT(minfo);
	TextureClass *tex = minfo->Peek_Texture(0);
	G_ASSERT(tex);
	if (OriginalTexture == NULL) {
		OriginalTexture = tex;
		OriginalTexture->Add_Ref();
	}
	mesh->Replace_Texture(tex, OriginalTexture);
	minfo->Replace_Texture(0, OriginalTexture);
	minfo->Release_Ref();
	mesh->Release_Ref();
}

// 0x5C35D0
void Unknown5C3030Class::Unknown_10()
{
	ClientObjectClass *object = Owner->Unknown_5BD520();
	if (object != NULL) {
		if (object->AuxData->Get_Lookup()->Is_Changed("Inventory.Hull")) {
			Unknown_0C();
			Unknown_08();
		}
	}
}

// 0x5C3650
UIMFDExtendedContextItemClass::UIMFDExtendedContextItemClass(MFDInterface *owner) :
	UIMFDItemClass(owner)
{
}

// 0x5C36D0
UIMFDExtendedContextItemClass::~UIMFDExtendedContextItemClass()
{
	if (Context != NULL) {
		Context = NULL;
	}
}

// 0x5C3790
void UIMFDExtendedContextItemClass::Unknown_04(ClientObjectClass *object)
{
	ClientObjectClass *self = Owner->Unknown_5BD500();
	if (self == NULL) {
		Context = NULL;
		return;
	}
	Context = UIMFDExtendedContextClass::Create(self, object, Owner);
}

// 0x5C38A0
void UIMFDExtendedContextItemClass::Unknown_08()
{
	if (Context != NULL) {
		Context->Unknown_08();
	}
}

// 0x5C38C0
void UIMFDExtendedContextItemClass::Unknown_0C()
{
	if (Context != NULL) {
		Context->Unknown_0C();
	}
}

// 0x5C38E0
void UIMFDExtendedContextItemClass::Unknown_10()
{
	if (Context != NULL) {
		Context->Unknown_10();
	}
}

// 0x5C3900
bool UIMFDExtendedContextItemClass::Unknown_14()
{
	if (NULL == Context) {	// ref_ptr.h's operator==: the client's sete; test al,al; sete
		return(false);
	}
	return(true);
}

// 0x5C3920
UIMFDPositionItemClass::UIMFDPositionItemClass(MFDInterface *owner) :
	UIMFDItemClass(owner),
	Pitch(-1),
	Heading(-1),
	Unknown30(-1),
	DirectionY(-1),
	DirectionX(-1),
	DirectionZ(-1),
	Axis(-1),
	Position(0.0f, 0.0f, 0.0f)
{
	FontSys *fontbase = Owner->InfoLines[0].Font;
	for (int i = 0; i < 8; i++) {
		FontSys *font = new FontSys(MFD_Font_Names[i], 0, 0);
		Fonts[i] = font;
		font->Set_Sort_Level(fontbase->Get_Sort_Level());
	}
}

// 0x5C3AB0
UIMFDPositionItemClass::~UIMFDPositionItemClass()
{
	for (int i = 0; i < 8; i++) {
		Fonts[i]->Release_Ref();
	}
}

// 0x5C3B40
bool UIMFDPositionItemClass::Unknown_14()
{
	if (Owner->Unknown_5BD520() == NULL && Owner->Unknown_5BD500() == NULL) {
		return(false);
	}
	return(true);
}

// 0x5C3B80
void UIMFDPositionItemClass::Unknown_08()
{
	Vector3 position = Owner->InfoLines[0].Font->Get_Position();
	for (int i = 0; i < 8; i++) {
		if (Fonts[i]->Peek_Scene() == NULL) {
			Fonts[i]->Add(Owner->Layer.Scene);
		}
		Fonts[i]->Set_Position(position);
	}
}

// 0x5C3C00
void UIMFDPositionItemClass::Unknown_0C()
{
	for (int i = 0; i < 8; i++) {
		if (Fonts[i]->Peek_Scene() != NULL) {
			Fonts[i]->Remove();
		}
	}
}

// 0x5C3C40
void UIMFDPositionItemClass::Unknown_10()
{
	ClientObjectClass *object = Owner->Unknown_5BD520();
	if (object == NULL) {
		object = Owner->Unknown_5BD500();
		if (object == NULL) {
			return;
		}
	}
	Vector3 position = object->Unknown_24();
	if (Position.X != position.X) {
		Fonts[1]->Set_Text(0, "%d", (int)position.X);
	}
	if (Position.Y != position.Y) {
		Fonts[3]->Set_Text(0, "%d", (int)position.Y);
	}
	if (Position.Z != position.Z) {
		Fonts[5]->Set_Text(0, "%d", (int)position.Z);
	}
	Position = position;
	Matrix3D tm = object->Unknown_28(true);
	Vector3 x(tm[0][0], tm[1][0], tm[2][0]);
	Vector3 y(tm[0][2], tm[1][2], tm[2][2]);
	int heading = (int)(RAD_TO_DEG(atan2(x.X, x.Y)) + 360.0) % 360;	// NAME 2 builder: the object's heading in degrees
	if (Heading != heading) {
		Fonts[6]->Set_Text(0, "Heading:%d", heading);
		Heading = heading;
	}
	int pitch = (int)(180.0 - y.Z * 180.0) % 360;
	if (x.Z < 0.0f) {
		pitch = -pitch;
	}
	if (Pitch != pitch) {
		Fonts[7]->Set_Text(0, "Pitch:%d", pitch);
		Pitch = pitch;
	}
	bool changed = false;
	char c;
	if (x.X > 0.0f) {
		c = '+';
	} else if (x.X < 0.0f) {
		c = '-';
	} else {
		c = '=';
	}
	if (DirectionX != c) {
		DirectionX = c;
		changed = true;
	}
	if (x.Y > 0.0f) {
		c = '+';
	} else if (x.Y < 0.0f) {
		c = '-';
	} else {
		c = '=';
	}
	if (DirectionY != c) {
		DirectionY = c;
		changed = true;
	}
	char z_direction;
	if (x.Z > 0.0f) {
		z_direction = '+';
	} else if (x.Z < 0.0f) {
		z_direction = '-';
	} else {
		z_direction = '=';
	}
	if (DirectionZ != z_direction) {
		DirectionZ = z_direction;
		changed = true;
	}
	char axis;
	float ax = fabs(x.X);
	float ay = fabs(x.Y);
	float az = fabs(x.Z);
	if (ax > ay) {
		if (ax > az) {
			axis = 'x';
		} else {
			axis = 'z';
		}
	} else {
		axis = 'y';
		if (ay <= az) {
			axis = 'z';
		}
	}
	if (Axis != axis) {
		Axis = axis;
	} else if (!changed) {
		return;
	}
	Fonts[0]->Set_Text(0, "%cX:%c", (char)((axis == 'x') ? '>' : ' '), DirectionX);
	Fonts[2]->Set_Text(0, "%cY:%c", (char)((axis == 'y') ? '>' : ' '), DirectionY);
	Fonts[4]->Set_Text(0, "%cZ:%c", (char)((axis == 'z') ? '>' : ' '), DirectionZ);
	DirectionZ = z_direction;
}
