// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\shared\avatar_desc.cpp (client 0x4BEB50-0x4C45B0)
**	AvatarDescriptionClass (avatar_desc.h), partly rebuilt: the constructors, the wire and key/value slots,
**	Clear. The asserted loader 0x4C05D0 and the rest of the window are not yet (notes at the end). */

#include "kv_encoder_base.h"	// the typed adds (D104)
#include "kv_encoder.h"
#include "avatar_desc.h"
#include "auxdata\linearbu.h"
#include "kv_encoder.h"
#include <stdio.h>
#include <string.h>
#include "g_assert.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\point.h"
#include "shared/kv_acc_array.h"
INIClass AvatarDescriptionClass::AvatarDefinitions;	// 0xBE55D8  // NAME 2: avatardef.ini (initialiser 0x4BE970, before the constructors; atexit 0x4BE9A0 guarded: a static member)
// 0x4BE9D0 a name with its first letter upper case and the rest lower case, cut to 16 characters
std::string Unknown_4BE9D0(const char *name)	// NAME 1 neutral [name 2]: a description in unknown_4be9d0.h, no client name
{
	char buffer[64];  // NAME 2 builder
	int count = strlen(name);  // NAME 2 builder
	int length = (count < 16) ? count : 16;  // NAME 2 builder
	for (int i = 0; i < length; i++) {  // NAME 2 builder
		if (i == 0) {
			buffer[i] = toupper(name[i]);
		} else {
			buffer[i] = tolower(name[i]);
		}
	}
	buffer[length] = 0;
	std::string result(buffer);  // NAME 2 builder
	return result;
}

// 0x4BEB50
AvatarDescriptionClass::AvatarDescriptionClass()
{
	Clear(AVATAR_TYPE_PLAYER);
	Load_Defaults(AVATAR_TYPE_PLAYER, 0);
}

// 0x4BEBF0
AvatarDescriptionClass::AvatarDescriptionClass(int type, int profession, int gender)
{
	Clear(AVATAR_TYPE_PLAYER);
	Race = type;
	Profession = profession;
	Gender = gender;
	Avatar_Version = 2;
	Load_Defaults(AVATAR_TYPE_PLAYER, 0);
}

// 0x4BECC0
AvatarDescriptionClass::AvatarDescriptionClass(int type, const char *name)
{
	Clear(type);
	Avatar_Version = 2;
	Load_Defaults(type, name);
}

// 0x4BED80
AvatarDescriptionClass::AvatarDescriptionClass(const AvatarDescriptionClass &that)
{
	memcpy(First_Name, that.First_Name, sizeof(First_Name));
	memcpy(Last_Name, that.Last_Name, sizeof(Last_Name));
	Avatar_Type = that.Avatar_Type;
	Unknown0C = that.Unknown0C;
	Avatar_Version = that.Avatar_Version;
	Race = that.Race;
	Profession = that.Profession;
	Gender = that.Gender;
	Mood_Type = that.Mood_Type;
	Personality = that.Personality;
	NLP = that.NLP;
	Body_Type = that.Body_Type;
	Pants_Type = that.Pants_Type;
	Head_Type = that.Head_Type;
	Hair_Num = that.Hair_Num;
	Ear_Num = that.Ear_Num;
	Goggle_Num = that.Goggle_Num;
	Beard_Num = that.Beard_Num;
	Weapon_Hip_Num = that.Weapon_Hip_Num;
	Weapon_Unique_Num = that.Weapon_Unique_Num;
	Weapon_Back_Num = that.Weapon_Back_Num;
	Head_Texture_Num = that.Head_Texture_Num;
	Tattoo_Texture_Num = that.Tattoo_Texture_Num;
	Tattoo_Offset = that.Tattoo_Offset;
	Hair_Color = that.Hair_Color;
	Beard_Color = that.Beard_Color;
	Eye_Color = that.Eye_Color;
	Skin_Color = that.Skin_Color;
	Shirt_Primary_Color = that.Shirt_Primary_Color;
	Shirt_Secondary_Color = that.Shirt_Secondary_Color;
	Pants_Primary_Color = that.Pants_Primary_Color;
	Pants_Secondary_Color = that.Pants_Secondary_Color;
	Shirt_Primary_Metal = that.Shirt_Primary_Metal;
	Shirt_Secondary_Metal = that.Shirt_Secondary_Metal;
	Pants_Primary_Metal = that.Pants_Primary_Metal;
	Pants_Secondary_Metal = that.Pants_Secondary_Metal;
	Skeleton = that.Skeleton;
	memcpy(Body_Weight, that.Body_Weight, sizeof(Body_Weight));
	memcpy(Head_Weight, that.Head_Weight, sizeof(Head_Weight));
}

// 0x4BF260
bool AvatarDescriptionClass::Write(LinearBuffer *buffer)
{
	buffer->Write(First_Name, sizeof(First_Name));
	buffer->Write(Last_Name, sizeof(Last_Name));
	buffer->Write(&Avatar_Type, 4);
	buffer->Write(&Unknown0C, 1);
	buffer->Write(&Avatar_Version, 1);
	buffer->Write(&Race, 4);
	buffer->Write(&Profession, 4);
	buffer->Write(&Gender, 4);
	buffer->Write(&Mood_Type, 4);
	buffer->Write(&Personality, 1);
	buffer->Write(&NLP, 1);
	buffer->Write(&Body_Type, 1);
	buffer->Write(&Pants_Type, 1);
	buffer->Write(&Head_Type, 1);
	buffer->Write(&Hair_Num, 1);
	buffer->Write(&Ear_Num, 1);
	buffer->Write(&Goggle_Num, 1);
	buffer->Write(&Beard_Num, 1);
	buffer->Write(&Weapon_Hip_Num, 1);
	buffer->Write(&Weapon_Unique_Num, 1);
	buffer->Write(&Weapon_Back_Num, 1);
	buffer->Write(&Head_Texture_Num, 1);
	buffer->Write(&Tattoo_Texture_Num, 1);
	buffer->Write(&Tattoo_Offset, 12);
	buffer->Write(&Hair_Color, 12);
	buffer->Write(&Beard_Color, 12);
	buffer->Write(&Eye_Color, 12);
	buffer->Write(&Skin_Color, 12);
	buffer->Write(&Shirt_Primary_Color, 12);
	buffer->Write(&Shirt_Secondary_Color, 12);
	buffer->Write(&Pants_Primary_Color, 12);
	buffer->Write(&Pants_Secondary_Color, 12);
	buffer->Write(&Shirt_Primary_Metal, 4);
	buffer->Write(&Shirt_Secondary_Metal, 4);
	buffer->Write(&Pants_Primary_Metal, 4);
	buffer->Write(&Pants_Secondary_Metal, 4);
	buffer->Write_Str(Skeleton.c_str());
	int i;
	for (i = 0; i < NUM_MORPH_WEIGHTS; i++) {
		buffer->Write(&Body_Weight[i], 4);
	}
	for (i = 0; i < NUM_MORPH_WEIGHTS; i++) {
		buffer->Write(&Head_Weight[i], 4);
	}
	return(true);
}


// 0x4BF550
bool AvatarDescriptionClass::Read(LinearBuffer *buffer) {
	buffer->Read(First_Name, sizeof(First_Name));
	buffer->Read(Last_Name, sizeof(Last_Name));
	buffer->Read(&Avatar_Type, 4);
	buffer->Read(&Unknown0C, 1);
	buffer->Read(&Avatar_Version, 1);
	buffer->Read(&Race, 4);
	buffer->Read(&Profession, 4);
	buffer->Read(&Gender, 4);
	buffer->Read(&Mood_Type, 4);
	buffer->Read(&Personality, 1);
	buffer->Read(&NLP, 1);
	buffer->Read(&Body_Type, 1);
	buffer->Read(&Pants_Type, 1);
	buffer->Read(&Head_Type, 1);
	buffer->Read(&Hair_Num, 1);
	buffer->Read(&Ear_Num, 1);
	buffer->Read(&Goggle_Num, 1);
	buffer->Read(&Beard_Num, 1);
	buffer->Read(&Weapon_Hip_Num, 1);
	buffer->Read(&Weapon_Unique_Num, 1);
	buffer->Read(&Weapon_Back_Num, 1);
	buffer->Read(&Head_Texture_Num, 1);
	buffer->Read(&Tattoo_Texture_Num, 1);
	buffer->Read(&Tattoo_Offset, 12);
	buffer->Read(&Hair_Color, 12);
	buffer->Read(&Beard_Color, 12);
	buffer->Read(&Eye_Color, 12);
	buffer->Read(&Skin_Color, 12);
	buffer->Read(&Shirt_Primary_Color, 12);
	buffer->Read(&Shirt_Secondary_Color, 12);
	buffer->Read(&Pants_Primary_Color, 12);
	buffer->Read(&Pants_Secondary_Color, 12);
	buffer->Read(&Shirt_Primary_Metal, 4);
	buffer->Read(&Shirt_Secondary_Metal, 4);
	buffer->Read(&Pants_Primary_Metal, 4);
	buffer->Read(&Pants_Secondary_Metal, 4);
	char *text = buffer->Read_String();
	Skeleton = text;
	delete text;

	std::pair<int, float *> weights(NUM_MORPH_WEIGHTS, Body_Weight);  // NAME 2 builder [weights]: count remaining and next weight to read
	for (; weights.first > 0; --weights.first) {
		buffer->Read(weights.second, sizeof(float));
		std::advance(weights.second, 1);
	}
	weights.first = NUM_MORPH_WEIGHTS;
	weights.second = Head_Weight;
	for (; weights.first > 0; --weights.first) {
		buffer->Read(weights.second, sizeof(float));
		std::advance(weights.second, 1);
	}
	return(true);
}

// 0x4BF910
int AvatarDescriptionClass::Get_Encoded_Size()
{
	return(Skeleton.length() + 0xF1);
}

// 0x4BF930
bool AvatarDescriptionClass::Write_Short(LinearBuffer *buffer)
{
	buffer->Write(First_Name, sizeof(First_Name));
	buffer->Write(Last_Name, sizeof(Last_Name));
	buffer->Write(&Avatar_Type, 4);
	buffer->Write(&Avatar_Version, 1);
	buffer->Write(&Race, 4);
	buffer->Write(&Profession, 4);
	buffer->Write(&Gender, 4);
	buffer->Write(&Mood_Type, 4);
	buffer->Write(&Personality, 1);
	buffer->Write(&NLP, 1);
	buffer->Write(&Body_Type, 1);
	buffer->Write(&Pants_Type, 1);
	buffer->Write(&Head_Type, 1);
	buffer->Write(&Hair_Num, 1);
	buffer->Write(&Ear_Num, 1);
	buffer->Write(&Goggle_Num, 1);
	buffer->Write(&Beard_Num, 1);
	buffer->Write(&Weapon_Hip_Num, 1);
	buffer->Write(&Weapon_Unique_Num, 1);
	buffer->Write(&Weapon_Back_Num, 1);
	buffer->Write(&Head_Texture_Num, 1);
	buffer->Write(&Tattoo_Texture_Num, 1);
	buffer->Write(&Tattoo_Offset, 12);
	buffer->Write(&Hair_Color, 12);
	buffer->Write(&Beard_Color, 12);
	buffer->Write(&Eye_Color, 12);
	buffer->Write(&Skin_Color, 12);
	buffer->Write(&Shirt_Primary_Color, 12);
	buffer->Write(&Shirt_Secondary_Color, 12);
	buffer->Write(&Pants_Primary_Color, 12);
	buffer->Write(&Pants_Secondary_Color, 12);
	buffer->Write(&Shirt_Primary_Metal, 4);
	buffer->Write(&Shirt_Secondary_Metal, 4);
	buffer->Write(&Pants_Primary_Metal, 4);
	buffer->Write(&Pants_Secondary_Metal, 4);
	int i;
	for (i = 0; i < NUM_MORPH_WEIGHTS; i++) {
		buffer->Write(&Body_Weight[i], 4);
	}
	for (i = 0; i < NUM_MORPH_WEIGHTS; i++) {
		buffer->Write(&Head_Weight[i], 4);
	}
	return(true);
}

// 0x4BFBF0
bool AvatarDescriptionClass::Read_Short(LinearBuffer *buffer)
{
	buffer->Read(First_Name, sizeof(First_Name));
	buffer->Read(Last_Name, sizeof(Last_Name));
	buffer->Read(&Avatar_Type, 4);
	buffer->Read(&Avatar_Version, 1);
	buffer->Read(&Race, 4);
	buffer->Read(&Profession, 4);
	buffer->Read(&Gender, 4);
	buffer->Read(&Mood_Type, 4);
	buffer->Read(&Personality, 1);
	buffer->Read(&NLP, 1);
	buffer->Read(&Body_Type, 1);
	buffer->Read(&Pants_Type, 1);
	buffer->Read(&Head_Type, 1);
	buffer->Read(&Hair_Num, 1);
	buffer->Read(&Ear_Num, 1);
	buffer->Read(&Goggle_Num, 1);
	buffer->Read(&Beard_Num, 1);
	buffer->Read(&Weapon_Hip_Num, 1);
	buffer->Read(&Weapon_Unique_Num, 1);
	buffer->Read(&Weapon_Back_Num, 1);
	buffer->Read(&Head_Texture_Num, 1);
	buffer->Read(&Tattoo_Texture_Num, 1);
	buffer->Read(&Tattoo_Offset, 12);
	buffer->Read(&Hair_Color, 12);
	buffer->Read(&Beard_Color, 12);
	buffer->Read(&Eye_Color, 12);
	buffer->Read(&Skin_Color, 12);
	buffer->Read(&Shirt_Primary_Color, 12);
	buffer->Read(&Shirt_Secondary_Color, 12);
	buffer->Read(&Pants_Primary_Color, 12);
	buffer->Read(&Pants_Secondary_Color, 12);
	buffer->Read(&Shirt_Primary_Metal, 4);
	buffer->Read(&Shirt_Secondary_Metal, 4);
	buffer->Read(&Pants_Primary_Metal, 4);
	buffer->Read(&Pants_Secondary_Metal, 4);
	int i;
	for (i = 0; i < NUM_MORPH_WEIGHTS; i++) {
		buffer->Read(&Body_Weight[i], 4);
	}
	for (i = 0; i < NUM_MORPH_WEIGHTS; i++) {
		buffer->Read(&Head_Weight[i], 4);
	}
	return(true);
}

// 0x4BFEB0
int AvatarDescriptionClass::Get_Short_Size()
{
	return(0xEF);
}

// 0x4BFED0
void AvatarDescriptionClass::Add_Pairs(KVEncoderClass *object)  // NAME 5 thunk probable [object 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
{
	KVEncoderClass *visitor = object;

	visitor->Add(0x3FF, "avatar_first_name", First_Name, sizeof(First_Name));
	visitor->Add(0x3FF, "avatar_last_name", Last_Name, sizeof(Last_Name));
	visitor->Add_Pointer(0x3FF, "avatar_type", &Avatar_Type);
	visitor->Add_Pointer(0x3FF, "avatar_version", &Avatar_Version);
	visitor->Add_Pointer(0x3FF, "race", &Race);
	visitor->Add_Pointer(0x3FF, "profession", &Profession);
	visitor->Add_Pointer(0x3FF, "gender", &Gender);
	visitor->Add_Pointer(0x3FF, "mood_type", &Mood_Type);
	visitor->Add_Pointer(0x3FF, "personality", &Personality);
	visitor->Add_Pointer(0x3FF, "nlp", &NLP);
	visitor->Add_Pointer(0x3FF, "body_type", &Body_Type);
	visitor->Add_Pointer(0x3FF, "pants_type", &Pants_Type);
	visitor->Add_Pointer(0x3FF, "head_type", &Head_Type);
	visitor->Add_Pointer(0x3FF, "hair_num", &Hair_Num);
	visitor->Add_Pointer(0x3FF, "ear_num", &Ear_Num);
	visitor->Add_Pointer(0x3FF, "goggle_num", &Goggle_Num);
	visitor->Add_Pointer(0x3FF, "beard_num", &Beard_Num);
	visitor->Add_Pointer(0x3FF, "weapon_hip_num", &Weapon_Hip_Num);
	visitor->Add_Pointer(0x3FF, "weapon_unique_num", &Weapon_Unique_Num);
	visitor->Add_Pointer(0x3FF, "weapon_back_num", &Weapon_Back_Num);
	visitor->Add_Pointer(0x3FF, "head_texture_num", &Head_Texture_Num);
	visitor->Add_Pointer(0x3FF, "tattoo_texture_num", &Tattoo_Texture_Num);
	visitor->Add_Pointer(0x3FF, "tattoo_offset", &Tattoo_Offset);
	visitor->Add_Pointer(0x3FF, "hair_color", &Hair_Color);
	visitor->Add_Pointer(0x3FF, "beard_color", &Beard_Color);
	visitor->Add_Pointer(0x3FF, "eye_color", &Eye_Color);
	visitor->Add_Pointer(0x3FF, "skin_color", &Skin_Color);
	visitor->Add_Pointer(0x3FF, "shirt_primary_color", &Shirt_Primary_Color);
	visitor->Add_Pointer(0x3FF, "shirt_secondary_color", &Shirt_Secondary_Color);
	visitor->Add_Pointer(0x3FF, "pants_primary_color", &Pants_Primary_Color);
	visitor->Add_Pointer(0x3FF, "pants_secondary_color", &Pants_Secondary_Color);
	visitor->Add_Pointer(0x3FF, "shirt_primary_metal", &Shirt_Primary_Metal);
	visitor->Add_Pointer(0x3FF, "shirt_secondary_metal", &Shirt_Secondary_Metal);
	visitor->Add_Pointer(0x3FF, "pants_primary_metal", &Pants_Primary_Metal);
	visitor->Add_Pointer(0x3FF, "pants_secondary_metal", &Pants_Secondary_Metal);
	((KVEncoderBaseClass *)visitor)->Add_String(0x3FF, "body_weight", Create_Array_Accessor(Body_Weight, 5, ','));
	((KVEncoderBaseClass *)visitor)->Add_String(0x3FF, "head_weight", Create_Array_Accessor(Head_Weight, 5, ','));
}

// 0x4C0310
void AvatarDescriptionClass::Clear(int type)
{
	Avatar_Type = type;
	Unknown0C = 0;
	Avatar_Version = 2;
	sprintf(First_Name, "player");
	sprintf(Last_Name, "");
	Race = 0;
	Profession = 0;
	Gender = 0;
	Mood_Type = 0;
	Personality = 0;
	NLP = 0;
	Body_Type = 0;
	Pants_Type = 0;
	Head_Type = 0;
	Hair_Num = 0;
	Ear_Num = 0;
	Goggle_Num = 0;
	Beard_Num = 0;
	Weapon_Hip_Num = 0;
	Weapon_Unique_Num = 0;
	Weapon_Back_Num = 0;
	Head_Texture_Num = 0;
	Tattoo_Texture_Num = 0;
	Tattoo_Offset.Set(0.0F, 0.0F, 1.0F);
	Hair_Color.Set(0.0F, 0.0F, 0.0F);
	Beard_Color.Set(0.0F, 0.0F, 0.0F);
	Eye_Color.Set(0.0F, 0.0F, 0.0F);
	Skin_Color.Set(0.0F, 0.0F, 0.0F);
	Shirt_Primary_Color.Set(0.0F, 0.0F, 0.0F);
	Shirt_Secondary_Color.Set(0.0F, 0.0F, 0.0F);
	Pants_Primary_Color.Set(0.0F, 0.0F, 0.0F);
	Pants_Secondary_Color.Set(0.0F, 0.0F, 0.0F);
	Shirt_Primary_Metal = -1;
	Shirt_Secondary_Metal = -1;
	Pants_Primary_Metal = -1;
	Pants_Secondary_Metal = -1;
	Skeleton = "";
	Body_Weight[0] = 1.0F;
	for (int i = 1; i < 5; i++) {
		Body_Weight[i] = 0.0F;
	}
	Head_Weight[0] = 1.0F;
	memset(&Head_Weight[1], 0, sizeof(Head_Weight) - sizeof(float));
}






// 0x4C0580
bool AvatarDescriptionClass::Is_Valid()
{
	return(Avatar_Type != 0);
}

// 0x4C05A0
void AvatarDescriptionClass::Reset()
{
	Avatar_Type = 0;
	Load_Defaults(0, 0);
}

#include "message.h"

// (AvatarDefinitions 0xBE55D8: defined at the top, AvatarDescriptionClass's static member)
static const char *GenderNames[] = { "male_", "female_" };	// 0xB73CC8  // NAME 3 agree qwen+sonnet; was AvatarGenderNames: what it holds
static const char *AvatarRaceNames[] = { "terran_", "jenquai_", "progen_" };	// 0xB73CD0  // NAME 2: what it holds
static const char *AvatarProfessionNames[] = { "warrior", "tradesman", "explorer", "default" };	// 0xB73CDC  // NAME 2: what it holds
static const char *AvatarSpecialNames[] = { "narrator", "npc" };	// 0xB73CEC  // NAME 3 agree qwen+sonnet; was AvatarOtherNames: what it holds














































































































































































// 0x4C05D0
void AvatarDescriptionClass::Load_Defaults(int type, const char *name)
{
	char section[64];

	if (!AvatarDefinitions.Is_Loaded()) {
		AvatarDefinitions.Load("avatardef.ini");
		if (!AvatarDefinitions.Is_Loaded()) {
			Message_Error("Avatar Descriptions", "", __FILE__, __LINE__, "avatardef.ini file not found");
			return;
		}
	}
	if (type == 0) {
		_snprintf(section, sizeof(section), "%s%s%s", GenderNames[Gender], AvatarRaceNames[Race], AvatarProfessionNames[Profession]);
	} else if (type == 1) {
		_snprintf(section, sizeof(section), "%s", AvatarSpecialNames[0]);
	} else if (type == 2 && name != NULL) {
		_snprintf(section, sizeof(section), "%s", name);
	} else {
		return;
	}
	if (AvatarDefinitions.Find_Section(section) == NULL) {
		return;
	}
	if (AvatarDefinitions.Find_Entry(section, "Gender") != NULL) {
		Gender = AvatarDefinitions.Get_Int(section, "Gender", 0);
	}
	if (AvatarDefinitions.Find_Entry(section, "BodyType") != NULL) {
		Body_Type = AvatarDefinitions.Get_Int(section, "BodyType", 0);
	}
	if (AvatarDefinitions.Find_Entry(section, "PantsType") != NULL) {
		Pants_Type = AvatarDefinitions.Get_Int(section, "PantsType", 0);
	}
	if (AvatarDefinitions.Find_Entry(section, "HeadType") != NULL) {
		Head_Type = AvatarDefinitions.Get_Int(section, "HeadType", 0);
	}
	if (AvatarDefinitions.Find_Entry(section, "HeadTextureNum") != NULL) {
		Head_Texture_Num = AvatarDefinitions.Get_Int(section, "HeadTextureNum", 0);
	}
	if (AvatarDefinitions.Find_Entry(section, "TattooTexture") != NULL) {
		Tattoo_Texture_Num = AvatarDefinitions.Get_Int(section, "TattooTexture", 0);
	}
	if (AvatarDefinitions.Find_Entry(section, "HairNum") != NULL) {
		Hair_Num = AvatarDefinitions.Get_Int(section, "HairNum", 0);
	}
	if (AvatarDefinitions.Find_Entry(section, "BeardNum") != NULL) {
		Beard_Num = AvatarDefinitions.Get_Int(section, "BeardNum", 0);
	}
	if (AvatarDefinitions.Find_Entry(section, "EarNum") != NULL) {
		Ear_Num = AvatarDefinitions.Get_Int(section, "EarNum", 0);
	}
	if (AvatarDefinitions.Find_Entry(section, "GoggleNum") != NULL) {
		Goggle_Num = AvatarDefinitions.Get_Int(section, "GoggleNum", 0);
	}
	if (AvatarDefinitions.Find_Entry(section, "BeardNum") != NULL) {
		Beard_Num = AvatarDefinitions.Get_Int(section, "BeardNum", 0);
	}
	if (AvatarDefinitions.Find_Entry(section, "Personality") != NULL) {
		Personality = AvatarDefinitions.Get_Int(section, "Personality", 0);
	}
	if (AvatarDefinitions.Find_Entry(section, "NLP") != NULL) {
		NLP = AvatarDefinitions.Get_Int(section, "NLP", 0);
	}
	TPoint3D<float> black(0.0F, 0.0F, 0.0F);
	if (AvatarDefinitions.Find_Entry(section, "HairColor") != NULL) {
		TPoint3D<float> color = AvatarDefinitions.Get_Point(section, "HairColor", black);
		Hair_Color.X = color.X;
		Hair_Color.Y = color.Y;
		Hair_Color.Z = color.Z;
		Beard_Color.X = color.X;
		Beard_Color.Y = color.Y;
		Beard_Color.Z = color.Z;
	}
	if (AvatarDefinitions.Find_Entry(section, "EyeColor") != NULL) {
		TPoint3D<float> color = AvatarDefinitions.Get_Point(section, "EyeColor", black);
		Eye_Color.X = color.X;
		Eye_Color.Y = color.Y;
		Eye_Color.Z = color.Z;
	}
	if (AvatarDefinitions.Find_Entry(section, "SkinColor") != NULL) {
		TPoint3D<float> color = AvatarDefinitions.Get_Point(section, "SkinColor", black);
		Skin_Color.X = color.X;
		Skin_Color.Y = color.Y;
		Skin_Color.Z = color.Z;
	}
	if (AvatarDefinitions.Find_Entry(section, "ShirtPrimaryColor") != NULL) {
		TPoint3D<float> color = AvatarDefinitions.Get_Point(section, "ShirtPrimaryColor", black);
		Shirt_Primary_Color.X = color.X;
		Shirt_Primary_Color.Y = color.Y;
		Shirt_Primary_Color.Z = color.Z;
	}
	if (AvatarDefinitions.Find_Entry(section, "ShirtSecondaryColor") != NULL) {
		TPoint3D<float> color = AvatarDefinitions.Get_Point(section, "ShirtSecondaryColor", black);
		Shirt_Secondary_Color.X = color.X;
		Shirt_Secondary_Color.Y = color.Y;
		Shirt_Secondary_Color.Z = color.Z;
	}
	if (AvatarDefinitions.Find_Entry(section, "PantsPrimaryColor") != NULL) {
		TPoint3D<float> color = AvatarDefinitions.Get_Point(section, "PantsPrimaryColor", black);
		Pants_Primary_Color.X = color.X;
		Pants_Primary_Color.Y = color.Y;
		Pants_Primary_Color.Z = color.Z;
	}
	if (AvatarDefinitions.Find_Entry(section, "PantsSecondaryColor") != NULL) {
		TPoint3D<float> color = AvatarDefinitions.Get_Point(section, "PantsSecondaryColor", black);
		Pants_Secondary_Color.X = color.X;
		Pants_Secondary_Color.Y = color.Y;
		Pants_Secondary_Color.Z = color.Z;
	}
	if (AvatarDefinitions.Find_Entry(section, "TattooOffset") != NULL) {
		TPoint3D<float> color = AvatarDefinitions.Get_Point(section, "TattooOffset", black);
		Tattoo_Offset.X = color.X;
		Tattoo_Offset.Y = color.Y;
		Tattoo_Offset.Z = color.Z;
	}
	if (AvatarDefinitions.Find_Entry(section, "ShirtPrimaryMetal") != NULL) {
		Shirt_Primary_Metal = AvatarDefinitions.Get_Int(section, "ShirtPrimaryMetal", -1);
	}
	if (AvatarDefinitions.Find_Entry(section, "ShirtSecondaryMetal") != NULL) {
		Shirt_Secondary_Metal = AvatarDefinitions.Get_Int(section, "ShirtSecondaryMetal", -1);
	}
	if (AvatarDefinitions.Find_Entry(section, "PantsPrimaryMetal") != NULL) {
		Pants_Primary_Metal = AvatarDefinitions.Get_Int(section, "PantsPrimaryMetal", -1);
	}
	if (AvatarDefinitions.Find_Entry(section, "PantsSecondaryMetal") != NULL) {
		Pants_Secondary_Metal = AvatarDefinitions.Get_Int(section, "PantsSecondaryMetal", -1);
	}
	if (AvatarDefinitions.Find_Entry(section, "Skeleton") == NULL) {
		return;
	}
	char skeleton[256];
	AvatarDefinitions.Get_String(section, "Skeleton", "", skeleton, 0xFF);
	Skeleton = skeleton;
}


#include "unknown_4be9d0.h"	// 0x4BE9D0, a name turned into another (kv_util.cpp's run)
#include "unknown_4a1590.h"

// 0x4C1020
std::string AvatarDescriptionClass::Get_Full_Name() const
{
	std::string name;
	Get_Full_Name(name);
	return(name);
}

// 0x4C1200
std::string &AvatarDescriptionClass::Get_Full_Name(std::string &name) const
{
	name = First_Name;
	if (Last_Name[0] != 0) {
		name += " ";
		name += Last_Name;
	}
	return(name);
}

// 0x4C1460
void AvatarDescriptionClass::Set_First_Name(const char *name, bool convert)
{
	std::string text;
	if (convert) {
		text = Unknown_4BE9D0(name);
	} else {
		text = name;
	}
	Safe_Strncpy(First_Name, sizeof(First_Name), text.c_str());
}

// 0x4C15F0
void AvatarDescriptionClass::Set_Last_Name(const char *name, bool convert)
{
	std::string text;
	if (convert) {
		text = Unknown_4BE9D0(name);
	} else {
		text = name;
	}
	Safe_Strncpy(Last_Name, sizeof(Last_Name), text.c_str());
}

// 0x4C1780
Vector3 AvatarDescriptionClass::Get_Body_Morph_Target(int morph)  // NAME 5 thunk probable [morph 2]
{
	const char *names[5] = { "normal", "short_skinny", "short_fat", "tall_fat", "tall_skinny" };
	Vector3 result(1.0F, 1.0F, 1.0F);
	char section[64];

	if (!AvatarDefinitions.Is_Loaded() || morph < 1 || morph > 4) {
		return Vector3(1.0F, 1.0F, 1.0F);
	}
	_snprintf(section, sizeof(section), "%s%smorph", GenderNames[Gender], AvatarRaceNames[Race]);
	if (AvatarDefinitions.Find_Section(section) != NULL) {
		const char *entry = names[morph];
		TPoint3D<float> one(1.0F, 1.0F, 1.0F);
		if (AvatarDefinitions.Find_Entry(section, entry) != NULL) {
			TPoint3D<float> point = AvatarDefinitions.Get_Point(section, entry, one);
			result.X = point.X;
			result.Y = point.Y;
			result.Z = point.Z;
		}
	}
	return result;
}

// 0x4C1930
Vector3 AvatarDescriptionClass::Get_Head_Morph_Target(int morph)  // NAME 5 thunk probable [morph 2]
{
	const char *names[5] = { "normal", "short_narrow", "short_wide", "long_wide", "long_narrow" };
	Vector3 result(1.0F, 1.0F, 1.0F);
	char section[64];

	if (!AvatarDefinitions.Is_Loaded() || morph < 1 || morph > 4) {
		return Vector3(1.0F, 1.0F, 1.0F);
	}
	_snprintf(section, sizeof(section), "%s%smorph", GenderNames[Gender], AvatarRaceNames[Race]);
	if (AvatarDefinitions.Find_Section(section) != NULL) {
		const char *entry = names[morph];
		TPoint3D<float> one(1.0F, 1.0F, 1.0F);
		if (AvatarDefinitions.Find_Entry(section, entry) != NULL) {
			TPoint3D<float> point = AvatarDefinitions.Get_Point(section, entry, one);
			result.Y = point.X;
			result.Z = point.Y;
		}
	}
	return result;
}

// 0x4C1AC0
void AvatarDescriptionClass::Get_Facial_Feature(bool &movable, int &scale)
{
	char section[64];

	movable = false;
	scale = 1;
	if (AvatarDefinitions.Is_Loaded()) {
		_snprintf(section, sizeof(section), "FacialFeature-%02d", Tattoo_Texture_Num);
		if (AvatarDefinitions.Find_Section(section) != NULL) {
			movable = AvatarDefinitions.Get_Bool(section, "Movable", false);
			scale = AvatarDefinitions.Get_Int(section, "Scale", 1);
		}
	}
}

// 0x4C1B80
Vector2 AvatarDescriptionClass::Get_Hair_Offset()
{
	Vector2 result(0.5F, 0.5F);
	char section[64];

	if (AvatarDefinitions.Is_Loaded()) {
		_snprintf(section, sizeof(section), "%s%s%s", GenderNames[Gender], AvatarRaceNames[Race], AvatarProfessionNames[Profession]);
		TPoint2D<float> half(0.5F, 0.5F);
		if (AvatarDefinitions.Find_Entry(section, "HairOffset") != NULL) {
			TPoint2D<float> point = AvatarDefinitions.Get_Point(section, "HairOffset", half);
			result.X = point.X;
			result.Y = point.Y;
		}
	}
	return(result);
}

// 0x4C1CA0
Vector2 AvatarDescriptionClass::Get_Skin_Offset()
{
	Vector2 result(0.5F, 0.5F);
	char section[64];

	if (AvatarDefinitions.Is_Loaded()) {
		_snprintf(section, sizeof(section), "%s%s%s", GenderNames[Gender], AvatarRaceNames[Race], AvatarProfessionNames[Profession]);
		TPoint2D<float> half(0.5F, 0.5F);
		if (AvatarDefinitions.Find_Entry(section, "SkinOffset") != NULL) {
			TPoint2D<float> point = AvatarDefinitions.Get_Point(section, "SkinOffset", half);
			result.X = point.X;
			result.Y = point.Y;
		}
	}
	return(result);
}

// 0x4C1DC0
Vector2 AvatarDescriptionClass::Get_Eye_Offset()
{
	Vector2 result(0.5F, 0.5F);
	char section[64];

	if (AvatarDefinitions.Is_Loaded()) {
		_snprintf(section, sizeof(section), "%s%s%s", GenderNames[Gender], AvatarRaceNames[Race], AvatarProfessionNames[Profession]);
		TPoint2D<float> half(0.5F, 0.5F);
		if (AvatarDefinitions.Find_Entry(section, "EyeOffset") != NULL) {
			TPoint2D<float> point = AvatarDefinitions.Get_Point(section, "EyeOffset", half);
			result.X = point.X;
			result.Y = point.Y;
		}
	}
	return(result);
}

// 0x4C1EE0
Vector2 AvatarDescriptionClass::Get_Shirt_Primary_Offset()
{
	Vector2 result(0.5F, 0.5F);
	char section[64];

	if (AvatarDefinitions.Is_Loaded()) {
		_snprintf(section, sizeof(section), "%s%s%s", GenderNames[Gender], AvatarRaceNames[Race], AvatarProfessionNames[Profession]);
		TPoint2D<float> half(0.5F, 0.5F);
		if (AvatarDefinitions.Find_Entry(section, "ShirtPrimaryOffset") != NULL) {
			TPoint2D<float> point = AvatarDefinitions.Get_Point(section, "ShirtPrimaryOffset", half);
			result.X = point.X;
			result.Y = point.Y;
		}
	}
	return(result);
}

// 0x4C2000
Vector2 AvatarDescriptionClass::Get_Shirt_Secondary_Offset()
{
	Vector2 result(0.5F, 0.5F);
	char section[64];

	if (AvatarDefinitions.Is_Loaded()) {
		_snprintf(section, sizeof(section), "%s%s%s", GenderNames[Gender], AvatarRaceNames[Race], AvatarProfessionNames[Profession]);
		TPoint2D<float> half(0.5F, 0.5F);
		if (AvatarDefinitions.Find_Entry(section, "ShirtSecondaryOffset") != NULL) {
			TPoint2D<float> point = AvatarDefinitions.Get_Point(section, "ShirtSecondaryOffset", half);
			result.X = point.X;
			result.Y = point.Y;
		}
	}
	return(result);
}

// 0x4C2120
Vector2 AvatarDescriptionClass::Get_Pants_Primary_Offset()
{
	Vector2 result(0.5F, 0.5F);
	char section[64];

	if (AvatarDefinitions.Is_Loaded()) {
		_snprintf(section, sizeof(section), "%s%s%s", GenderNames[Gender], AvatarRaceNames[Race], AvatarProfessionNames[Profession]);
		TPoint2D<float> half(0.5F, 0.5F);
		if (AvatarDefinitions.Find_Entry(section, "PantsPrimaryOffset") != NULL) {
			TPoint2D<float> point = AvatarDefinitions.Get_Point(section, "PantsPrimaryOffset", half);
			result.X = point.X;
			result.Y = point.Y;
		}
	}
	return(result);
}

// 0x4C2240
Vector2 AvatarDescriptionClass::Get_Pants_Secondary_Offset()
{
	Vector2 result(0.5F, 0.5F);
	char section[64];

	if (AvatarDefinitions.Is_Loaded()) {
		_snprintf(section, sizeof(section), "%s%s%s", GenderNames[Gender], AvatarRaceNames[Race], AvatarProfessionNames[Profession]);
		TPoint2D<float> half(0.5F, 0.5F);
		if (AvatarDefinitions.Find_Entry(section, "PantsSecondaryOffset") != NULL) {
			TPoint2D<float> point = AvatarDefinitions.Get_Point(section, "PantsSecondaryOffset", half);
			result.X = point.X;
			result.Y = point.Y;
		}
	}
	return(result);
}

// 0x4C2360
void AvatarDescriptionClass::Save_Defaults(const Vector2 *offsets)
{
	char section[64];
	TPoint3D<float> color;
	TPoint2D<float> uv;

	_snprintf(section, sizeof(section), "%s%s%s", GenderNames[Gender], AvatarRaceNames[Race], AvatarProfessionNames[Profession]);
	if (AvatarDefinitions.Find_Section(section) != NULL) {
		AvatarDefinitions.Put_Int(section, "Gender", Gender);
		AvatarDefinitions.Put_Int(section, "BodyType", Body_Type);
		AvatarDefinitions.Put_Int(section, "PantsType", Pants_Type);
		AvatarDefinitions.Put_Int(section, "HeadType", Head_Type);
		AvatarDefinitions.Put_Int(section, "HeadTextureNum", Head_Texture_Num);
		AvatarDefinitions.Put_Int(section, "TattooTextureNum", Tattoo_Texture_Num);
		AvatarDefinitions.Put_Int(section, "HairNum", Hair_Num);
		AvatarDefinitions.Put_Int(section, "BeardNum", Beard_Num);
		AvatarDefinitions.Put_Int(section, "EarNum", Ear_Num);
		AvatarDefinitions.Put_Int(section, "GoggleNum", Goggle_Num);
		AvatarDefinitions.Put_Int(section, "BeardNum", Beard_Num);
		color.X = Hair_Color.X;
		color.Y = Hair_Color.Y;
		color.Z = Hair_Color.Z;
		AvatarDefinitions.Put_Point(section, "HairColor", color);
		color.X = Eye_Color.X;
		color.Y = Eye_Color.Y;
		color.Z = Eye_Color.Z;
		AvatarDefinitions.Put_Point(section, "EyeColor", color);
		color.X = Skin_Color.X;
		color.Y = Skin_Color.Y;
		color.Z = Skin_Color.Z;
		AvatarDefinitions.Put_Point(section, "SkinColor", color);
		color.X = Shirt_Primary_Color.X;
		color.Y = Shirt_Primary_Color.Y;
		color.Z = Shirt_Primary_Color.Z;
		AvatarDefinitions.Put_Point(section, "ShirtPrimaryColor", color);
		color.X = Shirt_Secondary_Color.X;
		color.Y = Shirt_Secondary_Color.Y;
		color.Z = Shirt_Secondary_Color.Z;
		AvatarDefinitions.Put_Point(section, "ShirtSecondaryColor", color);
		color.X = Pants_Primary_Color.X;
		color.Y = Pants_Primary_Color.Y;
		color.Z = Pants_Primary_Color.Z;
		AvatarDefinitions.Put_Point(section, "PantsPrimaryColor", color);
		color.X = Pants_Secondary_Color.X;
		color.Y = Pants_Secondary_Color.Y;
		color.Z = Pants_Secondary_Color.Z;
		AvatarDefinitions.Put_Point(section, "PantsSecondaryColor", color);
		color.X = Tattoo_Offset.X;
		color.Y = Tattoo_Offset.Y;
		color.Z = Tattoo_Offset.Z;
		AvatarDefinitions.Put_Point(section, "TattooOffset", color);
		AvatarDefinitions.Put_Int(section, "ShirtPrimaryMetal", Shirt_Primary_Metal);
		AvatarDefinitions.Put_Int(section, "ShirtSecondaryMetal", Shirt_Secondary_Metal);
		AvatarDefinitions.Put_Int(section, "PantsPrimaryMetal", Pants_Primary_Metal);
		AvatarDefinitions.Put_Int(section, "PantsSecondaryMetal", Pants_Secondary_Metal);
		uv.X = offsets[0].X;
		uv.Y = 1.0 - offsets[0].Y;
		AvatarDefinitions.Put_Point(section, "HairOffset", TPoint3D<float>(uv));
		uv.X = offsets[1].X;
		uv.Y = 1.0 - offsets[1].Y;
		AvatarDefinitions.Put_Point(section, "EyeOffset", TPoint3D<float>(uv));
		uv.X = offsets[2].X;
		uv.Y = 1.0 - offsets[2].Y;
		AvatarDefinitions.Put_Point(section, "SkinOffset", TPoint3D<float>(uv));
		uv.X = offsets[3].X;
		uv.Y = 1.0 - offsets[3].Y;
		AvatarDefinitions.Put_Point(section, "ShirtPrimaryOffset", TPoint3D<float>(uv));
		uv.X = offsets[4].X;
		uv.Y = 1.0 - offsets[4].Y;
		AvatarDefinitions.Put_Point(section, "ShirtSecondaryOffset", TPoint3D<float>(uv));
		uv.X = offsets[5].X;
		uv.Y = 1.0 - offsets[5].Y;
		AvatarDefinitions.Put_Point(section, "PantsPrimaryOffset", TPoint3D<float>(uv));
		uv.X = offsets[6].X;
		uv.Y = 1.0 - offsets[6].Y;
		AvatarDefinitions.Put_Point(section, "PantsSecondaryOffset", TPoint3D<float>(uv));
		AvatarDefinitions.Put_String(section, "Skeleton", Skeleton.c_str());
		AvatarDefinitions.Put_Float(section, "BodyWeight0", Body_Weight[0]);
		AvatarDefinitions.Put_Float(section, "BodyWeight1", Body_Weight[1]);
		AvatarDefinitions.Put_Float(section, "BodyWeight2", Body_Weight[2]);
		AvatarDefinitions.Put_Float(section, "BodyWeight3", Body_Weight[3]);
		AvatarDefinitions.Put_Float(section, "BodyWeight4", Body_Weight[4]);
		AvatarDefinitions.Put_Float(section, "HeadWeight0", Head_Weight[0]);
		AvatarDefinitions.Put_Float(section, "HeadWeight1", Head_Weight[1]);
		AvatarDefinitions.Put_Float(section, "HeadWeight2", Head_Weight[2]);
		AvatarDefinitions.Put_Float(section, "HeadWeight3", Head_Weight[3]);
		AvatarDefinitions.Put_Float(section, "HeadWeight4", Head_Weight[4]);
	}
	AvatarDefinitions.Save("avatardef.ini");
}

// 0x4C2BB0
void AvatarDescriptionClass::Upgrade()
{
	if (Avatar_Version != 2 && Avatar_Type == 0) {
		Head_Type = 0;
		int value = Hair_Num;
		Hair_Num = value < 6 ? value : 6;
		value = Goggle_Num;
		Goggle_Num = value < 4 ? value : 4;
		value = Ear_Num;
		Ear_Num = value < 4 ? value : 4;
		value = Hair_Num;
		Head_Texture_Num = value < 2 ? value : 2;
		Hair_Num = value < 5 ? value : 5;
		AvatarDescriptionClass *defaults = new AvatarDescriptionClass(Race, Profession, Gender);
		Shirt_Primary_Color = defaults->Shirt_Primary_Color;
		Shirt_Secondary_Color = defaults->Shirt_Secondary_Color;
		Pants_Primary_Color = defaults->Pants_Primary_Color;
		Pants_Secondary_Color = defaults->Pants_Secondary_Color;
		Skin_Color = defaults->Skin_Color;
		delete defaults;
		Avatar_Version = 2;
	}
}

// 0x4C2DC0
void AvatarDescriptionClass::Convert_Names()
{
	_snprintf(First_Name, sizeof(First_Name), "%s", Unknown_4BE9D0(First_Name).c_str());
	_snprintf(Last_Name, sizeof(Last_Name), "%s", Unknown_4BE9D0(Last_Name).c_str());
}

// unknown_strconv.cpp's char conversions are strconv_lib.h's (0x4A32E0 / 0x4A3310); the pair's type name is this
// object's (0x4C3F00), as Type_Name(int) (the pair's 0x4C3D10) is strconv_lib.h's

// (Type_Name(char), the pair's 0x4C3F00, is strconv_lib.h's with its siblings)



// 0x4C2EB0 / 0x4C2FE0: KVEncoderBaseClass::Add_Pointer<int> / <char>, kv_encoder_base.h's member template
// instanced here; the pairs' and accessors' bodies follow as this object's template instances: int
// 0x4C3C50-0x4C3E00 and 0x4C4030 / 0x4C40E0 / 0x4C4290, char 0x4C3E40-0x4C3FF0, 0x4C4110 / 0x4C41C0 / 0x4C42E0

/*
**	Reconstruction notes
**
**	Not rebuilt yet (the assert 'strchr(buffer, Separator) == 0' is in the window's parser): the
**	window's other functions 0x4C1020-0x4C45B0 (the INI sections' parser, '[%s]%s' / 'Name = %s%s').
**	The typed adds 0x4C2EB0 / 0x4C2FE0 are KVEncoderBaseClass::Add_Pointer's instances, compiled here
**	(0x4F6750 calls the int one too; the Vector3 keys call kv_encoder.cpp's plain Vector3 add: this object has
**	no Vector3 pair instance); their pair and accessor template
**	instances follow (0x4C3C50-0x4C4330). The array accessor's Get 0x4C32D0 / Set 0x4C34D0 are a plain
**	float class's (kv_acc_array.h's notes: npos read from memory).
**	Get_Facial_Feature's section is 'FacialFeature-%02d' (0x4C1AEC pushes 0xB742BC) (relocaudit.py, run 2026-11-21 PRESET).
*/
