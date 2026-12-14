// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location assumed: e:\build\beta\G\app\Client\slot_data.h, after slot_data_render.cpp's asserts' 'sd' and the
**	client's RTTI (.?AVSlotDataClass@@, 0xB8A5C8). The client holds no string of this header.
**
**	What a slot's data derives from: constructor 0x6A7420, destructor 0x6A7530 (deleting 0x6A7500), table 0xAFD758 and, for its
**	RefCountClass at +0x18, 0xAFD74C (inv_manu_render.cpp reads it through this header: its own stand-in went).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __SLOT_DATA_H
#define __SLOT_DATA_H

#include <vector>
#include "refcount.h"
#include "ui_cpit.h"
#include "..\shared\unknown_signalbase.h"

class InvDataClass;
class SkillDataClass;


class SlotDataEventDataChange	// NAME 5: the client's RTTI, 0xB8A690
{
public:
	SlotDataEventDataChange(int value) : Value(value) {}
	int Value;															// +0x00 2 or 1: Unknown_20's answer  // NAME 3 agree qwen+sonnet: describes what it does
};

class SlotDataClass : public ObjectWatchClass, public RefCountClass	// NAME 5: the client's RTTI, 0xB8A5C8
{
public:
	SlotDataClass(SpaceClientClass *client);								// 0x6A7420  // NAME 2 builder [client]: the assert's Get_Client()
	virtual ~SlotDataClass();										// +0x00 0x6A7530
	virtual void Unknown_Watch_0C();								// +0x0C 0x6A76A0
	virtual InvDataClass *Unknown_10() { return(0); }			// +0x10 0x6A46A0
	virtual SkillDataClass *Unknown_14() { return(0); }		// +0x14 0x688660
	virtual bool Unknown_18() = 0;								// +0x18
	protected: virtual AuxDataClass *Get_Aux_Data() = 0; public:				// +0x1C  // NAME 5 thunk confirmed; was Unknown_1C: returns the aux root the slot data's lists hang on; protected: the name hits the thunk order only so, at SkillDataClass's 0x6A4EE0 and InvDataClass's 0x6889F0 (joint chance 8.4e-7)
	virtual bool Unknown_20() = 0;								// +0x20
	virtual void Clear_Data();										// +0x24 0x6A7A40	// NAME 5 thunk confirmed; was Unknown_24

	bool Unknown_6A7730();											// 0x6A7730
	void Unknown_6A7860();											// 0x6A7860
	int Unknown_6A7990();											// 0x6A7990 (ShownSlots' size)  // NAME 1 neutral [Unknown_6A7990]: the shown slots' count; its name is the thunk order's
	int Unknown_6A79C0(unsigned int index);					// 0x6A79C0  // NAME 3 agree qwen+sonnet [index]: neutral
	int Unknown_6A7A00(unsigned int index);					// 0x6A7A00  // NAME 3 agree qwen+sonnet [index]: neutral
	static SignalMap &Signal() { return(Get_Signal_Map()); }	// device (D302): inline-layer, holds 0x630490	// (ui_slot_scut.cpp: an inline layer with no code of its own)  // NAME 2 builder: what it returns
	protected: static SignalMap &Get_Signal_Map(); friend class SlotDataInterface; friend class GadgetInvSlider; public:	// 0x6A7AB0 (the function-local static 0xBE6688)	// NAME 5 thunk probable; was Unknown_6A7AB0

	SpaceClientClass *Get_Client() { return(Client); }					// NAME 3 agree qwen+sonnet: skill_data.cpp's FAIL_IF
	AuxDataClass *Peek_Aux_Data() const { return(AuxData); }	// NAME 2 builder: skill_data.cpp's FAIL_IF

	SpaceClientClass *Client;													// +0x20  // NAME 3 agree qwen+sonnet: Get_Client()
	AuxDataClass *AuxData;									// +0x24  // NAME 2 builder: Peek_Aux_Data()
	char Unknown28[8];												// +0x28
	std::vector<int> ShownIndices;									// +0x30  // NAME 2 builder; was Unknown30: each slot's index among the shown slots, -1 not shown (0x688B90)
	std::vector<int> ShownSlots;									// +0x40  // NAME 2 builder; was Unknown40: the shown slots, in order (0x688B90)
};

#endif //__SLOT_DATA_H
