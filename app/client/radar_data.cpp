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
unsigned int Get_Milliseconds();				// 0x4A3B40, the aux-data clock	// NAME 5 thunk probable; was Unknown_Get_Ticks
#include "..\shared\auth_product.h"

















































// @0x7BB1D0
RadarDataClass::RadarDataClass(ClientObjectClass *co) :
	ClientObjectDataClass(co),
	Unknown08(0),
	Color(0.0f, 0.5f, 1.0f),
	Unknown78(false)
{


	G_ASSERT(co);
	Unknown_7BB960();
	Unknown_4F7EF0().Add(co, this, &RadarDataClass::On_Relationship_Changed, PlayerObjectRelationshipChangeEvent());
	Unknown_4F7EF0().Add(co, this, &RadarDataClass::Unknown_7BBC00, ClientGroupEvent());
	Unknown_7BB910();
	Unknown_7BB570();
}

// @0x7BB450
RadarDataClass::~RadarDataClass()
{
	Unknown_4F7EF0().Remove(ClientObject, this, &RadarDataClass::On_Relationship_Changed, PlayerObjectRelationshipChangeEvent());
	Unknown_4F7EF0().Remove(ClientObject, this, &RadarDataClass::Unknown_7BBC00, ClientGroupEvent());
}

// NOT EXACT: block layout (case 1 owns a copy of the blink tail: generated between case 1 and case 0 it gives case 0's copies the client's registers and the client's layout, case 2, case 1, tail, case 0; the client has one tail, case 0's JumpStart cross-jumping into case 1's last store, where VC6 keeps our two copies apart)
// @0x7BB570
void RadarDataClass::Unknown_7BB570()
{
	ClientObjectClass *co = Peek_Client_Object();
	SpaceClientClass *client = Peek_SClient();
	if (client && co && client->Unknown_74D8B0(co)) {
		Unknown_7BB960();
	}

	GutterColorStruct color;
	switch (Unknown08) {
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
			if (Peek_Client_Object() && Peek_Client_Object()->Unknown_700860()) {
				GutterColorStruct c = Colors.JumpStart;
				color = c;
			} else {
				GutterColorStruct c = Colors.NotTarget;
				color = c;
			}
			break;
	}
	if ((int)(Get_Milliseconds() % 2000) > 1000) Color = color.Color1;
	else Color = color.Color2;

}

// @0x7BB8C0
void RadarDataClass::Unknown_7BB8C0(int state)
{
	if (Unknown08 != state) {
		GutterDataClass *gutter = Get_Gutter_Data(Peek_Client_Object(), false);
		if (gutter) {
			gutter->Set_Sort_Group(Unknown08, state);
		}
		Unknown08 = state;
	}
}

// @0x7BB910
void RadarDataClass::Unknown_7BB910()
{
	SpaceClientClass *client = Peek_SClient();





















































	FAIL_IF(!client) return;
	Unknown78 = Unknown_70BAC0(client, Peek_Client_Object());
}

// @0x7BB960
void RadarDataClass::Unknown_7BB960()
{
	SpaceClientClass *client = Peek_SClient();
	FAIL_IF(!client) return;
	Get_Unknown78(); Get_Unknown78(); Get_Unknown78(); Get_Unknown78(); Get_Unknown78(); Get_Unknown78(); Get_Unknown78(); Colors = Unknown_70B0A0(client, Peek_Client_Object());	// (no code: spends the budget that keeps 0x70AC60 out of line in 0x7BB1D0: 7 to 9 do)
	Peek_Client()->ObjectsChanged = true;
}

// @0x7BBA90
void RadarDataClass::On_Relationship_Changed(PlayerObjectRelationshipChangeEvent *event, ClientObjectClass *object)
{




	FAIL_IF(object != Peek_Client_Object()) return;
	Unknown_7BB960(); }
// NOT EXACT: inline budget (the client calls GutterColorStruct::operator= 0x70AC60 for the last of the four, ours inlines all four)
// @0x7BBC00
void RadarDataClass::Unknown_7BBC00(ClientGroupEvent *event, ClientObjectClass *object)
{
	FAIL_IF(object != Peek_Client_Object()) return;
	Unknown_7BB960();
	Unknown_7BB910();
}

/*
**	Notes
**
**	The client's __FILE__ 0xB9F070. The object runs from 0x7BB1D0 (a PermStringInit static's initialiser at
**	0x7BB180 precedes it) to the callbacks' template members, 0x7BC02B.
*/
