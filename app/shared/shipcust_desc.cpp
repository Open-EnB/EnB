// Earth & Beyond client (reconstruction)
/*
**	Original location: e:\build\beta\G\app\shared\shipcust_desc.cpp (client 0x4F6160-0x4F9740)
**	ShipCustomizationDesc (shipcust_desc.h), partly rebuilt: the race and profession setters, the wire
**	and key/value slots of the description, its parts and their settings. */
#include "kv_encoder_base.h"
#include "kv_encoder.h"
// (shipcust_desc.h declares the metal pair's converters for every file: no guard macro)
#include "shipcust_desc.h"
#include "auxdata\linearbu.h"
#include <stdio.h>
#include <string.h>
#include "g_assert.h"

ShipCustSettingsClass Unknown_BE56D8[3][2] = { { ShipCustSettingsClass(Vector3(0.0F, 0.0F, 0.0F), Vector2(0.5F, 0.5F), false, METAL_CHROME), ShipCustSettingsClass(Vector3(0.055F, 0.192F, 0.471F), Vector2(0.44F, 0.554F), false, METAL_NONE) }, { ShipCustSettingsClass(Vector3(0.0F, 0.26F, 0.086F), Vector2(0.154F, 0.242F), false, METAL_NONE), ShipCustSettingsClass(Vector3(0.0F, 0.0F, 0.0F), Vector2(0.5F, 0.5F), false, METAL_CHROME) }, { ShipCustSettingsClass(Vector3(0.47F, 0.025F, 0.025F), Vector2(0.577F, 0.526F), false, METAL_NONE), ShipCustSettingsClass(Vector3(0.0F, 0.0F, 0.0F), Vector2(0.5F, 0.5F), false, METAL_CHROME) } };	// NAME 1 [Unknown_BE56D8]: 0xBE56D8, each race's two default settings (filled at run time)

static int Unknown_B75D28[3][3] = { { 1, 0, 2 }, { 1, 0, 2 }, { 1, 0, 2 } };	// NAME 1 [Unknown_B75D28]: 0xB75D28, the hull style per race and profession
static int Unknown_B75D4C[3][3] = { { 1, 0, 2 }, { 1, 0, 2 }, { 1, 0, 2 } };	// NAME 1 [Unknown_B75D4C]: 0xB75D4C, the wing style per race and profession

// 0x618500, the settings' default constructor, is shipcust_desc.h's inline: its out-of-line copy sits
// in ui_ship_cust.cpp's object (the constructor 0x6181B0's ??_H target, after ui_shard.cpp), and
// ui_ship_cust.cpp's out-of-line ShipCustPartClass constructor 0x6191F0 inlines it.



// 0x4F61C0
ShipCustSettingsClass::ShipCustSettingsClass(Vector3 color, Vector2 unknown10, bool matte, ShipCustomizationMetal metal) :
	Color(color), Unknown10(unknown10), Is_Matte(matte), Metal(metal)
{
}

// 0x4F6210
void ShipCustomizationDesc::Set_Race(int race)	// NAME 2 builder [race 2]
{
	Race = (RaceType)race;
}

// 0x4F6230
void ShipCustomizationDesc::Reset_Parts()
{
	for (int i = 0; i < 4; i++) {
		Parts[i].Settings[0] = Unknown_BE56D8[Race][0];
		Parts[i].Settings[1] = Unknown_BE56D8[Race][1];
	}
}

// 0x4F62F0
void ShipCustomizationDesc::Set_Profession(int profession)	// NAME 2 builder [profession 2]
{
	Hull_Style = Unknown_B75D28[Race][profession];
	Wing_Style = Unknown_B75D4C[Race][profession];
	Profession = (ProfessionType)profession;
}

// 0x4F6330
bool ShipCustomizationDesc::Write(LinearBuffer *buffer)	// NAME 2 builder [buffer 2]
{
	buffer->Write(&Race, 4);
	buffer->Write(&Profession, 4);
	buffer->Write(&Hull_Style, 4);
	buffer->Write(&Wing_Style, 4);
	buffer->Write(&Selected_Decal, 4);
	buffer->Write(Ship_Name, 0x1A);
	buffer->Write(&Ship_Name_Color, 12);
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 2; j++) {
			buffer->Write(&Parts[i].Settings[j].Color, 12);
			buffer->Write(&Parts[i].Settings[j].Is_Matte, 1);
			buffer->Write(&Parts[i].Settings[j].Metal, 4);
		}
	}
	return(true);
}

// 0x4F6420
bool ShipCustomizationDesc::Read(LinearBuffer *buffer)	// NAME 2 builder [buffer 2]
{
	buffer->Read(&Race, 4);
	buffer->Read(&Profession, 4);
	buffer->Read(&Hull_Style, 4);
	buffer->Read(&Wing_Style, 4);
	buffer->Read(&Selected_Decal, 4);
	buffer->Read(Ship_Name, 0x1A);
	buffer->Read(&Ship_Name_Color, 12);
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 2; j++) {
			buffer->Read(&Parts[i].Settings[j].Color, 12);
			buffer->Read(&Parts[i].Settings[j].Is_Matte, 1);
			buffer->Read(&Parts[i].Settings[j].Metal, 4);
		}
	}
	return(true);
}

// 0x4F6510
int ShipCustomizationDesc::Get_Encoded_Size()
{
	return(0xC2);
}

// 0x4F6530
bool ShipCustomizationDesc::Write_Short(LinearBuffer *buffer)	// NAME 2 builder [buffer 2]
{
	buffer->Write(&Race, 4);
	buffer->Write(&Profession, 4);
	buffer->Write(&Hull_Style, 4);
	buffer->Write(&Wing_Style, 4);
	buffer->Write(&Selected_Decal, 4);
	buffer->Write(Ship_Name, 0x19);
	buffer->Write(&Ship_Name_Color, 12);
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 2; j++) {
			buffer->Write(&Parts[i].Settings[j].Color, 12);
			buffer->Write(&Parts[i].Settings[j].Is_Matte, 1);
			buffer->Write(&Parts[i].Settings[j].Metal, 4);
		}
	}
	return(true);
}

// 0x4F6620
bool ShipCustomizationDesc::Read_Short(LinearBuffer *buffer)	// NAME 2 builder [buffer 2]
{
	buffer->Read(&Race, 4);
	buffer->Read(&Profession, 4);
	buffer->Read(&Hull_Style, 4);
	buffer->Read(&Wing_Style, 4);
	buffer->Read(&Selected_Decal, 4);
	buffer->Read(Ship_Name, 0x19);
	Ship_Name[0x19] = 0;
	buffer->Read(&Ship_Name_Color, 12);
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 2; j++) {
			buffer->Read(&Parts[i].Settings[j].Color, 12);
			buffer->Read(&Parts[i].Settings[j].Is_Matte, 1);
			buffer->Read(&Parts[i].Settings[j].Metal, 4);
		}
	}
	return(true);
}

// 0x4F6730
int ShipCustomizationDesc::Get_Short_Size()
{
	return(0xC1);
}

// 0x4F6750
void ShipCustomizationDesc::Add_Pairs(KVEncoderClass *object)	// NAME 5 thunk probable [object 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
{
	KVEncoderClass *visitor = object;
	char name[64];

	visitor->Add_Pointer(0x3FF, "Profession", &Profession);
	visitor->Add_Pointer(0x3FF, "Race", &Race);
	visitor->Add_Pointer(0x3FF, "TechLevel", &Tech_Level);
	visitor->Add_Pointer(0x3FF, "HullStyle", &Hull_Style);
	visitor->Add_Pointer(0x3FF, "WingStyle", &Wing_Style);
	visitor->Add_Pointer(0x3FF, "SelectedDecal", &Selected_Decal);
	visitor->Add(0x3FF, "ShipName", Ship_Name, 0x1A);
	visitor->Add_Vector3(0x3FF, "ShipNameColor", &Ship_Name_Color);
	for (int i = 0; i < 4; i++) {
		_snprintf(name, sizeof(name), "PartAttributes%d", i);
		visitor->Add_Child(0x3FF, name, &Parts[i]);
	}
}

// 0x4F6890
void ShipCustPartClass::Add_Pairs(KVEncoderClass *object)  // NAME 5 thunk probable [object 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
{
	KVEncoderClass *visitor = object;
	char name[64];

	for (int i = 0; i < 2; i++) {
		_snprintf(name, sizeof(name), "Settings%d", i);
		visitor->Add_Child(0x3FF, name, &Settings[i]);
	}
}

// 0x4F6900
void ShipCustSettingsClass::Add_Pairs(KVEncoderClass *object)  // NAME 5 thunk probable [object 2]; was Unknown_00: FS 2026-12-04, slot +0x00 of the DeltaItem hierarchy, 4 of 6 classes land, chance 6.9e-4
{
	KVEncoderClass *visitor = object;

	visitor->Add_Vector3(0x3FF, "Color", &Color);
	visitor->Add_Pointer(0x3FF, "IsMatte", &Is_Matte);
	visitor->Add_Pointer(0x3FF, "Metal", &Metal);
}

#include "unknown_4a1590.h"

// The metals by name (0xB75D70)
struct ShipCustMetalNameStruct	// NAME 3 agree qwen+sonnet: what it holds
{
	const char *Name;
	ShipCustomizationMetal Metal;
};

static ShipCustMetalNameStruct ShipCustMetalNames[] = {	// NAME 3 agree qwen+sonnet: what it holds
	{ "none", METAL_NONE },
	{ "chrome", METAL_CHROME },
	{ "bronze", METAL_BRONZE },
	{ "copper", METAL_COPPER },
	{ NULL, METAL_NONE }
};










































































































































































// 0x4F6970
char *Value_To_String(char *buf, int size, const ShipCustomizationMetal &value)
{
	for (ShipCustMetalNameStruct *entry = ShipCustMetalNames; entry->Name != NULL; entry++) {
		if (entry->Metal == value) {
			return(Safe_Strncpy(buf, size, entry->Name));
		}
	}
	G_ASSERT(0);
	return(Safe_Strncpy(buf, size, "none"));
}





// 0x4F6A00
bool String_To_Value(const char *text, ShipCustomizationMetal *value)
{
	for (ShipCustMetalNameStruct *entry = ShipCustMetalNames; entry->Name != NULL; entry++) {
		if (stricmp(entry->Name, text) == 0) {
			*value = entry->Metal;
			return(true);
		}
	}
	G_ASSERT(0);
	return(false);
}


/*
**	Reconstruction notes
**
**	Not rebuilt yet: the window's key/value templates (0x4F6970-0x4F7870, attributed here by their
**	instantiation: the race, profession, metal and bool adds), 0x4F6160-0x4F61C0 before the
**	setters, and 0x4F7930-0x4F9740 after them. The settings' constructor 0x618500 and the part's
**	out-of-line constructor 0x6191F0 lie in other files; the description's assignment 0x55D8A0 in
**	ui_avsel.cpp's window.
*/
