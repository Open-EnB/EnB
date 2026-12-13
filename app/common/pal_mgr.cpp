// Earth & Beyond client (reconstruction): app\common\pal_mgr.cpp (client __FILE__ e:\build\beta\G\app\Common\pal_mgr.cpp). Notes at the end.
#include <stdio.h>
#include <string.h>
#include <vector>
#include "pal_mgr.h"
#include "vector3.h"
#include "..\..\wwlib\ini.h"
#include "..\..\wwlib\targa.h"
#include "..\shared\g_assert.h"

struct ImageStruct {  // NAME 5 thunk confirmed: contained-type search (IM8 ccs.py), 4 of 5 slots, 4e-6 expected false; was PaletteImageClass
	int Width;					// NAME 3 agree qwen+sonnet: what it holds
	int Height;					// NAME 3 agree qwen+sonnet: what it holds
	unsigned char *Data;		// NAME 2: what it holds

	ImageStruct(int width, int height) : Width(width), Height(height), Data(NULL)	// NAME 2 builder [width 2, height 2]
	{
		Data = new unsigned char[Width * Height * 3];
	}
};

std::vector<ImageStruct *> PaletteManagerClass::Public_Palettes;  // NAME 2 builder: palette_public.ini's PAL%02d images
std::vector<ImageStruct *> PaletteManagerClass::Secret_Palettes;  // NAME 2 builder: palette_secret.ini's PAL%02d images

static void Load_Palette_Image(const char *filename, std::vector<ImageStruct *> &palettes);	// NAME 3 agree qwen+sonnet; was Unknown_848450: neutral (D10)

void PaletteManagerClass::Init(void)
{
	Public_Palettes.clear();
	Secret_Palettes.clear();

	INIClass public_ini("palette_public.ini");
	INIClass secret_ini("palette_secret.ini");

	char section[16];
	char image_name[32];

	int i = 0;
	while (true) {
		sprintf(section, "PAL%02d", i);
		if (!public_ini.Find_Section(section)) {
			break;
		}
		public_ini.Get_String(section, "Image", "", image_name, sizeof(image_name));
		Load_Palette_Image(image_name, Public_Palettes);
		i++;
	}

	i = 0;
	while (true) {
		sprintf(section, "PAL%02d", i);
		if (!secret_ini.Find_Section(section)) {
			break;
		}
		secret_ini.Get_String(section, "Image", "", image_name, sizeof(image_name));
		Load_Palette_Image(image_name, Secret_Palettes);
		i++;
	}
}




static void Load_Palette_Image(const char *filename, std::vector<ImageStruct *> &palettes)	// NAME 2 builder [filename 2, palettes 2]
{
	Targa targa;

	FAIL_IF(TARGA_ERROR_HANDLER(targa.Open(filename, TGA_READMODE),filename)) return;
	FAIL_IF(TARGA_ERROR_HANDLER(targa.Load(filename, TGAF_IMAGE, false),filename)) return;
	FAIL_IF(targa.Header.PixelDepth != 24) return;
	targa.YFlip();
	ImageStruct *image = new ImageStruct(targa.Header.Width, targa.Header.Height);	// NAME 2 builder

	FAIL_IF(!image) return;
	memcpy(image->Data, targa.GetImage(), targa.Header.Width * targa.Header.Height * 3);
	palettes.push_back(image);
}

void PaletteManagerClass::Shutdown(void)
{
	Public_Palettes.clear();
	Secret_Palettes.clear();
}

static inline void Sample_Palette(ImageStruct *pal, float u, float v, Vector3 *rgb)	// NAME 2 builder [pal 2, u 2, v 2, rgb 2]: what it does (was a 3 agree qwen+sonnet)
{
	int x = (int)(pal->Width * u);
	int y = (int)(pal->Height * v);
	int max_x = pal->Width - 1;
	if (x < 0) {
		x = 0;
	} else if (x > max_x) {
		x = max_x;
	}
	int max_y = pal->Height - 1;
	if (y < 0) {
		y = 0;
	} else if (y > max_y) {
		y = max_y;
	}
	int offset = (y * pal->Width + x) * 3;
	Vector3 color;	// NAME 2 builder: the texel, its bytes stored blue, green, red
	color.Z = pal->Data[offset];
	color.Y = pal->Data[offset + 1];
	color.X = pal->Data[offset + 2];
	rgb->X = color.X * (1.0f / 255.0f);
	rgb->Y = color.Y * (1.0f / 255.0f);
	rgb->Z = color.Z * (1.0f / 255.0f);
}


















void PaletteManagerClass::Sample_Public_Palette(int palette, float u, float v, Vector3 *rgb)	// NAME 2 builder [palette 5 assert, u 2, v 2, rgb 5 assert]; was Unknown_8488A0
{
	FAIL_IF(!rgb) return;
	FAIL_IF(palette < 0) return;
	FAIL_IF(palette > (int) Public_Palettes.size()) return;
	Sample_Palette(Public_Palettes[palette], u, v, rgb);
}


void PaletteManagerClass::Sample_Secret_Palette(int palette, float u, float v, Vector3 *rgb)	// NAME 2 builder [palette 5 assert, u 2, v 2, rgb 5 assert]; was Unknown_848A10
{
	FAIL_IF(!rgb) return;
	FAIL_IF(palette < 0) return;
	FAIL_IF(palette > (int) Secret_Palettes.size()) return;
	Sample_Palette(Secret_Palettes[palette], u, v, rgb);
}

/*
**	Reconstruction notes:
**	- Client object: e:\build\beta\G\app\Common\pal_mgr.cpp (0x848130-0x848C61), after
**	  optdlg.cpp's <string> ctype guard (the EULA dialog's, C15) (0x848100) and before relationship.cpp (0x848C80) and prof.cpp (0x848CA0-0x848FA0).
**	- 0x848130 / 0x8481C0: Public_Palettes / Secret_Palettes static initialisers (.CRT$XCU).
**	- 0x848250: PaletteManagerClass::Init (was Load_Palettes; reads palette_public.ini and palette_secret.ini PAL%02d Image entries).
**	- 0x848450: Load_Palette_Image (static helper; asserts on lines 68, 69, 70, 74).
**	- 0x848810: PaletteManagerClass::Shutdown (clears Public_Palettes and Secret_Palettes).
**	- 0x8488A0 / 0x848A10: Unknown_8488A0 / Unknown_848A10 (sample RGB from Public_Palettes /
**	  Secret_Palettes; asserts on lines 130-132, 139-141).
**	- 0x848B80, 0x848BB0, 0x848BD0, 0x848C10, 0x848C50: std::vector<ImageStruct *>
**	  instantiations (size, _Destroy, _Ucopy, _Ufill, std::_Construct).
*/
