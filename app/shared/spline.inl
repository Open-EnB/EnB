// Earth & Beyond client (reconstruction): app\shared\spline.inl (the client's __FILE__). Notes at the end.
#include <math.h>
#include "wwmath.h"




















inline int LerpClass::Find_Index(float &t)  // NAME 2 builder [t 1]
{
	float x = fmod(t * Last, Last);
	float fl = floor(x);
	t = x - fl;
	int array_index = WWMath::Float_To_Long(fl);
	if (array_index < 0) {
		array_index += Last;
	}
	G_ASSERT((array_index >= 0) && ((array_index + 1) < Size));
	return array_index;
}

inline float LerpClass::Get_Value(float t)  // NAME 2 builder [t 1]
{
	int index = Find_Index(t);
	return (Data[index + 1] - Data[index]) * t + Data[index];
}

inline Vector3 SplineColorArrayClass::Get_Value(float t)
{
	return Vector3(Red.Get_Value(t), Green.Get_Value(t), Blue.Get_Value(t));
}

/*
**	Notes
**
**	The client's spline.inl holds one assert, line 33 '(array_index >= 0) && ((array_index + 1) < Size)'
**	(0xB71B98): Find_Index's. Its out-of-line copies sit in unknown_480b10.cpp's object (0x481520 the float
**	array's Evaluate, 0x481610 the colour array's, 0x4818C0 Find_Index, 0x481960 Get_Value) and in
**	spline.cpp's (0x483CF0). The position t runs 0..1 over the points (fmod(t * Last, Last)); the
**	fraction is the integer part's remainder; the index goes through WWMath::Float_To_Long (fld / fistp).
**	The two Evaluate overrides are in-class bodies in spline.h: the client emits each before its class's ??_G
**	(0x481520 before 0x4815E0, 0x481610 before 0x481810), Find_Index / Get_Value a wave later; from here they came last.
*/
