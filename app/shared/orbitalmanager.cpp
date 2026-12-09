// Earth & Beyond client (reconstruction): app\shared\orbitalmanager.cpp (the client's __FILE__ 0xB759A0). Notes at the end.
#include "orbitalmanager.h"
#include "..\client\sclient.h"
#include "..\client\co.h"
#include "spln_db.h"
#include "ini.h"
#include "curve.h"
#include "rendobj.h"
#include "camera.h"
#include "scene.h"
#include "mesh.h"
#include "matrix3.h"
#include "matrix3d.h"
#include "lineseg.h"
#include "colmath.h"
#include "castres.h"
#include "sampler.h"
#include "wwmath.h"
#include "wwprofile.h"
#include "..\shared\g_assert.h"
#include <math.h>
#include <stdio.h>
#include "auth_product.h"
#include "ro_funcs.h"
#include "..\client\unknown_75b7b0.h"


// (the view interface is OrbitalManagerViewInterfaceClass, in orbitalmanager.h)







// one orbital of orbital%04d.ini's [ORBITAL%3.3d] (0x70 bytes)
class OrbitalObjectClass  // NAME 5 thunk confirmed; was OrbitalObject
{
public:
	OrbitalObjectClass();  // NAME 2 builder: 0x4F28A0
	~OrbitalObjectClass();  // NAME 2 builder: 0x4F2930
	static OrbitalObjectClass *Create(INIClass &ini, const char *section, ClientClass *client);	// 0x4F2960  // NAME 1 [Create, ini, section, client]: neutral
	void Update(CameraClass *camera, float time);		// 0x4F2CB0  // NAME 1 neutral [camera 1, time 1]: what OrbitalManagerClass::Update passes

	RenderObjClass *Object;								// +0x00  // NAME 3 agree qwen+sonnet: the client's assert 'orb->Object'
	float StartAngle;									// +0x04  // NAME 3 agree qwen+sonnet: the INI key
	float RX;											// +0x08  // NAME 2: the INI key
	float RZ;											// +0x0C  // NAME 2: the INI key
	float Distance;										// +0x10  // NAME 3 agree qwen+sonnet: the INI key
	float OrbitsPerHour;								// +0x14  // NAME 3 agree qwen+sonnet: the INI key
	float PhasePerHour;									// +0x18  // NAME 3 agree qwen+sonnet: the INI key
	float LightRadius;									// +0x1C  // NAME 3 agree qwen+sonnet: the INI key
	bool EmitsLight;									// +0x20  // NAME 3 agree qwen+sonnet: the INI key
	Curve1DClass *LightIntensityR;						// +0x24  // NAME 2: the INI key
	Curve1DClass *LightIntensityG;						// +0x28  // NAME 2: the INI key
	Curve1DClass *LightIntensityB;						// +0x2C  // NAME 2: the INI key
	Curve1DClass *SkyIntensityR;						// +0x30  // NAME 2: the INI key
	Curve1DClass *SkyIntensityG;						// +0x34  // NAME 2: the INI key
	Curve1DClass *SkyIntensityB;						// +0x38  // NAME 2: the INI key
	Vector3 Direction;									// +0x3C (from the camera)  // NAME 1: neutral
	float Angle;										// +0x48 (the elevation)  // NAME 1: neutral
	float Time;											// +0x4C (the curves' time)  // NAME 1: neutral
	Vector3 LightValue;									// +0x50  // NAME 1: neutral
	Vector3 SkyValue;									// +0x5C  // NAME 1: neutral
	float Elevation;									// +0x68 (how far it is up)	// NAME 3 agree qwen+sonnet; was Unknown68
	float Visibility;									// +0x6C (how much of it is unblocked)	// NAME 3 agree qwen+sonnet; was Unknown6C
};


OrbitalObjectClass::OrbitalObjectClass() :  // NAME 2 builder
	Object(NULL),
	StartAngle(0),
	RX(0),
	RZ(0),
	Distance(100.0f),
	OrbitsPerHour(0),
	PhasePerHour(0),
	LightRadius(0.05f),
	EmitsLight(false),
	LightIntensityR(NULL),
	LightIntensityG(NULL),
	LightIntensityB(NULL),
	SkyIntensityR(NULL),
	SkyIntensityG(NULL),
	SkyIntensityB(NULL),
	Direction(1, 0, 0),
	Angle(0),
	Time(0),
	LightValue(0, 0, 0),
	SkyValue(0, 0, 0),
	Elevation(0),
	Visibility(1.0f)
{
}


OrbitalObjectClass::~OrbitalObjectClass()  // NAME 2 builder
{
	REF_PTR_RELEASE(Object);
}
















OrbitalObjectClass *OrbitalObjectClass::Create(INIClass &ini, const char *section, ClientClass *client)
{
	SplineDatabaseClass *splines = client->SplineDatabase;
	if (ini.Find_Section(section) == NULL) {
		return(NULL);
	}
	OrbitalObjectClass *orb = new OrbitalObjectClass;  // NAME 2 builder
	int object = ini.Get_Int(section, "OBJECT", 0);
	float scale = ini.Get_Float(section, "SCALE", 1.0f);
	Vector3 hsv;	// NAME 2 builder [hsv 2]: the HUE / SAT / VAL shift of the section
	hsv.X = ini.Get_Float(section, "HUE", 0);
	hsv.Y = ini.Get_Float(section, "SAT", 0);
	hsv.Z = ini.Get_Float(section, "VAL", 0);
	orb->Object = ClientObjectClass::Unknown_6F5140(object, client, scale, hsv);
	G_ASSERT(orb->Object);
	orb->StartAngle = ini.Get_Float(section, "STARTANGLE", 0);
	orb->RX = ini.Get_Float(section, "RX", 0);
	orb->RZ = ini.Get_Float(section, "RZ", 0);
	orb->Distance = ini.Get_Float(section, "DISTANCE", 100.0f);
	orb->OrbitsPerHour = ini.Get_Float(section, "ORBITSPERHOUR", 0);
	orb->PhasePerHour = ini.Get_Float(section, "PHASEPERHOUR", 0);
	orb->EmitsLight = ini.Get_Bool(section, "EMITS_LIGHT", false);
	if (orb->EmitsLight) {
		char name[100];
		ini.Get_String(section, "LIGHTINTENSITY", "LightIntensity.Sun", name, sizeof(name));
		splines->Get_Color_Curves(name, &orb->LightIntensityR, &orb->LightIntensityG, &orb->LightIntensityB);
		ini.Get_String(section, "SKYINTENSITY", "SkyIntensity.Sun", name, sizeof(name));
		splines->Get_Color_Curves(name, &orb->SkyIntensityR, &orb->SkyIntensityG, &orb->SkyIntensityB);
		orb->LightRadius = ini.Get_Float(section, "LIGHTRADIUS", 0);
		if (orb->LightRadius == 0) {
			orb->LightRadius = (float)atan(orb->Object->Get_Bounding_Sphere().Radius / orb->Distance);
		}
	}
	if (orb->Object == NULL) {
		delete orb;
		orb = NULL;
	}
	if (ini.Get_Bool(section, "FORCE_VISIBLE", false)) {
		orb->Object->Set_Force_Visible(true);
	}
	Unknown_496AE0(orb->Object, true);
	Set_MeshModel_Flag(orb->Object, 0x200, 0);
	Set_MeshModel_Flag(orb->Object, 0x800, 0);
	return(orb);
}


// NOT EXACT 0x4F2CB0: masked residue 4 rows (frame symbol for symbol the client's): the cross product's fmul operands load x before z (client: z first)
void OrbitalObjectClass::Update(CameraClass *camera, float time)
{
	WWPROFILE("OrbitalObject::Update");
	Vector3 down(0, 0, -1); float orbit = (time * OrbitsPerHour * 2.0f + StartAngle) * WWMATH_PI;
	Matrix3D rot(true);
	rot.Rotate_Z(RZ * WWMATH_PI);
	float a = RX * WWMATH_PI;
	rot.Rotate_X(sinf(a), cosf(a));
	rot.Rotate_Y(sinf(-orbit), cosf(-orbit));
	Vector3 *pdir = &Direction; Matrix3D::Rotate_Vector(rot, down, pdir); Vector3 &dir = *pdir;
	Vector3 pos = Distance * dir + camera->Get_Transform().Get_Translation();
	Vector3 x = -dir;
	Vector4 row0 = rot[0], row1 = rot[1], row2 = rot[2];	// NAME 2 builder [row0, row1, row2]: copies of rot's rows (each X then heads its own symbol)
	Vector3 z(row0.X, row1.X, row2.X);	// NAME 2 builder: the transform's Z axis, rot's X column
	Vector3 y;
	Vector3::Cross_Product(z, x, &y);
	Matrix3D tm;
	tm.Set(x.X, y.X, z.X, pos.X, x.Y, y.Y, z.Y, pos.Y, x.Z, y.Z, z.Z, pos.Z);
	Object->Set_Transform(tm);
	if (EmitsLight) {
		Angle = WWMATH_PI / 2 - (float)acos(dir.Z);
		Time = Angle * (1.0f / WWMATH_PI) + 0.5f;
		LightIntensityR->Evaluate(Time, &LightValue.X);
		LightIntensityG->Evaluate(Time, &LightValue.Y);
		LightIntensityB->Evaluate(Time, &LightValue.Z);
		SkyIntensityR->Evaluate(Time, &SkyValue.X);
		SkyIntensityG->Evaluate(Time, &SkyValue.Y);
		SkyIntensityB->Evaluate(Time, &SkyValue.Z);
		Elevation = (Angle + LightRadius) / (LightRadius + LightRadius);
		if (Elevation > 1.0f) {
			Elevation = 1.0f;
		}
	}
}


OrbitalManagerClass::OrbitalManagerClass(ClientClass *client, OrbitalManagerViewInterfaceClass *view_interface) :
	Client(client),
	ViewInterface(view_interface)
{
	Unknown_4F3310();
	QMCSamplingClass sampler(2);
	for (int i = 0; i < 16; i++) {
		sampler.Sample(&QMCSamples[i].X);
	}
}

















































































void OrbitalManagerClass::Unknown_4F3310()
{
	G_ASSERT(ViewInterface);
	SimpleSceneClass *scene = ViewInterface->Get_Orbital_Scene();  // NAME 2 builder
	for (std::vector<OrbitalObjectClass *>::iterator it = Orbitals.begin(); it != Orbitals.end(); it++) {  // NAME 1 neutral
		OrbitalObjectClass *orb = *it;  // NAME 2 builder
		if (scene != NULL) {
			scene->Remove_Render_Object(orb->Object);
		}
		delete orb;
	}
	Orbitals.clear();
	Unknown14.Set(0, 0, 0);
	Unknown20.Set(0, 0, 1);
	SunAngle = 0;
	ShadowBias = 0;
	Unknown34.Set(0, 0, 0);
	TotalLight.Set(0, 0, 0);
	Unknown4C = false;
	SkyColor[0] = NULL;
	SkyColor[1] = NULL;
	SkyColor[2] = NULL;
	LightColor[0] = NULL;
	LightColor[1] = NULL;
	LightColor[2] = NULL;
	SkyEmissive[0] = NULL;
	SkyEmissive[1] = NULL;
	SkyEmissive[2] = NULL;
	for (int i = 0; i < 5; i++) {
		LightColors[i].Set(0, 0, 0, 0);
		UnknownD8[i].Set(0, 0, 0);
		Unknown114[i].Set(0.5f, 0.5f, 0);
	}
	NearPlane = 1.0f;
	Unknown54 = 1.0f;
	Unknown58.Set(0, 0, 0);
}





void OrbitalManagerClass::Load_Orbitals(INIClass &ini)
{
	G_ASSERT(ViewInterface);
	SimpleSceneClass *OrbitalScene = ViewInterface->Get_Orbital_Scene();  // NAME 5 assert: 'OrbitalScene' l.338
	G_ASSERT(OrbitalScene);
	SplineDatabaseClass *splines = Client->SplineDatabase;
	char name[100];
	ini.Get_String("ORBITALS", "LIGHTCOLOR", "LightColor.Earth", name, sizeof(name));
	splines->Get_Color_Curves(name, &LightColor[0], &LightColor[1], &LightColor[2]);
	ini.Get_String("ORBITALS", "SKYCOLOR", "SkyColor.Earth", name, sizeof(name));
	splines->Get_Color_Curves(name, &SkyColor[0], &SkyColor[1], &SkyColor[2]);
	ini.Get_String("ORBITALS", "SKYEMISSIVE", "SkyEmissive.Default", name, sizeof(name));
	splines->Get_Color_Curves(name, &SkyEmissive[0], &SkyEmissive[1], &SkyEmissive[2]);
	Load_Lights(&ini);
	int count = ini.Get_Int("ORBITALS", "NUM_ORBITALS", 0);
	bool first = true;
	for (int i = 0; i < count; i++) {
		sprintf(name, "ORBITAL%3.3d", i);
		OrbitalObjectClass *orb = OrbitalObjectClass::Create(ini, name, Client);  // NAME 2 builder
		if (orb != NULL) {
			Orbitals.push_back(orb);
			OrbitalScene->Add_Render_Object(orb->Object);
			float radius = orb->Object->Get_Bounding_Sphere().Radius;
			if (first) {
				first = false;
				NearPlane = orb->Distance - radius;
				Unknown54 = radius + orb->Distance;
			} else {
				NearPlane = WWMath::Min(NearPlane, orb->Distance - radius);
				Unknown54 = WWMath::Max(Unknown54, radius + orb->Distance);
			}
		}
	}
	if (NearPlane < 1.0f) {
		NearPlane = 1.0f;
	}
	if (Unknown54 < NearPlane) {
		Unknown54 = NearPlane + 1.0f;
	}
	SkyEmissive[0]->Evaluate(0, &Unknown58.X);
	SkyEmissive[1]->Evaluate(0, &Unknown58.Y);
	SkyEmissive[2]->Evaluate(0, &Unknown58.Z);
}











bool OrbitalManagerClass::Load_Lights(INIClass *ini)
{
	G_ASSERT(ViewInterface);
	char filename[64];
	_snprintf(filename, sizeof(filename), "light_sector%04d.ini", ViewInterface->Get_Sector());
	INIClass light_ini(filename);
	if (light_ini.Is_Loaded()) {
		Unknown_4F38E0(light_ini);
		return(true);
	}
	if (ini != NULL) {
		Unknown_4F38E0(*ini);
		return(true);
	}
	return(false);
}


void OrbitalManagerClass::Unknown_4F38E0(INIClass &ini)  // NAME 1 neutral
{
	LightColors[0].X = ini.Get_Float("LIGHTS", "KEYR", 0);
	LightColors[0].Y = ini.Get_Float("LIGHTS", "KEYG", 0);
	LightColors[0].Z = ini.Get_Float("LIGHTS", "KEYB", 0);
	LightColors[0].W = ini.Get_Float("LIGHTS", "KEYI", 0);
	UnknownD8[0].X = ini.Get_Float("LIGHTS", "KEYX", 0);
	UnknownD8[0].Y = ini.Get_Float("LIGHTS", "KEYY", 0);
	UnknownD8[0].Z = ini.Get_Float("LIGHTS", "KEYZ", 0);
	LightColors[1].X = ini.Get_Float("LIGHTS", "RKEYR", 0);
	LightColors[1].Y = ini.Get_Float("LIGHTS", "RKEYG", 0);
	LightColors[1].Z = ini.Get_Float("LIGHTS", "RKEYB", 0);
	LightColors[1].W = ini.Get_Float("LIGHTS", "RKEYI", 0);
	UnknownD8[1].X = ini.Get_Float("LIGHTS", "RKEYX", 0);
	UnknownD8[1].Y = ini.Get_Float("LIGHTS", "RKEYY", 0);
	UnknownD8[1].Z = ini.Get_Float("LIGHTS", "RKEYZ", 0);
	LightColors[2].X = ini.Get_Float("LIGHTS", "CAMERAR", 0);
	LightColors[2].Y = ini.Get_Float("LIGHTS", "CAMERAG", 0);
	LightColors[2].Z = ini.Get_Float("LIGHTS", "CAMERAB", 0);
	LightColors[2].W = ini.Get_Float("LIGHTS", "CAMERAI", 0);
	UnknownD8[2].X = ini.Get_Float("LIGHTS", "CAMERAX", 0);
	UnknownD8[2].Y = ini.Get_Float("LIGHTS", "CAMERAY", 0);
	UnknownD8[2].Z = ini.Get_Float("LIGHTS", "CAMERAZ", 0);
	LightColors[3].X = ini.Get_Float("LIGHTS", "RCAMERAR", 0);
	LightColors[3].Y = ini.Get_Float("LIGHTS", "RCAMERAG", 0);
	LightColors[3].Z = ini.Get_Float("LIGHTS", "RCAMERAB", 0);
	LightColors[3].W = ini.Get_Float("LIGHTS", "RCAMERAI", 0);
	UnknownD8[3].X = ini.Get_Float("LIGHTS", "RCAMERAX", 0);
	UnknownD8[3].Y = ini.Get_Float("LIGHTS", "RCAMERAY", 0);
	UnknownD8[3].Z = ini.Get_Float("LIGHTS", "RCAMERAZ", 0);
	LightColors[4].X = ini.Get_Float("LIGHTS", "AMBIENTR", 0);
	LightColors[4].Y = ini.Get_Float("LIGHTS", "AMBIENTG", 0);
	LightColors[4].Z = ini.Get_Float("LIGHTS", "AMBIENTB", 0);
	LightColors[4].W = ini.Get_Float("LIGHTS", "AMBIENTI", 0);
	Unknown114[0].X = ini.Get_Float("PICKER", "PKX", 0.5f);
	Unknown114[0].Y = ini.Get_Float("PICKER", "PKY", 0.5f);
	Unknown114[0].Z = ini.Get_Float("PICKER", "PKZ", 0);
	Unknown114[1].X = ini.Get_Float("PICKER", "PRKX", 0.5f);
	Unknown114[1].Y = ini.Get_Float("PICKER", "PRKY", 0.5f);
	Unknown114[1].Z = ini.Get_Float("PICKER", "PRKZ", 0);
	Unknown114[2].X = ini.Get_Float("PICKER", "PCX", 0.5f);
	Unknown114[2].Y = ini.Get_Float("PICKER", "PCY", 0.5f);
	Unknown114[2].Z = ini.Get_Float("PICKER", "PCZ", 0);
	Unknown114[3].X = ini.Get_Float("PICKER", "PRCX", 0.5f);
	Unknown114[3].Y = ini.Get_Float("PICKER", "PRCY", 0.5f);
	Unknown114[3].Z = ini.Get_Float("PICKER", "PRCZ", 0);
	Unknown114[4].X = ini.Get_Float("PICKER", "PAX", 0.5f);
	Unknown114[4].Y = ini.Get_Float("PICKER", "PAY", 0.5f);
	Unknown114[4].Z = ini.Get_Float("PICKER", "PAZ", 0);
}


void OrbitalManagerClass::Unknown_4F3EF0()
{
	INIClass ini;
	ini.Put_Float("LIGHTS", "KEYR", LightColors[0].X);
	ini.Put_Float("LIGHTS", "KEYG", LightColors[0].Y);
	ini.Put_Float("LIGHTS", "KEYB", LightColors[0].Z);
	ini.Put_Float("LIGHTS", "KEYI", LightColors[0].W);
	ini.Put_Float("LIGHTS", "KEYX", UnknownD8[0].X);
	ini.Put_Float("LIGHTS", "KEYY", UnknownD8[0].Y);
	ini.Put_Float("LIGHTS", "KEYZ", UnknownD8[0].Z);
	ini.Put_Float("LIGHTS", "RKEYR", LightColors[1].X);
	ini.Put_Float("LIGHTS", "RKEYG", LightColors[1].Y);
	ini.Put_Float("LIGHTS", "RKEYB", LightColors[1].Z);
	ini.Put_Float("LIGHTS", "RKEYI", LightColors[1].W);
	ini.Put_Float("LIGHTS", "RKEYX", UnknownD8[1].X);
	ini.Put_Float("LIGHTS", "RKEYY", UnknownD8[1].Y);
	ini.Put_Float("LIGHTS", "RKEYZ", UnknownD8[1].Z);
	ini.Put_Float("LIGHTS", "CAMERAR", LightColors[2].X);
	ini.Put_Float("LIGHTS", "CAMERAG", LightColors[2].Y);
	ini.Put_Float("LIGHTS", "CAMERAB", LightColors[2].Z);
	ini.Put_Float("LIGHTS", "CAMERAI", LightColors[2].W);
	ini.Put_Float("LIGHTS", "CAMERAX", UnknownD8[2].X);
	ini.Put_Float("LIGHTS", "CAMERAY", UnknownD8[2].Y);
	ini.Put_Float("LIGHTS", "CAMERAZ", UnknownD8[2].Z);
	ini.Put_Float("LIGHTS", "RCAMERAR", LightColors[3].X);
	ini.Put_Float("LIGHTS", "RCAMERAG", LightColors[3].Y);
	ini.Put_Float("LIGHTS", "RCAMERAB", LightColors[3].Z);
	ini.Put_Float("LIGHTS", "RCAMERAI", LightColors[3].W);
	ini.Put_Float("LIGHTS", "RCAMERAX", UnknownD8[3].X);
	ini.Put_Float("LIGHTS", "RCAMERAY", UnknownD8[3].Y);
	ini.Put_Float("LIGHTS", "RCAMERAZ", UnknownD8[3].Z);
	ini.Put_Float("LIGHTS", "AMBIENTR", LightColors[4].X);
	ini.Put_Float("LIGHTS", "AMBIENTG", LightColors[4].Y);
	ini.Put_Float("LIGHTS", "AMBIENTB", LightColors[4].Z);
	ini.Put_Float("LIGHTS", "AMBIENTI", LightColors[4].W);
	ini.Put_Float("PICKER", "PKX", Unknown114[0].X);
	ini.Put_Float("PICKER", "PKY", Unknown114[0].Y);
	ini.Put_Float("PICKER", "PKZ", Unknown114[0].Z);
	ini.Put_Float("PICKER", "PRKX", Unknown114[1].X);
	ini.Put_Float("PICKER", "PRKY", Unknown114[1].Y);
	ini.Put_Float("PICKER", "PRKZ", Unknown114[1].Z);
	ini.Put_Float("PICKER", "PCX", Unknown114[2].X);
	ini.Put_Float("PICKER", "PCY", Unknown114[2].Y);
	ini.Put_Float("PICKER", "PCZ", Unknown114[2].Z);
	ini.Put_Float("PICKER", "PRCX", Unknown114[3].X);
	ini.Put_Float("PICKER", "PRCY", Unknown114[3].Y);
	ini.Put_Float("PICKER", "PRCZ", Unknown114[3].Z);
	ini.Put_Float("PICKER", "PAX", Unknown114[4].X);
	ini.Put_Float("PICKER", "PAY", Unknown114[4].Y);
	ini.Put_Float("PICKER", "PAZ", Unknown114[4].Z);
	char filename[64];
	_snprintf(filename, sizeof(filename), "light_sector%04d.ini", ViewInterface->Get_Sector());
	ini.Save(filename);
}



// @0x4F45A0
void OrbitalManagerClass::Update(CameraClass *camera, float time, bool planet)  // NAME 2 builder
{
	WWPROFILE("OrbitalManager::Update");
	std::vector<OrbitalObjectClass *>::iterator it;  // NAME 1 neutral
	for (it = Orbitals.begin(); it != Orbitals.end(); it++) {
		(*it)->Update(camera, time);
	}
	Unknown14.Set(0, 0, 0);
	Unknown20.Set(0, 0, 1);
	SunAngle = 0;
	ShadowBias = 0;
	Unknown34.Set(0, 0, 0);
	TotalLight.Set(0, 0, 0);
	Unknown4C = false;
	float brightest = -1.0f;
	for (it = Orbitals.begin(); it != Orbitals.end(); it++) {
		OrbitalObjectClass *orb = *it;  // NAME 2 builder
		if (orb->EmitsLight) {
			if (!planet || orb->Elevation >= 0.0f) {
				SphereClass sphere = orb->Object->Get_Bounding_Sphere();
				Vector3 center = sphere.Center;
				float radius = sphere.Radius * 0.6f;
				int blocked = 0;
				for (int i = 0; i < 16; i++) {
					float angle = QMCSamples[i].X * (WWMATH_PI * 2.0f);
					CastResultStruct result;
					float r = WWMath::Sqrt((1.0f - QMCSamples[i].Y) * QMCSamples[i].Y);
					float d = r * radius * 2.0f;
					float s = WWMath::Sin(angle);
					float c = WWMath::Cos(angle);
					Vector3 point = Vector3(c * d, s * d, (1.0f - 2.0f * QMCSamples[i].Y) * radius) + center;
					LineSegClass ray(camera->Get_Position(), point);
					for (std::vector<OrbitalObjectClass *>::iterator other = Orbitals.begin(); other != Orbitals.end(); other++) {  // NAME 2 builder
						if (orb != *other) { const SphereClass &other_sphere = (*other)->Object->Get_Bounding_Sphere();
							if (CollisionMath::Collide(ray, other_sphere, &result)) {
								blocked++;
								break;
							}
						}
					}
				}
				orb->Visibility = (float)(16 - blocked) * 0.0625f;
			} else {
				orb->Visibility = 0;
			}
		}
	}
	OrbitalObjectClass *sun = NULL;  // NAME 2 builder
	for (it = Orbitals.begin(); it != Orbitals.end(); it++) {
		OrbitalObjectClass *orb = *it;  // NAME 2 builder
		if (orb->EmitsLight) {
			if (!planet) {
				orb->Elevation = 1.0f;
			}
			if (orb->Elevation > 0.0f) {
				bool is_sun = false;
				float bright = orb->LightValue.Length2() * orb->Elevation * orb->Visibility;
				if (Unknown4C) {
					if (brightest < bright) {
						brightest = bright;
						is_sun = true;
					}
				} else {
					brightest = bright;
					Unknown4C = true;
					is_sun = true;
				}
				Vector3 sky;
				SkyColor[0]->Evaluate(orb->Time, &sky.X);
				SkyColor[1]->Evaluate(orb->Time, &sky.Y);
				SkyColor[2]->Evaluate(orb->Time, &sky.Z);
				sky.X *= orb->SkyValue.X;
				sky.Y *= orb->SkyValue.Y;
				sky.Z *= orb->SkyValue.Z;
				Unknown34 += orb->Elevation * sky * orb->Visibility;
				Vector3 light; LightColor[0]->Evaluate(orb->Time, &light.X);
				LightColor[1]->Evaluate(orb->Time, &light.Y);
				LightColor[2]->Evaluate(orb->Time, &light.Z);
				light.X *= orb->LightValue.X;
				light.Y *= orb->LightValue.Y;
				light.Z *= orb->LightValue.Z;
				TotalLight += orb->Elevation * light * orb->Visibility;
				if (is_sun) {
					Unknown14 = light;
					Unknown20 = orb->Direction;
					SunAngle = orb->Angle;
					ShadowBias = orb->LightRadius;
					sun = orb;
				}
			}
		}
	}
	Unknown14.X = WWMath::Clamp(Unknown14.X, 0.0f, 1.0f);
	Unknown14.Y = WWMath::Clamp(Unknown14.Y, 0.0f, 1.0f);
	Unknown14.Z = WWMath::Clamp(Unknown14.Z, 0.0f, 1.0f);
	Unknown34.X = WWMath::Clamp(Unknown34.X, 0.0f, 1.0f);
	Unknown34.Y = WWMath::Clamp(Unknown34.Y, 0.0f, 1.0f);
	Unknown34.Z = WWMath::Clamp(Unknown34.Z, 0.0f, 1.0f);
	TotalLight.X = WWMath::Clamp(TotalLight.X, 0.0f, 1.0f);
	TotalLight.Y = WWMath::Clamp(TotalLight.Y, 0.0f, 1.0f);
	TotalLight.Z = WWMath::Clamp(TotalLight.Z, 0.0f, 1.0f);
	for (it = Orbitals.begin(); it != Orbitals.end(); it++) {
		OrbitalObjectClass *orb = *it;  // NAME 2 builder
		if (orb->PhasePerHour == 0.0f && !planet) {
			if (orb != sun) {
				Vector3 dir = sun->Object->Get_Position() - orb->Object->Get_Position();
				dir.Normalize();
				Update_Planet_Phase_From_Sun(orb->Object, dir, camera->Get_Position());
			}
		} else {
			float phase = time * orb->PhasePerHour;
			Unknown_75B7B0(orb->Object, phase);
		}
	}
}






























































































OrbitalManagerClass::~OrbitalManagerClass()
{
	Unknown_4F3310();
	G_ASSERT(ViewInterface);
	delete ViewInterface;
	ViewInterface = NULL;
}


float OrbitalManagerClass::Unknown_4F5090(RenderObjClass *obj)  // NAME 1 neutral
{
	for (std::vector<OrbitalObjectClass *>::iterator it = Orbitals.begin(); it != Orbitals.end(); it++) {  // NAME 1 neutral
		OrbitalObjectClass *orb = *it;  // NAME 2 builder
		if (orb->Object == obj) {
			return(orb->Visibility);
		}
	}
	return(1.0f);
}


const Vector4 &OrbitalManagerClass::Get_Light_Color(int index)
{
	return(LightColors[index]);
}


void OrbitalManagerClass::Set_Light_Color(int index, const Vector4 &value)
{
	LightColors[index] = value;
}


const Vector3 &OrbitalManagerClass::Get_Light_Offset(int index)
{
	return(UnknownD8[index]);
}


void OrbitalManagerClass::Set_Light_Offset(int index, const Vector3 &value)
{
	UnknownD8[index] = value;
}


const Vector3 &OrbitalManagerClass::Unknown_4F51A0(int index)  // NAME 1 neutral
{
	return(Unknown114[index]);
}


void OrbitalManagerClass::Unknown_4F51C0(int index, const Vector3 &value)  // NAME 1 neutral
{
	Unknown114[index] = value;
}

/*
**	Reconstruction notes (WE4, 2026-11-07)
**	The client's window 0x4F28A0-0x4F51C0 (__FILE__ 0xB759A0 'e:\build\beta\G\app\shared\orbitalmanager.cpp';
**	asserts 'orb->Object' l.131, 'ViewInterface' l.294 / 336 / 390 / 728, 'OrbitalScene' l.338), then its
**	vector<OrbitalObjectClass *> instantiations 0x4F5200 (destructor), 0x4F5240 (_Destroy), 0x4F5260 (insert),
**	0x4F5500 (copy). Profile labels 'OrbitalObjectClass::Update', 'OrbitalManagerClass::Update' (WWPROFILE, as cordmgr.cpp).
**	The INI keys of orbital%04d.ini's [ORBITALS] / [ORBITAL%3.3d] and light_sector%04d.ini's [LIGHTS] / [PICKER]
**	name the members. 0x4F3EF0 writes [LIGHTS] / [PICKER] back to light_sector%04d.ini (the light editor 0x586800).
*/
