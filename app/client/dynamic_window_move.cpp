// Earth & Beyond client (reconstruction): app\client\dynamic_window_move.cpp, a dynamic window's move gadget (the client's
// file per its asserts, 'e:\build\beta\G\app\Client\dynamic_window_move.cpp' at 0xB76C00). Notes at the end of the file.
#include "dynamic_window_move.h"
#include "ui_dynamicwindow.h"
#include "rendobj.h"
#include "..\shared\g_assert.h"

// 0x51A820
RefCountPtr<MovableDynamicWindowInterface> MovableDynamicWindowInterface::Create(DynamicWindowInterface *window)  // NAME 2 builder [window 2]
{
	return(Create_NEW(new MovableDynamicWindowInterface(window)));
}
MovableDynamicWindowInterface::MovableDynamicWindowInterface(DynamicWindowInterface *window) : Window(window) {}  // NAME 2 builder
MovableDynamicWindowInterface::~MovableDynamicWindowInterface() {}  // NAME 2 builder [~MovableDynamicWindowInterface]: cpp order
void MovableDynamicWindowInterface::Set_Position(const Vector3 &position)  // NAME 2 [Set_Position, position]: 0x51A940
{
	Vector2 center(position.X, position.Y);	// NAME 3 agree qwen+sonnet: what Set_Position sets
	Window->Set_Position(center);
}

// 0x51A980
Vector3 MovableDynamicWindowInterface::Get_Position()  // NAME 2 builder
{
	Vector2 center;	// NAME 3 agree qwen+sonnet: Get_Center's
	Window->Get_Center(center);
	return(Vector3(center.X, center.Y, 0.0f));
}

// 0x51A9C0
GadgetClass *Unknown_51A9C0(DynamicWindowInterface *window)  // NAME 1 neutral
{
	RefCountPtr<RenderObjClass> robj = window->Get_Render_Object();
	RefCountPtr<Unknown_AFB794Class> move = MovableDynamicWindowInterface::Create(window);  // NAME 2 builder [move 2]
	GadgetClass *gadget = window->Peek_Main_Gadget();	// NAME 5 thunk probable























	FAIL_IF(!robj) return(NULL);
	FAIL_IF(!move) return(NULL);
	FAIL_IF(!gadget) return(NULL);
	return(new DynamicWindowMoveGadgetClass(robj, move, gadget));
}

// 0x51AE00
DynamicWindowMoveGadgetClass::DynamicWindowMoveGadgetClass(const RefCountPtr<RenderObjClass> &model, const RefCountPtr<Unknown_AFB794Class> &target, GadgetClass *gadget) :
	MovableUIBackGadget(model, target),
	UnknownA4(gadget)
{
	Set_Sort_Order(1000);
}

DynamicWindowMoveGadgetClass::~DynamicWindowMoveGadgetClass()  // NAME 2 builder
{
}

bool DynamicWindowMoveGadgetClass::Is_Over(float x, float y)  // NAME 2 builder [x 2, y 2]
{
	return(UnknownA4->Is_Over(x, y));
}

/*
** Reconstruction notes (O6, run 2026-11-10b).
**
** The object 0x51A820-0x51AF3F: MovableDynamicWindowInterface (table 0xAED610: Create 0x51A820, Peek_Object 0x51A8A0, the
** constructor 0x51A8C0, the destructor 0x51A920 / deleting 0x51A8F0, Set_Position 0x51A940, Get_Position 0x51A980),
** the factory 0x51A9C0 (FAIL_IF lines 58-60; ui_item_examination.cpp's caller), the inline slots 0x51AD20-0x51ADE0,
** DynamicWindowMoveGadgetClass (table 0xAED628: the constructor 0x51AE00, deleting destructor 0x51AE90, destructor
** 0x51AEC0, slot +0x30 0x51AEE0) and RefCountPtr's destructor 0x51AF10.
*/
