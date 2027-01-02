#ifndef AVATAR_H
#define AVATAR_H

#include "composite.h"
#include <list>
#include "..\shared\avatar_desc.h"
#include "..\shared\chat_edit_stream.h"
#include "nstrdup.h"
#include <string.h>
#include <vector>
#include "..\..\wwlib\ref_ptr.h"


class HAnimClass;
class HMorphAnimClass;
class AudibleSoundClass;
class EnvironmentMapManagerClass;
class NLPClass;
class MeshClass;

// an entry of the avatar's animation queue (+0x2A0; 0xC bytes, 0x781880 makes them, 0x781C10 deletes them)
struct Unknown_AvatarQueueStruct	// NAME 1: neutral (D10)
{
	Unknown_AvatarQueueStruct(char anim, const char *text, int mood)
	{
		Anim = anim;
		Text = nstrdup(text);
		strcpy(Text, text);
		Mood = mood;
	}
	~Unknown_AvatarQueueStruct() { delete Text; }	// 0x781C10 (its scalar deleting destructor)

	char Anim;	// +0x00 (0x782200: the body animation's number for 0x781D10)  // NAME 1: neutral (D10)
	char *Text;	// +0x04 (0x782200: the line its lip-sync keys are made for)  // NAME 1: neutral (D10)
	int Mood;	// +0x08 (0x782200: into Desc.Mood_Type unless < 0)  // NAME 1: neutral (D10)
};

enum AvatarAnimState	// NAME 2 builder
{
	ANIM_STATE_IDLE = 0,	// NAME 2 builder
	ANIM_STATE_GESTURE = 1,	// NAME 2 builder
	ANIM_STATE_WALK = 2,	// NAME 2 builder
	ANIM_STATE_POSTURE = 3,	// NAME 2 builder
};
enum AvatarWalkState	// NAME 2 builder
{
	WALK_STATE_STARTING = 0,	// NAME 2 builder
	WALK_STATE_WALKING = 1,	// NAME 2 builder
	WALK_STATE_STOPPED = 2,	// NAME 2 builder
};
enum AvatarPostureState	// NAME 2 builder
{
	POSTURE_STANDING = 0,	// NAME 2 builder
	POSTURE_SITTING_DOWN = 1,	// NAME 2 builder
	POSTURE_STANDING_UP = 2,	// NAME 2 builder
	POSTURE_SITTING = 3,	// NAME 2 builder
};
enum AvatarMoveFlag	// NAME 2 builder
{
	AVATAR_MOVE_FORWARD = 0x01,	// NAME 2 builder
	AVATAR_MOVE_BACKWARD = 0x02,	// NAME 2 builder
	AVATAR_MOVE_TURN_LEFT = 0x04,	// NAME 2 builder
	AVATAR_MOVE_TURN_RIGHT = 0x08,	// NAME 2 builder
	AVATAR_MOVE_TILT_UP = 0x10,	// NAME 2 builder
	AVATAR_MOVE_TILT_DOWN = 0x20,	// NAME 2 builder
	AVATAR_MOVE_ORBIT_LEFT = 0x40,	// NAME 2 builder
	AVATAR_MOVE_ORBIT_RIGHT = 0x80,	// NAME 2 builder
	AVATAR_MOVE_CLEAR_FORWARD_BACK = 0xFFFC,	// NAME 2 builder: 16-bit clear mask
	AVATAR_MOVE_CLEAR_TURN = 0xFFF3,	// NAME 2 builder: 16-bit clear mask
	AVATAR_MOVE_CLEAR_TILT = 0xFFCF,	// NAME 2 builder: 16-bit clear mask
	AVATAR_MOVE_CLEAR_ORBIT = 0xFF3F,	// NAME 2 builder: 16-bit clear mask
};
enum AvatarTeleportMode	// NAME 2 builder
{
	TELEPORT_NONE = 0,	// NAME 2 builder
	TELEPORT_BEAM_OUT = 1,	// NAME 2 builder: av_tele01
	TELEPORT_BEAM_IN = 2,	// NAME 2 builder: av_tele03
	TELEPORT_DISAPPEAR = 3,	// NAME 2 builder: av_tele02
	TELEPORT_APPEAR = 4,	// NAME 2 builder: av_tele04
};
enum AvatarHeadMorphChannel	// NAME 2 builder
{
	HEAD_MORPH_MOUTH = 0,	// NAME 2 builder
	HEAD_MORPH_BROWS = 1,	// NAME 2 builder
	HEAD_MORPH_EYELIDS = 2,	// NAME 2 builder
};
enum
{
	NUM_LOD_MESHES = 5,	// NAME 2 builder
};

// avatar.cpp's model (the view's +0x194, +0x198 and +0x1A4)
class AvatarClass : public CompositeRenderObjClass  // NAME 5 thunk confirmed
{
public:
	AvatarClass(const AvatarDescriptionClass *desc, bool a, bool b, EnvironmentMapManagerClass *env_maps);	// 0x77B870 (0x384 bytes)  // NAME 5 thunk probable [desc 2, a 1, b 1, env_maps 2]: const desc on order
	virtual ~AvatarClass();				// 0x77C080
	virtual RenderObjClass *Clone() const;				// 0x77C870
	virtual void Set_Transform(const Matrix3D &m);		// 0x77D1E0 (the body too; +0x330 keeps it unless +0x36C)
	virtual void Set_Position(const Vector3 &v);		// 0x77D2B0 (the body too)
	virtual void Render(RenderInfoClass &rinfo);		// 0x77D420
	virtual RenderObjClass *Get_Sub_Object(int index) const;	// 0x77D460 (the body, index 0)
	virtual void Set_LOD_Level(int lod);				// 0x77D2F0 (the body's and head's, clamped)
	virtual int Get_LOD_Level() const;					// 0x77D380 (the body's)
	virtual int Get_LOD_Count() const;					// 0x77D3B0 (the body's, else 1)
	virtual void Prepare_LOD(CameraClass &camera);		// 0x77D3E0 (the body's)
	// No Get_Obj_Space_Bounding_Sphere / _Box override: 0x77BFA0 / 0x77BFE0 are CompositeRenderObjClass's inline bodies (composite.h), this object's COMDAT copies, which retail's CompositeRenderObjClass, DistLODClass and Animatable3DObjClass tables hold too (the library has no copy of them)
	virtual int Get_Num_Sub_Objects() const { return(1); }	// 0x77C030 (the body)  // NAME 2 builder: RenderObjClass's
	virtual void Update_Avatar();							// 0x783B50 (per-frame update)  // NAME 2 builder; was Unknown_1C4

	void Release_Creation_Sources();					// 0x77D4A0 (the accessories' meshes out of the head prototype, the creation prototypes released, +0x233 cleared)  // NAME 2 builder; was Unknown_77D4A0
	void Init_Appearance();								// 0x77D7F0 (0x781680, the fidget delay, 0x77DA20, the morph weights at once, 0x781EA0; unreferenced: the constructor inlines it)  // NAME 2 builder; was Unknown_77D7F0
	void Build_Models();								// 0x77DA20 (the models from Desc: body, collision, head, mask, face animation, weapons, accessories)  // NAME 2 builder; was Unknown_77DA20
	void Init_NLP();								// 0x781680 (a new PlayerNLP: FAIL_IF 'PlayerNLP != 0'; 0x77D7F0, 0x77E3F0, 0x77E610)  // NAME 5 thunk probable
	float Get_Avatar_Height(bool a);						// 0x77D9F0 (0x80E260: false): +0x234, plus 1 when a  // NAME 5 thunk probable [a 1] ; was Unknown_77D9F0
	AvatarClass *Ensure_Loaded_Add_Ref();		// 0x77E3F0 (the models made on first use, +0x221; one more reference; SpaceClientClass's 0x74C7B0)  // NAME 2 builder; was Unknown_77E3F0
	AvatarClass *Ensure_Loaded();		// 0x77E610 (0x77E3F0 without the reference; SpaceClientClass's 0x74C840)  // NAME 2 builder; was Unknown_77E610
	void Set_Update_Mode(int mode);						// 0x77E3D0 (0x67A6C0: 1)  // NAME 2 builder [mode 2]; was Unknown_77E3D0
	void Play_Chat_Command(const char *name, bool a, bool b);	// 0x784A50 ('/walk_on' 1, 1; '/walk_off' 1, 0: the text parsed by the NLP into +0xE8, then 0x784700)  // NAME 2 builder [name 1 neutral, a 1 neutral, b 1 neutral]; was Unknown_784A50
	void Play_Chat_Stream(char *data, int size, bool flag);	// 0x784B80 (a chat stream's bytes into +0xE8, then 0x784700; CLIENT_CHAT_EVENT 165, MESSAGE_CHATSTREAM 95)  // NAME 2 builder [data 2, size 2, flag 2]; was Unknown_784B80
	void Process_Chat_Stream();							// 0x784700 (+0xE8's blocks into the queue +0x2A0 and the states +0x208 / +0x20C / +0x210)  // NAME 2 builder; was Unknown_784700
	bool Can_Play_Gesture() const	// NAME 2 builder: the common guard at 0x78477E, 0x7847BD, 0x7847F1 and 0x784922
	{
		return(PostureState != POSTURE_SITTING_DOWN && PostureState != POSTURE_STANDING_UP && WalkState == WALK_STATE_STOPPED);
	}
	void Remove_Accessory_Meshes(const char *part);		// 0x789FE0 (the head prototype's '<part>0'..'<part>4' removed and released; 0x77F000 / 0x77F960 inline it)  // NAME 2 builder [part 2]; was Unknown_789FE0
	void Say_Text(const char *text);					// 0x781760 (with an NLP: +0xE8 emptied, text parsed into it with Desc.Mood_Type, the end block; the UI's 0x569A00 calls it, 0x784A50 / 0x7860C0 inline it)  // NAME 2 builder [text 2]; was Unknown_781760
	ChatEditStream *Get_Chat_Stream();			// 0x7817E0 (+0xE8; chatgadg.cpp, cpacket.cpp)  // NAME 3 agree qwen+sonnet; was Unknown_7817E0: neutral
	void Set_Chat_Stream(ChatEditStream *stream);	// 0x781800 (+0xE8 emptied, then stream's bytes copied in; unreferenced)  // NAME 2 builder [stream 2]; was Unknown_781800
	void Set_Chat_Stream_Bytes(const void *data, int size);	// 0x781840 (+0xE8 emptied, then the bytes copied in; 0x784B80 inlines it)  // NAME 2 builder [data 2, size 2]; was Unknown_781840
	void Set_First_Name(const char *name);				// 0x77E370 (Desc's First_Name through 0x4C1460, converted; unreferenced)  // NAME 2 builder [name 2]; was Unknown_77E370
	void Set_Last_Name(const char *name);				// 0x77E3A0 (Desc's Last_Name through 0x4C15F0, converted; unreferenced)	// NAME 5 thunk probable [name 1]; was Unknown_77E3A0
	void Play_Stream_Block(int kind);					// 0x785080 (+0xE8 emptied, one block by kind, the end block; unreferenced)  // NAME 2 builder [kind 2]; was Unknown_785080
	void Unknown_77E350(int a);							// 0x77E350 (empty; unreferenced)  // NAME 1 [a 1]: neutral, empty and unreferenced
	void Unknown_7860A0();								// 0x7860A0 (empty; unreferenced)  // NAME 1: neutral, empty and unreferenced
	void Get_Head_Camera(Matrix3D *camera_m, bool close_up);	// 0x786410 (*camera_m at the avatar's head for close-ups; FAIL_IF '!camera_m')  // NAME 2 builder [camera_m 5 assert, close_up 2]; was Unknown_786410
	Matrix3D Get_Chase_Camera();						// 0x786EB0 (+0x330 set; skel_reference at K_HEAD's height + 0.2, half a unit along X, pitched by +0x30C; 0x787A90)  // NAME 2 builder; was Unknown_786EB0
	Matrix3D Get_Dialogue_Camera(RenderObjClass *other);	// 0x787450 (+0x330 set; a camera behind and above skel_reference, looking 7 above the point between it and other's; the UI's 0x63D2F0)  // NAME 2 builder [other 2]; was Unknown_787450
	bool Slide_Along_Collision(RenderObjClass *obj);	// 0x787F40 (the step +0x360 swept against obj, slid along its wall; the UI's 0x63BC30)  // NAME 2 builder [obj 2]; was Unknown_787F40
	Matrix3D Get_Camera_Transform();					// 0x787A90 (0x787130 while +0x2F5, else 0x786EB0; the UI's 0x63BDB0 / 0x63C080)  // NAME 2 builder; was Unknown_787A90
	Matrix3D Get_Orbit_Camera();						// 0x787130 (+0x330 set; skel_reference raised, turned by +0x310, 11 back, pitched by +0x30C + 0.3; unreferenced)  // NAME 2 builder; was Unknown_787130
	void Look_At_Point(Vector3 target);					// 0x7851F0 (+0x250 / +0x258: the head's look-at angles toward target; unreferenced)  // NAME 2 builder [target 2]; was Unknown_7851F0
	void Set_Head_Look(float yaw, float pitch);			// 0x785450 (+0x250 / +0x258, the head's look-at angles; unreferenced)  // NAME 2 builder [yaw 2, pitch 2]; was Unknown_785450
	void Reset_Head_Look();								// 0x785480 (+0x250 / +0x258 / +0x264 / +0x268 cleared; 0x781EA0 inlines it)  // NAME 2 builder; was Unknown_785480
protected:
	void Stop_Sound();									// 0x7862D0 (SpeechSound stopped and released; 0x7861B0, 0x784E00 and, through 0x784E00, 0x784C90 inline it)  // NAME 5 thunk probable; was Unknown_7862D0
public:
	protected: void Play_Footstep_Sound(); public:								// 0x786320 (a running (+0x2F4) or walking footstep sound at +0x330 on surface +0x23C; unreferenced)	// NAME 5 thunk probable; was Unknown_786320
	void Start_Walk();									// 0x784ED0 (chat block 6: +0x20C 2 -> 0 while +0x210 is 0, +0x208 2; 0x784700 / 0x784F60 inline it)  // NAME 2 builder; was Unknown_784ED0
	void Stop_Walk();									// 0x784F20 (chat block 7: +0x20C back to 2, +0x208 0; 0x788900 calls it)  // NAME 5 thunk probable; was Unknown_784F20
	void Set_Running(bool on);							// 0x784F60 (+0x2F4 set; on a change while +0x2F8 & 1, 0x784F20 then 0x784ED0)  // NAME 2 builder [on 2]; was Unknown_784F60
	void Sit();											// 0x784FF0 (chat block 4: +0x210 0 -> 1, +0x208 3, +0x20C 2; 0x784700 inlines it)  // NAME 5 thunk confirmed; was Unknown_784FF0
	void Stand();										// 0x785040 (chat block 5: +0x210 3 -> 2, +0x208 3; 0x784700 inlines it)  // NAME 5 thunk confirmed; was Unknown_785040
	void Enable_Shadow(bool on);						// 0x785F20 (the 'avatar_shadow' object +0x2C4 taken off the body, and with on made again onto its 'skel_reference' bone; the UI's 0x634140 calls it)  // NAME 2 builder [on 2]; was Unknown_785F20
	void Enqueue_Animation(char anim, const char *text, int mood);	// 0x781880 (a queue entry pushed)  // NAME 2 builder [anim 2, text 2, mood 2]; was Unknown_781880
	Unknown_AvatarQueueStruct *Peek_Queued_Animation();		// 0x781B20 (the queue's first entry or NULL; unreferenced: 0x782200 inlines it)  // NAME 2 builder; was Unknown_781B20
	void Remove_Queued_Animation(Unknown_AvatarQueueStruct *entry);	// 0x781B50 (entry erased from the queue and deleted; unreferenced: 0x782200 inlines it)  // NAME 2 builder [entry 2]; was Unknown_781B50
	void Clear_Animation_Queue();						// 0x781C50 (the queue's entries deleted, the queue cleared; unreferenced: 0x77C080 / 0x784700 inline it)  // NAME 2 builder; was Unknown_781C50
	bool Is_Ready_For_Next_Queue_Item();				// 0x7835D0 (no gesture blending, and +0x214 consumed or the gesture done: the next queue step may start; unreferenced: 0x783B50 inlines it)  // NAME 2 builder; was Unknown_7835D0
	bool Is_Gesture_Active();							// 0x789D40 (the playing gesture's +0xDC flags set, i.e. not -1)  // NAME 2 builder; was Unknown_789D40  // NAME 1: neutral
	void Clear_Gesture_Slot(int slot);					// 0x789CD0 (gesture slot emptied: +0xC0 / +0xC8 / +0xCC / +0xD4 / +0xDC; unreferenced: 0x77C080 and 0x7831C0 inline it)  // NAME 2 builder [slot 2]; was Unknown_789CD0
	void Update_Gesture_State();						// 0x782200 (state 1: the queue's first entry played, its face keys made)  // NAME 2 builder; was Unknown_782200
	void Update_Walk_State();							// 0x7826A0 (state 2: the walk / run animation)  // NAME 2 builder; was Unknown_7826A0
	void Update_Posture_State();						// 0x782850 (state 3: sit down / stand up)  // NAME 2 builder; was Unknown_782850
	bool Load_Face_Keys_From_INI(const char *name);		// 0x7829B0 (the animation's face keys from its ini; false: none)  // NAME 2 builder [name 2]; was Unknown_7829B0
	protected: bool Process_Tutorial(); public:						// 0x7860C0 (a narrator's next tutorial line spoken; inlined in 0x783B50)  // NAME 5 thunk probable; was Update_Tutorial_Speech
	protected: void Play_Sound(const char *speech); public:			// 0x7861B0 (the speech sound into +0x2E8)  // NAME 5 thunk probable [speech 1]
	void Start_Tutorial(const char *name, bool a);		// 0x784C90 ('Idle0', 1; ui_login.cpp's 'RejectedOnce', 1)  // NAME 2 builder [name 2, a 1 neutral]; was Unknown_784C90
	void Stop_Tutorial();								// 0x784E00  // NAME 5 thunk probable; was Unknown_784E00
	void Hide_Avatar(bool on);							// 0x786370  // NAME 5 thunk confirmed [on 1 neutral]; was Unknown_786370
	bool Is_Tutorial_Done(const char *name);				// 0x784EA0 (TutorialManagerClass::Was_Just_Finished of the name; ui_shard.cpp's 'AllGood')  // NAME 5 thunk probable [name 1]: Was_Just_Finished's
	bool Is_Avatar_Hidden() const;						// 0x7863E0  // NAME 5 thunk confirmed; was Unknown_7863E0
	void Clear_Teleport_Effect();						// 0x788EF0  // NAME 2 builder; was Unknown_788EF0
	void Start_Teleport_Effect(int mode);				// 0x788F90 (the teleport effect: 1..4, 0 none)  // NAME 2 builder [mode 2]; was Unknown_788F90
	void Trigger_Teleport(int mode);					// 0x7896B0 (0x67B390: 4)  // NAME 2 builder [mode 2]; was Unknown_7896B0
	void Move_Forward(bool keep);						// 0x786B60 (flag 1)  // NAME 5 thunk confirmed [keep 1 neutral]; was Set_Pickable
	void Move_Backward(bool keep);						// 0x786BF0 (flag 2)  // NAME 5 thunk confirmed [keep 1 neutral]; was Unknown_786BF0
	void Stop_Forward_Backward();						// 0x786C70 (flags 1 / 2 off)  // NAME 2 builder; was Unknown_786C70
	void Stop_Forward_Backward_Inline() { if (WalkState != WALK_STATE_STOPPED) { AnimState = ANIM_STATE_IDLE; WalkState = WALK_STATE_STOPPED; ForceNextAnim = true; } MoveFlags &= AVATAR_MOVE_CLEAR_FORWARD_BACK; }	// (0x786B60 / 0x786BF0: 0x786C70 inline)  // NAME 2 builder; was Unknown_Inline_786C70
	void Turn_Right(float rate);					// 0x786CC0 (flag 8)	// NAME 5 thunk probable [rate 1]; was Unknown_786CC0
	void Turn_Left(float rate);					// 0x786CF0 (flag 4)	// NAME 5 thunk probable [rate 1]; was Unknown_786CF0
	void Stop_Turn();									// 0x786D20 (flags 4 / 8 off)  // NAME 2 builder; was Unknown_786D20
	void Tilt_Up(float rate);							// 0x786D40 (flag 0x10)  // NAME 5 thunk confirmed [rate 1 neutral]; was Unknown_786D40
	void Tilt_Down(float rate);							// 0x786D70 (flag 0x20)  // NAME 5 thunk confirmed [rate 1 neutral]; was Unknown_786D70
	void Stop_Tilt();									// 0x786DA0 (flags 0x10 / 0x20 off)  // NAME 2 builder; was Unknown_786DA0
	void Orbit_Left(float rate);						// 0x786DC0 (flag 0x40)  // NAME 2 builder [rate 2]; was Unknown_786DC0
	void Orbit_Right(float rate);						// 0x786E00 (flag 0x80)  // NAME 2 builder [rate 2]; was Unknown_786E00
	void Stop_Orbit();									// 0x786E40 (flags 0x40 / 0x80 off)  // NAME 2 builder; was Unknown_786E40
	void Stop_All_Movement();							// 0x786E60 (all movement off)  // NAME 2 builder; was Unknown_786E60
	Matrix3D Get_Previous_Transform();					// 0x787DE0 (+0x330 with this frame's step +0x360 taken back off its translation; the UI's 0x63BC30 calls it)  // NAME 2 builder; was Unknown_787DE0
	void Clear_Walk_Paths(bool second);					// 0x7885D0 (clears +0x318, or +0x324)  // NAME 2 builder [second 2]; was Unknown_7885D0
	void Set_Walk_Goal(const Matrix3D &goal);			// 0x788700 (the path: goal alone)  // NAME 2 builder [goal 2]; was Unknown_788700
	void Add_Walk_Goal(const Matrix3D &goal, bool trim);	// 0x788730 (goal onto the path; trim: 3 at most)  // NAME 2 builder [goal 2, trim 2]; was Unknown_788730
	void Pop_Walk_Goal();								// 0x788890 (the path's first goal off)  // NAME 2 builder; was Unknown_788890
	void Update_Path_Movement();						// 0x788900 (the movement flags toward the path's first goal)  // NAME 2 builder; was Unknown_788900
	void Update_Teleport_Effect();						// 0x7897D0 (the teleport effect's time)  // NAME 2 builder; was Unknown_7897D0
	void Suspend_Walk_Path();								// 0x78A080  // NAME 2 builder; was Unknown_78A080
	void Resume_Walk_Path();								// 0x78A200  // NAME 2 builder; was Unknown_78A200
	void Play_Idle();									// 0x781EA0 (the idle: breathe / bored / sit_breathe; sets +0x220)  // NAME 2 builder; was Unknown_781EA0
	std::string Format_Body_Anim_Name(int anim);		// 0x781D10 ('%s.ABANIM%02d-%02d': skeleton, personality, anim)  // NAME 2 builder [anim 2]; was Unknown_781D10
	void Set_Default_Face_Keys();						// 0x782CA0 (the face animation's brow and blink keys over the gesture animation)  // NAME 2 builder; was Unknown_782CA0
	void Set_Lip_Sync_Keys(const char *text);			// 0x782FF0 (the face animation's lip-sync keys for text)  // NAME 2 builder [text 2]; was Unknown_782FF0
	void Apply_Head_Morph_Anim();						// 0x783470 (the face animation onto the head)  // NAME 2 builder; was Unknown_783470
	NLPClass *Get_NLP() { return(PlayerNLP); }	// (inline: 0x7899F0's assert '!Get_NLP()')
	void Play_Body_Anim_Tag(const char *anim, float frame, int flags);	// 0x7899F0 (the personality's body animation by tag as the gesture, then 0x789C10; bridge_int.cpp's Play_Animation 0x53CD60)  // NAME 2 builder [anim 5 assert, frame 2, flags 2]; was Unknown_7899F0
	void Set_Gesture_Stop_Frame(float frame, int flags);	// 0x789C10 (the gesture's frame to stop at and flags; 0x7899F0 inlines it)  // NAME 2 builder [frame 2, flags 2]; was Unknown_789C10
	protected: void Play_Body_Animation(const char *name); public:				// 0x7831C0 (the gesture animation into +0xC0, or +0xC4 to blend; 'Cannot Find Gesture Animation')	// NAME 5 thunk probable [name 1]; was Unknown_7831C0
	void Advance_Body_Animation(float time);			// 0x783620 (the frames on, the body's Set_Animation)  // NAME 2 builder [time 2]; was Unknown_783620
	void Apply_Body_Morph();							// 0x780AF0 (the body morph: ARM / SHIRT / PANT meshes scaled, the HTree altered)  // NAME 2 builder; was Unknown_780AF0
	void Apply_Head_Morph();							// 0x780F30 (the head morph: every head mesh scaled, the HTree altered)  // NAME 2 builder; was Unknown_780F30
	protected: void Copy_Mesh(MeshClass *source_mesh, MeshClass *dest_mesh); public:	// 0x7812A0 (the source's vertices into the copy's; '!source_mesh || !dest_mesh')  // NAME 5 thunk probable [source_mesh 2, dest_mesh 2]
	void Step_Body_Morph(int now, int steps);			// 0x781410 (steps +0x274 toward Desc.Body_Weight, then 0x780AF0; 'Avatar Morphing')  // NAME 2 builder [now 1 neutral, steps 2]; was Unknown_781410
	void Step_Head_Morph(int now, int steps);			// 0x781570 (steps +0x288 toward Desc.Head_Weight, then 0x780F30)  // NAME 2 builder [now 1 neutral, steps 2]; was Unknown_781570
	void Attach_Weapon_Mesh(int kind, const char *part, int num, const char *bone, RefCountPtr<RenderObjClass> *slot);	// 0x77E0E0 (a weapon onto the body's bone; kind 0 '%s%s%s%02d', 1 'a%s%s%02d', 2 'a%s%02d')  // NAME 2 builder [kind 2, part 2, num 2, bone 2, slot 2]; was Unknown_77E0E0
	void Load_Unique_Weapon(int num);					// 0x77FDA0 (Weapon_Unique_Num set and its weapon made onto the leg / arm bone, with a body; unreferenced: 0x77DA20 inlines it)  // NAME 2 builder [num 2]; was Unknown_77FDA0
	void Load_Hip_Weapon(int num);						// 0x77FE20 (Weapon_Hip_Num's, WEAPHIP; unreferenced: 0x77DA20 inlines it)  // NAME 2 builder [num 2]; was Unknown_77FE20
	void Load_Back_Weapon(int num);						// 0x77FE70 (Weapon_Back_Num's, WEAPBAK; unreferenced: 0x77DA20 inlines it)  // NAME 2 builder [num 2]; was Unknown_77FE70
	void Apply_Appearance_Colors(EnvironmentMapManagerClass *env_maps);	// 0x780810 (the constructor; ui_avatar_cust / SpaceClientClass): the shirt and pants colorization regions and the skin colour onto the body and head (shiputils.cpp 0x80FCE0)  // NAME 2 builder [env_maps 2]; was Unknown_780810
	void Set_Eye_Color(const Vector3 &color);			// 0x7804A0 (Eye_Color onto LEYE010..4 / REYE010..4)	// NAME 5 thunk probable [color 1]; was Unknown_7804A0
	void Set_Body_Morph(const float *weights);			// 0x77E830 (the body morph weights, normalised; ui_avatr.cpp's 0x558060)  // NAME 2 builder [weights 5 assert]; was Unknown_77E830
	void Set_Head_Morph(const float *weights);			// 0x77E900 (the head morph weights, normalised; ui_avatr.cpp's 0x558060)  // NAME 5 thunk probable [weights 5 assert]; was Unknown_77E900
	void Load_Head(int num);							// 0x77F000 (Head_Type's head loaded again; 0x77DA20, ui_avatr.cpp)  // NAME 2 builder [num 2]; was Unknown_77F000
	void Load_Body(int body, int pants, bool morph);	// 0x77E9D0 (Body_Type / Pants_Type's body loaded again; 0x77DA20, ui_avatr.cpp)  // NAME 2 builder [body 2, pants 2, morph 2]; was Unknown_77E9D0
	void Set_Hair(int num, bool rebuild);				// 0x77FC20 (Hair_Num's 'HAIR' accessory)  // NAME 2 builder [num 2, rebuild 2]; was Unknown_77FC20
	void Set_Beard(int num, bool rebuild);				// 0x77FD30 (Beard_Num's 'BEARD' accessory)  // NAME 2 builder [num 2, rebuild 2]; was Unknown_77FD30
	void Set_Part_Color(int index, Vector3 color);		// 0x780680 (Skin_Color, then the shirt's and pants' colours by index 1 .. 4)  // NAME 2 builder [index 2, color 2]; was Unknown_780680
	void Set_Part_Metal(int index, int metal);			// 0x780790 (the shirt's and pants' metals by index 1 .. 4)  // NAME 2 builder [index 2, metal 2]; was Unknown_780790
	void Set_Ear(int num, bool rebuild);				// 0x77FC90 (Ear_Num's 'EAR' accessory)  // NAME 2 builder [num 2, rebuild 2]; was Unknown_77FC90
	void Set_Goggles(int num, bool rebuild);			// 0x77FCE0 (Goggle_Num's 'GOGGLE' accessory)  // NAME 2 builder [num 2, rebuild 2]; was Unknown_77FCE0
	void Rebuild_Head();								// 0x77F750 (the head object cloned again from the head prototype, onto K_HEAD)  // NAME 2 builder; was Unknown_77F750
	void Set_Face_Texture(int num);						// 0x7857D0 (Head_Texture_Num's '<gender><race>FACETEX%02d.tga' onto head0..4)  // NAME 2 builder [num 2]; was Unknown_7857D0
	void Set_Tattoo_Texture(int num);					// 0x7859F0 (Tattoo_Texture_Num's 'ATATTOO%02d.tga' onto HEAD0..4, stage 1)  // NAME 2 builder [num 2]; was Unknown_7859F0
	void Set_Tattoo_Offset(const Vector3 &offset);		// 0x785C00 (Tattoo_Offset: a linear offset mapper on HEAD0..4's stage 1)  // NAME 2 builder [offset 2]; was Unknown_785C00
	void Load_Accessory(const char *part, int num, RefCountPtr<RenderObjClass> *slot);	// 0x77F960 ('%s%s%s%02d': gender, race, part, num; 'HAIR' +0x2C8, 'EAR' +0x2CC, 'GOGGLE' +0x2D0, 'BEARD' +0x2D4)  // NAME 2 builder [part 2, num 2, slot 2]; was Unknown_77F960
	void Set_Vertex_Color(RefCountPtr<RenderObjClass> *robj, const Vector3 &color, int index);	// 0x77FEC0 (the colour onto vertex material index)  // NAME 2 builder [robj 2, color 2, index 2]; was Unknown_77FEC0
	void Set_Hair_Color(const Vector3 &color, bool rebuild);	// 0x77FFA0 (Hair_Color onto HAIR0..4 and BEARD0..4)	// NAME 5 thunk probable [color 1, rebuild 1]; was Unknown_77FFA0
	void Set_Beard_Color(const Vector3 &color, bool rebuild);	// 0x7802F0 (Beard_Color onto BEARD0..4)	// NAME 5 thunk probable [color 1, rebuild 1]; was Unknown_7802F0
	void Attach_Accessory_Meshes(RefCountPtr<RenderObjClass> *slot, const char *part);	// 0x789D80 (the accessory's '<part>0..4' meshes into the head prototype's LODs)  // NAME 2 builder [slot 2, part 2]; was Unknown_789D80
	void Update_Head_Look(float time);					// 0x7854B0 (the head's random look about, K_Head)  // NAME 2 builder [time 2]; was Unknown_7854B0

	// +0xBC: sizeof(CompositeRenderObjClass)
	RefCountPtr<HMorphAnimClass> HeadMorph;			// +0xBC (0x77DA20: the face animation, channels 0 mouth, 1 brows, 2 eyelids; a RefCountPtr: 0x77B870 constructs, 0x77C080 destroys it as a member)	// NAME 3 agree qwen+sonnet; was Unknown0BC
	RefCountPtr<HAnimClass> GestureAnims[2];				// +0xC0 (0x7831C0: the gesture animation, [1] the one blended to; RefCountPtrs: 0x77B870 constructs them through 0x78A440, 0x77C080 destroys them through 0x57B6E0)  // NAME 2 builder; was Unknown0C0
	bool IsGestureDone[2];									// +0xC8 (0x783620: the frame reached)  // NAME 2 builder; was Unknown0C8
	float GestureFrames[2];								// +0xCC (0x783620: the frame)  // NAME 2 builder; was Unknown0CC
	float GestureStopFrames[2];								// +0xD4 (0x783620: the frame to stop at)  // NAME 2 builder; was Unknown0D4
	int GestureFlags[2];									// +0xDC (0x783620: flags, -1 none)  // NAME 2 builder; was Unknown0DC
	int LastUpdateFrame;										// +0xE4 (0x783B50: the WW3D frame count of the last update)  // NAME 2 builder; was Unknown0E4
	ChatEditStream Stream;						// +0xE8 (0x77B870: 0x4C4430; the NLP's command stream, 0x784A50)  // NAME 2 builder; was Unknown0E8
	NLPClass *PlayerNLP;							// +0xF4 (0x77B870: 0x78EB50)  // NAME 2: PlayerNLP != 0 assert
	AvatarDescriptionClass *Get_Desc() { return(&Desc); }	// (inline: ui_avatr.cpp's 0x559350 calls an out-of-line copy, 0x559490)  // NAME 1: neutral (D10), as ui_avatar_cust.cpp's view
	AvatarDescriptionClass Desc;								// +0xF8 (0x10C bytes)
	int UpdateMode;										// +0x204 (0x77E3D0 sets it)  // NAME 2 builder; was Unknown204
	int AnimState;										// +0x208  // NAME 2 builder; was Unknown208
	int WalkState;										// +0x20C  // NAME 2 builder; was Unknown20C
	int PostureState;									// +0x210  // NAME 2 builder; was Unknown210
	bool ForceNextAnim;									// +0x214 (0x67A440 sets it)  // NAME 2 builder; was Unknown214
	bool SkipBlend;									// +0x215  // NAME 2 builder; was Unknown215
	float BlendTime;									// +0x218 (0x7831C0: the blend time, 0.5)  // NAME 5 assert: avatar.cpp l.2331; was Unknown218
	float BlendTimeLeft;									// +0x21C (0x783620: the blend time left)  // NAME 2 builder; was Unknown21C
	bool Is_Idle() { return(IsIdle); }		// (ui_login.cpp)  // NAME 2 builder; was Is_Unknown220
	bool IsIdle;									// +0x220 (Play_Idle sets it; gestures, walking, posture changes and chat clear it)  // NAME 2 builder; was Unknown220
	bool IsLoaded;									// +0x221  // NAME 2 builder; was Unknown221
	int RandomFidgetDelay;										// +0x224 (0x781EA0: random part of the fidget delay)  // NAME 2 builder; was Unknown224
	float MorphStepTime;									// +0x228  // NAME 2 builder; was Unknown228
	float IdleTime;									// +0x22C (0x783B50: the time idle)  // NAME 2 builder; was Unknown22C
	bool IsLookAroundEnabled;									// +0x230 (0x77B870 sets it)  // NAME 2 builder; was Unknown230
	bool IsHeadMode;									// +0x231 (0x67A440 clears it)	// NAME 3 agree qwen+sonnet; was Unknown231
	bool IsFidgetDisabled;									// +0x232 (0x67A440 sets it)  // NAME 2 builder; was Unknown232
	void Set_Head_Mode(bool on) { IsHeadMode = on; ForceNextAnim = true; }	// NAME 2 builder [on 2]; was Unknown_Inline_231: inline (no thunk slot), sets IsHeadMode and +0x214 = true (the client pairs the two stores at seven sites: the tab switches 0x556B20 / 0x54DFE0 and 0x54BD30 inline it)
	bool HasCreationSources;									// +0x233 (0x77B870 sets it)  // NAME 2 builder; was Unknown233
	float HeadHeight;									// +0x234 (0x781410: K_HEAD's height above skel_reference)  // NAME 2 builder; was Unknown234
	int FootstepsPlayed;										// +0x238 (0x783620: footsteps played)  // NAME 2 builder; was Unknown238
	int SurfaceType;										// +0x23C (0x783620: the surface type)  // NAME 2 builder; was Unknown23C
	int BrowKey;										// +0x240  // NAME 2 builder; was Unknown240
	int BoredCount;										// +0x244 (0x781EA0: the bored count)  // NAME 2 builder; was Unknown244
	int TalkFramesLeft;										// +0x248  // NAME 2 builder; was Unknown248
	int LipSyncFrame;										// +0x24C  // NAME 2 builder; was Unknown24C
	float LookYawTarget;									// +0x250 (0x7854B0: the head's yaw to look at, degrees; 0x781EA0 clears it)  // NAME 2 builder; was Unknown250
	float HeadYaw;									// +0x254 (0x7854B0: the head's yaw, degrees)  // NAME 2 builder; was Unknown254
	float LookPitchTarget;									// +0x258 (0x7854B0: the head's pitch to look at; 0x781EA0 clears it)  // NAME 2 builder; was Unknown258
	float HeadPitch;									// +0x25C (0x7854B0: the head's pitch, degrees)  // NAME 2 builder; was Unknown25C
	float LookStepTime;									// +0x260 (0x7854B0: the time not yet stepped, 20 steps a second)  // NAME 2 builder; was Unknown260
	float RandomLookYaw;									// +0x264 (0x7854B0: random yaw offset -10..10; 0x781EA0 clears it)  // NAME 2 builder; was Unknown264
	float RandomLookPitch;									// +0x268 (0x7854B0: random pitch offset -5..5; 0x781EA0 clears it)  // NAME 2 builder; was Unknown268
	unsigned int LookSteps;							// +0x26C (0x7854B0: the step count)  // NAME 2 builder; was Unknown26C
	unsigned int NextLookStep;							// +0x270 (0x7854B0: the step of the next random offsets)  // NAME 2 builder; was Unknown270
	float ShownBodyWeight[NUM_MORPH_WEIGHTS];				// +0x274 (0x781410: the body morph weights shown, stepped toward Desc.Body_Weight)  // NAME 2 builder; was Unknown274
	float ShownHeadWeight[NUM_MORPH_WEIGHTS];				// +0x288 (0x781570: the head morph weights shown, stepped toward Desc.Head_Weight)  // NAME 2 builder; was Unknown288
	bool IsBodyMorphing;									// +0x29C (0x781410: the body morph still stepping)  // NAME 2 builder; was Unknown29C
	bool IsHeadMorphing;									// +0x29D (0x781570: the head morph still stepping)  // NAME 2 builder; was Unknown29D
	std::vector<Unknown_AvatarQueueStruct *> AnimQueue;	// +0x2A0 (the animation queue: 0x781880 pushes, 0x782200 plays, 0x784700 / 0x77C080 empty it)  // NAME 2 builder; was Unknown2A0
	RefCountPtr<RenderObjClass> HeadSource;	// +0x2B0  // NAME 5 assert: avatar.cpp l.957
	RefCountPtr<RenderObjClass> BodySource;	// +0x2B4  // NAME 5 assert: avatar.cpp l.1313
	RefCountPtr<RenderObjClass> HeadObj;				// +0x2B8  // NAME 5 assert: avatar.cpp l.1367

	RenderObjClass *Peek_Body_Obj() { return(BodyObj.Peek()); }	// (inline: ui_avsel.cpp's 0x55E370 reads +0x2BC through it)  // NAME 1: neutral (D10)

	RefCountPtr<RenderObjClass> BodyObj;	// +0x2BC  // NAME 2: '!HeadSource || !BodyObj' assert (0x786370 / 0x7863E0)
	RefCountPtr<RenderObjClass> CollisionObj;	// +0x2C0  // NAME 1: neutral (D10)
	RefCountPtr<RenderObjClass> ShadowObj;	// +0x2C4  // NAME 2 builder; was Unknown2C4
	RefCountPtr<RenderObjClass> HairSource;	// +0x2C8  // NAME 1: neutral (D10)
	RefCountPtr<RenderObjClass> EarSource;	// +0x2CC  // NAME 2 builder; was Unknown2CC
	RefCountPtr<RenderObjClass> GoggleSource;	// +0x2D0  // NAME 1: neutral (D10)
	RefCountPtr<RenderObjClass> BeardSource;	// +0x2D4  // NAME 1: neutral (D10)
	RefCountPtr<RenderObjClass> WeaponUnique;	// +0x2D8 (0x77DA20: Weapon_Unique_Num's, WEAPON01 / WEAPON04)  // NAME 2 builder; was WeaponHip
	RefCountPtr<RenderObjClass> WeaponHip;	// +0x2DC (0x77DA20: Weapon_Hip_Num's, WEAPON02)  // NAME 2 builder; was WeaponUnique
	RefCountPtr<RenderObjClass> WeaponBack;	// +0x2E0  // NAME 1: neutral (D10)
	RefCountPtr<RenderObjClass> MaskObj;	// +0x2E4  // NAME 1: neutral (D10)
	RefCountPtr<AudibleSoundClass> SpeechSound;			// +0x2E8 (0x784E00 / 0x784C90, 0x7861B0 a RefCountPtr)  // NAME 2: plays speech sound
	char *TutorialName;									// +0x2EC (nstrdup in 0x784C90, delete in 0x784E00)  // NAME 2 builder; was Unknown2EC
	float TutorialRepeatTime;									// +0x2F0 (60.0f in 0x784C90)  // NAME 2 builder; was Unknown2F0
	bool IsRunning;									// +0x2F4 (0x77B870 sets it; 0x783620: running footsteps)  // NAME 2 builder; was Unknown2F4
	bool IsThirdPerson;									// +0x2F5 (0x77B870 sets it; 0x786DC0 / 0x786E00 test it)  // NAME 2 builder; was Unknown2F5
	int MoveFlags;										// +0x2F8 (the movement flags: 1 / 2 forward / back, 4 / 8 turn, 0x10 / 0x20 +0x30C, 0x40 / 0x80 +0x310)  // NAME 2 builder; was Unknown2F8
	float TurnRate;									// +0x2FC (the turn rate, 1.0: 0x786CC0 / 0x786CF0)  // NAME 2 builder; was Unknown2FC
	float TiltRate;									// +0x300 (+0x30C's rate, 1.0: 0x786D40 / 0x786D70)  // NAME 2 builder; was Unknown300
	float OrbitRate;									// +0x304 (+0x310's rate, 1.0: 0x786DC0 / 0x786E00)  // NAME 2 builder; was Unknown304
	float Speed;									// +0x308 (the speed, 0x783B50: -10 .. 10, 25 running)  // NAME 2 builder; was Unknown308
	float TiltAngle;									// +0x30C (0x783B50: -0.8 .. 0.4 by flags 0x10 / 0x20)  // NAME 2 builder; was Unknown30C
	float OrbitAngle;									// +0x310 (0x783B50: by flags 0x40 / 0x80)  // NAME 2 builder; was Unknown310
	int BreatheNumber;										// +0x314  // NAME 2 builder; was Unknown314
	std::list<Matrix3D *> WalkPath;					// +0x318 (the path to walk: 0x788730 adds, 0x788900 follows)  // NAME 2 builder; was Unknown318
	std::list<Matrix3D *> SavedWalkPath;					// +0x324 (0x7885D0 clears it)  // NAME 2 builder; was Unknown324
	Matrix3D MoveTransform;								// +0x330  // NAME 2 builder; was Unknown330
	Vector3 FrameStep;									// +0x360 (0x783B50: the step moved this frame)  // NAME 2 builder; was Unknown360
	bool KeepMoveTransform;									// +0x36C (0x77B870 clears it; set: 0x77D1E0 leaves +0x330 alone)  // NAME 2 builder; was Unknown36C
	RefCountPtr<RenderObjClass> TeleportObj;			// +0x370 (0x788F90's av_teleNN; a RefCountPtr: 0x77C080 releases it through 0x5988A0, operator =(0))  // NAME 2 builder; was Unknown370
	RefCountPtr<HAnimClass> TeleportAnim;				// +0x374 (0x788F90's av_teleNNa animation; a RefCountPtr: 0x77C080 releases it through 0x78A460, operator =(0))  // NAME 2 builder; was Unknown374
	float TeleportShowTime;									// +0x378 (0x7897D0: the time left at which the body shows / hides; -100 done)  // NAME 2 builder; was Unknown378
	float TeleportTimeLeft;									// +0x37C (0x7897D0: the time left)  // NAME 2 builder; was Unknown37C
	int TeleportMode;									// +0x380 (0x7897D0: the teleport effect, 0 none, 2 / 4 show the body)  // NAME 2 builder; was Unknown380
};

float Unknown_77B7D0(float t);	// 0x77B7D0 (cdecl): 0..1 eased with sin / cos (0x69ED80; 0x576AC0 passes the turn time left)  // NAME 3 agree qwen+sonnet [t, Unknown_77B7D0 1 neutral]: neutral (D10)

#endif
