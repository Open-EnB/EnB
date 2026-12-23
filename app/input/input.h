// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\input\input.h (the client's assert string
**	'e:\build\beta\G\app\input\input.h', TrackMouseCounter, used by w32kbd.cpp's 0x42F3A0)
**
**	The input layer (input.cpp): one event queue (0xBDA968) that the keyboard and mouse handlers
**	fill from the window's messages, the keyboard (0xBDAA70), the mouse (0xBDAA74) and a joystick
**	placeholder (0xBDAA78). Every class here is named neutrally (D10): the client keeps no RTTI
**	for them.
*/
#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __INPUT_H
#define __INPUT_H
#include <windows.h>
#include "..\kernel\kernel.h"

#define INPUT_KEY_COUNT	0x103	// NAME 1 [INPUT_KEY_COUNT]: neutral (D10): the key tables' size (input.cpp, w32kbd.cpp)
class KeyQueueClass;	// below the handlers: the client emits DirectMouseHandlerClass's members before the queues' (0x42F190, 0x42F1C0)

// The mouse handler's base (vtable 0xAE71A8, 4 bytes); ahead of the keyboard's: w32mouse.cpp's .pch has 921-1494 bytes of IL fewer before its destructor 0x431A80 than with it third (emitorder.py)
class MouseHandlerClass  // NAME 5 thunk confirmed [MouseHandlerClass 1]: neutral (D10)
{
public:
	MouseHandlerClass(KeyQueueClass *queue) { Queue = queue; }  // NAME 2 builder [queue 2]: what it stores
	virtual ~MouseHandlerClass() {}														// 0x42F220 (scalar deleting)  // NAME 2 builder: the class's
	virtual void Unknown_04() = 0;	// NAME 1 [Unknown_04]: neutral (D10)
	virtual void Unknown_08() = 0;	// NAME 1 [Unknown_08]: neutral (D10)
	virtual void Get_Pixel_Pos(int *x, int *y) = 0;	// +0x0C: in the client area  // NAME 1 [Get_Pixel_Pos, x, y]: what 0x431900 does
	virtual void Get_Position(float *x, float *y) = 0;		// +0x10: 0..1 of the window  // NAME 1 [Get_Position, x, y]: what 0x42ECF0's callers do with it
	virtual void Set_Pixel_Position(int x, int y) = 0;		// +0x14  // NAME 1 [Set_Pixel_Position, x, y]: what 0x431C30 does
	virtual void Set_Pos(float x, float y) = 0;		// +0x18: 0x42ED80 centres it (0.5, 0.5)  // NAME 1 [Set_Pos, x, y]: what 0x42ED80 does with it
	virtual void Confine_Mouse() = 0;								// +0x1C: 0x42EDB0, once a frame  // NAME 1 [Confine_Mouse]: what its callers do with it

	static KeyQueueClass *Queue;	// 0xBDAAC8  // NAME 2: what it holds
};

// The keyboard handler's base (vtable 0xAE7190, 4 bytes)
class KeyboardHandlerClass  // NAME 5 thunk confirmed [KeyboardHandlerClass 1]: neutral (D10)
{
public:
	KeyboardHandlerClass(KeyQueueClass *queue) { Queue = queue; }
	virtual ~KeyboardHandlerClass() {}														// 0x42F060 (scalar deleting)
	virtual void Unknown_04() = 0;	// NAME 1 [Unknown_04]: neutral (D10)
	virtual void Unknown_08() = 0;	// NAME 1 [Unknown_08]: neutral (D10)
	virtual bool Unknown_0C(int unknown1, int unknown2) = 0;	// NAME 1 [Unknown_0C, unknown1, unknown2]: neutral (D10)
	virtual bool Set_Key_Repeat(bool enable) = 0;	// +0x10: 0x42EE00 counts its callers	// NAME 5 thunk probable [enable 1]; was Set_Repeat: override of the slot the rows name (0x403094)

	static KeyQueueClass *Queue;	// 0xBDAAC4  // NAME 2: what it holds
};

// The keyboard for DIRECTX_KEYBOARD=T (vtable 0xAE7160): it does nothing
class NullKeyboardHandlerClass : public KeyboardHandlerClass	// NAME 3 agree qwen+sonnet; was InputUnknownAE7160Class: neutral (D10)
{
public:
	NullKeyboardHandlerClass(KeyQueueClass *queue) : KeyboardHandlerClass(queue) {}
	virtual void Unknown_04() {}													// 0x42EF90
	virtual void Unknown_08() {}													// 0x42EFB0
	virtual bool Unknown_0C(int unknown1, int unknown2) { return false; }			// 0x42EFD0  // NAME 1 [unknown1, unknown2]: neutral (D10)
	virtual bool Set_Key_Repeat(bool enable) { return false; }							// 0x42EFF0	// NAME 5 thunk probable [enable 1]; was Set_Repeat: override of the slot the rows name (0x403094)
};

// The mouse for DIRECTX_MOUSE=T (vtable 0xAE7134, one virtual more than the base): it does nothing
class DirectMouseHandlerClass : public MouseHandlerClass  // NAME 5 thunk confirmed: 4 of 11 slots, chance 2.2e-12; was NullMouseHandlerClass
{
public:
	DirectMouseHandlerClass(KeyQueueClass *queue) : MouseHandlerClass(queue) {}  // NAME 2 builder [queue 2]
	virtual ~DirectMouseHandlerClass();	// 0x42F200, defined below InputQueueClass  // NAME 2 builder: the class's
	virtual void Unknown_04() {}													// 0x42F090
	virtual void Unknown_08() {}													// 0x42F0B0
	virtual void Get_Pixel_Pos(int *x, int *y) {}  // NAME 2 builder [x 1, y 1]: 0x42F0D0
	virtual void Get_Position(float *x, float *y) {}								// 0x42F0F0
	virtual void Set_Pixel_Position(int x, int y) {}								// 0x42F110
	virtual void Set_Pos(float x, float y) {}  // NAME 2 builder [x 1, y 1]: 0x42F130
	virtual void Unknown_20() {}													// 0x42F150 (slot +0x20, its own)  // NAME 1 [Unknown_20]: neutral (D10)
	virtual void Confine_Mouse() {}  // NAME 2 builder: 0x42F170
};

// A ring of events (vtable 0xAE7184; Head == Tail: empty, one slot stays free)
class InputQueueClass	// NAME 1 [InputQueueClass]: neutral (D10)
{
public:
	InputQueueClass(unsigned int size);	// defined below the class  // NAME 2 builder [size 2]
	virtual ~InputQueueClass() { delete Buffer; }									// 0x42F1C0 (scalar deleting)  // NAME 2 builder
	virtual bool Add(KernelEventClass &event);										// 0x42F2F0: false when full  // NAME 2 builder [event 2]: what it does
	bool Peek(KernelEventClass &event)	// inline only: the oldest event, kept  // NAME 3 agree qwen+sonnet [event 2]: what it does
	{
		if (Head == Tail) {
			return false;
		}
		event = Buffer[Head];
		return true;
	}
	bool Get(KernelEventClass &event)	// inline only: the oldest event, taken  // NAME 3 agree qwen+sonnet [event 2]: what it does
	{
		if (Head == Tail) {
			return false;
		}
		event = Buffer[Head];
		Head = (Head + 1) % Size;
		return true;
	}
	KernelEventClass *Buffer;		// +0x04  // NAME 2: what it holds
	unsigned int Head;				// +0x08: the next event to take  // NAME 2: what it holds
	unsigned int Tail;				// +0x0C: the next free slot  // NAME 2: what it holds
	unsigned int Size;				// +0x10: 0xFF  // NAME 2: what it holds
};

// Both here, below InputQueueClass: the client has 0x42F200 behind the queue's ??_G 0x42F1C0 and ahead of the vector constructor iterator 0x42F250, which the queue's constructor needs
inline DirectMouseHandlerClass::~DirectMouseHandlerClass() {}  // NAME 2 builder: the class's
inline InputQueueClass::InputQueueClass(unsigned int size) : Head(0), Tail(0), Size(size) { Buffer = new KernelEventClass[size]; }  // NAME 2 builder [size 2]

// The keyboard's queue (0x420 bytes, vtable 0xAE7178): a key's release takes its press's flags
class KeyQueueClass : public InputQueueClass	// NAME 1 [KeyQueueClass]: neutral (D10)
{
public:
	KeyQueueClass() : InputQueueClass(0xFF) { memset(KeyStates, 0, sizeof(KeyStates)); }  // NAME 2 builder
	virtual bool Add(KernelEventClass &event);										// 0x42EEC0  // NAME 2 builder [event 2]

	unsigned int KeyStates[INPUT_KEY_COUNT];	// +0x14: 0x10000 | the press's flags while a key is down  // NAME 2: what it holds
};
inline bool InputQueueClass::Add(KernelEventClass &event)	// after both classes: the client emits it last (0x42F2F0)  // NAME 2 builder [event 2]
{
	unsigned int next = (Tail + 1) % Size;  // NAME 2 builder
	if (next == Head) {
		return false;
	}
	Buffer[Tail] = event;
	Tail = next;
	return true;
}

// What DIRECTX_JOYSTICK makes (1 byte, no virtuals; deleted with operator delete alone)
class InputUnknownBDAA78Class	// NAME 1 [InputUnknownBDAA78Class]: neutral (D10)
{
};
extern InputQueueClass *Unknown_BDA968;				// the event queue (a KeyQueueClass)  // NAME 1 [Unknown_BDA968]: neutral (D10)
extern unsigned char Unknown_BDA96C[INPUT_KEY_COUNT];	// 0x42EB80's key state for ToAscii  // NAME 1 [Unknown_BDA96C]: neutral (D10)
extern KeyboardHandlerClass *Unknown_BDAA70;					// NAME 1 [Unknown_BDAA70]: neutral (D10)
extern MouseHandlerClass *Unknown_BDAA74;						// NAME 1 [Unknown_BDAA74]: neutral (D10)
extern InputUnknownBDAA78Class *Unknown_BDAA78;		// NAME 1 [Unknown_BDAA78]: neutral (D10)
extern HWND Main_Window;							// the window Init was given  // NAME 3 agree qwen+sonnet; was Unknown_BDAA7C: neutral (D10)
extern int TrackMouseCounter;							// 0xBDAA80 (the client's assert in input.h, 0x42F3A0): > 0, 0x42E8A0 makes a pointer event when the queue is empty
extern int KeyRepeatCount;								// 0xBDAA84 (the client's assert 'KeyRepeatCount')

int Unknown_42E390(int unknown1, int unknown2);			// 0x42E390: WM_DESTROY's handler: PostQuitMessage(0)  // NAME 1 [Unknown_42E390, unknown1, unknown2]: neutral (D10)
int Unknown_42E3B0(int unknown1, int unknown2);			// 0x42E3B0: the window to the top (unknown2) or the bottom, no caller  // NAME 1 [Unknown_42E3B0, unknown1, unknown2]: neutral (D10)
void Unknown_42E4A0(HWND window);						// 0x42E4A0: start-up (..\data\input.ini)  // NAME 1 [Unknown_42E4A0, window]: neutral (D10)
void Unknown_42E7B0();									// 0x42E7B0: shut-down  // NAME 1 [Unknown_42E7B0]: neutral (D10)
void Unknown_42E8A0(KernelEventClass *event);			// 0x42E8A0: takes the next event (waits for one)  // NAME 3 agree qwen+sonnet [event, Unknown_42E8A0 1 neutral]: neutral (D10)
bool Unknown_42EA80(KernelEventClass *event);			// 0x42EA80: the next event, kept  // NAME 3 agree qwen+sonnet [event, Unknown_42EA80 1 neutral]: neutral (D10)
void Clear_Input_Queue();									// 0x42EB20: the queue emptied, the pointer's count cleared (TalkTreeInterface 0x64DF80)  // NAME 3 agree qwen+sonnet; was Unknown_42EB20: neutral (D10)
bool Add_Event(KernelEventClass *event);			// 0x42EB50: an event into the queue (slot +0x04, Add); no caller in the client  // NAME 3 agree qwen+sonnet [event 1 neutral]; was Unknown_42EB50: neutral (D10)
char Unknown_42EB80(KernelEventClass *event);			// 0x42EB80: a key event's character (ToAscii), 0 for none  // NAME 1 [Unknown_42EB80, event]: neutral (D10)
float Unknown_42EC90();									// 0x42EC90: the pointer's x, 0..1  // NAME 1 [Unknown_42EC90]: neutral (D10)
float Unknown_42ECC0();									// 0x42ECC0: the pointer's y, 0..1  // NAME 1 [Unknown_42ECC0]: neutral (D10)
void Unknown_42ECF0(float *x, float *y);				// 0x42ECF0: the pointer's position, 0..1  // NAME 1 [Unknown_42ECF0, x, y]: neutral (D10)
void Unknown_42ED20(float x, float y);					// 0x42ED20  // NAME 1 [Unknown_42ED20, x, y]: neutral (D10)
void Unknown_42ED80();									// 0x42ED80: the pointer to the centre  // NAME 1 [Unknown_42ED80]: neutral (D10)
void Unknown_42EDB0();									// 0x42EDB0: the mouse's frame update  // NAME 1 [Unknown_42EDB0]: neutral (D10)
bool Unknown_42EE00(bool enable);						// 0x42EE00: key repeat on / off, counted  // NAME 1 [Unknown_42EE00, enable]: neutral (D10)
bool Unknown_42EE90();									// 0x42EE90: the window has the focus  // NAME 1 [Unknown_42EE90]: neutral (D10)

// TrackMouseCounter changed with its range check: the drag tracker's (unknown_42f360.cpp, 0x42F3A0); the
// assert sits on the client's line 174 (D25)
#include "..\shared\g_assert.h"
inline void Track_Mouse(int delta)	// NAME 3 agree qwen+sonnet [delta 1 neutral]; was Unknown_Track_Mouse: neutral (D10)
{
	TrackMouseCounter += delta;

	G_ASSERT((TrackMouseCounter >= 0) && (TrackMouseCounter <= 1));
}



bool Unknown_42EC60(int key, int unknown2);	// 0x42EC60 (cdecl): *0xBDAA70's slot +0x0C, a button or key down  // NAME 3 agree qwen+sonnet [key, Unknown_42EC60 1 neutral, unknown2 1 neutral]: neutral (D10), as KeyboardHandlerClass::Unknown_0C / was unknown1

#endif //__INPUT_H
