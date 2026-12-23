// radar_data.cpp: a client object's radar colours (0x7BB1D0-0x7BC030); notes at the end
#include "shared/auxdata/permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include <string>
#include "radar_data.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "gutter_data.h"
#include "client_object_events.h"
#include "..\shared\unknown_signalbase.h"
#include "wwmath.h"
#include "..\shared\g_assert.h"
#include "shared/auxdata/auxdata.h"	// Get_Milliseconds
#include "..\shared\auth_product.h"

















































// @0x7BB1D0
RadarDataClass::RadarDataClass(ClientObjectClass *co) :
	ClientObjectDataClass(co),
	State(0),
	Color(0.0f, 0.5f, 1.0f),
	GroupMember(false)
{


	G_ASSERT(co);
	Update_Gutter_Colors();
	Get_Signal_Map_Instance().Add(co, this, &RadarDataClass::On_Relationship_Changed, PlayerObjectRelationshipChangeEvent());
	Get_Signal_Map_Instance().Add(co, this, &RadarDataClass::On_Group_Changed, ClientGroupEvent());
	Update_Group_Member();
	Update_Color();
}

// @0x7BB450
RadarDataClass::~RadarDataClass()
{
	Get_Signal_Map_Instance().Remove(ClientObject, this, &RadarDataClass::On_Relationship_Changed, PlayerObjectRelationshipChangeEvent());
	Get_Signal_Map_Instance().Remove(ClientObject, this, &RadarDataClass::On_Group_Changed, ClientGroupEvent());
}

// The switch only picks the colours; a bool local says which animation follows it (VC6 threads the flag away: each case jumps straight to its animation, and case 1's copy takes the registers that follow case 2's copy, not its modulo, as the client's does)
// @0x7BB570
void RadarDataClass::Update_Color()
{
	ClientObjectClass *co = Peek_Client_Object();
	SpaceClientClass *client = Peek_Space_Client();
	if (client && co && client->Unknown_74D8B0(co)) {
		Update_Gutter_Colors();
	}

	GutterColorStruct color;
	bool pulse = false;	// NAME 2 builder: state 2 blends the two colours by a triangle wave; the others blink
	switch (State) {
		case 2:
			color = Colors.Target;
			pulse = true;
			break;
		case 1:
		{
			GutterColorStruct c = Colors.Mouse;
			color = c;
			break;
		}
		case 0:
			if (Peek_Client_Object() && Peek_Client_Object()->Is_Rescue_Beacon_Active()) {
				GutterColorStruct c = Colors.JumpStart;
				color = c;
			} else {
				GutterColorStruct c = Colors.NotTarget;
				color = c;
			}
			break;
	}
	if (pulse) {
		float t = (float)fabs((float)(int)(Get_Milliseconds() % 1000) / 1000.0f - 0.5f) * 2.0f;	// NAME 2 builder
		Color.X = (color.second.X - color.first.X) * t + color.first.X;
		Color.Y = (color.second.Y - color.first.Y) * t + color.first.Y;
		Color.Z = (color.second.Z - color.first.Z) * t + color.first.Z;
	} else {
		if ((int)(Get_Milliseconds() % 2000) > 1000) Color = color.first;
		else Color = color.second;
	}
}

// @0x7BB8C0
void RadarDataClass::Unknown_7BB8C0(int state)
{
	if (State != state) {
		GutterDataClass *gutter = Get_Gutter_Data(Peek_Client_Object(), false);
		if (gutter) {
			gutter->Set_Sort_Group(State, state);
		}
		State = state;
	}
}

// @0x7BB910
void RadarDataClass::Update_Group_Member()
{
	SpaceClientClass *client = Peek_Space_Client();





















































	FAIL_IF(!client) return;
	GroupMember = Unknown_70BAC0(client, Peek_Client_Object());
}

// @0x7BB960
void RadarDataClass::Update_Gutter_Colors()
{
	SpaceClientClass *client = Peek_Space_Client();
	FAIL_IF(!client) return;
	Colors = Unknown_70B0A0(client, Peek_Client_Object());
	Peek_Client()->Set_Objects_Changed(true);	// (the inline setter is the one unit after the copy that leaves 0x70AC60 out of line four times in 0x7BB1D0 and once in 0x7BBC00)
}

// @0x7BBA90
void RadarDataClass::On_Relationship_Changed(PlayerObjectRelationshipChangeEvent *event, ClientObjectClass *object)
{




	FAIL_IF(object != Peek_Client_Object()) return;
	Update_Gutter_Colors(); }
// (Update_Gutter_Colors inline: its last GutterColorStruct copy is the out-of-line 0x70AC60, the three before it inline)
// @0x7BBC00
void RadarDataClass::On_Group_Changed(ClientGroupEvent *event, ClientObjectClass *object)
{
	FAIL_IF(object != Peek_Client_Object()) return;
	Update_Gutter_Colors();
	Update_Group_Member();
}

/*
**	Notes
**
**	The client's __FILE__ 0xB9F070. The object runs from 0x7BB1D0 (a PermStringInit static's initialiser at
**	0x7BB180 precedes it) to the callbacks' template members, 0x7BC02B.
*/
