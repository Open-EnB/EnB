// Earth & Beyond client (reconstruction): app\shared\safe_ptr.h. Notes at the end of the file.
#ifndef SAFE_PTR_H
#define SAFE_PTR_H

#ifndef NULL
#define NULL 0
#endif

class SafePtrTargetClass;

/*
**	A pointer that unlinks itself when its target is destroyed: every pointer to a target sits in the
**	target's list (m_next, and m_prev pointing at the slot that points to it).
*/
class SafePtrBase  // NAME 5 thunk probable; was SafePtrBaseClass: 2 of 3 slots land, chance 8.2e-5 (FS 2026-12-04)
{
public:
	protected: SafePtrBase(void); public:  // NAME 5 thunk probable
	protected: ~SafePtrBase(void); public:  // NAME 5 thunk probable

	void Set(SafePtrTargetClass *target); // NAME 3 agree qwen+sonnet: 0x4F5ED0 unlinks the old target, links the new one
	SafePtrTargetClass *Get(void) const { return(m_target); } // NAME 1

protected:
	SafePtrBase *m_next; // NAME 3 agree qwen+sonnet: beside the client's m_prev
	SafePtrBase **m_prev;  // NAME 2 builder
	SafePtrTargetClass *m_target; // NAME 1
};

/*
**	The pointed-to object: its destructor (0x4F5E10, table 0xAEC890: the destructor only) clears every
**	pointer still linked to it.
*/
class SafePtrTargetClass // NAME 3 agree qwen+sonnet: vtable 0xAEC890, the head of the pointers' list at +4
{
public:
	SafePtrTargetClass(void) : m_head(NULL) {}
	virtual ~SafePtrTargetClass(void);

private:
	friend class SafePtrBase;
	SafePtrBase *m_head;  // NAME 2 builder
};

#endif

/*
**	Reconstruction notes
**
**	Layout from 0x4F5ED0: the pointer is { m_next +0, m_prev +4, m_target +8 } (0xC bytes), the
**	target { vtable +0, m_head +4 }. No caller outside safe_ptr.cpp calls these out of line, and no
**	constructor in the client stores the table 0xAEC890: the class is unused or inlined everywhere.
*/
