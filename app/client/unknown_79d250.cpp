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

// the five removals are the functions below, inlined (each copies co once, as the client does); the dead
// Get_Game_ID read, not the client's, keeps Has, Get and Remove out of line here as the client has them (D130)
void ClientObjectDataClass::Remove_All(ClientObjectClass *co)
{
	Remove_Radar_Data(co);
	Remove_Gutter_Data(co);
	Remove_Starmap_Data(co);
	Remove_Navigation_Data(co);
	Remove_Emote_Data(co);
	co->Get_Game_ID();	// device (D302): dead-read, holds 0x79D390 0x7A0250 0x7A05A0 (budgetdev measure)
}

RadarDataClass *Get_Radar_Data(ClientObjectClass *co, bool create)
{
	return(ClientObjectDataAccessClass<RadarDataClass>::Get(co, create));
}

bool Remove_Radar_Data(ClientObjectClass *co)
{
	return(ClientObjectDataAccessClass<RadarDataClass>::Remove(co));
}

GutterDataClass *Get_Gutter_Data(ClientObjectClass *co, bool create)
{
	return(ClientObjectDataAccessClass<GutterDataClass>::Get(co, create));
}

bool Remove_Gutter_Data(ClientObjectClass *co)
{
	return(ClientObjectDataAccessClass<GutterDataClass>::Remove(co));
}

StarmapDataClass *Get_Starmap_Data(ClientObjectClass *co, bool create)
{
	return(ClientObjectDataAccessClass<StarmapDataClass>::Get(co, create));
}

bool Remove_Starmap_Data(ClientObjectClass *co)
{
	return(ClientObjectDataAccessClass<StarmapDataClass>::Remove(co));
}

NavigationDataClass *Get_Navigation_Data(ClientObjectClass *co, bool create)
{
	return(ClientObjectDataAccessClass<NavigationDataClass>::Get(co, create));
}

bool Remove_Navigation_Data(ClientObjectClass *co)
{
	return(ClientObjectDataAccessClass<NavigationDataClass>::Remove(co));
}

EmoteDataClass *Get_Emote_Data(ClientObjectClass *co, bool create)
{
	return(ClientObjectDataAccessClass<EmoteDataClass>::Get(co, create));
}

bool Remove_Emote_Data(ClientObjectClass *co)
{
	return(ClientObjectDataAccessClass<EmoteDataClass>::Remove(co));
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
