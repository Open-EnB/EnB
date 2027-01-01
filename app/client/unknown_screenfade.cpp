// Earth & Beyond client (reconstruction): app\client\unknown_screenfade.cpp (provisional name). Notes at the end of the file.
#include "..\..\ww3d2\render2d.h"
#include "..\..\wwmath\vector3.h"
#include "..\..\wwmath\wwmath.h"

// One faded value: Value moves to Target at Rate per second (Set: over a time; Update: one frame on)
class ScreenFadeValueClass	// NAME 3 agree qwen+sonnet: neutral (D10)
{
public:
	ScreenFadeValueClass() : Current(0.0f), Target(0.0f), Rate(0.0f) {}
	void Set(float target, float time);	// 0x7FF010  // NAME 2: what it does
	void Update(float seconds);			// 0x7FF060  // NAME 3 agree qwen+sonnet: what it does

	float Current;	// +0x00  // NAME 3 agree qwen+sonnet; was Value: what it holds
	float Target;	// +0x04  // NAME 3 agree qwen+sonnet: what it holds
	float Rate;		// +0x08  // NAME 2: what it holds
	// 0xC bytes: the objects are 0x10 apart only as a class-typed variable's 8-aligned slot (Renderer follows the last at +0xC)
};

void ScreenFadeValueClass::Set(float target, float time)
{
	Target = target;
	if (time < 0.0001f) {
		Current = target;
		Rate = 0.0f;
	} else {
		Rate = (target - Current) / time;
	}
}

void ScreenFadeValueClass::Update(float seconds)
{
	float step = seconds * Rate;
	if (WWMath::Fabs(step) > WWMath::Fabs(Target - Current)) {
		Current = Target;
	} else {
		Current += step;
	}
}

// the client's initialisers, in this order: 0xBE8B90, 0xBE8B60, 0xBE8B80, 0xBE8B50, 0xBE8B70, 0xBE8BA0, 0xBE8B40
static ScreenFadeValueClass LetterboxController;	// 0xBE8B90  // NAME 2 builder; was Letterbox: order-fit (D319); Enable_Letterbox's (0x7FF830); the note below
static ScreenFadeValueClass OpacityController;	// 0xBE8B60  // NAME 2 builder; was Opacity: order-fit (D319); Set_Screen_Fade_Opacity's (0x7FFBE0)
static ScreenFadeValueClass RedController;		// 0xBE8B80  // NAME 2 builder; was Red: order-fit (D319); Set_Screen_Fade_Color's first (0x7FFA30)
static ScreenFadeValueClass GreenController;		// 0xBE8B50  // NAME 2 builder; was Green: order-fit (D319); Set_Screen_Fade_Color's second
static ScreenFadeValueClass BlueController;		// 0xBE8B70  // NAME 2 builder; was Blue: order-fit (D319); Set_Screen_Fade_Color's third
static ScreenFadeValueClass ExtraFadeController;	// 0xBE8BA0 (no reader)  // NAME 2 builder: order-fit, provisional: a fade controller nothing reads; was UnknownBE8BA0
static ScreenFadeValueClass DormantFadeController;	// 0xBE8B40 (no reader)  // NAME 2 builder: order-fit, provisional: a fade controller nothing updates; was UnknownBE8B40
static Render2DClass *Renderer;	// 0xBE8BAC  // NAME 3 agree qwen+sonnet: what it holds
static const float LetterboxBarHeight = 0.125f;	// 0xB07BC8, the object's one constant (read at 0x7FF6A8; 0.125f's COMDAT is 0xAE9AB8)  // NAME 2 builder
#include "..\..\ww3d2\ww3d.h"	// WW3D::Get_Frame_Time / Get_Sync_Time (0xBFAE3C / 0xBFAE40: WW3D::SyncTime / PreviousSyncTime, written by WW3D::Sync 0x918200, read inline)
// 0xBFAE3C / 0xBFAE40 are WW3D::SyncTime / PreviousSyncTime (WW3D::Sync 0x918200 writes them): read inline through WW3D::Get_Frame_Time

// the scripted movie view's constructor: the renderer over the whole screen (0..1), every fade at rest
void Unknown_7FF230()
{
	Renderer = new Render2DClass;
	Renderer->Set_Coordinate_Range(Render2DClass::Get_Screen_Resolution());
	Renderer->Enable_Alpha(true);
	Renderer->Set_Coordinate_Range(RectClass(0.0f, 0.0f, 1.0f, 1.0f));
	LetterboxController.Set(0.0f, 0.0f);
	OpacityController.Set(0.0f, 0.0f);
	RedController.Set(0.0f, 0.0f);
	BlueController.Set(0.0f, 0.0f);
}

// the scripted movie view's destructor
void Unknown_7FF3A0()
{
	delete Renderer;
	Renderer = NULL;
}

// one frame on: the fades moved, the fade quad over the screen, the letterbox's bars (an eighth of the screen each)
void Unknown_7FF3D0()
{
	RectClass bar;	// (declared here: the client keeps the bars' rectangle apart from the fade's)
	float seconds = (float)(WW3D::Get_Frame_Time()) / 1000.0f;	// NAME 2 builder
	LetterboxController.Update(seconds);
	OpacityController.Update(seconds);
	RedController.Update(seconds);
	GreenController.Update(seconds);
	BlueController.Update(seconds);
	Renderer->Reset();
	if (OpacityController.Current > 0.0f) {
		RectClass screen(-1.0f, -1.0f, 1.0f, 1.0f);
		unsigned long color = (int)(OpacityController.Current * 255.0f);  // NAME 2 builder
		color = (color << 8) | (int)(RedController.Current * 255.0f);
		color = (color << 8) | (int)(GreenController.Current * 255.0f);
		color = (color << 8) | (int)(BlueController.Current * 255.0f);
		Renderer->Add_Quad(screen, color);
	}
	if (LetterboxController.Current > 0.0f) {
		float height = LetterboxController.Current;	// NAME 2 builder
		height *= LetterboxBarHeight;
		bar.Set(0.0f, 0.0f, 1.0f, height);
		Renderer->Add_Quad(bar, 0xFF000000);
		bar.Set(0.0f, 1.0f - height, 1.0f, 1.0f);
		Renderer->Add_Quad(bar, 0xFF000000);
	}
}

void Unknown_7FF810()
{
	Renderer->Render();
}

// the letterbox in (on) or out over time seconds
void Unknown_7FF830(bool on, float time)
{
	LetterboxController.Set(on ? 1.0f : 0.0f, time);
}

void Unknown_7FF8A0(const Vector3 &color, float time)	// NAME 1 [color, time]: as 0x7FFA30's
{
	RedController.Set(WWMath::Clamp(color.X), time);
	GreenController.Set(WWMath::Clamp(color.Y), time);
	BlueController.Set(WWMath::Clamp(color.Z), time);
}

void Set_Fade_Color(float red, float green, float blue, float time)	// NAME 2 builder [red 2, green 2, blue 2, time 2]; was Unknown_7FFA30
{
	RedController.Set(WWMath::Clamp(red), time);
	GreenController.Set(WWMath::Clamp(green), time);
	BlueController.Set(WWMath::Clamp(blue), time);
}

void Unknown_7FFBE0(float opacity, float time)
{
	OpacityController.Set(opacity, time);
}

// Reconstruction notes (TG3, 2026-10-31; D163's boundary run 0x7FF230-0x7FF8A0):
// - The object: client 0x7FF010-0x7FFC4F, between option.cpp's (its last hash_map instance 0x7FEFD0) and
//   scriptedmovieline.cpp's (from 0x7FFC50). Its own: the fade value's Set 0x7FF010 / Update 0x7FF060 (no callers:
//   every user inlines them), the seven objects' initialisers 0x7FF0C0-0x7FF220 (three floats zeroed each, 0xBE8B40..
//   0xBE8BA0, 0x10 apart), and the functions on them and the renderer 0xBE8BAC. Only the scripted movie view
//   (scriptedmovie.cpp, ScriptedMovieViewClass) calls them. No asserts, so no __FILE__: the name is provisional
//   (NAME 1), and not scriptedmovie.cpp, whose object starts at 0x7FFEA0 after scriptedmovieline.cpp's.
// - Init zeroes four of the five faded values (not Green, 0xBE8B50), as the client does.
// - Set's store order (Value, then Rate) is the inlined copies' (0x7FF830 / 0x7FF8A0 / 0x7FFA30); the out-of-line one
//   comes out the same.
// - The five controllers' names are order-fit (D319): one pattern for all of them, <what>Controller, puts the five in
//   the client's .bss order (49 patterns over 5 spellings of the colours tried, with 8 names for the opacity and 14 for
//   the letterbox: 27,440 sets, about 1 % fit). The two unread values keep
//   their placeholders, whose keys (688, 381) leave the object out of the client's order.
