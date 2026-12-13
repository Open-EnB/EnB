// Earth & Beyond client (reconstruction): app\client\unknown_82ecb0.h (PROVISIONAL name, D137)
#ifndef UNKNOWN_82ECB0_H	// NAME 1: provisional header name (D10, D137)
#define UNKNOWN_82ECB0_H

class Matrix3D;
class Vector3;
class TextureClass;
class INIClass;
class RenderObjClass;
class IntersectionClass;
class LayerClass;
class IntersectionResultClass;

Matrix3D Unknown_82ECB0(const Vector3 &direction, const Vector3 &position);	// 0x82ECB0  // NAME 1 [all]: neutral (D10)
void Unknown_82EF50();	// 0x82EF50  // NAME 1: neutral (D10)
TextureClass *Unknown_82EF70(INIClass &ini, const char *section);	// 0x82EF70 (cdecl: 'File', 'TextureWrap')  // NAME 1 [all]: neutral (D10)
TextureClass *Load_Recolored_Texture_From_INI(INIClass &ini, const char *section, const Vector3 &hsv);	// 0x82F000  // NAME 3 agree qwen+sonnet [ini 2, section 2, hsv 2]; was Unknown_82F000: neutral (D10)
RenderObjClass *Unknown_82F090(IntersectionClass *inter, float screen_x, float screen_y, const LayerClass &layer, RenderObjClass *robj, IntersectionResultClass *final_result);	// 0x82F090  // NAME 1 [all]: neutral (D10)

// (one declaration of the type and its converters, unknown_82ecb0.cpp's; aux_roots_types.h held it: its delta_template.h
// reaches permstr.h and <string>, whose initialisers the client's unknown_82ecb0 object lacks)
// NAME 5: the client's Get_Type_Name string 'WW3DLightAttenuationType' (KVPair vtable 0xB01B78, 0x708520 inline), leaf vtable 0xB0100C
enum WW3DLightAttenuationType	// vtable 0xB0100C, 4 bytes  // PLACEMENT: provisional (D137): retail's object has no _PermStringInit or <string> initialiser, so not an aux header's; its own header's name would place it
{
	LIGHT_ATTENUATION_NONE = 0,	// NAME 2 builder: 'None' of 0xBA89C8
	LIGHT_ATTENUATION_3DSMAX,	// NAME 2 builder: '3DSMAX' of 0xBA89C8
	LIGHT_ATTENUATION_OPENGL_SIMPLE,	// NAME 2 builder: 'OpenGLSimple' of 0xBA89C8
	LIGHT_ATTENUATION_OPENGL_FULL	// NAME 2 builder: 'OpenGLFull' of 0xBA89C8
};
inline const char *Type_Name(WW3DLightAttenuationType) { return "WW3DLightAttenuationType"; }	// NAME 2 builder: the pairs' type-name overload (kv_pair.h's Get_Type_Name passes the value)
bool String_To_Value(const char *text, WW3DLightAttenuationType *value);	// 0x82F180	// NAME 2 builder [text 2, value 2]: the aux value types' converter family (strconv_lib.h); not testable in the thunk order
char *Value_To_String(char *buf, int size, WW3DLightAttenuationType value);	// 0x82F1D0	// NAME 2 builder [buf 2, size 2, value 2]: the converter family (strconv_lib.h); not testable in the thunk order

#endif
