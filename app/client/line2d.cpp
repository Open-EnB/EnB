// Earth & Beyond client (reconstruction): app\client\line2d.cpp. Notes at the end of the file.
#include "line2d.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\..\wwmath\matrix3d.h"
#include <math.h>

// @0x6DF890
Line2DClass::Line2DClass(const Vector4 &color, const Vector2 &from, const Vector2 &to, float width) :
	Rectangle2DClass(color, Vector2(0, 0), Vector2(0.1f, 0.1f))
{
	Set(from, to, width);
}

// @0x6DFA50

void Line2DClass::Set(const Vector2 &from, const Vector2 &to, float width)
{
	float x0 = (float)(from.X * 2.0f - 1.0f);	// NAME 2 builder: start X in view space
	float y0 = (float)(1.0f - from.Y * 2.0f);	// NAME 2 builder: start Y in view space
	float x1 = (float)(to.X * 2.0f - 1.0f);	// NAME 2 builder: end X in view space
	float y1 = (float)(1.0f - to.Y * 2.0f);	// NAME 2 builder: end Y in view space

	float adx = (float)fabs(x1 - x0);	// NAME 2 builder: absolute X difference
	float ady = (float)fabs(y1 - y0);	// NAME 2 builder: absolute Y difference
	float length = (float)sqrt(ady * ady + adx * adx);

	float thickness;
	if (width != 0) {
		int w, h, bits;
		bool windowed;
		WW3D::Get_Device_Resolution(w, h, bits, windowed);
		if (adx == 0) {
			thickness = width / h;
		} else if (ady == 0) {
			thickness = width / w;
		} else {
			thickness = (width / h * ady) / (ady + adx) + (width / w * adx) / (ady + adx);
		}
	} else {
		float unused_coord;	// NAME 2 builder: Get_Vertex also writes Y and Z
		Get_Vertex(1, thickness, unused_coord, unused_coord);
	}

	Move_Vertex(0, -thickness, 0, 0);
	Move_Vertex(1, thickness, 0, 0);
	Move_Vertex(2, -thickness, length, 0);
	Move_Vertex(3, thickness, length, 0);

	Matrix3D tm;
	tm.Make_Identity();
	tm.Rotate_Z((float)-atan2(x1 - x0, y1 - y0));
	tm[0][3] = x0;
	tm[1][3] = y0;
	tm[2][3] = 0;
	Set_Transform(tm);
	Set_Dirty();
}

/*
**	Reconstruction notes (line2d.cpp, client 0x6DF890-0x6DFD80; PROVISIONAL file: the client holds no string
**	of it; the object links after interface_static_sort_list.obj (its guard 0x6DF820, its COMDATs to 0x6DF880)
**	and before linebox.obj (0x6DFD80), and holds Line2DClass's code and the inlines line2d.h emitted).
**
**	0x6DF960 (Rectangle2DClass::Class_ID) and 0x6DFA10 (its destructor) are the base's inlines, kept from
**	this object because it links before the base's own; 0x6DF980 / 0x6DF9B0 are line2d.h's asserting
**	setters, 0x6DF9E0 the scalar deleting destructor, 0x6DFA30 the destructor, 0x6DFD60 / 0x6DFD70 the
**	compiler's adjustor thunks for the second and third tables.
**
**	Set: the points are 0..1 screen coordinates (y down) turned into -1..1 view space; the quad (vertices
**	0, 1 at the start, 2, 3 at the length) is half a width either side, the width in pixels over the
**	device's resolution weighted by the line's slope; a width of 0 keeps vertex 1's x.
*/
