// Earth & Beyond client (reconstruction): app\client\ui_power.cpp, the power gauges (energy, shields, hull) of the
// cockpit, the group window's members and the MFD. The file name is provisional (NAME 1). Notes at the end of the file.
#include <stdio.h>
#include "ui_power.h"
#include "gd_gauge.h"
#include "wwmath.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "intrface.h"
#include "gadget.h"
#include "..\audio\soundlib.h"
#include "..\shared\auxdata\permstr.h"	// (its PermStringInitClass static: 0x5DBF70)
#include "..\shared\auxdata\auxdata.h"
#include "..\shared\auxdata\delta_numbering.h"
#include "..\shared\auxdata\delta_interpolator.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
// One gauge of the three (0x8C bytes, table 0xAF5CA0): gd_gauge.cpp's with the sound name of its low warning
class PowerGaugeClass : public DelayGaugeGadget  // NAME 5 thunk confirmed; was UIPowerGaugeClass: 2 of 4 slots land, chance 6.8e-5 over 7 names, 2.7e-7 with the family slot (NS2 2026-12-04)
{
public:
	PowerGaugeClass(RenderObjClass *mesh, const char *format, const char *sound);	// 0x5DCB50 (inlined into 0x5DBFC0)  // NAME 5 thunk confirmed [mesh 2, format 2, sound 2]
	protected: virtual ~PowerGaugeClass(); public:						// +0x00 0x5DCBC0 (deleting 0x5DCB90)  // NAME 5 thunk confirmed
	virtual bool Update_Render(float value);				// +0xA4 0x5DCBE0 (the base's; 'TALK_%s_ENERGY_LOW_1.wav' when it drops under 2)  // NAME 5 thunk confirmed [value 2]; was Set_Value: NS2 2026-12-04: +0xA4 family GaugeGadget / DelayGaugeGadget / PowerGaugeClass, 3 of 3 members land, chance ~1.4e-7

	const char *SoundName;									// +0x88 ('PROPULSION', 'SHIELD')  // NAME 3 agree qwen+sonnet; was Sound: what the warning's name takes
};





// @0x5DBFC0  (Parent through the plain base first; the gauges' flag and the parent's view and gadgets through their inline accessors: GenericNode() goes out of line as the client's)
PowerDisplayClass::PowerDisplayClass(RenderObjClass *mesh, LayerClass *layer, InterfaceMemberClass *parent, int arg) :
	UnknownPowerParentClass(parent),
	EnergyGauge(NULL),
	ShieldGauge(NULL),
	HullGauge(NULL)
{
	EnergyGauge = new PowerGaugeClass(mesh, "reactor_bar%d", "PROPULSION");
	EnergyGauge->Unknown_28(layer);
	GadgetClass::Set_Tooltip(EnergyGauge, "UI_POWER", "ENERGY", 0, 0);
	EnergyGauge->Set_Sort_Order(arg);
	if (EnergyGauge->Does_Exist()) {
		Parent->Get_Unknown64().Unknown_6870E0(EnergyGauge, 0, Parent->Get_View(), true, true);
	}
	ShieldGauge = new PowerGaugeClass(mesh, "shield_bar%d", "SHIELD");
	ShieldGauge->Unknown_28(layer);
	GadgetClass::Set_Tooltip(ShieldGauge, "UI_POWER", "SHIELDS", 0, 0);
	ShieldGauge->Set_Sort_Order(arg);
	if (ShieldGauge->Does_Exist()) {
		Parent->Get_Unknown64().Unknown_6870E0(ShieldGauge, 0, Parent->Get_View(), true, true);
	}
	HullGauge = new PowerGaugeClass(mesh, "hull_bar%d", "SHIELD");
	HullGauge->Unknown_28(layer);
	GadgetClass::Set_Tooltip(HullGauge, "UI_POWER", "HULL", 0, 0);
	HullGauge->Set_Sort_Order(arg);
	if (HullGauge->Does_Exist()) {
		Parent->Get_Unknown64().Unknown_6870E0(HullGauge, 0, Parent->Get_View(), true, true);
	}
}

// @0x5DC2C0
PowerDisplayClass::~PowerDisplayClass()  // NAME 2 builder
{
	GadgetClass::Destroy(ShieldGauge);
	GadgetClass::Destroy(EnergyGauge);
	GadgetClass::Destroy(HullGauge);
}

// @0x5DC390
void PowerDisplayClass::Unknown_5DC390()  // NAME 1 neutral
{
	if (ShieldGauge->Does_Exist()) {
		ShieldGauge->Force_Value(0.0f);
		GadgetClass::Set_Tooltip(ShieldGauge, "UI_POWER", "NO_SHIELDS");
	}
	if (EnergyGauge->Does_Exist()) {
		EnergyGauge->Force_Value(0.0f);
		GadgetClass::Set_Tooltip(EnergyGauge, "UI_POWER", "NO_ENERGY");
	}
	if (HullGauge->Does_Exist()) {
		HullGauge->Force_Value(0.0f);
		GadgetClass::Set_Tooltip(HullGauge, "UI_POWER", "NO_HULL");
	}
}

// @0x5DC450
void PowerDisplayClass::Unknown_Watch_0C()  // NAME 1 neutral
{
	Unknown_5DC390();
}

// @0x5DC470
void PowerDisplayClass::Unknown_08(ClientObjectClass *object)  // NAME 1 neutral
{
	Unknown_5DC390();
	ObjectWatchClass::Unknown_08(object);
}

// @0x5DC4A0
void PowerDisplayClass::Unknown_10()  // NAME 1 neutral
{
	if (!Object) return;
	AuxDataClass *aux = Object->AuxData;	// NAME 2 builder
	DurationClass time(Object->Client->CurrentTime);  // NAME 2 builder
	if (EnergyGauge->Does_Exist()) {
		const DeltaInterpolator *percent = Find_Valid<DeltaInterpolator>(aux, "EnergyPercent");	// NAME 2 builder
		float value = percent ? percent->Get_Value(time) : 0.0f;	// NAME 3 agree qwen+sonnet
		EnergyGauge->Update_Render(value);
		if (EnergyGauge->Is_Unknown2C_08()) {
			const DeltaTemplate<float> *field = Find_Valid<DeltaTemplate<float> >(aux, "MaxEnergyPower");	// NAME 2 builder
			float max = field ? field->Get_Value() : 0.0;	// NAME 2 builder: the maximum the percent scales
			float cur = max * value;
			cur = WWMath::Clamp(cur, 0.0f, max);
			GadgetClass::Set_Tooltip(EnergyGauge, "UI_POWER", "ENERGY", (int)cur, (int)max);
		}
	}
	if (ShieldGauge->Does_Exist()) {
		const DeltaInterpolator *percent = Find_Valid<DeltaInterpolator>(aux, "ShieldPercent");	// NAME 2 builder
		float value = percent ? percent->Get_Value(time) : 0.0f;	// NAME 3 agree qwen+sonnet
		ShieldGauge->Update_Render(value);
		if (ShieldGauge->Is_Unknown2C_08()) {
			const DeltaTemplate<float> *field = Find_Valid<DeltaTemplate<float> >(aux, "MaxShieldPower");	// NAME 2 builder
			float max; if (field && (max = field->Get_Value()) > 0.0f) {	// NAME 2 builder: the maximum the percent scales

				float cur = max * value;
				cur = WWMath::Clamp(cur, 0.0f, max);
				GadgetClass::Set_Tooltip(ShieldGauge, "UI_POWER", "SHIELDS", (int)cur, (int)max);
			} else {
				GadgetClass::Set_Tooltip(ShieldGauge, "UI_POWER", "NO_SHIELDS");
			}
		}
	}
	if (HullGauge->Does_Exist()) {
		const DeltaTemplate<float> *max_field = Find_Valid<DeltaTemplate<float> >(aux, "MaxHullPoints");	// NAME 2 builder
		const DeltaTemplate<float> *field = Find_Valid<DeltaTemplate<float> >(aux, "HullPoints");	// NAME 2 builder
		float max = max_field ? max_field->Get_Value() : 0.0f;	// NAME 2 builder: the hull's maximum
		float cur = field ? field->Get_Value() : 0.0f;	// NAME 2 builder: the hull's current points
		if (max < 1.0f) {
			max = 0.0f;
			cur = 0.0f;
			HullGauge->Update_Render(0.0f);
		} else {
			cur = WWMath::Clamp(cur, 0.0f, max);
			HullGauge->Update_Render(cur / max);
		}
		if (HullGauge->Is_Unknown2C_08()) {
			GadgetClass::Set_Tooltip(HullGauge, "UI_POWER", "HULL", (int)cur, (int)max);
		}
	}
}

// @0x5DCAE0
void PowerDisplayClass::Unknown_5DCAE0()  // NAME 1 neutral
{
	if (EnergyGauge->Does_Exist()) Parent->Get_Unknown64().Remove_Gadget(EnergyGauge);
	if (ShieldGauge->Does_Exist()) Parent->Get_Unknown64().Remove_Gadget(ShieldGauge);
	if (HullGauge->Does_Exist()) Parent->Get_Unknown64().Remove_Gadget(HullGauge);
}

// @0x5DCB50
PowerGaugeClass::PowerGaugeClass(RenderObjClass *mesh, const char *format, const char *sound) :  // NAME 5 thunk confirmed
	DelayGaugeGadget(mesh, format),
	SoundName(sound)
{
}

// @0x5DCBC0
PowerGaugeClass::~PowerGaugeClass()  // NAME 5 thunk confirmed
{
}

// @0x5DCBE0
bool PowerGaugeClass::Update_Render(float value)  // NAME 2 builder
{
	float old = Get_Value();
	if (DelayGaugeGadget::Update_Render(value)) {
		if (Current.Value < 2.0f && old >= 2.0f) {
			char name[256];
			sprintf(name, "TALK_%s_ENERGY_LOW_1.wav", SoundName);
			SoundLibrary::Play_2D_Sound(name, 2);
		}
		return(false);
	}
	return(true);
}

/*
**	Notes (O4, 2026-11-11)
**
**	The client's object 0x5DBF70-0x5DCCDF: permstr.h's PermStringInit static 0x5DBF70 (destructor 0x5DBFA0) opens it,
**	after the adjustor thunks 0x5DBF50 (-4) / 0x5DBF60 (-0x38) of Unknown5DB670InterfaceClass's deleting destructor;
**	UIProcessClass's 0x5DCCE0 follows. No __FILE__ of its own (only the headers' asserts: delta_interpolator.h l.54,
**	auxdata.h l.155): the file name is NAME 1, from the tooltips' section UI_POWER and the link order. Its twin is
**	ui_experience.cpp (the same watcher shape, the same three-bar constructor).
**	0x5DC4A0 is exact without inline_depth: six set finds in the one call form, the values through Get_Value(), the gauges'
**	flag through Does_Exist(), the three clamps as WWMath::Clamp; the shield maximum captured once at its comparison, as retail.
*/
