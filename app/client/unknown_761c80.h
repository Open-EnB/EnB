// Earth & Beyond client (reconstruction): app\client\unknown_761c80.h, a simple scene that lights each of its render
// objects through a light environment of its own: the starbase view's +0x70 scene (sbaseview.cpp). No string names
// the file: unknown_761c80.cpp and this header are interim names (D137), the object 0x761C80-0x76304F (after
// env_map_manager.cpp's vector helpers, before proj_decal_manager.cpp's first function 0x763050).
#ifndef UNKNOWN_761C80_H  // NAME 1 [unknown_761c80.h]: interim header name (D137)
#define UNKNOWN_761C80_H
#include <string>	// std::string with its streams (hash_map.h brings only <xstring>): ctype<unsigned short>::id's initialiser, which the client's objects including this header have
#include <hash_map.h>
#include "unknown_robj_hash.h"	// hash<RenderObjClass *>
#include "scene.h"
#include "vector3.h"

class LightClass;
class LightEnvironmentClass;
class RenderObjClass;
class RenderInfoClass;

// The scene (0xC8 bytes; constructor 0x761C80, vtable 0xB03E4C, destructor 0x761F70, deleting 0x761EB0). Its render
// objects given a light environment (Add_Light_Environment) are lit by it: reset to the object's position and
// AmbientColor each frame, with every light of the scene's LightList; the others share DefaultLightEnvironment
// (a white ambient Light only).
class LightSceneClass : public SimpleSceneClass  // NAME 5 thunk confirmed; was Unknown761C80Class: 7 of 12 slots land, chance 4.6e-13 (FS 2026-12-04)
{
public:
	LightSceneClass();								// 0x761C80  // NAME 5 thunk confirmed
	virtual ~LightSceneClass();						// 0x761F70  // NAME 5 thunk confirmed

	virtual int Get_Scene_ID() const { return(0x10001); }	// +0x08 0x761E90

	virtual void Add_Render_Object(RenderObjClass *obj);		// +0x0C 0x7623D0  // NAME 2 builder [obj 2]
	virtual void Remove_Render_Object(RenderObjClass *obj);		// +0x10 0x762410 (its light environment deleted)  // NAME 2 builder [obj 2]

	void Add_Light_Environment(RenderObjClass *obj);			// 0x7621A0 (ui_starbase.cpp: the avatars and ships)  // NAME 2: what it does
	LightEnvironmentClass *Get_Light_Environment(RenderObjClass *obj);	// 0x762790 (no caller)  // NAME 3 agree qwen+sonnet; was Peek_Light_Environment: what it does
	void Remove_Light_Environment(RenderObjClass *obj);		// 0x762800 (no caller)  // NAME 3 agree qwen+sonnet: what it does
	void Set_Fill_Intensity(float intensity);					// 0x762920 (each environment's FillIntensity)  // NAME 3 agree qwen+sonnet: LightEnvironmentClass's
	void Set_Ambient_Color(const Vector3 &color);		// 0x762940 (each environment's scene ambient)  // NAME 3 agree qwen+sonnet; was Set_Environment_Ambient: what it does

protected:
	virtual void Customized_Render(RenderInfoClass &rinfo);	// +0x50 0x762520  // NAME 2 builder [rinfo 2]

	LightClass *Light;									// +0x98 (white ambient, DefaultLightEnvironment's light)  // NAME 2: its type
	LightEnvironmentClass *DefaultLightEnvironment;		// +0x9C  // NAME 3 agree qwen+sonnet: what it holds
	Vector3 AmbientColor;							// +0xA0  // NAME 3 agree qwen+sonnet; was EnvironmentAmbient: what it holds
	float FillIntensity;								// +0xAC (0.5)  // NAME 3 agree qwen+sonnet: LightEnvironmentClass's
	std::hash_map<RenderObjClass *, LightEnvironmentClass *> LightEnvironmentMap;	// +0xB0 (100 buckets)  // NAME 3 agree qwen+sonnet; was LightEnvironments: what it holds
};

#endif // UNKNOWN_761C80_H
