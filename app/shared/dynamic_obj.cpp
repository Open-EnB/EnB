// Earth & Beyond client (reconstruction): app\shared\dynamic_obj.cpp. Notes at the end of the file.
#define ENABLE_WWPROFILE
#include "dynamic_obj.h"
#include "px_wrapper.h"
#include "..\shared\g_assert.h"
#include "wwprofile.h"

// 0x44AC70
// NOT EXACT: shape (the client duplicates the epilogue into the allocation-failed path; attempts.py show 0x44AC70)
DynamicObjectClass::DynamicObjectClass() :
	Unknown04(0),
	ProximityObject(NULL)
{
	ProximityObject = new PxWrapper(this);
}

// 0x44ADA0
// (src's PxWrapper read through the inline accessor: the client loads it into edi after the new)
DynamicObjectClass::DynamicObjectClass(const DynamicObjectClass &src) :
	Unknown04(src.Unknown04),
	Unknown08(src.Unknown08),
	ProximityObject(NULL)
{
	ProximityObject = new PxWrapper(this, *src.Get_Proximity_Object());
}









































// 0x44AE70
DynamicObjectClass::~DynamicObjectClass()
{
	FAIL_IF(ProximityObject->Is_In_List()) {
		ProximityObject->Remove();
	}
	delete ProximityObject;
	ProximityObject = NULL;
}





// 0x44AEF0
void DynamicObjectClass::Unknown_Dyn68(Vector3 pos)
{
	G_ASSERT(0);
}




// 0x44AF20
void DynamicObjectClass::Unknown_Dyn6C(const Matrix3D &tm)
{
	G_ASSERT(0);
}

// 0x44AF50
void *DynamicObjectClass::Unknown_44AF50(int type, PxCallbackFunction callback, float radius)
{
	return(ProximityObject->Unknown_456F60(type, callback, radius));
}

// 0x44AF80
void *DynamicObjectClass::Set_Update_Function(int type, PxCallbackFunction callback, const Vector3 &extent) const
{
	return(ProximityObject->Unknown_457190(type, callback, extent));
}

// 0x44AFB0
bool DynamicObjectClass::Unknown_44AFB0(void *callback)
{
	return(ProximityObject->Unknown_4575E0(callback));
}

// 0x44AFD0
bool DynamicObjectClass::Unknown_44AFD0()
{
	return(ProximityObject->Unknown0D);
}

// 0x44AFF0
bool DynamicObjectClass::Unknown_44AFF0()
{
	return(ProximityObject->Unknown0C);
}

// 0x44B010
bool DynamicObjectClass::Unknown_44B010()
{
	return(ProximityObject->Unknown0E);
}

// 0x44B030
void DynamicObjectClass::Set_Avoidance(bool value)  // NAME 2 builder
{
	ProximityObject->Set_Avoidance(value);
}

// 0x44B050
void DynamicObjectClass::Set_Collision(bool value)  // NAME 5 thunk probable [value 1]
{
	ProximityObject->Unknown_456840(value);
}

// 0x44B070
void DynamicObjectClass::Unknown_44B070(bool value)
{
	ProximityObject->Unknown_4567D0(value);
}

// 0x44B090
void DynamicObjectClass::Update_Proximity()
{
	WWPROFILE("DynObj::Update_Proximity");
	float radius = Unknown04;
	ProximityObject->Update(Unknown_24(), radius);
}

// 0x44B150
void DynamicObjectClass::Update_Avoidance(const Vector3 &low, const Vector3 &high)
{
	WWPROFILE("DynObj::Update_Avoidance");
	ProximityObject->Update_Avoidance(low, high);
}

/*
** Notes
**
** dynamic_obj.cpp is client 0x44AC70-0x44B740, after fp_tt.cpp (its __FILE__ string precedes this file's) and before
** px.cpp (0x44B760 on; its FAIL_IF '!(low && high)' 0x44BA70, line 180, is px.cpp's although asserts.txt files it
** here). The class name DynamicObjectClass is the client's (its profile strings); the header name is provisional.
**
** The constructor allocates the object's PxWrapper (px_wrapper.cpp, not rebuilt; px_wrapper.h declares what this
** file calls), the copy constructor copies the source's, the destructor takes it off its list first (FAIL_IF line 70).
** Slots +0x68 / +0x6C must be overridden (G_ASSERT(0), lines 84 / 93); the non-virtual members forward to the
** PxWrapper. The inline slots follow in vtable order (0x44B1F0-0x44B740). The scalar deleting destructor 0x44AD10
** comes from the declaration.
*/
