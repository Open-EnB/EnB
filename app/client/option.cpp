// Earth & Beyond client (reconstruction): app\Client\option.cpp. Notes at the end of the file.
#include <stdio.h>
#include "option.h"
#include "sclient.h"
#include "..\shared\g_assert.h"
#include "shared/graphics_settings.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\point.h"
#include "..\..\wwlib\wwstring.h"
#include "..\shared\auth_product.h"
#include "..\shared\message.h"	// Message_Info

OptionManagerClass *OptionManagerClass::Instance;

template <class K, class T, class H, class E, class A> T Find_Option(std::hash_map<K, T, H, E, A> &options, const char *name)	// 0x7FCBF0, 0x7FCD10, 0x7FCE30, 0x7FCF50, 0x7FD070  // NAME 3 agree qwen+sonnet: what it does
{
	std::hash_map<K, T, H, E, A>::iterator it = options.find(name);
	if (it == options.end()) return(NULL);
	return((*it).second);
}

template <class K, class T, class H, class E, class A> void Free_Option_Map(std::hash_map<K, T, H, E, A> &options)	// 0x7FC600, 0x7FC730, 0x7FC860, 0x7FC990, 0x7FCAC0  // NAME 2: what it does
{
	std::hash_map<K, T, H, E, A>::iterator it;
	for (it = options.begin(); it != options.end(); ++it) {
		delete (*it).second;
	}
	options.clear();
}

OptionManagerClass::OptionManagerClass() : CharacterID(0)
{
}

OptionManagerClass::~OptionManagerClass()
{
	Free_Options();
}

void OptionManagerClass::Set_Instance(OptionManagerClass *options)
{
	Instance = options;
}

void OptionManagerClass::Free_Options()
{
	Free_Option_Map(Bools);
	Free_Option_Map(Ints);
	Free_Option_Map(Floats);
	Free_Option_Map(Vectors);
	Free_Option_Map(Strings);
}

void OptionManagerClass::Set_Defaults(SpaceClientClass *client)
{
	Free_Options();

	OptionBoolClass *bool_option;  // NAME 2 builder
	OptionFloatClass *float_option;  // NAME 2 builder
	OptionIntClass *int_option;  // NAME 2 builder
	Vector3OptionStruct *vector_option;
	OptionStringClass *string_option;  // NAME 2 builder
	bool_option = new OptionBoolClass("Chat_Tell", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Chat_NPC", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Chat_Combat", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Chat_Tips", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Chat_Status_IC", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Chat_Status_OOC", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Chat_Warnings", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Chat_Errors_IC", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Chat_Errors_OOC", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Chat_Errors_System", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Chat_Spam", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Chat_Attention", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Broadcast", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Local", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Guild", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Group", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Private", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_General", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_OOC", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Market", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Newbie", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Jenquai", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Terran", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Progen", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Explorers", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Warriors", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Traders", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Sentinels", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Defenders", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Channel_Enforcers", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Camera_Ship", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Camera_Warp", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Camera_Loot", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Camera_Gate", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Camera_Land", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Camera_Dock", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Camera_Bridge", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Graphics_Default", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Doppler_Enabled", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Interface_Attributes", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Cpit_ThrottleAZLock", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Cpit_ThrottleArrowsLock", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Cpit_ThrottleClickLocks", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Cpit_ThrottleRightMouse", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Starbase_Default_Run", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("RestrictedStatus", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Show_Self_Name", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Trade_Sort_By_Name", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Bridge_Mode", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Starbase_Third_Person_Mode", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("FF_DECAL_REQUEST", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Galaxymap_Show_All", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Inv_Sort_Cargo_Reverse", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Inv_Sort_Vault_Reverse", false);
	Bools[bool_option->Get_Option_Name()] = bool_option;
	bool_option = new OptionBoolClass("Starmap_Maximized", true);
	Bools[bool_option->Get_Option_Name()] = bool_option;

	float_option = new OptionFloatClass("Graphics_Gamma", Unknown_Percent(1.2f, 1.0f, 3.0f));
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Graphics_Land_Poly", Unknown_Percent(client->LandPolyBudget, 8000, 40000));
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Graphics_Land_Detail", Unknown_Percent(client->LandLOD, 0, 8));
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Graphics_Space_Poly", Unknown_Percent(client->PolyBudget, 8000, 40000));
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Graphics_Texture_Size", 100.0f - Unknown_Percent(client->TextureReduction, 0, 3));
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Sound_Music", 30.0f);
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Sound_SFX", 80.0f);
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Sound_Dialog", 100.0f);
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Interface_Tooltip_Delay", 50.0f);
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Radar_Gutter_Opacity", 0.75f);
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Scanner_X_Pos", 246.0f);
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Scanner_Y_Pos", -161.0f);
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Starmap_MinFrame", 29.0f);
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Starmap_MaxFrame", 59.0f);
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Gutter_Icon_Min_Distance", 1000.0f);
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Gutter_Icon_Max_Distance", 6000.0f);
	Floats[float_option->Get_Option_Name()] = float_option;
	float_option = new OptionFloatClass("Gutter_Icon_Min_Scale", 0.5f);
	Floats[float_option->Get_Option_Name()] = float_option;

	int_option = new OptionIntClass("Starmap_Label", 1);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Starmap_ShowCoords", 0);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Chat_Default_Channel", 0);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("ChatWinSplit_NoneSize", 73);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("ChatWinSplit_NoneSplit", 0);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("ChatWinSplit_HorzSize", 61);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("ChatWinSplit_HorzSplit", 30);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("ChatWinSplit_VertSize", 73);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("ChatWinSplit_VertSplit", 224);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("DefaultChatWindow", 3);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Current_Log_Page", 1);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Inv_Sort0_primary", 5);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Inv_Sort0_secondary", 4);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Inv_Sort0_tertiary", 1);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Inv_Sort1_primary", 1);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Inv_Sort1_secondary", 4);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Inv_Sort1_tertiary", 8);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Inv_Sort2_primary", 10);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Inv_Sort2_secondary", 1);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Inv_Sort2_tertiary", 8);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Inv_Sort_Cargo", 0);
	Ints[int_option->Get_Option_Name()] = int_option;
	int_option = new OptionIntClass("Inv_Sort_Vault", 0);
	Ints[int_option->Get_Option_Name()] = int_option;

	vector_option = new Vector3OptionStruct("Color_Context", Vector3(0.31f, 1.0f, 0.0f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_OOC", Vector3(0.9f, 0.9f, 0.9f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Broadcast", Vector3(1.0f, 0.6f, 0.0f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Tell", Vector3(0.99f, 0.33f, 0.99f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Group", Vector3(0.8f, 0.2f, 0.8f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_NPC", Vector3(0.31f, 1.0f, 0.0f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Tip", Vector3(0.31f, 1.0f, 0.0f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Local", Vector3(1.0f, 0.6f, 0.0f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Guild", Vector3(0.7f, 0.7f, 1.0f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_General_Channel", Vector3(1.0f, 0.1f, 0.3f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_OOC_Channel", Vector3(0.33f, 0.99f, 0.99f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Newbie_Channel", Vector3(0.5f, 0.5f, 1.0f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Market_Channel", Vector3(0.5f, 1.0f, 0.5f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Private_Channel", Vector3(1.0f, 1.0f, 1.0f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Race_Channel", Vector3(0.8f, 0.8f, 0.8f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Class_Channel", Vector3(0.9f, 0.9f, 0.5f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Echo", Vector3(0.9f, 0.9f, 0.9f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Error_Context", Vector3(0.99f, 0.33f, 0.33f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Error_OOC", Vector3(0.9f, 0.9f, 0.9f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Error_System", Vector3(0.9f, 0.9f, 0.9f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Combat", Vector3(0.9f, 0.9f, 0.9f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Warning", Vector3(0.99f, 0.33f, 0.33f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Attention", Vector3(0.9f, 0.9f, 0.9f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;
	vector_option = new Vector3OptionStruct("Color_Debug", Vector3(0.33f, 0.99f, 0.99f));
	Vectors[vector_option->Get_Option_Name()] = vector_option;

	string_option = new OptionStringClass("Channel_Label", "Broadcast");
	Strings[string_option->Get_Option_Name()] = string_option;
	string_option = new OptionStringClass("FONT_CHAT_LINE_00", "");
	Strings[string_option->Get_Option_Name()] = string_option;
	string_option = new OptionStringClass("FONT_CHAT_LINE_01", "");
	Strings[string_option->Get_Option_Name()] = string_option;
	string_option = new OptionStringClass("Inv_Sort0_Name", "category");
	Strings[string_option->Get_Option_Name()] = string_option;
	string_option = new OptionStringClass("Inv_Sort1_Name", "name");
	Strings[string_option->Get_Option_Name()] = string_option;
	string_option = new OptionStringClass("Inv_Sort2_Name", "value");
	Strings[string_option->Get_Option_Name()] = string_option;
	string_option = new OptionStringClass("Inv_Filter_Cargo", "All");
	Strings[string_option->Get_Option_Name()] = string_option;
	string_option = new OptionStringClass("Inv_Filter_Vault", "All");
	Strings[string_option->Get_Option_Name()] = string_option;
}

void OptionManagerClass::Load_Options(__int64 character_id, SpaceClientClass *client)  // NAME 5 thunk probable [character_id 2, client 2]
{
	Set_Defaults(client);
	CharacterID = character_id % 1000000000;
	char filename[64];
	_snprintf(filename, 64, "player%d_%s", CharacterID, "options.ini");
	INIClass ini(filename);
	if (ini.Is_Loaded()) {
		char section[64];
































































































































































































































		int index = 0;
		while (true) {
			{
				_snprintf(section, 64, "%s-%03d", "BOOL", index);
				if (ini.Find_Section(section) == 0) {
					break;
				}
				StringClass name;
				ini.Get_String(name, section, "OptionName", "");
				if (name.Peek_Buffer() == NULL) {
					continue;
				}
				bool value = ini.Get_Bool(section, "OptionValue", false);
				OptionBoolClass *option = Find_Bool(name);  // NAME 2 builder
				if (option != NULL) {
					option->Set_Value(value);
				} else {
				Message_Info("Client Options", "", __FILE__, __LINE__, "Obsolete bool option encountered");
				}
			}
			index++;
		}


		index = 0;
		while (true) {
			{
				_snprintf(section, 64, "%s-%03d", "INT", index);
				if (ini.Find_Section(section) == 0) {
					break;
				}
				StringClass name;
				ini.Get_String(name, section, "OptionName", "");
				if (name.Peek_Buffer() == NULL) {
					continue;
				}
				int value = ini.Get_Int(section, "OptionValue", 0);
				OptionIntClass *option = Find_Int(name);  // NAME 2 builder
				if (option != NULL) {
					option->Set_Value(value);
				} else {
				Message_Info("Client Options", "", __FILE__, __LINE__, "Obsolete int option encountered");
				}
			}
			index++;
		}


		index = 0;
		while (true) {
			{
				_snprintf(section, 64, "%s-%03d", "FLOAT", index);
				if (ini.Find_Section(section) == 0) {
					break;
				}
				StringClass name;
				ini.Get_String(name, section, "OptionName", "");
				if (name.Peek_Buffer() == NULL) {
					continue;
				}
				float value = ini.Get_Float(section, "OptionValue", 0.0f);
				OptionFloatClass *option = Find_Float(name);  // NAME 2 builder
				if (option != NULL) {
					option->Set_Value(value);
				} else {
				Message_Info("Client Options", "", __FILE__, __LINE__, "Obsolete float option encountered");
				}
			}
			index++;
		}



		index = 0;
		while (true) {
			{
				_snprintf(section, 64, "%s-%03d", "VECTOR3", index);
				if (ini.Find_Section(section) == 0) {
					break;
				}
				StringClass name;
				ini.Get_String(name, section, "OptionName", "");
				if (name.Peek_Buffer() == NULL) {
					continue;
				}
				TPoint3D<float> value = ini.Get_Point(section, "OptionValue", TPoint3D<float>(0.0f, 0.0f, 0.0f));
				Vector3OptionStruct *option = Find_Vector3(name);
				if (option != NULL) {
					option->Set_Value(Vector3(value.X, value.Y, value.Z));
				} else {
				Message_Info("Client Options", "", __FILE__, __LINE__, "Obsolete vec3 option encountered");
				}
			}
			index++;
		}


		index = 0;
		while (true) {
			{
				_snprintf(section, 64, "%s-%03d", "STRING", index);
				if (ini.Find_Section(section) == 0) {
					break;
				}
				StringClass name;
				ini.Get_String(name, section, "OptionName", "");
				if (name.Peek_Buffer() == NULL) {
					continue;
				}
				StringClass value;
				ini.Get_String(value, section, "OptionValue", "");
				OptionStringClass *option = Find_String(name);  // NAME 2 builder
				if (option != NULL) {
					option->Set_Value(value);
				} else {
				Message_Info("Client Options", "", __FILE__, __LINE__, "Obsolete String option encountered");
				}
			}
			index++;
		}
	}
}

void OptionManagerClass::Save_Options()
{
	char filename[64];
	_snprintf(filename, 64, "player%d_%s", CharacterID, "options.ini");
	INIClass ini(filename);
	char section[64];

	int index = 0;
	{
		std::hash_map<std::string, OptionBoolClass *>::iterator it;  // NAME 1 neutral
		for (it = Bools.begin(); it != Bools.end(); ++it) {
			OptionBoolClass *option = (*it).second;  // NAME 2 builder
			_snprintf(section, 64, "%s-%03d", "BOOL", index);
			ini.Put_String(section, "OptionName", option->Get_Option_Name());
			ini.Put_Bool(section, "OptionValue", option->Get_Value());
			index++;
		}
	}

	index = 0;
	{
		std::hash_map<std::string, OptionIntClass *>::iterator it;  // NAME 1 neutral
		for (it = Ints.begin(); it != Ints.end(); ++it) {
			OptionIntClass *option = (*it).second;  // NAME 2 builder
			_snprintf(section, 64, "%s-%03d", "INT", index);
			ini.Put_String(section, "OptionName", option->Get_Option_Name());
			ini.Put_Int(section, "OptionValue", option->Get_Value());
			index++;
		}
	}

	index = 0;
	{
		std::hash_map<std::string, OptionFloatClass *>::iterator it;  // NAME 1 neutral
		for (it = Floats.begin(); it != Floats.end(); ++it) {
			OptionFloatClass *option = (*it).second;  // NAME 2 builder
			_snprintf(section, 64, "%s-%03d", "FLOAT", index);
			ini.Put_String(section, "OptionName", option->Get_Option_Name());
			float value = option->Value;
			ini.Put_Float(section, "OptionValue", value);
			index++;
		}
	}

	index = 0;
	{
		std::hash_map<std::string, Vector3OptionStruct *>::iterator it;
		for (it = Vectors.begin(); it != Vectors.end(); ++it) {
			Vector3OptionStruct *option = (*it).second;
			_snprintf(section, 64, "%s-%03d", "VECTOR3", index);
			ini.Put_String(section, "OptionName", option->Get_Option_Name());
			Vector3 value = option->Get_Value();
			ini.Put_Point(section, "OptionValue", TPoint3D<float>(value.X, value.Y, value.Z));
			index++;
		}
	}

	index = 0;
	{
		std::hash_map<std::string, OptionStringClass *>::iterator it;  // NAME 1 neutral
		for (it = Strings.begin(); it != Strings.end(); ++it) {
			OptionStringClass *option = (*it).second;  // NAME 2 builder
			_snprintf(section, 64, "%s-%03d", "STRING", index);
			ini.Put_String(section, "OptionName", option->Get_Option_Name());
			ini.Put_String(section, "OptionValue", option->Get_Value());
			index++;
		}
	}

	ini.Save(filename);
}

OptionBoolClass *OptionManagerClass::Find_Bool(const char *name)  // NAME 3 agree qwen+sonnet [name 2]
{
	return(Find_Option(Bools, name));
}

OptionIntClass *OptionManagerClass::Find_Int(const char *name)  // NAME 3 agree qwen+sonnet [name 2]
{
	return(Find_Option(Ints, name));
}

OptionFloatClass *OptionManagerClass::Find_Float(const char *name)  // NAME 3 agree qwen+sonnet [name 2]
{
	return(Find_Option(Floats, name));
}

Vector3OptionStruct *OptionManagerClass::Find_Vector3(const char *name)
{
	return(Find_Option(Vectors, name));
}

OptionStringClass *OptionManagerClass::Find_String(const char *name)  // NAME 3 agree qwen+sonnet [name 2]
{
	return(Find_Option(Strings, name));
}

bool OptionManagerClass::Get_Bool(const char *name)
{
	OptionBoolClass *option = Find_Bool(name);  // NAME 2 builder
	if (option != NULL) {
		return(option->Value);
	}
	return(false);
}

int OptionManagerClass::Get_Int(const char *name)
{
	OptionIntClass *option = Find_Int(name);  // NAME 2 builder
	if (option != NULL) {
		return(option->Value);
	}
	return(0);
}

float OptionManagerClass::Get_Float(const char *name)
{
	OptionFloatClass *option = Find_Float(name);  // NAME 2 builder
	if (option != NULL) {
		return(option->Value);
	}
	return(0.0f);
}

Vector3 OptionManagerClass::Get_Vector3(const char *name)
{
	Vector3OptionStruct *option = Find_Vector3(name);
	if (option != NULL) {
		return(option->Value);
	}
	return(Vector3(0.0f, 0.0f, 0.0f));
}

// 0x7F9700: three dead size() reads (D272, a budget device, no bytes): two after the copy, one after the "" return (notes)
std::string OptionManagerClass::Get_String(const char *name)
{
	OptionStringClass *option = Find_String(name);  // NAME 2 builder
	if (option != NULL) {
		return(option->Value); option->Value.size(); option->Value.size();
	}
	return(""); option->Value.size();
}

bool OptionManagerClass::Get_Default_Bool(const char *name)
{
	OptionBoolClass *option = Find_Bool(name);  // NAME 2 builder
	if (option != NULL) {
		return(option->Default);
	}
	return(false);
}

int OptionManagerClass::Get_Default_Int(const char *name)
{
	OptionIntClass *option = Find_Int(name);  // NAME 2 builder
	if (option != NULL) {
		return(option->Default);
	}
	return(0);
}

float OptionManagerClass::Get_Default_Float(const char *name)
{
	OptionFloatClass *option = Find_Float(name);  // NAME 2 builder
	if (option != NULL) {
		return(option->Default);
	}
	return(0.0f);
}

Vector3 OptionManagerClass::Get_Default_Vector3(const char *name)
{
	Vector3OptionStruct *option = Find_Vector3(name);
	if (option != NULL) {
		return(option->Default);
	}
	return(Vector3(0.0f, 0.0f, 0.0f));
}

// 0x7F9970: the dead reads as Get_String's
std::string OptionManagerClass::Get_Default_String(const char *name)
{
	OptionStringClass *option = Find_String(name);  // NAME 2 builder
	if (option != NULL) {
		return(option->Default); option->Default.size(); option->Default.size();
	}
	return(""); option->Default.size();
}


/*
**	Reconstruction notes
**
**	client.exe 0x7F0F60-0x7FEBE0 (the object: after the previous file's guarded <string> static at
**	0x7F0F32, through its own at 0x7FEB32): the constructor 0x7F0F60 (five default hash_maps of 100
**	buckets, then CharacterID), the maps' out-of-line destructors for the constructor's unwinding
**	(0x7F1130-0x7F13A0, 0x7F1770), the destructor 0x7F1470, Set_Instance 0x7F1840 (0xBE8B38, called
**	with the constructor from 0x526DE0), Free_Options 0x7F1860 (no caller: inlined into the destructor
**	and Set_Defaults), Set_Defaults 0x7F1AD0 (126 options: the first 52 bools with their constructor
**	and the map's operator[] inlined, the rest called; the option constructors and name accessors
**	0x7F7E10-0x7F83F0 and graphics_settings.h's 0x7F8410 / 0x7F8480 are its out-of-line copies),
**	Load 0x7F84F0 (the reports on the client's lines 571, 595, 619, 644, 669: D25), Save 0x7F8EF0,
**	the Find / Get / Get_Default accessors 0x7F9520-0x7F9970, then the hash_map instances
**	0x7F9AF0-0x7FE980 (libs/sgistl, the string hash 0x42DB00: D87) and the helpers Find_Option
**	0x7FCBF0... / Free_Option_Map 0x7FC600...
**	Set_Defaults reads SpaceClientClass's render budgets (soptions.h: PolyBudget +0x1158, LandPolyBudget
**	+0x1160, LandLOD +0x1164, TextureReduction +0x1168) into the graphics sliders' percentages.
**	Load: an option the defaults don't have is reported ('Obsolete ... option encountered'); a
**	section without OptionName is skipped without advancing the index (as the client).
**	Forms: Load's sets go through the structs' inline Set_Value (that spends the inline budget so
**	the bool and int finds stay calls, as the client's); Save reads through the inline Get_Value, a
**	Vector3 local and a plain float local. Get_String / Get_Default_String: the copy first (the client's
**	block order) with two dead size() reads after the copy and one after the "" return (N13, run 2026-12-02;
**	swept: 0-3 inside x 0-3 after, max_size mixes; only 2 + 1 keeps _Tidy / _Eos inline and _Grow called).
**	Load's STRING find (2026-12-11): the client calls hash_map::find 0x7FD890 at +0x6A9 (as for the float and
**	vector finds); ours inlines it there and calls hashtable::find, an out-of-line instance whose thunk the
**	client's table lacks (stage 1's surplus). Unchanged by: Find_Option(Strings, name) at the site, `if (option)`,
**	a dead size() before it; a dead read after it or at the end changes Load's bytes.
*/
