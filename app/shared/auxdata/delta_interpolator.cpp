// Earth & Beyond client (reconstruction): app\shared\auxdata\delta_interpolator.cpp. Notes at the end of the file.
#include <float.h>
#include "delta_interpolator.h"
#include "..\duration.h"
#include "..\g_assert.h"
#include "delta_numbering.h"	// the float field's global (0x4A6EB0 numbers it)
// the time LastTime starts from (0xBE3A88, set to 0 by this file's initialiser 0x4A60F0)
static DurationClass UnknownTime(0);

DeltaInterpolator::DeltaInterpolator(const char *name) :
	DeltaContainer(name),
	EndTime("EndTime", DurationClass(0)),
	ChangePerTick("ChangePerTick"),
	StartValue("StartValue"),
	LastTime(UnknownTime),
	CurrentValue(0),
	Unknown24C(false)
{
	Add(&EndTime);
	Add(&ChangePerTick);
	Add(&StartValue);
}

float DeltaInterpolator::Get_Change() const
{
	return ChangePerTick.Value;
}

float DeltaInterpolator::Update(const DurationClass &time) const
{
	float change = ChangePerTick.Value;
	DurationClass end;
	end = EndTime.Value;
	if (change == 0.0f) {
		return StartValue.Value;
	}
	if (time >= end) {
		Unknown24C = true;
		if (change >= 0.0f) {
			CurrentValue = 1.0f;
		} else {
			CurrentValue = 0.0f;
		}
		return CurrentValue;
	}
	float step = (end - time).Get() * change;
	if (change >= 0.0f) {
		CurrentValue = 1.0f - step;
		if (CurrentValue < 0.0f) {
			CurrentValue = 0.0f;
		}
		if (CurrentValue < StartValue.Value) {
			CurrentValue = StartValue.Value;
		}
	} else {
		CurrentValue = -step;
		if (CurrentValue > 1.0f) {
			CurrentValue = 1.0f;
		}
		if (CurrentValue > StartValue.Value) {
			CurrentValue = StartValue.Value;
		}
	}
	LastTime = time;
	return CurrentValue;
}

// (the lines down to Set hold code of the client's file not rebuilt yet: its asserts are on lines 111-113)








































void DeltaInterpolator::Set(float value, float change, const DurationClass &time)
{
	G_ASSERT(value <= 1.0f);
	G_ASSERT(value >= 0.0f);
	G_ASSERT(_finite(value));

	DurationClass end;
	if (change == 0.0f) {
		end.Time = 0;
	} else {
		end.Time = (__int64)(((change >= 0.0f) ? 1.0f - value : -value) / change + 0.5) + time.Time;
	}
	ChangePerTick.Set_Value(change);
	EndTime.Set_Value(end);
	StartValue.Set_Value(value);
	Unknown24C = (change == 0.0f || end.Time == time.Time);
	LastTime = time;
	CurrentValue = value;
}

void DeltaInterpolator::Set(float value, const DurationClass &time)
{
	Set(value, ChangePerTick.Value, time);
}

// (Set_Change's assert is on the client's line 159)






















void DeltaInterpolator::Set_Change(float change, const DurationClass &time)
{
	G_ASSERT(_finite(change));
	if (ChangePerTick.Value != change) {
		Set(Get_Value(time), change, time);
	}
}

void DeltaInterpolator::On_Read(DeltaItem *delta)  // NAME 2 builder [delta 2]; was Unknown_3C
{
	Unknown24C = false;
	LastTime = UnknownTime;
	CurrentValue = 0;
	DeltaContainer::On_Read(delta);
}

// the time since the first call (0x4A3B40, timeGetTime through a pointer; not rebuilt yet)
#include "auxdata.h"

// The interpolator's value for the encoder (vtable 0xAEAF08): read-only
class ValueAccessor : public KVAccessorClass<float>  // NAME 5 thunk probable; was CurrentValueAccessorClass: 4 of 5 slots land, chance 7.8e-6 (FS 2026-12-04)
{
public:
	ValueAccessor(DeltaInterpolator *owner) : Owner(owner) {}  // NAME 5 thunk probable [owner 2]
	virtual const float &Get();
	virtual void Set(const float &) {}
	virtual KVAccessorClass<float> *Clone() const;

	DeltaInterpolator *Owner;		// +0x04  // NAME 3 agree qwen+sonnet: describes what it does
	float Value;								// +0x08 the value Get read last  // NAME 3 agree qwen+sonnet: describes what it does
};

void DeltaInterpolator::Add_Pairs(KVEncoderClass *visitor)  // NAME 5 thunk probable [visitor 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
{
	visitor->Push_Prefix(Name.Get_String());
	visitor->Push_Flags();
	visitor->Set_Flags(visitor->Get_Flags() & EncoderMask);
	((DeltaItem &)EndTime).Add_Pairs(visitor);
	((DeltaItem &)ChangePerTick).Add_Pairs(visitor);
	visitor->Add_Accessor(4, "CurrentValue", new ValueAccessor(this));
	visitor->Pop_Flags();
	visitor->Pop_Prefix();
}

KVAccessorClass<float> *ValueAccessor::Clone() const  // NAME 2 builder
{
	return new ValueAccessor(Owner);
}

const float &ValueAccessor::Get()  // NAME 2 builder
{
	Value = Owner->Get_Value(DurationClass(Get_Milliseconds()));
	return Value;
}

/*
**	Reconstruction notes
**
**	client.exe 0x4A6110-0x4A6913: DeltaInterpolator (D24), vtable 0xAEAE54 (slot 0 0x4A6930
**	and slot 0x3C 0x4A68E0 overridden), size 0x250. Rebuilt: the constructor 0x4A6110 (the field
**	names are its strings), the destructor 0x4A6330 (implicit), Get_Change 0x4A6360, Update 0x4A6380
**	(Get's FAIL_IF from duration.h line 190), Set 0x4A6590 (asserts on the client's lines 111-113),
**	Set 0x4A67A0, Set_Change 0x4A67D0 (line 159, and Get_Value's on delta_interpolator.h line 54),
**	On_Read 0x4A68E0. The forms the bytes decide: a user-defined operator= (duration.h's template's; Set
**	stores both halves of EndTime before the vtable load; Update loads EndTime before the test of
**	the change), `change >= 0.0f` tested first in Update.
**	Unknown_00 0x4A6930: the encoder's prefix and flags pushed, EndTime and ChangePerTick through
**	their vtables (the casts give the virtual calls; StartValue isn't encoded), then "CurrentValue"
**	as a ValueAccessor (vtable 0xAEAF08; KVEncoderBaseClass::Add_Accessor inlined):
**	Clone 0x4A6AF0, Get 0x4A6B30 (Get_Value inlined, at the time 0x4A3B40 gives), Set 0x4A6BF0
**	empty; its destructors 0x4A6C10/0x4A6C40 are the compiler's. Not rebuilt yet: this object's
**	initialisers 0x4A6070 (a guarded static, atexit 0x42B320), 0x4A60A0 (a permstr.cpp object at
**	0xBE3A90, 0x4AE1E0/0x4AE2D0).
*/
