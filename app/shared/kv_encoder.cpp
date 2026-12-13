// Earth & Beyond client (reconstruction): notes at the end of the file
#include "kv_encoder.h"
#include "vector3.h"
#include "matrix3d.h"

#include "observer.h"

// strconv_lib.cpp's conversions of the wwmath types are strconv_lib.h's; their pairs' type names




// (Vector3's Type_Name: strconv_lib.h, beside its converters)
inline const char *Type_Name(const Matrix3D &) { return "Matrix3D"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)

// accel.cpp's conversions (accel.h)
inline const char *Type_Name(const AccelClass &) { return "AccelClass"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)

// A pair's accessor over a member kept twice, one per frame (the frame toggle 0xBE350C)
template<class T> class KVPingPongAccessorClass : public KVAccessorClass<T>	// NAME 5 thunk probable; was KVFrameAccessorClass: 15 of its 18 slots land (??1 / ??_G / ??_E / Set / Clone / Get const)
{
public:
	KVPingPongAccessorClass(T &other, T &current);	// NAME 2 builder [other 2, current 2]: the other and the current frame's value
	KVPingPongAccessorClass(T *value0, T *value1) : Value0(value0), Value1(value1) {}  // NAME 5 thunk probable [value0 2, value1 2]: the class's name
	virtual const T &Get() const { return *(Frame_Toggle ? Value1 : Value0); }  // NAME 5 thunk confirmed: lands as const
	virtual void Set(const T &value) { *Value0 = *Value1 = value; }
	virtual KVAccessorClass<T> *Clone() const;	// NAME 2 builder: the base's slot

	T *Value0;	// +0x04  // NAME 2: what it holds
	T *Value1;	// +0x08  // NAME 2: what it holds
};

template<class T> KVPingPongAccessorClass<T>::KVPingPongAccessorClass(T &other, T &current) :	// NAME 2 builder [other 2, current 2]: as declared
	Value0(Frame_Toggle ? &other : &current),
	Value1(Frame_Toggle ? &current : &other)
{
}

template<class T> KVAccessorClass<T> *KVPingPongAccessorClass<T>::Clone() const	// NAME 2 builder: as declared
{
	return new KVPingPongAccessorClass<T>(Value0, Value1);
}

// the matrix elements' keys, 0xB737A4: by column (0x4B1D40, 0x4B2210)
static const char *MatrixElementKeys[12] = { "Xx", "Xy", "Xz", "Yx", "Yy", "Yz", "Zx", "Zy", "Zz", "Tx", "Ty", "Tz" };	// NAME 3 agree qwen+sonnet; was Matrix_Keys: what it holds

// @0x4B1790
KVEncoderClass::KVEncoderClass(KVListClass &list, int flags, const char *prefix) :	// a reference: retail's ??0KVEncoderClass@@QAE@AAVKVListClass@@HPBD@Z (thunk order, IM3 / N1)
	KVEncoderBaseClass(list, flags, prefix)
{
}


// @0x4B1820
void KVEncoderClass::Add_Child(int mask, const char *name, DeltaInterfaceClass *child)
{
	bool even;
	bool odd;
	Unknown_Test(mask, even, odd);
	if ((even || odd) && (child != NULL)) {
		Push_Prefix_String(name);
		Flags_Push();
		Flags_Set(Flags_Get() & mask);
		child->Add_Pairs(this);
		Flags_Pop();
		Prefix_Pop();
	}
}


// @0x4B18C0
void KVFilterEncoderClass::Add_Vector3(int mask, const char *name, Vector3 *value)
{
	Add_Pointer(mask, name, value);
}

// @0x4B18F0
void KVFilterEncoderClass::Add_Matrix3D(int mask, const char *name, Matrix3D *value)
{
	Add_Pointer(mask, name, value);
}

// @0x4B1920
void KVFilterEncoderClass::Add_Accel(int mask, const char *name, AccelClass *value)
{
	Add_Pointer(mask, name, value);
}

// @0x4B1950
void KVFilterEncoderClass::Add_Vector3_Frame(int mask, const char *name, Vector3 *value)
{
	bool even;
	bool odd;
	Unknown_Test(mask, even, odd);
	if (even || odd) {
		List->Add(new KVPairTemplateClass<Vector3>(Make_Key(name), new KVPingPongAccessorClass<Vector3>(value[Frame_Toggle ^ 1], value[Frame_Toggle]), even, odd));
	}
}

// @0x4B1AE0
void KVFilterEncoderClass::Add_Matrix3D_Frame(int mask, const char *name, Matrix3D *value)
{
	bool even;
	bool odd;
	Unknown_Test(mask, even, odd);
	if (even || odd) {
		List->Add(new KVPairTemplateClass<Matrix3D>(Make_Key(name), new KVPingPongAccessorClass<Matrix3D>(value[Frame_Toggle ^ 1], value[Frame_Toggle]), even, odd));
	}
}

// @0x4B1CC0
void KVEncoderClass::Add_Vector3_Elements(int mask, const char *name, Vector3 *value)
{
	Push_Prefix_String(name);
	Add_Pointer(mask, "X", &value->X);
	Add_Pointer(mask, "Y", &value->Y);
	Add_Pointer(mask, "Z", &value->Z);
	Prefix_Pop();
}

// @0x4B1D40
void KVEncoderClass::Add_Matrix3D_Elements(int mask, const char *name, Matrix3D *value)
{
	Push_Prefix_String(name);
	for (int column = 0; column < 4; column++) {
		for (int row = 0; row < 3; row++) {
			Add_Pointer(mask, MatrixElementKeys[column * 3 + row], &(*value)[row][column]);
		}
	}
	Prefix_Pop();
}

// @0x4B1DC0
void KVEncoderClass::Add_Accel_Elements(int mask, const char *name, AccelClass *value)
{
	bool even;
	bool odd;
	Unknown_Test(mask, even, odd);
	if (even || odd) {
		Push_Prefix_String(name);
		Add_Pointer(mask, "Target", &value->Target);
		Add_Pointer(mask, "Accel", &value->Accel);
		Add_Pointer(mask, "Current", &value->Current);
		Prefix_Pop();
	}
}

// @0x4B1E60
void KVEncoderClass::Add_Vector3_Elements_Frame(int mask, const char *name, Vector3 *value)
{
	bool even;
	bool odd;
	Unknown_Test(mask, even, odd);
	if (even || odd) {
		Push_Prefix_String(name);
		List->Add(new KVPairTemplateClass<float>(Make_Key("X"), new KVPingPongAccessorClass<float>(value[Frame_Toggle ^ 1].X, value[Frame_Toggle].X), even, odd));
		List->Add(new KVPairTemplateClass<float>(Make_Key("Y"), new KVPingPongAccessorClass<float>(value[Frame_Toggle ^ 1].Y, value[Frame_Toggle].Y), even, odd));
		List->Add(new KVPairTemplateClass<float>(Make_Key("Z"), new KVPingPongAccessorClass<float>(value[Frame_Toggle ^ 1].Z, value[Frame_Toggle].Z), even, odd));
		Prefix_Pop();
	}
}

// @0x4B2210
void KVEncoderClass::Add_Matrix3D_Elements_Frame(int mask, const char *name, Matrix3D *value)
{
	bool even;
	bool odd;
	Unknown_Test(mask, even, odd);
	if (even || odd) {
		Push_Prefix_String(name);
		for (int column = 0; column < 4; column++) {
			for (int row = 0; row < 3; row++) {
				const char *key = MatrixElementKeys[column * 3 + row];
				List->Add(new KVPairTemplateClass<float>(Make_Key(key), new KVPingPongAccessorClass<float>(value[Frame_Toggle ^ 1][row][column], value[Frame_Toggle][row][column]), even, odd));
			}
		}
		Prefix_Pop();
	}
}


/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown; no assert, no __FILE__: the name is PROVISIONAL (D137), from the base's
**	kv_encoder_base.cpp. Client 0x4B1740 (permstr.h's static opens the object) to 0x4B37EF (<string>'s initialiser
**	ends it); kv_encoder_base.cpp's own static follows at 0x4B3800.
**
**	KVEncoderClass's members (auxdata\delta.h; vtable 0xAEB460, whose slots +0x08-+0x18 are _purecall) and five typed adds
**	of KVFilterEncoderClass, the bodies of those slots in its vtable 0xAEB6B8 (0x4B18C0-0x4B1950, D206), for Vector3, Matrix3D
**	and AccelClass, each over one value or over a value kept per frame (the frame toggle 0xBE350C); KVEncoderClass's own
**	five (0x4B1CC0-0x4B2210) add one float pair per element. The typed pairs, the pointer adds
**	(Add_Pointer 0x4B2BB0-0x4B2E80) and the accessors this object instantiates follow them: 0x4B2420-0x4B3760.
**	KVPingPongAccessorClass has Get and Set in the class, its typed adds' constructor and Clone out of it: the client emits Clone
**	with the pairs' Set_Value and the deleting destructors behind them (0x4B2FE0-0x4B3210). KVFilterEncoderClass's constructor, Add_Child, Add_Filter_Prefix
**	and Clear_Filter_Prefixes (0x4B5AD0-0x4B5D70) are an object of their own by the CRT table (permstr.h's static 0x4B5A80 opens it,
**	<string>'s initialiser 0x4B5E80 closes it): kv_filter_encoder.cpp (PS, run 2026-11-18).
**	KVPingPongAccessorClass has two constructors (QC, 2026-11-16): the typed adds' takes the two values by reference and
**	picks the order by the frame toggle (after the base's vtable store, as the client's callers do); Clone's 0x4B3030 /
**	0x4B30C0 / 0x4B3100 take the two pointers as they are: the client copies them with no base vtable store and the
**	vtable last, which a copy constructor (src may alias this) does not give.
*/
