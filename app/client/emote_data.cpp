// Earth & Beyond client (reconstruction): app\client\emote_data.cpp. Notes at the end of the file.
#include "emote_data.h"
#include "co.h"
#include "client.h"
#include "sclient.h"
#include "postate.h"
#include "camera_manager.h"
#include "..\audio\soundlib.h"
#include "..\..\wwaudio\Sound3D.h"
#include "matrix3d.h"
#include <math.h>
#include "wwmath.h"
#include "..\shared\g_assert.h"
#include "..\shared\auth_product.h"
static const float WaveTime = 2000.0f;
static const float LoopTime = 3000.0f;
static const float RollTime = 2000.0f;
static const float SpinTime = 1000.0f;
static const float WaveAngle = 0.25f; static const float LoopRadiusScale = 2.0f;	// NAME 1: neutral (D10): client .rdata 0xB075A8 / 0xB075AC, after SpinTime 0xB075A4 (fmul by the named 2.0, not fadd)










EmoteDataClass::EmoteDataClass(ClientObjectClass *co) :
	ClientObjectDataClass(co),
	StartTime(0),
	CurrentEmote(EMOTE_NONE),
	Enabled(true)
{
}

EmoteDataClass::~EmoteDataClass()
{
	Unknown_7E79D0();
	Sound = NULL;
}

void EmoteDataClass::Queue_Emote(int emote)
{
	EmoteQueue.push((EmoteType)emote);
}












































void EmoteDataClass::Unknown_7E6860()
{
	if (!Enabled) {
		return;
	}
	if (CurrentEmote == EMOTE_NONE) {
		if (EmoteQueue.empty()) {
			return;
		}
		Unknown_7E7780();
		CurrentEmote = EmoteQueue.front();
		EmoteQueue.pop();
		StartTime = Peek_Client()->CurrentTime;
		if (Peek_Client_Object() != 0 && Peek_Client_Object()->Unknown_6F5A40()) {
			SoundLibrary::Play_2D_Sound(EmoteSounds[CurrentEmote], 2);
		} else {
			Sound = Create_NEW(SoundLibrary::Play_3D_Sound(EmoteSounds[CurrentEmote], Matrix3D(true), 1, 1.0f));
		}
	}
	unsigned int elapsed = Peek_Client()->CurrentTime - StartTime;
	float t;	// NAME 3 agree qwen+sonnet
	switch (CurrentEmote) {
		case EMOTE_WAVE:
			t = elapsed / WaveTime;
			break;
		case EMOTE_LOOP:
		case EMOTE_DIVE:
			t = elapsed / LoopTime;
			break;
		case EMOTE_RIGHT_ROLL:
		case EMOTE_LEFT_ROLL:
			t = elapsed / RollTime;
			break;
		case EMOTE_SPIN_RIGHT:
		case EMOTE_SPIN_LEFT:
			t = elapsed / SpinTime;
			break;
		default:
			t = 2.0f;
	}
	if (t > 1.0f) { Unknown_7E7620(); } else {
		Matrix3D tm = Get_Emote_Transform(t);
		Matrix3D base(true);
		FAIL_IF(!Peek_Client_Object()->PositionalState) return;
		FAIL_IF(Peek_Client_Object()->PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL) return;



		PositionalStateClass *state = Peek_Client_Object()->PositionalState;
		PositionalStateClass *inner = state->Get_Old_State();	// NAME 2 builder: the state under the client-side one
		if (inner != 0) {
			base = inner->Get_Current_Transform(Peek_Client()->CurrentTime);
		}
		Matrix3D result = base * tm;
		((ClientSideProceduralPositionalStateClass *)state)->Set_Current_Transform(Peek_Client()->CurrentTime, result);
		if (Sound) {
			Sound->Set_Transform(result);
		}
	}



}

// @0x7E70A0
Matrix3D EmoteDataClass::Get_Emote_Transform(float t)
{
	Matrix3D tm(true);
	Vector3 pos, x, y, z;	// NAME 2 builder [pos, x, y, z]: loop position and basis axes passed to Matrix3D::Set
	float radius;	// NAME 2 builder: scaled orbit radius for the loop and dive
	float phase;	// NAME 2 builder: position along the orbit in turns

	switch (CurrentEmote) {
		case EMOTE_WAVE:
			tm.Rotate_X(WWMath::Sin(t * 12.566371f) * WaveAngle);
			break;
		case EMOTE_LOOP:
		{
			radius = Peek_Client_Object()->Get_Radius() * LoopRadiusScale;
			phase = t - 0.25f;
			float s = WWMath::Sin(phase * 6.2831855f);	// NAME 2 builder: sine of the orbit angle
			float c = WWMath::Cos(phase * 6.2831855f);	// NAME 2 builder: cosine of the orbit angle

			pos.Set(c * radius, 0.0f, (s + 1.0f) * radius);
			float xs = WWMath::Sin(t * 6.2831855f);
			float xc = WWMath::Cos(t * 6.2831855f);	// NAME 2 builder: cosine component of x axis
			x.X = xc;
			x.Y = 0.0f;
			x.Z = xs;
			x.Normalize();
			y.Set(0.0f, 1.0f, 0.0f);
			Vector3::Cross_Product(x, y, &z);
			z.Normalize();
			tm.Set(x, y, z, pos);
			break;
		}
		case EMOTE_DIVE:
		{
			radius = Peek_Client_Object()->Get_Radius() * LoopRadiusScale;
			phase = 0.25f - t;
			float s = WWMath::Sin(phase * 6.2831855f);	// NAME 2 builder: sine of the orbit angle
			float c = WWMath::Cos(phase * 6.2831855f);	// NAME 2 builder: cosine of the orbit angle

			pos.Set(c * radius, 0.0f, (s - 1.0f) * radius);
			float xs = WWMath::Sin(t * -6.2831855f);
			float xc = WWMath::Cos(t * -6.2831855f);	// NAME 2 builder: cosine component of x axis
			x.X = xc;
			x.Y = 0.0f;
			x.Z = xs;
			x.Normalize();
			y.Set(0.0f, 1.0f, 0.0f);
			Vector3::Cross_Product(x, y, &z);
			z.Normalize();
			tm.Set(x, y, z, pos);
			break;
		}
		case EMOTE_RIGHT_ROLL:
			tm.Rotate_X(t * 6.2831855f);
			break;
		case EMOTE_LEFT_ROLL:
			tm.Rotate_X(t * -6.2831855f);
			break;
		case EMOTE_SPIN_RIGHT:
			tm.Rotate_Z(t * -12.566371f);
			break;
		case EMOTE_SPIN_LEFT:
			tm.Rotate_Z(t * 12.566371f);
			break;
	}
	return(tm);
}

void EmoteDataClass::Unknown_7E7620()
{
	CurrentEmote = EMOTE_NONE;
	Unknown_7E79D0();
	unsigned id = Peek_Client_Object()->GameID;
	if (id == ((SpaceClientClass *)Unknown_18())->AvatarID) {
		((SpaceClientClass *)Unknown_18())->CameraManager->Set_Bit(0x15);
	}
}

void EmoteDataClass::Enable()
{
	Enabled = true;
}

void EmoteDataClass::Disable()
{
	Enabled = false;
	CurrentEmote = EMOTE_NONE;
	Unknown_7E79D0();
}





















void EmoteDataClass::Unknown_7E7780()
{
	PositionalStateClass *state = Peek_Client_Object()->PositionalState;
	Matrix3D tm(true);
	if (state != 0) {
		switch (state->Get_Type()) {
			case PositionalStateClass::CLIENT_SIDE_LINEAR:
			case PositionalStateClass::CLIENT_SIDE_HERMITE:
			case PositionalStateClass::CLIENT_SIDE_PROCEDURAL:
				G_ASSERT(0);
				return;
			case PositionalStateClass::UNKNOWN_0:
			case PositionalStateClass::CONSTANT:
			case PositionalStateClass::UNKNOWN_2:
			case PositionalStateClass::SIMPLE:
			case PositionalStateClass::AVATAR:
			case PositionalStateClass::PLANET:
			case PositionalStateClass::UNKNOWN_6:
			case PositionalStateClass::UNKNOWN_7:
			case PositionalStateClass::SHIP:
			case PositionalStateClass::RELATIVE_STATE:
			case PositionalStateClass::UNKNOWN_10:
			case PositionalStateClass::COMPONENT:
				tm = state->Get_Current_Transform(Peek_Client()->CurrentTime);
				break;
			default: G_ASSERT(0);
				return;
		}
	}
	Peek_Client_Object()->PositionalState = new ClientSideProceduralPositionalStateClass(Peek_Client()->CurrentTime, tm, state);
}

void EmoteDataClass::Unknown_7E79D0()
{
	PositionalStateClass *state = Peek_Client_Object()->PositionalState;
	if (state != 0 && state->Get_Type() == PositionalStateClass::CLIENT_SIDE_PROCEDURAL) {
		Peek_Client_Object()->PositionalState = Peek_Client_Object()->PositionalState->Get_Old_State();
		delete state;
	}
}

bool EmoteDataClass::Has_Pending_Emote()
{
	return((CurrentEmote == EMOTE_NONE && !EmoteQueue.empty()) ? true : false);
}

bool EmoteDataClass::Unknown_7E7A70()
{
	return(CurrentEmote == EMOTE_LOOP || CurrentEmote == EMOTE_DIVE);
}

/*
**	Notes (reconstruction)
**
**	The client's emote_data.obj: 0x7E62F0-0x7E7E60, after distance_calc_client.cpp (its guarded
**	initialiser ends at 0x7E62E0) and before the check button class at 0x7E7E70 (vtable 0xB075E4).
**	__FILE__ is 'e:\build\beta\G\app\Client\emote_data.cpp' (0xBA14AC): the FAIL_IFs on lines 135
**	and 136 (0x7E6860) and the G_ASSERT(0)s on lines 275 and 291 (0x7E7780). The constructor
**	0x7E62F0 sets the vtable 0xB075CC, whose typeid name is co_data.cpp's '.PAVEmoteDataClass@@'.
**
**	The four durations 0xB07598-0xB075A4 (2000, 3000, 2000, 1000 ms, each its own float: the client
**	divides by them, fdiv, where a literal divisor compiles to a multiply) are this file's. The emote
**	sounds it reads, 0xBA13D8 (wave, loop, roll, spin: two of each but the wave), are this object's copy
**	of pktriggeremote.h's static EmoteSounds, after its EmoteNames 0xBA13BC (emote_data.h includes it;
**	retail's .data has the 9 copies of both, binary.md 5.10).
**	std::queue<EmoteType>'s implicit destructor 0x7E6570 follows its first user ~EmoteDataClass (a deque's own
**	destructor would be a template member, emitted with the instances). The template instances after the file's functions:
**	operator*(Matrix3D, Matrix3D) 0x7E6E40, Create_NEW 0x7E7AA0 and ~RefCountPtr<Sound3DClass>
**	0x7E7AD0, deque's _Buyback 0x7E7B10, _Freefront 0x7E7CD0, _Growmap 0x7E7D70 and its iterator's
**	constructor 0x7E7E00. 0x7E79D0 is inlined by the destructor, 0x7E6860, 0x7E7620 and 0x7E7700;
**	0x7E7620 has no caller (0x7E6860 inlines it).
**	0x7E70A0: case 1 jumps into case 2 at x's Normalize (0x7E7269 jmp 0x7E731E), so the two cases' tails are
**	one code: VC6 merges tails on symbols (two byte-identical tails on block-scoped vectors stay apart), so
**	pos / x / y / z are one set of function-scope vectors, set per case. Direct component stores x.X = xc;
**	x.Y = 0.0f; x.Z = xs; (instead of x.Set) make x.Normalize load 1/len first for both X and Z in both cases.
**	A shared radius and quarter-turn phase give VC6 the client's 0x68 frame. The loop and dive
**	use the same slots for the radius and the angle passed to Sin and Cos.
**
**	The asserts' text names co.h's positional state: 'Peek_Client_Object()->PositionalState' and
**	'Peek_Client_Object()->PositionalState->Get_Type() != PositionalStateClass::CLIENT_SIDE_PROCEDURAL'
**	(PositionalStateClass, ClientObjectClass::PositionalState +0x98, the type slot +0x04 and type 14,
**	postate.h's ClientSideProceduralPositionalStateClass; named there from these texts).
*/
