// Earth & Beyond client (reconstruction): an interface with a gauge of the avatar's height (client 0x515640-0x515A53).
// File PROVISIONAL (D137): see unknown_515640.h.
#include "unknown_515640.h"
#include "client.h"

// @0x515640
HeightGaugeInterfaceClass::HeightGaugeInterfaceClass(UIViewClass *view, SceneClass *scene) :
	InterfaceMemberClass(view, scene),
	Gauge(NULL)
{
}

// @0x5157A0
HeightGaugeInterfaceClass::~HeightGaugeInterfaceClass()
{
	if (Gauge != NULL) {
		delete Gauge;
		Gauge = NULL;
	}
}

// @0x515840
void HeightGaugeInterfaceClass::Activate()
{
	Gauge = new GaugeClass(View, Vector4(0.0f, 0.6f, 0.0f, 1.0f), Vector2(0.96f, 0.1f), Vector2(0.03f, 0.3f), 1, 2.4f);
	InterfaceMemberClass::Activate();
}

// @0x515930
void HeightGaugeInterfaceClass::Deactivate()
{
	if (Gauge != NULL) {
		delete Gauge;
		Gauge = NULL;
	}
	InterfaceMemberClass::Deactivate();
}

// @0x515980
void HeightGaugeInterfaceClass::Update_Render()
{
	ClientObjectClass *avatar = Client->Get_Avatar();	// NAME 2 builder: holds Client->Get_Avatar()
	if (Gauge != NULL && avatar != NULL) {
		float low = Client->ZBand.X;	// NAME 2 builder: holds Client->ZBand.X
		float high = Client->ZBand.Y;	// NAME 2 builder: holds Client->ZBand.Y
		float t = (avatar->Get_World_Position().Z - low) / (high - low);	// NAME 1 neutral
		Gauge->Set_Level(1.0f - t, 0.0f);
	}
}
