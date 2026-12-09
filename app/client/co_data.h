// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\co_data.h (name assumed from co_data.cpp)
**
**	Data objects attached to a client object (co.cpp's ClientObjectClass): the base class
**	(vtable 0xB056CC, 8 bytes: the object at +4, the client's FAIL_IF name 'ClientObject') and the
**	access to the objects of each data type through data_binder.h's registry, keyed by the client
**	object. The client binds five types: radar, gutter, starmap, navigation and emote data; the
**	object's destructor (co.cpp 0x6F2FE0) deletes all five through Remove_All 0x79D390.
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __CO_DATA_H  // NAME 2 d24 [co_data.h]: header name assumed from the client's co_data.cpp
#define __CO_DATA_H

#include "..\shared/data_binder.h"

class ClientObjectClass;
class ClientClass;

// The registry's key is the client object's address, a `const ClientObjectClass *`: the client's decorated names
// (the thunk order, binary.md 5.11) hold the value maps' pair as pair<const ClientObjectClass *const, T *>
// (??0?$pair@QBVClientObjectClass@@PAV<T>@@@std@@QAE@ABQBVClientObjectClass@@ABQAV<T>@@@Z in all five windows)




class ClientObjectDataClass  // NAME 3 agree qwen+sonnet: (2 d24) / by convention (D24) from the client's co_data.cpp
{
public:
	ClientObjectDataClass(ClientObjectClass *co);			// 0x79D0F0 (the assert names 'co')	// NAME 3 agree qwen+sonnet
	virtual ClientObjectClass *Peek_Client_Object() const { return(ClientObject); }	// +0x00 0x79D130 (the client's FAIL_IF 'object != Peek_Client_Object()', radar_data.cpp)  // NAME 5 thunk probable
	virtual ~ClientObjectDataClass();						// +0x04 0x79D150 (0x79D180): called, not inlined, by radar_icon_data.cpp's 0x7BC100

	ClientClass *Peek_Client() const;								// 0x79D1A0: the object's client (+0x7C)	// NAME 5 thunk probable; was Get_Client
	int Unknown_18();										// 0x79D1E0: the client's slot +0x18, else 0  // NAME 1: the client's slot

	static void Remove_All(ClientObjectClass *co);			// 0x79D390: deletes the five types' data of co  // NAME 2: what it does

protected:
	ClientObjectClass *ClientObject;						// +0x04 (the FAIL_IF's name)
};

// The data of type T bound to a client object, made on request (T's constructor takes the object)
template<class T>
class ClientObjectDataAccessClass  // NAME 3 agree qwen+sonnet: neutral (D10), the per-type access
{
public:
	// 0x79E300 (radar) and its four twins: the binder's Has, Get and Bind inline (Bind's Make_Value_Map too). The dead
	// Get_Game_ID read is not the client's: with the one in the binder's Bind it gives the client's inlining (the type map's
	// (n, hash, equal) constructor 0x79E6E0, the const_iterator conversions 0x7A0920 and the value map's constructor 0x7A2140
	// called); no form tried without them does (docs/attempts/0x79E300)
	static T *Get(ClientObjectClass *co, bool create);  // 0x79E300 (radar), 0x79E8B0 (gutter), 0x79EC90 (starmap), 0x79F070 (navigation), 0x79F450 (emote)  // NAME 2 builder [co 2 builder, create 2 builder]: what it does

	// Unbinds and deletes co's data; false when there's none. Inline in 0x79D700 (radar) ...; the binder's Has, Get
	// and Remove get fresh type objects (the client's one-byte temporaries, Has's in the dead argument's slot)
	static bool Remove(ClientObjectClass *co);  // NAME 3 agree qwen+sonnet [co 2 builder]: what it does
};

template<class T>
T *ClientObjectDataAccessClass<T>::Get(ClientObjectClass *co, bool create)  // NAME 2 builder [co 2 builder, create 2 builder]: what it does
{
	DataBinderClass<const ClientObjectClass *> &binder = DataBinderClass<const ClientObjectClass *>::Instance();  // NAME 2 builder
	if (binder.Has(co, DataBinderType<T>())) {
		return(binder.Get(co, DataBinderType<T>()));
	}
	co->Get_Game_ID();	// device (D302): dead-read x1, holds 0x79E300 0x79E8B0 0x79EC90 0x79F070 0x79F450 (without it: 194 rows of 233, four EH states of six)
	if (!create) {
		return(0);
	}
	T *data = new T(co);  // NAME 2 builder
	binder.Bind(co, data);
	return(data);
}

template<class T>
bool ClientObjectDataAccessClass<T>::Remove(ClientObjectClass *co)  // NAME 3 agree qwen+sonnet [co 2 builder]: what it does
{
	DataBinderClass<const ClientObjectClass *> &binder = DataBinderClass<const ClientObjectClass *>::Instance();  // NAME 2 builder
	if (binder.Has(co, DataBinderType<T>())) {
		T *data = binder.Get(co, DataBinderType<T>());  // NAME 2 builder
		binder.Remove(co, DataBinderType<T>());
		delete data;
		return(true);
	}
	return(false);
}

class RadarDataClass;
class GutterDataClass;
class StarmapDataClass;
class NavigationDataClass;
class EmoteDataClass;

RadarDataClass *Get_Radar_Data(ClientObjectClass *co, bool create);				// 0x79D6D0  // NAME 3 agree qwen+sonnet: what it does
bool Remove_Radar_Data(ClientObjectClass *co);										// 0x79D700  // NAME 2: what it does
GutterDataClass *Get_Gutter_Data(ClientObjectClass *co, bool create);				// 0x79D840  // NAME 3 agree qwen+sonnet: what it does
bool Remove_Gutter_Data(ClientObjectClass *co);									// 0x79D870  // NAME 2: what it does
StarmapDataClass *Get_Starmap_Data(ClientObjectClass *co, bool create);			// 0x79D9B0  // NAME 3 agree qwen+sonnet: what it does
bool Remove_Starmap_Data(ClientObjectClass *co);									// 0x79D9E0  // NAME 2: what it does
NavigationDataClass *Get_Navigation_Data(ClientObjectClass *co, bool create);		// 0x79DB20  // NAME 3 agree qwen+sonnet: what it does
bool Remove_Navigation_Data(ClientObjectClass *co);								// 0x79DB50  // NAME 2: what it does
EmoteDataClass *Get_Emote_Data(ClientObjectClass *co, bool create);				// 0x79DC90  // NAME 3 agree qwen+sonnet: what it does
bool Remove_Emote_Data(ClientObjectClass *co);										// 0x79DCC0  // NAME 2: what it does

#endif //__CO_DATA_H
