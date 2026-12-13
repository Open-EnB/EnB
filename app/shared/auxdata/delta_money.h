// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: unknown; delta_money.cpp's (e:\build\beta\G\app\shared\auxdata\) is assumed.
**	// NAME 1 [delta_money.h]: provisional file name (the specialisation's members are delta_money.cpp's)
**
**	The money field: DeltaMoney, a class of its own on DeltaItem (its name by the thunk order). Every member
**	is delta_money.cpp's, out of line: the roots call the constructor (0x4A7080) and the destructor
**	(0x4A7100) and their EH states count the destructor as one that can throw (Player's destructor
**	0x7551D0 stores state 0 before its call; the Item / EquipItem destructors 0x6FA4C0 / 0x702750 call
**	it where an implicit one is inlined). Read and Write are the money field's own (8 bytes at +0x88).
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __DELTA_MONEY_H
#define __DELTA_MONEY_H

#include "delta_template.h"
#include "..\money.h"

class DeltaMoney : public DeltaItem  // NAME 5 thunk: thunk order 2026-12-03 (money_names.py), constructor, destructor, Set, operator=, Find and safe_cast on their slots as DeltaMoney's (6 of 6; 0 of 6 as DeltaTemplate<MoneyType>'s); was DeltaTemplate<MoneyType>
{
public:
	DeltaMoney(const char *name, const MoneyType &value = MoneyType());	// 0x4A7080	// NAME 2 builder [name 2, value 2]
	virtual ~DeltaMoney();											// 0x4A7100  // NAME 5 thunk A

	virtual void Add_Pairs(KVEncoderClass *visitor);					// +0x00  // NAME 5 thunk probable [visitor 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
	virtual bool Read(LinearBuffer &buf, const DurationClass &base);	// +0x2C 0x4A7470
protected: virtual bool Write(LinearBuffer *buf) const; public:				// +0x30 0x4A74F0  // NAME 5 thunk confirmed [buf 2]: protected, const, LinearBuffer * by the thunk order

	void Set(const MoneyType &value);	// 0x4A7120 (no caller; DeltaString::Assign's form)  // NAME 5 thunk [value 2]: thunk order 2026-12-03 (money_names.py), `?Set@DeltaMoney@@QAEXABVMoneyType@@@Z`; was Assign
	void Set_Value(const MoneyType &value);	// 0x4A7150  // NAME 2 builder [value 2]: describes what it does
	DeltaMoney &operator=(const DeltaMoney &that);	// 0x4A71A0 (no caller)  // NAME 2 builder [that 2]
	const MoneyType &Get_Value() const { return(Value); }	// (inline, as the primary template's and the time field's 0x60ECD0)  // NAME 2 builder: what it returns
	MoneyType Value;	// +0x88 (8-aligned)  // NAME 2: describes what it does

	static int UnknownGlobal;	// 0xBE3A94
};

#endif //__DELTA_MONEY_H
