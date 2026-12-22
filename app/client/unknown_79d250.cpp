// Earth & Beyond client (reconstruction): app\client\unknown_79d250.cpp, PROVISIONAL file name (D137). Notes at the end of the file.
#include "co_data.h"
#include "client.h"
#include "radar_data.h"
#include "gutter_data.h"
#include "starmap_data.h"
#include "navigation_data.h"
#include "emote_data.h"

#include "..\shared\g_assert.h"

template<>
DataBinderClass<const ClientObjectClass *> &DataBinderClass<const ClientObjectClass *>::Instance()  // NAME 2 builder
{
	static DataBinderClass<const ClientObjectClass *> binder;  // NAME 2 builder
	return(binder);
}

// 0x79D390 inlines all five wrappers. On a hit they return true even for null data
// (0x79D7DF -> 0x79D7EC). Only a miss returns false (0x79D7F3). The braced assignments
// keep the client's Has calls at 0x79D550 and 0x79D5CC. A direct return inlines both.
void ClientObjectDataClass::Remove_All(ClientObjectClass *co)
{
	Remove_Radar_Data(co);
	Remove_Gutter_Data(co);
	Remove_Starmap_Data(co);
	Remove_Navigation_Data(co);
	Remove_Emote_Data(co);
}

RadarDataClass *Get_Radar_Data(ClientObjectClass *co, bool create)
{
	return(ClientObjectDataAccessClass<RadarDataClass>::Get(co, create));
}

bool Remove_Radar_Data(ClientObjectClass *co)
{
	bool removed;  // NAME 2 builder
	if (ClientObjectDataAccessClass<RadarDataClass>::Remove(co)) {
		removed = true;
	} else {
		removed = false;
	}
	return(removed);
}

GutterDataClass *Get_Gutter_Data(ClientObjectClass *co, bool create)
{
	return(ClientObjectDataAccessClass<GutterDataClass>::Get(co, create));
}

bool Remove_Gutter_Data(ClientObjectClass *co)
{
	bool removed;  // NAME 2 builder
	if (ClientObjectDataAccessClass<GutterDataClass>::Remove(co)) {
		removed = true;
	} else {
		removed = false;
	}
	return(removed);
}

StarmapDataClass *Get_Starmap_Data(ClientObjectClass *co, bool create)
{
	return(ClientObjectDataAccessClass<StarmapDataClass>::Get(co, create));
}

bool Remove_Starmap_Data(ClientObjectClass *co)
{
	bool removed;  // NAME 2 builder
	if (ClientObjectDataAccessClass<StarmapDataClass>::Remove(co)) {
		removed = true;
	} else {
		removed = false;
	}
	return(removed);
}

NavigationDataClass *Get_Navigation_Data(ClientObjectClass *co, bool create)
{
	return(ClientObjectDataAccessClass<NavigationDataClass>::Get(co, create));
}

bool Remove_Navigation_Data(ClientObjectClass *co)
{
	bool removed;  // NAME 2 builder
	if (ClientObjectDataAccessClass<NavigationDataClass>::Remove(co)) {
		removed = true;
	} else {
		removed = false;
	}
	return(removed);
}

EmoteDataClass *Get_Emote_Data(ClientObjectClass *co, bool create)
{
	return(ClientObjectDataAccessClass<EmoteDataClass>::Get(co, create));
}

bool Remove_Emote_Data(ClientObjectClass *co)
{
	bool removed;  // NAME 2 builder
	if (ClientObjectDataAccessClass<EmoteDataClass>::Remove(co)) {
		removed = true;
	} else {
		removed = false;
	}
	return(removed);
}

/*
**	Notes
**
**	Client 0x79D250-0x7A4770, an object of its own by the CRT initialiser table (SG, run 2026-11-18): the client object
**	data binders out of co_data.cpp (whose object, ClientObjectDataClass with its asserts, ends with <string>'s guard
**	0x79D220, entry 630): the binder's Instance 0x79D250, Remove_All 0x79D390, the per-type Get / Remove wrappers and
**	the data_binder.h / sgistl instances, with <string>'s guard 0x7A08F0 (entry 631) among them. co_data.cpp's notes
**	describe them. No assert or string names the file: PROVISIONAL (D137).
*/
