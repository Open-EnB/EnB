// Earth & Beyond client (reconstruction): app\client\mv3dsnd.cpp, the 3-D movie's sounds (Movie3DSoundClass),
// client 0x7EDCB0-0x7EEF50: each animation id's mesh sounds, read from the movie's 'SFX' section of movie3d.ini. The
// assert sits on the client's line. Notes at the end of the file.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sclient.h"
#include "mv3dsnd.h"
#include "..\shared\g_assert.h"























































































// The missing-Name test is if / else with the success arm first: the client's je reaches the assert after the token loop's back edge (0x7EE1B7, OH 2026-12-04)

// 0x7EDCB0
Movie3DSoundClass::Movie3DSoundClass(INIClass &ini, const char *section)
{
	int index = 0;
	float fps = ini.Get_Float(section, "FPS", 15.0f);
	for (; true;) {
		char entry[256];
		sprintf(entry, "%d", index++);
		if (!ini.Get_String(section, entry, "", entry, 255)) {
			break;
		}
		char entry_section[248];	// NAME 2 builder: the section name built as section "\\" entry; 248 bytes from the client frame (slots 0x4C / 0x144)
		strcpy(entry_section, section);
		strcat(entry_section, "\\");
		strcat(entry_section, entry);
		if (ini.Get_String(entry_section, "Name", "", entry, 255)) {
			char bone[256];	// NAME 5 string: the ini key "Bone"
			ini.Get_String(entry_section, "Bone", "", bone, 255);
			fps = ini.Get_Float(entry_section, "FPS", 15.0f);
			float time = ini.Get_Float(entry_section, "Time", 0.0f);	// NAME 5 string: the ini key "Time"
			float duration = ini.Get_Float(entry_section, "Duration", -1.0f);	// NAME 5 string: the ini key "Duration"
			float drop_off_radius = ini.Get_Float(entry_section, "DropOffRadius", -1.0f);	// NAME 5 string: the ini key "DropOffRadius"
			float volume = ini.Get_Float(entry_section, "Volume", -1.0f);	// NAME 5 string: the ini key "Volume"
			float priority = ini.Get_Float(entry_section, "Priority", -1.0f);	// NAME 5 string: the ini key "Priority"
			float pitch_speed = ini.Get_Float(entry_section, "PitchSpeed", -1.0f);	// NAME 5 string: the ini key "PitchSpeed"
			float pitch_change = ini.Get_Float(entry_section, "PitchChange", 1.0f);	// NAME 5 string: the ini key "PitchChange"
			int playback_rate = ini.Get_Int(entry_section, "PlaybackRate", 0);	// NAME 5 string: the ini key "PlaybackRate"
			bool loop = ini.Get_Bool(entry_section, "Loop", time != 0.0f ? false : true);	// NAME 5 string: the ini key "Loop"
			bool mono = ini.Get_Bool(entry_section, "Mono", false);	// NAME 5 string: the ini key "Mono"
			char anims[256];	// NAME 2 builder: the "Anim" key's list of animation ids
			ini.Get_String(entry_section, "Anim", "1", anims, 255);
			for (char *token = strtok(anims, ", 	"); token != NULL; token = strtok(NULL, ", 	")) {	// NAME 2 builder
				int id = atoi(token);	// NAME 2 builder: the animation id
				MeshSoundAnimClass *list = Get_Sound_List(id);	// NAME 2 builder

				if (list == NULL) {
					list = new MeshSoundAnimClass;
					Add(list, id);
				}
				char key[256];	// NAME 2 builder: the per-id key ("Time%d", "Duration%d")
				sprintf(key, "Time%d", id);
				int start = ini.Get_Float(entry_section, key, time) * fps;	// NAME 2 builder: the start frame
				sprintf(key, "Duration%d", id);
				float length = ini.Get_Float(entry_section, key, duration);	// NAME 2 builder: the "Duration%d" seconds
				int end = (length > 0.0) ? length * fps + start : -1.0f;	// NAME 2 builder: the end frame
				MeshSoundClass *sound = new MeshSoundClass(entry, bone);	// NAME 2 builder
				list->Sounds.Add_Head(&sound->Node);
				sound->Set_Start_Frame(start);
				if (end > 0.0f) {
					sound->Set_End_Frame(end);
				}
				sound->Set_Volume(volume);
				sound->Set_Priority(priority);
				sound->Set_DropOff_Radius(drop_off_radius);
				sound->Set_Loop(loop);
				sound->Set_Pitch_Speed(pitch_speed);
				sound->Set_Pitch_Change(pitch_change);
				sound->Set_Playback_Rate(playback_rate);
				sound->Set_Mono(mono);
			}
		} else {
			G_ASSERT(false);
		}
	}
}

// exact since the constructor lost its inline_depth(0) device (B10 2026-11-28): the exception states came from it
// 0x7EE340
Movie3DSoundClass::~Movie3DSoundClass()
{
	HashNodeClass<MeshSoundAnimClass *> *node = First_Valid();  // NAME 2 builder [node 2]
	while (node != NULL) {
		MeshSoundAnimClass *sounds = node->Get_Record();  // NAME 2 builder [sounds 2]
		HashNodeClass<MeshSoundAnimClass *> *next = node->Next_Valid();  // NAME 2 builder [next 2]
		Remove(node);
		delete sounds;
		node = next;
	}
}

// 0x7EE690
void Movie3DSoundClass::Unknown_7EE690(int id, int frame, RenderObjClass *mesh)
{
	MeshSoundAnimClass *list = Get_Sound_List(id);	// NAME 2 builder
	if (list != NULL) {
		list->Unknown_7EDAD0(frame, mesh);
	}
}

// 0x7EE700
void Movie3DSoundClass::Unknown_7EE700(int id)
{
	HashNodeClass<MeshSoundAnimClass *> *node = Find(id);  // NAME 2 builder [node 2]
	if (node != NULL && node->Get_Record() != NULL) {
		node->Get_Record()->Unknown_7EDB60();
	}
}

// 0x7EE770
void Movie3DSoundClass::Set_Frame(int id, int frame)
{
	MeshSoundAnimClass *list = Get_Sound_List(id);	// NAME 2 builder
	if (list != NULL) {
		list->Frame = frame;
	}
}

// 0x7EE7E0
void Movie3DSoundClass::Update_Sounds(unsigned int ms)
{
	for (HashNodeClass<MeshSoundAnimClass *> *node = First_Valid(); node != NULL; node = node->Next_Valid()) {  // NAME 2 builder [node 2]
		node->Get_Record()->Update(ms);
	}
}

// 0x7EE830
MeshSoundAnimClass *Movie3DSoundClass::Get_Sound_List(int id)
{
	HashNodeClass<MeshSoundAnimClass *> *node = Find(id);  // NAME 2 builder [node 2]
	if (node != NULL) {
		return(node->Get_Record());
	}
	return(NULL);
}


/*
**	Notes (M1, run 2026-11-11b)
**
**	The object runs 0x7EDCB0-0x7EEF50; mv3dview.cpp's starts at 0x7EEF60. 0x7EE5C0 .. 0x7EEE00 are the template
**	copies the hash list of MeshSoundAnimClass pointers (7 buckets) and the lists bring: HashListClass's destructor
**	(0x7EE8A0), Find (0x7EEBD0), Remove (0x7EEC20), the node's constructor (0x7EED40), Add (0x7EEE00) and the List
**	tables 0xB079F4 / 0xB079F8. Whether the hash list is Movie3DSoundClass's base or its first member the bytes do
**	not tell (both forms compile every function the same); the base is kept. asserts.txt's 'movie3d.ini' for this
**	file is mv3dview.cpp's 0x7EEF90: no function here names the file.
**
**	The constructor's lookup goes through 0x7EE830, which VC6 inlines there (a later definition in the file), and
**	the sound's settings through MeshSoundClass's inline setters give the client's nested expansions (SB 2026-12-04;
**	they replaced B10's dead reads and its inline_depth(0) device). 0x7EE5C0 / 0x7EEAD0 (the two List destructors), their deleting 0x7EEAA0 / 0x7EEBA0 and the node's
**	0x7EED80 / 0x7EEDB0 are compiled byte-identical and tie with other files' copies (objmatch 'multiple'): they are
**	credited by their symbols_named.json rows (the unwind funclets of 0x7EE340 / 0x7EE8A0 and the tables, O5
**	2026-11-12). 0x7EED40 and 0x7EEE00 come with 0x7EDCB0's Add(record, key).
*/
