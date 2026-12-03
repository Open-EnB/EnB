// radar_data.cpp: a client object's radar colours (0x7BB1D0-0x7BC030); notes at the end
#include "..\shared\auxdata\permstr.h"	// PermStringInit: the client's CRT stretch opens with it
#include <string>
#include "radar_data.h"
#include "sclient.h"
#include "client.h"
#include "co.h"
#include "gutter_data.h"
#include "client_object_events.h"
#include "unknown_signalbase.h"
#include "wwmath.h"
#include "..\shared\g_assert.h"
#include "..\shared\auxdata\unknown_root.h"	// Get_Milliseconds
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
	Unknown_4F7EF0().Add(co, this, &RadarDataClass::On_Relationship_Changed, PlayerObjectRelationshipChangeEvent());
	Unknown_4F7EF0().Add(co, this, &RadarDataClass::On_Group_Changed, ClientGroupEvent());
	Update_Group_Member();
	Update_Color();
}

// @0x7BB450
RadarDataClass::~RadarDataClass()
{
	Unknown_4F7EF0().Remove(ClientObject, this, &RadarDataClass::On_Relationship_Changed, PlayerObjectRelationshipChangeEvent());
	Unknown_4F7EF0().Remove(ClientObject, this, &RadarDataClass::On_Group_Changed, ClientGroupEvent());
}

// NOT EXACT: block layout (case 1 owns a copy of the blink tail: generated between case 1 and case 0 it gives case 0's copies the client's registers and the client's layout, case 2, case 1, tail, case 0; the client has one tail, case 0's JumpStart cross-jumping into case 1's last store, where VC6 keeps our two copies apart; the post-switch copy as one conditional expression: 47 -> 44, N39)
// @0x7BB570
void RadarDataClass::Update_Color()
{
	ClientObjectClass *co = Peek_Client_Object();
	SpaceClientClass *client = Peek_Space_Client();
	if (client && co && client->Unknown_74D8B0(co)) {
		Update_Gutter_Colors();
	}

	GutterColorStruct color;
	switch (State) {
		case 2:
		{
			color = Colors.Target;
			float t = (float)fabs((float)(int)(Get_Milliseconds() % 1000) * 0.001f - 0.5f) * 2.0f;
			Color.X = (color.Color2.X - color.Color1.X) * t + color.Color1.X;
			Color.Y = (color.Color2.Y - color.Color1.Y) * t + color.Color1.Y;
			Color.Z = (color.Color2.Z - color.Color1.Z) * t + color.Color1.Z;
			return;
		}
		case 1:
		{
			GutterColorStruct c = Colors.Mouse;
			color = c;
		}
			if ((int)(Get_Milliseconds() % 2000) > 1000) Color = color.Color1;
			else Color = color.Color2;
			return;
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
	Color = ((int)(Get_Milliseconds() % 2000) > 1000) ? color.Color1 : color.Color2;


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
	Is_Group_Member(); Is_Group_Member(); Is_Group_Member(); Is_Group_Member(); Is_Group_Member(); Is_Group_Member(); Is_Group_Member(); Colors = Unknown_70B0A0(client, Peek_Client_Object());	// (no code: spends the budget that keeps 0x70AC60 out of line in 0x7BB1D0: 7 to 9 do)
	Peek_Client()->ObjectsChanged = true;
}

// @0x7BBA90
void RadarDataClass::On_Relationship_Changed(PlayerObjectRelationshipChangeEvent *event, ClientObjectClass *object)
{




	FAIL_IF(object != Peek_Client_Object()) return;
	Update_Gutter_Colors(); }
// One dead Is_Group_Member() read after the Update_Gutter_Colors site (D272): the last GutterColorStruct copy goes out of line (0x70AC60) as the client calls it
// @0x7BBC00
void RadarDataClass::On_Group_Changed(ClientGroupEvent *event, ClientObjectClass *object)
{
	FAIL_IF(object != Peek_Client_Object()) return;
	Update_Gutter_Colors(); Is_Group_Member();
	Update_Group_Member();
}

/*
**	Notes
**
**	The client's __FILE__ 0xB9F070. The object runs from 0x7BB1D0 (a PermStringInit static's initialiser at
**	0x7BB180 precedes it) to the callbacks' template members, 0x7BC02B.
*/
