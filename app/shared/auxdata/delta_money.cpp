// Earth & Beyond client (reconstruction): app\shared\auxdata\delta_money.cpp. Notes at the end of the file.
#include "delta_money.h"
#include "linearbu.h"
#include "..\money.h"
#include "..\g_assert.h"

// (lines 7-64 hold the rest of the client's file, not rebuilt yet: the asserts below are on the
// client's lines 69 and 86)

// money.cpp's free comparisons: money_operators.h (not money.h: a declaration there moves co.cpp's aux pad)

#include "..\strconv_lib.h"
#include "..\money_operators.h"	// == 0x4F0600, != 0x4F0640 (MoneyType's member != stands in elsewhere)


// The pair's type name passes the value (0x4A7600, as the guild rank's 0x708240) and its change test
// calls money.cpp's != (0x4A7670); Set_Value tests money.cpp's == (0x4A7150, inlined in the accessor's
// Set 0x4A7360). Specialisations: the generic ones use MoneyType's inline member !=
template<> inline const char *KVPairTemplateClass<MoneyType>::Get_Type_Name() const { return Type_Name(Value); }	// NAME 2 builder
template<> inline bool KVPairTemplateClass<MoneyType>::Is_Changed() const { return ::operator!=(Value, Accessor->Get()); } template<> char *KVPairTemplateClass<MoneyType>::Get_Value_String(char *buf, int size) const { const MoneyType &v = Accessor->Get(); return Value_To_String(buf, size, v); }	// NAME 2 builder [Get_Value_String 2, v 1, buf 2, size 2]
void DeltaTemplateClass<MoneyType>::Set_Value(const MoneyType &value) { if (!(Value == value)) { Value = value; Unknown_34(this); } }	// NAME 2 builder [value 2]
// The per-class global (0xBE3A94), the constructor (0x4A7080, delta_template.h's body) and the
// destructor (0x4A7100): delta_money.h's specialisation declares every member out of line, so the
// roots call the constructor and destructor as the client does (EH state before the destructor)
int DeltaTemplateClass<MoneyType>::UnknownGlobal = DeltaTypeCounter++;	// NAME 1 neutral

DeltaTemplateClass<MoneyType>::DeltaTemplateClass(const char *name, const MoneyType &value) :	// NAME 2 builder [name 2, value 2]
	DeltaClass(name),
	Value(value)
{
	Unknown04 = UnknownGlobal;
}

DeltaTemplateClass<MoneyType>::~DeltaTemplateClass() {}	// NAME 2 builder
void DeltaTemplateClass<MoneyType>::Assign(const MoneyType &value) { Value = value; Unknown_34(this); }	// NAME 2 builder [value 2]
DeltaTemplateClass<MoneyType> &DeltaTemplateClass<MoneyType>::operator=(const DeltaTemplateClass &that) { Value = that.Value; Unknown_34(this); return *this; }	// NAME 2 builder [that 2]
void DeltaTemplateClass<MoneyType>::Unknown_00(KVEncoderClass *visitor) { visitor->Add_Accessor(Unknown80, Name.Get_String(), new DeltaValueAccessorClass<MoneyType>(this)); }	// NAME 1 neutral [visitor 2]



























bool DeltaTemplateClass<MoneyType>::Read(LinearBuffer &buf, const DurationClass &)	// NAME 2 builder [buf 2]
{
	__int64 value;
	if (buf.Read(&value, sizeof(value)) != sizeof(value)) {
		G_ASSERT(0);
		return false;
	}
	Value.Amount = value;
	return true;
}








bool DeltaTemplateClass<MoneyType>::Write(LinearBuffer &buf)	// NAME 2 builder [buf 2]
{
	if (buf.Write(&Value, sizeof(Value)) != sizeof(Value)) {
		G_ASSERT(0);
		return false;
	}
	return true;
}

// (an explicit instantiation stood here before delta_money.h: the destructor 0x4A7100 and Set_Value
// 0x4A7150 have no caller, the specialisation's out-of-line members emit them)



/*
**	Reconstruction notes
**
**	client.exe: the money field's Read (0x4A7470) and Write (0x4A74F0), DeltaTemplateClass<MoneyType>
**	specialisations (slots 0x2C and 0x30; the generic ones are delta_template.h's, e.g. the float
**	field's 0x4A6DF0/0x4A6E60). The value is 8 bytes at +0x88. The asserts' expression is "0"
**	(0xB6E944), on the client's lines 69 and 86. Not rebuilt yet: the neighbours (whose file
**	isn't certain; 0x4A7340-0x4A7440: an 8-byte accessor object, vtable 0xAEB034, and its abstract base 0xAEB048;
**	0x4A7540-0x4A7700: vtable 0xAEB010, a kv_pair.cpp class 0x4B7EB0).
**	The pair's Get_Type_Name 0x4A7600 and Is_Changed 0x4A7670, Set_Value 0x4A7150 (an explicit
**	instantiation emits it; inlined in the accessor's Set 0x4A7360) call money.cpp's by-value Type_Name
**	and free == / != (0x4F0AB0, 0x4F0600, 0x4F0640). They belong in money.h / strconv_lib.h and the
**	generic templates, but any declaration added there (or a member in delta_template.h) moves six of
**	aux_roots.cpp's budget-bound functions (0x7014B0 0x701D70 0x7045F0 0x7048A0 0x705860 0x705A10):
**	declared here, with specialisations, until that balance is understood (TK5). Assign 0x4A7120 and
**	operator= 0x4A71A0 (no caller) are the specialisation's out-of-line members (D3, 2026-11-22).
**	Get_Value_String 0x4A7630: the client loads both of the value's halves before buf / size, as a
**	reference local bound to Accessor->Get() compiles (the generic body loads them between the pushes).
*/
