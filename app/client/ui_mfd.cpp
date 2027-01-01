// Earth & Beyond client (reconstruction): app\client\ui_mfd.cpp, the multi-function display (per the client's asserts)
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include "sclient.h"
#include "client.h"
#include "rendobj.h"
#include "co.h"
#include "gadget.h"
#include "gd_uimesh.h"
#include "local_interface_sort.h"
#include "fontdatabase.h"
#include "..\shared\g_assert.h"
#include "..\audio\soundlib.h"
#include "shared/auxdata/auxdata.h"
#include "shared/auxdata/delta_interpolator.h"
#include <math.h>
#include "nstrdup.h"
#include "shared/auxdata/permstr.h"	// (its PermStringInitClass static 0xBE5C8C, initialised by 0x5BB6D0)
#include "ui_mfd.h"
#include "ui_power.h"		// UIPowerClass (+0xC8)


#include "distance_calc_client.h"	// 0x7E6060 / 0x7E6130
// 0xAF3630 (57.29577791868204) is wwmath.h's RAD_TO_DEG(x) folded: 180.0 / (double)(float)WWMATH_PI (Set_Turn_To, Set_Dir)
#include "targeting.h"	// SClient +0x12A4 (the FAIL_IF's '!targeting')
#include "shared/auxdata/delta_numbering.h"	// 0x5BF3A0 numbers the float field's global
static const char InfoValueFormat[] = "MFD_INFO_VALUE_%02d";	// NAME 2 builder: the info lines' font name format, client 0xAF34AC




#include "..\shared\auth_product.h"
// 0xB82040 (the text before a line's value, by its type)
static const char *UIMFDLabels[] = {	// NAME 2: what it holds
	" ", " ", "Turn To: ", "Dist: ", "ETA: ", "Dir: ", "Same Dir: ", "Lev: ", "Prof: ", "Race: ", "SP Cur: ", "SP Max: ",
	"SP %: ", "Vel: ", "RelVel: "
};

// 0xB8207C ('na', then the three buttons' subobjects and tooltips)
static const char *UIMFDButtonNames[] = {	// NAME 2: what it holds
	"na", "SCANNER_CLICK", "INFO00_CLICK", "INFO01_CLICK"
};

MFDInterface::MFDInterface(UIViewClass *view, RenderObjClass *robj, const LayerClass &layer, int flag) :
	InterfaceMemberClass(view, layer.Scene),
	Unknown9C(flag),
	RObj(NULL),
	Layer(layer),
	UnknownC8(NULL),
	UnknownDC(false),
	CurrentItemIndex(0)
{
	Set_RObj(robj);
	memset(Gadgets, 0, sizeof(Gadgets));
	Unknown_BE67BC->Load("fc_mfd.ini");
	Items.push_back(new MFDMonitorBase(this));
	Unknown_5BF4B0();
}

void MFDInterface::Add_Item(MFDMonitorBase *item)  // NAME 2 builder [item 2]: what they hold
{
	Items.push_back(item);
}

void MFDInterface::Set_RObj(RenderObjClass *robj)
{



















































































































	G_ASSERT(!RObj);
	if (robj != NULL) {
		RObj = robj;
		robj->Add_Ref();
	}
}

void MFDInterface::One_Time()
{

	G_ASSERT(RObj);
	char prefix[0x40];
	strncpy(prefix, RObj->Get_Name(), sizeof(prefix));
	prefix[3] = 0;
	strcat(prefix, "08a");
	int i;
	for (i = 0; i < 2; i++) {
		char fontname[256];
		const int _ssize = sizeof(fontname);
		fontname[_ssize - 1] = 0;
		sprintf(fontname, InfoValueFormat, i);
		InfoLines[i].Font = new FontSys(fontname, RObj, NULL);




		G_ASSERT(!fontname[_ssize - 1]);
	}
	for (i = 1; i < 4; i++) {
		Gadgets[i] = NULL;
		RenderObjClass *robj = RObj->Get_Sub_Object_By_Name(UIMFDButtonNames[i]);




		G_ASSERT(robj);
		GadgetClass *gadget;
		if (i == 1) {
			gadget = Gadgets[1] = new UIMeshBttnClass(robj, Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE | GadgetClass::WHEEL, 0);
			gadget->Set_Sort_Order(1);
		} else {
			gadget = Gadgets[i] = new UIMeshBttnClass(robj, Layer, GadgetClass::LEFTPRESS | GadgetClass::LEFTRELEASE | GadgetClass::RIGHTPRESS | GadgetClass::RIGHTRELEASE, 0);
		}
		GadgetClass::Set_Tooltip(gadget, "UI_MFD", UIMFDButtonNames[i]);
		robj->Release_Ref();
		Unknown64.Unknown_6870E0(gadget, i, View, 1, 0);
	}
	UnknownC8 = new PowerDisplayClass(RObj, &Layer, (CockpitInterface *)this, -1);
	Initialize();
	MFDInterface::Unknown_88((ClientObjectClass *)-1);
}

MFDInterface::~MFDInterface()
{
	int count = Items.size();
	int i;	for (i = 0; i < count; i++) {	// NAME 2 builder: i: one counter for both loops (the client's unwind funclet reads its ObjectWatchClass temporary at [ebp-0x68], one slot nearer)
		delete Items[i];
		Items[i] = NULL;
	}
	Items.clear();
	if (UnknownC8 != NULL) {
		delete UnknownC8;
	}
	for (i = 0; i < 2; i++) {
		InfoLines[i].Font->Release_Ref();
	}
	REF_PTR_RELEASE(RObj);
	Unknown_BE67BC->Unload("fc_mfd.ini");
	Unknown_5BF4D0();
}

void MFDInterface::Activate()
{
	InterfaceSortScopeClass sort(this);
	InterfaceMemberClass::Activate();
	CurrentItemIndex = 0;
	Unknown_5BCB30();
}

void MFDInterface::Deactivate()
{
	InterfaceMemberClass::Deactivate();
	Items[CurrentItemIndex]->Unknown_0C();
	CurrentItemIndex = 0;
}

bool MFDInterface::Process_Input(int key)
{
	bool shift = (Unknown_BE5F34 & GadgetClass::RIGHTPRESS) != 0;	// NAME 2 builder
	bool object = Object != NULL;
	switch (key) {
		case 1:
			if (object) {
				SoundLibrary::Play_2D_Sound("TextClick01.wav", 2);
				if (shift) {
					if (Unknown9C == 1) {
						SpaceClientClass *sclient = ((ClientClass *)Client)->As_Space_Client();	// NAME 2 builder: the client as its SpaceClientClass









































						FAIL_IF(!sclient) { return(true); }
						TargetSelectClass *targeting = sclient->Targeting;

						FAIL_IF(!targeting) {
							return(true);
						}
						targeting->Clear_Target();
					}
				} else {
					Unknown_5BCB30();
				}
			}
			return(true);
		case 2:
			if (object) {
				SoundLibrary::Play_2D_Sound("TextClick01.wav", 2);
				if (shift) {
					Previous_Type(InfoLines[0]);
				} else {
					Next_Type(InfoLines[0]);
				}
			}
			return(true);
		case 3:
			if (object) {
				SoundLibrary::Play_2D_Sound("TextClick01.wav", 2);
				if (shift) {
					Previous_Type(InfoLines[1]);
				} else {
					Next_Type(InfoLines[1]);
				}
			}
			return(true);
	}
	return(false);
}

void MFDInterface::Update_Render()
{
	if (UnknownDC) {
		Items[CurrentItemIndex]->Unknown_0C();
		Items[CurrentItemIndex]->Unknown_08();
		UnknownDC = false;
	}
	UnknownC8->Unknown_10();
	Items[CurrentItemIndex]->Unknown_10();
	for (int i = 0; i < 2; i++) {
		Update_Line(InfoLines[i], false);
	}
}

void MFDInterface::Unknown_88(ClientObjectClass *object)
{
	if (object != Object) {
		if (object == (ClientObjectClass *)-1) {
			object = NULL;
		} else if (object != NULL) {
			SoundLibrary::Play_2D_Sound("targety1.wav", 2);
		}
		if (Is_Active()) {
			Items[CurrentItemIndex]->Unknown_0C();
		}
		ObjectWatchClass::operator =(object);
		UnknownC8->Unknown_08(object);
		Unknown_90();
		for (std::vector<MFDMonitorBase *>::iterator it = Items.begin(); it != Items.end(); it++) {  // NAME 2 builder: what it holds
			MFDMonitorBase *monitor = *it;  // NAME 2 builder: what it holds









			FAIL_IF(0 == monitor) {
				continue;
			}
			monitor->Unknown_04(object);
		}
		CurrentItemIndex = 0;
		if (Is_Active()) {
			Unknown_5BCB30();
		}
	}
}

bool MFDInterface::Unknown_5BCB00()
{
	return(Items[CurrentItemIndex]->Unknown_18() != 0);
}

void MFDInterface::Unknown_5BCB30()
{
	int count = Items.size();
	Items[CurrentItemIndex]->Unknown_0C();
	int start = CurrentItemIndex;
	for (;;) {
		CurrentItemIndex++;
		if (CurrentItemIndex >= count) {
			CurrentItemIndex = 0;
		}
		if (CurrentItemIndex == start) {
			if (!Items[CurrentItemIndex]->Unknown_14()) {
				CurrentItemIndex = 0;
			}
			break;
		}
		if (Items[CurrentItemIndex]->Unknown_14()) {
			break;
		}
	}
	InterfaceSortScopeClass sort(this);
	Items[CurrentItemIndex]->Unknown_08();
}

void MFDInterface::Next_Type(InfoLineStruct &line)
{
	int type = line.Type + 1;
	UIMFDValueStruct value;
	Get_Value(type, value);
	while (!value.Is_Set()) {
		if (type >= 15) {
			type = -1;
		}
		type++;
		Get_Value(type, value);
	}
	Set_Type(line, type);
}

void MFDInterface::Previous_Type(InfoLineStruct &line)
{
	int type = line.Type - 1;
	UIMFDValueStruct value;
	Get_Value(type, value);
	while (!value.Is_Set()) {
		if (type < 0) {
			type = 15;
		}
		type--;
		Get_Value(type, value);
	}
	Set_Type(line, type);
}

void MFDInterface::Set_Type(InfoLineStruct &line, int type)
{
	line.Type = type;
	*(int *)line.Text = -1;
	if (type == 0) {
		line.Font->Set_Hidden(true);
	} else {
		line.Font->Set_Hidden(false);
	}
	line.Font->Change_Text(" ", 0);
	Update_Line(line, true);
}

// 0x5BCE50 exact: the time and turn arms store the shown value once, after their leaves (one statement per arm; VC6 copies the store into each leaf and reloads value.Int into the arm's register after a sprintf). With a store in every leaf line had five more uses and took ebx for the whole function (one more saved register, the string's zero in eax); with one per arm it stays in esi and is reloaded from its slot after each inline string op, as the client's (F6, run 2026-12-05)
void MFDInterface::Update_Line(InfoLineStruct &line, bool force)
{
	UIMFDValueStruct value;
	char text[0x40];
	Get_Value(line.Type, value);
	unsigned int flags = value.Flags;
	if (flags & 4) {
		if (!force && *(int *)line.Text == value.Int) {
			return;
		}
		sprintf(text, "%d", value.Int);
		*(int *)line.Text = value.Int;
	} else if (flags & 8) {
		if (!force && *(float *)line.Text == value.Float) {
			return;
		}
		sprintf(text, "%3.0f", value.Float);
		*(float *)line.Text = value.Float;
	} else if (flags & 0x10) {
		if (!force && *(float *)line.Text == value.Float) {
			return;
		}
		sprintf(text, "%.2fk", value.Float / 1000.0f);
		*(float *)line.Text = value.Float;
	} else if (flags & 0x20) {
		if (!force && *(int *)line.Text == value.Int) {
			return;
		}
		if (value.Int == -1) {
			sprintf(text, "???");
		} else {
			int minutes = value.Int / 60;
			if (minutes != 0) {
				if (minutes < 60) {
					sprintf(text, "%im%is", minutes, value.Int % 60);
				} else {
					strcpy(text, "+1hr");
				}
			} else {
				sprintf(text, "%is", value.Int);
			}
		}
		*(int *)line.Text = value.Int;
	} else if (flags & 0x40) {
		if (!force && *(int *)line.Text == value.Int) {
			return;
		}
		if (value.Int > 0) {
			sprintf(text, " %d >", value.Int);
		} else if (value.Int < 0) {
			sprintf(text, "< %d ", -value.Int);
		} else {
			strcpy(text, "< 0 >");
		}
		*(int *)line.Text = value.Int;
	} else {
		int allocated = flags & 1;
		if (allocated == 0 && (flags & 2) == 0) {
			return;
		}
		if (!force && strcmp(line.Text, value.String) == 0) {
			if (allocated != 0) {
				delete [] (char *)value.String;
			}
			return;
		}
		strncpy(line.Text, value.String, 0x3F);
		strncpy(text, value.String, 0x3F);
		line.Text[0x3F] = 0;
		text[0x3F] = 0;
		if (value.Flags & 1) {
			delete [] (char *)value.String;
			value.String = NULL;
		}
	}
	std::string str("");
	if (strcmp(UIMFDLabels[line.Type], " ") != 0) {
		str = UIMFDLabels[line.Type];
	}
	str += text;
	line.Font->Change_Text(str.c_str(), 0);
}
bool MFDInterface::Has_Value(int type)	// NAME 2 builder [type 2]
{
	UIMFDValueStruct value;	// NAME 2 builder
	Get_Value(type, value);
	return(value.Is_Set());
}

ClientObjectClass *MFDInterface::Unknown_5BD500()	// NAME 1 neutral: the client's avatar as a ClientObjectClass; who asks is not rebuilt (Get_Avatar / Get_Player miss the thunk order)
{
	return((ClientObjectClass *)((ClientClass *)Client)->Get_Avatar());
}
ClientObjectClass *MFDInterface::Unknown_5BD520() { return(Object); }	// NAME 1 neutral: returns Object; who asks is not rebuilt (Get_Object / Get_Target miss the thunk order)






// 0x5BD540 exact. Case 2's inlined Set_Turn_To takes its degrees through wwmath.h's RAD_TO_DEG(angle), ((double)x)*180.0/WWMATH_PI: the cast and the folded quotient (0xAF3630 is 180.0 / (double)(float)pi) schedule add eax, -180 before the fmul as the client does; angle * the folded constant gives fmul first (F6, run 2026-12-05). The cases without code (7-9: Set_Level, Set_Prof, Set_Race; 14: Set_Rel_Vel) leave no bytes but move the nested inline cuts: 7-9 anywhere before case 6 and 14 after it give case 6 the client's first Set_Dir inline and its second out of line (Set_Same_Dir 0x5BDDF0 through two Set_Dir); Set_Dir 0x5BDD80 takes its degrees through RAD_TO_DEG too (the same constant) and stores its flag as Flags |= 4: that keeps case 11's Find_Valid 0x5BF210 out of line as the client's and case 12's nested 0x5BE120 called; with the macro and the asserts' bit (IsInt = 1) case 11 inlines it (69). Set_SP_Max's flag as the bit (the client's 'max.IsInt') or as Flags |= 4 gives the same code (N11, F6, run 2026-12-05)
void MFDInterface::Get_Value(int type, UIMFDValueStruct &value)
{
	value.Flags = 0;
	value.Self = ((ClientClass *)Client)->Get_Avatar();
	if (value.Self == NULL) {
		return;
	}
	value.Target = Object;
	if (value.Target == NULL) {
		return;
	}
	switch (type) {
		case 1:
			Set_Name(value);
			break;
		case 2:
			Set_Turn_To(value);
			break;
		case 3:
			Set_Dist(value);
			break;
		case 4:
			Set_ETA(value);
			break;
		case 7:
			Set_Level(value);
			break;
		case 8:
			Set_Prof(value);
			break;
		case 9:
			Set_Race(value);
			break;
		case 13:
			Set_Vel(value);
			break;
		case 5:
			Set_Dir(value);
			break;
		case 6:
			Set_Same_Dir(value);
			break;
		case 10:
			Set_SP_Cur(value);
			break;
		case 11:
			Set_SP_Max(value);
			break;
		case 12:
			Set_SP_Percent(value, false);
			break;
		case 14:
			Set_Rel_Vel(value);
			break;
	}
}

void MFDInterface::Set_Name(UIMFDValueStruct &value)
{
	ClientObjectClass *co = value.Target;
	if (co != NULL && co->AuxData != NULL) {
		std::string name;
		co->Get_Display_Name(name);
		if (name.size() != 0) {
			value.String = nstrdup(name.c_str());
			value.Flags |= 1;
		}
	}
}

void MFDInterface::Set_Turn_To(UIMFDValueStruct &value)
{
	if (value.Target != value.Self) {
		Vector3 d = value.Target->Get_World_Position();	// NAME 1 neutral
		Vector3 s = value.Self->Get_World_Position();	// NAME 1 neutral
		d -= s;
		UIMFDValueStruct dir = value;
		float angle = (float)atan2(d.X, d.Y);
		dir.Target = dir.Self;
		Set_Dir(dir);
		value.Int = (int)(RAD_TO_DEG(angle) - (double)(dir.Int - 180) + 1440.0) % 360 - 180;
		value.Flags |= 0x40;
	}
}

void MFDInterface::Set_Dist(UIMFDValueStruct &value)
{
	if (value.Target != value.Self) {
		value.Float = Unknown_7E6060(value.Target, value.Self);
		value.Flags |= 0x10;
	}
}

// 0x5BDC20: Self's position by const reference gives the client's slots; Target in a local keeps Self's radius call first (C1, run 2026-11-28-night)
void MFDInterface::Set_ETA(UIMFDValueStruct &value)
{
	if (value.Target != value.Self) {
		value.Int = -1;
		value.Flags |= 0x20;
		const Vector3 &a = value.Self->Get_World_Position();	// NAME 1 neutral
		Vector3 b = value.Target->Get_World_Position();	// NAME 1 neutral
		float dist = (b - a).Length();
		ClientObjectClass *target = value.Target;
		dist = dist - (value.Self->Get_Radius() + target->Get_Radius());
		if (dist < 0.0f) {
			dist = 0.0f;
		}
		float speed = value.Self->Unknown_2C().Length();
		if (speed >= 0.001) {
			value.Int = (int)(dist / speed * 0.001000f);
		}
	}
}
void MFDInterface::Set_Dir(UIMFDValueStruct &value)
{
	Matrix3D m = value.Target->Unknown_28(true);
	value.Int = (int)(RAD_TO_DEG(atan2(m[0][0], m[1][0])) + 360.0) % 360;
	value.Flags |= 4;
}

// 0x5BDDF0: each Set_Dir fills the same 48-byte matrix slot. The first heading stays in EDI across the second call.
void MFDInterface::Set_Same_Dir(UIMFDValueStruct &value)
{
	if (value.Target != value.Self) {
		UIMFDValueStruct self;	// NAME 2 builder: the direction value for Self
		self.Target = value.Self;
		self.Flags = 0;
		Set_Dir(self);
		int self_dir = self.Int;	// NAME 2 builder: Self's heading in degrees
		Set_Dir(value);
		value.Int = (value.Int - self_dir + 540) % 360 - 180;
		value.Flags = (value.Flags & ~4) | 0x40;
	}
}

// 0x5BDED0 exact: both finds through auxdata.h's Find_Valid (the names temporaries), the target's client through ClientObjectClass::Get_Client(): the ShieldPercent find out of line as the client's (0x5BF2B0), Set_SP_Max's Cast<float> out of line. The two tests of this function go through the value's inline Is_Set() (as the file's three other `Flags != 0` tests): those calls follow the last lookup and send the Cast out; Set_SP_Max reads ->Value (with Get_Value() beside the two calls its find goes out of line too, 0x546710). No setter: at this function's product store one gives `mov ecx, [eax+0xC]; or ecx, 8; fstp; mov [eax+0xC], ecx` where the client has `or dword ptr [eax+0xC], 8; fstp` (four bodies tried, F4 m2 / m4)
void MFDInterface::Set_SP_Cur(UIMFDValueStruct &value)
{
	UIMFDValueStruct max = value;
	UIMFDValueStruct per = value;
	Set_SP_Percent(per, true);
	Set_SP_Max(max);
	if (max.Is_Set() && per.Is_Set()) {
























































































































































		G_ASSERT(max.IsInt);
		G_ASSERT(per.IsFloat);
		value.Float = max.Int * per.Float;
		value.Flags |= 8;
	}
}
void MFDInterface::Set_SP_Percent(UIMFDValueStruct &value, bool as_float)
{
	AuxDataClass *aux = value.Target->AuxData;	// NAME 2 builder
	if (aux != NULL) {

		const DeltaInterpolator *percent = Find_Valid<DeltaInterpolator>(aux, "ShieldPercent");	// NAME 2 builder: the ShieldPercent field
		if (percent != NULL) {
			DurationClass time(value.Target->Get_Client()->CurrentTime);	// NAME 2 builder: the target's client time

			if (as_float) {
				value.Float = percent->Get_Value(time);
				value.Flags |= 8;
			} else {
				value.Int = (int)(percent->Get_Value(time) * 100.0f);
				value.Flags |= 4;
			}
		}
	}
}

void MFDInterface::Set_SP_Max(UIMFDValueStruct &value)
{
	AuxDataClass *aux = value.Target->AuxData;	// NAME 2 builder
	if (aux != NULL) {
		const DeltaTemplate<float> *max = Find_Valid<DeltaTemplate<float> >(aux, "MaxShieldPower");	// NAME 2 [max 2]: what it holds
		if (max != NULL) {
			value.Int = (int)max->Value;
			value.IsInt = 1;
		}
	}
}

void MFDInterface::Set_Level(UIMFDValueStruct &value)
{
}

void MFDInterface::Set_Prof(UIMFDValueStruct &value)
{
}

void MFDInterface::Set_Race(UIMFDValueStruct &value)
{
}

void MFDInterface::Set_Vel(UIMFDValueStruct &value)
{
	Vector3 velocity = value.Target->Unknown_2C();
	value.Int = (int)(velocity.Length() * 1000.0f);
	value.Flags |= 4;
}

void MFDInterface::Set_Rel_Vel(UIMFDValueStruct &value)
{
}

PlayerMFDInterface::PlayerMFDInterface(UIViewClass *view, RenderObjClass *robj, const LayerClass &layer)  // NAME 5 thunk confirmed
	: MFDInterface(view, robj, layer, 0)
{
}

void PlayerMFDInterface::One_Time()
{
	MFDInterface::One_Time();
	Items.push_back(new Unknown5C3030Class(this));
	Items.push_back(new UIMFDPositionItemClass(this));
}

PlayerMFDInterface::~PlayerMFDInterface()  // NAME 5 thunk confirmed
{
}

void PlayerMFDInterface::Unknown_90()  // NAME 1 neutral
{
	if (Object != NULL) {
		Set_Type(InfoLines[0], 13);
		Set_Type(InfoLines[1], 5);
	} else {
		Set_Type(InfoLines[0], 0);
		Set_Type(InfoLines[1], 0);
	}
}

TargetMFDInterface::TargetMFDInterface(UIViewClass *view, RenderObjClass *robj, const LayerClass &layer)  // NAME 5 thunk confirmed
	: MFDInterface(view, robj, layer, 1)
{
}

void TargetMFDInterface::One_Time()
{
	MFDInterface::One_Time();
	Items.push_back(new Unknown5C2CD0Class(this));
	Items.push_back(new UIMFDExtendedContextItemClass(this));
}

TargetMFDInterface::~TargetMFDInterface()  // NAME 5 thunk confirmed
{
}

// 0x5BECF0
void TargetMFDInterface::Unknown_90()  // NAME 1 neutral
{
	if (Object != NULL) {
		switch (Object->Type) {
			case OBJECT_TYPE_NPC: case OBJECT_TYPE_PC:
				Set_Type(InfoLines[0], 1);
				Set_Type(InfoLines[1], 3);
				break;
			case OBJECT_TYPE_CAPITAL:
			case OBJECT_TYPE_PLANET:
			case OBJECT_TYPE_ITEM:
			case OBJECT_TYPE_MISSILE:
			case OBJECT_TYPE_NEBULA:
			case OBJECT_TYPE_GATE:
			case OBJECT_TYPE_STARBASE:
			case OBJECT_TYPE_HULK:
			case OBJECT_TYPE_DECO:
			case OBJECT_TYPE_HARVESTABLE:
				Set_Type(InfoLines[0], 1);
				Set_Type(InfoLines[1], 3);
				break;
			default:
				Set_Type(InfoLines[0], 0);
				Set_Type(InfoLines[1], 0);
				break;
		}
	} else {
		Set_Type(InfoLines[0], 0);
		Set_Type(InfoLines[1], 0);
	}
}

/*
**	Notes (MF1, 2026-11-06)
**
**	The client's object runs 0x5BB6C0-0x5BF4B0 (constructor 0x5BB720 first, its strings 'fc_mfd.ini' 0xB82150 before the
**	__FILE__ string 0xB82160). 0x5BD540 (asserts l.879, l.880) calls 0x5BF210 and 0x5BBCF0 calls 0x5BEED0 / 0x5BF190 /
**	0x5BF1D0 / 0x5BF280, the COMDATs that follow 0x5BE4F0-0x5BEE60: a second object's functions could not sit before the
**	first object's COMDATs, so the two subclasses are this file's. Blank lines keep the asserts on their client lines.
*/
static int Unknown_BE5C90[2];  // NAME 1 neutral: unreferenced, nothing shows its use; client 0xBE5C90 in ui_mfd.obj's .bss slot 0xBE5C8C-0xBE5C9C (S 11-14). PLACEMENT: provisional (D137): ui_mfd is the only object before ui_mfd_extended_context
