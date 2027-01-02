// Earth & Beyond client (reconstruction)
#include "sclient.h"
#include "uiview.h"
#include "..\shared\g_assert.h"
#include "..\..\ww3d2\camera.h"
#include "..\..\ww3d2\layer.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\..\wwdebug\wwprofile.h"
#include "..\shared\auth_product.h"
// 0x65A6C0 (the destructor 0x65A760, deleting 0x65A730)
UIViewClass::UIViewClass(ClientTaskClass *task, int arg) :
	Task(task),
	ViewKind(arg),
	InterfaceScene(NULL),
	WorldScene(NULL),
	WorldCamera(NULL),
	Gadgets(NULL),
	ToolTip(NULL),
	Unknown34(NULL),
	CameraEffects(NULL)
{
}

UIViewClass::~UIViewClass()
{
	delete Gadgets;
	Gadgets = NULL;
}

// 0x65A820: slot +0x04: the gadget list, the scenes and cameras, the cameras set up (+0x40), the +0x30 object and the
// interface object over a layer of the 2-D scene and camera
void UIViewClass::Init()
{
	Gadgets = new GadgetListManager;
	WorldScene = new SimpleSceneClass;
	WorldScene->Set_Fog_Enable(false);
	InterfaceScene = new InterfaceSceneClass;
	InterfaceScene->Set_Fog_Enable(false);
	WorldCamera = new CameraClass;
	InterfaceCamera = Create_NEW(new CameraClass);
	Set_Up_Cameras();
	ToolTip = new ToolTipClass(this);
	Unknown34 = new DialogBoxInterface(this, LayerClass(InterfaceScene, InterfaceCamera.Peek()));
	Unknown34->One_Time();
	Unknown_6B4940(Unknown34);
}

// 0x65AB10: slot +0x40: the cameras by the view's kind (+0x18): +0x28 the 3-D one, +0x20 the 2-D one (its z
// scales the view plane, 0x65B570)
void UIViewClass::Set_Up_Cameras()
{
	switch (ViewKind) {
		case 0:
			WorldCamera->Set_View_Plane(Vector2(-1.0f, -1.0f), Vector2(1.0f, 1.0f));
			WorldCamera->Set_Position(Vector3(0.0f, 0.0f, 1.0f));
			WorldCamera->Set_Clip_Planes(0.1f, 10.0f);
			InterfaceCamera->Set_View_Plane(Vector2(-1.0f, -0.75f), Vector2(1.0f, 0.75f));
			InterfaceCamera->Set_Position(Vector3(0.0f, 0.0f, 320.0f));
			InterfaceCamera->Set_Clip_Planes(300.0f, 1000.0f);
			break;
		case 5:
			WorldCamera->Set_View_Plane(Vector2(-1.0f, -1.0f), Vector2(1.0f, 1.0f));
			WorldCamera->Set_Position(Vector3(0.0f, 0.0f, 1.0f));
			WorldCamera->Set_Clip_Planes(1.0f, 3000.0f);
			InterfaceCamera->Set_View_Plane(Vector2(-1.0f, -0.75f), Vector2(1.0f, 0.75f));
			InterfaceCamera->Set_Position(Vector3(0.0f, 0.0f, 320.0f));
			InterfaceCamera->Set_Clip_Planes(1.0f, 800.0f);
			break;
		case 3:
		case 4:
			WorldCamera->Set_View_Plane(Vector2(-1.0f, -1.0f), Vector2(1.0f, 1.0f));
			WorldCamera->Set_Position(Vector3(0.0f, 0.0f, 1.0f));
			WorldCamera->Set_Clip_Planes(0.1f, 10.0f);
			InterfaceCamera->Set_View_Plane(Vector2(-1.0f, -0.75f), Vector2(1.0f, 0.75f));
			InterfaceCamera->Set_Position(Vector3(0.0f, 0.0f, 320.0f));
			InterfaceCamera->Set_Clip_Planes(1.0f, 800.0f);
			break;
		case 1:
			WorldCamera->Set_View_Plane(Vector2(-1.0f, -1.0f), Vector2(1.0f, 1.0f));
			WorldCamera->Set_Position(Vector3(0.0f, 0.0f, 1.0f));
			WorldCamera->Set_Clip_Planes(0.1f, 10.0f);
			InterfaceCamera->Set_View_Plane(Vector2(-1.0f, -1.0f), Vector2(1.0f, 1.0f));
			InterfaceCamera->Set_Position(Vector3(0.0f, 0.0f, 1.0f));
			InterfaceCamera->Set_Clip_Planes(0.1f, 10.0f);
			break;
		case 2:
			WorldCamera->Set_View_Plane(Vector2(-1.0f, -1.0f), Vector2(1.0f, 1.0f));
			WorldCamera->Set_Position(Vector3(0.0f, 0.0f, 1.0f));
			WorldCamera->Set_Clip_Planes(0.1f, 10.0f);
			InterfaceCamera->Set_View_Plane(Vector2(-0.5f, -0.375f), Vector2(0.5f, 0.375f));
			InterfaceCamera->Set_Position(Vector3(0.0f, 0.0f, 640.0f));
			InterfaceCamera->Set_Clip_Planes(100.0f, 2000.0f);
			InterfaceCamera->Set_Depth_Range(0.0f, 0.5f);
			break;
		case 6:
			WorldCamera->Set_View_Plane(Vector2(-1.0f, -1.0f), Vector2(1.0f, 1.0f));
			WorldCamera->Set_Position(Vector3(0.0f, 0.0f, 1.0f));
			WorldCamera->Set_Clip_Planes(0.1f, 10.0f);
			InterfaceCamera->Set_View_Plane(Vector2(-1.0f, -0.75f), Vector2(1.0f, 0.75f));
			InterfaceCamera->Set_Position(Vector3(0.0f, 0.0f, 320.0f));
			InterfaceCamera->Set_Clip_Planes(1.0f, 800.0f);
			break;
	}
	Update_View_Plane();
}

// 0x65B330: slot +0x0C: both scenes, the 2-D one over the 3-D one
int UIViewClass::Render(bool on)
{
	WWPROFILE("UIViewClass::Render");
	WW3D::Begin_Render(on);
	InterfaceScene->Visibility_Check(InterfaceCamera.Peek());
	WorldScene->Visibility_Check(WorldCamera);
	((InterfaceSceneClass *)InterfaceScene)->Render_With_PIP_Scenes(InterfaceCamera);
	WW3D::Render(WorldScene, WorldCamera);
	WW3D::End_Render();
	return(0);
}

// 0x65B470: slot +0x14: the interface object, the +0x30 object, then the base
void UIViewClass::Process()
{
	Unknown34->Update_Browser();
	ToolTip->Update();
	ViewClass::Process();
}

// 0x65B4A0: slot +0x10: Shutdown, Init's counterpart
void UIViewClass::Shutdown()
{
	ViewClass::Shutdown();
	Unknown34->Deactivate();
	REF_PTR_RELEASE(Unknown34);
	delete ToolTip;
	ToolTip = NULL;
	if (WorldScene) {
		WorldScene->Release_Ref();
		WorldScene = NULL;
	}
	if (InterfaceScene) {
		InterfaceScene->Release_Ref();
		InterfaceScene = NULL;
	}
	if (WorldCamera) {
		WorldCamera->Release_Ref();
		WorldCamera = NULL;
	}
}

















































































// 0x65B570: the view plane from the 2-D camera (slot +0x54), scaled by the camera's z
bool UIViewClass::Update_View_Plane()
{
	CameraClass *camera = Unknown_54();	// NAME 2 builder: the view's camera (slot +0x54)
	FAIL_IF(!camera) {
		ViewPlaneMin.Set(-1.0f, -1.0f);
		ViewPlaneMax.Set(1.0f, 1.0f);
		return(false);
	}
	camera->Get_View_Plane(ViewPlaneMin, ViewPlaneMax);
	float z = camera->Get_Frustum().CameraTransform.Get_Z_Translation();
	ViewPlaneMin *= z;
	ViewPlaneMax *= z;
	return(true);
}

// 0x65B610: the view plane
void UIViewClass::Get_View_Plane(Vector2 &min, Vector2 &max)
{
	min = ViewPlaneMin;
	max = ViewPlaneMax;
}


// 0x65B650: a point in 0..1 to the view plane (y down)
void UIViewClass::Normalized_To_View_Plane(const Vector2 &norm, Vector2 *coords)
{
	FAIL_IF(!coords) {return;}
	coords->X = (ViewPlaneMax.X - ViewPlaneMin.X) * norm.X;
	coords->X += ViewPlaneMin.X;
	coords->Y = (ViewPlaneMin.Y - ViewPlaneMax.Y) * norm.Y;
	coords->Y += ViewPlaneMax.Y;
}


// 0x65B6C0: a point of the view plane to 0..1, 0x65B650's inverse
void UIViewClass::View_Plane_To_Normalized(const Vector2 &coords, Vector2 *norm)
{
	FAIL_IF(!norm) {return;}

	float width = ViewPlaneMax.X - ViewPlaneMin.X;
	FAIL_IF(width == 0.0f) {return;}

	float height = ViewPlaneMax.Y - ViewPlaneMin.Y;
	FAIL_IF(height == 0.0f) {return;}
	norm->X = (coords.X - ViewPlaneMin.X) / width;
	norm->Y = (coords.Y - ViewPlaneMax.Y) / height;
}

// 0x65B7A0
bool UIViewClass::Add_PIP_Scene(const RefCountPtr<SimpleSceneClass> &scene, const RefCountPtr<CameraClass> &camera, float poly_budget, unsigned int sort_level)
{
	if (InterfaceScene) {
		return(((InterfaceSceneClass *)InterfaceScene)->Add_PIP_Scene(scene, camera, poly_budget, sort_level));
	}
	return(false);
}

// 0x65B7E0
bool UIViewClass::Remove_PIP_Scene(const RefCountPtr<SimpleSceneClass> &scene)
{
	if (InterfaceScene) {
		return(((InterfaceSceneClass *)InterfaceScene)->Remove_PIP_Scene(scene));
	}
	return(false);
}

// 0x65B810 (deleting destructor 0x65B880; the implicit destructor's out-of-line copy is mainview.cpp's 0x50B930)
UIClientViewClass::UIClientViewClass(ClientTaskClass *task, int arg) :  // NAME 2 builder
	UIViewClass(task, 0),
	Client(task->Client)
{
}

// 0x65B8B0: slot +0x10
void UIClientViewClass::Shutdown()  // NAME 2 builder
{
	Client = NULL;
	UIViewClass::Shutdown();
}

// 0x65B8D0: slot +0x44: the client's software mouse
LoginUnknown18Class *UIClientViewClass::Unknown_44()
{
	if (Client) {
		return(Client->Mouse);
	}
	return(0);
}

/*
**	Notes (LD4, 2026-10-29)
**
**	uiview.cpp is UIViewClass, the views' base (sclient.h; its own base is view.cpp's ViewClass, 0x6B4480 /
**	0x6B45D0), and the second view UIClientViewClass (0x65B810, the base of the main, loading and 3-D movie
**	views): client 0x65A6C0-0x65B8E0 (appfile.py show app\client\uiview.cpp). The class is named by the profile
**	label 'UIViewClass::Render' (0x65B330) and the FAIL_IFs' __FILE__ 'e:\build\beta\G\app\Client\uiview.cpp'
**	(lines 234, 257, 268, 271, 274). +0x20 is a RefCountPtr<CameraClass>: Init assigns it through Create_NEW
**	(0x5C4030, the CameraClass instance, out of line) and the destructor releases it as a member.
*/
