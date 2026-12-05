// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\auxdata\delta_interpolator.h (the client's
**	__FILE__ string, from Get_Value's assert on line 54, inlined in 0x4A67D0 and 0x4A6B30)
**
**	A value in [0, 1] moving at ChangePerTick per tick from StartValue until EndTime; the three
**	fields are children (the constructor's names). The client doesn't name the class (D24).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __DELTA_INTERPOLATOR_H
#define __DELTA_INTERPOLATOR_H

#include "delta_template.h"
#include "..\duration.h"
#include "..\g_assert.h"

// vtable 0xAEAE54, size 0x250
class DeltaInterpolator : public DeltaContainer  // NAME 5: thunk order A, binary.md 5.11
{
public:
	DeltaInterpolator(const char *name);											// 0x4A6110
	virtual void Add_Pairs(KVEncoderClass *visitor);					// +0x00 0x4A6930  // NAME 5 thunk probable [visitor 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
	virtual void On_Read(DeltaItem *delta);									// +0x3C 0x4A68E0  // NAME 2 builder [delta 2]; was Unknown_3C: DeltaItem's On_Read

	float Get_Change() const;																// 0x4A6360  // NAME 2: describes what it does
	float Update(const DurationClass &time) const;											// 0x4A6380  // NAME 2 builder [time 2]: describes what it does (const: provisional, C29; the thunk order has neither form of this name)
	void Set(float value, float change, const DurationClass &time);			// 0x4A6590  // NAME 2: describes what it does
	void Set(float value, const DurationClass &time);								// 0x4A67A0
	void Set_Change(float change, const DurationClass &time);					// 0x4A67D0  // NAME 3 agree qwen+sonnet: describes what it does

	// the value at time (inlined in 0x4A67D0 and 0x4A6B30)
	float Get_Value(const DurationClass &time) const  // NAME 3 agree qwen+sonnet [time 2]: describes what it does
	{













		G_ASSERT(time >= LastTime);
		if (Unknown24C || time == LastTime) {
			return CurrentValue;
		}
		return Update(time);
	}

	DeltaTemplate<DurationClass> EndTime;		// +0xA0  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> ChangePerTick;		// +0x130  // NAME 5 string: the aux tree's field name
	DeltaTemplate<float> StartValue;			// +0x1B8 (the value at LastTime when Set)  // NAME 5 string: the aux tree's field name
	mutable DurationClass LastTime;								// +0x240  // NAME 2 builder: the time Update last ran for (mutable: provisional, C29's const finds read the value)
	mutable float CurrentValue;										// +0x248  // NAME 3 agree qwen+sonnet; was LastValue: after the assert's LastTime
	mutable bool Unknown24C;									// +0x24C set when the value can't change (no change, or EndTime reached)  // NAME 1 neutral: a flag Update sets and tests, no text names it
};

#endif //__DELTA_INTERPOLATOR_H
