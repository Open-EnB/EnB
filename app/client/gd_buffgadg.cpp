// Earth & Beyond client (reconstruction): app\client\gd_buffgadg.cpp, the buff gadget (the client's file per its
// asserts, 'e:\build\beta\G\app\Client\gd_buffgadg.cpp' at 0xB8CEF0). Notes at the end of the file.
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <string>
#include <vector>
#include <algorithm>
#include "gd_buffgadg.h"
#include "client.h"
#include "rendobj.h"
#include "fontmanager.h"
#include "buff_database.h"
#include "..\shared\g_assert.h"
#include "shared/duration.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\..\wwmath\vector2.h"

static DurationClass Pulse_Time(30);	// 0xBE5FA0 (seconds; initialised by 0x665150): the last seconds of a buff pulse  // NAME 2 builder; was PulseTime: order-fit (bssorder: the client puts it before Get_Element's guard 0xBE5FA8, 3 variables; a weak tiebreak); (NAME 3): what 0x665F20 does with it
static float PulseSpeedMax = 15.0f;	// 0xB8CEC4  // NAME 1: what 0x665F20 clamps with it
static float PulseSpeedMin = 3.0f;	// 0xB8CEC8  // NAME 1: what 0x665F20 clamps with it
// 0x665180
BuffDataClass::BuffDataClass() : IsPermanent(false), RemovalTime(0)
{
}
// 0x6651C0
void BuffDataClass::Set_Scrub_Type_Name(const std::string &name)
{
	ScrubTypeName = name;
}

// 0x665340
void BuffDataClass::Set_Is_Permanent(bool permanent)
{
	IsPermanent = permanent;
}

// 0x665360
void BuffDataClass::Set_Buff_Removal_Time(const DurationClass &time)
{
	RemovalTime = time;
}

// 0x665390
void BuffDataClass::Add_Element(const BuffDataClass::ElementDataStruct &element)
{
	Elements.push_back(element);
}

// 0x665630
unsigned int BuffDataClass::Get_Element_Count() const
{
	return Elements.size();
}

// 0x665670
int BuffDataClass::Get_Active_Count() const
{
	int count = 0;
	for (std::vector<BuffDataClass::ElementDataStruct>::const_iterator it = Elements.begin(); it != Elements.end(); ++it) {  // NAME 2 builder
		if (it->IsActive) {
			count++;
		}
	}
	return count;
}























// (exact since 0x665940's expiry goes through DurationClass(__int64): the static element's zero expiry stores ebx twice)
// 0x6656A0
const BuffDataClass::ElementDataStruct &BuffDataClass::Get_Element(unsigned int index) const
{
	FAIL_IF(index >= Elements.size()) {
		static BuffDataClass::ElementDataStruct empty_element("", "", 0, 0, false);  // NAME 2 builder; was empty: order-fit (bssorder: the client puts it and Pulse_Time before its guard, 3 variables; a weak tiebreak)
		return empty_element;
	}
	return Elements[index];
}

// 0x665940: copy both names and initialize the expiration from its signed millisecond count
BuffDataClass::ElementDataStruct::ElementDataStruct(const std::string &source_entity, const std::string &source_object, int magnitude, const DurationClass &expiration_time, bool is_active) :
	SourceEntity(source_entity), SourceObject(source_object), ExpirationTime(expiration_time.Time), Magnitude(magnitude), IsActive(is_active)
{

}

// The elements' order (0x667950): the active first, then the larger magnitude, the later expiry, the names
struct BuffElementSortClass	// NAME 3 agree qwen+sonnet: neutral (D10)
{
	bool operator()(const BuffDataClass::ElementDataStruct &first_element, const BuffDataClass::ElementDataStruct &second_element) const // NAME 2 builder [first_element 2, second_element 2]
	{
		if (first_element.IsActive != second_element.IsActive) {
			return first_element.IsActive;
		}
		if (first_element.Magnitude != second_element.Magnitude) {
			return first_element.Magnitude > second_element.Magnitude;
		}
		if (first_element.ExpirationTime.Time != second_element.ExpirationTime.Time) {
			return first_element.ExpirationTime.Time > second_element.ExpirationTime.Time;
		}
		int entity_order = stricmp(first_element.SourceEntity.c_str(), second_element.SourceEntity.c_str()); // NAME 2 builder
		if (entity_order < 0) {
			return true;
		}
		else if (entity_order > 0) {
			return false;
		}
		return stricmp(first_element.SourceObject.c_str(), second_element.SourceObject.c_str()) < 0;
	}
};

// 0x665A10
void BuffDataClass::Sort_Elements()
{
	std::sort(Elements.begin(), Elements.end(), BuffElementSortClass());
}
















// 0x665A40
BuffGadgetClass::BuffGadgetClass(ClientClass *client, BuffInfoClass *buffinfo, const BuffDataClass &info, RenderObjClass *robj, RenderObjClass *bar_model, LayerClass &layer) :
	Unknown_671300Class(robj, bar_model, layer, 0, 0, 3),
	BuffInfo(buffinfo),
	IsHovered(false),
	Unknown_B8(0),
	Unknown_BC(0),
	TooltipText(""),
	Client(client)
{
	Unknown60 &= ~3;
	BuffCount = Create_NEW(new FontSys("BuffCount", 0, 0));
	G_ASSERT(BuffCount);
	G_ASSERT(robj);
	if (robj) {
		robj->Add_Sub_Object(BuffCount.Peek());
	}
	Update_Info(info, Client->Get_Time());
	Unknown_666570();
	Set_ToolTip(TooltipText.c_str());
}



// 0x665D60
BuffGadgetClass::~BuffGadgetClass()
{
	RenderObjClass *robj = Peek_Render_Obj();
	G_ASSERT(robj);
	if (robj) {
		robj->Remove_Sub_Object(BuffCount.Peek());
	}
}

// 0x665F20
void BuffGadgetClass::On_Frame_Update()
{
	float frame_time = (float)WW3D::Get_Frame_Time();
	frame_time /= 1000.0f;
	DurationClass now(Client->CurrentTime);  // NAME 2 builder
	DurationClass left(0);
	if (!Unknown_666470()) {
		left = Info.RemovalTime - now;
	}
	if (!Info.IsPermanent && Unknown_B8 > Unknown_BC) {
		Unknown_BC += frame_time;
		if (Unknown_BC > Unknown_B8) {
			Unknown_BC = 0;
			Unknown_B8 = 0;
			Set_Opacity(1.0f);
		} else {
			Set_Opacity(Unknown_BC / Unknown_B8);
		}
	} else if (!Info.IsPermanent && left < DurationClass(Pulse_Time.Time * 1000)) {
		float speed = (DurationClass(Pulse_Time.Time * 1000) - left).Get() * 0.0005f;  // NAME 2 builder
		if (speed < PulseSpeedMin) {
			speed = PulseSpeedMin;
		} else if (speed > PulseSpeedMax) {
			speed = PulseSpeedMax;
		}
		Unknown_BC += (int)speed * frame_time;
		Set_Opacity((float)((cos(Unknown_BC) + 1.0) * 0.5));
	} else {
		Set_Opacity(1.0f);
		Unknown_B8 = 0;
		Unknown_BC = 0;
	}
	if (UVController != NULL && IsScrolling) {
		ScrollTime += frame_time;
		UVController->Set_UV_Offset(Vector2(ScrollTime, 0));
	}
}

// 0x6661F0
bool BuffGadgetClass::Update_Info(const BuffDataClass &info, const DurationClass &now)
{
	bool was_permanent = Info.IsPermanent;
	unsigned int old_count = Info.Elements.size();
	unsigned int count = info.Elements.size();
	bool grew = count > old_count;
	const DurationClass &old_removal = Info.RemovalTime;	// NAME 2 [old_removal 2]: the time at +0xA0 before Info is replaced
	bool later = info.RemovalTime > now && !was_permanent && info.RemovalTime > old_removal;	// NAME 2 [later 2]: the new time exceeds both
	Info = info;
	Unknown_666570();
	if (!IsHovered) {
		Set_ToolTip(TooltipText.c_str());
	}
	if (!was_permanent && Info.RemovalTime != info.RemovalTime) {
		Unknown_B8 = 0;
		Unknown_BC = 0;
	}
	int active = 0;
	for (std::vector<BuffDataClass::ElementDataStruct>::const_iterator it = info.Elements.begin(); it != info.Elements.end(); ++it) {  // NAME 2 builder
		if (it->IsActive) {
			active++;
		}
	}
	char text[12];
	if (count <= 1) {
		strcpy(text, "");
	} else {
		_snprintf(text, sizeof(text), "%u", count);
	}
	BuffCount->Change_Text(text, 0);
	return grew || later;
}

// 0x666440
void BuffGadgetClass::Unknown_666440(bool unknown)
{
	Unknown_B8 = 1.0f;
	Unknown_BC = 0;
}

// 0x666470
bool BuffGadgetClass::Unknown_666470()
{
	if (Info.IsPermanent) {
		return false;
	}
	if (Info.RemovalTime == 0) {
		return true;
	}
	return Client->Get_Time().Time > Info.RemovalTime.Time;
}

// 0x6664E0
void BuffGadgetClass::Unknown_6664E0(bool on)
{
	if (on != IsHovered) {
		IsHovered = on;
		if (on) {
			IsTooltipQuick = true;
			if (BuffInfo != NULL) {
				Set_ToolTip(BuffInfo->AltToolTip);
			}
		} else {
			IsTooltipQuick = false;
			if (BuffInfo != NULL) {
				Set_ToolTip(TooltipText.c_str());
			}
		}
	}
}

// 0x666570
void BuffGadgetClass::Unknown_666570()
{
	TooltipText = "";
	if (BuffInfo != NULL) {
		TooltipText += BuffInfo->ToolTip;
	}
	std::string type = Info.Get_Scrub_Type_Name();
	if (type.length() != 0) {
		if (TooltipText.length() != 0) {
			TooltipText += "\n";
		}
		TooltipText += std::string("(") + type + ")";
	}
	unsigned int count = Info.Get_Element_Count();
	for (unsigned int i = 0; i < count; i++) {
		const BuffDataClass::ElementDataStruct &element = Info.Get_Element(i);  // NAME 2 builder
		TooltipText += "\n ";
		if (element.IsActive) {
			TooltipText += '+';
		} else {
			TooltipText += ' ';
		}
		if (element.SourceEntity.length() == 0) {
			TooltipText += "(unknown)";
		} else {
			TooltipText += element.SourceEntity;
		}
		TooltipText += ": ";
		TooltipText += element.SourceObject;
	}
}

/*
**	Notes (GADG, 2026-11-04)
**
**	The client's object 0x665150-0x666441 and on (gd_buffgadg.obj: its __FILE__ 'e:\build\beta\G\app\Client\gd_buffgadg.cpp'
**	at 0xB8CEF0; FAIL_IF 'index >= Elements.size()' on line 94, G_ASSERT 'BuffCount' / 'robj' on 166 / 167, 'robj' on
**	182), linked after gd_attrb_skills.cpp (whose static's initialiser is 0x665120). First Pulse_Time's initialiser
**	0x665150 (too short to count), then BuffDataClass's members 0x665180-0x665A10 (the element constructor 0x665940
**	between them, inlined into 0x6656A0's static), the gadget's constructor 0x665A40, its deleting destructor 0x665D30
**	and destructor 0x665D60, slot +0xAC 0x665F20, 0x6661F0, 0x666440, 0x666470 (the buff is over), 0x6664E0 (the
**	alternative tooltip) and 0x666570 (the tooltip text: the BuffInfoClass's tool tip, '(type)', then a line per element),
**	then the template instances. The COMDATs this file brings that match: Get_Scrub_Type_Name 0x6669D0, the info's vector
**	constructor / operator= 0x666B50 / 0x666B80, the element vector's _Ufill / _Ucopy / fill / copy_backward / _Destroy
**	(0x666EE0 / 0x666E90 / 0x666F20 / 0x6670A0 / 0x561BD0), BuffDataClass::ElementDataStruct::operator= 0x667300, std::sort's _Sort_0 /
**	_Sort / _Unguarded_insert 0x667540 / 0x667B60 / 0x667D20 and the order BuffElementSortClass 0x667950.
**
**	The order compares MillisecondsClass::Time. At 0x6661F0 the client computes 'grew' before comparing the new
**	RemovalTime with now and the previous time. It tests Info.RemovalTime against info.RemovalTime again after assignment.
**	RenderObjGadgetClass::Set_Opacity takes a float (0x665F20 passes the pulse 0..1; ro_funcs.cpp's 0x496240 'opacity').
**	0x666570 appends '+' or ' ' through an if / else (the client's two pushes before one call: the tails merged; a ?:
**	gives neg / sbb). Not matching, the same residue each time: the element's copies 0x665940, its implicit copy
**	constructor 0x667A60 and _Construct 0x667230 call basic_string::assign where ours inlines it.
*/
