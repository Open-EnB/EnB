// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\shared\ (file name unknown: no string names this header).
**
**	PxCallback, the interface of the proximity callbacks (vtable 0xAE7B28: the deleting destructor 0x44E170 and five
**	pure slots), and the function type the callbacks report to.
*/
#if defined(_MSC_VER)
#pragma once
#endif
#ifndef PX_CALLBACK_H  // NAME 1 [px_callback.h]: provisional header name (no string)
#define PX_CALLBACK_H

class DynamicObjectClass;
class PxList;
class PxObject;

typedef void (*PxCallbackFunction)(DynamicObjectClass *a, DynamicObjectClass *b, int event);  // NAME 2: the callbacks' Process passes the two boxes' objects and a PxCallbackEvent

class PxCallback  // NAME 3 agree qwen+sonnet: PxWrapper's 'Update(Callbacks)' calls them
{
public:
	virtual ~PxCallback() {}								// +0x00 (0x44E150; deleting 0x44E170)
	virtual PxCallback *Clone(PxObject *object) const = 0;		// +0x04 (PxWrapper's copy)  // NAME 3 agree qwen+sonnet: what the copy uses it for
	virtual void Insert(PxList *list) = 0;					// +0x08 (PxWrapper::Insert)  // NAME 3 agree qwen+sonnet [list 2] ; was Attach: inserts its box in the list
	virtual void Remove(PxList *list) = 0;					// +0x0C (PxWrapper::Remove)  // NAME 3 agree qwen+sonnet [list 2] ; was Detach: removes it
	virtual void Update() = 0;								// +0x10 ('PxWrapper::Update(Callbacks)')  // NAME 2 builder: the profile string
	virtual void Add_Filter(int mask, int test) = 0;		// +0x14 (ORs the bits into its box's Mask / Test)  // NAME 2 [mask, test]: what it does
};

#endif
