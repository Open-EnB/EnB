// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\display\display.cpp (client 0x442A00-0x443003)
**
**	The display handler: WinMain's start-up (0x442AC0) picks the render device from the registry
**	(read only), sets the window's size, registers the WM_PAINT handler and E&B's three prototype
**	loaders; its shut-down (0x442FF0). The texture depth report sits on the client's line 260 (D25).
**	Notes at the end.
*/



#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "..\..\wwlib\argv.h"
#include "ww3d.h"
#include "assetmgr.h"
#include "texturethumbnail.h"
#include "part_ldr.h"
#include "ringobj.h"
#include "sphereobj.h"
#include "..\input\winmsg.h"
#include "display.h"
// dbgmgr.cpp's log
void Unknown_Debug_Printf(const char *format, ...);	// 0x509DC0 (dbgmgr.cpp, D38)

// E&B's asset manager (main_client.cpp makes it)
#include "..\shared\enbassetmgr.h"






// a render device's settings: the default and the registry's (two 0x114-byte locals of 0x442AC0)
struct RenderDeviceSettingsStruct							// NAME 3 agree qwen+sonnet; was UnknownDisplayStruct: neutral (D10)
{
	char Name[256];									// NAME 2 [Name]: the device name Set_Render_Device takes
	int Width;										// NAME 3 agree qwen+sonnet: Registry_Load_Render_Device's argument
	int Height;										// NAME 3 agree qwen+sonnet: Registry_Load_Render_Device's argument
	int Bits;										// NAME 2 [Bits]: Registry_Load_Render_Device's depth
	int Windowed;									// NAME 3 agree qwen+sonnet: Registry_Load_Render_Device's argument
	int TextureDepth;								// NAME 3 agree qwen+sonnet: the assert text 'texture depth'

	RenderDeviceSettingsStruct();							// 0x442A00
	RenderDeviceSettingsStruct(const char *name, int width, int height, int bits, int windowed, int texturedepth);	// 0x442A40  // NAME 1 [name, width, height, bits, windowed, texturedepth]: the members they set
};

int Display_Window;									// 0xBDADB8: the display's window (0: no display)  // NAME 3 agree qwen+sonnet; was Unknown_BDADB8: as main_client.cpp

static int On_Paint(int message, int wparam);	// NAME 3 agree qwen+sonnet [message 1 neutral, wparam 1 neutral]; was Unknown_442FA0: neutral (D10)
// @0x442A00
RenderDeviceSettingsStruct::RenderDeviceSettingsStruct()
{
	Width = -1;
	Height = -1;
	Bits = -1;
	Windowed = -1;
	TextureDepth = -1;
	Name[0] = 0;
}

// @0x442A40
RenderDeviceSettingsStruct::RenderDeviceSettingsStruct(const char *name, int width, int height, int bits, int windowed, int texturedepth)
{
	Width = width;
	Height = height;
	Bits = bits;
	Windowed = windowed;
	TextureDepth = texturedepth;
	strcpy(Name, name);
}





























































































































// 0x442AC0: the display's start-up
void Unknown_442AC0(HWND window)						// NAME 1 [Unknown_442AC0]: as main_client.cpp  // NAME 1 [window]: what WinMain passes
{
	Display_Window = (int)window;

	RenderDeviceSettingsStruct current("DirectX7(0)", 800, 600, 32, 0, 32);	// NAME 1 [current]: neutral (D10)







	WW3D::Set_Default_Native_Screen_Size(0.25f);

	RenderDeviceSettingsStruct reg;						// NAME 1 [reg]: neutral (D10)






	if (WW3D::Registry_Load_Render_Device("Software\\Westwood Studios\\Earth and Beyond\\Render", reg.Name, sizeof(reg.Name),
			reg.Width, reg.Height, reg.Bits, reg.Windowed, reg.TextureDepth)) {
		if (reg.Name[0] != 0) {
			strcpy(current.Name, reg.Name);
		}
		if (reg.Width != -1 && reg.Height != -1) {
			current.Width = reg.Width;
			current.Height = reg.Height;
		}
		if (reg.Bits != -1) {
			current.Bits = reg.Bits;
		}
		if (reg.Windowed != -1) {
			current.Windowed = reg.Windowed;
		}
		if (reg.TextureDepth != -1) {
			current.TextureDepth = reg.TextureDepth;
		}
	}

	if (current.Name[0] == 0 || WW3D::Set_Render_Device(current.Name, current.Width, current.Height, current.Bits, current.Windowed, true) != WW3D_ERROR_OK) {
		if (WW3D::Set_Render_Device(0, current.Width, current.Height, current.Bits, current.Windowed, false) != WW3D_ERROR_OK) {
			WW3D::Set_Any_Render_Device();
		}
	}

	WW3D::Set_Gamma(1.2f, 0.0f, 1.0f, true);

	ArgvClass args(false, true);
	if (args.Find("-NOTFC") == NULL) {
		if (current.Name[0] != 0) {
			sprintf(reg.Name, "G-%s-%d", current.Name, current.Bits);
		} else {
			strcpy(reg.Name, "G");
		}
	}

	if (current.TextureDepth != 32 && current.TextureDepth != 16) {
		Unknown_Debug_Printf("%s(%d): texture depth = %d\n", __FILE__, __LINE__, current.TextureDepth);
	}
	WW3D::Set_Texture_Bitdepth(current.TextureDepth);
	ThumbnailManagerClass::Create_Thumbnail_If_Not_Found(true);
	WW3D::Set_NPatches_Level(4);

	int set_width;									// NAME 1 [set_width]: Get_Device_Resolution's
	int set_height;									// NAME 1 [set_height]: Get_Device_Resolution's
	int set_bits;									// NAME 1 [set_bits]: Get_Device_Resolution's
	bool set_windowed;								// NAME 1 [set_windowed]: Get_Device_Resolution's
	WW3D::Get_Device_Resolution(set_width, set_height, set_bits, set_windowed);
	if (set_windowed) {
		RECT rect;
		GetWindowRect((HWND)Display_Window, &rect);
		SetWindowPos((HWND)Display_Window, HWND_NOTOPMOST, 0, 0, rect.right - rect.left, rect.bottom - rect.top, 0);
	} else {
		int cx = GetSystemMetrics(SM_CXSCREEN);
		int cy = GetSystemMetrics(SM_CYSCREEN);
		SetWindowPos((HWND)Display_Window, HWND_TOP, 0, 0, cx, cy, 0);
	}
	ShowWindow((HWND)Display_Window, SW_SHOW);
	SetFocus((HWND)Display_Window);
	Unknown_42F940(WM_PAINT, On_Paint);
	UpdateWindow((HWND)Display_Window);

	AssetManager->Register_Prototype_Loader(&_ParticleEmitterLoader);
	AssetManager->Register_Prototype_Loader(&_RingLoader);
	AssetManager->Register_Prototype_Loader(&_SphereLoader);
}

// 0x442FA0: WM_PAINT
static int On_Paint(int message, int wparam)
{
	PAINTSTRUCT paint;
	HDC dc = BeginPaint((HWND)Display_Window, &paint);
	FillRect(dc, &paint.rcPaint, (HBRUSH)COLOR_ACTIVECAPTION);
	EndPaint((HWND)Display_Window, &paint);
	return(-1);
}

// 0x442FF0: the display's shut-down
void Unknown_442FF0()								// NAME 1 [Unknown_442FF0]: as main_client.cpp
{
	Remove_Message_Handler(WM_PAINT, On_Paint);
	WW3D::Shutdown();
}
/*
**	Reconstruction notes
**
**	client.exe: display.cpp's object, 0x442A00-0x443003 (__FILE__ in the texture depth report, line
**	260). Exact: the start-up 0x442AC0, its WM_PAINT handler 0x442FA0 (file-local; the tools'
**	function starts lack it, so appfile reports 0x442AC0 PREFIX), the shut-down 0x442FF0. Its
**	static is the window 0xBDADB8 (kernel.cpp's statics follow at 0xBDADBC).
**	The two settings blocks are one struct: the client keeps both at 0x114-byte strides (name, then
**	width, height, bits, windowed, texture depth), the registry's filled by Registry_Load_Render_Device.
**	Its two constructors are the object's first functions, 0x442A00 (every field -1, empty name) and
**	0x442A40 (the fields, then the name copied), out of line and uncalled: the start-up inlines both
**	(the stores come in the constructors' order).
**	The '-NOTFC' test builds a name ("G-<device>-<bits>", else "G") into the registry block's buffer
**	and nothing reads it: the client's code as compiled. The stores 0xBB964C (0.25) and 0xBFAEA5 (1)
**	are WW3D::DefaultNativeScreenSize and ThumbnailManagerClass::CreateThumbnailIfNotFound; the three
**	loaders 0xBFAE1C / 0xBFA960 / 0xBFA954 are _ParticleEmitterLoader, _RingLoader, _SphereLoader
**	(their static initialisers 0x914300 / 0x9134F0 and the sphere's uses).
*/
