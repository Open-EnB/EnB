// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\gd_gauge.h (the client's own string: the assert '!Gauge' of
**	0x669680 names it, line 69; gd_gauge.cpp's asserts are '!obj_name[size]' l.65 / l.157 and '!Current.Gauge' l.101)
**
**	The gauge gadgets: a bar of a screen's model whose texture is scrolled to a value of 0..1.
**	GaugeGadget (table 0xAFA1AC, 43 slots, 0x6C bytes, constructor 0x669570): the model gadget without a scene
**	(gd_uimesh.h) over the mesh's sub-object named by sprintf(format, 0), with slots +0xA4 / +0xA8 that set the
**	value. DelayGaugeGadget (table 0xAFA280, 0x88 bytes, constructor 0x669A30) adds the sub-object
**	sprintf(format, 1): a second bar that runs after the first one's value (an AccelClass).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef GD_GAUGE_H
#define GD_GAUGE_H

#include "gd_uimesh.h"
#include "..\shared\accel.h"
#include "..\shared\uvcontrl.h"
#include "..\shared\g_assert.h"

class RenderObjClass;
class Vector3;






























// One bar (8 bytes): the UV controller of its texture and the value it shows (-1: none yet). Whoever owns it
// deletes the controller before the bar goes (the assert).
struct GaugeBarStruct  // NAME 1: neutral (D10): what it holds
{
	GaugeBarStruct() : Gauge(NULL), Value(-1.0f) {}




	~GaugeBarStruct()
	{
		G_ASSERT(!Gauge);
	}

	UVControllerClass *Gauge;							// +0x00 (G_ASSERT '!Gauge' l.69, '!Current.Gauge')  // NAME 5 assert: gd_gauge.h l.69
	float Value;										// +0x04 (0..1; the texture's V offset is 0.46 of it)  // NAME 1: what slots +0xA4 / +0xA8 store
};

// A gauge (0x6C bytes, table 0xAFA1AC): ui_faction.cpp's love / hate bars, skill_render.cpp's 'REACTOR_BAR1'
class GaugeGadget : public UIMeshGadgetClass  // NAME 5 thunk confirmed; was GaugeGadgetClass: 3 of 6 slots land, chance 6e-07 (FS 2026-12-04)
{
public:
	GaugeGadget(RenderObjClass *mesh, const char *format);	// 0x669570 (the sub-object sprintf(format, 0), or the mesh itself without a format)  // NAME 5 thunk confirmed [mesh 2, format 2]
	protected: virtual ~GaugeGadget(); public:						// +0x00 0x6696E0 (deleting 0x6696B0)  // NAME 5 thunk confirmed
	virtual RenderObjClass *Get_Flash_Model(Vector3 *position, float *frame, bool indicator);	// +0x24 0x669760 (the base's, only with the indicator)  // NAME 2 builder [position 2, frame 2, indicator 2]: GadgetClass's; was Unknown_24
	virtual void Change_Render_Obj(RenderObjClass *robj);	// +0x94 0x669790 (G_ASSERT '!Current.Gauge' l.101: the bar's UV controller made, the value 0)  // NAME 5 thunk confirmed [robj 2]; was Set_Render_Obj: NS2 2026-12-04: +0x94 family RenderObjGadgetClass / GaugeGadget / TextEditorGadget, 3 of 3 members land, chance 3.9e-10
	virtual bool Update_Render(float value);				// +0xA4 0x6698C0 (clamped to 0..1; false without a bar or when it is the value already)  // NAME 5 thunk confirmed [value 2]; was Set_Value: NS2 2026-12-04: +0xA4 family GaugeGadget / DelayGaugeGadget / PowerGaugeClass, 3 of 3 members land, chance ~1.4e-7
	virtual float Force_Value(float value);				// +0xA8 0x669990 (clamped to 0..1 and stored, shown or not; returns it)  // NAME 2: what it does; NAME 1 [value]: what it stores
	float Get_Value() { return(Current.Value); }		// (inline: ui_power.cpp's 0x5DCBE0 loads it through the FPU)  // NAME 3 agree qwen+sonnet: what it returns
	bool Does_Exist() const { return(Exists); }		// (inline: ui_power.cpp reads the flag through it; 0x5DBFC0 / 0x5DC4A0 are exact without inline_depth so)  // NAME 2 builder: what it tells
	bool Exists;										// +0x60 (the sub-object found: Change_Render_Obj sets it, the slots test it)  // NAME 2: as ui_experience.cpp's bars'
	GaugeBarStruct Current;								// +0x64 (G_ASSERT '!Current.Gauge')  // NAME 2 builder: the assert's
};

// A gauge with a second bar that follows the value (0x88 bytes, table 0xAFA280): ui_power.cpp's three
class DelayGaugeGadget : public GaugeGadget  // NAME 5 thunk confirmed; was TrailGaugeGadgetClass: 3 of 5 slots land, chance 2e-8 over 6 names (NS2 2026-12-04)
{
public:
	DelayGaugeGadget(RenderObjClass *mesh, const char *format);	// 0x669A30 (G_ASSERT '!obj_name[size]' l.157: the sub-object sprintf(format, 1))  // NAME 3 agree qwen+sonnet [mesh 1 neutral, format 1 neutral]: the base's
	protected: virtual ~DelayGaugeGadget(); public:					// +0x00 0x669BD0 (deleting 0x669BA0)  // NAME 5 thunk confirmed
	virtual bool Update_Render(float value);				// +0xA4 0x669C70 (the base's, then the second bar a step after it: every frame)  // NAME 5 thunk confirmed [value 2]; was Set_Value: NS2 2026-12-04: +0xA4 family GaugeGadget / DelayGaugeGadget / PowerGaugeClass, 3 of 3 members land, chance ~1.4e-7
	virtual float Force_Value(float value);				// +0xA8 0x669E70 (both bars at once; ui_power.cpp's 0x5DC390 passes 0)  // NAME 1 [value]: the base's

	GaugeBarStruct Trail;								// +0x6C (the second bar)  // NAME 3 agree qwen+sonnet: neutral (D10): what it does
	AccelClass TrailAccel;								// +0x74 (0x10 bytes: the second bar's value on its way to the first's)  // NAME 3 agree qwen+sonnet: its type and whose it is
	float TrailOffset;									// +0x84 (zero; added to the second bar's value)  // NAME 3 agree qwen+sonnet: what 0x669C70 does with it
};

#endif
