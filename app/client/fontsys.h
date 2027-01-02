// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Interim placement (D137): the text render object and its helpers, out of fontmanager.h: the client's fonttexture, unknown_51c800 and unknown_6ca0c0 objects have no
**	<string> initialiser, so the header they took FontSys and its structs from reaches neither <string> nor hash_map.h.
*/
#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __FONTSYS_H	// NAME 1 [fontsys.h]: neutral, what it declares (D10)
#define __FONTSYS_H

#include "..\..\wwlib\refcount.h"
#include "..\..\wwlib\ref_ptr.h"
#include "..\..\wwlib\wwstring.h"
#include "..\..\wwlib\point.h"
#include "..\..\ww3d2\dynamesh.h"
#include "fontstring.h"	// FontStringStruct (FontSys::Info)

class StringInfo;  // NAME 5 thunk confirmed: a class (stl30k)

class Font32Bit;

struct FontStyleColorStruct  // NAME 1 [FontStyleColorStruct]: neutral (D10): 16 bytes, a colour r, g, b (0..1) and its alpha (0x6D5170, Update_Text, 0x6CA0C0); not a Vector4: its copy is the client's inline cost (0x63AC60 holds only with it, 2026-12-05)
{
	Vector3 Color;														// +0x00  // NAME 3 agree qwen+sonnet: what 0x6D1010 stores
	float Alpha;														// +0x0C: the alpha (FADE's)  // NAME 2: what it holds; was Unknown0C
};

// Moves value toward target by step without passing it (the client's inlined pattern in every gradual font effect:
// unknown_6ca0c0.cpp's fades and moves, Update_Text's colour, a step of 1 a frame).  // NAME 2: what it does
inline float Approach(float value, float target, float step)	// NAME 2 builder [Approach 2, value 2, target 2, step 2]: what it does
{
	if (value > target) {
		value -= step;
		if (target > value) value = target;
	} else if (value < target) {
		value += step;
		if (target < value) value = target;
	}
	return value;
}

class Unknown_6D8B90Class  // NAME 1 [Unknown_6D8B90Class]: neutral (D10): 16 bytes, a 32 x 32 texture; counted in 0xBE67CC (FontSys +0x2D0 / +0x2E0)
{
public:
	Unknown_6D8B90Class();												// 0x6D8B90
	~Unknown_6D8B90Class();												// 0x6D8C50
	bool Is_Printed(RefCountPtr<Font32Bit> *font, const char *str);			// 0x6D8D30: Texture made from str with *font already (inlined in 0x6D8DC0)  // NAME 2: what it tests
	bool Print_Text(RefCountPtr<Font32Bit> *font, const char *str, int strips);	// 0x6D8DC0 (fonttexture.cpp): the text into the texture (Font32Bit::Print_To_Surface)  // NAME 2 builder [Print_Text 2, strips 2, font 2 builder, str 2 builder]: prints the string into the texture; was Unknown_6D8DC0

	int Size;															// +0x00: 0x20  // NAME 2: what the constructor gives the texture
	char *Text;															// +0x04: the text last printed (nstrdup; 0x6D8DC0, 0x6D8C50)  // NAME 2: what it holds
	RefCountPtr<Font32Bit> Font;										// +0x08: the font it was printed with (released after the destructor's EH state: a member)  // NAME 2: what it holds
	TextureClass *Texture;												// +0x0C  // NAME 3 agree qwen+sonnet: what it holds

	static int Count;													// 0xBE67CC: live objects (0x6D8C50 frees 0xBE67C8 at 0)  // NAME 3 agree qwen+sonnet: what 0x6D8B90 / 0x6D8C50 do with it
	static int CreatedCount;											// 0xBE67D8: 0x6D8B90 counts up  // NAME 2 builder [CreatedCount 2]: counted up by the constructor only; was Unknown_BE67D8
};

class FontSys : public DynamicMeshClass  // NAME 5: the client's (Get_Name 0x67EF20 "FontSys", the profile labels 'FontSys::Change_Text' / 'FontSys::Update_Text'; 0x4E8 bytes; 0x6D47C0 builds the DynamicMeshClass(2, 4) base, vtable 0xAFECB4)
{
public:
	FontSys(const char *name, RenderObjClass *object, const char *text);	// 0x6D47C0: the string template named name (FontDatabaseClass::Find_String)  // NAME 1 [object]: neutral (D10)
	FontSys(StringInfo def, RenderObjClass *object, const char *text);	// 0x6D4C70: from a string template (0x6CE990)  // NAME 1 [def, object]: neutral (D10)
	// ~FontSys: implicit, 0x67F230 (no vptr stores, Font released as a member: EH state 1), 0x6D4C40 its deleting form

	virtual bool Is_Complete(void) { return IsComplete; }					// 0x67EEE0  // NAME 2: RenderObjClass's
	virtual int Class_ID(void) const { return 0x1000D; }					// 0x67EF00  // NAME 2: RenderObjClass's
	virtual const char *Get_Name(void) const { return "FontSys"; }		// 0x67EF20  // NAME 3 agree qwen+sonnet: RenderObjClass's
	virtual void Set_Hidden(int onoff) { SoundEnabled = (onoff == 0); RenderObjClass::Set_Hidden(onoff); }	// 0x67EF40  // NAME 3 agree qwen+sonnet: RenderObjClass's
	virtual void Render(RenderInfoClass &rinfo);							// 0x6D8270  // NAME 2: RenderObjClass's
	virtual void Set_Container(RenderObjClass *con);						// 0x6D5920  // NAME 2: RenderObjClass's
	virtual void Set_Transform(const Matrix3D &m);						// 0x6D87F0  // NAME 2: RenderObjClass's
	virtual void Set_Position(const Vector3 &v);							// 0x6D88C0  // NAME 2: RenderObjClass's
	virtual void Get_Obj_Space_Bounding_Sphere(SphereClass &sphere) const;	// 0x6D5B90  // NAME 2: RenderObjClass's
	virtual void Get_Obj_Space_Bounding_Box(AABoxClass &box) const;		// 0x6D5C10: the text rectangle +0x420 on a 640 x 480 screen, placed by Info.Justify  // NAME 2: RenderObjClass's

	void Init_Style(RenderObjClass *object);										// 0x6D5170: the set-up both constructors end with  // NAME 2 builder [Init_Style 2, object 1 neutral]: the style reset from Info; was Unknown_6D5170
	void Init_Text();													// 0x6D6390  // NAME 2 builder [Init_Text 2]: the text printed, sized and attached; was Unknown_6D6390
	void Append_Ellipsis(StringClass &text) { if (IsTruncated) { text += "..."; } }	// the client's shared "..." layer (+0x406 tested, then the += one inline level deep: the copy's Get_Length / Store_Length called out of line, or operator+= itself; the "..." string read at): 0x6CCE60 (0x6CCFE4), 0x6CE4E0 (0x6CE59F), 0x6CA0C0 (RANDLETTER 0x6CAC56, REVERT 0x6CC323), Update_Text 0x6D64C0 (0x6D6776)  // NAME 2 builder [text 2]: what it does
	void Update_Text(int advance);										// 0x6D64C0: the client's profile label 'FontSys::Update_Text'; int: it reads the argument as a dword and compares it with 1 (0x6D6500)  // NAME 2 builder [advance 2 builder]: the client's label; NAME 1 [unknown]: neutral (D10)
	void Change_Color(const Vector3 &color) { CurrentColor.Color = color; TargetColor.Color = CurrentColor.Color; TargetColor.Alpha = CurrentColor.Alpha; }	// 0x7A8350 (out of line, the galaxy map's callers), inlined in 0x6D10B0  // NAME 5 thunk probable [color 2]: ?Change_Color@FontSys@@QAEXABVVector3@@@Z hashes into slot 0x41224C (Change_Text's sibling)
	void Set_Alpha(float value) { ScaleRotationAlpha[2] = value; IsMeshCurrent = false; }	// inline (ui_login.cpp, ui_avsel.cpp: a button's text 1.0, or 0.33 when off)  // NAME 3 agree qwen+sonnet [value 2 builder]; was Unknown_Set_2FC: neutral (D10), as ui_manu.cpp's
	void Set_Complete(bool on) { IsComplete = on; }						// (inline: Is_Complete's setter; Update_Effect 0x6CA0C0 stores +0x404 through it at its 25 sites: the client's inline decisions)  // NAME 2 builder [on 2]: what it sets
	void Clear_Revealed_Letters() { RevealedCount = 0; for (int i = 0; i < 0xFF; i++) LetterRevealed[i] = 0; }	// (inline; the byte loop: the client's rep stos with the lea first, as 0x6CE7D0 has it; memset loses 0x6CE7D0, FX: RANDLETTER's reveal state cleared, the pair 0x6CA0C0's STAY writes and unknown_6ca0c0.cpp writes twice in this order; one statement-level unit after STAY's copy, Update_Effect residue 85 -> 27)  // NAME 2 builder [i 1 neutral]: what it clears
	int Get_Effect_Phase() { return(EffectPhase); }						// (inline: +0x440, the effect list that runs: 0 EffectOn, 1 EffectConst, 2 EffectOff; 0x6D60C0's last test reads it and Is_Shown() through the accessors: the client's cut of its two Play copies, exact)  // NAME 2 builder: what it returns
	bool Is_Shown() { return(SoundEnabled); }							// (inline: Set_Hidden's flag, off while hidden; target_reticle.cpp's 0x7C5690 picks its label by it)  // NAME 2 builder: what it tells
	void Destroy();	// 0x6D5140: its +0x38 virtual, then Release_Ref  // NAME 2 builder [Destroy 2]: out of its container, reference dropped; thunk miss; was Unknown_6D5140
	void Set_Effect_Phase(int phase);										// 0x6CE7D0  // NAME 2 builder [Set_Effect_Phase 2, phase 2]: restarted in that effect list; was Unknown_6CE7D0
	void Change_Text(const char *text, int restart);						// 0x6CDBC0: the client's profile label 'FontSys::Change_Text'  // NAME 2 builder [restart 2]: the client's label; restart 1 / 2 the effects start over, 0 the text is replaced in place
	void Get_Scaled_Text_Size(float &width, float &height);					// 0x6D5A80: a character cell's size (+0x420.. extents over +0x2B4 / +0x2B8, times Scale; dynamic_window_multi_line_text.cpp's 'CharacterHeight')  // NAME 2 builder [Get_Scaled_Text_Size 2, width 2, height 2]: the text rectangle times Scale; thunk miss; was Unknown_6D5A80
	void Reset_Effects();													// 0x6D5D40  // NAME 3 agree qwen+sonnet; was Unknown_6D5D40: neutral (D10)
	void Set_Hidden_If_Shown(int onoff);										// 0x6D5EF0 (ui_registration.cpp's 0x5F8DB0): RenderObjClass::Set_Hidden, but showing only while +0x300 (not hidden by Set_Hidden) is set  // NAME 2 builder [Set_Hidden_If_Shown 2, onoff 2]: showing only while not hidden by Set_Hidden; was Unknown_6D5EF0
	void Trigger_Effect(int index, float time);							// 0x6CD950: triggers EffectTriggered[index] for time seconds (+0x2A4 in ms) and restarts its state  // NAME 3 agree qwen+sonnet [index 1 neutral, time 1 neutral]; was Unknown_6CD950: neutral (D10)
	bool Has_No_Phase_Effects(); /* 0x6D89C0 (ui_line_display.cpp), the current effect list is empty; was Unknown_6D89C0 */	void Set_Has_Focus(bool on);											// 0x6CE910 (textgadg.cpp: on while the box has the focus)	// NAME 5 thunk probable [Set_Has_Focus, on 1, Has_No_Phase_Effects 2 builder]; was Unknown_6CE910
	void Set_Clip_Rect(int left, int top, int right, int bottom);			// 0x6D88F0 (textgadg.cpp: the box's rectangle, from the bounding box and the position)  // NAME 2 builder [Set_Clip_Rect 2, left 2, top 2, right 2, bottom 2]: ClipRect set; thunk miss; was Unknown_6D88F0
	Vector3 Get_Text_Position();											// 0x6D8650: the text's position (+0x464 with +0x302 set, else the transform's; plus +0x47C and the effects' offset +0x488)  // NAME 2 builder [Get_Text_Position 2]: where the text is placed; thunk miss; was Unknown_6D8650
	void Set_Coordinate_Scale(float x, float y);								// 0x6D8780: Render's x / y scales +0x4DC / +0x4E0, each kept only from 1 up (cpacket.cpp's CLIENT_DAMAGE 100 passes 320, 240)  // NAME 2 builder [Set_Coordinate_Scale 2, x 2, y 2]: the scales Render multiplies the place by and divides the cells by; was Unknown_6D8780
	void Set_Offset(float x, float y) { Position.X = x; Position.Y = y; }	// (inline: gutter_data.cpp's 0x7B63C0)  // NAME 3 agree qwen+sonnet: what it does
	void Set_Justify(int vertical, int horizontal) { Info.Justify[0] = vertical; Info.Justify[1] = horizontal; }	// (inline: gutter_data.cpp's 0x7B63C0)  // NAME 2 [vertical, horizontal]: 1 / 2 and 3 / 4
	void Set_Flashing(bool on);											// 0x6D8A80: +0x4E6 set; off sets +0x4A0 to 1 (gutter_data.cpp)  // NAME 2 builder [Set_Flashing 2, on 2]: Update_Text cycles the alpha while set; was Unknown_6D8A80
	const char *Peek_Text();											// 0x6D87D0: Info.Text (fontsys_cursor.cpp's FAIL_IF '!text')  // NAME 5 thunk probable; was Unknown_6D87D0
	void Set_Height(float height); void Set_Underline(bool on);											// 0x6D8970: Underline (+0x407) set (ui_friends.cpp's 0x590550: off for 'offline')  // NAME 3 agree qwen+sonnet [on 1 neutral]; was Unknown_6D8940: neutral (D10)
	void Get_Blend_Shader(ShaderClass &shader);								// 0x6D5F40: the shader for Info.BlendType[FontIndex] (Update_Text)  // NAME 2 builder [Get_Blend_Shader 2, shader 2]: the shader for the blend type; thunk miss; was Unknown_6D5F40
	bool Update_Show_Delay();													// 0x6D60C0: the show delay (+0x26C ms); true while it lasts (Update_Text)  // NAME 2 builder [Update_Show_Delay 2]: counts the delay down, true while it lasts; was Unknown_6D60C0
	bool Is_Mouse_Over();													// 0x6CD180: Update_Text runs the mouse-over effects while true  // NAME 3 agree qwen+sonnet; was Unknown_6CD180: neutral (D10)
	bool Is_Mouse_Clicked();													// 0x6CD6F0: Update_Text runs the click effects while true  // NAME 2 builder [Is_Mouse_Clicked 2]: true while the click effects run, starting them on a click; was Unknown_6CD6F0
	void Update_Effect_Timers();													// 0x6CCE60: Update_Text's step after the timers  // NAME 2 builder [Update_Effect_Timers 2]: counts ChangeTimers down and restores what ran out; was Unknown_6CCE60
	void Init_Effect(EffectsInfo *effect);						// 0x6CDAB0: an EffectOn effect's starting state (ROTATE, FADE, RANDLETTER, SCROLL, SCALE; Change_Text)  // NAME 2 builder [Init_Effect 2, effect 2]: the effect's starting state; was Unknown_6CDAB0
	void Update_Effect(EffectsInfo *effect);						// 0x6CA0C0 (unknown_6ca0c0.cpp): one step of one effect (Update_Text's only callee for them)  // NAME 3 agree qwen+sonnet [effect 2]; was Unknown_6CA0C0: neutral (D10)
	void Get_Text_Size(float &width, float &height) const;				// 0x6D5B10: the text rectangle (+0x420) in 640 x 480 screen units  // NAME 2 builder [Get_Text_Size 2, width 2, height 2]: the text rectangle in screen units; thunk miss; was Unknown_6D5B10
	void Switch_Font();													// 0x6CE4B0: FontIndex = 1 - FontIndex, then 0x6CE4E0 with it (no caller in the client)  // NAME 5 thunk probable (slot 0x40EE67, bucket 8133, 5 candidates tried)
	void Set_Font(int font_index);								// 0x6CE4E0: the font set to Info.FontType[font_index] (clamped to 0..1) and the text rebuilt (SWITCH / REVERT; not yet reconstructed)  // NAME 2 builder [Set_Font 2, font_index 2]: the other of Info.FontType and the text printed again; was Unknown_6CE4E0
	void __cdecl Set_Text(int restart, const char *format, ...);	// 0x6CE420: the text from a format (ui_missn.cpp's 0x5C5AC0 passes 0, ui_line_display.cpp's slot +0x60 2)  // NAME 3 agree qwen+sonnet [restart 2 builder, format 1 neutral]; was Unknown_6CE420: neutral (D10)
	int Get_Justify(int i) { return(Info.Justify[i]); }					// (inline: target_reticle.cpp's 0x7C5690 copies a label's two into Set_Justify)  // NAME 2 builder [Get_Justify, i]: Set_Justify's pair, one at a time
	StringInfo Info;	// +0xF4: its string template (0x6D0A70 copies it; +0xF4 its name, what 0x6D10B0 compares)  // NAME 2 [Info]: what it holds
	ColorInfo *Colors[2];											// +0x1E0: Info.Color's two (FontDatabaseClass::Find_Color; the second defaults to the first, 0x6D5170)  // NAME 2: what 0x6D5170 stores
	EffectsInfo *Effects[6][4];									// +0x1E8: Info's six effect lists (EffectOn ... EffectTriggered) found by name (0x6D5170)  // NAME 3 agree qwen+sonnet: what 0x6D5170 stores
	RenderObjClass *Object;												// +0x248: the constructors' object, the model the text attaches to (Info.Attach: 0x6D5D40, 0x6D6390)  // NAME 2: what the constructors pass
	RefCountPtr<Font32Bit> Font;										// +0x24C (textgadg.cpp's G_ASSERT 'font'; its widths at 640; a member with a destructor: 0x67F230's EH state 1)  // NAME 2 builder: the assert's
	int MouseArea;														// +0x250: 0x6D28C0 sets it in every style of a font  // NAME 2 builder [MouseArea 2]: what the pointer is tested against: 1 ClipRect, 2 the text box, 0 nothing; was Unknown250
	int ChangeTimers[6];													// +0x254: zeroed by 0x6D5170  // NAME 2 builder [ChangeTimers 2]: one per changed property, counted down by Update_Effect_Timers; was Unknown254
	int ShowDelay;														// +0x26C: 0x6CF930 sets it per line (ftol)  // NAME 3 agree qwen+sonnet; was Unknown26C: neutral (D10)
	int EffectTime;														// +0x270: Render draws while +0x26C <= it  // NAME 2 builder [EffectTime 2]: the effect clock in ms; was Unknown270
	int EffectClocks[16];													// +0x274: zeroed by 0x6D5170  // NAME 2 builder [EffectClocks 2]: the per-effect clocks, flags and four triggered timers; was Unknown274
	int Width;															// +0x2B4: WW3D::Get_Device_Resolution's (0x6D5170); 640 / it scales the bounding box  // NAME 2: what it holds
	int Height;															// +0x2B8: WW3D::Get_Device_Resolution's  // NAME 2: what it holds
	int Bits;															// +0x2BC: WW3D::Get_Device_Resolution's  // NAME 2: what it holds
	bool Windowed;														// +0x2C0: WW3D::Get_Device_Resolution's  // NAME 2: what it holds
	int TextWidth;														// +0x2C4  // NAME 3 agree qwen+sonnet; was Unknown2C4: neutral (D10)
	int TextHeight;														// +0x2C8  // NAME 3 agree qwen+sonnet; was Unknown2C8: neutral (D10)
	float Scale;														// +0x2CC: Find_Font's scale (1 before)  // NAME 3 agree qwen+sonnet: what Find_Font writes
	Unknown_6D8B90Class TextTexture;										// +0x2D0  // NAME 3 agree qwen+sonnet; was Unknown2D0: neutral (D10)
	Unknown_6D8B90Class UnderlineTexture;										// +0x2E0  // NAME 3 agree qwen+sonnet; was Unknown2E0: neutral (D10)
	StringClass SavedText;												// +0x2F0  // NAME 3 agree qwen+sonnet; was Unknown2F0: neutral (D10)
	float ScaleRotationAlpha[3];											// +0x2F4: 1, -1, 1 (0x6D5170): [0] the scale (Set_Height; the effects' scale, 0x6CA0C0; times the cell size in Render), [1] the rotation (the effects' -cos / -sin of the angle; the lift of a cell's corners in Render), [2] the alpha (Set_Alpha; Render caps the colour's alpha by it); one array: three members cost 0x6CA0C0 its tie-breaks  // NAME 2 builder; was Unknown2F4
	bool SoundEnabled;													// +0x300: not hidden (Set_Hidden)  // NAME 3 agree qwen+sonnet; was Unknown300: neutral (D10)
	bool IsSelected;													// +0x301  // NAME 2 builder [IsSelected 2]: set on the current tab of a menu: holds the click effects; was Unknown301
	bool UseAbsolutePosition;													// +0x302: 0x6CD180's x / y apply (+0x464)  // NAME 3 agree qwen+sonnet; was Unknown302: neutral (D10)
	char LetterRevealed[0xFF];												// +0x303: zeroed by 0x6D5170  // NAME 3 agree qwen+sonnet; was Unknown303: neutral (D10)
	bool Unknown402;													// +0x402  // NAME 1: neutral (D10)
	char Unknown403;													// +0x403  // NAME 1: neutral (D10)
	bool IsComplete;													// +0x404: Is_Complete's  // NAME 3 agree qwen+sonnet; was Unknown404: neutral (D10)
	bool RestoreText;													// +0x405  // NAME 3 agree qwen+sonnet; was Unknown405: neutral (D10)
	bool IsTruncated;													// +0x406  // NAME 2 builder [IsTruncated 2]: the last visible line, shown with "..."; was Unknown406
	bool Underline;														// +0x407: Info.Underline (0x6D5170)  // NAME 3 agree qwen+sonnet: what 0x6D5170 copies
	bool IsBlank;													// +0x408  // NAME 3 agree qwen+sonnet; was Unknown408: neutral (D10)
	char Unknown409[3];													// +0x409  // NAME 1: neutral (D10)
	int FontIndex;														// +0x40C: which of Info.FontType the font is (0 by 0x6D5170)  // NAME 3 agree qwen+sonnet: what 0x6D5170 indexes with
	int Unknown410;														// +0x410  // NAME 1: neutral (D10)
	int RevealedCount;														// +0x414  // NAME 3 agree qwen+sonnet; was Unknown414: neutral (D10)
	int DropOffsetX;														// +0x418  // NAME 2 builder [DropOffsetX 2]: the second layer's x offset, beside DropOffsetY; was Unknown418
	int DropOffsetY;														// +0x41C  // NAME 3 agree qwen+sonnet; was Unknown41C: neutral (D10)
	int TextRect[4];													// +0x420: the text rectangle (left, right, top, bottom: 0x6D5C10)  // NAME 3 agree qwen+sonnet; was Unknown420: neutral (D10)
	int ClipRect[4];													// +0x430: -320, 320, 240, -240 (0x6D5170)  // NAME 2 builder [ClipRect 2]: left, right, top, bottom of the screen rectangle the text is clipped to; was Unknown430
	int EffectPhase;														// +0x440: Render draws below 3  // NAME 2 builder [EffectPhase 2]: which effect list runs, Get_Effect_Phase; was Unknown440
	int DropLayer;														// +0x444  // NAME 2 builder [DropLayer 2]: the top layer index: 1 draws the second colour under the text; was Unknown444
	int StretchSpacing;														// +0x448  // NAME 2 builder [StretchSpacing 2]: STRETCH's letter spacing; was Unknown448
	int ColorIndex;														// +0x44C  // NAME 3 agree qwen+sonnet; was Unknown44C: neutral (D10)
	int EndAction;														// +0x450  // NAME 2 builder [EndAction 2]: after the last phase: 0 again, 1 hide, 2 remove; was Unknown450
	float LineStopY;													// +0x454: 0x6CF930's per-line value, at least +0x480 (0x6D5170 zeroes it)  // NAME 2 builder [LineStopY 2]: where a moving line of a wrapped text stops; was Unknown454
	float ScrollDistance;														// +0x458: zeroed by 0x6D5170 and Change_Text  // NAME 3 agree qwen+sonnet; was Unknown458: neutral (D10)
	int LineCount;														// +0x45C: the number of lines 0x6CF930 split the text into  // NAME 3 agree qwen+sonnet: what 0x6CF930 stores
	int CurrentLine;														// +0x460: this style's line, from 1 (0x6CF930)  // NAME 3 agree qwen+sonnet; was LineNumber: what 0x6CF930 stores
	Vector3 AbsolutePosition;													// +0x464: 0x6CD180's x / y with +0x302 set, added to +0x47C (0x6D8650)  // NAME 2 builder [AbsolutePosition 2]: used in place of the transform with UseAbsolutePosition; was Unknown464
	Vector3 HomePosition;													// +0x470: a copy of +0x47C (0x6D5170, 0x6CF930); Change_Text puts its x back  // NAME 2 builder [HomePosition 2]: Position as first placed, restored by effects; was Unknown470
	Vector3 Position;													// +0x47C: Info's +0x34 / +0x38 times 640 / 480 (0x6D5170, 0x6CDAB0), y moved per line by 0x6CF930  // NAME 3 agree qwen+sonnet; was Unknown47C: neutral (D10)
	Vector3 EffectOffset;													// +0x488: the effects' offset added to the position (SHAKE; 0x6D8650); zeroed by 0x6D5170  // NAME 2 builder [EffectOffset 2]: the effects' offset on the position; was Unknown488
	FontStyleColorStruct CurrentColor;									// +0x494: 0x6D1010's color  // NAME 3 agree qwen+sonnet; was Unknown494: neutral (D10)
	FontStyleColorStruct TargetColor;									// +0x4A4: a copy of +0x494 (0x6D1010)  // NAME 3 agree qwen+sonnet; was Unknown4A4: neutral (D10)
	FontStyleColorStruct SecondColor;									// +0x4B4: Colors[1] as floats (0x6D5170, Change_Text)  // NAME 3 agree qwen+sonnet; was Unknown4B4: neutral (D10)
	bool TextureChanged;													// +0x4C4: Render clears it  // NAME 2 builder [TextureChanged 2]: Print_Text's answer, cleared by Render; was Unknown4C4
	bool IsMeshCurrent;													// +0x4C5: Set_Transform / Set_Position clear it  // NAME 2 builder [IsMeshCurrent 2]: cleared when the mesh must be rebuilt; was Unknown4C5
	char Unknown4C6[2];													// +0x4C6  // NAME 1: neutral (D10)
	int MeshPolys[2];													// +0x4C8: -1, -1 (0x6D5170)  // NAME 2 builder [MeshPolys 2]: polygons of the last build and the allocated count; was Unknown4C8
	Vector3 LastTranslation;													// +0x4D0: the last translation Set_Transform saw  // NAME 3 agree qwen+sonnet; was Unknown4D0: neutral (D10)
	float CoordinateScaleX;													// +0x4DC: an x scale Render undoes above 1  // NAME 2 builder [CoordinateScaleX 2]: Set_Coordinate_Scale's x; was Unknown4DC
	float CoordinateScaleY;													// +0x4E0: a y scale Render undoes above 1  // NAME 2 builder [CoordinateScaleY 2]: Set_Coordinate_Scale's y; was Unknown4E0
	bool IsMouseEnabled;													// +0x4E4: set by 0x6D5170  // NAME 2 builder [IsMouseEnabled 2]: Is_Mouse_Over answers only while set; was Unknown4E4
	bool TransformDirty;													// +0x4E5: Set_Transform / Set_Position set it  // NAME 3 agree qwen+sonnet; was Unknown4E5: neutral (D10)
	bool IsFlashing;													// +0x4E6: cleared by 0x6D5170  // NAME 2 builder [IsFlashing 2]: Set_Flashing's; was Unknown4E6
	char Unknown4E7;													// +0x4E7  // NAME 1: neutral (D10)
};

#endif
