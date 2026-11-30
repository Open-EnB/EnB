// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\soptions.h (name assumed from soptions.cpp)
**
**	SpaceClientOptionsClass, the client's options: SpaceClientClass's second base (+0x1150). 0x48 bytes, constructor
**	0x75A280 (the render budgets from the registry key 'Software\Westwood Studios\Earth and
**	Beyond\Render', read only), destructor 0x75A4E0, vtable 0xB03C00 (one slot; SpaceClientClass's copy
**	0xB0323C), soptions.cpp (docs/kernel-map-step9.md 2.2, D90 9d).
*/



#if defined(_MSC_VER)
#pragma once
#endif

#ifndef SOPTIONS_H  // NAME 2 d24 [soptions.h]: header name assumed from the client's soptions.cpp
#define SOPTIONS_H

#include "vector.h"

class INIClass;

// One camera mode (0x14 bytes): 0x75A5F0 reads them from an INI section by these key names
struct CameraModeStruct		// NAME 2: what it holds
{
	float Heading;										// +0x00 'Heading' (degrees in the INI, radians here)
	float Distance;										// +0x04 'Distance'
	float Tilt;											// +0x08 'Tilt' (radians)
	float FOV;											// +0x0C 'FOV' (radians; 90 degrees by default)
	float ElevationOffset;								// +0x10 'ElevationOffset'

	bool operator==(const CameraModeStruct &that) const { return(Heading == that.Heading && Distance == that.Distance && Tilt == that.Tilt && FOV == that.FOV && ElevationOffset == that.ElevationOffset); }	// VectorClass's ID 0x75A960 compares the five in order
	bool operator!=(const CameraModeStruct &that) const { return(!(*this == that)); }	// VectorClass's operator== 0x75A790
};

class SpaceClientOptionsClass  // NAME 5: thunk order C, binary.md 5.11
{
public:
	SpaceClientOptionsClass();									// 0x75A280
	~SpaceClientOptionsClass();									// 0x75A4E0 (not virtual: it stores its vtable first)

	virtual unsigned Set_Camera_Mode(unsigned cameramode);	// +0x00 0x75A530 (returns the mode: 0x75A5D0 hands it on to SpaceClientClass 0x7436A0; assert 'cameramode >=0 && cameramode < CameraModeCount', l.53)  // NAME 3 agree qwen+sonnet: what it does
	CameraModeStruct &Get_Current_Camera_Mode() { return(CameraModes[CurrentCameraMode]); }	// (inline: SpaceClientClass::Init 0x741180 reads the mode through this base, [edi+0x2C] / [edi+0x3C] with edi = this+0x1150)  // NAME 3 agree qwen+sonnet; was Current_Camera_Mode: what it returns
	void Unknown_75A570();								// 0x75A570
	void Unknown_75A5A0();								// 0x75A5A0
	unsigned Unknown_75A5D0();								// 0x75A5D0 (SpaceClientClass::Init without 'Bridge_Mode'; 0x7436A0 prints its result as the 3rd-person mode)
	void Load_Camera_Mode(INIClass &ini, const char *section);	// 0x75A5F0 (assert 'CameraModeCount <= (unsigned int)CameraModes.Length()', l.93)  // NAME 2: what it does  // NAME 1 [ini, section]: the arguments' order is unchecked

	bool Unknown04;										// +0x04
	bool Unknown05;										// +0x05
	bool Unknown06;										// +0x06 (true)
	int PolyBudget;										// +0x08 the registry's 'PolyBudget'  // NAME 2 builder: the registry value's name
	int StarBudget;										// +0x0C 'StarBudget'  // NAME 2 builder: the registry value's name
	int LandPolyBudget;									// +0x10 'LandPolyBudget'  // NAME 3 agree qwen+sonnet: the registry value's name
	int LandLOD;										// +0x14 'LandLOD'  // NAME 2 builder: the registry value's name
	int TextureReduction;								// +0x18 'TextureReduction'  // NAME 2 builder: the registry value's name
	float GlobalZ;										// +0x1C (0: the constructor; SpaceClientClass 0x745080 pushes it as Put_Float's float to settings.ini's 'Lights' 'GlobalZ'; the registry's 'TextureFilter' goes to a local)  // NAME 2 builder: the INI entry 0x745080 writes
	bool Unknown20;										// +0x20
	float Unknown24;									// +0x24 (2.0)
	bool Unknown28;										// +0x28 (true)
	unsigned CurrentCameraMode;								// +0x2C (Set_Camera_Mode's; SpaceClientClass::Init indexes CameraModes with it)  // NAME 3 agree qwen+sonnet; was CameraMode: the assert's 'cameramode'
	unsigned CameraModeCount;							// +0x30 (the assert's name)
	unsigned LastCameraMode;							// +0x34 (1; Set_Camera_Mode keeps the last mode that isn't 0)  // NAME 2: what it holds
	VectorClass<CameraModeStruct> CameraModes;			// +0x38 vtable 0xB03C04 (the assert's name)
};

#endif
