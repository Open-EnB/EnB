// Earth & Beyond client (reconstruction): the signals: SignalBaseClass and its member callbacks, SignalList (callbacks
// by event type) and SignalMap (callbacks by sender), complete: every field and every virtual slot (the code is
// unknown_signalbase.cpp 0x4F7930-0x4F7EF0, signal_list.cpp 0x4F7EF0-0x4F9350, signal_map.cpp 0x4F9350-0x4F9BF0, all
// exact). PLACEMENT: provisional (D137): moved to app/shared by link order (0x4F7930-0x4F9BF0 between shipcust_desc.cpp and split_string.cpp); no __FILE__ names the header.
#ifndef UNKNOWN_SIGNALBASE_H  // NAME 1 [unknown_signalbase.h]: neutral header name (D10)
#define UNKNOWN_SIGNALBASE_H

#include <typeinfo.h>
#include <hash_map.h>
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
	class CallbackClass	// NAME 1: neutral (D10)
	{
	public:
		virtual ~CallbackClass() {}
		virtual const type_info &Get_Subject_Type() const = 0;		// +0x04 (typeid(GadgetClass): 0x560270, 0x5AF810)  // NAME 5 thunk confirmed; was Sender_Type
		virtual const type_info &Event_Type() const = 0;		// +0x08 (typeid(FlashingGadgetEvent): 0x53D130, shared)  // NAME 1: what it returns
		virtual const type_info &Get_Type() const = 0;			// +0x0C (typeid(this): 0x560290, 0x5AF830)  // NAME 5 thunk confirmed; was Type
		virtual bool Is_Equal(const CallbackClass &that) const = 0;	// +0x10 (0x5602B0, 0x5AF850)  // NAME 1: what it does
		virtual void Execute(void *sender, void *event) = 0;		// +0x14 (0x560330, 0x5AF8D0: the handler gets (event, sender))  // NAME 5 thunk confirmed [sender 2, event 2] ; was Call
	};

	// The callbacks of one event (FlashingGadgetEvent's: vtable 0xAEF788, the deleting destructor 0x551F40, Event_Type
	// 0x53D130, Is_Equal 0x551F00, the rest pure). Its constructor stays out of line, 0x551EE0, where a window's
	// destructor takes its callback off through SignalMap::Remove (ui_avatar_cust.cpp's 0x54BAB0 and two more)
	template <class EVENT>
	class EventCallbackClass : public CallbackClass	// NAME 1: neutral (D10)
	{
	public:
		virtual const type_info &Event_Type() const { return(typeid(EVENT)); }
		virtual bool Is_Equal(const CallbackClass &that) const { return(Get_Type() == that.Get_Type()); }  // NAME 2 builder [that 2]
	};
	// An object and a member function (0x10 bytes: the function pointer is 8, the windows have two bases)
	template <class SENDER, class OBJECT, class FUNC, class EVENT>
	class MemberCallback : public EventCallbackClass<EVENT>	// NAME 5: the client's RTTI
	{
	public:
		MemberCallback(OBJECT *object, FUNC function);	// NAME 5: the class, in the client RTTI [object 2, function 2]
		virtual const type_info &Get_Subject_Type() const { return(typeid(SENDER)); }			// NAME 5 thunk confirmed; was Sender_Type
		// (no Event_Type of its own: sclient's object holds one, EventCallbackClass's 0x759420)
		virtual const type_info &Get_Type() const { return(typeid(this)); }					// NAME 5 thunk confirmed; was Type
		virtual bool Is_Equal(const CallbackClass &that) const;	// NAME 2 [that 1]: the base's slot name, what it does
		bool Is_Same(OBJECT *object, FUNC function) const;		// NAME 1 [object 1, function 1]: what it does
		virtual void Execute(void *sender, void *event);	// NAME 5 thunk confirmed [sender 2, event 2]; was Call

		OBJECT *Object;									// +0x04  // NAME 1: what it holds
		FUNC Function;									// +0x08  // NAME 1: what it holds
	};

	typedef std::list<CallbackClass *> CallbackList;			// NAME 1: neutral (D10)
	typedef std::vector<CallbackList::iterator *> IteratorVector;	// NAME 1: neutral (D10)
	typedef std::hash_map<unsigned int, CallbackList> SignalHashMap;	// NAME 1: neutral (D10); the client's hashtable<pair<const unsigned int, list<CallbackClass *> >, ...>::find_or_insert 0x4F8F00

	protected: SignalBaseClass(); public:									// 0x4F7930  // NAME 5 thunk confirmed: protected (IAE), 8 of 800 non-virtual ctor / dtor slots, chance 1.1e-10
	protected: ~SignalBaseClass(); public:									// 0x4F7960  // NAME 5 thunk confirmed: protected (IAE), 8 of 800 non-virtual ctor / dtor slots, chance 1.1e-10

protected:
	void Delete_All(CallbackList &list);					// 0x4F79A0: deletes a list's callbacks and empties it (the destructors)  // NAME 1: what it does
	void Emit_To(CallbackList &list, void *sender, const void *event, const type_info &sender_type, const type_info &event_type);	// 0x4F7A60  // NAME 1: what it does
	bool Remove_From(CallbackList &list, const CallbackClass &callback);	// 0x4F7B80: deletes the first callback equal to this one  // NAME 1: what it does

	// An iterator an Emit in progress holds no longer points at a callback: it is set NULL and that Emit stops
	// (inline in 0x4F79A0, 0x4F8650, 0x4F98D0)
	void Invalidate(CallbackList::iterator position)			// NAME 1: what it does
	{
		for (IteratorVector::iterator active = ActiveIterators.begin(); active != ActiveIterators.end(); ++active) {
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
		CallbackList::iterator *active = ActiveIterators.back();
		ActiveIterators.pop_back();
		return(active != NULL);
	}

	IteratorVector ActiveIterators;						// +0x00 (0x10 bytes): the iterators of the Emits in progress, innermost last  // NAME 1: what it holds
};

template <class SENDER, class OBJECT, class FUNC, class EVENT> SignalBaseClass::MemberCallback<SENDER, OBJECT, FUNC, EVENT>::MemberCallback(OBJECT *object, FUNC function) : Object(object), Function(function) {}	// NAME 5: the class [object 2, function 2]
template <class SENDER, class OBJECT, class FUNC, class EVENT> bool SignalBaseClass::MemberCallback<SENDER, OBJECT, FUNC, EVENT>::Is_Equal(const CallbackClass &that) const	// NAME 2 [that 1]: as declared above
{
	if (!(Get_Type() == that.Get_Type())) {
		return(false);
	}
	const MemberCallback &other = (const MemberCallback &)that;
	return(Is_Same(other.Object, other.Function));	// (the other's members in registers: through a call)
}



template <class SENDER, class OBJECT, class FUNC, class EVENT> bool SignalBaseClass::MemberCallback<SENDER, OBJECT, FUNC, EVENT>::Is_Same(OBJECT *object, FUNC function) const { return(Object == object && Function == function); }	// NAME 1 [object 1, function 1]: what it does
template <class SENDER, class OBJECT, class FUNC, class EVENT> void SignalBaseClass::MemberCallback<SENDER, OBJECT, FUNC, EVENT>::Execute(void *sender, void *event) { (Object->*Function)((EVENT *)event, (SENDER *)sender); }	// NAME 5 thunk confirmed [sender 2, event 2]; was Call

// The callbacks by the event's type (a function-local static 0xBE57F0 in 0x4F7F60; 0x28 bytes)
class SignalList : public SignalBaseClass  // NAME 5: the client's profile strings 'SignalList::Add' / 'SignalList::remove' / 'SignalList::emit'; the base by its constructor's call of 0x4F7930
{
public:
	SignalList();														// 0x4F8000
	~SignalList();														// 0x4F81E0

	void Add(CallbackClass *callback);										// 0x4F84C0: the client's 'SignalList::Add'
	bool remove(const CallbackClass &callback);								// 0x4F8650: the client's 'SignalList::remove'
	void emit(void *sender, const void *event, const type_info &sender_type, const type_info &event_type);	// 0x4F8820: the client's 'SignalList::emit'

	SignalHashMap Map;													// +0x10 (0x18 bytes), by the address of the event's type_info  // NAME 1: what it holds
};

template <class T> T &Signal_Singleton();	// NAME 2 builder: declaration only in header so callers call out of line (0x4F7EF0 / 0x4F7F60)
#define Unknown_4F7F60 Signal_Singleton<SignalList>	// 0x4F7F60: the function-local static 0xBE57F0  // NAME 1: neutral (D10)

// The callbacks by the sender: the signal map the events are emitted on (0x28 bytes: GClass's +0x10..+0x38; the
// function-local static 0xBE57C0 in 0x4F7EF0)
class SignalMap : public SignalBaseClass  // NAME 5: the client's profile strings 'SignalMap::connect' / 'SignalMap::disconnect' / 'SignalMap::emit'; the base by its constructor's call of 0x4F7930
{
public:
	SignalMap();														// 0x4F9350
	~SignalMap();														// 0x4F9530

	void connect(void *sender, SignalBaseClass::CallbackClass *callback);			// 0x4F9740: the client's 'SignalMap::connect'
	bool disconnect(void *sender, const SignalBaseClass::CallbackClass &callback);		// 0x4F98D0: the client's 'SignalMap::disconnect'
	void emit(unsigned int sender, const void *event, const type_info &sender_type, const type_info &event_type);	// 0x4F9AD0: the client's 'SignalMap::emit'

	template <class SENDER, class OBJECT, class EVENT>
	void connect(SENDER *sender, OBJECT *object, void (OBJECT::*function)(EVENT *, SENDER *))
	{
		connect((void *)sender, new SignalBaseClass::MemberCallback<SENDER, OBJECT, void (OBJECT::*)(EVENT *, SENDER *), EVENT>(object, function));
	}

	template <class SENDER, class OBJECT, class EVENT>
	void disconnect(SENDER *sender, OBJECT *object, void (OBJECT::*function)(EVENT *, SENDER *), const EVENT &event)
	{
		disconnect((void *)sender, SignalBaseClass::MemberCallback<SENDER, OBJECT, void (OBJECT::*)(EVENT *, SENDER *), EVENT>(object, function));
	}

	template <class S, class E> void emit(S *sender, const E &event) { emit((unsigned int)sender, &event, typeid(S), typeid(E)); }	// NAME 2: the typed form Save's call expands to

	template <class SENDER, class OBJECT, class EVENT>
	void Add(SENDER *sender, OBJECT *object, void (OBJECT::*function)(EVENT *, SENDER *))
	{
		Add(sender, new SignalBaseClass::MemberCallback<SENDER, OBJECT, void (OBJECT::*)(EVENT *, SENDER *), EVENT>(object, function));
	}

	template <class SENDER, class OBJECT, class EVENT>
	void Add(SENDER *sender, OBJECT *object, void (OBJECT::*function)(EVENT *, SENDER *), const EVENT &event)	// (radar_data.cpp's 0x7BB1D0: the unused event is built)
	{
		connect((void *)sender, new SignalBaseClass::MemberCallback<SENDER, OBJECT, void (OBJECT::*)(EVENT *, SENDER *), EVENT>(object, function));
	}

	template <class SENDER, class OBJECT, class EVENT>
	void Remove(SENDER *sender, OBJECT *object, void (OBJECT::*function)(EVENT *, SENDER *), const EVENT &event)
	{
		SignalBaseClass::MemberCallback<SENDER, OBJECT, void (OBJECT::*)(EVENT *, SENDER *), EVENT> callback(object, function);	// NAME 1 [callback 1]: what it is; a named callback: tooltip.cpp's Set_Current_Gadget 0x6AB930 calls its constructor 0x6AC050 out of line and passes it by lea
		Remove(sender, callback);
	}

	void Add(void *sender, SignalBaseClass::CallbackClass *callback) { connect(sender, callback); }
	void Remove(void *sender, const SignalBaseClass::CallbackClass &callback) { disconnect(sender, callback); }

	SignalHashMap Map;													// +0x10 (0x18 bytes: GClass's +0x20..+0x38), by the sender  // NAME 1: what it holds
};

#define Unknown_4F7EF0 Signal_Singleton<SignalMap>	// 0x4F7EF0: the function-local static 0xBE57C0  // NAME 1: neutral (D10)

#endif
