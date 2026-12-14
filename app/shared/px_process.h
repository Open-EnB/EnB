// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\shared\. px_process.cpp is the client's (its __FILE__, client
**	0x455880-0x4560B0); this header's name is provisional: no string names it.
**
**	A list of nodes to process (PxProcessList, ClientClass's PxProcess at +0x0C) and a static stack of the current
**	list: SpaceClientClass::Init, Shutdown and Do_Frame push their client's list around their work, and px_callback_accurate.cpp's
**	callbacks add themselves to the current one (Get_Instance, Add). Nothing in the client calls Process 0x455CC0 or
**	Remove_All 0x455C80.
*/
#if defined(_MSC_VER)
#pragma once
#endif
#ifndef PX_PROCESS_H  // NAME 1 [px_process.h]: provisional header name (px_process.cpp's)
#define PX_PROCESS_H

#include <vector>

/*
** One entry of a PxProcessList (0x0C bytes, vtable 0xAE7CE8: the deleting destructor and Process, empty here); a
** base of px_callback_accurate.cpp's and px_callback_poll.cpp's classes and of the loose box (its +0x30).
*/
class PxProcessNode  // NAME 2: px_process.cpp's list entries (the asserts' 'node')
{
public:
	PxProcessNode();						// 0x455880
	virtual ~PxProcessNode();				// 0x455940 (FAIL_IF 'Next || Prev' l.16; deleting 0x4558B0)

	virtual void Process();					// 0x455A30 (empty)  // NAME 2: what PxProcessList::Process calls
	protected: void Unlink(); friend class PxProcessList; public:	// 0x4559B0 (unlinks it; inlined at every use): protected (?Unlink@PxProcessNode@@IAEXXZ)  // NAME 5 thunk probable; was Remove

	PxProcessNode *Next;					// +0x04 (the client's name, the FAIL_IFs 'Next || Prev', 'node->Next')
	PxProcessNode *Prev;					// +0x08 (as above)
};

/*
** The list (0x0C bytes: the sentinel Root, its own Next and Prev while empty).
*/
class PxProcessList  // NAME 5 thunk confirmed
{
public:
	PxProcessList();						// 0x455A90
	~PxProcessList();						// 0x455AB0 (FAIL_IF 'Root.Next != &Root' l.40)

	void Insert(PxProcessNode *node);			// 0x455B70 (FAIL_IFs l.49 / 50: at the end)  // NAME 5 thunk probable [node 2] ; was Add
	void Remove(PxProcessNode *node);		// 0x455BF0 (FAIL_IFs l.61 / 62)  // NAME 2: what it does
	void Remove_All();						// 0x455C80 (no caller)  // NAME 5 thunk confirmed; was Clear
	void Process();							// 0x455CC0 (every node's Process; no caller)  // NAME 2: what it does

	static PxProcessList *Get_Instance();				// 0x455CF0 (the stack's top)  // NAME 5 thunk probable; was Get_Current
	static void Push(PxProcessList *list);			// 0x455D10 (SpaceClientClass::Init / Shutdown / Do_Frame)  // NAME 3 agree qwen+sonnet [list]; was process: what it does
	static void Pop();									// 0x455F60 (as above, at their ends)  // NAME 2: what it does

	PxProcessNode Root;						// +0x00 (the client's name, the FAIL_IF 'Root.Next != &Root')
};

#endif
