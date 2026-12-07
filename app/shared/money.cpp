// Earth & Beyond client (reconstruction): app\shared\money.cpp (the client's __FILE__
// 'e:\build\beta\G\app\shared\money.cpp', asserts from 0x4F0220).
#include <limits.h>
// (no <iostream>: the client's money object has no ios_base::Init / _Winit initialisers, only <string>'s)
#include <string>
#include "g_assert.h"

#include "money.h"
// (money.cpp's free operators: money.h)
#include "unknown_4a1590.h"
#include "unknown_4fac20.h"
#include "unknown_8b4560.h"


// Helper 0x4F0080
// @0x4F0080
MoneyType Unknown_4F0080(const std::string &str)	// NAME 1 neutral [str 2]: neutral
{
	return MoneyType(String_To_Int64(str.c_str()));
}

// 0x4F00C0: the amount in decimal; with commas, grouped in threes ("29,597,354": the PDA's "Credits:" line)
// @0x4F00C0
std::string MoneyType::Amount_As_Text(bool commas) const	// NAME 2 builder [commas 2]
{
	char buffer[64];
	std::string text(Unknown_8B44E0(Amount, buffer));
	if (!commas) {
		return std::string(buffer);
	}
	Add_Commas(text);
	return text;
}

// 0x4F0220
// @0x4F0220
unsigned int MoneyType::Units_Affordable(float price_per_unit) const	// NAME 3 agree qwen+sonnet [price_per_unit 2]; was Divide: describes what it does
{
#line 29
	FAIL_IF(price_per_unit <= 0.0f) return 0;
	__int64 dividend = (__int64)((double)Amount / price_per_unit);
#line 32
	FAIL_IF(dividend > UINT_MAX) return UINT_MAX;
	return (unsigned int)dividend;
}

// 0x4F02A0
// @0x4F02A0
unsigned int MoneyType::Units_Affordable(const MoneyType &price_per_unit) const	// NAME 3 agree qwen+sonnet [price_per_unit 2]; was Divide: describes what it does
{
#line 38
	FAIL_IF(price_per_unit.Amount <= 0) return 0;
	__int64 dividend = Amount / price_per_unit.Amount;
#line 41
	FAIL_IF(dividend > UINT_MAX) return UINT_MAX;
	return (unsigned int)dividend;
}

// 0x4F0320
// @0x4F0320
MoneyType MoneyType::Div(unsigned int divisor, MoneyType *remainder) const	// NAME 2 builder [divisor 2, remainder 2]: describes what it does
{
	MoneyType q;	// NAME 1 neutral
	q.Amount = Amount / divisor;
	remainder->Amount = Amount % divisor;
	return q;
}

// 0x4F03A0
// @0x4F03A0
float MoneyType::operator/(int count) const	// NAME 2 builder [count 2]: describes what it does
{
	return (float)Amount / (int)MoneyType((unsigned int)count).Amount;
}

// 0x4F03D0
// @0x4F03D0
float MoneyType::operator/(const MoneyType &money) const	// NAME 2 builder [money 2]: describes what it does
{
#line 60
	FAIL_IF(!money.Amount) return 0.0f;
	return (float)Amount / (float)money.Amount;
}

// 0x4F0440
// @0x4F0440
int MoneyType::Get_Int() const	// NAME 3 agree qwen+sonnet; was As_Int: describes what it does
{
	if (Amount > 0x7FFFFFFF) {
		return 0x7FFFFFFF;
	}
	if (Amount < (-0x7FFFFFFF - 1)) {
		return (-0x7FFFFFFF - 1);
	}
	return (int)Amount;
}

// 0x4F0490
// @0x4F0490
unsigned int MoneyType::As_Unsigned_Int() const	// NAME 2: describes what it does
{
	if (Amount > 0xFFFFFFFF) {
		return 0xFFFFFFFF;
	}
	return (unsigned int)Amount;
}

// 0x4F04C0
// @0x4F04C0
MoneyType operator-(const MoneyType &money)	// NAME 2 builder [money 1]: neutral
{
	return(MoneyType(-money.Amount));
}

// 0x4F0500
// @0x4F0500
MoneyType operator+(const MoneyType &a, const MoneyType &b)	// NAME 2 builder [a 1, b 1]: neutral
{
	return(MoneyType(a.Amount + b.Amount));
}

// 0x4F0540
// @0x4F0540
MoneyType operator-(const MoneyType &a, const MoneyType &b)	// NAME 2 builder [a 1, b 1]: neutral
{
	return(MoneyType(a.Amount - b.Amount));
}

// 0x4F0580
// @0x4F0580
MoneyType operator*(const MoneyType &money, float scale)	// NAME 2 builder [money 1, scale 1]: neutral
{
	return(MoneyType((__int64)(money.Amount * scale)));
}

// 0x4F05C0
// @0x4F05C0
MoneyType operator*(float scale, const MoneyType &money)	// NAME 2 builder [scale 1, money 1]: neutral
{
	return(MoneyType((__int64)(money.Amount * scale)));
}

// 0x4F0600
// @0x4F0600
bool operator==(const MoneyType &a, const MoneyType &b)	// NAME 2 builder
{
	return(a.Amount == b.Amount);
}

// 0x4F0640
// @0x4F0640
bool operator!=(const MoneyType &a, const MoneyType &b)	// NAME 2 builder
{
	return(a.Amount != b.Amount);
}

// 0x4F0680
// @0x4F0680
bool operator<(const MoneyType &a, const MoneyType &b)	// NAME 2 builder
{
	return(a.Amount < b.Amount);
}

// 0x4F06C0
// @0x4F06C0
bool operator<=(const MoneyType &a, const MoneyType &b)	// NAME 2 builder
{
	return(a.Amount <= b.Amount);
}

// 0x4F0700
// @0x4F0700
bool operator>(const MoneyType &a, const MoneyType &b)	// NAME 2 builder
{
	return(a.Amount > b.Amount);
}

// 0x4F0740
// @0x4F0740
bool operator>=(const MoneyType &a, const MoneyType &b)	// NAME 2 builder
{
	return(a.Amount >= b.Amount);
}

// 0x4F0780 (the early return gives the client's out-of-line _Eos in the '-' append: one more inlined string destructor spends the budget)
// @0x4F0780
std::istream &operator>>(std::istream &is, MoneyType &money)	// NAME 2 builder [is 2, money 2]
{
	std::string str;
	char ch = 0;
	is >> ch;
	if (ch == '-') {
		str += '-';
		is >> ch;
	}
	if (!isdigit(ch)) {
		is.putback(ch);
		if (str.size()) {
			is.putback('-');
		}
		return is;
	}
	while (isdigit(ch)) {
		str += ch;
		ch = 0;
		is >> ch;
	}
	is.putback(ch);
	money = Unknown_4F0080(str);
	return is;
}

// 0x4F09E0
// @0x4F09E0
std::ostream &operator<<(std::ostream &os, const MoneyType &money)	// NAME 2 builder [os 2, money 2]
{
	os << money.Amount_As_Text(false).c_str();
	return os;
}

// 0x4F0AB0
// @0x4F0AB0
const char *Type_Name(MoneyType)	// NAME 2: describes what it does
{
	return "MoneyType";
}

// 0x4F0AD0
// @0x4F0AD0
bool String_To_Value(const char *text, MoneyType *value)	// NAME 2: describes what it does
{
	*value = Unknown_4F0080(std::string(text));
	return true;
}

// 0x4F0BE0
// @0x4F0BE0
char *Value_To_String(char *buf, int size, MoneyType value)	// NAME 2: describes what it does
{
	return Safe_Strncpy(buf, size, value.Amount_As_Text(false).c_str());
}

/*
**	Reconstruction notes (money.cpp)
**
**	* Object boundaries: 0x4F0080 - 0x4F0CB0 (basic_istream<char>::putback). The next object file in link
**	  order is unique_design_id_lookup.cpp, beginning at 0x4F0E10 (basic_istream<char>::ipfx).
**	* 0x4F00C0 (Amount_As_Text): the plain branch comes first and returns a string built from the buffer
**	  again (a second strlen), not the local one; the commas branch calls 0x4FAEE0 and returns the local.
**	* 0x4F0320 (MoneyType::Div) returns the quotient by value: the local's constructor (a store of 0 to its
**	  low half) stays before __alldiv, and the copy to the caller's object comes last. A reference return
**	  through a quotient parameter never keeps that store (17 forms, docs/data/attempts.csv).
**	* 0x4F0780 (operator>>): with the non-digit case returning early (its own string destructor) the
**	  '-' append calls _Eos out of line, as the client's; with one return at the end both appends inline it.
*/
