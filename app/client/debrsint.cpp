// Earth & Beyond client (reconstruction): debrsint.cpp, the debris fields' interface (notes at the end)
#include <stdio.h>
#include "debrsint.h"
#include "sclient.h"
#include "ini.h"
#include "..\shared\enbassetmgr.h"
#include "texture.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
// 0x53D250
DebrisInt::DebrisInt(UIViewClass *view, SceneClass *scene, INIClass &ini) :
	InterfaceMemberClass(view, scene),
	Mode(0)
{
	char section[256];
	char texture_name[256];
	int index = 0;
	sprintf(section, "Debris%02d", index);
	while (ini.Find_Section(section)) {
		float spacing = ini.Get_Float(section, "Spacing", 200.0f);
		float size = ini.Get_Float(section, "Size", 0.0001f);
		float min_dist = ini.Get_Float(section, "MinDist", 0.0f);
		if (min_dist < 0.0f) {
			min_dist = 0.0f;
		}
		float max_dist = ini.Get_Float(section, "MaxDist", 900.0f);
		if (max_dist < 1.0f) {
			max_dist = 1.0f;
		}
		if (max_dist <= min_dist) {
			max_dist = min_dist * 1.1f;
		}
		float r = ini.Get_Float(section, "R", 1.0f);	// NAME 2 builder: the R key; floats, not a Vector3: the client keeps R, G, B in separate, non-adjacent locals and pushes each
		float g = ini.Get_Float(section, "G", 1.0f);
		float b = ini.Get_Float(section, "B", 1.0f);
		float a = ini.Get_Float(section, "A", 1.0f);
		bool additive = ini.Get_Bool(section, "Additive", true);
		float fade_in; float fade_in_value = ini.Get_Float(section, "FadeIn", 0.01f);
		if (fade_in_value < 0.01f) {
			fade_in = 0.01f;
		} else if (fade_in_value > 0.99f) {
			fade_in = 0.99f;
		} else fade_in = fade_in_value;
		float fade_out; float fade_out_value = ini.Get_Float(section, "FadeOut", 0.01f);
		if (fade_out_value < 0.01f) {
			fade_out = 0.01f;
		} else if (fade_out_value > 0.99f) {
			fade_out = 0.99f;
		} else fade_out = fade_out_value;
		if (fade_in <= fade_out) {
			fade_in = (fade_out + 1.0f) * 0.5f;
		}
		int primitive = ini.Get_Int(section, "Primitive", 0);
		unsigned rows_columns_log2 = ini.Get_Int(section, "RowsColumnsLog2", 0);
		if (rows_columns_log2 > 4) {
			rows_columns_log2 = 4;
		}
		TextureClass *texture = NULL;
		ini.Get_String(section, "Texture", "", texture_name, 255);
		if (texture_name[0] != '\0') {
			texture = AssetManager->Get_Texture(texture_name);
		}
		float blur_time = ini.Get_Float(section, "BlurTime", 0.0f);
		DebrisFieldClass *field = new DebrisFieldClass(spacing, size, min_dist, max_dist, r, g, b, a, additive, texture, fade_in, fade_out, primitive, rows_columns_log2, blur_time);
		REF_PTR_RELEASE(texture);
		Fields.Add(field);
		index++;
		sprintf(section, "Debris%02d", index);
	}
}

// 0x53D840
DebrisInt::~DebrisInt()
{
	int count = Fields.Count(); for (int i = 0; i < count; i++) {
		if (Fields[i]) {
			Fields[i]->Release_Ref();
			Fields[i] = NULL;
		}
	}
}

// 0x53D960
void DebrisInt::Activate()
{
	Fields[Mode]->Add(Peek_Scene());
	InterfaceMemberClass::Activate();
}

// 0x53D9A0
void DebrisInt::Deactivate()
{
	InterfaceMemberClass::Deactivate();
	Fields[Mode]->Remove();
}

// 0x53D9D0
void DebrisInt::Update_Render()
{
}


















































// 0x53D9F0
bool DebrisInt::Process_Input(int key)
{
	DebrisFieldClass *field = Fields[Mode];
	switch (key) {
		case 0:
			if (Active) {
				Deactivate();
			} else {
				Activate();
			}
			break;
		case 1:
			field->Spacing *= 0.7937;
			break;
		case 2:
			field->Spacing *= 1.256;
			break;
		case 3:
			field->Size *= 1.5;
			break;
		case 4:
			field->Size *= 0.6666666666667;
			break;
		case 5:
			field->MaxDist *= 1.5;
			break;
		case 6:
			field->MaxDist *= 0.6666666666667;
			break;
		case 7:
			field->MinDist *= 1.5;
			break;
		case 8:
			field->MinDist *= 0.6666666666667;
			break;
		case 9:
			switch (field->Unknown_6BB440()) {
				case 0:
					field->Color.W *= 0.83333f;
					return(true);
				case 1:
					field->Color.X *= 0.83333f;
					field->Color.Y *= 0.83333f;
					field->Color.Z *= 0.83333f;
					return(true);
				default:
					G_ASSERT(0);
					return(true);
			}
			break;


		case 10:
			switch (field->Unknown_6BB440()) {
				case 0:
					field->Color.W *= 1.2f;
					return(true);
				case 1:
				{
					float r = field->Color.X * 1.2f;	// NAME 2 builder: the red channel; floats, not a Vector3 local: a Vector3 loses 0x53D9F0
					float g = field->Color.Y * 1.2f;
					float b = field->Color.Z * 1.2f;
					r = (r > 1.0f) ? 1.0 : r;
					g = (g > 1.0f) ? 1.0 : g;
					b = (b > 1.0f) ? 1.0 : b;
					field->Set_Color(r, g, b);
					return(true);
				}


				default:
					G_ASSERT(0);
					return(true);
			}
			break;
		case 11:
		{
			int mode = field->BlendMode;
			switch (mode) {
				case 0:
					mode = 1;
					break;
				case 1:
					mode = 2;
					break;
				case 2:
					mode = 0;
					break;
			}
			field->BlendMode = mode;
			field->Update_Shader();
			return(true);
		}
		default:
			G_ASSERT(0);
			return(false);
	}
	return(true);
}
// 0x53DDE0
void DebrisInt::Unknown_6C(INIClass &ini)  // NAME 1 neutral
{
	char section[256];
	int count = Fields.Count(); for (int i = 0; i < count; i++) {
		sprintf(section, "Debris%02d", i);
		ini.Put_Float(section, "Spacing", Fields[i]->Get_Spacing());
		ini.Put_Float(section, "Size", Fields[i]->Get_Size());
		ini.Put_Float(section, "MinDist", Fields[i]->Get_Min_Dist());
		ini.Put_Float(section, "MaxDist", Fields[i]->Get_Max_Dist());
		float red = Fields[i]->Get_Color().X;	// NAME 2 builder: the R key's value; floats, not a Vector3 local or reference: the client copies each channel to its own slot (a Vector3 loses 0x53DDE0)
		float green = Fields[i]->Get_Color().Y;
		float blue = Fields[i]->Get_Color().Z;
		ini.Put_Float(section, "R", red);
		ini.Put_Float(section, "G", green);
		ini.Put_Float(section, "B", blue);
		ini.Put_Float(section, "A", Fields[i]->Get_Alpha());
	}
}

// 0x53DFB0
void DebrisInt::Set_Mode(unsigned mode)
{
	unsigned last = Fields.Count() - 1;
	if (mode >= last) {
		mode = last;
	}
	if (mode != Mode) {
		if (Active) {
			Fields[Mode]->Remove();
			Fields[mode]->Add(Peek_Scene());
		}
		Mode = mode;
	}
}

// 0x53E030
void DebrisInt::Set_Density(float value)
{
	DebrisFieldClass *field = Fields[Mode];
	if (value < 0.0f) {
		field->UnknownC8 = 0.0f;
	} else if (value > 1.0f) {
		field->UnknownC8 = 1.0f;
	} else {
		field->UnknownC8 = value;
	}
}

// 0x53E0B0
float DebrisInt::Unknown_53E0B0()
{
	return(Fields[Mode]->UnknownC8);
}

// 0x53E0E0
float DebrisInt::Get_Spacing()
{
	return(Fields[Mode]->Spacing);
}

// 0x53E110
void DebrisInt::Set_Spacing(float spacing)  // NAME 2 builder [spacing 2]
{
	Fields[Mode]->Spacing = (1.0f > spacing) ? 1.0f : spacing;



}

// 0x53E160
float DebrisInt::Get_Size()
{
	return(Fields[Mode]->Size);
}

// 0x53E190
void DebrisInt::Set_Size(float size)  // NAME 2 builder [size 2]
{
	Fields[Mode]->Size = (0.0f > size) ? 0.0f : size;



}

// 0x53E1E0
void DebrisInt::Get_Color(Vector3 &color)  // NAME 2 builder [color 2]
{
	DebrisFieldClass *field = Fields[Mode];
	color.X = field->Color.X; color.Y = field->Color.Y; color.Z = field->Color.Z;
}

// 0x53E220
void DebrisInt::Set_Color(const Vector3 &color)  // NAME 2 builder [color 2]
{
	Fields[Mode]->Set_Color(color.X, color.Y, color.Z);	// the channels: loaded Z, Y, X as pushed arguments are
}

// 0x53E260
float DebrisInt::Get_Alpha()
{
	return(Fields[Mode]->Color.W);
}

// 0x53E290
void DebrisInt::Set_Alpha(float alpha)  // NAME 2 builder [alpha 2]
{
	Fields[Mode]->Color.W = alpha;
}

// 0x53E2C0
float DebrisInt::Get_Min_Dist()
{
	return(Fields[Mode]->MinDist);
}

// 0x53E2F0
void DebrisInt::Set_Min_Dist(float min_dist) {  // NAME 2 builder [min_dist 2]
	if (min_dist < 0.0f) {
		min_dist = 0.0f;
	}
	DebrisFieldClass *field = Fields[Mode];
	float max = field->MaxDist; if (max <= min_dist) {
		float max_dist = min_dist * 1.1f;
		if (max_dist < 1.0f) {
			max_dist = 1.0f;
		}
		float min = field->MinDist;
		if (max_dist <= min) {
			max_dist = field->MinDist * 1.1f;
		}
		field->MaxDist = max_dist;
	}
	Fields[Mode]->MinDist = min_dist;
}

// 0x53E3C0
float DebrisInt::Get_Max_Dist()
{
	return(Fields[Mode]->MaxDist);
}

// 0x53E3F0
void DebrisInt::Set_Max_Dist(float max_dist)  // NAME 2 builder [max_dist 2]
{
	if (max_dist < 1.0f) {
		max_dist = 1.0f;
	}
	DebrisFieldClass *field = Fields[Mode];
	if (field->MinDist >= max_dist) {
		field->MaxDist = field->MinDist * 1.1f;
	} else {
		field->MaxDist = max_dist;
	}
}

// 0x53E470
void DebrisInt::Update_Wind(const Vector3 &offset)
{
	Fields[Mode]->Set_Wind_Offset(offset);
}

// 0x53E4A0
float DebrisInt::Get_Blur_Time()
{
	return(Fields[Mode]->BlurTime);
}

// 0x53E4D0
void DebrisInt::Set_Blur_Time(float blur_time)  // NAME 2 builder [blur_time 2]
{
	Fields[Mode]->BlurTime = blur_time;
}

/*
**	Reconstruction notes (from the retail client.exe, SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\debrsint.cpp (its __FILE__ 0xB79068: G_ASSERT '0' on lines 198 / 223
**	/ 246, slot +0x68's two inner switches and its default). Client 0x53D250-0x53E968: the constructor, the deleting
**	destructor 0x53D7D0, DynamicVectorClass<DebrisFieldClass *>'s destructor 0x53D800, the destructor 0x53D840, slots
**	+0x58 / +0x5C / +0x60 / +0x68 / +0x6C, the accessors 0x53DFB0-0x53E4D0 (what the main view's 0x513CD0-0x513F30
**	forward), the vector's instances 0x53E500-0x53E8F0 and the closing thunks 0x53E950 / 0x53E960 (no <string> static).
**	The class name follows the file (D24), as backint.cpp's BackgroundInt; the fields are debris.cpp's
**	DebrisFieldClass (its profile name 'DebrisFieldClass::Render', its constructor 0x6B8F20 takes the Debris%02d keys).
*/
