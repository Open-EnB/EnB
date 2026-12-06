// Earth & Beyond client (reconstruction): the iterators of the walks in progress over lists whose elements may go away
// meanwhile. One template: callback_manager.obj emits its members Pop 0x49CBE0 and Erasing 0x49CC60 among the std
// instances behind the file's last function, and event.obj's static (0xBE5610) is the same class over its own list.
// File PROVISIONAL (D137: no string names it).
#ifndef ACTIVE_ITERATORS_H	// NAME 1 [active_iterators]: provisional, what it holds (D137)
#define ACTIVE_ITERATORS_H

#include <vector>

template <class LIST> class ActiveIteratorsClass	// NAME 1: neutral (D10)
{
public:
	// An element is erased: every iterator on it steps to the next (the managers' 0x49CC60)
	void Erasing(const LIST::iterator &position)	// NAME 1 neutral [position 2]: what it does
	{
		for (std::vector<LIST::iterator *>::iterator active = Iterators.begin(); active != Iterators.end(); ++active) {  // NAME 2 builder
			if (*active != NULL && **active == position) {
				++(**active);
			}
		}
	}

	// A list is destroyed: every iterator at its end is set NULL, so its walk stops (inline in 0x49BA30)
	void Invalidate(const LIST::iterator &end)	// NAME 3 agree qwen+sonnet [end 2]: what it does
	{
		for (std::vector<LIST::iterator *>::iterator active = Iterators.begin(); active != Iterators.end(); ++active) {  // NAME 2 builder
			if (*active != NULL && **active == end) {
				*active = NULL;
			}
		}
	}

	// A walk starts a step: its iterator goes on top	(inline; the vector's insert is its call, behind Pop and Erasing)
	void Push(LIST::iterator *position) { Iterators.push_back(position); }	// NAME 2 builder [position 2]

	// Takes the innermost walk's iterator off; false when it was invalidated meanwhile (the managers' 0x49CBE0)
	bool Pop()	// NAME 3 agree qwen+sonnet: what it does
	{
		if (Iterators.empty()) {
			return(false);
		}
		LIST::iterator *active = Iterators.back();  // NAME 2 builder
		Iterators.pop_back();
		return(active != NULL);
	}

	std::vector<LIST::iterator *> Iterators;	// +0x00 (0x10 bytes)  // NAME 3 agree qwen+sonnet: what it holds
};

#endif // ACTIVE_ITERATORS_H
