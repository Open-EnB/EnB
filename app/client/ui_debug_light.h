// Earth & Beyond client (reconstruction): app\client\ui_debug_light.h, the space lights panel (its model 'light01a',
// 'fa_light01a.ini'): the editor of the sector's light rig (OrbitalManagerClass's [LIGHTS] / [PICKER], light_sector%04d.ini).
// No string names the file: ui_debug_light.cpp and this header are interim names (D137), the object 0x586240-0x587530
// (its guarded <string> id 0x5874F0 and the two deleting-destructor thunks after it; ViewUnknown34MessageStruct's
// constructor 0x587540 opens the message box's object).
#ifndef UI_DEBUG_LIGHT_H  // NAME 2 builder [ui_debug_light.h]; was unknown_586240.h: by convention from its class DebugLightInterface (thunk order) and its place in retail's object order (between ui_cpit_inv and ui_dynamicwindow)
#define UI_DEBUG_LIGHT_H

#include "ui_chat_panel_base.h"
#include "vector3.h"

class UIAvatrPullClass;		// unknown_585920.cpp's pull (0x10 bytes)

// The space lights panel (0x1AC bytes; constructor 0x586240 over ui_chat_panel_base.cpp's 0x56D280, tables 0xAF1020 /
// 0xAF1014 / 0xAF1008; no caller of the constructor in the client: a debug panel, as ui_starbase.cpp's lights panel
// 0x646170). Five lights, as OrbitalManagerClass's [LIGHTS]: key, reverse key, camera, reverse camera, ambient (its buttons'
// texts 'key_light01a' .. 'ambient_light01a'). The pad's colour and point and the four sliders go straight into the
// main view's OrbitalManagerClass; 'save' writes light_sector%04d.ini, 'exit' puts back what was read.
class DebugLightInterface : public ChatPanelUIBase  // NAME 5 thunk confirmed; was UISpaceLightsClass: 9 of 16 slots land, chance 2.4e-18 over 1.29M (NS 2026-12-04)
{
public:
	DebugLightInterface(SpaceClientClass *client);				// 0x586240 (deleting 0x5862E0)  // NAME 3 agree qwen+sonnet [client 3 agree]: the base's
	virtual ~DebugLightInterface();						// 0x586310  // NAME 5 thunk confirmed
	virtual void One_Time();							// +0x54 0x5863D0 ('light01a': seven buttons, four sliders, the pad; Escape_Text)  // NAME 5 thunk confirmed; was Unknown_54: 6 of 8 hierarchy slots land, chance 4.6e-9 (FS 2026-12-04); hash-identical to Use_Time: the code (the base calls the set-up slot +0x10, MFDInterface's is a set-up body) chooses
	virtual void Activate();							// +0x58 0x586720 (activated: the lights read, light 0)  // NAME 2 d24: override of the NAME 5 virtual
	virtual void Deactivate();							// +0x5C 0x5867B0 (InterfaceMemberClass's when Active)	// NAME 5 thunk confirmed; was Unknown_5C: override of the slot the rows name (0x40182F, 0x403D5A, 0x40508D)
	virtual void Update_Render();							// +0x60 0x5867D0 (every frame: the sliders, the pad)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);					// +0x68 0x586800 (1 exit: the lights put back; 2 save; 3-7 a light chosen)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual
	void Set_Defaults();								// 0x5868D0 (the defaults: 0.5, the offsets 0.95)	// NAME 3 agree qwen+sonnet; was Unknown_5868D0
	void Unknown_586940();								// 0x586940 (the lights read from the main view's OrbitalManagerClass)  // NAME 1 neutral
	void Save_Lights();								// 0x586A70 (the lights saved: OrbitalManagerClass 0x4F3EF0; inlined into 0x586800)	// NAME 3 agree qwen+sonnet; was Unknown_586A70
	void Restore_Lights();								// 0x586AA0 (key 1: the lights read again and put back)	// NAME 3 agree qwen+sonnet; was Unknown_586AA0
	void Update_Sliders();								// 0x586B90 (the sliders into the current light)	// NAME 3 agree qwen+sonnet; was Unknown_586B90
	void Select_Light(int key);						// 0x586D90 (light key - 3 chosen: the sliders, the pad, the buttons' flash)  // NAME 3 agree qwen+sonnet [key 3 agree]; was Unknown_586D90: what 0x586800 passes
	void Update_Color_Pad();								// 0x586F60 (the colour pad dragged)	// NAME 3 agree qwen+sonnet; was Unknown_586F60
	void Set_Pull_Position(Vector3 point);					// 0x587310 (the pull placed at a pad point, the colour read)  // NAME 3 agree qwen+sonnet [point 3 agree]; was Unknown_587310: neutral

	GadgetClass *Buttons[7];							// +0xA0 'exit', 'save', 'light00' .. 'light04'  // NAME 3 agree qwen+sonnet: neutral
	GadgetSlider *Slider[4];							// +0xBC (the offset's X, Y, Z; the intensity)  // NAME 3 agree qwen+sonnet: as the starbase's lights panel
	float SliderValue[4];								// +0xCC (the values last seen: 0x586B90 compares them)  // NAME 3 agree qwen+sonnet: as the starbase's lights panel
	UIAvatrPullClass *Pull;								// +0xDC (the colour pad and its pull)  // NAME 3 agree qwen+sonnet: its class's
	int Current;										// +0xE0 (the light chosen; -1 from the constructor)  // NAME 3 agree qwen+sonnet: as the starbase's lights panel
	float Intensity[5];									// +0xE4 (OrbitalManagerClass's [LIGHTS] I)  // NAME 3 agree qwen+sonnet: neutral
	Vector3 Color[5];									// +0xF8 ([LIGHTS] R, G, B: from the pad)  // NAME 3 agree qwen+sonnet: neutral
	Vector3 Position[5];								// +0x134 ([PICKER]: the pad points)  // NAME 3 agree qwen+sonnet: neutral
	Vector3 Offset[5];									// +0x170 ([LIGHTS] X, Y, Z, kept 0.95 up: the sliders' range 0 .. 1.9)  // NAME 3 agree qwen+sonnet: neutral
};

#endif // UI_DEBUG_LIGHT_H
