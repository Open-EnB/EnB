// Earth & Beyond client (reconstruction): app\shared\ terrain, the lighting, the lightmap upload and the horizon tables (file name unknown, interim: D137). Notes at the end.
#define ENABLE_WWPROFILE
#include "land.h"
#include "heightfield.h"
#include "texture.h"
#include "vertmaterial.h"
#include "dx8wrapper.h"
#include "dx8indexbuffer.h"
#include "vector2.h"
#include "surfaceclass.h"
#include "dx8vertexbuffer.h"
#include <windows.h>
#include "wwprofile.h"
#include "wwmath.h"
#include <math.h>
#include <queue>
#include "ini.h"
#include "targa.h"
#include "ffactory.h"
#include "wwfile.h"
#include "assetmgr.h"
#include "textureloader.h"
#include "mesh.h"
#include "meshmdl.h"
#include "ww3d.h"
#include "pot.h"
#include "camera.h"
#include "matrix4.h"
#include "aabox.h"
#include "matrix3d.h"
#include "matpass.h"
#include "obbox.h"
#include "rinfo.h"
#include "dx8fvf.h"
#include "vector.h"
#include "landdmap.h"
#include "texproject.h"
#include "quat.h"
#include "random.h"
#include "matinfo.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// NAME 2: per direction and per horizon angle step (256), the sky area term and the sun term (0xBDC0E8);
// defined before the code: its initialiser 0x46C710 (Vector3's empty constructor, a bare ret; CRT table
// entry 0xB6C1AC) opens the object, before 0x46C730
Vector3 LandHorizonTable[8][256];  // NAME 2 builder: what it holds

// NAME 1: unknown; the 256 unit normals Unknown_46F120 copies into Normals (0xAE8BBC .. 0xAE97BC, .rdata, 6-digit literals):
// index = azimuth * 16 + elevation, (cos a sqrt(1 - z^2), sin a sqrt(1 - z^2), z) with a = azimuth x 22.5 degrees, z = elevation / 16
static const float LandNormalTable[256][3] = {
	// azimuth 0 x 22.5 degrees, Z = 0 .. 15/16
	{ 1.0f, 0.0f, 0.0f }, { 0.998045f, 0.0f, 0.0625f }, { 0.992157f, 0.0f, 0.125f }, { 0.982265f, 0.0f, 0.1875f },
	{ 0.968246f, 0.0f, 0.25f }, { 0.949918f, 0.0f, 0.3125f }, { 0.927025f, 0.0f, 0.375f }, { 0.899218f, 0.0f, 0.4375f },
	{ 0.866025f, 0.0f, 0.5f }, { 0.826797f, 0.0f, 0.5625f }, { 0.780625f, 0.0f, 0.625f }, { 0.726184f, 0.0f, 0.6875f },
	{ 0.661438f, 0.0f, 0.75f }, { 0.582961f, 0.0f, 0.8125f }, { 0.484123f, 0.0f, 0.875f }, { 0.347985f, 0.0f, 0.9375f },
	// azimuth 1 x 22.5 degrees, Z = 0 .. 15/16
	{ 0.92388f, 0.382683f, 0.0f }, { 0.922073f, 0.381935f, 0.0625f }, { 0.916633f, 0.379682f, 0.125f }, { 0.907494f, 0.375896f, 0.1875f },
	{ 0.894543f, 0.370532f, 0.25f }, { 0.87761f, 0.363518f, 0.3125f }, { 0.856459f, 0.354757f, 0.375f }, { 0.830769f, 0.344116f, 0.4375f },
	{ 0.800103f, 0.331414f, 0.5f }, { 0.763861f, 0.316402f, 0.5625f }, { 0.721203f, 0.298732f, 0.625f }, { 0.670907f, 0.277899f, 0.6875f },
	{ 0.611089f, 0.253121f, 0.75f }, { 0.538586f, 0.22309f, 0.8125f }, { 0.447271f, 0.185266f, 0.875f }, { 0.321496f, 0.133168f, 0.9375f },
	// azimuth 2 x 22.5 degrees, Z = 0 .. 15/16
	{ 0.707107f, 0.707107f, 0.0f }, { 0.705724f, 0.705724f, 0.0625f }, { 0.701561f, 0.701561f, 0.125f }, { 0.694566f, 0.694566f, 0.1875f },
	{ 0.684653f, 0.684653f, 0.25f }, { 0.671693f, 0.671693f, 0.3125f }, { 0.655506f, 0.655506f, 0.375f }, { 0.635843f, 0.635843f, 0.4375f },
	{ 0.612372f, 0.612372f, 0.5f }, { 0.584634f, 0.584634f, 0.5625f }, { 0.551985f, 0.551985f, 0.625f }, { 0.51349f, 0.51349f, 0.6875f },
	{ 0.467707f, 0.467707f, 0.75f }, { 0.412216f, 0.412216f, 0.8125f }, { 0.342327f, 0.342327f, 0.875f }, { 0.246063f, 0.246063f, 0.9375f },
	// azimuth 3 x 22.5 degrees, Z = 0 .. 15/16
	{ 0.382683f, 0.92388f, 0.0f }, { 0.381935f, 0.922073f, 0.0625f }, { 0.379682f, 0.916633f, 0.125f }, { 0.375896f, 0.907494f, 0.1875f },
	{ 0.370532f, 0.894543f, 0.25f }, { 0.363518f, 0.87761f, 0.3125f }, { 0.354757f, 0.856459f, 0.375f }, { 0.344116f, 0.830769f, 0.4375f },
	{ 0.331414f, 0.800103f, 0.5f }, { 0.316402f, 0.763861f, 0.5625f }, { 0.298732f, 0.721203f, 0.625f }, { 0.277899f, 0.670907f, 0.6875f },
	{ 0.253121f, 0.611089f, 0.75f }, { 0.22309f, 0.538586f, 0.8125f }, { 0.185266f, 0.447271f, 0.875f }, { 0.133168f, 0.321496f, 0.9375f },
	// azimuth 4 x 22.5 degrees, Z = 0 .. 15/16
	{ 0.0f, 1.0f, 0.0f }, { 0.0f, 0.998045f, 0.0625f }, { 0.0f, 0.992157f, 0.125f }, { 0.0f, 0.982265f, 0.1875f },
	{ 0.0f, 0.968246f, 0.25f }, { 0.0f, 0.949918f, 0.3125f }, { 0.0f, 0.927025f, 0.375f }, { 0.0f, 0.899218f, 0.4375f },
	{ 0.0f, 0.866025f, 0.5f }, { 0.0f, 0.826797f, 0.5625f }, { 0.0f, 0.780625f, 0.625f }, { 0.0f, 0.726184f, 0.6875f },
	{ 0.0f, 0.661438f, 0.75f }, { 0.0f, 0.582961f, 0.8125f }, { 0.0f, 0.484123f, 0.875f }, { 0.0f, 0.347985f, 0.9375f },
	// azimuth 5 x 22.5 degrees, Z = 0 .. 15/16
	{ -0.382683f, 0.92388f, 0.0f }, { -0.381935f, 0.922073f, 0.0625f }, { -0.379682f, 0.916633f, 0.125f }, { -0.375896f, 0.907494f, 0.1875f },
	{ -0.370532f, 0.894543f, 0.25f }, { -0.363518f, 0.87761f, 0.3125f }, { -0.354757f, 0.856459f, 0.375f }, { -0.344116f, 0.830769f, 0.4375f },
	{ -0.331414f, 0.800103f, 0.5f }, { -0.316402f, 0.763861f, 0.5625f }, { -0.298732f, 0.721203f, 0.625f }, { -0.277899f, 0.670907f, 0.6875f },
	{ -0.253121f, 0.611089f, 0.75f }, { -0.22309f, 0.538586f, 0.8125f }, { -0.185266f, 0.447271f, 0.875f }, { -0.133168f, 0.321496f, 0.9375f },
	// azimuth 6 x 22.5 degrees, Z = 0 .. 15/16
	{ -0.707107f, 0.707107f, 0.0f }, { -0.705724f, 0.705724f, 0.0625f }, { -0.701561f, 0.701561f, 0.125f }, { -0.694566f, 0.694566f, 0.1875f },
	{ -0.684653f, 0.684653f, 0.25f }, { -0.671693f, 0.671693f, 0.3125f }, { -0.655506f, 0.655505f, 0.375f }, { -0.635843f, 0.635843f, 0.4375f },
	{ -0.612372f, 0.612372f, 0.5f }, { -0.584634f, 0.584634f, 0.5625f }, { -0.551985f, 0.551985f, 0.625f }, { -0.51349f, 0.51349f, 0.6875f },
	{ -0.467707f, 0.467707f, 0.75f }, { -0.412216f, 0.412216f, 0.8125f }, { -0.342327f, 0.342327f, 0.875f }, { -0.246063f, 0.246063f, 0.9375f },
	// azimuth 7 x 22.5 degrees, Z = 0 .. 15/16
	{ -0.92388f, 0.382683f, 0.0f }, { -0.922073f, 0.381935f, 0.0625f }, { -0.916633f, 0.379682f, 0.125f }, { -0.907494f, 0.375896f, 0.1875f },
	{ -0.894543f, 0.370532f, 0.25f }, { -0.87761f, 0.363518f, 0.3125f }, { -0.856459f, 0.354757f, 0.375f }, { -0.83077f, 0.344116f, 0.4375f },
	{ -0.800103f, 0.331414f, 0.5f }, { -0.763861f, 0.316402f, 0.5625f }, { -0.721203f, 0.298732f, 0.625f }, { -0.670907f, 0.277899f, 0.6875f },
	{ -0.611089f, 0.253121f, 0.75f }, { -0.538586f, 0.22309f, 0.8125f }, { -0.447271f, 0.185266f, 0.875f }, { -0.321496f, 0.133168f, 0.9375f },
	// azimuth 8 x 22.5 degrees, Z = 0 .. 15/16
	{ -1.0f, 0.0f, 0.0f }, { -0.998045f, 0.0f, 0.0625f }, { -0.992157f, 0.0f, 0.125f }, { -0.982265f, 0.0f, 0.1875f },
	{ -0.968246f, 0.0f, 0.25f }, { -0.949918f, 0.0f, 0.3125f }, { -0.927025f, 0.0f, 0.375f }, { -0.899218f, 0.0f, 0.4375f },
	{ -0.866025f, 0.0f, 0.5f }, { -0.826797f, 0.0f, 0.5625f }, { -0.780625f, 0.0f, 0.625f }, { -0.726184f, 0.0f, 0.6875f },
	{ -0.661438f, 0.0f, 0.75f }, { -0.582961f, 0.0f, 0.8125f }, { -0.484123f, 0.0f, 0.875f }, { -0.347985f, 0.0f, 0.9375f },
	// azimuth 9 x 22.5 degrees, Z = 0 .. 15/16
	{ -0.92388f, -0.382684f, 0.0f }, { -0.922073f, -0.381935f, 0.0625f }, { -0.916633f, -0.379682f, 0.125f }, { -0.907494f, -0.375896f, 0.1875f },
	{ -0.894542f, -0.370532f, 0.25f }, { -0.87761f, -0.363518f, 0.3125f }, { -0.856459f, -0.354757f, 0.375f }, { -0.830769f, -0.344116f, 0.4375f },
	{ -0.800103f, -0.331414f, 0.5f }, { -0.763861f, -0.316402f, 0.5625f }, { -0.721203f, -0.298732f, 0.625f }, { -0.670907f, -0.277899f, 0.6875f },
	{ -0.611089f, -0.253121f, 0.75f }, { -0.538586f, -0.22309f, 0.8125f }, { -0.447271f, -0.185266f, 0.875f }, { -0.321496f, -0.133168f, 0.9375f },
	// azimuth 10 x 22.5 degrees, Z = 0 .. 15/16
	{ -0.707107f, -0.707107f, 0.0f }, { -0.705724f, -0.705724f, 0.0625f }, { -0.701561f, -0.701561f, 0.125f }, { -0.694566f, -0.694566f, 0.1875f },
	{ -0.684653f, -0.684653f, 0.25f }, { -0.671693f, -0.671693f, 0.3125f }, { -0.655505f, -0.655506f, 0.375f }, { -0.635843f, -0.635844f, 0.4375f },
	{ -0.612372f, -0.612373f, 0.5f }, { -0.584634f, -0.584634f, 0.5625f }, { -0.551985f, -0.551985f, 0.625f }, { -0.51349f, -0.51349f, 0.6875f },
	{ -0.467707f, -0.467707f, 0.75f }, { -0.412216f, -0.412216f, 0.8125f }, { -0.342327f, -0.342327f, 0.875f }, { -0.246063f, -0.246063f, 0.9375f },
	// azimuth 11 x 22.5 degrees, Z = 0 .. 15/16
	{ -0.382683f, -0.92388f, 0.0f }, { -0.381935f, -0.922073f, 0.0625f }, { -0.379682f, -0.916633f, 0.125f }, { -0.375896f, -0.907494f, 0.1875f },
	{ -0.370532f, -0.894543f, 0.25f }, { -0.363518f, -0.87761f, 0.3125f }, { -0.354757f, -0.856459f, 0.375f }, { -0.344116f, -0.83077f, 0.4375f },
	{ -0.331413f, -0.800103f, 0.5f }, { -0.316402f, -0.763861f, 0.5625f }, { -0.298732f, -0.721203f, 0.625f }, { -0.277899f, -0.670907f, 0.6875f },
	{ -0.253121f, -0.611089f, 0.75f }, { -0.22309f, -0.538586f, 0.8125f }, { -0.185266f, -0.447271f, 0.875f }, { -0.133168f, -0.321496f, 0.9375f },
	// azimuth 12 x 22.5 degrees, Z = 0 .. 15/16
	{ 0.0f, -1.0f, 0.0f }, { 0.0f, -0.998045f, 0.0625f }, { 0.0f, -0.992157f, 0.125f }, { 0.0f, -0.982265f, 0.1875f },
	{ 0.0f, -0.968246f, 0.25f }, { 0.0f, -0.949918f, 0.3125f }, { 0.0f, -0.927025f, 0.375f }, { 0.0f, -0.899218f, 0.4375f },
	{ 0.0f, -0.866025f, 0.5f }, { 0.0f, -0.826797f, 0.5625f }, { 0.0f, -0.780625f, 0.625f }, { 0.0f, -0.726184f, 0.6875f },
	{ 0.0f, -0.661438f, 0.75f }, { 0.0f, -0.582961f, 0.8125f }, { 0.0f, -0.484123f, 0.875f }, { 0.0f, -0.347985f, 0.9375f },
	// azimuth 13 x 22.5 degrees, Z = 0 .. 15/16
	{ 0.382684f, -0.92388f, 0.0f }, { 0.381935f, -0.922073f, 0.0625f }, { 0.379682f, -0.916633f, 0.125f }, { 0.375897f, -0.907494f, 0.1875f },
	{ 0.370532f, -0.894542f, 0.25f }, { 0.363518f, -0.87761f, 0.3125f }, { 0.354757f, -0.856459f, 0.375f }, { 0.344116f, -0.830769f, 0.4375f },
	{ 0.331414f, -0.800103f, 0.5f }, { 0.316402f, -0.763861f, 0.5625f }, { 0.298732f, -0.721203f, 0.625f }, { 0.277899f, -0.670907f, 0.6875f },
	{ 0.253121f, -0.611089f, 0.75f }, { 0.22309f, -0.538586f, 0.8125f }, { 0.185266f, -0.447271f, 0.875f }, { 0.133168f, -0.321496f, 0.9375f },
	// azimuth 14 x 22.5 degrees, Z = 0 .. 15/16
	{ 0.707107f, -0.707107f, 0.0f }, { 0.705724f, -0.705724f, 0.0625f }, { 0.701561f, -0.701561f, 0.125f }, { 0.694566f, -0.694566f, 0.1875f },
	{ 0.684653f, -0.684653f, 0.25f }, { 0.671693f, -0.671693f, 0.3125f }, { 0.655506f, -0.655505f, 0.375f }, { 0.635844f, -0.635843f, 0.4375f },
	{ 0.612373f, -0.612372f, 0.5f }, { 0.584634f, -0.584634f, 0.5625f }, { 0.551985f, -0.551985f, 0.625f }, { 0.51349f, -0.51349f, 0.6875f },
	{ 0.467707f, -0.467707f, 0.75f }, { 0.412216f, -0.412216f, 0.8125f }, { 0.342327f, -0.342327f, 0.875f }, { 0.246063f, -0.246063f, 0.9375f },
	// azimuth 15 x 22.5 degrees, Z = 0 .. 15/16
	{ 0.92388f, -0.382683f, 0.0f }, { 0.922073f, -0.381935f, 0.0625f }, { 0.916633f, -0.379682f, 0.125f }, { 0.907494f, -0.375896f, 0.1875f },
	{ 0.894543f, -0.370531f, 0.25f }, { 0.87761f, -0.363518f, 0.3125f }, { 0.856459f, -0.354757f, 0.375f }, { 0.83077f, -0.344116f, 0.4375f },
	{ 0.800103f, -0.331413f, 0.5f }, { 0.763861f, -0.316402f, 0.5625f }, { 0.721203f, -0.298732f, 0.625f }, { 0.670907f, -0.277899f, 0.6875f },
	{ 0.611089f, -0.253121f, 0.75f }, { 0.538586f, -0.22309f, 0.8125f }, { 0.447271f, -0.185266f, 0.875f }, { 0.321496f, -0.133168f, 0.9375f }
};

// NAME 2: the eight compass directions' unit vectors x (1 - 1/sqrt 2) mixes, per direction (0xAE97BC, 0xAE97DC)
static const float LandDirectionX[8] = { 0.70710677f, 0.29289323f, -0.29289323f, -0.70710677f, -0.70710677f, -0.29289323f, 0.29289323f, 0.70710677f };	// NAME 3 agree qwen+sonnet
static const float LandDirectionY[8] = { 0.29289323f, 0.70710677f, 0.70710677f, 0.29289323f, -0.29289323f, -0.70710677f, -0.70710677f, -0.29289323f };


	// NAME 1: unknown; deletes a global object (0xBDC0D8) and clears it; called by the land's dtor only


void LandClass::Prepare_Lighting(void)
{
	SkyColorDX8 = DX8Wrapper::Convert_Color(Lighting.SkyColor, 0.0f);
	if (Lighting.Valid) {
		static const float max_angle = WWMATH_PI / 2.0f;
		float scale = 65535.0f / max_angle;
		float angle = Lighting.SunAngle;
		SunFromWest = Lighting.SunDirection.X < 0.0f;
		float low = WWMath::Clamp(angle - Lighting.ShadowBias, 0.0f, max_angle);
		float high = WWMath::Clamp(angle + Lighting.ShadowBias, 0.0f, max_angle);
		HorizonLow = (unsigned short)(low * scale);
		HorizonHigh = (unsigned short)(high * scale);
		ShadowStep = (float)(1.0 / (ceil(scale * Lighting.ShadowBias) * 2.0));
		for (int i = 0; i < 256; i++) {
			const Vector3 &n = NormalTable[i];
			float d = n.X * Lighting.SunDirection.X + n.Z * Lighting.SunDirection.Z + Lighting.SunDirection.Y * n.Y;
			Vector3 color;
			if (d > 0.0f) {
				color = Lighting.LightColor * d;
			} else {
				color.Set(0.0f, 0.0f, 0.0f);
			}
			NormalColors[i] = DX8Wrapper::Convert_Color(color, 0.0f);
		}
	}
}

// 0x46CAE0 (one n for the three loop pairs: its definition count orders n * 4 before the lightmap pointer). The lit vertices: the sun's normal colour plus the sky's; the shadowed: the sky's; between the horizons a blend
// 0xAE9800 .. 0xAE9810: five angles no code reads, between Prepare_Lighting's max_angle 0xAE97FC and
// Init_Horizon_Tables' half_pi 0xAE9814 (C13: this object's by position, floats by their bytes)
extern const float Unknown_AE9800 = WWMATH_PI * 1.5f;	// NAME 1 neutral (D10)
extern const float Unknown_AE9804 = WWMATH_PI * 2.0f;	// NAME 1 neutral (D10)
extern const float Unknown_AE9808 = WWMATH_PI * 1.25f;	// NAME 1 neutral (D10)
extern const float Unknown_AE980C = WWMATH_PI * 1.75f;	// NAME 1 neutral (D10)
extern const float Unknown_AE9810 = WWMATH_PI * 0.25f;	// NAME 1 neutral (D10)

void LandClass::Compute_Lighting(void)
{
	unsigned char *color; unsigned int n;
	unsigned char *sky = (unsigned char *)&SkyColorDX8;
	if (Lighting.Valid) {
		float step = ShadowStep;
		unsigned short low = HorizonLow;
		unsigned short high = HorizonHigh;
		unsigned short horizon;
		if (SunFromWest) {
		for (unsigned int j = UpdateMin.J; j < (unsigned int)UpdateMax.J; j++) {
			for (unsigned int i = UpdateMin.I; i < (unsigned int)UpdateMax.I; i++) {
				n = Field->Get_Size() * j + i;
				horizon = HorizonWest[n];
				if (low > horizon) {
					LightmapPixels[n] = NormalColors[NormalIndices[n]];
					color = (unsigned char *)&LightmapPixels[n];
					unsigned int r = (unsigned char)((Unknown1F0[n] * sky[2]) >> 8) + color[2];
					unsigned int g = (unsigned char)((Unknown1F4[n] * sky[1]) >> 8) + color[1];
					unsigned int b = (unsigned char)((Unknown1F8[n] * sky[0]) >> 8) + color[0];
					if (r > 255) r = 255;
					if (g > 255) g = 255;
					if (b > 255) b = 255;
					color[0] = (unsigned char)b;
					color[1] = (unsigned char)g;
					color[2] = (unsigned char)r;
					color[3] = 0xFF;
				} else if (high > horizon) {
					float t = (float)(int)(high - horizon) * step;
					LightmapPixels[n] = NormalColors[NormalIndices[n]];
					color = (unsigned char *)&LightmapPixels[n];
					unsigned int r = (unsigned int)((float)(unsigned char)((Unknown1F0[n] * sky[2]) >> 8) + (float)color[2] * t);
					unsigned int g = (unsigned int)((float)(unsigned char)((Unknown1F4[n] * sky[1]) >> 8) + (float)color[1] * t);
					unsigned int b = (unsigned int)((float)(unsigned char)((Unknown1F8[n] * sky[0]) >> 8) + (float)color[0] * t);
					if (r > 255) r = 255;
					if (g > 255) g = 255;
					if (b > 255) b = 255;
					color[0] = (unsigned char)b;
					color[1] = (unsigned char)g;
					color[2] = (unsigned char)r;
					color[3] = 0xFF;
				} else {
					LightmapPixels[n] = SkyColorDX8;
					color = (unsigned char *)&LightmapPixels[n];
					int f0 = Unknown1F0[n];
					int f1 = Unknown1F4[n];
					int f2 = Unknown1F8[n];
					color[3] = 0xFF;
					color[2] = (unsigned char)((color[2] * f0) >> 8);
					color[1] = (unsigned char)((color[1] * f1) >> 8);
					color[0] = (unsigned char)((color[0] * f2) >> 8);
				}
			}
		}
		} else {
		for (unsigned int j = UpdateMin.J; j < (unsigned int)UpdateMax.J; j++) {
			for (unsigned int i = UpdateMin.I; i < (unsigned int)UpdateMax.I; i++) {
				n = Field->Get_Size() * j + i;
				horizon = HorizonEast[n];
				if (low > horizon) {
					LightmapPixels[n] = NormalColors[NormalIndices[n]];
					color = (unsigned char *)&LightmapPixels[n];
					unsigned int r = (unsigned char)((Unknown1F0[n] * sky[2]) >> 8) + color[2];
					unsigned int g = (unsigned char)((Unknown1F4[n] * sky[1]) >> 8) + color[1];
					unsigned int b = (unsigned char)((Unknown1F8[n] * sky[0]) >> 8) + color[0];
					if (r > 255) r = 255;
					if (g > 255) g = 255;
					if (b > 255) b = 255;
					color[0] = (unsigned char)b;
					color[1] = (unsigned char)g;
					color[2] = (unsigned char)r;
					color[3] = 0xFF;
				} else if (high > horizon) {
					float t = (float)(int)(high - horizon) * step;
					LightmapPixels[n] = NormalColors[NormalIndices[n]];
					color = (unsigned char *)&LightmapPixels[n];
					unsigned int r = (unsigned int)((float)(unsigned char)((Unknown1F0[n] * sky[2]) >> 8) + (float)color[2] * t);
					unsigned int g = (unsigned int)((float)(unsigned char)((Unknown1F4[n] * sky[1]) >> 8) + (float)color[1] * t);
					unsigned int b = (unsigned int)((float)(unsigned char)((Unknown1F8[n] * sky[0]) >> 8) + (float)color[0] * t);
					if (r > 255) r = 255;
					if (g > 255) g = 255;
					if (b > 255) b = 255;
					color[0] = (unsigned char)b;
					color[1] = (unsigned char)g;
					color[2] = (unsigned char)r;
					color[3] = 0xFF;
				} else {
					LightmapPixels[n] = SkyColorDX8;
					color = (unsigned char *)&LightmapPixels[n];
					int f0 = Unknown1F0[n];
					int f1 = Unknown1F4[n];
					int f2 = Unknown1F8[n];
					color[3] = 0xFF;
					color[2] = (unsigned char)((color[2] * f0) >> 8);
					color[1] = (unsigned char)((color[1] * f1) >> 8);
					color[0] = (unsigned char)((color[0] * f2) >> 8);
				}
			}
		}
		}
	} else {
		for (unsigned int j = UpdateMin.J; j < (unsigned int)UpdateMax.J; j++) {
			for (unsigned int i = UpdateMin.I; i < (unsigned int)UpdateMax.I; i++) {
				n = Field->Get_Size() * j + i;
				LightmapPixels[n] = SkyColorDX8;
				color = (unsigned char *)&LightmapPixels[n];
				int f1 = Unknown1F4[n];
				int f2 = Unknown1F8[n];
				int f0 = Unknown1F0[n];
				int c2 = color[2];
				int c1 = color[1];
				int c0 = color[0];
				color[2] = (unsigned char)((f0 * c2) >> 8);
				color[1] = (unsigned char)((c1 * f1) >> 8);
				color[0] = (unsigned char)((c0 * f2) >> 8);
			}
		}
	}
}

void LandClass::Apply_Colors(void)
{
	unsigned char *lightmap = (unsigned char *)LightmapPixels;
	unsigned char *colors = Colors;
	int size = Field->Get_Size();
	unsigned int i, j, value;
	if (ColorAlpha == NULL) {
		for (j = UpdateMin.J; j < (unsigned int)UpdateMax.J; j++) {
			for (i = UpdateMin.I; i < (unsigned int)UpdateMax.I; i++) {
				unsigned int n = j * size + i;
				unsigned char *color = &colors[n * 3];
				unsigned char *light = &lightmap[n * 4];
				value = (color[0] * light[0]) >> 8;
				if (value > 255) value = 255;
				light[0] = (unsigned char)value;
				value = (color[1] * light[1]) >> 8;
				if (value > 255) value = 255;
				light[1] = (unsigned char)value;
				value = (color[2] * light[2]) >> 8;
				if (value > 255) value = 255;
				light[2] = (unsigned char)value;
			}
		}
	} else {
		unsigned char *extra = ColorAlpha;
		for (j = UpdateMin.J; j < (unsigned int)UpdateMax.J; j++) {
			for (i = UpdateMin.I; i < (unsigned int)UpdateMax.I; i++) {
				unsigned int n = j * size + i;
				unsigned char *color = &colors[n * 3];
				unsigned char *light = &lightmap[n * 4];
				unsigned char *add = &extra[n];
				value = ((light[0] + add[0]) * color[0]) >> 8;
				if (value > 255) value = 255;
				light[0] = (unsigned char)value;
				value = ((light[1] + add[0]) * color[1]) >> 8;
				if (value > 255) value = 255;
				light[1] = (unsigned char)value;
				value = ((light[2] + add[0]) * color[2]) >> 8;
				if (value > 255) value = 255;
				light[2] = (unsigned char)value;
			}
		}
	}
}

// 0x46D6B0. For 16-bit displays, pack A8R8G8B8 pixels into A4R4G4B4 in place.
void LandClass::Upload_Lightmap(Vector2i &min, Vector2i &max)	// NAME 2 builder [min 2, max 2]
{
	SurfaceClass *surface = Unknown120->Get_Surface_Level(0);	// NAME 2 builder
	if (Is16Bit) {
		int size = Field->Get_Size();	// NAME 2 builder
		unsigned short *words = (unsigned short *)LightmapPixels;	// NAME 2 builder
		unsigned char *bytes = (unsigned char *)words;	// NAME 2 builder
		for (int j = min.J; j < max.J; j++) {	// NAME 1 neutral
			for (int i = min.I; i < max.I; i++) {	// NAME 1 neutral
				int n = j * size + i;	// NAME 1 neutral
				int position = n * 4;	// NAME 2 builder
				int alpha_red = ((bytes[position + 3] & 0xF0) << 4) | (bytes[position + 2] & 0xF0);	// NAME 2 builder
				int green_blue = (bytes[position + 1] & 0xF0) | (bytes[position] >> 4);	// NAME 2 builder
				words[n] = (unsigned short)((alpha_red << 4) | green_blue);
			}
		}
	}
	surface->Copy(min, max, (unsigned char *)LightmapPixels);
	DX8Wrapper::_Update_Texture(Unknown120, LightmapTextures[BackLightmap]);
	REF_PTR_RELEASE(surface);
}

void LandClass::Lightmap_Thread(void *land)	// NAME 2 builder [land 2]
{
	((LandClass *)land)->Compute_Lighting();
	((LandClass *)land)->Apply_Colors();
}

void LandClass::Swap_Textures(void)
{
	LightmapSwapCount++;
	LightmapTextures[BackLightmap]->Clean();
	BackLightmap ^= 1;
	FrontLightmap ^= 1;
}

void LandClass::Update_Lightmap_Full(const LandLightingStruct &lighting)	// NAME 2 builder [lighting 2]
{
	if (Thread != NULL) {
		WaitForSingleObject(Thread, INFINITE);
		Thread = NULL;
	}
	Set_Lighting(lighting);
	Prepare_Lighting();
	Vector2i &min = UpdateMin;	// NAME 2 builder
	Vector2i &max = UpdateMax;	// NAME 2 builder
	min.I = 0;
	min.J = 0;
	int size = Field->Get_Size();	// NAME 2 builder
	max.I = size;
	max.J = size;
	Compute_Lighting();
	Apply_Colors();
	Upload_Lightmap(min, max);
	Swap_Textures();
}

void LandClass::Update_Lightmap_ManualThreaded(const LandLightingStruct &lighting)	// NAME 2 builder [lighting 2]
{
	WWPROFILE("Land::Update_Lightmap_ManualThreaded");
	int size = Field->Get_Size();	// NAME 2 builder
	if (Thread != NULL) {
		WaitForSingleObject(Thread, INFINITE);
		Thread = NULL;
	}
	if (LightmapTextures[FrontLightmap]->Is_Dirty()) {
		Update_Lightmap_Full(lighting);
		return;
	}
	if (CursorY == size) {
		Swap_Textures();
		CursorY = 0;
		CursorX = 0;
		Set_Lighting(lighting);
		Prepare_Lighting();
	} else {
		Vector2i &min = UpdateMin;	// NAME 2 builder
		Vector2i &max = UpdateMax;	// NAME 2 builder
		min.Set(CursorX, CursorY);
		max.Set(LightmapChunk + CursorX, CursorY + LightmapChunk);
		Compute_Lighting();
		Apply_Colors();
		Upload_Lightmap(min, max);
		CursorX += LightmapChunk;
		if (CursorX == size) {
			CursorX = 0;
			CursorY += LightmapChunk;
		}
	}
}

void LandClass::Update_Lightmap_Threaded(const LandLightingStruct &lighting)	// NAME 2 builder [lighting 2]
{
	if (LightmapTextures[FrontLightmap]->Is_Dirty()) {
		Update_Lightmap_Full(lighting);
		return;
	}
	if (ThreadDone) {
		int y = CursorY;	// NAME 1 neutral
		int size = Field->Get_Size();	// NAME 2 builder
		if (y == size) {
			Swap_Textures();
			CursorY = 0;
			CursorX = 0;
			ThreadDone = false;
			return;
		}
		Vector2i min;	// NAME 2 builder
		Vector2i max;	// NAME 2 builder
		min.Set(CursorX, y);
		max.Set(CursorX + LightmapChunk, LightmapChunk + y);
		Upload_Lightmap(min, max);
		CursorX += LightmapChunk;
		if (CursorX == size) {
			CursorX = 0;
			CursorY += LightmapChunk;
		}
	} else {
		if (Thread == NULL) {
			Set_Lighting(lighting);
			Prepare_Lighting();
			Vector2i &min = UpdateMin;	// NAME 2 builder
			Vector2i &max = UpdateMax;	// NAME 2 builder
			min.I = 0;
			min.J = 0;
			int size = Field->Get_Size();	// NAME 2 builder
			max.I = size;
			max.J = size;
			Thread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Lightmap_Thread, this, 0, NULL);
		}
		if (WaitForSingleObject(Thread, 0) == WAIT_OBJECT_0) {
			Thread = NULL;
			ThreadDone = true;
		}
	}
}

// The casters into the height field: each vertex under a caster's box is raised to where a ray straight down from the box's top hits it.
// The client passes the corner Vector3 itself as World_To_Grid's Vector2 (its X, Y)
void LandClass::Unknown_46E120(std::vector< RefCountPtr<RenderObjClass> > &casters, unsigned char *mask)
{
	if (Field->Is_Wrapping()) {
		return;
	}
	int size = Field->Get_Size();
	for (int k = 0; k < (int)casters.size(); k++) {
		RenderObjClass *caster = casters[k].Peek();
		const AABoxClass &box = caster->Get_Bounding_Box();
		float top = 0.0f;
		Vector3 corner = box.Center - box.Extent;
		if (top <= corner.Z) {
			top = corner.Z;
		}
		float x0, y0;
		Field->World_To_Grid((const Vector2 &)corner, &x0, &y0);
		corner = box.Center + box.Extent;
		if (top <= corner.Z) {
			top = corner.Z;
		}
		float x1, y1;
		Field->World_To_Grid((const Vector2 &)corner, &x1, &y1);
		if (x1 < x0 || y1 < y0) {
			continue;
		}
		int ix0 = (int)floor(x0);
		int ix1 = (int)ceil(x1);
		int iy0 = (int)floor(y0);
		int iy1 = (int)ceil(y1);
		if (ix0 < 0) {
			ix0 = 0;
		}
		if (ix1 >= size) {
			ix1 = size - 1;
		}
		if (iy0 < 0) {
			iy0 = 0;
		}
		if (iy1 >= size) {
			iy1 = size - 1;
		}
		for (int y = iy0; y <= iy1; y++) {
			unsigned char *row = mask + y * size;
			for (int x = ix0; x <= ix1; x++) {
				Vector3 vertex(0.0f, 0.0f, 0.0f);
				Field->Get_Vertex(x, y, &vertex);
				if (vertex.Z < top) {
					// a ray straight down from the casters' top onto the vertex: a hit raises the vertex to it
					CastResultStruct result;
					result.ComputeContactPoint = true;
					Vector3 p0 = vertex;
					p0.Z = top;
					LineSegClass ray(p0, vertex);
					RayCollisionTestClass raytest(ray, &result, COLLISION_TYPE_ALL);
					caster->Cast_Ray(raytest);
					if (result.Fraction < 1.0f) {
						Field->Set_Height_2(result.ContactPoint.Z > vertex.Z ? result.ContactPoint.Z : vertex.Z, x, y);
						row[x] = 1;
					}
				}
			}
		}
	}
}

void LandClass::Compute_Horizons(INIClass &ini)	// NAME 2 builder [ini 2]
{
	int index = 0;	// NAME 2 builder
	std::vector< RefCountPtr<RenderObjClass> > casters;	// NAME 2 builder
	char section[128];	// NAME 2 builder
	sprintf(section, "SHADOW%d", 0);
	while (ini.Find_Section(section) != NULL) {
		char asset[128];	// NAME 2 builder
		ini.Get_String(section, "Asset", "", asset, sizeof(asset));
		RefCountPtr<RenderObjClass> caster = Create_Get(WW3DAssetManager::Get_Instance()->Create_Render_Obj(asset));	// NAME 2 builder
		if (caster != NULL) {
			float scale = ini.Get_Float(section, "Scale", 1.0f);	// NAME 2 builder
			caster->Scale(scale);
			Matrix3D tm(true);	// NAME 2 builder
			char text[256];	// NAME 2 builder
			ini.Get_String(section, "M", "", text, sizeof(text));
			char *token = strtok(text, ",");	// NAME 2 builder
			for (int col = 0; col < 4; col++) {	// NAME 2 builder
				for (int row = 0; row < 3; row++) {	// NAME 2 builder
					if (token != NULL) {
						tm[row][col] = (float)atof(token);
						token = strtok(NULL, ",");
					}
				}
			}
			caster->Set_Transform(tm);
			casters.push_back(caster);
		}
		index++;
		sprintf(section, "SHADOW%d", index);
	}
	unsigned short *heights = new unsigned short[Field->Get_Count()];	// NAME 2 builder
	unsigned char *mask = new unsigned char[Field->Get_Count()];	// NAME 2 builder
	unsigned short *field_heights = Field->Get_Heights();	// NAME 2 builder
	memcpy(heights, field_heights, Field->Get_Count() * 2);
	memset(mask, 0, Field->Get_Count());
	Unknown_46E120(casters, mask);
	Init_Horizon_Tables();
	Unknown_46F120();
	unsigned char *a;	// NAME 1 neutral
	unsigned char *b;	// NAME 1 neutral
	unsigned char *c;	// NAME 1 neutral
	Unknown_473290(&a, &b, &c);
	Unknown_470F80(a, b, c);
	for (index = 0; index < (int)Field->Get_Count(); index++) {
		if (mask[index] != 0) {
			HorizonWest[index] = 0xFFFF;
			HorizonEast[index] = 0xFFFF;
		}
	}
	memcpy(field_heights, heights, Field->Get_Count() * 2);
	delete [] a;
	delete [] b;
	delete [] c;
	delete [] heights;
	delete [] mask;
}

bool LandClass::Load_PLD(const char *filename)	// NAME 2 builder [filename 2]
{
	FILE *file = fopen(filename, "rb");	// NAME 2 builder
	if (file != NULL) {
		unsigned int count = 0;	// NAME 2 builder
		if (fread(&count, 4, 1, file) == 1 && count == Field->Get_Count()
			&& fread(NormalIndices, 1, count, file) == count
			&& fread(HorizonWest, 2, count, file) == count
			&& fread(HorizonEast, 2, count, file) == count
			&& fread(Unknown1F0, 1, count, file) == count
			&& fread(Unknown1F4, 1, count, file) == count
			&& fread(Unknown1F8, 1, count, file) == count
			&& fread(NormalTable, sizeof(Vector3), 256, file) == 256) {
			fclose(file);
			return true;
		}
		fclose(file);
	}
	return false;
}

void LandClass::Save_PLD(const char *filename)	// NAME 2 builder [filename 2]
{
	FILE *file = fopen(filename, "wb");	// NAME 2 builder
	if (file != NULL) {
		unsigned int count = Field->Get_Count();	// NAME 2 builder
		if (fwrite(&count, 4, 1, file) == 1
			&& fwrite(NormalIndices, 1, count, file) == count
			&& fwrite(HorizonWest, 2, count, file) == count
			&& fwrite(HorizonEast, 2, count, file) == count
			&& fwrite(Unknown1F0, 1, count, file) == count
			&& fwrite(Unknown1F4, 1, count, file) == count
			&& fwrite(Unknown1F8, 1, count, file) == count) {
			fwrite(NormalTable, sizeof(Vector3), 256, file);
		}
	}
	fclose(file);
}

// NAME 2: a horizon slope as the high bits of its float, saturating, and back (0x46EE60 / 0x46EEB0: 8 bits; 0x46EEE0 / 0x46EF30:
// 16 bits). Inlined everywhere; the client keeps their unreferenced out-of-line copies
unsigned char Pack_Slope8(float slope)	// NAME 3 agree qwen+sonnet [slope 2 builder]
{
	unsigned char code;	// NAME 2 builder
	if (slope >= 248.0f) {
		code = 0x7F;
	} else if (slope <= 0.00390625f) {
		code = 0;
	} else {
		code = (unsigned char)((*(unsigned int *)&slope >> 19) - 0x770);
	}
	return code;
}

float Unpack_Slope8(unsigned char code)	// NAME 2 builder [code 2]
{
	unsigned int bits = (code + 0x770) << 19 | 0x7FFFF;	// NAME 2 builder
	return *(float *)&bits;
}

unsigned short Pack_Slope16(float slope)	// NAME 2 builder [slope 2]
{
	if (slope >= 255.96875f) {
		return 0x7FFF;
	}
	if (slope <= 0.00390625f) {
		return 0;
	}
	return (unsigned short)((*(unsigned int *)&slope >> 11) - 0x7000);
}

float Unpack_Slope16(unsigned short code)	// NAME 2 builder [code 2]
{
	unsigned int bits = (code + 0x77000) << 11 | 0x7FF;	// NAME 2 builder
	return *(float *)&bits;
}

void LandClass::Init_Horizon_Tables(void)
{
	unsigned int i;	// NAME 1 neutral
	for (i = 0; i < Field->Get_Size() * 2 - 1; i++) {
		Reciprocals[i] = 1.0f / (float)(i + 1);
	}
	for (i = 0; i < 256; i++) {
		unsigned int bits = ((i & 0xFF) + 0x770) << 19 | 0x7FFFF;	// NAME 2 builder
		static const float half_pi = WWMATH_PI / 2.0f;	// NAME 2 builder
		static const float one_over_two_pi = 1.0f / (2.0f * WWMATH_PI);	// NAME 2 builder
		float angle = (float)(half_pi - atan(*(float *)&bits));	// NAME 2 builder
		float s = (float)sin(angle);	// NAME 1 neutral
		float area = (float)((angle - sin(angle + angle) * 0.5) * one_over_two_pi);	// NAME 2 builder
		for (unsigned int d = 0; d < 8; d++) {	// NAME 1 neutral
			LandHorizonTable[d][i].Set(area * LandDirectionX[d], area * LandDirectionY[d], s * s * 0.125f);
		}
	}
}

// Return the nearest table normal by dot product. The first index wins ties.
unsigned char LandClass::Quantize_Normal(const Vector3 &n)  // NAME 5 thunk probable [n 1]
{
	unsigned char best_index = 0;
	float best = -1.0f;
	for (int k = 0; k < 256; k++) {
		const Vector3 &N = NormalTable[k];
		if (N * n > best) {
			best = N * n;
			best_index = (unsigned char)k;
		}
	}
	return best_index;
}

static inline void Land_Normalize(Vector3 &v, const Vector3 &s)
{
	v = s;
	float len2 = s.X * s.X + s.Y * s.Y + s.Z * s.Z;
	if (len2 != 0.0f) {
		float oolen = WWMath::Inv_Sqrt(len2);
		float x = s.X;
		v.Set(x * oolen, s.Y * oolen, s.Z * oolen);
	}
}

// NAME 2: 0x46F167 stores X from a by-value spacing vector for the terrain normal builder.
static inline Vector3 Land_Copy_Spacing(const HeightMapClass &field)	// device (D302): inline-helper, holds 0x46F120 (G1 2026-12-13: Vector3(Field->Get_Spacing_Vector_Ref()).X res 0 but 0x46F120 lost, .X by reference res 10)  // NAME 2 builder [field 2]: copies the field's spacing vector by value
{
	return field.Get_Spacing_Vector_Ref();
}

void LandClass::Unknown_46F120(void)
{
	int i;
	Vector3 n;
	float sample;
	for (i = 0; i < 256; i++) {
		NormalTable[i].Set(LandNormalTable[i][0], LandNormalTable[i][1], LandNormalTable[i][2]);
	}

	// Per height-field vertex: the normal of the triangles around it (vectors to its neighbours, cross products of neighbour pairs
	// around it, the client's -1 / +1 neighbours wrap through Get_Height_2's mask), matched against NormalTable and written to NormalIndices.
	// Only even grid vertices (0 .. Size) are visited: the four corners get all eight triangles, the edge vertices one normal per
	// half (left / right, top / bottom) and the interior ones one per quadrant, written to the 1 or 2 x 2 bytes beside them.
	float spacing = Land_Copy_Spacing(*Field).X;
	int size = Field->Get_Size();
	int index = 0; int x, y;
	float h00, h10, h20, h01, h, h21, h02, h12, h22;
	Vector3 v00, v10, v20, v01, v21, v02, v12, v22;

	// the four corners (x, y in { 0, Size }): written at (0, 0), (Size - 1, 0), (0, Size - 1), (Size - 1, Size - 1)
	for (y = 0; y < size + 1; y += size) {
		for (x = 0; x < size + 1; x += size) {
			int xm = x - 1;
			int xp = x + 1; int ym = y - 1; int yp = y + 1;
			sample = Field->Get_Height_2(xm, ym);
			h00 = sample;
			h10 = Field->Get_Height_2(x, ym);
			sample = Field->Get_Height_2(xp, ym);
			h20 = sample;
			sample = Field->Get_Height_2(xm, y);
			h01 = sample;
			h = Field->Get_Height_2(x, y);
			h21 = Field->Get_Height_2(xp, y);
			sample = Field->Get_Height_2(xm, yp);
			h02 = sample;
			h12 = Field->Get_Height_2(x, yp);
			h22 = Field->Get_Height_2(xp, yp);
			float d00 = h00 - h;
			v00.Set(-spacing, -spacing, d00);
			float d10 = h10 - h;
			v10.Set(0.0f, -spacing, d10);
			float d20 = h20 - h;
			v20.Set(spacing, -spacing, d20);
			v01[2] = h01 - h;
			float d01 = v01[2];
			v01.Set(-spacing, 0.0f, d01);
			float d21 = h21 - h;
			v21.Set(spacing, 0.0f, d21);
			float d02 = h02 - h;
			v02.Set(-spacing, spacing, d02);
			float d12 = h12 - h;
			v12.Set(0.0f, spacing, d12);
			float d22 = h22 - h;
			v22.Set(spacing, spacing, d22);
			Vector3 c1 = Vector3::Cross_Product(v00, v10);
			Vector3 c0 = Vector3::Cross_Product(v10, v20);
			Vector3 c2 = Vector3::Cross_Product(v20, v21);
			Vector3 c3 = Vector3::Cross_Product(v21, v22);
			Vector3 c4 = Vector3::Cross_Product(v22, v12);
			Vector3 c5 = Vector3::Cross_Product(v12, v02);
			Vector3 c6 = Vector3::Cross_Product(v02, v01);
			Vector3 c7 = Vector3::Cross_Product(v01, v00);
			n = c0 + c1 + c2 + c3 + c4 + c5 + c6 + c7;
			Land_Normalize(n, n);
			NormalIndices[index] = Quantize_Normal(n);
			index += size - 1;
		}
		index = (size - 1) * size;
	}

	// the top and bottom rows (y in { 0, Size }), even x in 2 .. Size - 2: the left half at x - 1, the right half at x
	index = 1;
	for (y = 0; y < size + 1; y += size) {
		for (x = 2; x <= size - 2; x += 2) {
			int xm = x - 1;
			int xp = x + 1; int ym = y - 1; int yp = y + 1;
			h00 = Field->Get_Height_2(xm, ym);
			sample = Field->Get_Height_2(xp, ym);
			h20 = sample;
			sample = Field->Get_Height_2(xm, y);
			h01 = sample;
			sample = Field->Get_Height_2(x, y);
			h = sample;
			h21 = Field->Get_Height_2(xp, y);
			h02 = Field->Get_Height_2(xm, yp);
			h22 = Field->Get_Height_2(xp, yp);
			float d00 = h00 - h;
			v00.Set(-spacing, -spacing, d00);
			v20[2] = h20 - h;
			float d20 = v20[2];
			v20.Set(spacing, -spacing, d20);
			float d01 = h01 - h;
			v01.Set(-spacing, 0.0f, d01);
			float d21 = h21 - h;
			v21.Set(spacing, 0.0f, d21);
			float d02 = h02 - h;
			v02.Set(-spacing, spacing, d02);
			float d22 = h22 - h;
			v22.Set(spacing, spacing, d22);
			Vector3 c10 = Vector3::Cross_Product(v20, v21);
			Vector3 c11 = Vector3::Cross_Product(v21, v22);
			Vector3 c9 = Vector3::Cross_Product(v02, v01);
			Vector3 c8 = Vector3::Cross_Product(v01, v00);
			Land_Normalize(n, c8 + c9);
			NormalIndices[index++] = Quantize_Normal(n);
			Land_Normalize(n, c10 + c11);
			NormalIndices[index++] = Quantize_Normal(n);
		}
		index = (size - 1) * size + 1;
	}

	// even rows y in 2 .. Size - 2
	index = size;
	for (y = 2; y <= size - 2; y += 2) {
		// the left and right columns (x in { 0, Size }): the top half at row y - 1, the bottom half at row y
		for (x = 0; x < size + 1; x += size) {
			int xm = x - 1;
			int xp = x + 1; int ym = y - 1; int yp = y + 1;
			h00 = Field->Get_Height_2(xm, ym);
			h10 = Field->Get_Height_2(x, ym);
			h20 = Field->Get_Height_2(xp, ym);
			h = Field->Get_Height_2(x, y);
			h02 = Field->Get_Height_2(xm, yp);
			h12 = Field->Get_Height_2(x, yp);
			sample = Field->Get_Height_2(xp, yp);
			h22 = sample;
			float d00 = h00 - h;
			v00.Set(-spacing, -spacing, d00);
			v10[2] = h10 - h;
			float d10 = v10[2];
			v10.Set(0.0f, -spacing, d10);
			float d20 = h20 - h;
			v20.Set(spacing, -spacing, d20);
			float d02 = h02 - h;
			v02.Set(-spacing, spacing, d02);
			float d12 = h12 - h;
			v12.Set(0.0f, spacing, d12);
			float d22 = h22 - h;
			v22.Set(spacing, spacing, d22);
			Vector3 c13 = Vector3::Cross_Product(v00, v10);
			Vector3 c12 = Vector3::Cross_Product(v10, v20);
			Vector3 c15 = Vector3::Cross_Product(v22, v12);
			Vector3 c14 = Vector3::Cross_Product(v12, v02);
			Land_Normalize(n, c12 + c13);
			NormalIndices[index] = Quantize_Normal(n);
			Land_Normalize(n, c14 + c15);
			NormalIndices[index + size] = Quantize_Normal(n);
			index += size - 1;
		}
		index += 3 - size * 2;
		// the interior even x in 2 .. Size - 2: one quadrant each at (x - 1, ym), (x, ym), (x - 1, y), (x, y)
		for (x = 2; x <= size - 2; x += 2) {
			int xm = x - 1;
			int xp = x + 1; int ym = y - 1; int yp = y + 1;
			sample = Field->Get_Height_2(xm, ym);
			h00 = sample;
			h10 = Field->Get_Height_2(x, ym);
			h20 = Field->Get_Height_2(xp, ym);
			sample = Field->Get_Height_2(xm, y);
			h01 = sample;
			h = Field->Get_Height_2(x, y);
			h21 = Field->Get_Height_2(xp, y);
			sample = Field->Get_Height_2(xm, yp);
			h02 = sample;
			h12 = Field->Get_Height_2(x, yp);
			h22 = Field->Get_Height_2(xp, yp);
			float d00 = h00 - h;
			v00.Set(-spacing, -spacing, d00);
			v10[0] = 0.0f;
			v10[2] = h10 - h;
			v10.Set(v10[0], -spacing, v10[2]);
			float d20 = h20 - h;
			v20.Set(spacing, -spacing, d20);
			float d01 = h01 - h;
			v01.Set(-spacing, 0.0f, d01);
			float d21 = h21 - h;
			v21.Set(spacing, 0.0f, d21);
			float d02 = h02 - h;
			v02.Set(-spacing, spacing, d02);
			n.X = h12 - h;
			v12[2] = n.X;
			float d12 = v12[2];
			v12.Set(0.0f, spacing, d12);
			float d22 = h22 - h;
			v22.Set(spacing, spacing, d22);
			Vector3 c17 = Vector3::Cross_Product(v00, v10);
			Vector3 c19 = Vector3::Cross_Product(v10, v20);
			Vector3 c18 = Vector3::Cross_Product(v20, v21);
			Vector3 c23 = Vector3::Cross_Product(v21, v22);
			Vector3 c22 = Vector3::Cross_Product(v22, v12);
			Vector3 c21 = Vector3::Cross_Product(v12, v02);
			Vector3 c20 = Vector3::Cross_Product(v02, v01);
			Vector3 c16 = Vector3::Cross_Product(v01, v00);
			Land_Normalize(n, c16 + c17);
			NormalIndices[index] = Quantize_Normal(Vector3(n));
			n = c18 + c19;
			Land_Normalize(n, n);
			NormalIndices[index + 1] = Quantize_Normal(n);
			n = c20 + c21;
			Land_Normalize(n, n);
			NormalIndices[index + size] = Quantize_Normal(n);
			n = c22 + c23;
			Land_Normalize(n, n);
			NormalIndices[index + size + 1] = Quantize_Normal(n);
			index += 2;
		}
		index += size + 1;
	}
}

// the client's 0xAE981C = 0x3B808080 (1/255 rounded down; 1.0f / 255.0f is 0x3B808081): a static, after Init_Horizon_Tables'
// statics in the object's .rdata; read by Get_Vertex_Color and, inlined, by Unknown_470F80
static const float OneOver255 = 0.0039215684f;  // NAME 2 builder

void LandClass::Get_Vertex_Color(unsigned int x, unsigned int y, Vector3 &color)
{
	unsigned char *rgb = &Colors[((y << Field->Get_Log2()) + x) * 3];
	color.Set((float)rgb[2] * OneOver255, (float)rgb[1] * OneOver255, (float)rgb[0] * OneOver255);
}

// 65535 / (pi / 2): a horizon angle to its 16-bit code; the corners' and the edges' blocks each read their own copy
inline float Corner_Horizon_Scale()	// NAME 2 builder
{
	static const float scale = 41720.875f;	// NAME 2 builder
	return scale;
}

inline float Edge_Horizon_Scale()	// NAME 2 builder
{
	static const float scale = 41720.875f;	// NAME 2 builder
	return scale;
}

// 0x470F80. Average the horizon samples at the seams before computing each vertex's sky light.
void LandClass::Unknown_470F80(unsigned char *a, unsigned char *b, unsigned char *c)
{
	// the client: three copies of 65535 / (pi / 2) = 41720.875 (float 0xAE9AD0 in the four corners'
	// blocks, float 0xAE9ACC in the edges', double 0xAE9AC0 inside): likely one inline helper or macro per kind
	const double HORIZON_SCALE_1 = 41720.875;	// NAME 2 builder
	unsigned short *hz = (unsigned short *)c;	// per cell: the horizons towards -x and +x (log-coded tangents)
	unsigned char h[8];
	Vector3 color;
	unsigned int n = 0;
	unsigned int x;
	unsigned int y;
	unsigned int k0, k1, k2, k3;
	unsigned int i2, j2, i3, j3;
	unsigned int i0, j0, i1, j1;	// running indices of the rows' vertices: x 2 into the horizons, x 3 into a and b

	unsigned int size = Field->Get_Size();	// NAME 2 builder
	unsigned int last = size - 1;	// NAME 2 builder
	unsigned int mask = Field->Get_Mask();	// NAME 2 builder
	unsigned int last_row = mask & last;	// NAME 2 builder
	int log_size = Field->Get_Log2();	// NAME 2 builder
	unsigned int wrapped_row = mask & size;	// NAME 2 builder

	// Average the first row with the last, and each corner with all four corners.
	k0 = 0 << log_size;
	i0 = k0 * 2;
	j0 = i0 + k0;
	k1 = mask << log_size;
	i1 = k1 * 2;
	j1 = i1 + k1;
	k2 = k0 + mask;
	i2 = k2 * 2;
	j2 = i2 + k2;
	k3 = k1 + mask;
	i3 = k3 * 2;
	j3 = i3 + k3;
	{
		unsigned short avg[2];
		unsigned short *ec = HorizonEast;
		avg[0] = (unsigned short)(((unsigned int)hz[i3] + (unsigned int)hz[i2] + (unsigned int)hz[i1] + (unsigned int)hz[i0]) >> 2);
		avg[1] = (unsigned short)(((unsigned int)hz[i3 + 1] + (unsigned int)hz[i2 + 1] + (unsigned int)hz[i1 + 1] + (unsigned int)hz[i0 + 1]) >> 2);
		double angle = atan(Unpack_Slope16(avg[0]));	// NAME 2 builder
		HorizonWest[n] = (unsigned short)(angle * Corner_Horizon_Scale());
		angle = atan(Unpack_Slope16(avg[1]));
		ec[n] = (unsigned short)((float)angle * Corner_Horizon_Scale());
		h[0] = (unsigned char)(avg[0] >> 8);
		h[1] = (unsigned char)(avg[1] >> 8);
		h[2] = (unsigned char)(((unsigned int)a[j0 + 1] + (unsigned int)a[j1 + 1] + (unsigned int)a[j2 + 1] + (unsigned int)a[j3 + 1]) >> 2);
		h[3] = (unsigned char)(((unsigned int)b[j0 + 1] + (unsigned int)b[j1 + 1] + (unsigned int)b[j2 + 1] + (unsigned int)b[j3 + 1]) >> 2);
		h[4] = (unsigned char)(((unsigned int)a[j0] + (unsigned int)a[j1] + (unsigned int)a[j2] + (unsigned int)a[j3]) >> 2);
		h[5] = (unsigned char)(((unsigned int)b[j0 + 2] + (unsigned int)b[j1 + 2] + (unsigned int)b[j2 + 2] + (unsigned int)b[j3 + 2]) >> 2);
		h[6] = (unsigned char)(((unsigned int)b[j0] + (unsigned int)b[j1] + (unsigned int)b[j2] + (unsigned int)b[j3]) >> 2);
		h[7] = (unsigned char)(((unsigned int)a[j0 + 2] + (unsigned int)a[j1 + 2] + (unsigned int)a[j2 + 2] + (unsigned int)a[j3 + 2]) >> 2);
		Get_Vertex_Color(0, 0, color);
		Compute_Sky_Light(&Unknown1F0[n], &Unknown1F4[n], &Unknown1F8[n], h, NormalIndices[n], color);
		n++;
	}
	i0 += 2;
	j0 += 3;
	i1 += 2;
	j1 += 3;
	// Each loop has its own bound. VC6 orders the final row's loads differently with a shared bound.
	unsigned int top_end = last;	// NAME 2 builder
	for (x = 1; x < top_end; x++) {
		{
			unsigned short avg[2];
			unsigned short *ec = HorizonEast;
			avg[0] = (unsigned short)(((unsigned int)hz[i0] + (unsigned int)hz[i1]) >> 1);
			avg[1] = (unsigned short)(((unsigned int)hz[i0 + 1] + (unsigned int)hz[i1 + 1]) >> 1);
			double angle = atan(Unpack_Slope16(avg[0]));	// NAME 2 builder
			HorizonWest[n] = (unsigned short)(angle * Edge_Horizon_Scale());
			angle = atan(Unpack_Slope16(avg[1]));
			ec[n] = (unsigned short)((float)angle * Edge_Horizon_Scale());
			h[0] = (unsigned char)(avg[0] >> 8);
			h[1] = (unsigned char)(avg[1] >> 8);
			h[2] = (unsigned char)(((unsigned int)a[j1 + 1] + (unsigned int)a[j0 + 1]) >> 1);
			h[3] = (unsigned char)(((unsigned int)b[j1 + 1] + (unsigned int)b[j0 + 1]) >> 1);
			h[4] = (unsigned char)(((unsigned int)a[j1] + (unsigned int)a[j0]) >> 1);
			h[5] = (unsigned char)(((unsigned int)b[j1 + 2] + (unsigned int)b[j0 + 2]) >> 1);
			h[6] = (unsigned char)(((unsigned int)b[j1] + (unsigned int)b[j0]) >> 1);
			h[7] = (unsigned char)(((unsigned int)a[j1 + 2] + (unsigned int)a[j0 + 2]) >> 1);
			Get_Vertex_Color(x, 0, color);
			Compute_Sky_Light(&Unknown1F0[n], &Unknown1F4[n], &Unknown1F8[n], h, NormalIndices[n], color);
			n++;
		}
		i0 += 2;
		j0 += 3;
		i1 += 2;
		j1 += 3;
	}
	k2 = (0 << Field->Get_Log2()) + (mask & size);
	i2 = k2 * 2;
	j2 = i2 + k2;
	k3 = (mask << Field->Get_Log2()) + (mask & size);
	i3 = k3 * 2;
	j3 = i3 + k3;
	{
		unsigned short avg[2];
		unsigned short *ec = HorizonEast;
		avg[0] = (unsigned short)(((unsigned int)hz[i3] + (unsigned int)hz[i2] + (unsigned int)hz[i1] + (unsigned int)hz[i0]) >> 2);
		avg[1] = (unsigned short)(((unsigned int)hz[i3 + 1] + (unsigned int)hz[i2 + 1] + (unsigned int)hz[i1 + 1] + (unsigned int)hz[i0 + 1]) >> 2);
		double angle = atan(Unpack_Slope16(avg[0]));	// NAME 2 builder
		HorizonWest[n] = (unsigned short)(angle * Corner_Horizon_Scale());
		angle = atan(Unpack_Slope16(avg[1]));
		ec[n] = (unsigned short)((float)angle * Corner_Horizon_Scale());
		h[0] = (unsigned char)(avg[0] >> 8);
		h[1] = (unsigned char)(avg[1] >> 8);
		h[2] = (unsigned char)(((unsigned int)a[j0 + 1] + (unsigned int)a[j1 + 1] + (unsigned int)a[j2 + 1] + (unsigned int)a[j3 + 1]) >> 2);
		h[3] = (unsigned char)(((unsigned int)b[j0 + 1] + (unsigned int)b[j1 + 1] + (unsigned int)b[j2 + 1] + (unsigned int)b[j3 + 1]) >> 2);
		h[4] = (unsigned char)(((unsigned int)a[j0] + (unsigned int)a[j1] + (unsigned int)a[j2] + (unsigned int)a[j3]) >> 2);
		h[5] = (unsigned char)(((unsigned int)b[j0 + 2] + (unsigned int)b[j1 + 2] + (unsigned int)b[j2 + 2] + (unsigned int)b[j3 + 2]) >> 2);
		h[6] = (unsigned char)(((unsigned int)b[j0] + (unsigned int)b[j1] + (unsigned int)b[j2] + (unsigned int)b[j3]) >> 2);
		h[7] = (unsigned char)(((unsigned int)a[j0 + 2] + (unsigned int)a[j1 + 2] + (unsigned int)a[j2 + 2] + (unsigned int)a[j3 + 2]) >> 2);
		Get_Vertex_Color(size - 1, 0, color);
		Compute_Sky_Light(&Unknown1F0[n], &Unknown1F4[n], &Unknown1F8[n], h, NormalIndices[n], color);
		n++;
	}

	// Average the outside columns together and use each interior cell directly.
	unsigned int row_end = size - 1;	// NAME 2 builder
	for (y = 1; y < row_end; y++) {
		k0 = y << Field->Get_Log2();
		i0 = k0 * 2;
		j0 = i0 + k0;
		k1 = k0 + mask;
		i1 = k1 * 2;
		j1 = i1 + k1;
		{
			unsigned short avg[2];
			unsigned short *ec = HorizonEast;
			avg[0] = (unsigned short)(((unsigned int)hz[i1] + (unsigned int)hz[i0]) >> 1);
			avg[1] = (unsigned short)(((unsigned int)hz[i1 + 1] + (unsigned int)hz[i0 + 1]) >> 1);
			double angle = atan(Unpack_Slope16(avg[0]));	// NAME 2 builder
			HorizonWest[n] = (unsigned short)(angle * Edge_Horizon_Scale());
			angle = atan(Unpack_Slope16(avg[1]));
			ec[n] = (unsigned short)((float)angle * Edge_Horizon_Scale());
			h[0] = (unsigned char)(avg[0] >> 8);
			h[1] = (unsigned char)(avg[1] >> 8);
			h[2] = (unsigned char)(((unsigned int)a[j1 + 1] + (unsigned int)a[j0 + 1]) >> 1);
			h[3] = (unsigned char)(((unsigned int)b[j1 + 1] + (unsigned int)b[j0 + 1]) >> 1);
			h[4] = (unsigned char)(((unsigned int)a[j1] + (unsigned int)a[j0]) >> 1);
			h[5] = (unsigned char)(((unsigned int)b[j1 + 2] + (unsigned int)b[j0 + 2]) >> 1);
			h[6] = (unsigned char)(((unsigned int)b[j1] + (unsigned int)b[j0]) >> 1);
			h[7] = (unsigned char)(((unsigned int)a[j1 + 2] + (unsigned int)a[j0 + 2]) >> 1);
			Get_Vertex_Color(0, y, color);
			Compute_Sky_Light(&Unknown1F0[n], &Unknown1F4[n], &Unknown1F8[n], h, NormalIndices[n], color);
			n++;
		}
		i0 += 2;
		j0 += 3;
		unsigned int middle_end = size - 1;	// NAME 2 builder
		for (x = 1; x < middle_end; x++) {
			double angle = atan(Unpack_Slope16(hz[i0]));	// NAME 2 builder
			HorizonWest[n] = (unsigned short)(angle * HORIZON_SCALE_1);
			angle = atan(Unpack_Slope16(hz[i0 + 1]));
			HorizonEast[n] = (unsigned short)((float)angle * HORIZON_SCALE_1);
			h[0] = (unsigned char)(hz[i0] >> 8);
			h[1] = (unsigned char)(hz[i0 + 1] >> 8);
			h[2] = a[j0 + 1];
			h[3] = b[j0 + 1];
			h[4] = a[j0];
			h[5] = b[j0 + 2];
			h[6] = b[j0];
			h[7] = a[j0 + 2];
			Get_Vertex_Color(x, y, color);
			Compute_Sky_Light(&Unknown1F0[n], &Unknown1F4[n], &Unknown1F8[n], h, NormalIndices[n], color);
			n++;
			i0 += 2;
			j0 += 3;
		}
		k1 = (y << Field->Get_Log2()) + (mask & size);
		i1 = k1 * 2;
		j1 = i1 + k1;
		{
			unsigned short avg[2];
			unsigned short *ec = HorizonEast;
			avg[0] = (unsigned short)(((unsigned int)hz[i1] + (unsigned int)hz[i0]) >> 1);
			avg[1] = (unsigned short)(((unsigned int)hz[i1 + 1] + (unsigned int)hz[i0 + 1]) >> 1);
			double angle = atan(Unpack_Slope16(avg[0]));	// NAME 2 builder
			HorizonWest[n] = (unsigned short)(angle * Edge_Horizon_Scale());
			angle = atan(Unpack_Slope16(avg[1]));
			ec[n] = (unsigned short)((float)angle * Edge_Horizon_Scale());
			h[0] = (unsigned char)(avg[0] >> 8);
			h[1] = (unsigned char)(avg[1] >> 8);
			h[2] = (unsigned char)(((unsigned int)a[j1 + 1] + (unsigned int)a[j0 + 1]) >> 1);
			h[3] = (unsigned char)(((unsigned int)b[j1 + 1] + (unsigned int)b[j0 + 1]) >> 1);
			h[4] = (unsigned char)(((unsigned int)a[j1] + (unsigned int)a[j0]) >> 1);
			h[5] = (unsigned char)(((unsigned int)b[j1 + 2] + (unsigned int)b[j0 + 2]) >> 1);
			h[6] = (unsigned char)(((unsigned int)b[j1] + (unsigned int)b[j0]) >> 1);
			h[7] = (unsigned char)(((unsigned int)a[j1 + 2] + (unsigned int)a[j0 + 2]) >> 1);
			Get_Vertex_Color(size - 1, y, color);
			Compute_Sky_Light(&Unknown1F0[n], &Unknown1F4[n], &Unknown1F8[n], h, NormalIndices[n], color);
			n++;
		}
	}

	// Average the last row with the first.
	k0 = last_row << Field->Get_Log2();
	i0 = k0 * 2;
	j0 = i0 + k0;
	k1 = wrapped_row << Field->Get_Log2();
	i1 = k1 * 2;
	j1 = i1 + k1;
	k2 = k0 + mask;
	i2 = k2 * 2;
	j2 = i2 + k2;
	k3 = k1 + mask;
	i3 = k3 * 2;
	j3 = i3 + k3;
	{
		unsigned short avg[2];
		unsigned short *ec = HorizonEast;
		avg[0] = (unsigned short)(((unsigned int)hz[i3] + (unsigned int)hz[i2] + (unsigned int)hz[i1] + (unsigned int)hz[i0]) >> 2);
		avg[1] = (unsigned short)(((unsigned int)hz[i3 + 1] + (unsigned int)hz[i2 + 1] + (unsigned int)hz[i1 + 1] + (unsigned int)hz[i0 + 1]) >> 2);
		double angle = atan(Unpack_Slope16(avg[0]));	// NAME 2 builder
		HorizonWest[n] = (unsigned short)(angle * Corner_Horizon_Scale());
		angle = atan(Unpack_Slope16(avg[1]));
		ec[n] = (unsigned short)((float)angle * Corner_Horizon_Scale());
		h[0] = (unsigned char)(avg[0] >> 8);
		h[1] = (unsigned char)(avg[1] >> 8);
		h[2] = (unsigned char)(((unsigned int)a[j0 + 1] + (unsigned int)a[j1 + 1] + (unsigned int)a[j2 + 1] + (unsigned int)a[j3 + 1]) >> 2);
		h[3] = (unsigned char)(((unsigned int)b[j0 + 1] + (unsigned int)b[j1 + 1] + (unsigned int)b[j2 + 1] + (unsigned int)b[j3 + 1]) >> 2);
		h[4] = (unsigned char)(((unsigned int)a[j0] + (unsigned int)a[j1] + (unsigned int)a[j2] + (unsigned int)a[j3]) >> 2);
		h[5] = (unsigned char)(((unsigned int)b[j0 + 2] + (unsigned int)b[j1 + 2] + (unsigned int)b[j2 + 2] + (unsigned int)b[j3 + 2]) >> 2);
		h[6] = (unsigned char)(((unsigned int)b[j0] + (unsigned int)b[j1] + (unsigned int)b[j2] + (unsigned int)b[j3]) >> 2);
		h[7] = (unsigned char)(((unsigned int)a[j0 + 2] + (unsigned int)a[j1 + 2] + (unsigned int)a[j2 + 2] + (unsigned int)a[j3 + 2]) >> 2);
		Get_Vertex_Color(0, size - 1, color);
		Compute_Sky_Light(&Unknown1F0[n], &Unknown1F4[n], &Unknown1F8[n], h, NormalIndices[n], color);
		n++;
	}
	i0 += 2;
	j0 += 3;
	i1 += 2;
	j1 += 3;
	unsigned int bottom_end = size - 1;	// NAME 2 builder
	for (x = 1; x < bottom_end; x++) {
		{
			unsigned short avg[2];
			unsigned short *ec = HorizonEast;
			avg[0] = (unsigned short)(((unsigned int)hz[i0] + (unsigned int)hz[i1]) >> 1);
			avg[1] = (unsigned short)(((unsigned int)hz[i0 + 1] + (unsigned int)hz[i1 + 1]) >> 1);
			double angle = atan(Unpack_Slope16(avg[0]));	// NAME 2 builder
			HorizonWest[n] = (unsigned short)(angle * Edge_Horizon_Scale());
			angle = atan(Unpack_Slope16(avg[1]));
			ec[n] = (unsigned short)((float)angle * Edge_Horizon_Scale());
			h[0] = (unsigned char)(avg[0] >> 8);
			h[1] = (unsigned char)(avg[1] >> 8);
			h[2] = (unsigned char)(((unsigned int)a[j1 + 1] + (unsigned int)a[j0 + 1]) >> 1);
			h[3] = (unsigned char)(((unsigned int)b[j1 + 1] + (unsigned int)b[j0 + 1]) >> 1);
			h[4] = (unsigned char)(((unsigned int)a[j1] + (unsigned int)a[j0]) >> 1);
			h[5] = (unsigned char)(((unsigned int)b[j1 + 2] + (unsigned int)b[j0 + 2]) >> 1);
			h[6] = (unsigned char)(((unsigned int)b[j1] + (unsigned int)b[j0]) >> 1);
			h[7] = (unsigned char)(((unsigned int)a[j1 + 2] + (unsigned int)a[j0 + 2]) >> 1);
			Get_Vertex_Color(x, size - 1, color);
			Compute_Sky_Light(&Unknown1F0[n], &Unknown1F4[n], &Unknown1F8[n], h, NormalIndices[n], color);
			n++;
		}
		i0 += 2;
		j0 += 3;
		i1 += 2;
		j1 += 3;
	}
	k2 = (last_row << Field->Get_Log2()) + (mask & size);
	i2 = k2 * 2;
	j2 = i2 + k2;
	k3 = (wrapped_row << Field->Get_Log2()) + (mask & size);
	i3 = k3 * 2;
	j3 = i3 + k3;
	{
		unsigned short avg[2];
		unsigned short *ec = HorizonEast;
		avg[0] = (unsigned short)(((unsigned int)hz[i3] + (unsigned int)hz[i2] + (unsigned int)hz[i1] + (unsigned int)hz[i0]) >> 2);
		avg[1] = (unsigned short)(((unsigned int)hz[i3 + 1] + (unsigned int)hz[i2 + 1] + (unsigned int)hz[i1 + 1] + (unsigned int)hz[i0 + 1]) >> 2);
		double angle = atan(Unpack_Slope16(avg[0]));	// NAME 2 builder
		HorizonWest[n] = (unsigned short)(angle * Corner_Horizon_Scale());
		angle = atan(Unpack_Slope16(avg[1]));
		ec[n] = (unsigned short)((float)angle * Corner_Horizon_Scale());
		h[0] = (unsigned char)(avg[0] >> 8);
		h[1] = (unsigned char)(avg[1] >> 8);
		h[2] = (unsigned char)(((unsigned int)a[j0 + 1] + (unsigned int)a[j1 + 1] + (unsigned int)a[j2 + 1] + (unsigned int)a[j3 + 1]) >> 2);
		h[3] = (unsigned char)(((unsigned int)b[j0 + 1] + (unsigned int)b[j1 + 1] + (unsigned int)b[j2 + 1] + (unsigned int)b[j3 + 1]) >> 2);
		h[4] = (unsigned char)(((unsigned int)a[j0] + (unsigned int)a[j1] + (unsigned int)a[j2] + (unsigned int)a[j3]) >> 2);
		h[5] = (unsigned char)(((unsigned int)b[j0 + 2] + (unsigned int)b[j1 + 2] + (unsigned int)b[j2 + 2] + (unsigned int)b[j3 + 2]) >> 2);
		h[6] = (unsigned char)(((unsigned int)b[j0] + (unsigned int)b[j1] + (unsigned int)b[j2] + (unsigned int)b[j3]) >> 2);
		h[7] = (unsigned char)(((unsigned int)a[j0 + 2] + (unsigned int)a[j1 + 2] + (unsigned int)a[j2 + 2] + (unsigned int)a[j3 + 2]) >> 2);
		Get_Vertex_Color(size - 1, size - 1, color);
		Compute_Sky_Light(&Unknown1F0[n], &Unknown1F4[n], &Unknown1F8[n], h, NormalIndices[n], color);
		n++;
	}
}

// 0x472F80. The normal's X component has its own local for the cross product and the sky sum.
void LandClass::Compute_Sky_Light(unsigned char *red, unsigned char *green, unsigned char *blue,
	unsigned char *horizons, unsigned char normal, const Vector3 &color)
{
	// 1 / sin(67.5), 1 / sin(22.5) degrees: per direction 2..5, the step's length over the cell
	float scales[4] = { 1.0823922f, 2.613126f, 2.613126f, 1.0823922f };	// NAME 2 builder
	Vector3 n = NormalTable[normal];	// NAME 2 builder
	float nx = n.X;	// NAME 2 builder

	// the caller's codes into LandDirection order: 0 is +x (the horizon at +0x1EC), 4 is -x (+0x1E8)
	unsigned char dirs[8];	// NAME 2 builder
	dirs[0] = horizons[1];
	dirs[1] = horizons[5];
	dirs[2] = horizons[3];
	dirs[3] = horizons[6];
	dirs[4] = horizons[0];
	dirs[5] = horizons[4];
	dirs[6] = horizons[2];
	dirs[7] = horizons[7];
	// the vertex's own slope raises the horizon on the side it faces away from
	int i;	// NAME 1 neutral
	for (i = 0; i < 4; i++) {
		Vector3 direction(LandDirectionX[i + 2], LandDirectionY[i + 2], 0.0f);	// NAME 2 builder
		Vector3 cross(n.Z * direction.Y, 0.0f, direction.X * n.Y - direction.Y * nx);	// NAME 2 builder
		float vertical = cross.Z;	// NAME 2 builder
		int dir = i;	// NAME 2 builder
		if (vertical <= 0.0f) {
			dir = i + 4;
		}
		float rise = fabs(vertical);	// NAME 2 builder
		float run = fabs(cross.X) * scales[i];	// NAME 2 builder
		float slope = rise / run;	// NAME 2 builder
		unsigned char code = Pack_Slope8(slope);	// NAME 2 builder
		dirs[dir] = (dirs[dir] > code) ? dirs[dir] : code;
	}

	// the sky seen over the eight horizons, cosine-weighted by the normal
	Vector3 sum(0.0f, 0.0f, 0.0f);	// NAME 2 builder
	for (i = 0; i < 8; i++) {
		const Vector3 &horizon = LandHorizonTable[i][dirs[i]];	// NAME 2 builder
		sum += horizon;
	}
	float sky = sum.Y * n.Y;	// NAME 2 builder
	sky += sum.Z * n.Z;
	sky += sum.X * nx;
	// bounced light: the share grows with the ground's colour where the sky is hidden
	float r = sky / (1.0f - (1.0f - sky) * color.X);	// NAME 2 builder
	float g = sky / (1.0f - (1.0f - sky) * color.Y);	// NAME 2 builder
	float b = sky / (1.0f - (1.0f - sky) * color.Z);	// NAME 2 builder
	// at least 1 / 512 (a double), then 0..1 to a byte as 256 x - 1: the low byte of x + 32768 as a float
	float clamped_r = r > 0.00195314 ? r : 0.00195314;	// NAME 2 builder
	float clamped_g = g > 0.00195314 ? g : 0.00195314;	// NAME 2 builder
	float clamped_b = b > 0.00195314 ? b : 0.00195314;	// NAME 2 builder
	float packed_r = clamped_r + 32768.0f;	// NAME 2 builder
	float packed_g = clamped_g + 32768.0f;	// NAME 2 builder
	float packed_b = clamped_b + 32768.0f;	// NAME 2 builder
	*red = (unsigned char)(*(unsigned char *)&packed_r - 1);
	*green = (unsigned char)(*(unsigned char *)&packed_g - 1);
	*blue = (unsigned char)(*(unsigned char *)&packed_b - 1);
}


void LandClass::Unknown_473290(unsigned char **a, unsigned char **b, unsigned char **c)
{
	int size = Field->Get_Size();
	*a = new unsigned char[Field->Get_Count() * 3];
	*b = new unsigned char[Field->Get_Count() * 3];
	*c = new unsigned char[Field->Get_Count() * 4];
	const float &spacing = Field->Get_Spacing();
	float ratio = Field->Get_VScale() / spacing;
	unsigned char *a_row = *a;
	unsigned char *b_row = *b;
	unsigned char *c_row = *c;
	int row;
	for (row = 0; row < size; row++) {
		Unknown_4733C0(row, ratio, (unsigned short *)c_row);
		c_row += size * 4;
		Unknown_473780(row, ratio, b_row);
		b_row += size * 3;
	}
	for (row = 0; row < size; row++) {
		Compute_Horizon_Row_Down(row, ratio, a_row);
		a_row += size * 3;
	}
}

void LandClass::Unknown_4733C0(int row, float ratio, unsigned short *out)
{
	unsigned int row0 = (Field->Get_Mask() & row) << Field->Get_Log2();
	unsigned short *heights = Field->Get_Heights();
	unsigned int row1 = ((row + 1) & Field->Get_Mask()) << Field->Get_Log2();
	unsigned int steps = ((unsigned int)Field->Get_Size() > 128 ? 128 : Field->Get_Size()) * 2;
	float scale = ratio + ratio;
	for (unsigned int i = 0; i < Field->Get_Size(); i++) {
		unsigned int i1 = (i + 1) & Field->Get_Mask();
		float center = ((float)heights[row1 + i1] + heights[row0 + i1] + heights[row1 + i] + heights[row0 + i]) * 0.25f;
		float rise = (Field->Get_Max_Value() - center) * scale;
		float best = 0.05f;
		float dist = 1.0f;
		unsigned int x = i;
		unsigned int k;
		for (k = 1; k < steps && dist * best < rise; k += 2) {
			float slope = (((float)heights[x + row1] + heights[x + row0]) * 0.5f - center) * Reciprocals[k - 1] * scale;
			if (slope > best) {
				best = slope;
			}
			dist += 2.0f;
			x = (x - 1) & Field->Get_Mask();
		}
		*out++ = Pack_Slope16(best);
		best = 0.05f;
		dist = 1.0f;
		x = i + 1;	// the client's, unmasked (0x473594): at i = size - 1 rows size - 2 and size - 1 read heights[Count], the never-written tail of the PGM buffer (0x4638DC), B-30
		for (k = 1; k < steps && dist * best < rise; k += 2) {
			float slope = (((float)heights[x + row1] + heights[x + row0]) * 0.5f - center) * Reciprocals[k - 1] * scale;
			if (slope > best) {
				best = slope;
			}
			x = (x + 1) & Field->Get_Mask();
			dist += 2.0f;
		}
		*out++ = Pack_Slope16(best);
	}
}

// the mask and count-mask locals, the chained best and the declaration order are what the client's code gives back (0x473780: one Mask read per column, best.Z stored first, CountMask saved at 0x473803)
void LandClass::Unknown_473780(int row, float ratio, unsigned char *out)
{
	unsigned int row0 = (Field->Get_Mask() & row) << Field->Get_Log2();
	float scale = ratio + ratio;
	float diagonal = scale * 0.7071068f;
	unsigned short *heights = Field->Get_Heights();
	unsigned int row1 = ((row + 1) & Field->Get_Mask()) << Field->Get_Log2();
	for (unsigned int i = 0; i < Field->Get_Size(); i++) {
		unsigned int mask = Field->Get_Mask(); unsigned int i1 = (i + 1) & mask;
		float center = ((float)heights[row1 + i1] + heights[row0 + i1] + heights[row1 + i] + heights[row0 + i]) * 0.25f;
		Vector3 best; best.X = best.Y = best.Z = 0.05f;
		unsigned int y = row + 1; unsigned int count_mask = Field->Get_Count_Mask();
		unsigned int left = i;
		unsigned int right = i1;
		const float *recip = Reciprocals;
		float dist = 1.0f;
		unsigned int offset = row1;
		for (int k = 0; k < 12; k++) {
			Vector3 h;
			h.X = heights[(left & mask) + offset];
			h.Y = ((float)heights[offset + i1] + heights[i + offset]) * 0.5f;
			h.Z = heights[(right & mask) + offset];
			Vector3 s;
			s.X = (h.X - center) * diagonal;
			s.X *= *recip;
			s.Y = (h.Y - center) * scale;
			s.Y *= *recip;
			s.Z = (h.Z - center) * diagonal;
			s.Z *= *recip;
			if (s.X > best.X) {
				best.X = s.X;
			}
			if (s.Y > best.Y) {
				best.Y = s.Y;
			}
			if (s.Z > best.Z) {
				best.Z = s.Z;
			}
			y = (y + 1) & mask;
			left--;
			right++;
			offset = (offset + Field->Get_Size()) & count_mask;
			recip += 2;
			dist += 2.0f;
		}
		out[0] = Pack_Slope8(best.X);
		out[1] = Pack_Slope8(best.Y);
		out[2] = Pack_Slope8(best.Z);
		out += 3;
	}
}

// the downward twin of 0x473780, the same forms (0x473BC0)
void LandClass::Compute_Horizon_Row_Down(int row, float ratio, unsigned char *out)
{
	unsigned int row0 = (Field->Get_Mask() & row) << Field->Get_Log2();
	float scale = ratio + ratio;
	float diagonal = scale * 0.7071068f;
	unsigned short *heights = Field->Get_Heights();
	unsigned int row1 = ((row + 1) & Field->Get_Mask()) << Field->Get_Log2();
	for (unsigned int i = 0; i < Field->Get_Size(); i++) {
		unsigned int mask = Field->Get_Mask(); unsigned int i1 = (i + 1) & mask;
		float center = ((float)heights[row1 + i1] + heights[i1 + row0] + heights[row1 + i] + heights[row0 + i]) * 0.25f;
		Vector3 best; best.X = best.Y = best.Z = 0.05f;
		unsigned int y = row; unsigned int count_mask = Field->Get_Count_Mask();
		unsigned int left = i;
		unsigned int right = i1;
		const float *recip = Reciprocals;
		float dist = 1.0f;
		unsigned int offset = row0;
		for (int k = 0; k < 12; k++) {
			Vector3 h;
			h.X = heights[(left & mask) + offset];
			h.Y = ((float)heights[offset + i1] + heights[i + offset]) * 0.5f;
			h.Z = heights[(right & mask) + offset];
			Vector3 s;
			s.X = (h.X - center) * diagonal;
			s.X *= *recip;
			s.Y = (h.Y - center) * scale;
			s.Y *= *recip;
			s.Z = (h.Z - center) * diagonal;
			s.Z *= *recip;
			if (s.X > best.X) {
				best.X = s.X;
			}
			if (s.Y > best.Y) {
				best.Y = s.Y;
			}
			if (s.Z > best.Z) {
				best.Z = s.Z;
			}
			y = (y - 1) & mask;
			left--;
			right++;
			offset = (offset - Field->Get_Size()) & count_mask;
			recip += 2;
			dist += 2.0f;
		}
		out[0] = Pack_Slope8(best.X);
		out[1] = Pack_Slope8(best.Y);
		out[2] = Pack_Slope8(best.Z);
		out += 3;
	}
}

/*
**	RECONSTRUCTED: the lighting, the lightmap upload and the horizon tables (client 0x46C730-0x4744C0), the second object of the terrain's code:
**	land.cpp's end-of-file notes describe the three and the evidence for the split.
*/
