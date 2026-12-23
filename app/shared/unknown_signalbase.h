// Earth & Beyond client (reconstruction): the signals: SignalBaseClass and its member callbacks, SignalList (callbacks
// by event type) and SignalMap (callbacks by sender), complete: every field and every virtual slot (the code is
// unknown_signalbase.cpp 0x4F7930-0x4F7EF0, unknown_4f7ef0.cpp 0x4F7EF0-0x4F8000, signal_list.cpp 0x4F8000-0x4F9350, signal_map.cpp 0x4F9350-0x4F9BF0, all
// exact). PLACEMENT: provisional (D137): moved to app/shared by link order (0x4F7930-0x4F9BF0 between shipcust_desc.cpp and split_string.cpp); no __FILE__ names the header.
#ifndef UNKNOWN_SIGNALBASE_H  // NAME 1 [unknown_signalbase.h]: neutral header name (D10)
#define UNKNOWN_SIGNALBASE_H

#include <typeinfo.h>
#include <string>	// std::string with its streams (hash_map.h brings only <xstring>): ctype<unsigned short>::id's initialiser, which the client's objects including this header have
#include <hash_map.h>
#include <list>
#include <vector>

#include "signal_base.h"

// The callbacks by the event's type (a function-local static 0xBE57F0 in 0x4F7F60; 0x28 bytes)
class SignalList : public SignalBaseClass  // NAME 5: the client's profile strings 'SignalList::Add' / 'SignalList::remove' / 'SignalList::emit'; the base by its constructor's call of 0x4F7930
{
public:
	SignalList();														// 0x4F8000
	~SignalList();														// 0x4F81E0

	void Add(SignalBaseClass::Callback *callback);										// 0x4F84C0: the client's 'SignalList::Add'  // NAME 2 builder [callback 2]
	bool remove(const SignalBaseClass::Callback &callback);								// 0x4F8650: the client's 'SignalList::remove'  // NAME 5 string [callback 2]
	void emit(void *sender, const void *event, const type_info &sender_type, const type_info &event_type);	// 0x4F8820: the client's 'SignalList::emit'

	typedef std::hash_map<unsigned int, CallbackList> SignalHashMap;	// NAME 1: neutral (D10); the client's hashtable<pair<const unsigned int, list<SignalBaseClass::Callback *> >, ...>::find_or_insert 0x4F8F00
	SignalHashMap Map;													// +0x10 (0x18 bytes), by the address of the event's type_info  // NAME 1: what it holds
};

SignalList &Get_Signal_List_Instance();	// NAME 2 builder; was Unknown_4F7F60: order-fit (D319); 0x4F7F60, the one SignalList (its function-local static 0xBE57F0); unknown_4f7ef0.cpp


// The callbacks by the sender: the signal map the events are emitted on (0x28 bytes: GClass's +0x10..+0x38; the
// function-local static 0xBE57C0 in 0x4F7EF0)
class SignalMap : public SignalBaseClass  // NAME 5: the client's profile strings 'SignalMap::connect' / 'SignalMap::disconnect' / 'SignalMap::emit'; the base by its constructor's call of 0x4F7930
{
public:
	SignalMap();														// 0x4F9350
	~SignalMap();														// 0x4F9530

	void connect(void *sender, SignalBaseClass::Callback *callback);			// 0x4F9740: the client's 'SignalMap::connect'  // NAME 5 string [sender 2, callback 2]
	bool disconnect(void *sender, const SignalBaseClass::Callback &callback);		// 0x4F98D0: the client's 'SignalMap::disconnect'  // NAME 5 string [sender 2, callback 2]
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

	void Add(void *sender, SignalBaseClass::Callback *callback) { connect(sender, callback); }  // NAME 2 builder [sender 2, callback 2]
	void Remove(void *sender, const SignalBaseClass::Callback &callback) { disconnect(sender, callback); }  // NAME 2 builder [sender 2, callback 2]

	typedef std::hash_map<unsigned int, CallbackList> SignalHashMap;	// NAME 1: neutral (D10); the client's hashtable<pair<const unsigned int, list<SignalBaseClass::Callback *> >, ...>::find_or_insert 0x4F8F00
	SignalHashMap Map;													// +0x10 (0x18 bytes: GClass's +0x20..+0x38), by the sender  // NAME 1: what it holds
};

SignalMap &Get_Signal_Map_Instance();	// NAME 2 builder; was Unknown_4F7EF0: order-fit (D319); 0x4F7EF0, the one SignalMap (its function-local static 0xBE57C0); unknown_4f7ef0.cpp

#endif
