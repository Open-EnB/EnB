// Earth & Beyond client (reconstruction): app\Client\ui_experience.cpp, the experience bars (combat, trade, explore) of
// the PDA and the character info window. Notes at the end of the file.
#include <stdio.h>
#include "ui_experience.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "intrface.h"
#include "rendobj.h"
#include "..\..\wwlib\ref_ptr.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "..\shared\uvcontrl.h"
#include "..\shared\auxdata\permstr.h"	// (its PermStringInitClass static: 0x58BF90)
#include "..\shared\auxdata\auxdata.h"
#include "..\shared\auxdata\delta_numbering.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
#include "..\shared\ro_funcs.h"








// What a bar holds at +0x64: its texture's offset controller (gone by its destructor: the unwind actions of 0x58BFE0 /
// 0x58C280 call 0x58C220) and the value shown (the bar's -1 store sits before its unwind state 1, so it is this member's)
class UIExperienceGaugeClass	// NAME 1: neutral (D10)
{
public:
	UIExperienceGaugeClass() : Gauge(NULL), Value(-1.0f) {}













	~UIExperienceGaugeClass() { G_ASSERT(!Gauge); }		// 0x58C220

	UVControllerClass *Gauge;							// +0x00 (0x4A1240's, 0x0C bytes)  // NAME 5: the assert's
	float Value;										// +0x04 (-1 until set)  // NAME 3 agree qwen+sonnet: neutral
};

// One bar (0x6C bytes, table 0xAF15EC): the mesh's sub-object of that name, its texture scrolled to the value
class ExperienceGaugeClass : public UIMeshGadgetClass  // NAME 5 thunk confirmed; was UIExperienceBarClass
{
public:
	ExperienceGaugeClass(RenderObjClass *mesh, const char *name);	// 0x58BFE0  // NAME 1 [mesh, name, ExperienceGaugeClass 2]: what 0x58C450 passes
	virtual ~ExperienceGaugeClass();  // NAME 2 builder: +0x00 0x58C280 (deleting 0x58C250)
	virtual RenderObjClass *Unknown_24(Vector3 *position, float *frame, bool indicator) { if (!indicator) return(NULL); return(RenderObjGadgetClass::Unknown_24(position, frame, indicator)); }	// +0x24 0x58C1F0  // NAME 1 [position, frame, indicator]: the base's
	void Set_Value(float value);						// 0x58C300 (the offset 0.46 * value, when it differs)  // NAME 3 agree qwen+sonnet: what it does
	void Set_Value_Clamped(float value);				// 0x58C390 (clamped to 0..1)  // NAME 2: what it does
	bool Does_Exist() const { return(Exists); }		// (inline: the bars' owner reads the flag through it; 0x58C450 / 0x58CB50 are exact without inline_depth so)  // NAME 2 builder: what it tells
	bool Exists;										// +0x60 (the sub-object found)  // NAME 5: the asserts'
	UIExperienceGaugeClass Controller;					// +0x64  // NAME 1: what it holds
};







// @0x58BFE0
ExperienceGaugeClass::ExperienceGaugeClass(RenderObjClass *mesh, const char *name) :  // NAME 2 builder
	UIMeshGadgetClass(NULL, 0),
	Exists(false)
{

	FAIL_IF(!name) return;
	Set_Sort_Order(-1);

	RefCountPtr<RenderObjClass> robj = Create_Get(mesh->Get_Sub_Object_By_Name(name));


	FAIL_IF(!robj) return;
	Unknown_496AE0(robj.Peek(), true);
	Exists = true;
	Controller.Gauge = new UVControllerClass(robj.Peek(), 0, 0);
	Change_Render_Obj(robj.Peek());
	Set_Value(0.0f);
}

// @0x58C280
ExperienceGaugeClass::~ExperienceGaugeClass()  // NAME 2 builder
{
	delete Controller.Gauge;
	Controller.Gauge = NULL;
}

// @0x58C300
void ExperienceGaugeClass::Set_Value(float value)  // NAME 2 builder [value 1]
{



	FAIL_IF(!Exists) return;
	if (Controller.Value != value) {
		Controller.Gauge->Set_UV_Offset(Vector2(0.0f, value * 0.46));
		Controller.Value = value;
	}
}

// @0x58C390
void ExperienceGaugeClass::Set_Value_Clamped(float value)  // NAME 2 builder [value 1]
{


	FAIL_IF(!Exists) return;
	if (value < 0.0f) {
		value = 0.0f;
	} else if (value > 1.0f) {
		value = 1.0f;
	}
	Controller.Gauge->Set_UV_Offset(Vector2(0.0f, value * 0.46));
	Controller.Value = value;
}









// @0x58C450  (Parent through the plain base first; the bars' flag and the parent's view and gadgets through their inline accessors: GenericNode() goes out of line as the client's)
ExperienceDisplayClass::ExperienceDisplayClass(RenderObjClass *mesh, InterfaceMemberClass *parent) :  // NAME 2 builder
	UnknownExperienceParentClass(parent),
	CombatBar(NULL),
	TradeBar(NULL),
	ExploreBar(NULL)
{
	CombatBar = new ExperienceGaugeClass(mesh, "combat_bar");
	GadgetClass::Set_Tooltip(CombatBar, "UI_EXPERIENCE", "COMBAT");
	if (CombatBar->Does_Exist()) {
		Parent->Get_Unknown64().Unknown_6870E0(CombatBar, 0, Parent->Get_View(), true, true);
	}
	TradeBar = new ExperienceGaugeClass(mesh, "trade_bar");
	GadgetClass::Set_Tooltip(TradeBar, "UI_EXPERIENCE", "TRADE");
	if (TradeBar->Does_Exist()) {
		Parent->Get_Unknown64().Unknown_6870E0(TradeBar, 0, Parent->Get_View(), true, true);
	}
	ExploreBar = new ExperienceGaugeClass(mesh, "explore_bar");
	GadgetClass::Set_Tooltip(ExploreBar, "UI_EXPERIENCE", "EXPLORE");
	if (ExploreBar->Does_Exist()) {
		Parent->Get_Unknown64().Unknown_6870E0(ExploreBar, 0, Parent->Get_View(), true, true);
	}
}

// @0x58C6E0
ExperienceDisplayClass::~ExperienceDisplayClass()  // NAME 2 builder
{
	GadgetClass::Destroy(CombatBar);
	GadgetClass::Destroy(TradeBar);
	GadgetClass::Destroy(ExploreBar);
}

// @0x58C7B0
void ExperienceDisplayClass::Unknown_58C7B0()  // NAME 1 neutral
{
	if (CombatBar->Does_Exist()) CombatBar->Set_Value_Clamped(0.0f);
	if (TradeBar->Does_Exist()) TradeBar->Set_Value_Clamped(0.0f);
	if (ExploreBar->Does_Exist()) ExploreBar->Set_Value_Clamped(0.0f);
}

// @0x58C8E0
void ExperienceDisplayClass::Unknown_Watch_0C()  // NAME 1 neutral
{
	Unknown_58C7B0();
}

// @0x58CA10
void ExperienceDisplayClass::Unknown_08(ClientObjectClass *object)  // NAME 1 neutral
{
	Unknown_58C7B0();
	ObjectWatchClass::Unknown_08(object);
}

// @0x58CB50  (the three bars alike: the set find of the bar's field in one call, its value through Get_Value(), the bar's flag through Does_Exist(); the client's first find out of line and the three Casts are VC6's cuts of that one form)
void ExperienceDisplayClass::Unknown_10()  // NAME 1 neutral
{
	if (!Object) return;

	ClientClass *client = Object->Client;
	FAIL_IF(!client) return;
	SpaceClientClass *sclient = client->As_Space_Client();	// NAME 2 builder: the space client (As_Space_Client)
	FAIL_IF(!sclient) return;
	AuxDataClass *aux = (AuxDataClass *)sclient->AuxData;	// NAME 2 builder
	char text[32];
	if (CombatBar->Does_Exist()) {
		const DeltaTemplate<float> *field = Find_Valid<DeltaTemplate<float> >(aux, "RPGInfo.CombatExp");	// NAME 2 builder
		float value = field ? field->Get_Value() : 0.0f;	// NAME 2 builder: the bar's value
		CombatBar->Set_Value(value);
		_snprintf(text, sizeof(text), "Progress: %1.2f%%", value * 100.0f);
		CombatBar->Set_ToolTip(text);
	}
	if (TradeBar->Does_Exist()) {
		const DeltaTemplate<float> *field = Find_Valid<DeltaTemplate<float> >(aux, "RPGInfo.TradeExp");	// NAME 2 builder
		float value = field ? field->Get_Value() : 0.0f;	// NAME 2 builder: the bar's value
		TradeBar->Set_Value(value);
		_snprintf(text, sizeof(text), "Progress: %1.2f%%", value * 100.0f);
		TradeBar->Set_ToolTip(text);
	}
	if (ExploreBar->Does_Exist()) {
		const DeltaTemplate<float> *field = Find_Valid<DeltaTemplate<float> >(aux, "RPGInfo.ExploreExp");	// NAME 2 builder
		float value = field ? field->Get_Value() : 0.0f;	// NAME 2 builder: the bar's value
		ExploreBar->Set_Value(value);
		_snprintf(text, sizeof(text), "Progress: %1.2f%%", value * 100.0f);
		ExploreBar->Set_ToolTip(text);
	}
}

// @0x58CF60
void ExperienceDisplayClass::Remove_Bars()
{
	if (CombatBar->Does_Exist()) Parent->Get_Unknown64().Remove_Gadget(CombatBar);
	if (TradeBar->Does_Exist()) Parent->Get_Unknown64().Remove_Gadget(TradeBar);
	if (ExploreBar->Does_Exist()) Parent->Get_Unknown64().Remove_Gadget(ExploreBar);
}

/*
**	Notes (O4, 2026-11-10)
**
**	The client's object 0x58BF90-0x58D010: permstr.h's PermStringInit static 0x58BF90 (its destructor 0x58BFC0) opens
**	it, after the adjustor thunks 0x58BF70 (-4) / 0x58BF80 (-0x38) of the previous object's deleting destructor 0x58B7F0;
**	<string>'s guarded statics 0x58CFD0 / 0x58D000 end it, before ui_faction.cpp's PermStringInit static 0x58D030.
**	Every __FILE__ in 0x58BFE0-0x58CF60 is 'e:\build\beta\G\app\Client\ui_experience.cpp' (0xB7EFBC). The asserts:
**	'!Gauge' l.47, '!name' l.79, '!robj' l.85, '!Exists' l.106 / l.118, '!client' l.195, '!sclient' l.197.
*/
