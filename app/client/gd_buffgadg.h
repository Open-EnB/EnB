// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\gd_buffgadg.h (D24: the header of gd_buffgadg.cpp, whose __FILE__
**	0xB8CEF0 the client holds; the client holds no string of this header)
**
**	The buff gadget of ui_buff.cpp's display (table 0xAF9E70, 0xD8 bytes): one buff's icon with its count text
**	('BuffCount'), its values (BuffDataClass: the ship's BuffArray.N) and their elements (BuffElementStruct: its
**	Elements.N), over the 0x80-byte gadget of constructor 0x671300 (table 0xAFB278) over the button gadget.
*/
#if defined(_MSC_VER)
#pragma once
#endif
#ifndef GD_BUFFGADG_H
#define GD_BUFFGADG_H
#include <string>
#include <vector>
#include "unknown_671300.h"
#include "..\shared\duration.h"
#include "..\..\wwlib\ref_ptr.h"

class ClientClass;
class FontSys;
class Vector2;
class BuffInfoClass;  // NAME 5 thunk confirmed: a class (stl30k)

// One buff element's values (0x30 bytes; the ship's BuffArray.N.Elements.N)
struct BuffElementStruct	// NAME 2 builder: one element of a buff and its expiry
{
	BuffElementStruct(const std::string &source_entity, const std::string &source_object, int magnitude, const DurationClass &expiration_time, bool is_active);	// 0x665940  // NAME 2 builder [source_entity 2, source_object 2, magnitude 2, expiration_time 2, is_active 2]: values from the auxiliary element

	BuffElementStruct(const BuffElementStruct &element) : SourceEntity(element.SourceEntity), SourceObject(element.SourceObject) { ExpirationTime = element.ExpirationTime; Magnitude = element.Magnitude; IsActive = element.IsActive; } // NAME 2 builder [element 2]
	BuffElementStruct &operator=(const BuffElementStruct &element) { SourceEntity = element.SourceEntity; SourceObject = element.SourceObject; ExpirationTime = element.ExpirationTime; Magnitude = element.Magnitude; IsActive = element.IsActive; return *this; } // NAME 2 builder [element 2]

	std::string SourceEntity;							// +0x00  // NAME 3 agree qwen+sonnet: the aux field's
	std::string SourceObject;							// +0x10  // NAME 3 agree qwen+sonnet: the aux field's
	MillisecondsClass ExpirationTime;						// +0x20  // NAME 3 agree qwen+sonnet: the aux field's
	int Magnitude;										// +0x28  // NAME 3 agree qwen+sonnet: the aux field's
	bool IsActive;										// +0x2C  // NAME 3 agree qwen+sonnet: the aux field's
};

// One buff's values (0x30 bytes; the ship's BuffArray.N)
struct BuffDataClass  // NAME 5: thunk order A, binary.md 5.11
{
	BuffDataClass();									// 0x665180
	void Set_Scrub_Type_Name(const std::string &name);	// 0x6651C0  // NAME 1 [Set_Scrub_Type_Name, name]: the member it sets
	std::string Get_Scrub_Type_Name() const { return ScrubTypeName; }	// 0x6669D0 (out of line in 0x666570)  // NAME 3 agree qwen+sonnet: the member it answers
	void Set_Is_Permanent(bool permanent);				// 0x665340  // NAME 1 [Set_Is_Permanent, permanent]: the member it sets
	void Set_Buff_Removal_Time(const DurationClass &time);	// 0x665360  // NAME 1 [Set_Buff_Removal_Time, time]: the member it sets
	void Add_Element(const BuffElementStruct &element);	// 0x665390 (push_back)  // NAME 1 [Add_Element, element]: what it does
	unsigned int Get_Element_Count() const;				// 0x665630  // NAME 3 agree qwen+sonnet: what it answers
	int Get_Active_Count() const;						// 0x665670 (the elements with IsActive)  // NAME 3 agree qwen+sonnet: what it answers
	const BuffElementStruct &Get_Element(unsigned int index) const;	// 0x6656A0 (FAIL_IF 'index >= Elements.size()': a static empty element)  // NAME 1 [Get_Element]: what it does; NAME 2 builder [index]: the FAIL_IF's
	void Sort_Elements();								// 0x665A10 (std::sort: active first, the larger magnitude, the later expiry, the names)  // NAME 3 agree qwen+sonnet: what it does

	std::string ScrubTypeName;							// +0x00  // NAME 3 agree qwen+sonnet: the aux field's
	bool IsPermanent;									// +0x10  // NAME 3 agree qwen+sonnet: the aux field's
	DurationClass RemovalTime;						// +0x18  // NAME 3 agree qwen+sonnet; was BuffRemovalTime: the aux field's
	std::vector<BuffElementStruct> Elements;			// +0x20  // NAME 3 agree qwen+sonnet: the FAIL_IF's 'index >= Elements.size()'
};

// The buff gadget (0xD8 bytes, table 0xAF9E70)
class BuffGadgetClass : public Unknown_671300Class	// NAME 3 agree qwen+sonnet: (2 d24) / class-from-file (D24) for app\Client\gd_buffgadg.cpp
{
public:
	BuffGadgetClass(ClientClass *client, BuffInfoClass *buffinfo, const BuffDataClass &info, RenderObjClass *robj, int unknown, const LayerClass &layer);	// 0x665A40 (G_ASSERT 'BuffCount' / 'robj')  // NAME 3 agree qwen+sonnet [client 1 neutral, info 1 neutral, unknown 1 neutral, layer 1 neutral, buffinfo 2 builder, robj 2 builder]: what ui_buff.cpp's 0x560D20 passes / the asserts'
	virtual ~BuffGadgetClass();							// +0x00 0x665D60 (deleting 0x665D30; G_ASSERT 'robj')
	virtual void On_Frame_Update();							// +0xAC 0x665F20 (the pulse while the buff runs out, then the texture scrolled)	// NAME 3 agree qwen+sonnet; was Unknown_AC
	bool Update_Info(const BuffDataClass &info, const DurationClass &now);	// 0x6661F0 (the values taken: true when the elements grew or the buff runs out sooner)  // NAME 3 agree qwen+sonnet [info 1 neutral, now 1 neutral]; was Unknown_6661F0: what ui_buff.cpp's 0x560BC0 passes
	void Unknown_666440(bool unknown);					// 0x666440 (the pulse started: +0xB8 = 1, +0xBC = 0; the argument unused)  // NAME 1 [unknown]: neutral
	bool Unknown_666470();								// 0x666470 (true: the buff is over)
	void Unknown_6664E0(bool on);						// 0x6664E0 (on: the BuffInfoClass's AltToolTip as the tooltip, bit 6 of +0x2C set)  // NAME 3 agree qwen+sonnet [on]: neutral
	void Unknown_666570();								// 0x666570 (the tooltip text +0xC4: the tool tip, (type), a line per element)

	BuffInfoClass *BuffInfo;							// +0x80  // NAME 3 agree qwen+sonnet: the assert's 'buffinfo' (ui_buff.cpp)
	bool IsHovered;										// +0x84 (0x6664E0: the alternative tooltip shown)	// NAME 3 agree qwen+sonnet; was Unknown84
	BuffDataClass Info;								// +0x88  // NAME 3 agree qwen+sonnet: its type
	float Unknown_B8;									// +0xB8 (the pulse's length, seconds; 0x666440 sets 1)
	float Unknown_BC;									// +0xBC (the pulse's time)
	RefCountPtr<FontSys> BuffCount;						// +0xC0 (the count of elements, 'BuffCount' on the model)  // NAME 2 builder: the assert's
	std::string TooltipText;								// +0xC4 (the tooltip's text)	// NAME 3 agree qwen+sonnet; was Create_Slots
	ClientClass *Client;								// +0xD4 (its +0x10BC: the time)  // NAME 3 agree qwen+sonnet: its type
};

#endif
