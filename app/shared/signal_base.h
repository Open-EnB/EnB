// Earth & Beyond client (reconstruction): SignalBaseClass and its member callbacks, what SignalList and SignalMap
// (unknown_signalbase.h) share. A header of its own: the client's object of SignalBaseClass's code
// (0x4F7930-0x4F7EF0) has no <string> guard (the CRT table has no entry between shipcust_desc.obj's 0x4F7900 and
// 0x4F7FD0), so its source does not include <hash_map.h>. PLACEMENT: provisional (D137): no __FILE__ names the header.
#ifndef SIGNAL_BASE_H  // NAME 2 builder [signal_base.h]: the header of SignalBaseClass (interim, D137)
#define SIGNAL_BASE_H

#include <typeinfo.h>
#include <list>
#include <vector>

// The client's RTTI names the callbacks SignalBaseClass::MemberCallback<SENDER, OBJECT, FUNC, EVENT> (type names
// '.PBV?$MemberCallback@...@SignalBaseClass@@': typeid(this) in a const member, 0xB7C068, 0xB817B0, about 20 more)
// As the base that holds the Emits' iterators (0x10 bytes, no virtuals; SignalList's and SignalMap's constructors
// call its constructor 0x4F7930) the name is a guess: the RTTI only names it as MemberCallback's scope.
class SignalBaseClass	// NAME 2 builder: the client's RTTI (the scope of MemberCallback)
{
public:
	// The callbacks' base (vtable 0xAEDB58: the deleting destructor 0x51E220, five pure slots)
	class Callback	// NAME 5 thunk confirmed; was CallbackClass: 7 of 63 slots, chance 2e-15 (the client has no RTTI string of it)
	{
	public:
		virtual ~Callback() {}	// NAME 5 thunk confirmed: the class's
		virtual const type_info &Get_Subject_Type() const = 0;		// +0x04 (typeid(GadgetClass): 0x560270, 0x5AF810)  // NAME 5 thunk confirmed; was Sender_Type
		virtual const type_info &Get_Event_Type() const = 0;		// +0x08 (typeid(FlashingGadgetEvent): 0x53D130, shared)  // NAME 5 thunk confirmed; was Event_Type: 13 of 13 CallbackImpl slots
		virtual const type_info &Get_Type() const = 0;			// +0x0C (typeid(this): 0x560290, 0x5AF830)  // NAME 5 thunk confirmed; was Type
		virtual bool Is_Equal(const Callback &that) const = 0;	// +0x10 (0x5602B0, 0x5AF850)  // NAME 2 builder [that 2]: what it does
		virtual void Execute(void *sender, void *event) = 0;		// +0x14 (0x560330, 0x5AF8D0: the handler gets (event, sender))  // NAME 5 thunk confirmed [sender 2, event 2] ; was Call
	};

	// The callbacks of one event (FlashingGadgetEvent's: vtable 0xAEF788, the deleting destructor 0x551F40, Get_Event_Type
	// 0x53D130, Is_Equal 0x551F00, the rest pure). Its constructor stays out of line, 0x551EE0, where a window's
	// destructor takes its callback off through SignalMap::Remove (ui_avatar_cust.cpp's 0x54BAB0 and two more)
	template <class EVENT>
	class CallbackImpl : public Callback  // NAME 5 thunk A: binary.md 5.11
	{
	public:
		virtual const type_info &Get_Event_Type() const { return(typeid(EVENT)); }	// NAME 5 thunk confirmed; was Event_Type
		virtual bool Is_Equal(const Callback &that) const { return(Get_Type() == that.Get_Type()); }  // NAME 2 builder [that 2]
	};
	// An object and a member function (0x10 bytes: the function pointer is 8, the windows have two bases)
	template <class SENDER, class OBJECT, class FUNC, class EVENT>
	class MemberCallback : public CallbackImpl<EVENT>	// NAME 5: the client's RTTI
	{
	public:
		MemberCallback(OBJECT *object, FUNC function);	// NAME 5 rtti [object 2, function 2]: the class, in the client RTTI
		virtual const type_info &Get_Subject_Type() const { return(typeid(SENDER)); }			// NAME 5 thunk confirmed; was Sender_Type
		// (no Get_Event_Type of its own: sclient's object holds one, CallbackImpl's 0x759420)
		virtual const type_info &Get_Type() const { return(typeid(this)); }					// NAME 5 thunk confirmed; was Type
		virtual bool Is_Equal(const Callback &that) const;	// NAME 2 [that 1]: the base's slot name, what it does
		bool Is_Same(OBJECT *object, FUNC function) const;		// NAME 1 [object 1, function 1]: what it does
		virtual void Execute(void *sender, void *event);	// NAME 5 thunk confirmed [sender 2, event 2]; was Call

		OBJECT *Object;									// +0x04  // NAME 1: what it holds
		FUNC Function;									// +0x08  // NAME 1: what it holds
	};

	typedef std::list<Callback *> CallbackList;			// NAME 1: neutral (D10)
	typedef std::vector<CallbackList::iterator *> IteratorVector;	// NAME 1: neutral (D10)

	protected: SignalBaseClass(); public:									// 0x4F7930  // NAME 5 thunk confirmed: protected (IAE), 8 of 800 non-virtual ctor / dtor slots, chance 1.1e-10
	protected: ~SignalBaseClass(); public:									// 0x4F7960  // NAME 5 thunk confirmed: protected (IAE), 8 of 800 non-virtual ctor / dtor slots, chance 1.1e-10

protected:
	void Delete_All(CallbackList &list);					// 0x4F79A0: deletes a list's callbacks and empties it (the destructors)  // NAME 2 builder [list 2]: what it does
	void Emit_To(CallbackList &list, void *sender, const void *event, const type_info &sender_type, const type_info &event_type);	// 0x4F7A60  // NAME 2 builder [list 2, sender 2, event 2, sender_type 2, event_type 2]: what it does
	bool Remove_From(CallbackList &list, const Callback &callback);	// 0x4F7B80: deletes the first callback equal to this one  // NAME 2 builder [list 2, callback 2]: what it does

	// An iterator an Emit in progress holds no longer points at a callback: it is set NULL and that Emit stops
	// (inline in 0x4F79A0, 0x4F8650, 0x4F98D0)
	void Invalidate(CallbackList::iterator position)			// NAME 2 builder [position 2]: what it does
	{
		for (IteratorVector::iterator active = ActiveIterators.begin(); active != ActiveIterators.end(); ++active) {	// NAME 2 builder
			if (*active != NULL && **active == position) {
				*active = NULL;
			}
		}
	}

	// Takes the innermost Emit's iterator off; false when it was invalidated meanwhile (inline in 0x4F7A60)
	bool Pop_Iterator()									// NAME 1: what it does
	{
		if (ActiveIterators.empty()) {
			return(false);
		}
		CallbackList::iterator *active = ActiveIterators.back();	// NAME 2 builder
		ActiveIterators.pop_back();
		return(active != NULL);
	}

	IteratorVector ActiveIterators;						// +0x00 (0x10 bytes): the iterators of the Emits in progress, innermost last  // NAME 1: what it holds
};

template <class SENDER, class OBJECT, class FUNC, class EVENT> SignalBaseClass::MemberCallback<SENDER, OBJECT, FUNC, EVENT>::MemberCallback(OBJECT *object, FUNC function) : Object(object), Function(function) {}	// NAME 5: the class [object 2, function 2]  // NAME 5 rtti [object 2, function 2]: the class's name
template <class SENDER, class OBJECT, class FUNC, class EVENT> bool SignalBaseClass::MemberCallback<SENDER, OBJECT, FUNC, EVENT>::Is_Equal(const Callback &that) const	// NAME 2 [that 1]: as declared above
{
	if (!(Get_Type() == that.Get_Type())) {
		return(false);
	}
	const MemberCallback &other = (const MemberCallback &)that;	// NAME 2 builder
	return(Is_Same(other.Object, other.Function));	// (the other's members in registers: through a call)
}



template <class SENDER, class OBJECT, class FUNC, class EVENT> bool SignalBaseClass::MemberCallback<SENDER, OBJECT, FUNC, EVENT>::Is_Same(OBJECT *object, FUNC function) const { return(Object == object && Function == function); }	// NAME 1 [object 1, function 1]: what it does
template <class SENDER, class OBJECT, class FUNC, class EVENT> void SignalBaseClass::MemberCallback<SENDER, OBJECT, FUNC, EVENT>::Execute(void *sender, void *event) { (Object->*Function)((EVENT *)event, (SENDER *)sender); }	// NAME 5 thunk confirmed [sender 2, event 2]; was Call

#endif
