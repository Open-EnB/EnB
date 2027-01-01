// Earth & Beyond client (reconstruction): app\input\input.cpp. Notes at the end of the file.
#include <windows.h>
#include "..\..\wwlib\ini.h"
#include "input.h"
#include "w32kbd.h"
#include "w32mouse.h"
#include "..\shared\g_assert.h"
#include <algorithm>

InputQueueClass *EventQueue = 0;	// 0xBDA968  // NAME 2 builder: the keyboard and mouse handlers fill it; was Unknown_BDA968
unsigned char AsciiKeyState[INPUT_KEY_COUNT] = {0};  // NAME 2 builder: Get_Event_Char's ToAscii key state; was Unknown_BDA96C
KeyboardHandlerClass *KeyboardHandler = 0;	// 0xBDAA70  // NAME 2 builder: the keyboard handler; was Unknown_BDAA70
MouseHandlerClass *MouseHandler = 0;	// 0xBDAA74  // NAME 2 builder: the mouse handler; was Unknown_BDAA74
InputUnknownBDAA78Class *JoystickHandler = 0;	// 0xBDAA78  // NAME 2 builder: DIRECTX_JOYSTICK makes it; was Unknown_BDAA78
HWND Main_Window = 0;	// 0xBDAA7C  // NAME 2 builder: the window Init was given
int TrackMouseCounter = 0;	// 0xBDAA80  // NAME 5 assert: input.h's TrackMouseCounter check
int KeyRepeatCount = 0;	// 0xBDAA84  // NAME 5 assert: 'KeyRepeatCount'
// KeyboardHandlerClass::Queue: unknown_42f360.cpp (its .bss slot, client 0xBDAAC4)
// MouseHandlerClass::Queue: unknown_42f360.cpp (its .bss slot, client 0xBDAAC4)

int On_Destroy_Message(int message, int wparam)  // NAME 2 builder [message 2, wparam 2]: WM_DESTROY's handler
{
	PostQuitMessage(0);
	return -1;
}

int Raise_Or_Lower_Window(int message, int raise)  // NAME 2 builder [message 2, raise 2]
{
	if (raise) {
		WINDOWPLACEMENT placement;
		placement.length = sizeof(placement);
		GetWindowPlacement(Main_Window, &placement);
		SetWindowPos(Main_Window, HWND_TOP, placement.rcNormalPosition.left, placement.rcNormalPosition.top, placement.rcNormalPosition.right, placement.rcNormalPosition.bottom, 0);
		SetCapture(Main_Window);
		return 0;
	} else {
		WINDOWPLACEMENT placement;
		placement.length = sizeof(placement);
		GetWindowPlacement(Main_Window, &placement);
		SetWindowPos(Main_Window, HWND_BOTTOM, placement.rcNormalPosition.left, placement.rcNormalPosition.top, placement.rcNormalPosition.right, placement.rcNormalPosition.bottom, 0);
		SetCapture(Main_Window);
		ReleaseCapture();
		return 0;
	}
}

void Init_Input(HWND window)  // NAME 2 builder [window 2]: makes the queue, keyboard, mouse and joystick
{
	INIClass ini;
	ini.Load("..\\data\\input.ini");
	char section[MAX_PATH];
	ini.Get_String("INPUT", "SETTINGS", "", section, sizeof(section));
	Main_Window = window;
	EventQueue = new KeyQueueClass;
	if (ini.Get_Bool(section, "DIRECTX_KEYBOARD", false))
		KeyboardHandler = new NullKeyboardHandlerClass((KeyQueueClass *)EventQueue);
	else
		KeyboardHandler = new Win32KeyboardHandlerClass((KeyQueueClass *)EventQueue);
	if (ini.Get_Bool(section, "DIRECTX_MOUSE", false))
		MouseHandler = new DirectMouseHandlerClass((KeyQueueClass *)EventQueue);
	else
		MouseHandler = new Win32MouseHandlerClass((KeyQueueClass *)EventQueue);
	if (ini.Get_Bool(section, "DIRECTX_JOYSTICK", false))
		JoystickHandler = new InputUnknownBDAA78Class;
	else
		JoystickHandler = new InputUnknownBDAA78Class;
	std::fill_n(AsciiKeyState, INPUT_KEY_COUNT, 0);
	Unknown_42F940(WM_DESTROY, On_Destroy_Message);
	KeyRepeatCount = 0;
	Enable_Key_Repeat(true);
}

void Shutdown_Input()  // NAME 2 builder: deletes them
{
	Remove_Message_Handler(WM_DESTROY, On_Destroy_Message);
	if (EventQueue)
		delete EventQueue;
	if (KeyboardHandler)
		delete KeyboardHandler;
	if (MouseHandler)
		delete MouseHandler;
	if (JoystickHandler)
		delete JoystickHandler;
}

void Add_Mouse_Handlers() { MouseHandler->Add_Message_Handlers(); }	// the mouse's slot +0x04, no caller  // NAME 2 builder: the mouse's handlers, no caller; was Unknown_42E820
void Remove_Mouse_Handlers() { MouseHandler->Remove_Message_Handlers(); }	// the mouse's slot +0x08, no caller  // NAME 2 builder: the mouse's handlers, no caller; was Unknown_42E840
void Add_Keyboard_Handlers() { KeyboardHandler->Add_Message_Handlers(); }	// the keyboard's slot +0x04, no caller  // NAME 2 builder: the keyboard's handlers, no caller; was Unknown_42E860
void Remove_Keyboard_Handlers() { KeyboardHandler->Remove_Message_Handlers(); }	// the keyboard's slot +0x08, no caller  // NAME 2 builder: the keyboard's handlers, no caller; was Unknown_42E880

void Get_Event(KernelEventClass *event)  // NAME 2 builder [event 2]: takes the next event, waiting for one
{
	if (TrackMouseCounter > 0) {
		if (EventQueue->Peek(*event)) {
			EventQueue->Get(*event);
			return;
		}
		event->Key = 0;
		event->Flags = 0;
		MouseHandler->Get_Position(&event->Unknown04, &event->Unknown08);
		event->Unknown0C = GetTickCount();
		return;
	}
	while (!Peek_Event(event)) {
	}
	EventQueue->Get(*event);
}

bool Peek_Event(KernelEventClass *event)  // NAME 2 builder [event 2]: the next event, kept in the queue
{
	if (EventQueue->Peek(*event))
		return true;
	*event = KernelEventClass();
	return TrackMouseCounter > 0;
}

void Clear_Input_Queue()
{
	InputQueueClass *queue = EventQueue;  // NAME 2 builder
	queue->Tail = 0;
	queue->Head = 0;
	TrackMouseCounter = 0;
}

bool Add_Event(KernelEventClass *event)
{
	return EventQueue->Add(*event);
}

char Get_Event_Char(KernelEventClass *event)  // NAME 2 builder [event 2]: ToAscii of a key press
{
	if (event->Flags & 0x1000)
		return 0;
	if (event->Flags & 0x100)
		AsciiKeyState[VK_SHIFT] = 0x80;
	if (event->Flags & 0x200)
		AsciiKeyState[VK_CONTROL] = 0x80;
	if (event->Flags & 0x400)
		AsciiKeyState[VK_MENU] = 0x80;
	char buffer[12];
	UINT scan = MapVirtualKey(event->Key & 0xFF, 0);
	int result = ToAscii(event->Key & 0xFF, scan, AsciiKeyState, (LPWORD)buffer, 0);  // NAME 2 builder
	if (event->Flags & 0x100)
		AsciiKeyState[VK_SHIFT] = 0;
	if (event->Flags & 0x200)
		AsciiKeyState[VK_CONTROL] = 0;
	if (event->Flags & 0x400)
		AsciiKeyState[VK_MENU] = 0;
	if (result != 1)
		return 0;
	return buffer[0];
}

bool Is_Key_Down(int key, int check_modifiers)	// NAME 2 builder [key 2, check_modifiers 2]
{
	return KeyboardHandler->Is_Key_Down(key, check_modifiers);
}

float Get_Pointer_X()  // NAME 2 builder: 0..1 of the window
{
	float x;
	float y;
	MouseHandler->Get_Position(&x, &y);
	return(x);
}

float Get_Pointer_Y()  // NAME 2 builder: 0..1 of the window
{
	float x;
	float y;
	MouseHandler->Get_Position(&x, &y);
	return(y);
}

void Get_Pointer_Position(float *x, float *y)  // NAME 2 builder [x 2, y 2]: 0..1 of the window
{
	MouseHandler->Get_Position(x, y);
}

void Set_Pointer_Position(float x, float y)  // NAME 2 builder [x 2, y 2]: the mouse's Set_Pos
{
	MouseHandler->Set_Pos(x, y);
}

void Center_Pointer()  // NAME 2 builder: Set_Pos(0.5, 0.5)
{
	MouseHandler->Set_Pos(0.5f, 0.5f);
}

void Update_Pointer()  // NAME 2 builder: confines the mouse once a frame while the window has the focus
{
	if (GetForegroundWindow() == Main_Window) {
		KernelClass *kernel = KernelClass::Get_Instance();
		if (kernel == NULL || (kernel->Render_Enabled && kernel->Device_Ok))
			MouseHandler->Confine_Mouse();
	}
}




























































































bool Enable_Key_Repeat(bool enable)  // NAME 2 builder [enable 2]: counted
{
	if (enable)
		KeyRepeatCount++;
	else {
		KeyRepeatCount--;
		if (KeyRepeatCount > 0)
			return false;
		FAIL_IF(KeyRepeatCount) KeyRepeatCount = 0;
	}
	return KeyboardHandler->Set_Key_Repeat(enable);
}

bool Window_Has_Focus()  // NAME 2 builder
{
	return GetForegroundWindow() == Main_Window;
}

bool KeyQueueClass::Add(KernelEventClass &event)
{
	if (event.Key < sizeof(KeyStates)) {
		unsigned int state = KeyStates[event.Key];
		if ((state & 0x10000) == 0x10000) {
			if (event.Flags & 0x1000) {
				event.Flags = state | 0x1000;
				KeyStates[event.Key] = 0;
			} else
				event.Flags = state;
		} else if (!(event.Flags & 0x1000))
			KeyStates[event.Key] = event.Flags | 0x10000;
	}
	return InputQueueClass::Add(event);
}
/*
**	Reconstruction notes
**
**	client.exe: the window 0x42E390-0x42EF60 (FAIL_IF 'KeyRepeatCount' on line 298, D25), then the
**	inline functions of input.h out of line to 0x42F340: the null keyboard's and mouse's
**	virtuals 0x42EF90-0x42F170, the destructors 0x42F010-0x42F230 and 0x42F290-0x42F2C0, the
**	queue's 0x42F1C0 / 0x42F2F0 and the compiler's vector constructor iterator 0x42F250.
**	0x42E3B0 (the window to the top or the bottom) has no caller and no reference in the client.
**	0x42ED50, between 0x42ED20 and 0x42ED80, is the queue element's constructor (KernelEventClass's
**	zeroing): the client calls it from Init's new[] loop. A body of the precompiled header (/YX): it stands there
**	with <windows.h> and ini.h ahead of input.h, as in inpdsp.cpp, and one-statement ifs without braces. At 0x42E6AA it clears the 0x103 key bytes,
**	then at 0x42E6D3 sets KeyRepeatCount to 1 and calls the keyboard's slot +0x10 with true.
**	Enable_Key_Repeat(true) inlines that increment and call after the reset.
**	0x42EC60 (the button-down query: the keyboard's slot +0x0C) is FontSys 0x6CD6F0's and
**	the gadgets' click test.
**	The key table's bound is sizeof (0x40C bytes) where the table has 0x103 dwords: the client's.
**	Forms that matched: 0x42E3B0 with a WINDOWPLACEMENT per branch (one shared local hoists the
**	length store above the test); 0x42E7B0 with `if (p) delete p;` (the joystick's plain delete
**	has the client's test); 0x42E8A0 with the peek and the take both written in the
**	Unknown_BDAA80 > 0 branch; 0x42EB80 with a 12-byte char buffer and `Key & 0xFF`; 0x42EE00
**	with one Set_Repeat call after the if / else; 0x42EEC0 with the state read into a local.
**	0x42EB20 (TalkTreeInterface 0x64DF80's: the queue emptied) needs the queue in a local: through the
**	global each store is an immediate 0 (26 bytes against 20); 0x42EB50 (the queue's Add, slot +0x04)
**	has no caller in the client. The two took their 13 lines from the padding before 0x42EE00.
**	0x42E820 / 0x42E840 / 0x42E860 / 0x42E880 (no caller, no reference: tail calls of the mouse's and the keyboard's
**	slots +0x04 / +0x08) take their 5 lines from the same padding.
*/
