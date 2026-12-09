// Earth & Beyond client (reconstruction): app\client\co_subtype_base.cpp, a provisional name (D132, D10). Notes at the end of the file.
#include "co_subtypes.h"
#include "client.h"

#include "..\shared\observer.h"

// 0x70DBC0
ClientProximityObjectClass::ClientProximityObjectClass(ClientClass *client, int type, unsigned id) :
	ClientObjectClass(client, type, id)
{
}

// 0x70DC90
// 0x70E0C0 (scalar deleting 0x70E090)
ClientProximityObjectClass::~ClientProximityObjectClass()
{
}

// 0x70E150
void ClientProximityObjectClass::Unknown_20()
{
	Matrix3D &tm = Transforms[Frame_Toggle];
	tm = Unknown_4C();
	ClientObjectClass::Unknown_20();
}

// 0x70E1F0
unsigned ClientProximityObjectClass::Unknown_Dyn1C()
{
	return(Client->CurrentTime / 100);
}

// 0x70E220
int ClientProximityObjectClass::Get_Type()
{
	return(Type);
}

// 0x70E240
void ClientProximityObjectClass::Unknown_Dyn64()
{
	Unknown_Dyn68(Get_Position());
}

/*
** Notes
**
** The run 0x70DBC0-0x70E2D0 is type 24's base (ClientProximityObjectClass, co_subtypes.h): its constructor, the DynamicObjectClass and
** ClientObjectClass slots it overrides, the destructor (scalar deleting 0x70E090), the per-frame update 0x70E150 and
** the this-adjusting thunks 0x70E2A0-0x70E2D0. It has no assert or string naming its file; D132 gives it this file
** of its own because the client never inlines the base into type 24 (co_subtypes.cpp's 0x70E2E0, 0x70E380,
** 0x70E4E0 call it out of line), which a separate translation unit gives without a pragma. The name follows
** D122's co_subtypes.cpp (NAME 1, provisional) until an assert or string names the file.
**
** Type 24's base is also dynamic_obj.cpp's DynamicObjectClass (at +0x188, vtable 0xB020E4 in the base,
** 0xB021B0 in type 24): its slots return the object's position, velocity, radius, type and the client's time, and the
** transform of the other frame (0xBE350C toggles every frame; slot +0x20 0x70E150 writes this frame's copy). Two of its
** slots share ClientObjectClass's names because one function overrides both (0x70DD40 / 0x70DDE0 with the thunks
** 0x70E2C0 / 0x70E2D0).
*/
