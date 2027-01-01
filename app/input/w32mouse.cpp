// Earth & Beyond client (reconstruction): app\input\w32mouse.cpp. Notes at the end of the file.
#define _WIN32_WINNT 0x0400	// winuser.h's WM_MOUSEWHEEL and WHEEL_DELTA (as wwlib's thread.cpp sets it)
#include "w32mouse.h"
#include "w32kbd.h"
#include "..\shared\g_assert.h"
#include "..\..\wwlib\wwstring.h"








#include "..\dbgmgr\dbgmgr.h"

extern Win32MouseHandlerClass *Mouse;		// 0xBDAACC (the client's assert 'Mouse == NULL'); defined in unknown_42f360.cpp, whose .bss slot holds it  // NAME 5 assert: 'Mouse == NULL'
static bool CursorVisible;				// the cursor is shown  // NAME 3 agree qwen+sonnet; was Unknown_BDAC2C: neutral (D10)
static int MouseWheelDelta;					// the wheel's delta not yet sent  // NAME 2 builder; was WheelDelta: order-fit (bssorder: the client puts CursorVisible 0xBDAC2C before it, 0xBDAC30; 2 variables, a weak tiebreak); (NAME 3), Unknown_BDAC30

int Unknown_4312C0(int message, int wparam);	// NAME 1 [Unknown_4312C0, message, wparam]: neutral (D10)
int On_Move(int message, int wparam);	// NAME 3 agree qwen+sonnet [message 1 neutral, wparam 1 neutral]; was Unknown_431470: neutral (D10)
int Unknown_4314C0(unsigned short button, bool up);	// NAME 1 [Unknown_4314C0, button, up]: neutral (D10)
int Unknown_4316A0(unsigned int message, int wparam);	// NAME 1 [Unknown_4316A0, message, wparam]: neutral (D10)

#include "..\..\wwmath\wwmath.h"	// behind the file's declarations, outside the precompiled header: the client emits ~MouseHandlerClass 0x431A80 behind Get_Position 0x431950 (its WWMath::Clamp), not last; PLACEMENT: provisional (D137): by emission order alone








Win32MouseHandlerClass::Win32MouseHandlerClass(KeyQueueClass *queue) : MouseHandlerClass(queue)
{
	G_ASSERT(Mouse == NULL);
	Mouse = this;
	Add_Message_Handlers();
	int count = ShowCursor(FALSE);
	StringClass text;
	text.Format("ShowCursor(FALSE) returned %d\n", count);
	Unknown_Debug_Print(text);
	CursorVisible = false;
}

Win32MouseHandlerClass::~Win32MouseHandlerClass()
{
	Remove_Message_Handlers();
	Mouse = NULL;
}

void Win32MouseHandlerClass::Add_Message_Handlers()
{
	Unknown_42F940(WM_LBUTTONDOWN, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_LBUTTONDBLCLK, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_LBUTTONUP, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_RBUTTONDOWN, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_RBUTTONDBLCLK, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_RBUTTONUP, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_MBUTTONDOWN, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_MBUTTONDBLCLK, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_MBUTTONUP, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_NCLBUTTONDOWN, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_NCLBUTTONDBLCLK, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_NCLBUTTONUP, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_NCRBUTTONDOWN, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_NCRBUTTONDBLCLK, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_NCRBUTTONUP, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_NCMBUTTONDOWN, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_NCMBUTTONDBLCLK, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_NCMBUTTONUP, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_MOUSEWHEEL, (int (*)(int, int))Unknown_4316A0);
	Unknown_42F940(WM_MOVE, On_Move);
	Unknown_42F940(WM_ACTIVATEAPP, Unknown_4312C0);
}

void Win32MouseHandlerClass::Remove_Message_Handlers()
{
	Remove_Message_Handler(WM_LBUTTONDOWN, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_LBUTTONDBLCLK, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_LBUTTONUP, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_RBUTTONDOWN, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_RBUTTONDBLCLK, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_RBUTTONUP, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_MBUTTONDOWN, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_MBUTTONDBLCLK, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_MBUTTONUP, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_NCLBUTTONDOWN, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_NCLBUTTONDBLCLK, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_NCLBUTTONUP, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_NCRBUTTONDOWN, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_NCRBUTTONDBLCLK, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_NCRBUTTONUP, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_NCMBUTTONDOWN, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_NCMBUTTONDBLCLK, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_NCMBUTTONUP, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_MOUSEWHEEL, (int (*)(int, int))Unknown_4316A0);
	Remove_Message_Handler(WM_MOVE, On_Move);
	Remove_Message_Handler(WM_ACTIVATEAPP, Unknown_4312C0);
}

int Unknown_431270(int message, int wparam)	// NAME 1 [Unknown_431270, message, wparam]: neutral (D10)
{
	SetFocus(Main_Window);
	SetCapture(Main_Window);
	return -1;
}

int Unknown_4312A0(int message, int wparam)	// NAME 1 [Unknown_4312A0, message, wparam]: neutral (D10)
{
	SetFocus(Main_Window);
	return -1;
}

int Unknown_4312C0(int message, int wparam)
{
	if (wparam) {
		Unknown_Debug_Print("Win32MouseHandlerClass: capturing mouse input.\n");
		SetCapture(Main_Window);
		if (CursorVisible) {
			int count = ShowCursor(FALSE);
			StringClass text;
			text.Format("ShowCursor(FALSE)2 returned %d\n", count);
			Unknown_Debug_Print(text);
			CursorVisible = false;
		}
	} else {
		Unknown_Debug_Print("Win32MouseHandlerClass: releasing mouse input.\n");
		ReleaseCapture();
		if (!CursorVisible) {
			int count = ShowCursor(TRUE);
			StringClass text;
			text.Format("ShowCursor(TRUE) returned %d\n", count);
			Unknown_Debug_Print(text);
			CursorVisible = true;
		}
	}
	return -1;
}

int On_Move(int message, int wparam)
{
	return -1;
}

int Unknown_431490(int message, int wparam)	// NAME 1 [Unknown_431490, message, wparam]: neutral (D10)
{
	Unknown_Debug_Print("Win32MouseHandlerClass: hiding cursor.\n");
	SetCursor(NULL);
	return 1;
}

int Unknown_4314C0(unsigned short button, bool up)
{
	if (!Window_Has_Focus()) {
		return 0;
	}
	unsigned short flags = up ? 0x1000 : 0;
	LONG time = GetMessageTime();
	DWORD pos = GetMessagePos();
	POINT point;
	point.x = LOWORD(pos);
	point.y = HIWORD(pos);
	ScreenToClient(Main_Window, &point);
	RECT rect;
	GetClientRect(Main_Window, &rect);
	float x = (float)point.x / (float)(rect.right - rect.left - 1);
	float y = (float)point.y / (float)(rect.bottom - rect.top - 1);
	if (x < 0.0f) {
		x = 0.0f;
	} else if (x > 1.0f) {
		x = 1.0f;
	}
	if (y < 0.0f) {
		y = 0.0f;
	} else if (y > 1.0f) {
		y = 1.0f;
	}
	if (GetKeyState(VK_SHIFT) & 0x8000) {
		flags |= 0x100;
	}
	if (GetKeyState(VK_CONTROL) & 0x8000) {
		flags |= 0x200;
	}
	if (GetKeyState(VK_MENU) & 0x8000) {
		flags |= 0x400;
	}
	KernelEventClass event(button, flags);
	event.Unknown04 = x;
	event.Unknown08 = y;
	event.Unknown0C = time;
	MouseHandlerClass::Queue->Add(event);
	return 0;
}

int Unknown_4316A0(unsigned int message, int wparam)
{
	if (!Window_Has_Focus()) {
		return 0;
	}
	int result = -1;
	switch (message) {
		case WM_LBUTTONDOWN:
		case WM_NCLBUTTONDOWN:
			result = Unknown_4314C0(1, false);
			break;
		case WM_LBUTTONUP:
		case WM_NCLBUTTONUP:
			result = Unknown_4314C0(1, true);
			break;
		case WM_LBUTTONDBLCLK:
		case WM_NCLBUTTONDBLCLK:
			Unknown_4314C0(1, false);
			result = Unknown_4314C0(1, true);
			break;
		case WM_RBUTTONDOWN:
		case WM_NCRBUTTONDOWN:
			result = Unknown_4314C0(2, false);
			break;
		case WM_RBUTTONUP:
		case WM_NCRBUTTONUP:
			result = Unknown_4314C0(2, true);
			break;
		case WM_RBUTTONDBLCLK:
		case WM_NCRBUTTONDBLCLK:
			Unknown_4314C0(2, false);
			result = Unknown_4314C0(2, true);
			break;
		case WM_MBUTTONDOWN:
		case WM_NCMBUTTONDOWN:
			result = Unknown_4314C0(4, false);
			break;
		case WM_MBUTTONUP:
		case WM_NCMBUTTONUP:
			result = Unknown_4314C0(4, true);
			break;
		case WM_MBUTTONDBLCLK:
		case WM_NCMBUTTONDBLCLK:
			Unknown_4314C0(4, false);
			result = Unknown_4314C0(4, true);
			break;
		case WM_MOUSEWHEEL:
			MouseWheelDelta += wparam >> 16;
			while (MouseWheelDelta >= WHEEL_DELTA) {
				MouseWheelDelta -= WHEEL_DELTA;
				Unknown_4314C0(0x101, false);
			}
			while (MouseWheelDelta <= -WHEEL_DELTA) {
				MouseWheelDelta += WHEEL_DELTA;
				Unknown_4314C0(0x102, false);
			}
			return 0;
		default:
			break;
	}
	MouseWheelDelta = 0;
	return result;
}

void Win32MouseHandlerClass::Get_Pixel_Pos(int *x, int *y)  // NAME 5 thunk probable [x 1, y 1]
{
	POINT point;
	GetCursorPos(&point);
	ScreenToClient(Main_Window, &point);
	*x = point.x;
	*y = point.y;
}

void Win32MouseHandlerClass::Get_Position(float *x, float *y)
{
	POINT point;
	GetCursorPos(&point);
	ScreenToClient(Main_Window, &point);
	*x = (float)point.x;
	*y = (float)point.y;
	RECT rect;
	GetClientRect(Main_Window, &rect);
	*x = (float)point.x / (float)(rect.right - rect.left - 1);
	*y = (float)point.y / (float)(rect.bottom - rect.top - 1);
	*x = WWMath::Clamp(*x, 0.0f, 1.0f);
	*y = WWMath::Clamp(*y, 0.0f, 1.0f);
}

// one Set_Pixel_Position after both clamps: VC6 threads moved = true into a copy of the call per y branch
void Win32MouseHandlerClass::Confine_Mouse()
{
	RECT rect;
	GetClientRect(Main_Window, &rect);
	int x, y;
	Get_Pixel_Pos(&x, &y);
	bool moved = x < rect.left;
	if (moved) {
		x = rect.left;
	} else {
		moved = x > rect.right;
		if (moved) {
			x = rect.right;
		}
	}
	if (y < rect.top) {
		y = rect.top;
		moved = true;
	} else if (y > rect.bottom) {
		y = rect.bottom;
		moved = true;
	}
	if (moved) {
		Set_Pixel_Position(x, y);
	}
}

void Win32MouseHandlerClass::Set_Pos(float x, float y)  // NAME 5 thunk probable [x 1, y 1]
{
	RECT rect;
	GetClientRect(Main_Window, &rect);
	POINT point;
	point.x = (int)((rect.right - rect.left) * x + rect.left);
	point.y = (int)((rect.bottom - rect.top) * y + rect.top);
	ClientToScreen(Main_Window, &point);
	SetCursorPos(point.x, point.y);
}

void Win32MouseHandlerClass::Set_Pixel_Position(int x, int y)
{
	POINT point;
	point.x = x;
	point.y = y;
	ClientToScreen(Main_Window, &point);
	SetCursorPos(point.x, point.y);
}
/*
**	Reconstruction notes
**
**	client.exe: the mouse handler 0x430D90-0x431C80 (G_ASSERT 'Mouse == NULL' line 37, D25): the
**	constructor 0x430D90, the destructor 0x430EE0 (0x430EB0 its scalar deleting one), the
**	handlers' registration 0x430F50 / 0x4310E0, the message handlers 0x431270 / 0x4312A0 /
**	0x431490 (no reference in the client), WM_ACTIVATEAPP 0x4312C0, WM_MOVE 0x431470, the button
**	event 0x4314C0 and the button / wheel messages 0x4316A0, the pixel and 0..1 positions 0x431900 /
**	0x431950 / 0x431B70 / 0x431C30, and Confine_Mouse 0x431AA0. 0x431A80 is
**	MouseHandlerClass's destructor out of line (input.h). The next object starts at 0x431CA0 (the main
**	window).
**	Forms that matched: Get_Position clamps through WWMath::Clamp (the client's fld / fcom / fld
**	constant), 0x4314C0 inline; 0x4316A0 with `result = -1` before the switch and the wheel's
**	`wparam >> 16` against WHEEL_DELTA (>= 120, <= -120).
*/
