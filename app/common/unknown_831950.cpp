// Earth & Beyond client (reconstruction): app\common\unknown_831950.cpp (PROVISIONAL name, D137). Notes at the end.
#include <stdlib.h>
#include <string.h>
#include "strtok_r.h"
#include "matrix3d.h"
#include "vector4.h"
#include "item_template.h"

// 0x831950: three rows of four comma-separated floats
void Parse_Matrix(Matrix3D &transform, const char *text)	// NAME 3 agree qwen+sonnet [transform 1 neutral, text 1 neutral]; was Unknown_831950: neutral (D10) / what 0x7251C0 passes
{
	char *lasts = 0;	// NAME 2 builder: strtok_r's save pointer
	char buffer[128];	// NAME 2 builder: the text's copy strtok_r cuts
	strcpy(buffer, text);
	char *next = buffer;	// NAME 2 builder: strtok_r's first argument (the buffer, then 0)
	for (int row = 0; row < 3; row++) {	// NAME 2 builder: the matrix row
		Vector4 v;	// NAME 1 neutral: the row's four values (a short local as the source had it)
		char *token = strtok_r(next, ",", &lasts);	// NAME 2 builder: the first number's text
		next = 0;
		v.X = (float)atof(token);
		v.Y = (float)atof(strtok_r(0, ",", &lasts));
		v.Z = (float)atof(strtok_r(0, ",", &lasts));
		v.W = (float)atof(strtok_r(0, ",", &lasts));
		transform[row] = v;
	}
}

/*
**	Notes.
**	0x831950-0x831A2F: an object of its own by the client's code: item_template.obj's last code is <string>'s guarded
**	ctype<unsigned short>::id registration 0x831920, which VC6 emits at the end of the object, after Find_Item_Template
**	0x8318B0 and before Parse_Matrix; this object includes no <string> (no guard after Parse_Matrix, int3 to 0x831A70).
*/
