// Earth & Beyond client (reconstruction): app\shared\auxdata\delta_money.cpp. Notes at the end of the file.
#include "delta_money.h"
#include "linearbu.h"
#include "..\money.h"
#include "..\g_assert.h"

// (lines 7-64 hold the rest of the client's file, not rebuilt yet: the asserts below are on the
// client's lines 69 and 86)

// money.cpp's free comparisons: money_operators.h (not money.h: a declaration there moves co.cpp's aux pad)

#include "..\strconv_lib.h"
#include "..\money_operators.h"	// == 0x4F0600, != 0x4F0640 (the money pair's generic Is_Changed calls this !=)


// The pair's generic bodies: its type name passes the value (0x4A7600, as the guild rank's 0x708240) and
// its change test calls money.cpp's != (0x4A7670, MoneyType has no member !=); Set_Value tests money.cpp's ==
// (0x4A7150, inlined in the accessor's Set 0x4A7360)


// The per-class global (0xBE3A94), the constructor (0x4A7080, delta_template.h's body) and the
// destructor (0x4A7100): delta_money.h's specialisation declares every member out of line, so the
// roots call the constructor and destructor as the client does (EH state before the destructor)
int DeltaTemplate<MoneyType>::UnknownGlobal = DeltaTypeCounter++;	// NAME 1 neutral

DeltaTemplate<MoneyType>::DeltaTemplate(const char *name, const MoneyType &value) :	// NAME 2 builder [name 2, value 2]
	DeltaItem(name),
	Value(value)
{
	Unknown04 = UnknownGlobal;
}

DeltaTemplate<MoneyType>::~DeltaTemplate() {}	// NAME 2 builder
void DeltaTemplate<MoneyType>::Assign(const MoneyType &value) { Value = value; On_Change(this); }	// NAME 2 builder [value 2]
void DeltaTemplate<MoneyType>::Set_Value(const MoneyType &value) { if (!(Value == value)) { Value = value; On_Change(this); } }	// NAME 2 builder [value 2]
DeltaTemplate<MoneyType> &DeltaTemplate<MoneyType>::operator=(const DeltaTemplate &that) { Value = that.Value; On_Change(this); return *this; }	// NAME 2 builder [that 2]

// The money accessor (vtable 0xAEB034): a whole-class specialisation, its bodies in the class. The client emits
// its members 0x4A7340-0x4A7440 right after Unknown_00 and before Read / Write, as a class that is no template
// instance does (delta_template.h's generic accessor would be emitted at the end of the object, after Read / Write)
template<> class DeltaValueAccessorClass<MoneyType> : public KVAccessorClass<MoneyType>  // NAME 3 agree qwen+sonnet; was DeltaTemplateAccessorClass: describes what it does
{
public:
	DeltaValueAccessorClass(DeltaTemplate<MoneyType> *owner) : Owner(owner) {}  // NAME 2 builder [owner 2]
	virtual const MoneyType &Get() { return Owner->Value; }						// 0x4A7340  // NAME 2 builder: KVAccessorClass's slot, the owner's value
	virtual void Set(const MoneyType &value) { Owner->Set_Value(value); }	// 0x4A7360  // NAME 2 builder [value 2]: KVAccessorClass's slot
	virtual KVAccessorClass<MoneyType> *Clone() const { return new DeltaValueAccessorClass<MoneyType>(Owner); }	// 0x4A73B0  // NAME 2 builder: KVAccessorClass's slot

	DeltaTemplate<MoneyType> *Owner;		// +0x04  // NAME 3 agree qwen+sonnet: describes what it does
};

void DeltaTemplate<MoneyType>::Unknown_00(KVEncoderClass *visitor) { visitor->Add_Accessor(EncoderMask, Name.Get_String(), new DeltaValueAccessorClass<MoneyType>(this)); }	// NAME 1 neutral [visitor 2]












bool DeltaTemplate<MoneyType>::Read(LinearBuffer &buf, const DurationClass &)	// NAME 2 builder [buf 2]
{
	__int64 value;
	if (buf.Read(&value, sizeof(value)) != sizeof(value)) {
		G_ASSERT(0);
		return false;
	}
	Value.Amount = value;
	return true;
}








bool DeltaTemplate<MoneyType>::Write(LinearBuffer &buf)	// NAME 2 builder [buf 2]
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
**	client.exe: the money field's Read (0x4A7470) and Write (0x4A74F0), DeltaTemplate<MoneyType>
**	specialisations (slots 0x2C and 0x30; the generic ones are delta_template.h's, e.g. the float
**	field's 0x4A6DF0/0x4A6E60). The value is 8 bytes at +0x88. The asserts' expression is "0"
**	(0xB6E944), on the client's lines 69 and 86. The accessor 0x4A7340-0x4A7440 (vtable 0xAEB034,
**	its abstract base 0xAEB048) is a whole-class specialisation of DeltaValueAccessorClass in this file
**	(D27, 2026-12-03): the client emits its members after Unknown_00 and before Read / Write, as an
**	in-class body of a class that is no template instance is emitted (after the function that first
**	uses its vtable); the generic accessor, a template instance, is emitted at the end of the object,
**	after Read / Write. The generic DeltaTemplate<T> with member specialisations and an explicit
**	instantiation (D26's proposal) emits Read / Write before Assign (trybatch v1-v5, D27).
**	0x4A7540-0x4A7700: vtable 0xAEB010, a kv_pair.cpp class 0x4B7EB0.
**	The pair's Get_Type_Name 0x4A7600 and Is_Changed 0x4A7670, Set_Value 0x4A7150 (inlined in the
**	accessor's Set 0x4A7360) call money.cpp's by-value Type_Name and free == / != (0x4F0AB0, 0x4F0600,
**	0x4F0640). The pair's five bodies are kv_pair.h's generic ones (P4, 2026-12-03): MoneyType has no
**	member != (0x4F0640's four callers: this pair, the trade window, the inventory render twice), so
**	the generic Is_Changed finds money.cpp's; the specialisations that stood here emitted before Clone,
**	out of the client's order. Set_Value follows Assign as 0x4A7150 follows 0x4A7120. Assign 0x4A7120
**	and operator= 0x4A71A0 (no caller) are the specialisation's out-of-line members (D3, 2026-11-22).
**	Get_Value_String 0x4A7630: the client loads both of the value's halves before buf / size, as
**	kv_pair.h's reference local bound to Accessor->Get() compiles.
*/
