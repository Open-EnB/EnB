// Earth & Beyond client (reconstruction): app\client\ui_class.h, the class select window (the client's
// ui_class.cpp per its asserts; this header's name is provisional, NAME 1). Notes at the end of ui_class.cpp.
#ifndef UI_CLASS_H  // NAME 1 [ui_class.h]: provisional header name for ui_class.cpp
#define UI_CLASS_H

#include "intrface.h"
#include "wwstring.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\wwlib\ini.h"
#include <vector>
#include <string>

class GadgetClass;
class LayerClass;
class LoginTaskClass;
class RenderObjClass;
class FlashingGadgetEvent;
class CharacterViewClass;
class GadgetSlider;

// The class select window (ui_class.cpp's __FILE__; the client's RTTI: the type name of its FlashingGadgetEvent
// callback, 0xB7E308: SignalBaseClass::MemberCallback<GadgetClass,ClassSelectInterface,...>), 0x154 bytes,
// tables 0xAF084C / 0xAF0840 / 0xAF0834
class ClassSelectInterface : public InterfaceMemberClass	// NAME 5: the client's RTTI (0xB7E308)
{
public:
	ClassSelectInterface(UIViewClass *view, LayerClass &layer);	// 0x574710 (charview.cpp's 0x679160, step 3)  // NAME 5 thunk confirmed [view 2 builder, layer 2 builder]: ctor takes (UIViewClass *, LayerClass &), 3 of 12 slots, chance 3.1e-8
	virtual ~ClassSelectInterface();				// 0x575220 (0x5751F0 the deleting one)
	virtual void Update_Render();						// +0x60 0x5754E0 (every frame)  // NAME 5 thunk confirmed; was Unknown_60: 19 of 25 hierarchy slots land, chance 3.7e-20 (FS 2026-12-04); hash-identical to Kill_Clear_Gadget: the code (a per-frame update) chooses
	virtual bool Process_Input(int key);				// +0x68 0x575660 (the events)  // NAME 2 d24 [key 3 agree]: InterfaceMemberClass's / override of the NAME 5 virtual

	void Unknown_577B80();							// 0x577B80
	void Unknown_5779D0();							// 0x5779D0
	private: void Enable_Buttons(bool arg); public:					// 0x5760C0	// NAME 5 thunk probable [arg 1]; was Unknown_5760C0
	void Unknown_576270();							// 0x576270
	private: void Update_Skill_Info(); public: // 0x576360 (0x5779D0 calls it)  // NAME 5 thunk confirmed: the client's anchored thunk 0x414DD0; was Unknown_576360
	void Unknown_5767F0();							// 0x5767F0 (0x5779D0 calls it)
	void Update_Planet_Rotation();							// 0x576AC0 (Unknown_60: the planet and moons turned)	// NAME 3 agree qwen+sonnet; was Unknown_576AC0
	void Unknown_575D50();							// 0x575D50
	void Unknown_577DA0(FlashingGadgetEvent *event, GadgetClass *sender);	// 0x577DA0  // NAME 1: neutral (D10); NAME 1 [sender]: neutral
	void Unknown_575CD0();							// 0x575CD0 (Unknown_60 inlines it)
	void Unknown_5761D0();							// 0x5761D0 (Unknown_5779D0 inlines it)
	void Unknown_576A40();							// 0x576A40 (empty, no code callers)
	void Unknown_576A60();							// 0x576A60 (Unknown_5779D0 inlines it)
	void Unknown_576A80();							// 0x576A80
	void Unknown_577D30();							// 0x577D30 (Unknown_60 inlines it)
	private: void Setup_List_Slider(int count); public:					// 0x577E70 (Update_Skill_Info inlines it: the skills' count)	// NAME 5 thunk confirmed [count 2]; was Unknown_577E70: Setup_List_Slider 8 of 10 role slots land, chance 1.1e-18; hash-tied with Refresh_Scroller_Limit: the code pairs it with Update_List_Slider (LX 2026-12-04)
	private: void Update_List_Slider(); public:							// 0x577EE0 (Unknown_60 inlines it)	// NAME 5 thunk confirmed; was Unknown_577EE0: Update_List_Slider 7 of 9 role slots land, chance 1.2e-16 (LX 2026-12-04)
	void Unknown_577F20();							// 0x577F20 (Unknown_60 inlines it)
	void Unknown_Dialog(const char *name);			// inline (ui_class.cpp): the layer the constructor's four dialog calls go through (0x574710: _Grow out of line with no dead read)  // NAME 1: neutral (no client name; provisional placement: an inline of CharacterViewClass would do the same); NAME 1 [name]: 0x67C920's
	CharacterViewClass *CharacterView;				// +0x84
	LoginTaskClass *LoginTask;						// +0x88
	int CurrentClassIndex;									// +0x8C	// NAME 3 agree qwen+sonnet; was Unknown8C
	GadgetClass *Buttons[14];						// +0x90
	RefCountPtr<RenderObjClass> Models[7];			// +0xC8
	float CurrentPlanetAngle;								// +0xE4 (20.0f)	// NAME 3 agree qwen+sonnet; was UnknownE4
	float TargetPlanetAngle;								// +0xE8 (20.0f)	// NAME 3 agree qwen+sonnet; was UnknownE8
	float PlanetTurnTimeLeft;								// +0xEC (the planet turn's time left, 1.0f at its start: 0x5779D0, 0x576AC0)	// NAME 3 agree qwen+sonnet; was UnknownEC
	float MoonAngle;								// +0xF0 (the moons' turn, 0.33 per second: 0x576AC0)	// NAME 3 agree qwen+sonnet; was UnknownF0
	GadgetClass *SkillGadgets[8];					// +0xF4
	std::vector<std::string> Descriptions;			// +0x114
	std::vector<std::string> SkillDescriptions;		// +0x124
	GadgetClass *Slider;							// +0x134
	int SliderValue;								// +0x138
	struct FlagsStruct {	// NAME 1: neutral (D10): +0x13C..+0x141 as one sub-object with its own constructor: the client stores Slider / SliderValue before the constructor's EH state 3 and these after it (B8)
		FlagsStruct() : Unknown13C(false), Unknown13D(false), Unknown13E(false), Unknown13F(false), Unknown140(false), Unknown141(false) {}
		bool Unknown13C;							// +0x13C
		bool Unknown13D;							// +0x13D
		bool Unknown13E;							// +0x13E
		bool Unknown13F;							// +0x13F
		bool Unknown140;							// +0x140
		bool Unknown141;							// +0x141
	} Flags;									// +0x13C  // NAME 1: neutral (D10)
	INIClass INI;									// +0x144
};

typedef ClassSelectInterface Unknown574710InterfaceClass;	// NAME 1 [Unknown574710InterfaceClass]: transition alias

#endif // UI_CLASS_H
