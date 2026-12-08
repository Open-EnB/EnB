// Earth & Beyond client (reconstruction): app\client\unknown_70e2e0.cpp, PROVISIONAL file name (D137). Notes at the end of the file.
#include "co_subtypes.h"
#include "client.h"
#include "rendobj.h"
#include "..\shared\heightfield.h"

// 0x70E2E0
ClientSurfaceObjectClass::ClientSurfaceObjectClass(ClientClass *client, int type, unsigned id) :  // NAME 2 builder
	ClientProximityObjectClass(client, type, id),
	Unknown220(false)
{
}

// 0x70E380 (scalar deleting 0x70E350)
ClientSurfaceObjectClass::~ClientSurfaceObjectClass()  // NAME 2 builder
{
}

// 0x70E3B0 (inlined into the next three)
void ClientSurfaceObjectClass::Update_Height_Above_Ground(const Vector3 &position)
{
	HeightMapClass *field = Client->HeightMap;
	float height = field->Get_Height(position);
	HeightAboveGround = position.Z - height;
}

// 0x70E3F0
void ClientSurfaceObjectClass::Unknown_Dyn68(Vector3 position)  // NAME 1 neutral
{
	DynamicObjectClass::Unknown_Dyn68(position);
	Update_Height_Above_Ground(position);
}

// 0x70E460
void ClientSurfaceObjectClass::Unknown_Dyn6C(const Matrix3D &tm)  // NAME 1 neutral
{
	DynamicObjectClass::Unknown_Dyn6C(tm);
	Update_Height_Above_Ground(tm.Get_Translation());
}

// 0x70E4E0
void ClientSurfaceObjectClass::Unknown_20()  // NAME 1 neutral
{
	ClientProximityObjectClass::Unknown_20();
	Update_Height_Above_Ground(Unknown_24());
}

// 0x70E530
void ClientSurfaceObjectClass::Unknown_3C()  // NAME 1 neutral
{
}

/*
** Notes
**
** Client 0x70E2E0-0x70E590, an object of its own by the CRT initialiser table (SG, run 2026-11-18): CREATE 4's
** type 24 (ClientSurfaceObjectClass, cpacket.cpp's switch), then <string>'s guarded initialiser 0x70E550 (entry 555)
** and the class's compiler-generated this-adjusting thunks 0x70E580 / 0x70E590; type 28 (from 0x70E5A0, its own
** guard 0x70F000, entry 556) stays in co_subtypes.cpp. No assert or string names the file: PROVISIONAL (D137).
*/
