// Earth & Beyond client (reconstruction): app\client\dynamic_window_move.h, a dynamic window's move gadget (the client's
// dynamic_window_move.cpp, 'e:\build\beta\G\app\Client\dynamic_window_move.cpp' at 0xB76C00; this header's name is
// provisional, NAME 1). The object is 0x51A820-0x51AF3F.
#ifndef DYNAMIC_WINDOW_MOVE_H  // NAME 1 [dynamic_window_move.h]: provisional header name for dynamic_window_move.cpp
#define DYNAMIC_WINDOW_MOVE_H

#include "gd_uiback.h"

class DynamicWindowInterface;

// What MovableUIBackGadget moves for a dynamic window: the window's center (0xC bytes, table 0xAED610)
class DynamicWindowMoveTargetClass : public Unknown_AFB794Class  // NAME 3 agree qwen+sonnet; was DynamicWindowMoveClass: (2 d24) / class-from-file (D24) for app\Client\dynamic_window_move.cpp
{
public:
	DynamicWindowMoveTargetClass(DynamicWindowInterface *window);				// 0x51A8C0  // NAME 1 [DynamicWindowMoveTargetClass 1, window 1]: neutral
	virtual ~DynamicWindowMoveTargetClass();														// +0x04 0x51A920 (deleting 0x51A8F0)  // NAME 2 builder [~DynamicWindowMoveTargetClass]: out-of-class order
	virtual void Set_Position(const Vector3 &position);										// +0x08 0x51A940 (the window's Set_Position)
	virtual Vector3 Get_Position();															// +0x0C 0x51A980 (the window's Get_Center, z 0)
	virtual RenderObjClass *Get_Render_Object() { return(0); }										// +0x10 0x51A8A0	// NAME 3 agree qwen+sonnet; was Peek_Object
	static RefCountPtr<DynamicWindowMoveTargetClass> Create(DynamicWindowInterface *window);		// 0x51A820  // NAME 3 agree qwen+sonnet [window 2]: what it does

	DynamicWindowInterface *Window;															// +0x08  // NAME 3 agree qwen+sonnet: neutral (D10)
};

// The gadget that moves it: answers the pointer as the window's own gadget does (0xA8 bytes, table 0xAED628)
class DynamicWindowMoveGadgetClass : public MovableUIBackGadget  // NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	DynamicWindowMoveGadgetClass(const RefCountPtr<RenderObjClass> &model, const RefCountPtr<Unknown_AFB794Class> &target, GadgetClass *gadget);	// 0x51AE00  // NAME 3 agree qwen+sonnet [gadget 3 agree]: neutral
	virtual ~DynamicWindowMoveGadgetClass();								// 0x51AEC0 (deleting 0x51AE90)  // NAME 2 builder
	virtual bool Is_Over(float x, float y);		// +0x30 0x51AEE0  // NAME 2 d24 [x 2, y 2]: override of the NAME 5 virtual

	GadgetClass *UnknownA4;																	// +0xA4 (the window's gadget)  // NAME 1: neutral (D10)
};

GadgetClass *Unknown_51A9C0(DynamicWindowInterface *window);									// 0x51A9C0 (FAIL_IF '!robj', '!move', '!gadget': the window's move gadget)  // NAME 1 neutral [window 1]: neutral

#endif
