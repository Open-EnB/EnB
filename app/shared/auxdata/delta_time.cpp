// Earth & Beyond client (reconstruction): app\shared\auxdata\delta_time.cpp. Notes at the end of the file.
#include <time.h>
#include "delta_template.h"
#include "linearbu.h"
#include "..\duration.h"
#include "..\kv_encoder_base.h"
#include "..\kv_pair.h"
#include "..\g_assert.h"

// (the client's file has no assert before line 31)

// The per-class global (0xBE3AA4) and the constructor (0x4A8150): members of delta_template.h's whole-class
// specialisation DeltaTemplateClass<DurationClass> (out of line here: the interpolator's constructor 0x4A6110
// calls it)
int DeltaTemplateClass<DurationClass>::UnknownGlobal = DeltaTypeCounter++;

DeltaTemplateClass<DurationClass>::DeltaTemplateClass(const char *name, const DurationClass &value) :
	DeltaItem(name),
	Value(value)
{
	Unknown04 = UnknownGlobal;
}


bool DeltaTemplateClass<DurationClass>::Read(LinearBuffer &buf, const DurationClass &base)
{
	int value;
	if (buf.Read(&value, sizeof(value)) != sizeof(value)) {


		G_ASSERT(0);
		return false;
	}
	if (value == 0) {
		Value.Time = 0;
	} else {
		Value.Time = (__int64)value - base.Time;
	}
	return true;
}












bool DeltaTemplateClass<DurationClass>::Write(LinearBuffer &buf)
{
	int value = Value.Get();
	if (buf.Write(&value, sizeof(value)) != sizeof(value)) {

		G_ASSERT(0);
		return false;
	}
	return true;
}


// the time since the first call (0x4A3B40; delta_interpolator.cpp uses it too)
#include "unknown_root.h"

// The time field's value as the key/value pairs see it (vtable 0xAEB244, size 0xC): whole seconds
// of wall-clock time (time()), 0 for a zero time. The name is a guess (D10).
class DurationAccessorClass : public KVAccessorClass<unsigned int>  // NAME 2: describes what it does
{
public:
	DurationAccessorClass(DurationClass *duration) : Duration(duration), Result(0) {}
	virtual const unsigned int &Get();													// 0x4A83B0
	virtual void Set(const unsigned int &value);										// 0x4A84E0
	virtual KVAccessorClass<unsigned int> *Clone() const;							// 0x4A8550

	DurationClass *Duration;			// +0x04  // NAME 3 agree qwen+sonnet: describes what it does
	unsigned int Result;				// +0x08 Get's result  // NAME 3 agree qwen+sonnet; was Seconds: describes what it does
};

static KVAccessorClass<unsigned int> *Make_Accessor(DurationClass *duration);  // NAME 2: describes what it does

void DeltaTemplateClass<DurationClass>::Unknown_00(KVEncoderClass *visitor)
{
	visitor->Add_Accessor(EncoderMask, Name.Get_String(), Make_Accessor(&Value));
}

static KVAccessorClass<unsigned int> *Make_Accessor(DurationClass *duration)
{
	return new DurationAccessorClass(duration);
}

// 0x4A83B0: the units go through duration.h's conversions: time() as SecondsClass made
// milliseconds (the multiply by 1000), the sum as MillisecondsClass made seconds (the divide);
// the zero time is a function-local static (atexit 0x4A8590)
const unsigned int &DurationAccessorClass::Get()
{
	static DurationClass zero(0);
	if (*Duration == zero) {
		Result = 0;
		return Result;
	}
	unsigned __int64 ticks = Get_Milliseconds();	// NAME 2 builder: Get_Milliseconds' value
	MillisecondsClass now = SecondsClass(time(NULL));	// NAME 2 builder: the wall-clock time
	SecondsClass seconds(MillisecondsClass(now.Time + Duration->Time - ticks));	// NAME 2 builder: its unit
	Result = seconds.Get();
	return Result;
}



void DurationAccessorClass::Set(const unsigned int &value)
{
	unsigned __int64 ticks = Get_Milliseconds();
	int now = time(NULL);
	Duration->Time = ((__int64)value - now) * 1000 + ticks;
}

KVAccessorClass<unsigned int> *DurationAccessorClass::Clone() const
{
	return new DurationAccessorClass(Duration);
}


/*
**	Reconstruction notes
**
**	client.exe: the time field's Read (0x4A81D0) and Write (0x4A8270), DeltaTemplateClass<DurationClass>
**	specialisations (slots 0x2C and 0x30). The value is 8 bytes at +0x88 but goes on the wire as 4:
**	Read stores 0 for 0, otherwise the value less the base Read is given; Write clamps with
**	DurationClass::Get (duration.h line 190). The asserts' expression is "0" (0xB6E944), on the
**	client's lines 31 and 58. The constructor 0x4A8150 (vtable 0xAEB1EC) and the visitor slot
**	0x4A8330 (Unknown_00: a key/value pair through DurationAccessorClass, vtable 0xAEB244, made by
**	the static 0x4A8370; its Get 0x4A83B0, Set 0x4A84E0, Clone 0x4A8550), with the unsigned int
**	pair they instantiate (KVEncoderBaseClass::Add_Accessor 0x4A8630, KVPairTemplateClass 0x4A8770-
**	0x4A8990, vtable 0xAEB26C). Not rebuilt yet: 0x4A8060 (vtable 0xAEB13C, statics with atexit,
**	permstr.cpp 0x4AE1E0).
*/
// NOT EXACT 0x4A8590: the empty atexit destructor of DurationAccessorClass::Get's function-static zero (compiler-generated `_$E`)
