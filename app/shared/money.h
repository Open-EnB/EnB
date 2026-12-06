// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\shared\money.h (name assumed from money.cpp)
**
**	An amount of money: 8 bytes, 8-aligned (the money field keeps it at +0x88, after DeltaItem's
**	0x84 bytes). money.cpp (0x4F0080-0x4F0CB0) holds the members and the operators. The client
**	names the member Amount (its asserts); it doesn't name the class (D24).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __MONEY_H  // NAME 2 d24 [money.h]: header name assumed from the client's money.cpp
#define __MONEY_H

#include <string>

class MoneyType  // NAME 5 thunk A: binary.md 5.11
{
public:
	// The constructors and the destructor (inline, M1.3): the roots' money fields get a temporary
	// MoneyType for their default value (zeroed, or Price's -1: two stores, 0x6FA150; a zeroed
	// local in 0x4A77A0), and the constructors' EH states count it as an object with a destructor
	// (Player 0x752510: states 1, 3; Read's local is an __int64: 0x4A7470 has no EH frame)
	MoneyType() : Amount(0) {}	// NAME 5 thunk A
	MoneyType(__int64 value) : Amount(value) {}	// NAME 5 thunk A [value 2]
	~MoneyType() {}	// NAME 5 thunk A

	// money.cpp 0x4F00C0: the amount in decimal; with commas, a ',' between every three digits ("29,597,354")
	std::string Amount_As_Text(bool commas) const;  // NAME 2 [Amount_As_Text]: what it does (the length of the placeholder it replaces: the symbol pads)
	void Set(const MoneyType &that) { Amount = that.Amount; }	// NAME 2 builder [that 1]: copies another MoneyType's amount

	unsigned int Units_Affordable(float price_per_unit) const;	// NAME 3 agree qwen+sonnet; was Divide: describes what it does
	unsigned int Units_Affordable(const MoneyType &price_per_unit) const;	// NAME 3 agree qwen+sonnet [price_per_unit 2]; was Divide: describes what it does
	MoneyType Div(unsigned int divisor, MoneyType *remainder) const;	// 0x4F0320: the quotient; the rest goes to remainder  // NAME 2 builder [divisor 2, remainder 2]: describes what it does
	float operator/(int count) const;	// NAME 2: describes what it does
	float operator/(const MoneyType &money) const;	// NAME 2 builder [money 2]: describes what it does
	int Get_Int() const;	// NAME 3 agree qwen+sonnet; was As_Int: describes what it does
	unsigned int As_Unsigned_Int() const;	// NAME 2: describes what it does


	__int64 Amount;			// +0x00 read and written as 8 bytes; the client's name (money.cpp's asserts, lines 38 and 60)
};

// money.cpp's free operators (0x4F04C0-0x4F0740, cdecl, out of line: the trade, avatar and ship customisation
// windows, the inventory render and the money pair call them through their thunks)
MoneyType operator-(const MoneyType &money);						// 0x4F04C0  // NAME 2 builder [money 1]
MoneyType operator+(const MoneyType &a, const MoneyType &b);		// 0x4F0500  // NAME 2 builder [a 1, b 1]
MoneyType operator-(const MoneyType &a, const MoneyType &b);		// 0x4F0540  // NAME 2 builder [a 1, b 1]
MoneyType operator*(const MoneyType &money, float scale);			// 0x4F0580  // NAME 2 builder [money 1, scale 1]
MoneyType operator*(float scale, const MoneyType &money);			// 0x4F05C0  // NAME 2 builder [scale 1, money 1]
bool operator==(const MoneyType &a, const MoneyType &b);			// 0x4F0600  // NAME 2 builder [a 1, b 1]
bool operator!=(const MoneyType &a, const MoneyType &b);			// 0x4F0640 (MoneyType has no member !=)  // NAME 2 builder [a 1, b 1]
bool operator<(const MoneyType &a, const MoneyType &b);			// 0x4F0680  // NAME 2 builder [a 1, b 1]
bool operator<=(const MoneyType &a, const MoneyType &b);			// 0x4F06C0  // NAME 2 builder [a 1, b 1]
bool operator>(const MoneyType &a, const MoneyType &b);			// 0x4F0700  // NAME 2 builder [a 1, b 1]
bool operator>=(const MoneyType &a, const MoneyType &b);			// 0x4F0740  // NAME 2 builder [a 1, b 1]

// The money pair's type name and converters (money.cpp 0x4F0AB0, 0x4F0AD0, 0x4F0BE0, in its order; called from the
// pair 0x4A7600-0x4A7670 with the value pushed: 0x4F0BE0 takes the address of its stack argument as this)
const char *Type_Name(MoneyType);  // NAME 2: describes what it does
bool String_To_Value(const char *text, MoneyType *value);	// NAME 2 builder
char *Value_To_String(char *buf, int size, MoneyType value);	// NAME 2 builder

#endif //__MONEY_H
