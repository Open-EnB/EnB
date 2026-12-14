// Earth & Beyond client (reconstruction): the iterators of the walks in progress over lists whose elements may go away
// meanwhile. One template, for callback_manager.cpp, event.cpp and attrib_dir.cpp (one per list there): callback_manager.obj emits its members Pop 0x49CBE0 and Erasing 0x49CC60 among the std
// instances behind the file's last function, and event.obj's static (0xBE5610) is the same class over its own list.
// The walks over the vector are while loops: as for loops VC6 inlines Erasing less in 0x4D5000 and Invalidate less in
// 0x4D6620 than the client (HL1, 2026-10-29); the other two files match both ways.
// PLACEMENT: provisional (D137): no string names the file; a client header name would place the template.
#ifndef ACTIVE_ITERATORS_H	// NAME 1 [active_iterators]: provisional, what it holds (D137)
#define ACTIVE_ITERATORS_H

#include <vector>

template <class LIST> class ActiveIteratorsClass	// NAME 1: neutral (D10)
{
public:
	typedef LIST::iterator Iterator;	// the members below are defined outside the class: VC6 does not match LIST::iterator in their parameters (C2244)  // NAME 2 builder

	// A walk starts a step: its iterator goes on top	(inlined at every use; the vector's insert is its call)
	void Push(Iterator *position);	// NAME 2 builder [position 2]

	// Takes the innermost walk's iterator off; false when it was invalidated meanwhile (the managers' 0x49CBE0)
	bool Pop();	// NAME 3 agree qwen+sonnet: what it does

	// An element is erased: every iterator on it steps to the next (the managers' 0x49CC60)
	void Erasing(const Iterator &position);	// NAME 1 neutral [position 2]: what it does

	// A list is destroyed: every iterator at its end is set NULL, so its walk stops (inline in 0x49BA30)
	void Invalidate(const Iterator &end);	// NAME 3 agree qwen+sonnet [end 2]: what it does

	// The walked list itself goes: every walk stops (0x4D9CA0)
	void Invalidate();	// NAME 2: what it does

	std::vector<LIST::iterator *> Iterators;	// +0x00 (0x10 bytes)  // NAME 3 agree qwen+sonnet: what it holds
};

// Defined behind the class, not in it: the client emits Pop, Erasing and Invalidate with the out-of-class template
// members, behind the in-class ones (0x49CBE0 and 0x49CC60 behind std::list's and vector's, 0x4D9C50 and 0x4D9CA0
// between the hashtables' resize 0x4D9A70 and erase 0x4D9CD0)
template <class LIST> void ActiveIteratorsClass<LIST>::Push(Iterator *position)  // NAME 2 builder [position 2]
{
	Iterators.push_back(position);
}

template <class LIST> bool ActiveIteratorsClass<LIST>::Pop()  // NAME 3 agree qwen+sonnet
{
	if (Iterators.empty()) {
		return(false);
	}
	LIST::iterator *active = Iterators.back();  // NAME 2 builder
	Iterators.pop_back();
	return(active != NULL);
}

template <class LIST> void ActiveIteratorsClass<LIST>::Erasing(const Iterator &position)  // NAME 1 neutral [position 2]
{
	std::vector<LIST::iterator *>::iterator active = Iterators.begin();	// NAME 2 builder
	while (active != Iterators.end()) {
		if (*active != NULL && **active == position) {
			++(**active);
		}
		++active;
	}
}

template <class LIST> void ActiveIteratorsClass<LIST>::Invalidate(const Iterator &end)  // NAME 3 agree qwen+sonnet [end 2]
{
	std::vector<LIST::iterator *>::iterator active = Iterators.begin();	// NAME 2 builder
	while (active != Iterators.end()) {
		if (*active != NULL && **active == end) {
			*active = NULL;
		}
		++active;
	}
}

template <class LIST> void ActiveIteratorsClass<LIST>::Invalidate()  // NAME 2 builder
{
	std::vector<LIST::iterator *>::iterator active = Iterators.begin();	// NAME 2 builder
	while (active != Iterators.end()) {
		if (*active != NULL) {
			*active = NULL;
		}
		++active;
	}
}

#endif // ACTIVE_ITERATORS_H
