// Earth & Beyond client (reconstruction): app\shared\money_operators.h, money.cpp's free operators on MoneyType
// (0x4F04C0-0x4F0740, cdecl, out of line: the trade, avatar and ship customisation windows, the inventory render and the
// money pair call them through their thunks). Not in money.h: co.cpp includes money.h, its aux pad counts every
// declaration there, and a separate operator== among the value types leaves that pad no window (workflow.md 3.4).
// PLACEMENT: provisional (D137): the client holds no header name; money.h is their home once co.cpp's pad is retired
#ifndef __MONEY_OPERATORS_H  // NAME 1 [money_operators.h]: provisional, money.cpp's stem and what it declares
#define __MONEY_OPERATORS_H

class MoneyType;

MoneyType operator-(const MoneyType &money);						// 0x4F04C0  // NAME 2 builder [money 1]
MoneyType operator+(const MoneyType &a, const MoneyType &b);		// 0x4F0500  // NAME 2 builder [a 1, b 1]
MoneyType operator-(const MoneyType &a, const MoneyType &b);		// 0x4F0540  // NAME 2 builder [a 1, b 1]
MoneyType operator*(const MoneyType &money, float scale);			// 0x4F0580  // NAME 2 builder [money 1, scale 1]
MoneyType operator*(float scale, const MoneyType &money);			// 0x4F05C0  // NAME 2 builder [scale 1, money 1]
bool operator==(const MoneyType &a, const MoneyType &b);			// 0x4F0600  // NAME 2 builder [a 1, b 1]
bool operator!=(const MoneyType &a, const MoneyType &b);			// 0x4F0640 (called by name: MoneyType's member != is the inline one)  // NAME 2 builder [a 1, b 1]
bool operator<(const MoneyType &a, const MoneyType &b);			// 0x4F0680  // NAME 2 builder [a 1, b 1]
bool operator<=(const MoneyType &a, const MoneyType &b);			// 0x4F06C0  // NAME 2 builder [a 1, b 1]
bool operator>(const MoneyType &a, const MoneyType &b);			// 0x4F0700  // NAME 2 builder [a 1, b 1]
bool operator>=(const MoneyType &a, const MoneyType &b);			// 0x4F0740  // NAME 2 builder [a 1, b 1]

#endif //__MONEY_OPERATORS_H
