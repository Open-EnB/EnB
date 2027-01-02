// Earth & Beyond client (reconstruction): app\client\fontsys.cpp. Notes at the end of the file.
#include "fontmanager.h"
#include "unknown_6ca0c0.h"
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
	Init_Style(object);
	Init_Text();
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
	Init_Style(object);
	Init_Text();
	Reset_Effects();
	ShowDelay = (int)(Info.Wait * 1000.0f);
}

// 0x6D5140: out of its container, then the reference dropped (~FontGroup, 0x6D0A70)
void FontSys::Destroy()
{
	Remove();
	Release_Ref();
}

struct UnknownFontSys2B4Struct { int Width; int Height; int Bits; bool Windowed; int TextWidth; int TextHeight; float Scale; void Init() { WW3D::Get_Device_Resolution(Width, Height, Bits, Windowed); TextWidth = 0; TextHeight = 0; Scale = 1.0f; } };	// NAME 2 builder [Width, Height, Bits, Windowed, TextWidth, TextHeight, Scale 1 neutral, UnknownFontSys2B4Struct 1 neutral, Init 1 neutral]: FontSys's names for the same bytes: neutral (D10): FontSys +0x2B4..+0x2CC (Width..Scale) as the sub-object 0x6D5170 initialises through its own pointer (edi = this + 0x2B4: the resolution call's four arguments and the three stores after it); provisional view until fontsys.h holds it
struct UnknownFontSys430Struct { int ClipRect[4]; char Unknown10[0x85]; bool IsMeshCurrent; void Set() { ClipRect[0] = -320; ClipRect[2] = 240; ClipRect[1] = 320; ClipRect[3] = -240; IsMeshCurrent = false; } };	// NAME 2 builder [ClipRect, IsMeshCurrent, UnknownFontSys430Struct 1 neutral, Set 1 neutral, Unknown10 1 neutral]: FontSys's names for the same bytes; FontSys +0x430 (the -320, 320, 240, -240 rect) and +0x4C5 (the flag setters clear) through one base, as 0x6D5170 stores them after the resolution call's pushes; provisional view (what object holds both is not known)

void FontSys::Init_Style(RenderObjClass *object)
{
	int i;
	CoordinateScaleX = 1.0f;
	CoordinateScaleY = 1.0f;
	Object = object;
	SoundEnabled = true;
	IsSelected = false;
	Unknown402 = false;
	UseAbsolutePosition = false;
	IsComplete = false;
	RestoreText = false;
	IsTruncated = false;
	IsBlank = false;
	TransformDirty = true;
	EffectPhase = 0;
	FontIndex = 0;
	EndAction = 0;
	MouseArea = 2;
	Unknown410 = 0;
	DropLayer = 0;
	ScaleRotationAlpha[0] = 1.0f;
	ScaleRotationAlpha[1] = -1.0f;
	ScaleRotationAlpha[2] = 1.0f;
	StretchSpacing = 0;
	LineStopY = 0.0f;
	ScrollDistance = 0;
	LineCount = 0;
	CurrentLine = 0;
	DropOffsetX = 0;
	DropOffsetY = 0;
	TextRect[0] = 0;
	TextRect[2] = 0;
	TextRect[1] = 1000;
	TextRect[3] = 1000;
	EffectOffset[2] = 0;
	EffectOffset[1] = 0;
	EffectOffset[0] = 0;
	UnknownFontSys430Struct &rect = *(UnknownFontSys430Struct *)ClipRect;	// NAME 2 builder: screen rectangle and its flag
	rect.IsMeshCurrent = false;
	MeshPolys[0] = -1;
	MeshPolys[1] = -1;
	LastTranslation.X = 0.0f;
	LastTranslation.Y = 0.0f;
	LastTranslation.Z = 0.0f;
	Position.Z = 0.0f;
	const TPoint2D<float> &offset = Info.Offset;	// NAME 2 builder: offset from the string definition
	Position.X = offset.X * 640.0f;
	Position.Y = offset.Y * 480.0f;
	HomePosition = Position;
	rect.Set();
	((UnknownFontSys2B4Struct *)&Width)->Init();
	((UnknownFontSys254Struct *)ChangeTimers)->Reset();
	for (i = 0; i < 4; i++) {
		Effects[0][i] = fontDatabase->Find_Effect(Info.EffectOn[i].Get_Buffer(Info.EffectOn[i].Get_Length()));
		Effects[1][i] = fontDatabase->Find_Effect(Info.EffectConst[i].Get_Buffer(Info.EffectConst[i].Get_Length()));
		Effects[2][i] = fontDatabase->Find_Effect(Info.EffectOff[i].Get_Buffer(Info.EffectOff[i].Get_Length()));
		Effects[3][i] = fontDatabase->Find_Effect(Info.MouseOver[i].Get_Buffer(Info.MouseOver[i].Get_Length()));
		Effects[4][i] = fontDatabase->Find_Effect(Info.MouseClick[i].Get_Buffer(Info.MouseClick[i].Get_Length()));
		Effects[5][i] = fontDatabase->Find_Effect(Info.EffectTriggered[i].Get_Buffer(Info.EffectTriggered[i].Get_Length()));
	}
	if (Effects[0][0] == NULL && Effects[0][1] == NULL && Effects[0][2] == NULL) {
		EffectPhase = 1;
	}
	ColorIndex = 0;
	Colors[0] = fontDatabase->Find_Color(Info.Color[0]);
	Colors[1] = fontDatabase->Find_Color(Info.Color[1]);
	if (Colors[1] == NULL) {
		Colors[1] = Colors[0];
	}
	// the colours as floats 0..1 from the ini's 0..255 (Update_Text and the effects read them so); 10 with none

	if (Colors[0] != NULL) {
		const ColorInfo *info = Colors[0];	// NAME 2 builder [info 2]: the ini colour read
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
		UnderlineTexture.Print_Text(&Font, "_", 0);
	}
	IsMeshCurrent = false;
	IsMouseEnabled = true;
	IsFlashing = false;
}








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
				Enable_Sort();
				break;
			case 1:
				Set_Sort_Level(1);
				Disable_Sort();
				break;
			default:
				Set_Sort_Level(level - 1);
				Disable_Sort();
				break;
		}
	} else {
		Set_Sort_Level(SORT_LEVEL_NONE);
		Enable_Sort();
	}
	RenderObjClass::Set_Container(con);
}


// 0x6D5A80: a character cell's size: the text rectangle in 640 x 480 units, times Scale
void FontSys::Get_Scaled_Text_Size(float &width, float &height)
{
	width = (640.0f / (float)Width) * (float)(TextRect[1] - TextRect[0]);
	height = (480.0f / (float)Height) * (float)(TextRect[3] - TextRect[2]);
	width *= Scale;
	height *= Scale;
}

// 0x6D5B10: the text rectangle in 640 x 480 units (0x6D5A80 without Scale)
void FontSys::Get_Text_Size(float &width, float &height) const	// NAME 2 builder [width 2, height 2]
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
	Get_Text_Size(x, y);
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
			ClipRect[0] = value < -320 ? -320 : (value > 320 ? 320 : value);
			value = (int)(box.Center.X + box.Extent.X - Info.BoxOffset.X);
			ClipRect[1] = value < -320 ? -320 : (value > 320 ? 320 : value);
			value = (int)(box.Center.Y + box.Extent.Y - Info.BoxOffset.Y);
			ClipRect[2] = value < -240 ? -240 : (value > 240 ? 240 : value);
			value = (int)(box.Center.Y - box.Extent.Y + Info.BoxOffset.Y);
			ClipRect[3] = value < -240 ? -240 : (value > 240 ? 240 : value);
			sub->Release_Ref();
			MouseArea = 1;
			return;
		}
		MouseArea = 2;
	}
}

void FontSys::Set_Hidden_If_Shown(int onoff)
{
	if (SoundEnabled || onoff) {
		RenderObjClass::Set_Hidden(onoff);
	}
}

// 0x6D5F40: the shader for Info.BlendType[FontIndex]; every case ends with no depth writes and an always-pass compare
void FontSys::Get_Blend_Shader(ShaderClass &shader)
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

// 0xBFAE3C / 0xBFAE40 are WW3D::SyncTime / PreviousSyncTime (WW3D::Sync 0x918200 writes them): the frame time is
// WW3D::Get_Frame_Time() (the client reads the two statics inline).


// 0x6D60C0: the delay before the text shows (+0x26C ms, counted in +0x270); true while it lasts. Plays Info.SoundOn when it ends
// (or at once without one) unless +0x440 says otherwise. The hidden bit is RenderObjClass's (+0x18; FontSys's Bits +0x2BC shadows it).
// Exact with the hide / show through Set_Hidden_If_Shown and the last test through Get_Effect_Phase() / Is_Shown() (the inline units that cut the two Play copies as the client's)
bool FontSys::Update_Show_Delay()
{
	if (EffectClocks[6] == 0) {
		EffectClocks[6] = 1;
		return false;
	}
	int frame = WW3D::Get_Frame_Time();
	int time = EffectTime;	// NAME 2 builder [time 2]
	int delay = ShowDelay;
	if (time < delay) {
		EffectClocks[0] = time;
		time += frame;
		Set_Hidden_If_Shown(true);
		EffectTime = time;
		if (time < delay) {
			return true;
		}
	}
	if (delay > 0) {
		Set_Hidden_If_Shown(false);


		EffectTime = time - delay;
		EffectClocks[0] -= delay;
		ShowDelay = 0;
		EffectClocks[1] = 0;
		if (Get_Effect_Phase() == 0 && Is_Shown()) {
			TheFontSoundManager->Play(Info.SoundOn);
		}
		return false;
	}
	if (Get_Effect_Phase() == 0 && time == 0 && Is_Shown()) {
		TheFontSoundManager->Play(Info.SoundOn);
	}
	if (EffectClocks[6] != 0) {
		EffectClocks[0] = EffectTime;
		EffectTime += frame;
		EffectClocks[3] += frame;
		EffectClocks[1]++;
	}
	return false;
}

// 0x6D6390: the text printed, sized and shown; +0x408 says it is the blank " " (the constructors' default)
void FontSys::Init_Text()
{
	const char *text = Info.Text;	// NAME 2 builder
	if (strcmp(text, " ") == 0) IsBlank = true; else IsBlank = false;
	TextureChanged = TextTexture.Print_Text(&Font, text, 0);
	TextRect[1] = TextWidth = Font->String_Pixel_Width(text);
	TextRect[3] = TextHeight = Font->Get_Height();
	Update_Text(false);
	if (Object != NULL && Info.Attach.Get_Length() > 0) {
		Object->Add_Sub_Object_To_Bone(this, Info.Attach);
	}
}














/*
**	0x6D64C0 FontSys::Update_Text (the client's profile label): with advance set (Render) it runs the delay (0x6D60C0),
**	places the text (the transform's translation), refreshes a clipped last line with "...", steps the effects
**	(0x6CA0C0 per list) and the timers; then, unless nothing changed (+0x4C5 with the same polygon count +0x4C8),
**	rebuilds the mesh: per pass (+0x444: 1 adds the second colour +0x4B4, offset by +0x418 / +0x41C) one quad per
**	strip of the text texture +0x2D0 (strips of Size pixels, stacked Height rows apart: 0x6D8DC0), clipped to the
**	text rectangle +0x420 and the screen rectangle +0x430, and the underline quad from +0x2E0's "_" (Underline).
**	Colours +0x494 / +0x4A4 / +0x4B4 are floats r, g, b, a (0x6D5170); FontStyleColorStructs (fontsys.h).
*/
void FontSys::Update_Text(int advance)	// NAME 2 builder [advance 2]
{
	WWPROFILE("FontSys::Update_Text");
	float *color = &CurrentColor.Color.X;		// r, g, b, a now (through float pointers: the client reloads each channel as VC6 does only so; members, references or Vector3::operator[] keep them in registers, 2026-12-05)  // NAME 2 builder [color 2]
	float *target = &TargetColor.Color.X;		// r, g, b, a it moves to  // NAME 2 builder [target 2]

	Vector3 pos(0.0f, 0.0f, 0.0f);	// NAME 2 builder [pos 2]: the text's place, set with advance == 1 only (a Vector3: the client zeroes [esp+0xcc] and 0xd0, leaves 0xd4 unused, and loads X before sx's multiply at 0x6D6F6E)

	int i;

	if (advance == 1) {
		DropLayer = 0;
		if (Update_Show_Delay()) {
			return;
		}
		if (TransformDirty) {
			TransformDirty = false;
			Reset_Effects();
		}
		if (CurrentLine > 0) {
			IsMeshCurrent = false;
		}
		pos = Get_Text_Position();
		Transform.Set_Translation(pos);

		int line_height = (int)((Scale * 480.0f) * TextHeight / Height);	// parenthesised: the client's (Scale * 480) * TextHeight order (0x6D664D); unparenthesised VC6 reassociates it to (TextHeight * Scale) * 480
		if (CurrentLine > 0 && (float)ClipRect[3] < pos.Y) {
			float limit = (float)(ClipRect[3] + line_height);	// NAME 2 builder [limit 2]
			bool refresh = false;
			if (pos.Y < limit && CurrentLine != LineCount && !IsTruncated) {
				IsTruncated = true;
				refresh = true;
			} else if (pos.Y > limit && CurrentLine != LineCount && IsTruncated) {
				IsTruncated = false;
				refresh = true;
			}
			if (refresh) {
				StringClass text = Info.Text;		// flat: the client inlines the copy's first Get_Length (0x6D6719) and calls operator=
				// with Get_Text_Position() + WWMath::Max the client's operator= is called out of line (0x6D6753)
				Append_Ellipsis(text);	// fontsys.h's shared "..." layer: the client calls the += copy's Get_Length and Store_Length (0x6D676E / 0x6D679B)
				char *buffer = text.Get_Buffer(text.Get_Length());
				Font.Peek()->XSpacing = Font.Peek()->MinXSpacing;
				TextureChanged = TextTexture.Print_Text(&Font, buffer, 0);
				TextWidth = Font->String_Pixel_Width(buffer);
				TextHeight = Font->Get_Height();
				IsMeshCurrent = false;
				TextRect[1] = TextWidth;
				TextRect[3] = TextHeight;
			}
		}
		for (i = 0; i < 4; i++) {
			if (Is_Mouse_Over() && ScaleRotationAlpha[2] >= 0.5f) {
				Update_Effect(Effects[3][i]);
			}
			if (Is_Mouse_Clicked()) {
				Update_Effect(Effects[4][i]);
			}
			if (EffectClocks[12 + i] > 0) {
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
		if (IsFlashing) {
			float alpha = (float)WW3D::Get_Frame_Time() / 1000.0f;	// NAME 2 builder
			alpha = alpha + alpha + color[3];
			color[3] = alpha;
			if (alpha > 1.0f) {
				color[3] = alpha - 1.0f;
			}
		}
		int elapsed = EffectTime - EffectClocks[0];	// NAME 2 builder [elapsed 2]
		if (EffectClocks[8] > 0) {
			if (IsComplete) {
				EffectClocks[8] = max(0, EffectClocks[8] - elapsed);
			} else {
				EffectClocks[8] = max(1, EffectClocks[8] - elapsed);
			}

		}
		for (i = 0; i < 4; i++) {
			int left = EffectClocks[12 + i] - elapsed;	// NAME 2 builder [left 2]
			EffectClocks[12 + i] = max(0, left);
		}
		TheFontSoundManager->Update();
		Update_Effect_Timers();
	}
	if (color[0] != target[0] || color[1] != target[1] || color[2] != target[2] || color[3] != target[3]) {
		IsMeshCurrent = false;
	}
	int size = TextTexture.Size;
	int width = TextWidth;
	TextureClass *texture = TextTexture.Texture;
	int height = TextHeight;	// NAME 2 builder: height in pixels of each stacked strip
	float step = 1.0f / (float)size;
	// The separate products keep the width spill ahead of the size conversion in VC6.
	int strips = (int)((width & (size - 1)) != 0	// NAME 2 builder: horizontal strips covering TextWidth
		? ((float)width * step) + 1.0f
		: ((float)width * step));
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
	int quads = 1; if (DropLayer != 0) quads = 2;	// NAME 2 builder [quads 2]
	if (Underline && !IsBlank) {
		quads *= 2;
	}
	int polys = quads * strips * 2;
	if (IsMeshCurrent && MeshPolys[0] == polys) {
		return;
	}
	if (MeshPolys[1] < polys) {
		Resize(polys, polys * 2);
		MeshPolys[1] = polys;
	}
	IsMeshCurrent = true;
	MeshPolys[0] = polys;
	Reset_Mesh_Counters();
	ShaderClass shader; Get_Blend_Shader(shader); Set_Shader(shader);	// NAME 2 builder [shader 2]: the pass shader (Get_Blend_Shader fills it, Set_Shader takes it), declared where the client constructs it (0x6D6B99)
	color[0] = Approach(color[0], target[0], 1.0f);		// the colour steps to the target, 1 a frame
	color[1] = Approach(color[1], target[1], 1.0f);
	float blue = Approach(color[2], target[2], 1.0f); int pass = DropLayer; color[2] = blue;	// NAME 2 builder [blue 2, pass 2]: the last step's value held while the pass loop's start value is read, then stored: the client's order (0x6D6CD1 +0x444 loaded, 0x6D6CD7 the fstp to +0x49C); pass: the layer drawn, 1 the second colour's copy under the text, 0 the text
	for (; pass >= 0; pass--) {
		if (pass) {
			// NAME 2 builder [pass_color 2]: second layer RGB at 0x6D6D24 with the text's capped alpha
			Vector4 pass_color(SecondColor.Color.X, SecondColor.Color.Y, SecondColor.Color.Z,
				WWMath::Min(CurrentColor.Alpha, ScaleRotationAlpha[2]));
			Set_Vertex_Color(pass_color);
		} else {
			// NAME 2 builder [pass_color 2]: text RGB at 0x6D6DF3 with the same capped alpha
			Vector4 pass_color(CurrentColor.Color.X, CurrentColor.Color.Y, CurrentColor.Color.Z,
				WWMath::Min(CurrentColor.Alpha, ScaleRotationAlpha[2]));
			Set_Vertex_Color(pass_color);
		}
		int done = 0;
		for (int k = 0; k < strips; k++) {
			float fheight = (float)height;
			float strip_v = fheight * step;
			int strip_x = k * size;
			int strip_w = min(width - k * size, size);	// NAME 2 builder [strip_w 2]: the strip's width in texels; always.h's by-value min (0x6D6EE5: the difference stored, then size over it): with it the client's zero register (ebx from 0x6D6507) and merged early returns
			int screen[2], limit[2], span[2];	// NAME 2 builder [screen 2, limit 2, span 2]: screen position, horizontal and vertical pixel limits
			int clip_x[2], clip_y[2], rect_x[2], rect_y[2];	// NAME 2 builder [clip_x 2, clip_y 2, rect_x 2, rect_y 2]: scaled clip and text bounds on each axis


			float u_size = (float)strip_w * step;
			float v0 = (float)(k * height) * step;
			float px = (float)strip_x;	// NAME 2 builder: horizontal strip position before scaling to screen pixels
			float top;
			if (pass != 0) {
				px -= origin_x - (float)DropOffsetX;
				top = origin_y - (float)DropOffsetY;
			} else {
				px -= origin_x;
				top = origin_y;
			}
			float sx = (float)Width * (1.0f / 640.0f);
			float sy = (float)Height * (1.0f / 480.0f);
			float screen_y = sy;	// NAME 2 builder: the projected y coordinate before conversion to pixels
			screen[0] = (int)(pos.X * sx + px * Scale);	// x
			screen_y *= pos.Y;
			screen_y += top * Scale;
			screen[1] = (int)screen_y;	// y
			clip_x[0] = (int)(ClipRect[0] * sx);
			clip_x[1] = (int)(ClipRect[1] * sx);
			clip_y[0] = (int)(ClipRect[2] * sy);
			clip_y[1] = (int)(ClipRect[3] * sy);
			rect_x[0] = (int)(TextRect[0] * Scale);
			rect_x[1] = (int)(TextRect[1] * Scale);
			rect_y[0] = (int)(TextRect[2] * Scale);
			rect_y[1] = (int)(TextRect[3] * Scale);
			int c = (int)(done * Scale);
			limit[0] = (int)((float)max(rect_x[0], c - screen[0] + clip_x[0]) / Scale);	// left
			limit[1] = (int)((float)min(rect_x[1], c - screen[0] + clip_x[1]) / Scale);	// right
			span[0] = (int)((float)max(rect_y[0], screen[1] - clip_y[0]) / Scale);	// top
			span[1] = (int)((float)min(rect_y[1], screen[1] - clip_y[1]) / Scale);	// bottom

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
				float xs = (640.0f / (float)Width * Scale) * ScaleRotationAlpha[0];	// NAME 2 builder [xs 2, ys 2]: the cell's x / y scale
				float ys = (480.0f / (float)Height * Scale) * ScaleRotationAlpha[0];
				if (CoordinateScaleX > 1.0f) xs /= CoordinateScaleX;
				if (CoordinateScaleY > 1.0f) ys /= CoordinateScaleY;
				float x = (float)qx * xs;
				float y = (float)qy * ys;
				float w = WWMath::Max(0.1f / CoordinateScaleX, xs * qw);	// NAME 2 builder [w 2]

				float h = WWMath::Max(0.1f / CoordinateScaleY, (float)rows * ys);	// NAME 2 builder [h 2]

				float v_low = v_size + va;
				float v_high = va;
				float lift = (ScaleRotationAlpha[1] + 1.0f) * h * 0.5f;	// NAME 2 builder [lift 2]: how far the cell's corners rise and fall (the rotation)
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
					End_Vertex();
					Location(x + w, y_high - drop, 0.0f);
					Vector2 uv;	// NAME 2 builder: the last underline vertex has U from u_b and zero V (0x6D7A50)
					uv.Set(u_b, 0.0f);
					UV(uv);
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
	TextureChanged = false;
	if (EffectPhase <= 2) {
		G_ASSERT(SortLevel == SORT_LEVEL_NONE || !Model->Get_Flag(MeshGeometryClass::SORT));
		if (WW3D::Are_Static_Sort_Lists_Enabled() && SortLevel != SORT_LEVEL_NONE) {
			WW3D::Add_To_Static_Sort_List(this, SortLevel);
			return;
		}
		Vector3 pos = Get_Position();
		Update_Text(true);
		if (PolyCount != 0 && Is_Not_Hidden_At_All() && EffectTime >= ShowDelay) {
			Matrix3D tm = Transform;
			Vector3 translation = tm.Get_Translation();	// NAME 2 builder [translation 2]: the text's place, scaled up by +0x4DC / +0x4E0
			if (CoordinateScaleX > 1.0f) translation.X *= CoordinateScaleX;
			if (CoordinateScaleY > 1.0f) translation.Y *= CoordinateScaleY;
			float sx = 640.0f / (float)Width;
			float sy = 480.0f / (float)Height;
			Vector3 pixel(translation.X / sx, translation.Y / sy, 0.001f);	// NAME 2 builder [pixel 2]: the place in screen pixels, snapped to a pixel's centre and scaled back (defined after sx: the client's fld X; fmul sx at 0x6D8415)
			pixel.X = floor(pixel.X) + 0.5;
			pixel.Y = floor(pixel.Y) + 0.5;
			pixel.X *= sx;
			pixel.Y *= sy;
			if (CoordinateScaleX > 1.0f) pixel.X /= CoordinateScaleX;
			if (CoordinateScaleY > 1.0f) pixel.Y /= CoordinateScaleY;
			tm.Set_Translation(pixel);
			DX8Wrapper::Set_Transform(D3DTS_WORLD, tm);
			Model->Render(rinfo);
		}
		Transform.Set_Translation(pos);
	}
}

// 0x6D8650: the text's position: +0x464 (with +0x302 set) or the transform's, plus +0x47C and the effects' offset +0x488
Vector3 FontSys::Get_Text_Position()
{
	Vector3 pos;
	if (UseAbsolutePosition) {
		pos = AbsolutePosition + Position + EffectOffset;
	} else {
		pos = Get_Position() + Position + EffectOffset;
	}
	return pos;
}

void FontSys::Set_Coordinate_Scale(float x, float y)
{
	if (x >= 1.0f) CoordinateScaleX = x;
	if (y >= 1.0f) CoordinateScaleY = y;
}

// 0x6D87D0: the text (Info.Text)
const char *FontSys::Peek_Text()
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
		IsMeshCurrent = false;
	}
}

// 0x6D88C0
void FontSys::Set_Position(const Vector3 &v)
{
	RenderObjClass::Set_Position(v);
	TransformDirty = true;
	IsMeshCurrent = false;
}

// 0x6D88F0: the screen rectangle the text is clipped to (+0x430: left, right, top, bottom)
void FontSys::Set_Clip_Rect(int left, int top, int right, int bottom)
{
	ClipRect[0] = left;
	ClipRect[2] = top;
	ClipRect[1] = right;
	ClipRect[3] = bottom;
	IsMeshCurrent = false;
}

void FontSys::Set_Height(float height)
{
	IsMeshCurrent = false;
	ScaleRotationAlpha[0] = height;
}

void FontSys::Set_Underline(bool on)
{
	Underline = on;
	if (on) {
		UnderlineTexture.Print_Text(&Font, "_", 0);
	}
	IsMeshCurrent = false;
}

bool FontSys::Has_No_Phase_Effects()
{
	switch (EffectPhase) {
		case 0:
			return Effects[0][0] == NULL && Effects[0][1] == NULL && Effects[0][2] == NULL;
		case 1:
			return Effects[1][0] == NULL && Effects[1][1] == NULL && Effects[1][2] == NULL;
		case 2:
			return Effects[2][0] == NULL && Effects[2][1] == NULL && Effects[2][2] == NULL;
	}
	return true;
}

void FontSys::Set_Flashing(bool on)
{
	IsFlashing = on;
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
**	Update_Text 0x6D64C0 constructs the last underline vertex differently from the other three. Its
**	UV buffer has the Vector2 array construction inline at 0x6D7A18.
**	The small setters 0x6D5EF0 (ui_registration.cpp's 0x5F8DB0), 0x6D8780 (cpacket.cpp's CLIENT_DAMAGE 100),
**	0x6D8940, 0x6D8970, 0x6D89C0 (ui_line_display.cpp) and 0x6D8A80 (gutter_data.cpp, ui_starbase.cpp) sit in the
**	client's address order. Compiler-made, not written: 0x6D8080 (`mov eax, ecx`: the out-of-line Vector2()
**	Update_Text's `??_H` calls with 8-byte elements), 0x6D8B70 / 0x6D8B80 (this -8 / -0x10 adjustor thunks to the
**	deleting destructor 0x6D4C40, from the secondary-base vtables). Render's G_ASSERT stands on the
**	client's line 914 (33 of the padding lines after Update_Text dropped).
*/
