// Earth & Beyond client (reconstruction): app\client\fontsys.cpp. Notes at the end of the file.
#include "fontmanager.h"
#include "fontdatabase.h"
#include "font32bit.h"
#include "..\shared\g_assert.h"
#include "..\..\ww3d2\ww3d.h"
#include "..\..\ww3d2\dx8wrapper.h"
#include "..\..\ww3d2\texture.h"
#include "..\..\ww3d2\rinfo.h"
#include "..\..\wwmath\aabox.h"
#include "..\..\wwmath\sphere.h"
#include <math.h>
#include <string.h>
#include "unknown_fontsound.h"
#include "..\..\ww3d2\shader.h"
#include "wwprofile.h"
#include "..\..\wwlib\swap.h"
// 0x6D47C0 (exact with the Wait read cached in a local and StringInfo::operator='s per-loop counters)
FontSys::FontSys(const char *name, RenderObjClass *object, const char *text) :
	DynamicMeshClass(2, 4),
	Font(NULL)
{
	StringInfo *def = fontDatabase->Find_String(name);
	if (def != NULL) {
		Info = *def;
	}
	if (text != NULL) {
		Info.Text = text;
	}
	if (Info.Text.Is_Empty()) {
		Info.Text = " ";
	}
	Unknown_6D5170(object);
	Unknown_6D6390();
	Reset_Effects();
	float wait = Info.Wait;
	ShowDelay = (int)(wait * 1000.0f);
}
// 0x6D4C70 (exact once Info's Offset is a TPoint2D<float>: the by-value copy stores the point as the client, F1B)
FontSys::FontSys(StringInfo def, RenderObjClass *object, const char *text) :
	DynamicMeshClass(2, 4),
	Font(NULL)
{
	Info = def;
	if (text != NULL) {
		Info.Text = text;
	}
	if (Info.Text.Is_Empty()) {
		Info.Text = " ";
	}
	Unknown_6D5170(object);
	Unknown_6D6390();
	Reset_Effects();
	ShowDelay = (int)(Info.Wait * 1000.0f);
}

// 0x6D5140: out of its container, then the reference dropped (~ManagedFontClass, 0x6D0A70)
void FontSys::Unknown_6D5140()
{
	Remove();
	Release_Ref();
}

struct UnknownFontSys2B4Struct { int Width; int Height; int Bits; bool Windowed; int Unknown10; int Unknown14; float Scale; void Init() { WW3D::Get_Device_Resolution(Width, Height, Bits, Windowed); Unknown10 = 0; Unknown14 = 0; Scale = 1.0f; } };	// NAME 3 agree qwen+sonnet [Scale, UnknownFontSys2B4Struct 1 neutral, Init 1 neutral, Unknown10 1 neutral, Unknown14 1 neutral]: neutral (D10): FontSys +0x2B4..+0x2CC (Width..Scale) as the sub-object 0x6D5170 initialises through its own pointer (edi = this + 0x2B4: the resolution call's four arguments and the three stores after it); provisional view until fontsys.h holds it
struct UnknownFontSys430Struct { int Unknown00[4]; char Unknown10[0x85]; bool Unknown95; void Set() { Unknown00[0] = -320; Unknown00[2] = 240; Unknown00[1] = 320; Unknown00[3] = -240; Unknown95 = false; } };	// NAME 1 [UnknownFontSys430Struct, Set, Unknown00, Unknown10, Unknown95]: neutral (D10): FontSys +0x430 (the -320, 320, 240, -240 rect) and +0x4C5 (the flag setters clear) through one base, as 0x6D5170 stores them after the resolution call's pushes; provisional view (what object holds both is not known)
// NOT EXACT: order (attempts.csv): the timer 4-loop's separate zero register (xor ecx) lands one store later than the client's (2 rows)
void FontSys::Unknown_6D5170(RenderObjClass *object)
{
	int i;
	Unknown4DC = 1.0f;
	Unknown4E0 = 1.0f;
	Object = object;
	SoundEnabled = true;
	Unknown301 = false;
	Unknown402 = false;
	UseAbsolutePosition = false;
	IsComplete = false;
	RestoreText = false;
	Unknown406 = false;
	IsBlank = false;
	TransformDirty = true;
	Unknown440 = 0;
	FontIndex = 0;
	Unknown450 = 0;
	Unknown250 = 2;
	Unknown410 = 0;
	Unknown444 = 0;
	Unknown2F4[0] = 1.0f;
	Unknown2F4[1] = -1.0f;
	Unknown2F4[2] = 1.0f;
	Unknown448 = 0;
	Unknown454 = 0.0f;
	ScrollDistance = 0;
	LineCount = 0;
	CurrentLine = 0;
	Unknown418 = 0;
	DropOffsetY = 0;
	TextRect[0] = 0;
	TextRect[2] = 0;
	TextRect[1] = 1000;
	TextRect[3] = 1000;
	Unknown488[2] = 0;
	Unknown488[1] = 0;
	Unknown488[0] = 0;
	Unknown4C5 = false;
	Unknown4C8[0] = -1;
	Unknown4C8[1] = -1;
	LastTranslation.X = 0.0f;
	LastTranslation.Y = 0.0f;
	LastTranslation.Z = 0.0f;
	Position.Z = 0.0f;
	Position.X = Info.Offset.X * 640.0f;
	Position.Y = Info.Offset.Y * 480.0f;
	Unknown470 = Position;
	((UnknownFontSys430Struct *)Unknown430)->Set();
	((UnknownFontSys2B4Struct *)&Width)->Init();
	ShowDelay = 0;
	Unknown270 = 0;
	Unknown274[0] = 0; Unknown274[1] = 0; Unknown274[2] = 0; Unknown274[3] = 0; Unknown274[4] = 0; Unknown274[5] = 0; Unknown274[6] = 0; Unknown274[7] = 0; Unknown274[8] = 0; Unknown274[9] = 0; Unknown274[10] = 0; Unknown274[11] = 0;
	for (i = 0; i < 4; i++) Unknown274[12 + i] = 0; Unknown254[0] = 0; Unknown254[1] = 0; Unknown254[2] = 0; Unknown254[3] = 0; Unknown254[4] = 0; Unknown254[5] = 0;
	for (i = 0; i < 4; i++) {
		Effects[0][i] = fontDatabase->Find_Effect(Info.EffectOn[i].Get_Buffer(Info.EffectOn[i].Get_Length()));
		Effects[1][i] = fontDatabase->Find_Effect(Info.EffectConst[i].Get_Buffer(Info.EffectConst[i].Get_Length()));
		Effects[2][i] = fontDatabase->Find_Effect(Info.EffectOff[i].Get_Buffer(Info.EffectOff[i].Get_Length()));
		Effects[3][i] = fontDatabase->Find_Effect(Info.MouseOver[i].Get_Buffer(Info.MouseOver[i].Get_Length()));
		Effects[4][i] = fontDatabase->Find_Effect(Info.MouseClick[i].Get_Buffer(Info.MouseClick[i].Get_Length()));
		Effects[5][i] = fontDatabase->Find_Effect(Info.EffectTriggered[i].Get_Buffer(Info.EffectTriggered[i].Get_Length()));
	}
	if (Effects[0][0] == NULL && Effects[0][1] == NULL && Effects[0][2] == NULL) {
		Unknown440 = 1;
	}
	ColorIndex = 0;
	Colors[0] = fontDatabase->Find_Color(Info.Color[0]);
	Colors[1] = fontDatabase->Find_Color(Info.Color[1]);
	if (Colors[1] == NULL) {
		Colors[1] = Colors[0];
	}
	// the colours as floats 0..1 from the ini's 0..255 (Update_Text and the effects read them so); 10 with none

	if (Colors[0] != NULL) {
		const ColorInfoStruct *info = Colors[0];	// NAME 2 builder [info 2]: the ini colour read
		CurrentColor.Color.X = (float)info->RGB.X * 0.00392156f;
		CurrentColor.Color.Y = (float)info->RGB.Y * 0.00392156f;
		CurrentColor.Color.Z = (float)info->RGB.Z * 0.00392156f;
		CurrentColor.Alpha = 1.0f;
		TargetColor = CurrentColor;
		info = Colors[1];
		SecondColor.Color.X = (float)info->RGB.X * 0.00392156f;
		SecondColor.Color.Y = (float)info->RGB.Y * 0.00392156f;
		SecondColor.Color.Z = (float)info->RGB.Z * 0.00392156f;
		SecondColor.Alpha = 1.0f;
	} else {
		CurrentColor.Color.X = 10.0f;
		CurrentColor.Color.Y = 10.0f;
		CurrentColor.Color.Z = 10.0f;
		CurrentColor.Alpha = 1.0f;
		TargetColor = CurrentColor;
		SecondColor.Color.X = 0.0f;
		SecondColor.Color.Y = 0.0f;
		SecondColor.Color.Z = 0.0f;
		SecondColor.Alpha = 1.0f;
	}
	for (i = 0; i < 0xFF; i++) LetterRevealed[i] = 0;
	RevealedCount = 0;
	FontStruct *font = fontDatabase->Find_Font(Info.FontType[FontIndex], Scale);
	Font = font->font32Ptr;
	Underline = Info.Underline;
	if (Info.Underline) {
		UnderlineTexture.Unknown_6D8DC0(&Font, "_", 0);
	}
	Unknown4C5 = false;
	Unknown4E4 = true;
	Unknown4E6 = false;
}







// NOT EXACT: register (attempts.csv): the client keeps i in ebp and spills this across the loop (14 rows)
void FontSys::Set_Container(RenderObjClass *con)
{
	if (con != NULL) {
		int level = con->Get_Sort_Level();
		int count = con->Get_Num_Sub_Objects();
		for (int i = 0; i < count; i++) {
			RenderObjClass *sub = con->Get_Sub_Object(i);
			if (sub != NULL) {
				if (sub->Class_ID() != 0x1000D) {
					int sub_level = sub->Get_Sort_Level();
					if (sub_level != SORT_LEVEL_NONE && (sub_level < level || level == SORT_LEVEL_NONE)) {
						level = sub_level;
					}
				}
				sub->Release_Ref();
			}
		}
		switch (level) {
			case SORT_LEVEL_NONE:
				break;
			case 1:
				Set_Sort_Level(1);
				Disable_Sort();
				RenderObjClass::Set_Container(con);
				return;
			default:
				Set_Sort_Level(level - 1);
				Disable_Sort();
				RenderObjClass::Set_Container(con);
				return;
		}
	} else {
		Set_Sort_Level(SORT_LEVEL_NONE);
	}
	Enable_Sort();
	RenderObjClass::Set_Container(con);
}

// 0x6D5A80: a character cell's size: the text rectangle in 640 x 480 units, times Scale
void FontSys::Unknown_6D5A80(float &width, float &height)
{
	width = (640.0f / (float)Width) * (float)(TextRect[1] - TextRect[0]);
	height = (480.0f / (float)Height) * (float)(TextRect[3] - TextRect[2]);
	width *= Scale;
	height *= Scale;
}

// 0x6D5B10: the text rectangle in 640 x 480 units (0x6D5A80 without Scale)
void FontSys::Unknown_6D5B10(float &width, float &height) const	// NAME 1 neutral [width 2 builder, height 2 builder]
{
	width = (640.0f / (float)Width) * (float)(TextRect[1] - TextRect[0]);
	height = (480.0f / (float)Height) * (float)(TextRect[3] - TextRect[2]);
}

// 0x6D5B90
void FontSys::Get_Obj_Space_Bounding_Sphere(SphereClass &sphere) const
{
	AABoxClass box;
	Get_Obj_Space_Bounding_Box(box);
	sphere.Center = box.Center;
	sphere.Radius = (box.Extent.X > box.Extent.Y) ? box.Extent.X : box.Extent.Y;
}

// 0x6D5C10: the half sizes from 0x6D5B10 (inlined); Extent through Vector3::Set (y's by-value copy is the client's fld / fstp)
void FontSys::Get_Obj_Space_Bounding_Box(AABoxClass &box) const
{
	float x;	// NAME 2 builder: the half width
	float y;	// NAME 2 builder: the half height
	Unknown_6D5B10(x, y);
	x *= 0.5f, y *= 0.5f;
	if (Info.Justify[1] == 3) {
		box.Center.X = x;
	} else if (Info.Justify[1] == 4) {
		box.Center.X = -x;
	} else {
		box.Center.X = 0.0f;
	}
	if (Info.Justify[0] == 1) {
		box.Center.Y = -y;
	} else if (Info.Justify[0] == 2) {
		box.Center.Y = y;
	} else {
		box.Center.Y = 0.0f;
	}
	box.Center.Z = 0.0f;
	box.Extent.Set(x, y, 0.0f);
}

// 0x6D5D40: the screen rectangle +0x430 from the attach bone's box (clamped to 640 x 480 about the centre)
void FontSys::Reset_Effects()
{
	if (Object != NULL) {
		RenderObjClass *sub = Object->Get_Sub_Object_By_Name(Info.Attach);
		if (sub != NULL) {
			sub->Get_Position();	// the client's call 0x941E60 (0x6D5D72), its result unused
			AABoxClass box = sub->Get_Bounding_Box();
			int value = (int)(box.Center.X - box.Extent.X + Info.BoxOffset.X);
			Unknown430[0] = value < -320 ? -320 : (value > 320 ? 320 : value);
			value = (int)(box.Center.X + box.Extent.X - Info.BoxOffset.X);
			Unknown430[1] = value < -320 ? -320 : (value > 320 ? 320 : value);
			value = (int)(box.Center.Y + box.Extent.Y - Info.BoxOffset.Y);
			Unknown430[2] = value < -240 ? -240 : (value > 240 ? 240 : value);
			value = (int)(box.Center.Y - box.Extent.Y + Info.BoxOffset.Y);
			Unknown430[3] = value < -240 ? -240 : (value > 240 ? 240 : value);
			sub->Release_Ref();
			Unknown250 = 1;
			return;
		}
		Unknown250 = 2;
	}
}

void FontSys::Unknown_6D5EF0(int onoff)
{
	if (SoundEnabled || onoff) {
		RenderObjClass::Set_Hidden(onoff);
	}
}

// 0x6D6390: the text printed, sized and shown; +0x408 says it is the blank " " (the constructors' default)
void FontSys::Unknown_6D6390()
{
	const char *text = Info.Text;
	if (strcmp(text, " ") == 0) IsBlank = true; else IsBlank = false;
	Unknown4C4 = TextTexture.Unknown_6D8DC0(&Font, text, 0);
	TextRect[1] = TextWidth = Font->String_Pixel_Width(text);
	TextRect[3] = TextHeight = Font->Get_Height();
	Update_Text(false);
	if (Object != NULL && Info.Attach.Get_Length() > 0) {
		Object->Add_Sub_Object_To_Bone(this, Info.Attach);
	}
}

// 0xBFAE3C / 0xBFAE40 are WW3D::SyncTime / PreviousSyncTime (WW3D::Sync 0x918200 writes them): the frame time is
// WW3D::Get_Frame_Time() (the client reads the two statics inline).


// 0x6D5F40: the shader for Info.BlendType[FontIndex]; every case ends with no depth writes and an always-pass compare
void FontSys::Unknown_6D5F40(ShaderClass &shader)
{
	switch (Info.BlendType[FontIndex]) {
		case 0:
			shader = ShaderClass::_PresetAlphaShader;
			break;
		case 1:
			shader = ShaderClass::_PresetAlphaShader;
			shader.Set_Dst_Blend_Func(ShaderClass::DSTBLEND_ONE_MINUS_SRC_COLOR);
			break;
		case 2:
			shader = ShaderClass::_PresetAlphaShader;
			shader.Set_Dst_Blend_Func(ShaderClass::DSTBLEND_ONE);
			break;
		case 3:
			shader = ShaderClass::_PresetAlphaShader;
			shader.Set_Dst_Blend_Func(ShaderClass::DSTBLEND_SRC_ALPHA);
			break;
		case 4:
			shader = ShaderClass::_PresetMultiplicativeShader;
			shader.Set_Dst_Blend_Func(ShaderClass::DSTBLEND_SRC_COLOR);
			break;
		case 5:
			shader = ShaderClass::_PresetOpaqueShader;
			break;
		case 6:
			shader = ShaderClass::_PresetOpaqueShader;
			shader.Set_Alpha_Test(ShaderClass::ALPHATEST_ENABLE);
			break;
		default:
			shader = ShaderClass::_PresetAlphaShader;
			break;
	}
	shader.Set_Depth_Mask(ShaderClass::DEPTH_WRITE_DISABLE);
	shader.Set_Depth_Compare(ShaderClass::PASS_ALWAYS);
}

// 0x6D60C0: the delay before the text shows (+0x26C ms, counted in +0x270); true while it lasts. Plays Info.SoundOn when it ends
// (or at once without one) unless +0x440 says otherwise. The hidden bit is RenderObjClass's (+0x18; FontSys's Bits +0x2BC shadows it).
// Exact with the hide / show through Unknown_6D5EF0 and the last test through Get_Effect_Phase() / Is_Shown() (the inline units that cut the two Play copies as the client's)
bool FontSys::Unknown_6D60C0()
{
	if (Unknown274[6] == 0) {
		Unknown274[6] = 1;
		return false;
	}
	int frame = WW3D::Get_Frame_Time();
	int time = Unknown270;
	int delay = ShowDelay;
	if (time < delay) {
		Unknown274[0] = time;
		time += frame;
		Unknown_6D5EF0(true);
		Unknown270 = time;
		if (time < delay) {
			return true;
		}
	}
	if (delay > 0) {
		Unknown_6D5EF0(false);


		Unknown270 = time - delay;
		Unknown274[0] -= delay;
		ShowDelay = 0;
		Unknown274[1] = 0;
		if (Get_Effect_Phase() == 0 && Is_Shown()) {
			TheFontSoundManager->Play(Info.SoundOn);
		}
		return false;
	}
	if (Get_Effect_Phase() == 0 && time == 0 && Is_Shown()) {
		TheFontSoundManager->Play(Info.SoundOn);
	}
	if (Unknown274[6] != 0) {
		Unknown274[0] = Unknown270;
		Unknown270 += frame;
		Unknown274[3] += frame;
		Unknown274[1]++;
	}
	return false;
}








static inline void Pass_Vertex_Color(FontSys *f, float r, float g, float b, float a) { f->Set_Vertex_Color(Vector4(r, g, b, a)); }	// device (D302): inline-layer, holds 0x6D80A0 (written out: Set_Vertex_Color(Vector4(...)) at both sites, named or not, inlines Convert_Color_Clamp; D20)	// NAME 2 builder [f 2, r 2, g 2, b 2, a 2]: inline only: Update_Text's pass colour, one Set_Vertex_Color per layer (the client inlines Switch_To_Multi_Vertex_Color at both sites 0x6D6D55 / 0x6D6E24 and calls Convert_Color_Clamp)





/*
**	0x6D64C0 FontSys::Update_Text (the client's profile label): with unknown set (Render) it runs the delay (0x6D60C0),
**	places the text (the transform's translation), refreshes a clipped last line with "...", steps the effects
**	(0x6CA0C0 per list) and the timers; then, unless nothing changed (+0x4C5 with the same polygon count +0x4C8),
**	rebuilds the mesh: per pass (+0x444: 1 adds the second colour +0x4B4, offset by +0x418 / +0x41C) one quad per
**	strip of the text texture +0x2D0 (strips of Size pixels, stacked Height rows apart: 0x6D8DC0), clipped to the
**	text rectangle +0x420 and the screen rectangle +0x430, and the underline quad from +0x2E0's "_" (Underline).
**	Colours +0x494 / +0x4A4 / +0x4B4 are floats r, g, b, a (0x6D5170); FontStyleColorStructs (fontsys.h).
*/
// NOT EXACT 0x6D64C0: written from the client's code (0x6D64C0) for the POC; PT5->PT9->FC->B3->GN18->N28->F4: masked residue 1404 -> 148 -> 3 (regs 2, raw 145, 1507/1507 rows, frame 0xE4 / 0xE4): Unknown_6D8650() inlined, WWMath::Max for w / h, always.h max / min for the timer clamps (+0x294 / +0x2A4), strip_w, the clip limits and right, swap.h's swap for the y / v swap, the shader declared at its site, Get_Effect_Phase() at the effect tests, qw before qx and u_end before u_start, the position a Vector3, the strip's screen position / limits / clip / rect as int arrays (the client's frame) with vt through WWMath::Min(1.0f, vt), the last colour step held in a local across the pass loop's start value, 2 dead reads after site 7; every call and inline expansion is the client's (inlineprof), the zero register and the early returns too; left: 3 rows in one scheduling region (0x6D6A2E: the client stores width before size's fild and reads the texture before height; no order of the five statements gives it) and the slots inside the frame: the client's r1-r3 share 0x6c / 0x88 / 0x8c with the Vector3 at and the 64-bit temporary (its rect is no array; ours has rect[4] at 0xe4-0xf0 where the client has left, right, screen x, screen y), without rect[4] the frame is 0xD4 and the residue 7 (docs/attempts/6D64C0/f4_forms.py.txt, b22-b29)
void FontSys::Update_Text(int unknown)
{
	WWPROFILE("FontSys::Update_Text");
	float *color = &CurrentColor.Color.X;		// r, g, b, a now (through float pointers: the client reloads each channel as VC6 does only so; members, references or Vector3::operator[] keep them in registers, 2026-12-05)  // NAME 2 builder [color 2]
	float *target = &TargetColor.Color.X;		// r, g, b, a it moves to  // NAME 2 builder [target 2]
	float *second = &SecondColor.Color.X;		// the second pass's r, g, b  // NAME 2 builder [second 2]
	float *offset = (float *)&Unknown488;		// +0x488: an offset added to the position (floats)
	Vector3 pos(0.0f, 0.0f, 0.0f);	// NAME 2 builder [pos 2]: the text's place, set with unknown == 1 only (a Vector3: the client zeroes [esp+0xcc] and 0xd0, leaves 0xd4 unused, and loads X before sx's multiply at 0x6D6F6E)

	int i;

	if (unknown == 1) {
		Unknown444 = 0;
		if (Unknown_6D60C0()) {
			return;
		}
		if (TransformDirty) {
			TransformDirty = false;
			Reset_Effects();
		}
		if (CurrentLine > 0) {
			Unknown4C5 = false;
		}
		Vector3 at = Unknown_6D8650();





		pos = at;

		Transform[0][3] = at.X;
		Transform[1][3] = at.Y;
		Transform[2][3] = at.Z;
		int line_height = (int)((Scale * 480.0f) * TextHeight / Height);	// parenthesised: the client's (Scale * 480) * TextHeight order (0x6D664D); unparenthesised VC6 reassociates it to (TextHeight * Scale) * 480
		if (CurrentLine > 0 && (float)Unknown430[3] < at.Y) {
			float limit = (float)(Unknown430[3] + line_height);
			bool refresh = false;
			if (at.Y < limit && CurrentLine != LineCount && !Unknown406) {
				Unknown406 = true;
				refresh = true;
			} else if (at.Y > limit && CurrentLine != LineCount && Unknown406) {
				Unknown406 = false;
				refresh = true;
			}
			if (refresh) {
				StringClass text = Info.Text;		// flat: the client inlines the copy's first Get_Length (0x6D6719) and calls operator=
				// Unknown_6D8650() + WWMath::Max spend the budget that sends operator= out of line (0x6D6753)
				Append_Ellipsis(text);	// fontsys.h's shared "..." layer: the client calls the += copy's Get_Length and Store_Length (0x6D676E / 0x6D679B)
				char *buffer = text.Get_Buffer(text.Get_Length());
				Font.Peek()->XSpacing = Font.Peek()->MinXSpacing;
				Unknown4C4 = TextTexture.Unknown_6D8DC0(&Font, buffer, 0);
				TextWidth = Font->String_Pixel_Width(buffer);
				TextHeight = Font->Get_Height();
				Unknown4C5 = false;
				TextRect[1] = TextWidth;
				TextRect[3] = TextHeight;
			}
		}
		for (i = 0; i < 4; i++) {
			if (Is_Mouse_Over() && Unknown2F4[2] >= 0.5f) {
				Update_Effect(Effects[3][i]);
			}
			if (Unknown_6CD6F0()) {
				Update_Effect(Effects[4][i]);
			}
			if (Unknown274[12 + i] > 0) {
				Update_Effect(Effects[5][i]);
			}
			if (Get_Effect_Phase() == 0) {
				Update_Effect(Effects[0][i]);
			} else if (Get_Effect_Phase() == 1) {
				Update_Effect(Effects[1][i]);
			} else if (Get_Effect_Phase() == 2) {
				Update_Effect(Effects[2][i]);
			}
		}
		if (Unknown4E6) {
			float a = (float)WW3D::Get_Frame_Time() * 0.001f;
			a = a + a + color[3];
			color[3] = a;
			if (a > 1.0f) {
				color[3] = a - 1.0f;
			}
		}
		int elapsed = Unknown270 - Unknown274[0];
		if (Unknown274[8] > 0) {
			if (IsComplete) {
				Unknown274[8] = max(0, Unknown274[8] - elapsed);
			} else {
				Unknown274[8] = max(1, Unknown274[8] - elapsed);
			}

		}
		for (i = 0; i < 4; i++) {
			int left = Unknown274[12 + i] - elapsed;
			Unknown274[12 + i] = max(0, left);
		}
		TheFontSoundManager->Update();
		Unknown_6CCE60();
	}
	if (color[0] != target[0] || color[1] != target[1] || color[2] != target[2] || color[3] != target[3]) {
		Unknown4C5 = false;
	}
	int size = TextTexture.Size;
	int width = TextWidth;
	int height = TextHeight;
	TextureClass *texture = TextTexture.Texture;
	float step = 1.0f / (float)size;
	int strips = (width & (size - 1)) != 0 ? (int)((float)width * step + 1.0f) : (int)((float)width * step);
	float origin_x;
	if (Info.Justify[1] == 3) {
		origin_x = 0.0f;
	} else if (Info.Justify[1] == 4) {
		origin_x = (float)width;
	} else {
		origin_x = (float)(width / 2);
	}
	float origin_y;
	if (Info.Justify[0] == 1) {
		origin_y = 0.0f;
	} else if (Info.Justify[0] == 2) {
		origin_y = (float)height;
	} else {
		origin_y = (float)(height / 2);
	}
	int quads = 1; if (Unknown444 != 0) quads = 2;
	if (Underline && !IsBlank) {
		quads *= 2;
	}
	int polys = quads * strips * 2;
	if (Unknown4C5 && Unknown4C8[0] == polys) {
		return;
	}
	if (Unknown4C8[1] < polys) {
		Resize(polys, polys * 2);
		Unknown4C8[1] = polys;
	}
	Unknown4C5 = true;
	Unknown4C8[0] = polys;
	Reset_Mesh_Counters();
	ShaderClass shader; Unknown_6D5F40(shader); Set_Shader(shader);	// NAME 2 builder [shader 2]: the pass shader (Unknown_6D5F40 fills it, Set_Shader takes it), declared where the client constructs it (0x6D6B99)
	color[0] = Approach(color[0], target[0], 1.0f);		// the colour steps to the target, 1 a frame
	color[1] = Approach(color[1], target[1], 1.0f);
	float blue = Approach(color[2], target[2], 1.0f); int pass = Unknown444; color[2] = blue;	// NAME 2 builder [blue 2, pass 2]: the last step's value held while the pass loop's start value is read, then stored: the client's order (0x6D6CD1 +0x444 loaded, 0x6D6CD7 the fstp to +0x49C); pass: the layer drawn, 1 the second colour's copy under the text, 0 the text
	for (; pass >= 0; pass--) {
		if (pass) Pass_Vertex_Color(this, second[0], second[1], second[2], WWMath::Min(color[3], Unknown2F4[2]));
		else Pass_Vertex_Color(this, color[0], color[1], color[2], WWMath::Min(color[3], Unknown2F4[2]));
		int done = 0;
		for (int k = 0; k < strips; k++) {
			float fheight = (float)height;
			float strip_v = fheight * step;
			int strip_x = k * size;
			int strip_w = min(width - k * size, size);	// NAME 2 builder [strip_w 2]: the strip's width in texels; always.h's by-value min (0x6D6EE5: the difference stored, then size over it): with it the client's zero register (ebx from 0x6D6507) and merged early returns
			int screen[2], limit[2], span[2], clip[4], rect[4];	// NAME 2 builder [screen 2, limit 2, span 2, clip 2, rect 2]: the strip on the screen (x, y), its left / right and top / bottom limits, Unknown430 and TextRect scaled (l, r, t, b); arrays: the client's frame 0xE4 (its 0xe4 left and 0xf0 screen y allocated and never used, the values in registers)


			float u_size = (float)strip_w * step;
			float v0 = (float)(k * height) * step;
			float px;
			float top;
			if (pass != 0) {
				px = (float)strip_x - (origin_x - (float)Unknown418);
				top = origin_y - (float)DropOffsetY;
			} else {
				px = (float)strip_x - origin_x;
				top = origin_y;
			}
			float sx = (float)Width * (1.0f / 640.0f);
			float sy = (float)Height * (1.0f / 480.0f);
			screen[0] = (int)(pos.X * sx + px * Scale);	// x
			screen[1] = (int)(sy * pos.Y + top * Scale);	// y
			clip[0] = (int)(Unknown430[0] * sx);
			clip[1] = (int)(Unknown430[1] * sx);
			clip[2] = (int)(Unknown430[2] * sy);
			clip[3] = (int)(Unknown430[3] * sy);
			rect[0] = (int)(TextRect[0] * Scale);
			rect[1] = (int)(TextRect[1] * Scale);
			rect[2] = (int)(TextRect[2] * Scale);
			rect[3] = (int)(TextRect[3] * Scale);
			int c = (int)(done * Scale);
			int v = c - screen[0] + clip[0];	// NAME 1 neutral: a filler; a clip edge on the strip's own axis, set again for each of the four limits
			limit[0] = (int)((float)max(rect[0], v) / Scale);	// left
			v = c - screen[0] + clip[1];
			limit[1] = (int)((float)min(rect[1], v) / Scale);	// right
			v = screen[1] - clip[2];
			span[0] = (int)((float)max(rect[2], v) / Scale);	// top
			v = screen[1] - clip[3];
			span[1] = (int)((float)min(rect[3], v) / Scale);	// bottom
			limit[1] = max(limit[1], limit[0] + 1);	// the clip limits and this through always.h's by-value max / min (0x6D7078-0x6D7138: the first argument stored to a temporary, the second over it), the swap through swap.h: the 7 inline units after the shader's constructor with which the client calls ShaderClass::Reset 0x46C620 (5 or 6 keep it inline, 10 lose a Convert_Color_Clamp call)


			if (done <= limit[1] && done + strip_w >= limit[0]) {
				int qw = strip_w;		// NAME 2 builder [qw 2]: the quad's width in texels; qw before qx, u_end before u_start: the client's order (0x6D715B strip_w copied before the ftol, 0x6D7174 u_end stored before u_start's 0); with it limit[1] lives in its home slot ([esp+0xe8]) and done is reloaded as there
				int qx = (int)px;	// NAME 2 builder
				float u_end = u_size;	// NAME 2 builder
				float u_start = 0.0f;	// NAME 2 builder
				if (limit[0] > done) {
					int cut = limit[0] - done;	// NAME 2 builder
					qx += cut;
					qw -= cut;
					u_start = ((float)cut / (float)strip_w) * u_size;
				}
				if (qw + done > limit[1]) {
					qw = limit[1] - done;
					u_end = (float)qw * step;
				}
				int qy = (int)(top - (float)span[0]);	// NAME 2 builder
				float vt = (float)span[0] / fheight;	// NAME 2 builder
				int rows = span[1] - span[0];	// NAME 2 builder
				rows = rows < 0 ? 0 : rows;		// as ?: (the client's sets / dec / and at 0x6D71FE)


				vt = WWMath::Min(1.0f, vt);		// 1.0f first, as the client loads it (0x6D7208); one inline unit: with the arrays ShaderClass::Reset 0x46C620 is called only with it


				float va = vt * strip_v + v0;
				float v_size = ((float)rows / fheight) * strip_v;
				float xs = (640.0f / (float)Width * Scale) * Unknown2F4[0];
				float ys = (480.0f / (float)Height * Scale) * Unknown2F4[0];
				if (Unknown4DC > 1.0f) xs /= Unknown4DC;
				if (Unknown4E0 > 1.0f) ys /= Unknown4E0;
				float x = (float)qx * xs;
				float y = (float)qy * ys;
				float w = WWMath::Max(0.1f / Unknown4DC, xs * qw);

				float h = WWMath::Max(0.1f / Unknown4E0, (float)rows * ys);

				float v_low = v_size + va;
				float v_high = va;
				float lift = (Unknown2F4[1] + 1.0f) * h * 0.5f;
				float y_high = y - lift;
				float y_low = (y - h) + lift;
				if (y_low > y_high) {
					swap(y_low, y_high);
					swap(v_high, v_low);	// v_high first: its value is live on the x87 stack and v_low goes through ecx (0x6D736C)
				}
				Set_Texture(texture);
				Begin_Tri_Strip();
				Location(x, y_low, 0.0f);
				UV(u_start, v_low);
				End_Vertex();
				Location(x + w, y_low, 0.0f);
				UV(u_end, v_low);
				End_Vertex();
				Location(x, y_high, 0.0f);
				UV(u_start, v_high);
				End_Vertex();
				Location(x + w, y_high, 0.0f);
				UV(u_end, v_high);
				End_Vertex();
				End_Tri_Strip();
				if (Underline && !IsBlank) {	// the underline: +0x2E0's "_" cell, stretched
				int cell = UnderlineTexture.Size; float size2 = (float)cell;	// NAME 2 builder [cell 2, size2 2]: the underline cell's size as read and as a float (the client copies +0x2E0 to a slot before the fild, 0x6D7639: an int local; converted straight from the member the residue is 78)
				if (size2 > 0.0f) {
					float u2 = (float)Font->String_Pixel_Width("_") / size2;
					float v2 = (float)Font->Get_Height() / size2;
					float u_a = u2 * 0.2f;
					float u_b = u2 * 0.8f;
					TextureClass *line = UnderlineTexture.Texture; Set_Texture(line);	// NAME 2 builder [line 2]: the underline's texture, read into a local before the call (0x6D768B: in eax, loaded as Get_Height's result is stored)
					float drop = fheight * 0.083333336f;
					Begin_Tri_Strip();
					Location(x, y_low - drop, 0.0f);
					UV(u_a, v2);
					End_Vertex();
					Location(x + w, y_low - drop, 0.0f);
					UV(u_b, v2);
					End_Vertex();
					Location(x, y_high - drop, 0.0f);
					UV(u_a, 0.0f);
					End_Vertex(); Peek_Model(); Peek_Model();	// device (D302): dead-read x2, holds 0x6D8080 0x6D80A0 (the client's Vector2() through ??_H at underline sites 5-7, inline at 8)
					Location(x + w, y_high - drop, 0.0f);
					UV(u_b, 0.0f);
					End_Vertex();
					End_Tri_Strip();
				} }
			}
			done += strip_w;
		}
	}
}









































































































































































































// 0x6D8270: draws the text: places it on a pixel centre (a Vector3 in pixels built after the scales: the client's frame 0x84, x87 order)
void FontSys::Render(RenderInfoClass &rinfo)
{
	Unknown4C4 = false;
	if (Unknown440 <= 2) {
		G_ASSERT(SortLevel == SORT_LEVEL_NONE || !Model->Get_Flag(MeshGeometryClass::SORT));
		if (WW3D::Are_Static_Sort_Lists_Enabled() && SortLevel != SORT_LEVEL_NONE) {
			WW3D::Add_To_Static_Sort_List(this, SortLevel);
			return;
		}
		Vector3 pos = Get_Position();
		Update_Text(true);
		if (PolyCount != 0 && Is_Not_Hidden_At_All() && Unknown270 >= ShowDelay) {
			Matrix3D tm = Transform;
			Vector3 translation = tm.Get_Translation();	// NAME 2 builder [translation 2]: the text's place, scaled up by +0x4DC / +0x4E0
			if (Unknown4DC > 1.0f) translation.X *= Unknown4DC;
			if (Unknown4E0 > 1.0f) translation.Y *= Unknown4E0;
			float sx = 640.0f / (float)Width;
			float sy = 480.0f / (float)Height;
			Vector3 pixel(translation.X / sx, translation.Y / sy, 0.001f);	// NAME 2 builder [pixel 2]: the place in screen pixels, snapped to a pixel's centre and scaled back (defined after sx: the client's fld X; fmul sx at 0x6D8415)
			pixel.X = floor(pixel.X) + 0.5;
			pixel.Y = floor(pixel.Y) + 0.5;
			pixel.X *= sx;
			pixel.Y *= sy;
			if (Unknown4DC > 1.0f) pixel.X /= Unknown4DC;
			if (Unknown4E0 > 1.0f) pixel.Y /= Unknown4E0;
			tm.Set_Translation(pixel);
			DX8Wrapper::Set_Transform(D3DTS_WORLD, tm);
			Model->Render(rinfo);
		}
		Transform.Set_Translation(pos);
	}
}

// 0x6D8650: the text's position: +0x464 (with +0x302 set) or the transform's, plus +0x47C and the effects' offset +0x488
Vector3 FontSys::Unknown_6D8650()
{
	Vector3 pos;
	if (UseAbsolutePosition) {
		pos = Unknown464 + Position + Unknown488;
	} else {
		pos = Get_Position() + Position + Unknown488;
	}
	return pos;
}

void FontSys::Unknown_6D8780(float x, float y)
{
	if (x >= 1.0f) Unknown4DC = x;
	if (y >= 1.0f) Unknown4E0 = y;
}

// 0x6D87D0: the text (Info.Text)
const char *FontSys::Unknown_6D87D0()
{
	return Info.Text;
}

// 0x6D87F0 (D185's variant)
void FontSys::Set_Transform(const Matrix3D &m)
{
	RenderObjClass::Set_Transform(m);
	TransformDirty = true;
	if (LastTranslation != m.Get_Translation()) {
		LastTranslation = m.Get_Translation();
		Unknown4C5 = false;
	}
}

// 0x6D88C0
void FontSys::Set_Position(const Vector3 &v)
{
	RenderObjClass::Set_Position(v);
	TransformDirty = true;
	Unknown4C5 = false;
}

// 0x6D88F0: the screen rectangle the text is clipped to (+0x430: left, right, top, bottom)
void FontSys::Unknown_6D88F0(int left, int top, int right, int bottom)
{
	Unknown430[0] = left;
	Unknown430[2] = top;
	Unknown430[1] = right;
	Unknown430[3] = bottom;
	Unknown4C5 = false;
}

void FontSys::Set_Height(float height)
{
	Unknown4C5 = false;
	Unknown2F4[0] = height;
}

void FontSys::Set_Underline(bool on)
{
	Underline = on;
	if (on) {
		UnderlineTexture.Unknown_6D8DC0(&Font, "_", 0);
	}
	Unknown4C5 = false;
}

bool FontSys::Unknown_6D89C0()
{
	switch (Unknown440) {
		case 0:
			return Effects[0][0] == NULL && Effects[0][1] == NULL && Effects[0][2] == NULL;
		case 1:
			return Effects[1][0] == NULL && Effects[1][1] == NULL && Effects[1][2] == NULL;
		case 2:
			return Effects[2][0] == NULL && Effects[2][1] == NULL && Effects[2][2] == NULL;
	}
	return true;
}

void FontSys::Unknown_6D8A80(bool on)
{
	Unknown4E6 = on;
	if (!on) {
		CurrentColor.Alpha = 1.0f;
	}
}

/*
**	Reconstruction notes (fontsys.cpp)
**
**	The client's FontSys (fontmanager.h; was FontSys until 2026-11-03): a DynamicMeshClass(2, 4) that
**	draws one string template. __FILE__ 'e:\build\beta\G\app\Client\fontsys.cpp' (0xB92828) is used once, by
**	Render 0x6D8270's G_ASSERT on line 914 (DynamicMeshClass::Render's check, copied). The file's start (the
**	fontmanager.cpp | fontsys.cpp boundary between 0x6D2A70 and 0x6D47C0) is not settled: the constructors
**	0x6D47C0 / 0x6D4C70 are here as the class's own code, interim (D137).
**	Vtable 0xAFECB4 (122 slots, as DynamicMeshClass's): destructor 0x6D4C40 (the deleting form of the inline
**	~FontSys 0x67F230), Class_ID 0x67EF00, Get_Name 0x67EF20, Render 0x6D8270, Set_Container 0x6D5920,
**	Set_Transform 0x6D87F0, Set_Position 0x6D88C0, the bounding volumes 0x6D5B90 / 0x6D5C10, Set_Hidden 0x67EF40,
**	Is_Complete 0x67EEE0.
**	Functional (D64) for the POC client: FontSysEditGadget's constructor needs a real object with a table. Not yet
**	rebuilt: Update_Text 0x6D64C0, 0x6D8C50, 0x6D8DC0 (fonttexture.cpp).
**	The small setters 0x6D5EF0 (ui_registration.cpp's 0x5F8DB0), 0x6D8780 (cpacket.cpp's CLIENT_DAMAGE 100),
**	0x6D8940, 0x6D8970, 0x6D89C0 (ui_line_display.cpp) and 0x6D8A80 (gutter_data.cpp, ui_starbase.cpp) sit in the
**	client's address order. Compiler-made, not written: 0x6D8080 (`mov eax, ecx`: the out-of-line Vector2()
**	Update_Text's `??_H` calls with 8-byte elements), 0x6D8B70 / 0x6D8B80 (this -8 / -0x10 adjustor thunks to the
**	deleting destructor 0x6D4C40, from the secondary-base vtables). Render's G_ASSERT stands on the
**	client's line 914 (33 of the padding lines after Update_Text dropped).
*/
