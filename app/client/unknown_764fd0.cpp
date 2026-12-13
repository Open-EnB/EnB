// Earth & Beyond client (reconstruction): the chat line colours 0x764FD0 .. 0x765E40 (interim placement, D137: the
// client's object is not known; it sits between proj_decal_manager.cpp and tsk_game.cpp). Notes at the end of the file.
#include "sclient.h"
#include "option.h"

// @0x764FD0
Unknown764FD0Class::Unknown764FD0Class()
{
	for (int i = 0; i < 24; i++) {
		Unknown00[i].Set(1.0f, 1.0f, 1.0f);
	}
}

// @0x765010
void Unknown764FD0Class::Load_From_Options()
{
	Unknown00[0] = OptionManagerClass::Instance->Get_Vector3("Color_Context");
	Unknown00[1] = OptionManagerClass::Instance->Get_Vector3("Color_OOC");
	Unknown00[2] = OptionManagerClass::Instance->Get_Vector3("Color_Broadcast");
	Unknown00[3] = OptionManagerClass::Instance->Get_Vector3("Color_Tell");
	Unknown00[4] = OptionManagerClass::Instance->Get_Vector3("Color_Group");
	Unknown00[5] = OptionManagerClass::Instance->Get_Vector3("Color_NPC");
	Unknown00[6] = OptionManagerClass::Instance->Get_Vector3("Color_Tip");
	Unknown00[7] = OptionManagerClass::Instance->Get_Vector3("Color_Local");
	Unknown00[8] = OptionManagerClass::Instance->Get_Vector3("Color_Guild");
	Unknown00[9] = OptionManagerClass::Instance->Get_Vector3("Color_General_Channel");
	Unknown00[10] = OptionManagerClass::Instance->Get_Vector3("Color_OOC_Channel");
	Unknown00[11] = OptionManagerClass::Instance->Get_Vector3("Color_Newbie_Channel");
	Unknown00[12] = OptionManagerClass::Instance->Get_Vector3("Color_Market_Channel");
	Unknown00[13] = OptionManagerClass::Instance->Get_Vector3("Color_Private_Channel");
	Unknown00[14] = OptionManagerClass::Instance->Get_Vector3("Color_Race_Channel");
	Unknown00[15] = OptionManagerClass::Instance->Get_Vector3("Color_Class_Channel");
	Unknown00[16] = OptionManagerClass::Instance->Get_Vector3("Color_Echo");
	Unknown00[17] = OptionManagerClass::Instance->Get_Vector3("Color_Error_Context");
	Unknown00[18] = OptionManagerClass::Instance->Get_Vector3("Color_Error_OOC");
	Unknown00[19] = OptionManagerClass::Instance->Get_Vector3("Color_Error_System");
	Unknown00[20] = OptionManagerClass::Instance->Get_Vector3("Color_Combat");
	Unknown00[21] = OptionManagerClass::Instance->Get_Vector3("Color_Warning");
	Unknown00[22] = OptionManagerClass::Instance->Get_Vector3("Color_Attention");
	Unknown00[23] = OptionManagerClass::Instance->Get_Vector3("Color_Debug");
}

// @0x765540
void Unknown764FD0Class::Unknown_765540()
{
	OptionVec3Class *option;	// NAME 2 builder

	option = OptionManagerClass::Instance->Find_Vector3("Color_Context");
	if (option != NULL) {
		option->Set_Value(Unknown00[0]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_OOC");
	if (option != NULL) {
		option->Set_Value(Unknown00[1]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Broadcast");
	if (option != NULL) {
		option->Set_Value(Unknown00[2]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Tell");
	if (option != NULL) {
		option->Set_Value(Unknown00[3]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Group");
	if (option != NULL) {
		option->Set_Value(Unknown00[4]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_NPC");
	if (option != NULL) {
		option->Set_Value(Unknown00[5]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Tip");
	if (option != NULL) {
		option->Set_Value(Unknown00[6]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Local");
	if (option != NULL) {
		option->Set_Value(Unknown00[7]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Guild");
	if (option != NULL) {
		option->Set_Value(Unknown00[8]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_General_Channel");
	if (option != NULL) {
		option->Set_Value(Unknown00[9]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_OOC_Channel");
	if (option != NULL) {
		option->Set_Value(Unknown00[10]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Newbie_Channel");
	if (option != NULL) {
		option->Set_Value(Unknown00[11]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Market_Channel");
	if (option != NULL) {
		option->Set_Value(Unknown00[12]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Private_Channel");
	if (option != NULL) {
		option->Set_Value(Unknown00[13]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Race_Channel");
	if (option != NULL) {
		option->Set_Value(Unknown00[14]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Class_Channel");
	if (option != NULL) {
		option->Set_Value(Unknown00[15]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Echo");
	if (option != NULL) {
		option->Set_Value(Unknown00[16]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Error_Context");
	if (option != NULL) {
		option->Set_Value(Unknown00[17]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Error_OOC");
	if (option != NULL) {
		option->Set_Value(Unknown00[18]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Error_System");
	if (option != NULL) {
		option->Set_Value(Unknown00[19]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Combat");
	if (option != NULL) {
		option->Set_Value(Unknown00[20]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Warning");
	if (option != NULL) {
		option->Set_Value(Unknown00[21]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Attention");
	if (option != NULL) {
		option->Set_Value(Unknown00[22]);
	}
	option = OptionManagerClass::Instance->Find_Vector3("Color_Debug");
	if (option != NULL) {
		option->Set_Value(Unknown00[23]);
	}
}

// @0x765BE0
void Unknown764FD0Class::Unknown_765BE0()
{
	Unknown00[0].Set(0.31f, 1.0f, 0.0f);
	Unknown00[1].Set(0.9f, 0.9f, 0.9f);
	Unknown00[2].Set(1.0f, 0.6f, 0.0f);
	Unknown00[3].Set(0.99f, 0.33f, 0.99f);
	Unknown00[4].Set(0.8f, 0.2f, 0.8f);
	Unknown00[5].Set(0.31f, 1.0f, 0.0f);
	Unknown00[6].Set(0.31f, 1.0f, 0.0f);
	Unknown00[7].Set(1.0f, 0.6f, 0.0f);
	Unknown00[8].Set(0.7f, 0.7f, 1.0f);
	Unknown00[9].Set(1.0f, 0.1f, 0.3f);
	Unknown00[10].Set(0.33f, 0.99f, 0.99f);
	Unknown00[11].Set(0.5f, 0.5f, 1.0f);
	Unknown00[12].Set(0.5f, 1.0f, 0.5f);
	Unknown00[13].Set(1.0f, 1.0f, 1.0f);
	Unknown00[14].Set(0.8f, 0.8f, 0.8f);
	Unknown00[15].Set(0.9f, 0.9f, 0.5f);
	Unknown00[16].Set(0.9f, 0.9f, 0.9f);
	Unknown00[17].Set(0.99f, 0.33f, 0.33f);
	Unknown00[18].Set(0.9f, 0.9f, 0.9f);
	Unknown00[19].Set(0.9f, 0.9f, 0.9f);
	Unknown00[20].Set(0.9f, 0.9f, 0.9f);
	Unknown00[21].Set(0.99f, 0.33f, 0.33f);
	Unknown00[22].Set(0.9f, 0.9f, 0.9f);
	Unknown00[23].Set(0.33f, 0.99f, 0.99f);
}

// @0x765DF0
Vector3 Unknown764FD0Class::Unknown_765DF0(int index)
{
	if (index < 24 && index >= 0) {
		return(Unknown00[index]);
	}
	return(Vector3(1.0f, 1.0f, 1.0f));
}

// @0x765E40
void Unknown764FD0Class::Set_Color(int index, const Vector3 &color)
{
	if (index < 24 && index >= 0) {
		Vector3 clamped;	// NAME 2 builder: the colour clamped to 0..1, part by part in order
		clamped.X = WWMath::Clamp(color.X);
		clamped.Y = WWMath::Clamp(color.Y);
		clamped.Z = WWMath::Clamp(color.Z);
		Unknown00[index] = clamped;
	}
}

/*
**	Reconstruction notes (GS1, 2026-11-10). The object at SpaceClientClass +0x13CC: 24 chat line colours, one per channel
**	type, from the options' 'Color_*' entries (0x765010, SpaceClientClass::Init) and read by the chat window and SpaceClientClass
**	0x750F70 (0x765DF0, white out of range). The client's object also holds 0x765540 (the colours back into the
**	options: Find_Vector3 / OptionVec3Class::Set_Value 0x765BB0), 0x765BE0 (the default colours) and 0x765E40
**	(one colour set, clamped to 0..1 through WWMath::Clamp; the three parts clamped into a local Vector3 first, in order),
**	all three called by SpaceClientClass 0x747FA0 ('/resetcolor', '/setcolor'; B9-2, 2026-11-13). Interim placement (D137):
**	the file name is the constructor's address; move the functions when the client's file is known.
*/
