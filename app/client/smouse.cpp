// Earth & Beyond client (reconstruction): app\Client\smouse.cpp (__FILE__ 0xB76820). Notes at the end of the file.
#include "..\shared\auxdata\permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include "tasks\tsk_login.h"
#include "rendobj.h"
#include "bmp2d.h"
#include "matrix3d.h"
#include "vector3.h"
#include "..\shared\g_assert.h"
#include <math.h>
#include "..\input\input.h"	// Unknown_42ECF0 (0x42ECF0): the pointer's position, 0..1
#include "..\shared\auth_product.h"
// mousetbl.cpp's table (0xBE7C70, filled by 0x7228C0: 'arrow_blank.tga', 'arrow.tga', 'cursor_w.tga' ...)
#include "mousetbl.h"
// (blank lines: the FAIL_IFs keep the client's lines 267, 269, 278)






#include "drag_mouse.h"	// SMouseDragClass, what the mouse drags (+0x2C)











static inline void Release_Model(RenderObjClass *&model)
{
	model->Remove();
	model->Release_Ref();
	model = NULL;
}

LoginUnknown18Class::LoginUnknown18Class(ClientClass *client)
{
	Unknown00 = client;
	CursorModel = NULL;
	Scene = NULL;
	CursorIndex = -1;
	Unknown10 = -1;
	Unknown14 = -1.0f;
	Y = -1.0f;
	HotSpotX = 0.0f;
	Unknown20 = 0.0f;
	Unknown24 = false;
	NestingCount = 0;
	DragObject = NULL;
}

LoginUnknown18Class::~LoginUnknown18Class()
{
	if (CursorModel != NULL) {
		CursorModel->Remove();
		CursorModel->Release_Ref();
		CursorModel = NULL;
	}
	if (DragObject != NULL) {
		DragObject->Release();
		DragObject = NULL;
	}
}

RenderObjClass *LoginUnknown18Class::Create_Cursor_Model(int cursor)
{
	return(new Bitmap2DObjClass(Unknown_BE7C70[CursorIndex]->Texture, 0.0f, 0.0f, false, false, false, false));
}

int LoginUnknown18Class::Set_Cursor(int cursor)
{
	int old = CursorIndex;
	if (cursor != old) {
		Matrix3D tm(true);
		if (CursorModel != NULL) {
			tm = CursorModel->Get_Transform();
			Release_Model(CursorModel);
		}
		CursorIndex = cursor;
		HotSpotX = (float)Unknown_BE7C70[cursor]->HotX * -0.0015625f;
		Unknown20 = (float)Unknown_BE7C70[cursor]->HotY * -0.0020833334f;
		CursorModel = Create_Cursor_Model(cursor);
		if (CursorModel != NULL) {
			CursorModel->Set_Transform(tm);
			CursorModel->Set_Position(Vector3(Unknown14 + HotSpotX, Y + Unknown20, 0.0f));
			if (Scene != NULL) {
				CursorModel->Add(Scene);
			}
		}
	}
	return(old);
}


int LoginUnknown18Class::Get_Cursor()
{
	return(CursorIndex);
}

SceneClass *LoginUnknown18Class::Set_Scene(SceneClass *scene)
{
	if (DragObject != NULL) {
		DragObject->Release();
		DragObject = NULL;
	}
	SceneClass *old = Scene;	// NAME 2 builder
	if (CursorModel != NULL) {
		CursorModel->Remove();
	}
	Scene = scene;
	if (CursorModel != NULL && scene != NULL) {
		CursorModel->Add(scene);
	}
	return(old);
}

void LoginUnknown18Class::Unknown_5153B0()
{
	if (!Unknown24 && CursorModel != NULL) {
		CursorModel->Remove();
		CursorModel->Release_Ref();
		CursorModel = NULL;
		Unknown24 = true;
	}
}

void LoginUnknown18Class::Unknown_515400()
{
	if (Unknown24 && Scene != NULL) {
		int cursor = CursorIndex;	// NAME 3 agree qwen+sonnet
		CursorIndex = -1;
		Set_Cursor(cursor);
		Unknown24 = false;
	}
}

void LoginUnknown18Class::Update()
{
	float x;
	float y;
	Unknown_42ECF0(&x, &y);
	if (fabs(Unknown14 - x) > 0.0001f || fabs(Y - y) > 0.0001f) {
		Unknown14 = x;
		Y = y;
	}
	if (CursorModel != NULL) {
		CursorModel->Set_Position(Vector3(HotSpotX + Unknown14, Unknown20 + Y, 0.0f));
	}
	if (DragObject != NULL) {
		DragObject->Update(Unknown14, Y);
	}
}












































































































bool LoginUnknown18Class::Unknown_515510(SMouseDragClass *drag)
{
	FAIL_IF(!drag) return false;

	FAIL_IF(DragObject) { if (DragObject != NULL) { DragObject->Release(); DragObject = NULL; } }
	DragObject = drag;
	return true;
}


bool LoginUnknown18Class::End_Drag(SMouseDragClass *drag)
{
	if (drag == NULL) return false;
	FAIL_IF(DragObject != drag) return false;
	DragObject->Release();
	DragObject = NULL;
	return true;
}

/*
**	Reconstruction notes
**
**	client.exe: smouse.cpp 0x514960-0x515E20; the software mouse (tsk_login.h's LoginUnknown18Class, 0x30
**	bytes: LoginTaskClass +0x18, SpaceClientClass +0x1274) 0x514FE0-0x5155D5: a Bitmap2DObjClass of mousetbl.cpp's
**	cursor texture moved to the pointer every frame, and the dragged object (+0x2C). FAIL_IFs on the
**	client's lines 267, 269 and 278 (D25). All exact (ACT, SM; run 2026-11-02): the constructor stores in
**	declaration order (VC6 schedules the -1s first), the destructor and 0x5153B0 release the model in
**	place (Release_Model's reference moved the load through eax), 0x515080 takes the cursor (ret 4) and
**	reads +0x0C; 0x515320 (4 bytes) returns the cursor. Unbuilt: the views' defaults before 0x514FE0
**	(next to mainview.cpp's), the unreferenced InterfaceMemberClass subclass 0x515640 (table 0xAED2B4: slots
**	+0x58 / +0x5C / +0x60 0x515840 / 0x515930 / 0x515980, destructor 0x5157A0) whose table pulls
**	intrface.h's inline defaults 0x515690-0x515750 into this object.
*/
