// Earth & Beyond client (reconstruction): the ship picture-in-picture gadget (notes at the end)
#include <math.h>
#include "ship_pip.h"
#include "sclient.h"
#include "tasks\tsk_game.h"
#include "tasks\tsk_login.h"
#include "avatar.h"
#include "..\shared\g_assert.h"
#include "..\input\input.h"
#include "fontsys.h"	// FontSys, for sbaseview.h's RefCountPtr<FontSys> members (ref_ptr.h comes with ship_pip.h)
#include "..\..\ww3d2\rendobj.h"
#include "..\..\ww3d2\scene.h"
#include "..\..\ww3d2\camera.h"
#include "..\..\ww3d2\light.h"
#include "..\..\ww3d2\assetmgr.h"
#include "..\..\ww3d2\ww3d.h"
#include "sbaseview.h"	// StarbaseViewClass (Unknown_80E7D0's slot +0x30); matrix3d.h comes with ship_pip.h
#include "quat.h"
#include "sphere.h"
#include "wwmath.h"
// The file's float constants, in the client's .rdata order (loaded from memory, not as immediates)  // NAME 1: neutral (D10), by address
static const float PIP_Poly_Budget = 50000.0f;							// the PIP scene's poly budget (PIPView's 0x65B7A0)	// NAME 3 agree qwen+sonnet; was Unknown_B07D78
static const float Unknown_B07D7C = -70.0f;								// type 0: the pan's x limits
static const float Unknown_B07D80 = 70.0f;
static const float Unknown_B07D84 = -50.0f;								// type 0: the pan's y limits
static const float Unknown_B07D88 = 50.0f;
static const float Unknown_B07D8C = -2.0f;								// type 1: the pan's x limits
static const float Unknown_B07D90 = 2.0f;
static const float Unknown_B07D94 = -4.75f;								// type 1: the pan's y limits
static const float Unknown_B07D98 = 4.75f;
static const float Unknown_B07D9C = 0.0f;								// type 0: the pan's start
static const float Unknown_B07DA0 = -3.0f;
static const float Unknown_B07DA4 = 0.0f;								// type 1: the pan's start
static const float Unknown_B07DA8 = 2.5f;
static const float Unknown_B07DAC = 0.0f;								// type 1, +0xDC: the pan's start
static const float Unknown_B07DB0 = 4.0f;
static const float Unknown_B07DB4 = 2.1f;								// the farthest distance in radii (type 0, 1)
static const float Unknown_B07DB8 = 3.0f;
static const float Unknown_B07DBC = 0.5f;								// the nearest distance in radii (type 0, 1)
static const float Unknown_B07DC0 = 0.75f;
static const float Unknown_B07DC4 = 60.0f;								// type 0: the pan / zoom speed (0x80E7A0)
static const float Unknown_B07DC8 = 0.05f;								// type 0: the float parent's turn (radians per second)
#include "..\shared\auth_product.h"


































































// @0x80B2E0
ShipPIPClass::ShipPIPClass(int type) :
	GadgetClass(LEFTPRESS | LEFTHELD | LEFTRELEASE | RIGHTPRESS | RIGHTHELD | RIGHTRELEASE),
	Type(type),
	PIPView(NULL),
	SortLevel(0),
	ModelCenter(0.0f, 0.0f, 0.0f),
	TopLeft(0.0f, 0.0f),
	Unknown06C(true),
	Unknown09C(0), Unknown0A0(0), PointerX(0), PointerY(0),
	MaxDistance(0.0f), MinDistance(0.0f), Distance(0.0f),
	TurnSpeedX(0.0f), TurnSpeedY(0.0f), PanSpeedX(0.0f), PanSpeedY(0.0f), ZoomSpeed(0.0f),
	PanX(0.0f), PanY(0.0f),
	Unknown0DC(false),
	MomentumX(0.0f),
	MomentumY(0.0f),
	Unknown0E8(true)
{
	switch (type) {
		case 0:	Unknown0EC = Unknown_B07DBC; Unknown0F0 = Unknown_B07DB4; break;
		case 1:	Unknown0EC = Unknown_B07DC0; Unknown0F0 = Unknown_B07DB8; break;
		default:
			G_ASSERT(false);
			break;
	}
}

// @0x80B520
ShipPIPClass::~ShipPIPClass()
{
	Unknown_80();
}

// The lights' colours and directions (dynamic initializers 0x80B6F0-0x80BA30, in this order); type 0 is the ship customization's view, type 1 the avatar screens'. The names say view, light and property; which wording was chosen by the client's .bss order out of about 6.5e8 (it proves nothing: 168 fit, chance gives as many)
static Vector3 s_CustomizationView_Light_LightDirection(1.0f, -1.0f, -1.0f);						// type 0: the first light's direction  // NAME 2 builder; was Unknown_BE8C60: order-fit (D319)
static Vector3 s_CustomizationView_SecondLight_LightDirection(-1.0f, 1.0f, 1.0f);						// type 0: the second light's direction  // NAME 2 builder; was Unknown_BE8C28: order-fit (D319)
static Vector3 s_CustomizationView_Light_ColorByRace[3] = { Vector3(1.0f, 1.0f, 1.0f), Vector3(1.0f, 1.0f, 1.0f), Vector3(1.0f, 1.0f, 1.0f) };	// type 0: the first light's diffuse by race  // NAME 2 builder; was Unknown_BE8CA8: order-fit (D319)
static Vector3 s_CustomizationView_Light_AmbientByRace[3] = { Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f) };	// type 0: the first light's ambient by race  // NAME 2 builder; was Unknown_BE8CD0: order-fit (D319)
static Vector3 s_CustomizationView_SecondLight_ColorByRace[3] = { Vector3(0.06f, 0.42f, 0.83f), Vector3(0.06f, 0.42f, 0.83f), Vector3(0.06f, 0.42f, 0.83f) };	// type 0: the second light's diffuse by race  // NAME 2 builder; was Unknown_BE8C38: order-fit (D319)
static Vector3 s_AvatarView_Light_LightDirection(0.5f, -1.0f, -2.0f);						// type 1: the first light's direction  // NAME 2 builder; was Unknown_BE8C18: order-fit (D319)
static Vector3 s_AvatarView_SecondLight_LightDirection(-0.75f, 1.0f, 1.0f);						// type 1: the second light's direction  // NAME 2 builder; was Unknown_BE8C98: order-fit (D319)
static Vector3 s_AvatarView_Light_ColorByRace[3] = { Vector3(0.9f, 0.9f, 0.75f), Vector3(0.9f, 0.8f, 0.85f), Vector3(0.9f, 0.8f, 0.85f) };	// type 1: the first light's diffuse by race  // NAME 2 builder; was Unknown_BE8BF0: order-fit (D319)
static Vector3 s_AvatarView_Light_AmbientByRace[3] = { Vector3(0.15f, 0.1f, 0.09f), Vector3(0.15f, 0.1f, 0.1f), Vector3(0.15f, 0.1f, 0.1f) };	// type 1: the first light's ambient by race  // NAME 2 builder; was Unknown_BE8BC8: order-fit (D319)
static Vector3 s_AvatarView_SecondLight_ColorByRace[3] = { Vector3(0.5f, 0.0f, 0.0f), Vector3(0.5f, 0.4f, 0.1f), Vector3(0.1f, 0.45f, 0.45f) };	// type 1: the second light's diffuse by race  // NAME 2 builder; was Unknown_BE8C70: order-fit (D319)

// @0x80BAB0
void ShipPIPClass::Unknown_74(int race)
{
	if (Type == 0) {
		Unknown04C = Create_NEW(new LightClass(LightClass::DIRECTIONAL));
		Unknown04C->Set_Intensity(3.0f);
		Unknown04C->Set_Force_Visible(true);
		Unknown04C->Set_Far_Attenuation_Range(1000000.0, 1000000.0);
		Unknown04C->Set_Ambient(s_CustomizationView_Light_AmbientByRace[race]);
		Unknown04C->Set_Specular(Vector3(0.0f, 0.0f, 0.0f));
		Unknown04C->Set_Diffuse(s_CustomizationView_Light_ColorByRace[race]);
		Unknown04C->Set_Transform(Matrix3D::Identity);
		Unknown04C->Set_Spot_Direction(s_CustomizationView_Light_LightDirection);
		Unknown050 = Create_NEW(new LightClass(LightClass::DIRECTIONAL));
		Unknown050->Set_Intensity(1.3f);
		Unknown050->Set_Force_Visible(true);
		Unknown050->Set_Far_Attenuation_Range(1000000.0, 1000000.0);
		Unknown050->Set_Ambient(Vector3(0.0f, 0.0f, 0.0f));
		Unknown050->Set_Specular(Vector3(0.0f, 0.0f, 0.0f));
		Unknown050->Set_Diffuse(s_CustomizationView_SecondLight_ColorByRace[race]);
		Unknown050->Set_Transform(Matrix3D::Identity);
		Unknown050->Set_Spot_Direction(s_CustomizationView_SecondLight_LightDirection);
	} else if (Type == 1) {
		Unknown04C = Create_NEW(new LightClass(LightClass::DIRECTIONAL));
		Unknown04C->Set_Intensity(1.0f);
		Unknown04C->Set_Force_Visible(true);
		Unknown04C->Set_Far_Attenuation_Range(1000000.0, 1000000.0);
		Unknown04C->Set_Ambient(s_AvatarView_Light_AmbientByRace[race]);
		Unknown04C->Set_Specular(Vector3(0.0f, 0.0f, 0.0f));
		Unknown04C->Set_Diffuse(s_AvatarView_Light_ColorByRace[race]);
		Unknown04C->Set_Transform(Matrix3D::Identity);
		Unknown04C->Set_Spot_Direction(s_AvatarView_Light_LightDirection);
		Unknown050 = Create_NEW(new LightClass(LightClass::DIRECTIONAL));
		Unknown050->Set_Intensity(1.0f);
		Unknown050->Set_Force_Visible(true);
		Unknown050->Set_Far_Attenuation_Range(1000000.0, 1000000.0);
		Unknown050->Set_Ambient(Vector3(0.0f, 0.0f, 0.0f));
		Unknown050->Set_Specular(Vector3(0.0f, 0.0f, 0.0f));
		Unknown050->Set_Diffuse(s_AvatarView_SecondLight_ColorByRace[race]);
		Unknown050->Set_Transform(Matrix3D::Identity);
		Unknown050->Set_Spot_Direction(s_AvatarView_SecondLight_LightDirection);
	}
}






































// @0x80C180
void ShipPIPClass::Unknown_80C180()
{
	Unknown_80();
	Unknown0D8 = NULL;
	FloatParent = NULL;
	Scene = NULL;
	Camera = NULL;
	Width = 0.0f;
	Height = 0.0f;
}

// @0x80C220
bool ShipPIPClass::Unknown_80C220(ViewClass *view)
{
	Unknown_80C180();
	PIPView = view->Unknown_1C();
	FAIL_IF(!PIPView) return(false);
	Scene = Create_NEW(new SimpleSceneClass);
	Scene->Set_Fog_Enable(false);
	Scene->Set_Ambient_Light(Vector3(0.0f, 0.0f, 0.0f));
	Camera = Create_NEW(new CameraClass);
	FloatParent = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj("BONE_HOV01A"));








	G_ASSERT(FloatParent);
	return(true);
}

// @0x80C540
void ShipPIPClass::Unknown_80C540(const Vector2 &size, const Vector3 &position, unsigned int sort_level)
{
	SortLevel = sort_level;
	Width = size.X;
	Height = size.Y;
	TopLeft.Set(position.X - size.X * 0.5f, size.Y * 0.5f + position.Y);
	TopLeft.X += 320.0f;
	TopLeft.Y = 240.0f - TopLeft.Y;
}

// @0x80C5C0
void ShipPIPClass::Unknown_80()
{
	if (Unknown054) {
		Unknown04C->Remove();
		Unknown050->Remove();
		FloatParent->Remove_Sub_Objects_From_Bone("NewShipScale");
		PIPView->Remove_PIP_Scene(Scene);
		Unknown054 = NULL;
	}
}

// +0x6C is an identity Matrix3D local post-translated in Z (the client's 48 bytes at esp+0x80; Translate_Z folds the identity's 0 * z into one fld of 0.0 for X and Y)
// @0x80C640
void ShipPIPClass::Unknown_7C(const RefCountPtr<RenderObjClass> &model)
{
	if (Unknown054) {
		Unknown_80();
	}
	Unknown054 = model;
	SphereClass sphere = Unknown054->Get_Bounding_Sphere();
	ModelCenter = sphere.Center;
	Matrix3D identity(true);
	Unknown054->Set_Transform(identity);
	float distance = sphere.Radius * Unknown0F0;	// NAME 3 agree qwen+sonnet
	MaxDistance = distance;
	if (Type == 0) {
		MinDistance = sphere.Radius * Unknown0EC;
	} else {
		MinDistance = sphere.Radius * Unknown0EC;
	}
	Distance = distance;
	Matrix3D translation(true);
	translation.Translate_Z(distance);
	Unknown06C = translation;
	Unknown04C->Add(Scene.Peek());
	Unknown050->Add(Scene.Peek());
	FloatParent->Add(Scene.Peek());
	int bone = FloatParent->Get_Bone_Index("NewShipScale");
	FloatParent->Capture_Bone(bone);
	Matrix3D tm = Unknown054->Get_Transform();
	tm.Translate_X(-sphere.Center.X);
	tm.Translate_Y(-sphere.Center.Y);
	tm.Translate_Z(-sphere.Center.Z);
	FloatParent->Control_Bone(bone, tm, false);
	FloatParent->Add_Sub_Object_To_Bone(Unknown054.Peek(), "NewShipScale");
	PIPView->Add_PIP_Scene(Scene, Camera, PIP_Poly_Budget, SortLevel);
	Unknown_88();
	Unknown_8C();
	Unknown_90();
}

// The zoom by distance within +0xB0..+0xAC as 0x80CA30 (twice) and 0x80CE10 inline it: a nested inline, which is why
// their Matrix3D::Translate(0, 0, z) stays out of line (0x80CD90) where 0x80E190's Translate_Z does not  // NAME 1 [Unknown_Zoom, pip, distance]: neutral, PROVISIONAL (the form is the client's, the helpers' names and signatures a guess)
static inline void Unknown_Zoom(ShipPIPClass *pip, float distance)	// NAME 3 agree qwen+sonnet [distance 3 agree]; was Unknown_Min
{
	if (distance != 0.0f) {
		float clamped = WWMath::Clamp(distance + pip->Distance, pip->Get_Min_Distance(), pip->MaxDistance);	// NAME 2 builder: the distance clamped to the range
		pip->Unknown06C.Translate(0.0f, 0.0f, clamped - pip->Distance);
		pip->Distance = clamped;
	}
}

// 0x80CA30 (exact: reading +0xB0 through Get_Min_Distance keeps min on x87 and spills max to [esp+4], frame 0x48)
// @0x80CA30
void ShipPIPClass::Unknown_84(const RefCountPtr<RenderObjClass> &model)
{
	if (Unknown054) {
		FloatParent->Remove_Sub_Objects_From_Bone("NewShipScale");
		Unknown054 = NULL;
	}
	Unknown054 = model;
	SphereClass sphere = Unknown054->Get_Bounding_Sphere();
	ModelCenter = sphere.Center;
	float radius = sphere.Radius;
	MaxDistance = radius * Unknown0F0;
	float nearest = radius * Unknown0EC;
	if (Type == 0) {
		MinDistance = nearest;
	} else {
		MinDistance = nearest;
	}
	if (Distance < MinDistance) {
		float distance = MinDistance - Distance;	// NAME 3 agree qwen+sonnet
		Unknown_Zoom(this, distance);
	}
	if (Distance > MaxDistance) {
		float distance = MaxDistance - Distance;	// NAME 3 agree qwen+sonnet
		Unknown_Zoom(this, distance);
	}
	Matrix3D identity(true);
	Unknown054->Set_Transform(identity);
	FloatParent->Add_Sub_Object_To_Bone(Unknown054.Peek(), "NewShipScale");
	Unknown_90();
}

// 0x80CE10 (exact: the first Translate is the three-float overload on center[0..2], whose (float) casts put three more instructions before the scheduler's 80-instruction piece; inverse declared above the Build_Matrix3D temporary)
// @0x80CE10
void ShipPIPClass::Unknown_78()
{
	if (!Unknown0E8) {
		return;
	}
	float time = WW3D::Get_Frame_Time() / 1000.0f;	// NAME 2 builder
	Quaternion q;  // NAME 2 builder
	Matrix3D inverse;  // NAME 2 builder
	float x = 0.0f;
	float y = 0.0f;
	if (Type == 0 && FloatParent) {
		float angle = Unknown_B07DC8 * time;
		Matrix3D tm = FloatParent->Get_Transform();
		tm.Rotate_Z(angle);
		FloatParent->Set_Transform(tm);
	}
	if (TurnSpeedX == 0.0f && TurnSpeedY == 0.0f && PanSpeedX == 0.0f && PanSpeedY == 0.0f && ZoomSpeed == 0.0f) {
		MomentumX *= 0.99f;
		MomentumY *= 0.99f;
	} else {
		if (TurnSpeedX != 0.0f) {
			MomentumX = 0.0f;
		}
		if (TurnSpeedY != 0.0f) {
			MomentumY = 0.0f;
		}
	}
	if (TurnSpeedX != 0.0f) {
		x = time * TurnSpeedX;
	} else if (MomentumX != 0.0f) {
		x = time * MomentumX;
	}
	if (TurnSpeedY != 0.0f) {
		y = time * TurnSpeedY;
	} else if (MomentumY != 0.0f) {
		y = time * MomentumY;
	}
	if (PanSpeedX == 0.0f && PanSpeedY == 0.0f) {
		if (ZoomSpeed != 0.0f) {
			float distance = Unknown_80E7A0() * time; distance *= ZoomSpeed;	// NAME 3 agree qwen+sonnet
			Unknown_Zoom(this, distance);
			Unknown_90();
			return;
		}
		if (fabs(x) >= 0.0001 || fabs(y) >= 0.0001) {
			if (Type == 0) {
				q = Trackball(0.0f, 0.0f, x, y, 0.8f);
			} else {
				q = Trackball(0.0f, 0.0f, x, 0.0f, 0.8f);
			}
			Unknown06C.Get_Orthogonal_Inverse(inverse);
			Vector3 center = inverse.Get_Translation();
			Unknown06C.Translate(center[0], center[1], center[2]);
			Matrix3D::Multiply(Unknown06C, Build_Matrix3D(q), &Unknown06C);
			Unknown06C.Translate(-center);
			Unknown_90();
			return;
		}
	} else {
		Unknown_80E020((Unknown_80E7A0() * time) * PanSpeedX, Unknown_80E7A0() * PanSpeedY * time);
		Unknown_90();
	}
}

// @0x80D540
bool ShipPIPClass::Is_Over(float x, float y)
{
	if (Is_Enabled()) {
		int px = (int)(x * 640.0f - TopLeft.X);
		PointerX = px;
		int py = (int)(y * 480.0f - TopLeft.Y);
		PointerY = py;
		if (px >= 0 && px <= Width && py >= 0 && py <= Height) {
			return(true);
		}
	}
	return(false);
}

// @0x80D5E0
bool ShipPIPClass::Action(KernelEventClass *event, float x, float y, unsigned int mask)	// NAME 2 builder [event 2, mask 2, x 2, y 2]; was Unknown_2C
{
	if (!Is_Enabled()) {
		return(false);
	}
	GadgetClass::Action(event, x, y, mask);
	if (!(mask & (LEFTPRESS | RIGHTPRESS))) {
		if ((mask & LEFTRELEASE) && LeftStuckOn == this || (mask & RIGHTRELEASE) && RightStuckOn == this) {
			if (RightStuckOn == this) {
				LoginUnknown18Class *mouse = Unknown_80E7D0();
				if (mouse) {
					mouse->Set_Cursor(2);
				}
			}
			if (LeftStuckOn == this) {
				LoginUnknown18Class *mouse = Unknown_80E7D0();
				if (mouse) {
					mouse->Set_Cursor(2);
				}
				Unknown0E8 = true;
			}
			Sticky_Release();
			return(true);
		}
		if ((mask & LEFTHELD) && LeftStuckOn == this && !(mask & RIGHTHELD) && RightStuckOn != this && TurnSpeedX == 0.0f && TurnSpeedY == 0.0f) {

			// the left drag: the camera turns round the model, with momentum
			PointerX = (int)(x * 640.0f - TopLeft.X);
			PointerY = (int)(y * 480.0f - TopLeft.Y);
			float half_w = Width * 0.5f;
			float half_h = Height * 0.5f;
			unsigned int dt = WW3D::Get_Frame_Time();
			float x0 = (Unknown09C - half_w) / half_w;
			float y0 = (half_h - Unknown0A0) / half_h;
			float x1 = (PointerX - half_w) / half_w;
			float y1 = (half_h - PointerY) / half_h; float time = dt / 1000.0f;	// NAME 2 builder [y1 2, time 2]
			if (time > 0.0f) {
				float dx = x1 - x0; float dy = y1 - y0;
				if (dx != 0.0f) {
					MomentumX = dx / time;
				} else {
					MomentumX = MomentumX * 0.66f;
				}
				if (dy != 0.0f) {
					MomentumY = dy / time;
				} else {
					MomentumY = MomentumY * 0.66f;
				}
				if (fabs(MomentumY) + fabs(MomentumX) < 1.0f) {
					MomentumX = 0.0f;
					MomentumY = 0.0f;
				}
			}
			Unknown0E8 = false;
			Quaternion q;
			if (Type == 0) {
				q = Trackball(x0, y0, x1, y1, 0.8f);
			}
			else if (Type == 1) {
				q = Trackball(x0, 0.0f, x1, 0.0f, 0.8f);
			}
			Matrix3D inverse;
			Unknown06C.Get_Orthogonal_Inverse(inverse);
			Vector3 center = inverse.Get_Translation();
			Unknown06C.Translate(center[0], center[1], center[2]);
			Matrix3D::Multiply(Unknown06C, Build_Matrix3D(q), &Unknown06C);
			Unknown06C.Translate(-center);
			Unknown_90();
			Unknown09C = PointerX;
			Unknown0A0 = PointerY;
			LoginUnknown18Class *mouse = Unknown_80E7D0();
			if (mouse) {
				mouse->Set_Cursor(0x18);
			}
			return(true);
		}
		if ((mask & RIGHTHELD) && RightStuckOn == this && (mask & LEFTHELD) && LeftStuckOn == this) {

			// both buttons: the pan
			PointerX = (int)(x * 640.0f - TopLeft.X);
			PointerY = (int)(y * 480.0f - TopLeft.Y);
			float dy = ((Unknown0A0 - PointerY) / Height) * -1.0f;
			float dx = (Unknown09C - PointerX) / Width;
			Unknown_80E020(Unknown_80E7A0() * dx, Unknown_80E7A0() * dy);
			Unknown_90();
			LoginUnknown18Class *mouse = Unknown_80E7D0();
			if (mouse) {
				mouse->Set_Cursor(0x18);
			}
			Unknown_42ED80();
			Is_Over(Unknown_42EC90(), Unknown_42ECC0());
			Unknown09C = PointerX;
			Unknown0A0 = PointerY;
			return(true);
		}
		if ((mask & RIGHTHELD) && RightStuckOn == this) {

			// the right drag: the zoom
			PointerX = (int)(x * 640.0f - TopLeft.X);
			PointerY = (int)(y * 480.0f - TopLeft.Y);
			float distance = ((Unknown0A0 - PointerY) / Height) * Distance * 3.0f;	// NAME 3 agree qwen+sonnet
			Unknown_80E190(distance);
			Unknown_90();
			LoginUnknown18Class *mouse = Unknown_80E7D0();
			if (mouse) {
				if (distance > 0.0f) {
					mouse->Set_Cursor(0x17);
				}
				else if (distance < 0.0f) {
					mouse->Set_Cursor(0x16);
				}
			}
			Unknown_42ED80();
			Is_Over(Unknown_42EC90(), Unknown_42ECC0());
			Unknown0A0 = PointerY;
			return(true);
		}
		return(false);
	}
	Sticky_Acquire();
	PointerX = (int)(x * 640.0f - TopLeft.X);
	PointerY = (int)(y * 480.0f - TopLeft.Y);
	Unknown09C = PointerX;
	Unknown0A0 = PointerY;
	return(true);
}

// @0x80E020
void ShipPIPClass::Unknown_80E020(float x, float y)
{
	PanX += x;
	PanY += y;
	if (Type == 0) {
		if (PanX < Unknown_B07D7C) PanX = Unknown_B07D7C;
		if (PanY < Unknown_B07D84) PanY = Unknown_B07D84;
		if (PanX > Unknown_B07D80) PanX = Unknown_B07D80;
		if (PanY > Unknown_B07D88) PanY = Unknown_B07D88;
	} else {
		if (PanX < Unknown_B07D8C) PanX = Unknown_B07D8C;
		if (PanY < Unknown_B07D94) PanY = Unknown_B07D94;
		if (PanX > Unknown_B07D90) PanX = Unknown_B07D90;
		if (PanY > Unknown_B07D98) PanY = Unknown_B07D98;
	}
}

// @0x80E190
void ShipPIPClass::Unknown_80E190(float distance)
{
	if (distance != 0.0f) {
		float clamped = WWMath::Clamp(distance + Distance, MinDistance, MaxDistance);
		Unknown06C.Translate_Z(clamped - Distance);
		Distance = clamped;
	}
}

// @0x80E260
void ShipPIPClass::Unknown_88()
{
	if (Type == 0) {
		PanX = Unknown_B07D9C;
		PanY = Unknown_B07DA0;
	} else if (Type == 1) {
		if (Unknown0DC) {
			PanX = Unknown_B07DAC;
			if (Unknown054) {
				float h = ((AvatarClass *)Unknown054.Peek())->Get_Avatar_Height(false) - 7.3f;  // NAME 1 neutral
				PanY = Unknown_B07DB0 + h;
			} else {
				PanY = Unknown_B07DB0;
			}
		} else {
			PanX = Unknown_B07DA4;
			PanY = Unknown_B07DA8;
		}
	}
	Unknown_90();
}

// @0x80E350
void ShipPIPClass::Unknown_8C()
{
	Matrix3D tm(true);
	if (Type == 0) {
		tm.Look_At(Vector3(128.0f, -100.0f, MaxDistance), Vector3(0.0f, 0.0f, 0.0f), 0.0f);
		Distance = MaxDistance;
	} else if (Unknown0DC) {
		tm.Look_At(Vector3(MinDistance, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), 0.0f);
		Distance = MinDistance;
	} else {
		tm.Look_At(Vector3(MaxDistance, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), 0.0f);
		Distance = MaxDistance;
	}
	Unknown06C = tm;
	Unknown_90();
}

// @0x80E530
void ShipPIPClass::Unknown_90()
{
	Vector3 xv = Unknown06C.Get_X_Vector() * PanX;
	Vector3 yv = Unknown06C.Get_Y_Vector() * PanY;
	Matrix3D tm(Unknown06C);
	tm.Set_Translation(Unknown06C.Get_Translation() + xv + yv);
	Camera->Set_Transform(tm);
	if (Type == 0) {
		Unknown04C->Set_Spot_Direction(tm.Rotate_Vector(s_CustomizationView_Light_LightDirection));
		Unknown050->Set_Spot_Direction(tm.Rotate_Vector(s_CustomizationView_SecondLight_LightDirection));
	} else {
		Unknown04C->Set_Spot_Direction(tm.Rotate_Vector(s_AvatarView_Light_LightDirection));
		Unknown050->Set_Spot_Direction(tm.Rotate_Vector(s_AvatarView_SecondLight_LightDirection));
	}
}

// @0x80E7A0
float ShipPIPClass::Unknown_80E7A0()
{
	if (Type == 0) {
		return(Unknown_B07DC4);
	}
	return(Distance * 0.6f);
}

// @0x80E7D0
LoginUnknown18Class *ShipPIPClass::Unknown_80E7D0()
{
	if (PIPView->Get_Unknown14()->As_Login_Task()) {
		return((PIPView->Get_Unknown14()->As_Login_Task())->Get_Mouse());
	}
	if (PIPView->Unknown_30()) {
		return(PIPView->Unknown_30()->Get_Client()->Get_Mouse());
	}
	return(NULL);
}

/*
**	Reconstruction notes (ship_pip.cpp, 0x80B2E0-0x80E7D0)
**
**	The asserts sit on the client's lines: G_ASSERT 'false' 132 (0x80B2E0), FAIL_IF '!PIPView' 253 and
**	G_ASSERT 'FloatParent' 267 (0x80C220). The window's first three functions (0x80B0D0, 0x80B100, 0x80B160: an
**	8-byte and a 16-byte copy, and an std::sort partition of pointers with a predicate) are out-of-line template
**	and inline copies, not this file's code; 0x80CD90 is Matrix3D::Translate(float, float, float) out of line.
**	The destructor inlines slot +0x80 (0x80C5C0). The pointer's position after a pan or zoom drag: the client
**	reads it through 0x42EC90 / 0x42ECC0 (x and y, the input device's slot +0x10; input.cpp), right
**	argument first, not 0x42ECF0.
*/
