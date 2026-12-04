// Earth & Beyond client (reconstruction): app\packets\pkserverparameters.cpp. Notes at the end of the file.
#include "pkserverparameters.h"
#include <stdio.h>

ServerParametersPacketClass::ServerParametersPacketClass(float zband_min, float zband_max, const Vector2 &min, const Vector2 &max, float fog_near, float fog_far, int debris_mode, bool light_backdrop, bool fog_backdrop, bool swap_backdrop, float backdrop_fog_near, float backdrop_fog_far, float max_tilt, bool auto_level, float impulse_rate, float decay_velocity, float decay_spin, short backdrop_base_asset, unsigned int sector_num) :
	ZBandMin(zband_min),
	ZBandMax(zband_max),
	Min(min),
	Max(max),
	FogNear(fog_near),
	FogFar(fog_far),
	DebrisMode(debris_mode),
	LightBackdrop(light_backdrop),
	FogBackdrop(fog_backdrop),
	SwapBackdrop(swap_backdrop),
	BackdropFogNear(backdrop_fog_near),
	BackdropFogFar(backdrop_fog_far),
	MaxTilt(max_tilt),
	AutoLevel(auto_level),
	ImpulseRate(impulse_rate),
	DecayVelocity(decay_velocity),
	DecaySpin(decay_spin),
	BackdropBaseAsset(backdrop_base_asset),
	SectorNum(sector_num)
{
}

ServerParametersPacketClass::ServerParametersPacketClass(PacketClass *raw)
{
	raw->Get_Data(&ZBandMin, sizeof(ZBandMin));
	raw->Get_Data(&ZBandMax, sizeof(ZBandMax));
	raw->Get_Data(&Min, sizeof(Min));
	raw->Get_Data(&Max, sizeof(Max));
	raw->Get_Data(&FogNear, sizeof(FogNear));
	raw->Get_Data(&FogFar, sizeof(FogFar));
	raw->Get_Data(&DebrisMode, sizeof(DebrisMode));
	raw->Get_Data(&LightBackdrop, sizeof(LightBackdrop));
	raw->Get_Data(&FogBackdrop, sizeof(FogBackdrop));
	raw->Get_Data(&SwapBackdrop, sizeof(SwapBackdrop));
	raw->Get_Data(&BackdropFogNear, sizeof(BackdropFogNear));
	raw->Get_Data(&BackdropFogFar, sizeof(BackdropFogFar));
	raw->Get_Data(&MaxTilt, sizeof(MaxTilt));
	raw->Get_Data(&AutoLevel, sizeof(AutoLevel));
	raw->Get_Data(&ImpulseRate, sizeof(ImpulseRate));
	raw->Get_Data(&DecayVelocity, sizeof(DecayVelocity));
	raw->Get_Data(&DecaySpin, sizeof(DecaySpin));
	raw->Get_Data(&BackdropBaseAsset, sizeof(BackdropBaseAsset));
	raw->Get_Data(&SectorNum, sizeof(SectorNum));
}

PacketClass *ServerParametersPacketClass::Encode()
{
	PacketClass *raw = new PacketClass(66, Get_Data_Size());
	raw->Add_Data(&ZBandMin, sizeof(ZBandMin));
	raw->Add_Data(&ZBandMax, sizeof(ZBandMax));
	raw->Add_Data(&Min, sizeof(Min));
	raw->Add_Data(&Max, sizeof(Max));
	raw->Add_Data(&FogNear, sizeof(FogNear));
	raw->Add_Data(&FogFar, sizeof(FogFar));
	raw->Add_Data(&DebrisMode, sizeof(DebrisMode));
	raw->Add_Data(&LightBackdrop, sizeof(LightBackdrop));
	raw->Add_Data(&FogBackdrop, sizeof(FogBackdrop));
	raw->Add_Data(&SwapBackdrop, sizeof(SwapBackdrop));
	raw->Add_Data(&BackdropFogNear, sizeof(BackdropFogNear));
	raw->Add_Data(&BackdropFogFar, sizeof(BackdropFogFar));
	raw->Add_Data(&MaxTilt, sizeof(MaxTilt));
	raw->Add_Data(&AutoLevel, sizeof(AutoLevel));
	raw->Add_Data(&ImpulseRate, sizeof(ImpulseRate));
	raw->Add_Data(&DecayVelocity, sizeof(DecayVelocity));
	raw->Add_Data(&DecaySpin, sizeof(DecaySpin));
	raw->Add_Data(&BackdropBaseAsset, sizeof(BackdropBaseAsset));
	raw->Add_Data(&SectorNum, sizeof(SectorNum));
	return(raw);
}

int ServerParametersPacketClass::Get_Data_Size()
{
	return(sizeof(ZBandMin) + sizeof(ZBandMax) + sizeof(Min) + sizeof(Max) + sizeof(FogNear) + sizeof(FogFar) + sizeof(DebrisMode) + sizeof(LightBackdrop) + sizeof(FogBackdrop) + sizeof(SwapBackdrop) + sizeof(BackdropFogNear) + sizeof(BackdropFogFar) + sizeof(MaxTilt) + sizeof(AutoLevel) + sizeof(ImpulseRate) + sizeof(DecayVelocity) + sizeof(DecaySpin) + sizeof(BackdropBaseAsset) + sizeof(SectorNum));
}

int ServerParametersPacketClass::Get_Debug_String(char *buffer, int)  // NAME 5 thunk confirmed [buffer 2]; was Print
{
	return(sprintf(buffer, "%s { ZBandMin=%f ZBandMax=%f XMin=%f YMin = %f XMax = %f YMax = %f FogNear=%f FogFar=%f DebrisMode=%d LightBackdrop=%s FogBackdrop=%s SwapBackdrop=%s BackdropFogNear=%f BackdropFogFar=%f MaxTilt=%f AutoLevel=%s ImpulseRate=%f DecayVelocity=%f DecaySpin=%f BackdropBaseAsset=%hd SectorNum=%u}", "Server_Parameters",
		ZBandMin, ZBandMax, Min.X, Min.Y, Max.X, Max.Y, FogNear, FogFar, DebrisMode,
		LightBackdrop ? "true" : "false", FogBackdrop ? "true" : "false", SwapBackdrop ? "true" : "false",
		BackdropFogNear, BackdropFogFar, MaxTilt, AutoLevel ? "true" : "false", ImpulseRate, DecayVelocity, DecaySpin,
		BackdropBaseAsset, SectorNum));
}


/*
**	Reconstruction notes (pkserverparameters.cpp)
**
**	* Client 0x8A5AB0-0x8A60F0 (0x8A5A80 is the previous object's guarded static, 0xC416FC): SERVER_PARAMETERS
**	  66, written by hand (builder P4, 2026-10-26). Its implicit destructor is this object's (0x8A5BF0).
**	* The file name is provisional (no assert names it).
*/
