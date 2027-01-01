// Earth & Beyond client (reconstruction): app\Client\ui_manu_util.cpp. Notes at the end of the file.
#include <stdio.h>
#include "ui_manu.h"
#include "gd_uimesh.h"	// ButtonGadgetClass (over gd_robj.h's RObjGadgetClass: the model at +0x30, slot +0x8C)
#include "rendobj.h"
#include "assetmgr.h"
#include "texture.h"
#include "textureloader.h"
#include "..\shared\g_assert.h"
#include "..\..\ww3d2\ww3d.h"	// WW3D::Get_Frame_Time (0xBFAE3C - 0xBFAE40, read inline)
#include "shared/auxdata/aux_manu.h"	// the manufacturing constructors (0x5B79C0 / 0x5B7A40 number them)
#include "..\shared\ro_funcs.h"
static const char *Unknown_B81E78[] = { "Item", "Cat", "Sub" };	// NAME 1 neutral: unread, client 0xB81E78
#include <string.h>	// memset (the constructor's three arrays)

CategoryColumnClass::CategoryColumnClass(int column) :
	FadeDirection(0),
	FadeIndex(0),
	Unknown48(column)
{
	memset(Buttons, 0, sizeof(Buttons));
	memset(SubObjects, 0, sizeof(SubObjects));
	memset(IDs, -1, sizeof(IDs));

}

CategoryColumnClass::~CategoryColumnClass()
{
	for (int i = 0; i < 5; i++) {
		if (Buttons[i] != NULL) {
			GadgetClass::Destroy(Buttons[i]);
			Buttons[i] = NULL;
		}
		if (SubObjects[i] != NULL) { SubObjects[i]->Release_Ref(); SubObjects[i] = NULL; }
	}
}

void CategoryColumnClass::Show_All()
{
	for (int i = 0; i < 5; i++) {
		if (Buttons[i] != NULL) {
			Buttons[i]->Unknown_8C(false);
		}
		if (SubObjects[i] != NULL) {
			SubObjects[i]->Set_Hidden(false);
		}
	}
}

void CategoryColumnClass::Set_Visible(bool on)
{
	if (on) {
		for (int i = 0; i < 5; i++) {
			if (Buttons[i] != NULL) {
				Buttons[i]->Enable(false);
				Buttons[i]->Unknown_8C(true);
			}
			if (SubObjects[i] != NULL) {
				SubObjects[i]->Set_Hidden(true);
			}
		}
		return;
	}
	FadeDirection = -1;
	FadeTimer = 0.0f;
}



























void CategoryColumnClass::Unknown_5B7570(bool *disabled, int primary, int category)
{
	int count = 0;
	for (int i = 0; i < 5; i++) {
		if (!disabled[i] && Buttons[i] != NULL) {
			char name[64];
			char file[64];
			switch (Unknown48) {
				case 0:
					sprintf(name, "ICON_%d", i);
					sprintf(file, "IM_%d.tga", i);
					break;
				case 1:
					G_ASSERT(primary >= 0);
					sprintf(name, "ICON_%d%d", primary, i);
					sprintf(file, "IM_%d%d.tga", primary, i);
					break;

				case 2:
					G_ASSERT(primary >= 0);
					G_ASSERT(category >= 0);
					sprintf(name, "ICON_%d%d%d", primary, category, i);
					sprintf(file, "IM_%d%d%d.tga", primary, category, i);
					break;
			}
			Buttons[count]->IsTooltipQuick = 0;
			GadgetClass::Set_Tooltip(Buttons[count], "UI_MANUFACTURE", name);
			TextureClass *texture = WW3DAssetManager::Get_Instance()->Get_Texture(file, MIP_LEVELS_ALL, WW3D_FORMAT_UNKNOWN, true);
			if (texture != NULL) {
				if (!texture->Is_Initialized()) {
					TextureLoader::Request_Foreground_Loading(texture);
				}
				if (!texture->Is_Missing_Texture() && Buttons[count] != NULL) {
					Unknown_495FD0(Buttons[count]->RObj, texture, 0);
				}
			}
			IDs[count] = i;
			if (Buttons[count] != NULL) {
				Buttons[count]->Enable(true);
				Buttons[count]->Unknown_8C(true);
			}
			if (SubObjects[count] != NULL) {
				SubObjects[count]->Set_Hidden(true);
			}
			count++;
			if (texture != NULL) {
				texture->Release_Ref();
			}
		}
	}
	for (int j = count; j < 5; j++) {
		IDs[j] = -1;
		if (Buttons[j] != NULL) {
			Buttons[j]->Enable(false);
			Buttons[count]->Unknown_8C(true);
		}
		if (SubObjects[j] != NULL) {
			SubObjects[j]->Set_Hidden(true);
		}
	}
	FadeDirection = 1;
	FadeIndex = 0;
	FadeTimer = 0;
}

void CategoryColumnClass::Unknown_5B7880()
{
	if (FadeDirection != 0) {
		FadeTimer += (float)WW3D::Get_Frame_Time() / 1000.0f;
		if (FadeTimer >= 0.1f) {
			FadeTimer -= 0.1f;
			if (FadeDirection == 1) {
				if (FadeIndex < 5 && Buttons[FadeIndex] != NULL && Buttons[FadeIndex]->Is_Enabled()) {
					Buttons[FadeIndex]->Unknown_8C(false);
					SubObjects[FadeIndex]->Set_Hidden(false);
					FadeIndex++;
					return;
				}
				FadeDirection = 0;
				return;
			}
			if (FadeDirection == -1) {
				FadeIndex--;
				if (FadeIndex >= 0) {
					Buttons[FadeIndex]->Enable(false);
					Buttons[FadeIndex]->Unknown_8C(true);
					SubObjects[FadeIndex]->Set_Hidden(true);
					return;
				}
				FadeDirection = 0;
				FadeIndex = 0;
			}
		}
	}
}

/*
**	Reconstruction notes (RECONSTRUCTED, 2026-11-13, O12).
**
**	The client's ui_manu_util.cpp per the asserts' __FILE__ (lines 107, 113, 114 in 0x5B7570). Its object,
**	0x5B7370-0x5B7A8A: it opens with permstr.h's PermStringInit static (0x5B7370, 0xBE5C48) after ui_manu.cpp's
**	object (whose guarded <string> ids initialiser is 0x5B71A0, followed by its COMDATs 0x5B7210-0x5B7360), then
**	CategoryColumnClass's six functions 0x5B73C0-0x5B7880, then the header ids initialisers 0x5B79C0 / 0x5B7A40
**	(the guarded std::ctype<unsigned short>::id one, 0xC416FC). mu01's object follows at 0x5B7AB0.
**	The class itself was ui_manu.h's (MU1); it moved to ui_manu_util.h with this file.
**	JD (2026-11-15): the destructor clears Unknown14[i] inside its NULL test (the client's je at +0x23 skips the
**	store; REF_PTR_RELEASE stores unconditionally), on one line to keep the asserts' lines.
*/
static int Unknown_BE5C4C[13];  // NAME 1 neutral: unreferenced, nothing shows its use; client 0xBE5C4C in ui_manu_util.obj's .bss slot 0xBE5C48-0xBE5C8C (S 55-57). PLACEMENT: provisional (D137): ui_manu_util, unknown_5b7ab0, ui_mesh or ui_mesh_interface (the objects before ui_mfd) could own it
