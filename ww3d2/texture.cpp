/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**	Modified for the Earth & Beyond client reconstruction: each change is recorded at the end of this file.
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : WW3D                                                         *
 *                                                                                             *
 *                     $Archive:: /Commando/Code/ww3d2/texture.cpp                            $*
 *                                                                                             *
 *                  $Org Author:: Steve_t                                                     $*
 *                                                                                             *
 *                       Author : Kenny Mitchell                                               * 
 *                                                                                             * 
 *                     $Modtime:: 08/05/02 1:27p                                              $*
 *                                                                                             *
 *                    $Revision:: 85                                                          $*
 *                                                                                             *
 * 06/27/02 KM Texture class abstraction																			*
 * 08/05/02 KM Texture class redesign (revisited)
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   FileListTextureClass::Load_Frame_Surface -- Load source texture                           *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "texture.h"

#include <d3d8.h>
#include <stdio.h>
#include <D3dx8core.h>
#include "dx8wrapper.h"
#include "targa.h"
#include <nstrdup.h>
#include "w3d_file.h"
#include "assetmgr.h"
#include "formconv.h"
#include "textureloader.h"
#include "missingtexture.h"
#include "ffactory.h"
#include "dx8caps.h"
#include "dx8texman.h"
#include "meshmatdesc.h"
#include "texturethumbnail.h"
#include "wwprofile.h"

//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")

const unsigned DEFAULT_INACTIVATION_TIME=20000;

/*
** Definitions of static members:
*/

static unsigned unused_texture_id;

// This throttles submissions to the background texture loading queue.
static unsigned TexturesAppliedPerFrame;
// E&B (name not known): last frame's TexturesAppliedPerFrame (0xC01294)
static unsigned TexturesAppliedLastFrame;	// NAME 2 builder; was UnknownTexturesAppliedLastFrame: last frame's TexturesAppliedPerFrame; order fit (bssorder, 1 of 6 variables moved: a weak tiebreak)
const unsigned MAX_TEXTURES_APPLIED_PER_FRAME=2;

extern unsigned _MinTextureFilters[MAX_TEXTURE_STAGES][TextureClass::FILTER_TYPE_COUNT];
extern unsigned _MagTextureFilters[MAX_TEXTURE_STAGES][TextureClass::FILTER_TYPE_COUNT];
extern unsigned _MipMapFilters[MAX_TEXTURE_STAGES][TextureClass::FILTER_TYPE_COUNT];


/*!
 * KM General base constructor for texture classes
 */
TextureBaseClass::TextureBaseClass
(
	unsigned int width,
	unsigned int height,
	enum MipCountType mip_level_count,
	enum PoolType pool,
	bool rendertarget
)
:	MipLevelCount(mip_level_count),
	D3DTexture(NULL),
	Initialized(false),
   Name(""),
	FullPath(""),
	texture_id(unused_texture_id++),
	IsLightmap(false),
	IsProcedural(false),
	IsCompressionAllowed(false),
	InactivationTime(0),
	ExtendedInactivationTime(0),
	LastInactivationSyncTime(0),
	LastAccessed(0),
	Width(width),
	Height(height),
	Pool(pool),
	Dirty(false),
	TextureLoadTask(NULL),
	ThumbnailLoadTask(NULL),
	HSVShift(0.0f,0.0f,0.0f)
{
}


//**********************************************************************************************
//! Base texture class destructor
/*! KJM
*/
TextureBaseClass::~TextureBaseClass(void)
{
	delete TextureLoadTask;
	TextureLoadTask=NULL;
	delete ThumbnailLoadTask;
	ThumbnailLoadTask=NULL;

	if (D3DTexture) 
	{
		D3DTexture->Release();
		D3DTexture = NULL;
	}

	DX8TextureManagerClass::Remove(this);
}




/*************************************************************************
**                             TextureClass
*************************************************************************/
TextureClass::TextureClass
(
	unsigned width, 
	unsigned height, 
	WW3DFormat format, 
	MipCountType mip_level_count, 
	PoolType pool,
	bool rendertarget
)
:	TextureBaseClass(width, height, mip_level_count, pool, rendertarget),
	TextureMinFilter(FILTER_TYPE_DEFAULT),
	TextureMagFilter(FILTER_TYPE_DEFAULT),
	MipMapFilter((mip_level_count!=MIP_LEVELS_1) ? FILTER_TYPE_DEFAULT : FILTER_TYPE_NONE),
	UAddressMode(TEXTURE_ADDRESS_REPEAT),
	VAddressMode(TEXTURE_ADDRESS_REPEAT),
	TextureFormat(format)
{
	Initialized=true;
	IsProcedural=true;

	switch (format) 
	{
	case WW3D_FORMAT_DXT1:
	case WW3D_FORMAT_DXT2:
	case WW3D_FORMAT_DXT3:
	case WW3D_FORMAT_DXT4:
	case WW3D_FORMAT_DXT5:
		IsCompressionAllowed=true;
		break;
	default : break;
	}
		
	D3DPOOL d3dpool=(D3DPOOL)0;
	switch(pool)
	{
	case POOL_DEFAULT		: d3dpool=D3DPOOL_DEFAULT; break;
	case POOL_MANAGED		: d3dpool=D3DPOOL_MANAGED; break;
	case POOL_SYSTEMMEM	: d3dpool=D3DPOOL_SYSTEMMEM; break;
	default: WWASSERT(0);
	}

	Poke_Texture
	(
		DX8Wrapper::_Create_DX8_Texture
		(
			width, 
			height, 
			format, 
			mip_level_count,
			d3dpool,
			rendertarget
		)
	);

	if (pool==POOL_DEFAULT)
	{
		Set_Dirty();
		DX8TextureTrackerClass *track=new DX8TextureTrackerClass
		(
			width, 
			height, 
			format, 
			mip_level_count,
			this,
			rendertarget
		);
		DX8TextureManagerClass::Add(track);
	}
	LastAccessed=WW3D::Get_Sync_Time();
}



// ----------------------------------------------------------------------------
TextureClass::TextureClass
(
	const char *name,
	const char *full_path,
	MipCountType mip_level_count,
	WW3DFormat texture_format,
	bool allow_compression
)
:	TextureBaseClass(0, 0, mip_level_count),
	TextureMinFilter(FILTER_TYPE_DEFAULT),
	TextureMagFilter(FILTER_TYPE_DEFAULT),
	MipMapFilter((mip_level_count!=MIP_LEVELS_1) ? FILTER_TYPE_DEFAULT : FILTER_TYPE_NONE),
	UAddressMode(TEXTURE_ADDRESS_REPEAT),
	VAddressMode(TEXTURE_ADDRESS_REPEAT),
	TextureFormat(texture_format)
{
	IsCompressionAllowed=allow_compression;
	InactivationTime=DEFAULT_INACTIVATION_TIME;		// Default inactivation time 30 seconds

	switch (TextureFormat) 
	{
	case WW3D_FORMAT_DXT1:
	case WW3D_FORMAT_DXT2:
	case WW3D_FORMAT_DXT3:
	case WW3D_FORMAT_DXT4:
	case WW3D_FORMAT_DXT5:
		IsCompressionAllowed=true;
		break;
	case WW3D_FORMAT_U8V8:		// Bumpmap
	case WW3D_FORMAT_L6V5U5:	// Bumpmap
	case WW3D_FORMAT_X8L8V8U8:	// Bumpmap
		// If requesting bumpmap format that isn't available we'll just return the surface in whatever color
		// format the texture file is in. (This is illegal case, the format support should always be queried
		// before creating a bump texture!)
		if (!DX8Wrapper::Is_Initted() || !DX8Wrapper::Get_Current_Caps()->Support_Texture_Format(TextureFormat)) 
		{
			TextureFormat=WW3D_FORMAT_UNKNOWN;
		}
		// If bump format is valid, make sure compression is not allowed so that we don't even attempt to load
		// from a compressed file (quality isn't good enough for bump map). Also disable mipmapping.
		else 
		{
			IsCompressionAllowed=false;
			MipLevelCount=MIP_LEVELS_1;
			Set_Mip_Mapping(FILTER_TYPE_NONE);
		}
		break;
	default:	break;
	}

	WWASSERT_PRINT(name && name[0], "TextureClass CTor: NULL or empty texture name\n");
	int len=strlen(name);
	for (int i=0;i<len;++i) 
	{
		if (name[i]=='+') 
		{
			IsLightmap=true;

			// Set bilinear filtering for lightmaps (they are very stretched and
			// low detail so we don't care for anisotropic or trilinear filtering...)
			TextureMinFilter=FILTER_TYPE_FAST;
			TextureMagFilter=FILTER_TYPE_FAST;
			if (mip_level_count!=MIP_LEVELS_1) MipMapFilter=FILTER_TYPE_FAST;
			break;
		}
	}
	Set_Texture_Name(name);
	Set_Full_Path(full_path);
	WWASSERT(name[0]!='\0');
	if (!WW3D::Is_Texturing_Enabled()) 
	{
		Initialized=true;
		Poke_Texture(NULL);
	}

	// Find original size from the thumbnail (but don't create thumbnail texture yet!)
	ThumbnailClass* thumb=ThumbnailManagerClass::Peek_Thumbnail_Instance_From_Any_Manager(Get_Full_Path());
	if (thumb) 
	{
		Width=thumb->Get_Original_Texture_Width();
		Height=thumb->Get_Original_Texture_Height();
 		if (MipLevelCount!=MIP_LEVELS_1) {
 			MipLevelCount=(MipCountType)thumb->Get_Original_Texture_Mip_Level_Count();
 		}
	}

	LastAccessed=WW3D::Get_Sync_Time();

	// If the thumbnails are not enabled, init the texture at this point to avoid stalling when the
	// mesh is rendered.
	if (!WW3D::Get_Thumbnail_Enabled()) 
	{
		if (TextureLoader::Is_DX8_Thread()) 
		{
			Init();
		}
	}
}

// ----------------------------------------------------------------------------
TextureClass::TextureClass
(
	SurfaceClass *surface, 
	MipCountType mip_level_count
)
:  TextureBaseClass(0,0,mip_level_count),
	TextureMinFilter(FILTER_TYPE_DEFAULT),
	TextureMagFilter(FILTER_TYPE_DEFAULT),
	MipMapFilter((mip_level_count!=MIP_LEVELS_1) ? FILTER_TYPE_DEFAULT : FILTER_TYPE_NONE),
	UAddressMode(TEXTURE_ADDRESS_REPEAT),
	VAddressMode(TEXTURE_ADDRESS_REPEAT),
	TextureFormat(surface->Get_Surface_Format())
{
	IsProcedural=true;
	Initialized=true;

	SurfaceClass::SurfaceDescription sd;
	surface->Get_Description(sd);
	Width=sd.Width;
	Height=sd.Height;
	switch (sd.Format) 
	{
	case WW3D_FORMAT_DXT1:
	case WW3D_FORMAT_DXT2:
	case WW3D_FORMAT_DXT3:
	case WW3D_FORMAT_DXT4:
	case WW3D_FORMAT_DXT5:
		IsCompressionAllowed=true;
		break;
	default: break;
	}

	Poke_Texture
	(
		DX8Wrapper::_Create_DX8_Texture
		(
			surface->Peek_D3D_Surface(), 
			mip_level_count
		)
	);
	LastAccessed=WW3D::Get_Sync_Time();
}

// ----------------------------------------------------------------------------
TextureClass::TextureClass(IDirect3DBaseTexture8* d3d_texture)
:	TextureBaseClass
	(
		0,
		0,
		((MipCountType)d3d_texture->GetLevelCount())
	),
	TextureMinFilter(FILTER_TYPE_DEFAULT),
	TextureMagFilter(FILTER_TYPE_DEFAULT),
	MipMapFilter((d3d_texture->GetLevelCount()!=1) ? FILTER_TYPE_DEFAULT : FILTER_TYPE_NONE),
	UAddressMode(TEXTURE_ADDRESS_REPEAT),
	VAddressMode(TEXTURE_ADDRESS_REPEAT)
{
	Initialized=true;
	IsProcedural=true;
	
	// E&B: stores and AddRefs the texture itself, as Renegade does (0x94B660: no Release of an old
	// texture and no LastAccessed store, i.e. no inlined Set_D3D_Base_Texture)
	D3DTexture=d3d_texture;
	D3DTexture->AddRef();
	IDirect3DSurface8* surface;
	DX8_ErrorCode(Peek_D3D_Texture()->GetSurfaceLevel(0,&surface));
	D3DSURFACE_DESC d3d_desc;
	::ZeroMemory(&d3d_desc, sizeof(D3DSURFACE_DESC));
	DX8_ErrorCode(surface->GetDesc(&d3d_desc));
	Width=d3d_desc.Width;
	Height=d3d_desc.Height;
	TextureFormat=D3DFormat_To_WW3DFormat(d3d_desc.Format);
	switch (TextureFormat) 
	{
	case WW3D_FORMAT_DXT1:
	case WW3D_FORMAT_DXT2:
	case WW3D_FORMAT_DXT3:
	case WW3D_FORMAT_DXT4:
	case WW3D_FORMAT_DXT5:
		IsCompressionAllowed=true;
		break;
	default: break;
	}

	LastAccessed=WW3D::Get_Sync_Time();
}

//**********************************************************************************************
//! Invalidate old unused textures
/*! 
*/
void TextureBaseClass::Invalidate_Old_Unused_Textures(unsigned invalidation_time_override)
{
	// E&B: keep last frame's count, then zero it, whether thumbnails are enabled or not
	TexturesAppliedLastFrame=TexturesAppliedPerFrame;
	// Zero the texture apply count in this function because this is called every frame...(this wasn't in E&B main branch KJM)
	TexturesAppliedPerFrame=0;

	// (gth) If thumbnails are not enabled, then we don't run this code.
	if (WW3D::Get_Thumbnail_Enabled() == false) {
		return;
	}

	unsigned synctime=WW3D::Get_Sync_Time();
	HashTemplateIterator<StringClass,TextureClass*> ite(WW3DAssetManager::Get_Instance()->Texture_Hash());
	// Loop through all the textures in the manager

	for (ite.First ();!ite.Is_Done();ite.Next ()) 
	{
		TextureClass* tex=ite.Peek_Value();

		// Consider invalidating if texture has been initialized and defines inactivation time
		if (tex->Initialized && tex->InactivationTime) 
		{
			unsigned age=synctime-tex->LastAccessed;

			if (invalidation_time_override) 
			{
				if (age>invalidation_time_override) 
				{
					tex->Invalidate();
					tex->LastInactivationSyncTime=synctime;
				}
			}
			else 
			{
				// Not used in the last n milliseconds?
				if (age>(tex->InactivationTime+tex->ExtendedInactivationTime)) 
				{
					tex->Invalidate();
					tex->LastInactivationSyncTime=synctime;
				}
			}
		}
	}
}

// E&B (name not known): last frame's count of textures applied (0x94B910)
unsigned TextureBaseClass::Unknown_Get_Textures_Applied_Last_Frame()
{
	return TexturesAppliedLastFrame;
}





//**********************************************************************************************
//! Initialise the texture
/*! 
*/
void TextureClass::Init()
{
	// If the texture has already been initialised we should exit now
	if (Initialized) return;

	WWPROFILE("TextureClass::Init");

	// If the texture has recently been inactivated, increase the inactivation time (this texture obviously
	// should not have been inactivated yet).
	if (InactivationTime && LastInactivationSyncTime) 
	{
		if ((WW3D::Get_Sync_Time()-LastInactivationSyncTime)<InactivationTime) 
		{
			ExtendedInactivationTime=3*InactivationTime;
		}
		LastInactivationSyncTime=0;
	}


	if (!Peek_D3D_Base_Texture()) 
	{
		if (!WW3D::Get_Thumbnail_Enabled() || MipLevelCount==MIP_LEVELS_1) 
		{
//		if (MipLevelCount==MIP_LEVELS_1) {
			TextureLoader::Request_Foreground_Loading(this);
		}
		else 
		{
			WW3DFormat format=TextureFormat;
			Load_Locked_Surface();
			TextureFormat=format;
		}
	}

	if (!Initialized) 
	{
		TextureLoader::Request_Background_Loading(this);
	}

	LastAccessed=WW3D::Get_Sync_Time();
}

//**********************************************************************************************
//! Invalidate this texture
/*! 
*/
void TextureBaseClass::Invalidate()
{
	// E&B: the inactivation-time extension of the version below (0x94BA13), and the thumbnail
	// task tested before the load task (0x94BA3A)
	// If the texture has recently been inactivated, increase the inactivation time (this texture obviously
	// should not have been inactivated yet).
	if (InactivationTime && LastInactivationSyncTime) {
		if ((WW3D::Get_Sync_Time()-LastInactivationSyncTime)<InactivationTime) {
			ExtendedInactivationTime=3*InactivationTime;
		}
		LastInactivationSyncTime=0;
	}

	if (ThumbnailLoadTask) {
		return;
	}
	if (TextureLoadTask) {
		return;
	}

	// Don't invalidate procedural textures
	if (IsProcedural) {
		return;
	}

	if (D3DTexture) 
	{
		D3DTexture->Release();
		D3DTexture = NULL;
	}

	Initialized=false;

	LastAccessed=WW3D::Get_Sync_Time();
/*	was battlefield version// If the texture has already been initialised we should exit now
	if (Initialized) return;

	WWPROFILE(("TextureClass::Init()"));

	// If the texture has recently been inactivated, increase the inactivation time (this texture obviously
	// should not have been inactivated yet).

	if (InactivationTime && LastInactivationSyncTime) {
		if ((WW3D::Get_Sync_Time()-LastInactivationSyncTime)<InactivationTime) {
			ExtendedInactivationTime=3*InactivationTime;
		}
		LastInactivationSyncTime=0;
	}

	if (ThumbnailLoadTask) 
	{
		return;
	}

	// Don't invalidate procedural textures
	if (IsProcedural) 
	{
		return;
	}

	if (D3DTexture) 
	{
		D3DTexture->Release();
		D3DTexture = NULL;
	}

	Initialized=false;

	LastAccessed=WW3D::Get_Sync_Time();*/
}

//**********************************************************************************************
//! Set the d3d texture pointer.  Handles ref counts properly.
/*! 
*/
















//**********************************************************************************************
//! Load locked surface
/*! 
*/
void TextureBaseClass::Load_Locked_Surface()
{
	WWPROFILE(("TextureClass::Load_Locked_Surface()"));
	if (D3DTexture) D3DTexture->Release();
	D3DTexture=0;
	TextureLoader::Request_Thumbnail(this);
	Initialized=false;
}


//**********************************************************************************************
//! Is missing texture
/*! 
*/
bool TextureBaseClass::Is_Missing_Texture()
{
	bool flag = false;
	IDirect3DBaseTexture8 *missing_texture = MissingTexture::_Get_Missing_Texture();

	if (D3DTexture == missing_texture)
		flag = true;

	if (missing_texture)
	{
		missing_texture->Release();
	}

	return flag;
}


//**********************************************************************************************
//! Set texture name
/*! 
*/
void TextureBaseClass::Set_Texture_Name(const char * name)
{
	Name=name;
}




//**********************************************************************************************
//! Get surface from mip level
/*! 
*/
SurfaceClass *TextureClass::Get_Surface_Level(unsigned int level)
{
	if (!Peek_D3D_Texture()) 
	{
		WWASSERT_PRINT(0, "Get_Surface_Level: D3DTexture is NULL!\n");
		return 0;
	}

	IDirect3DSurface8 *d3d_surface = NULL;
	DX8_ErrorCode(Peek_D3D_Texture()->GetSurfaceLevel(level, &d3d_surface));
	SurfaceClass *surface = new SurfaceClass(d3d_surface);
	d3d_surface->Release();

	return surface;
}

//**********************************************************************************************
//! Get surface description for a mip level
/*!
*/









//**********************************************************************************************
//! Get D3D surface from mip level
/*! 
*/
IDirect3DSurface8 *TextureBaseClass::Get_D3D_Surface_Level(unsigned int level)
{
	if (!Peek_D3D_Texture()) 
	{
		WWASSERT_PRINT(0, "Get_D3D_Surface_Level: D3DTexture is NULL!\n");
		return 0;
	}

	IDirect3DSurface8 *d3d_surface = NULL;
	DX8_ErrorCode(Peek_D3D_Texture()->GetSurfaceLevel(level, &d3d_surface));
	return d3d_surface;
}

//**********************************************************************************************
//! Get priority
/*! 
*/
unsigned int TextureBaseClass::Get_Priority(void)
{
	if (!D3DTexture) 
	{
		WWASSERT_PRINT(0, "Get_Priority: D3DTexture is NULL!\n");
		return 0;
	}

#ifndef _XBOX
	return D3DTexture->GetPriority();
#else
	return 0;
#endif
}


//**********************************************************************************************
//! Set priority
/*! 
*/
unsigned int TextureBaseClass::Set_Priority(unsigned int priority)
{
	if (!D3DTexture) 
	{
		WWASSERT_PRINT(0, "Set_Priority: D3DTexture is NULL!\n");
		return 0;
	}

#ifndef _XBOX
	return D3DTexture->SetPriority(priority);
#else
	return 0;
#endif
}


//**********************************************************************************************
//! Get reduction mip levels
/*! 
*/
unsigned TextureBaseClass::Get_Reduction() const
{
	// don't reduce if the texture is too small already or
	// has no mip map levels
	if (MipLevelCount==MIP_LEVELS_1) return 0;
	if (Width <= 32 || Height <= 32) return 0;

	int reduction=WW3D::Get_Texture_Reduction();

	// 'large texture extra reduction' causes textures above 256x256 to be reduced one more step.
	if (WW3D::Is_Large_Texture_Extra_Reduction_Enabled() && (Width > 256 || Height > 256)) {
		reduction++;
	}
	if (MipLevelCount && reduction>MipLevelCount) {
		reduction=MipLevelCount;
	}
	return reduction;
}



//**********************************************************************************************
//! Apply texture states
/*! 
*/
void TextureClass::Apply(unsigned int stage)
{
	// Initialization needs to be done when texture is used if it hasn't been done before.
	// XBOX always initializes textures at creation time.
	if (!Initialized) 
	{
		// E&B: the "battlefield" code Zero Hour comments out, gated on triangle drawing and thumbnails (0x94BC80)
		if (MipLevelCount==MIP_LEVELS_1) 
		{
			Init();
		}
		else if (DX8Wrapper::_Is_Triangle_Draw_Enabled() && TexturesAppliedPerFrame>=MAX_TEXTURES_APPLIED_PER_FRAME && WW3D::Get_Thumbnail_Enabled()) 
		{
			if (!Peek_D3D_Base_Texture()) 
			{
				WW3DFormat format=TextureFormat;
				Load_Locked_Surface();
				TextureFormat=format;
			}
		}
		else 
		{
			TexturesAppliedPerFrame++;
			Init();
		}

		/* was in battlefield// Non-thumbnailed textures are always initialized when used
		if (MipLevelCount==MIP_LEVELS_1) 
		{
		}
		// Thumbnailed textures have delayed initialization and a background loading system
		else 
		{
			// Limit the number of texture initializations per frame to reduce stuttering
			if (TexturesAppliedPerFrame<MAX_TEXTURES_APPLIED_PER_FRAME) 
			{
				TexturesAppliedPerFrame++;
				Init();
			}
			else 
			{
				// If texture can't be initialized in this frame, at least make sure we have the thumbnail.
				if (!Peek_Texture()) 
				{
					WW3DFormat format=TextureFormat;
					Load_Locked_Surface();
					TextureFormat=format;
				}
			}
		}*/
	}
	LastAccessed=WW3D::Get_Sync_Time();

	DX8_RECORD_TEXTURE(this);

	// Set texture itself
	if (WW3D::Is_Texturing_Enabled()) 
	{
		DX8Wrapper::Set_DX8_Texture(stage, D3DTexture);
	}
	else 
	{
		DX8Wrapper::Set_DX8_Texture(stage, NULL);
	}

	// E&B: the filter states set here, as Renegade does (0x94BC80 inlines them; Zero Hour's
	// TextureFilterClass::Apply is its 08/05/02 redesign)
	DX8Wrapper::Set_DX8_Texture_Stage_State(stage,D3DTSS_MINFILTER,_MinTextureFilters[stage][TextureMinFilter]);
	DX8Wrapper::Set_DX8_Texture_Stage_State(stage,D3DTSS_MAGFILTER,_MagTextureFilters[stage][TextureMagFilter]);
	DX8Wrapper::Set_DX8_Texture_Stage_State(stage,D3DTSS_MIPFILTER,_MipMapFilters[stage][MipMapFilter]);

	switch (Get_U_Addr_Mode()) {

		case TEXTURE_ADDRESS_REPEAT:
			DX8Wrapper::Set_DX8_Texture_Stage_State(stage, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
			break;

		case TEXTURE_ADDRESS_CLAMP:
			DX8Wrapper::Set_DX8_Texture_Stage_State(stage, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
			break;

	}

	switch (Get_V_Addr_Mode()) {

		case TEXTURE_ADDRESS_REPEAT:
			DX8Wrapper::Set_DX8_Texture_Stage_State(stage, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
			break;

		case TEXTURE_ADDRESS_CLAMP:
			DX8Wrapper::Set_DX8_Texture_Stage_State(stage, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
			break;

	}
}

//**********************************************************************************************
//! Apply NULL texture state
/*! 
*/
void TextureBaseClass::Apply_Null(unsigned int stage)
{
	// This function sets the render states for a "NULL" texture
	DX8Wrapper::Set_DX8_Texture(stage, NULL);
}

//**********************************************************************************************
//! Apply new surface to texture
/*! 
*/
void TextureClass::Apply_New_Surface
(
	IDirect3DBaseTexture8* d3d_texture,
	bool initialized,
	bool disable_auto_invalidation
)
{
	IDirect3DBaseTexture8* d3d_tex=Peek_D3D_Base_Texture();

	if (d3d_tex) d3d_tex->Release();

	Poke_Texture(d3d_texture);//TextureLoadTask->Peek_D3D_Texture();
	d3d_texture->AddRef();

	if (initialized) Initialized=true;
	if (disable_auto_invalidation) InactivationTime = 0;

	WWASSERT(d3d_texture);
	IDirect3DSurface8* surface;
	DX8_ErrorCode(((IDirect3DTexture8*)d3d_texture)->GetSurfaceLevel(0,&surface));
	D3DSURFACE_DESC d3d_desc;
	::ZeroMemory(&d3d_desc, sizeof(D3DSURFACE_DESC));
	DX8_ErrorCode(surface->GetDesc(&d3d_desc));
	if (initialized) 
	{
		TextureFormat=D3DFormat_To_WW3DFormat(d3d_desc.Format);
		Width=d3d_desc.Width;
		Height=d3d_desc.Height;
	}
	surface->Release();

}


// ----------------------------------------------------------------------------
// Setting HSV_Shift value is always relative to the original texture. This function invalidates the
// texture surface and causes the texture to be reloaded. For thumbnailable textures, the hue shifting
// is done in the background loading thread.
// ----------------------------------------------------------------------------
void TextureBaseClass::Set_HSV_Shift(const Vector3 &hsv_shift)
{
	Invalidate();
	HSVShift=hsv_shift;
}

// E&B: Generals' helper and Get_Texture_Memory_Usage, on TextureBaseClass (0x94C1D0)
static int Calculate_Texture_Memory_Usage(const TextureBaseClass* texture,int red_factor=0)
{
	// Set performance statistics

	int size=0;
	IDirect3DTexture8* d3d_texture=texture->Peek_D3D_Texture();
	if (!d3d_texture) return 0;
	for (unsigned i=red_factor;i<d3d_texture->GetLevelCount();++i) {
		D3DSURFACE_DESC desc;
		DX8_ErrorCode(d3d_texture->GetLevelDesc(i,&desc));
		size+=desc.Size;
	}
	return size;
}

//**********************************************************************************************
//! Get texture memory usage
/*! 
*/
unsigned TextureBaseClass::Get_Texture_Memory_Usage() const
{
	if (/*!ReductionEnabled || */!Initialized) return Calculate_Texture_Memory_Usage(this,0);
//	unsigned reduction=WW3D::Get_Texture_Reduction();
//	if (CurrentReductionFactor>reduction) reduction=CurrentReductionFactor;
	return Calculate_Texture_Memory_Usage(this,0);//reduction);
}

//**********************************************************************************************
//! Get total locked surface size
/*! KM
*/
int TextureBaseClass::_Get_Total_Locked_Surface_Size()
{
	int total_locked_surface_size=0;

	HashTemplateIterator<StringClass,TextureClass*> ite(WW3DAssetManager::Get_Instance()->Texture_Hash());
	// Loop through all the textures in the manager
	for (ite.First ();!ite.Is_Done();ite.Next ()) 
	{
		// Get the current texture
		TextureClass* tex=ite.Peek_Value();
		if (!tex->Initialized) 
		{
			total_locked_surface_size+=tex->Get_Texture_Memory_Usage();
		}
	}
	return total_locked_surface_size;
}

//**********************************************************************************************
//! Get total texture size
/*! KM
*/
int TextureBaseClass::_Get_Total_Texture_Size()
{
	int total_texture_size=0;

	HashTemplateIterator<StringClass,TextureClass*> ite(WW3DAssetManager::Get_Instance()->Texture_Hash());
	// Loop through all the textures in the manager
	for (ite.First ();!ite.Is_Done();ite.Next ()) 
	{
		// Get the current texture
		TextureClass* tex=ite.Peek_Value();
		total_texture_size+=tex->Get_Texture_Memory_Usage();
	}
	return total_texture_size;
}

// ----------------------------------------------------------------------------


//**********************************************************************************************
//! Get total lightmap texture size
/*!
*/
int TextureBaseClass::_Get_Total_Lightmap_Texture_Size()
{
	int total_texture_size=0;

	HashTemplateIterator<StringClass,TextureClass*> ite(WW3DAssetManager::Get_Instance()->Texture_Hash());
	// Loop through all the textures in the manager
	for (ite.First ();!ite.Is_Done();ite.Next ()) 
	{
		// Get the current texture
		TextureClass* tex=ite.Peek_Value();
		if (tex->Is_Lightmap()) 
		{
			total_texture_size+=tex->Get_Texture_Memory_Usage();
		}
	}
	return total_texture_size;
}


//**********************************************************************************************
//! Get total procedural texture size
/*!
*/
int TextureBaseClass::_Get_Total_Procedural_Texture_Size()
{
	int total_texture_size=0;

	HashTemplateIterator<StringClass,TextureClass*> ite(WW3DAssetManager::Get_Instance()->Texture_Hash());
	// Loop through all the textures in the manager
	for (ite.First ();!ite.Is_Done();ite.Next ()) 
	{
		// Get the current texture
		TextureClass* tex=ite.Peek_Value();
		if (tex->Is_Procedural()) 
		{
			total_texture_size+=tex->Get_Texture_Memory_Usage();
		}
	}
	return total_texture_size;
}

//**********************************************************************************************
//! Get total texture count
/*!
*/
int TextureBaseClass::_Get_Total_Texture_Count()
{
	int texture_count=0;

	HashTemplateIterator<StringClass,TextureClass*> ite(WW3DAssetManager::Get_Instance()->Texture_Hash());
	// Loop through all the textures in the manager
	for (ite.First ();!ite.Is_Done();ite.Next ()) 
	{
		texture_count++;
	}

	return texture_count;
}

// ----------------------------------------------------------------------------


//**********************************************************************************************
//! Get total light map texture count
/*!
*/
int TextureBaseClass::_Get_Total_Lightmap_Texture_Count()
{
	int texture_count=0;

	HashTemplateIterator<StringClass,TextureClass*> ite(WW3DAssetManager::Get_Instance()->Texture_Hash());
	// Loop through all the textures in the manager
	for (ite.First ();!ite.Is_Done();ite.Next ()) 
	{
		if (ite.Peek_Value()->Is_Lightmap()) 
		{
			texture_count++;
		}
	}

	return texture_count;
}

//**********************************************************************************************
//! Get total procedural texture count
/*!
*/
int TextureBaseClass::_Get_Total_Procedural_Texture_Count()
{
	int texture_count=0;

	HashTemplateIterator<StringClass,TextureClass*> ite(WW3DAssetManager::Get_Instance()->Texture_Hash());
	// Loop through all the textures in the manager
	for (ite.First ();!ite.Is_Done();ite.Next ()) 
	{
		if (ite.Peek_Value()->Is_Procedural()) 
		{
			texture_count++;
		}
	}

	return texture_count;
}


//**********************************************************************************************
//! Get total locked surface count
/*!
*/
int TextureBaseClass::_Get_Total_Locked_Surface_Count()
{
	int texture_count=0;

	HashTemplateIterator<StringClass,TextureClass*> ite(WW3DAssetManager::Get_Instance()->Texture_Hash());
	// Loop through all the textures in the manager
	for (ite.First ();!ite.Is_Done();ite.Next ()) 
	{
		// Get the current texture
		TextureBaseClass* tex=ite.Peek_Value();
		if (!tex->Initialized) 
		{
			texture_count++;
		}
	}

	return texture_count;
}

// E&B (D9): TextureClass's filter code, as in Renegade, where the client has it: Set_Mip_Mapping 0x94CA20
// (inlined by Load_Texture 0x94CCC0), _Init_Filters 0x94CA30, _Set_Default_*_Filter 0x94CC30/60/90
//**********************************************************************************************
//! Set mip mapping filter (legacy)
/*!
*/
void TextureClass::Set_Mip_Mapping(FilterType mipmap)
{
//	if (mipmap != FILTER_TYPE_NONE && Get_Mip_Level_Count() <= 1 && Is_Initialized()) 
//	{
//		WWASSERT_PRINT(0, "Trying to enable MipMapping on texture w/o Mip levels!\n");
//		return;
//	}
	MipMapFilter=mipmap;
}

unsigned _MinTextureFilters[MAX_TEXTURE_STAGES][TextureClass::FILTER_TYPE_COUNT];
unsigned _MagTextureFilters[MAX_TEXTURE_STAGES][TextureClass::FILTER_TYPE_COUNT];
unsigned _MipMapFilters[MAX_TEXTURE_STAGES][TextureClass::FILTER_TYPE_COUNT];

//**********************************************************************************************
//! Init filters (legacy)
/*!
*/
void TextureClass::_Init_Filters(TextureFilterMode filter_type)
{
	const D3DCAPS8& dx8caps=DX8Wrapper::Get_Current_Caps()->Get_DX8_Caps();

#ifndef _XBOX
   	_MinTextureFilters[0][FILTER_TYPE_NONE]=D3DTEXF_POINT;
   	_MagTextureFilters[0][FILTER_TYPE_NONE]=D3DTEXF_POINT;
   	_MipMapFilters[0][FILTER_TYPE_NONE]=D3DTEXF_NONE;
   
   	_MinTextureFilters[0][FILTER_TYPE_FAST]=D3DTEXF_LINEAR;
   	_MagTextureFilters[0][FILTER_TYPE_FAST]=D3DTEXF_LINEAR;
   	_MipMapFilters[0][FILTER_TYPE_FAST]=D3DTEXF_POINT;
   
   	_MagTextureFilters[0][FILTER_TYPE_BEST]=D3DTEXF_POINT;
   	_MinTextureFilters[0][FILTER_TYPE_BEST]=D3DTEXF_POINT;
   	_MipMapFilters[0][FILTER_TYPE_BEST]=D3DTEXF_POINT;
#else
	_MinTextureFilters[0][FILTER_TYPE_NONE]=D3DTEXF_ANISOTROPIC;
	_MagTextureFilters[0][FILTER_TYPE_NONE]=D3DTEXF_ANISOTROPIC;
	_MipMapFilters[0][FILTER_TYPE_NONE]=D3DTEXF_LINEAR;

	_MinTextureFilters[0][FILTER_TYPE_FAST]=D3DTEXF_ANISOTROPIC;
	_MagTextureFilters[0][FILTER_TYPE_FAST]=D3DTEXF_ANISOTROPIC;
	_MipMapFilters[0][FILTER_TYPE_FAST]=D3DTEXF_LINEAR;

	_MagTextureFilters[0][FILTER_TYPE_BEST]=D3DTEXF_ANISOTROPIC;
	_MinTextureFilters[0][FILTER_TYPE_BEST]=D3DTEXF_ANISOTROPIC;
	_MipMapFilters[0][FILTER_TYPE_BEST]=D3DTEXF_LINEAR;
#endif

#ifndef _XBOX
	if (dx8caps.TextureFilterCaps&D3DPTFILTERCAPS_MAGFLINEAR) _MagTextureFilters[0][FILTER_TYPE_BEST]=D3DTEXF_LINEAR;
	if (dx8caps.TextureFilterCaps&D3DPTFILTERCAPS_MINFLINEAR) _MinTextureFilters[0][FILTER_TYPE_BEST]=D3DTEXF_LINEAR;

	// Set anisotropic filtering only if requested and available
	if (filter_type==TEXTURE_FILTER_ANISOTROPIC) {
		if (dx8caps.TextureFilterCaps&D3DPTFILTERCAPS_MAGFANISOTROPIC) _MagTextureFilters[0][FILTER_TYPE_BEST]=D3DTEXF_ANISOTROPIC;
		if (dx8caps.TextureFilterCaps&D3DPTFILTERCAPS_MINFANISOTROPIC) _MinTextureFilters[0][FILTER_TYPE_BEST]=D3DTEXF_ANISOTROPIC;
	}

	// Set linear mip filter only if requested trilinear or anisotropic, and linear available
	if (filter_type==TEXTURE_FILTER_ANISOTROPIC || filter_type==TEXTURE_FILTER_TRILINEAR) {
		if (dx8caps.TextureFilterCaps&D3DPTFILTERCAPS_MIPFLINEAR) _MipMapFilters[0][FILTER_TYPE_BEST]=D3DTEXF_LINEAR;
	}
#endif

	// For stages above zero, set best filter to the same as the stage zero, except if anisotropic
	for (int i=1;i<MAX_TEXTURE_STAGES;++i) {
/*		_MinTextureFilters[i][FILTER_TYPE_NONE]=D3DTEXF_POINT;
		_MagTextureFilters[i][FILTER_TYPE_NONE]=D3DTEXF_POINT;
		_MipMapFilters[i][FILTER_TYPE_NONE]=D3DTEXF_NONE;

		_MinTextureFilters[i][FILTER_TYPE_FAST]=D3DTEXF_LINEAR;
		_MagTextureFilters[i][FILTER_TYPE_FAST]=D3DTEXF_LINEAR;
		_MipMapFilters[i][FILTER_TYPE_FAST]=D3DTEXF_POINT;

		_MagTextureFilters[i][FILTER_TYPE_BEST]=D3DTEXF_LINEAR;
		_MinTextureFilters[i][FILTER_TYPE_BEST]=D3DTEXF_LINEAR;
		_MipMapFilters[i][FILTER_TYPE_BEST]=D3DTEXF_POINT;
*/
		_MinTextureFilters[i][FILTER_TYPE_NONE]=_MinTextureFilters[i-1][FILTER_TYPE_NONE];
		_MagTextureFilters[i][FILTER_TYPE_NONE]=_MagTextureFilters[i-1][FILTER_TYPE_NONE];
		_MipMapFilters[i][FILTER_TYPE_NONE]=_MipMapFilters[i-1][FILTER_TYPE_NONE];

		_MinTextureFilters[i][FILTER_TYPE_FAST]=_MinTextureFilters[i-1][FILTER_TYPE_FAST];
		_MagTextureFilters[i][FILTER_TYPE_FAST]=_MagTextureFilters[i-1][FILTER_TYPE_FAST];
		_MipMapFilters[i][FILTER_TYPE_FAST]=_MipMapFilters[i-1][FILTER_TYPE_FAST];

		if (_MagTextureFilters[i-1][FILTER_TYPE_BEST]==D3DTEXF_ANISOTROPIC) {
			_MagTextureFilters[i][FILTER_TYPE_BEST]=D3DTEXF_LINEAR;
		}
		else {
			_MagTextureFilters[i][FILTER_TYPE_BEST]=_MagTextureFilters[i-1][FILTER_TYPE_BEST];
		}

		if (_MinTextureFilters[i-1][FILTER_TYPE_BEST]==D3DTEXF_ANISOTROPIC) {
			_MinTextureFilters[i][FILTER_TYPE_BEST]=D3DTEXF_LINEAR;
		}
		else {
			_MinTextureFilters[i][FILTER_TYPE_BEST]=_MinTextureFilters[i-1][FILTER_TYPE_BEST];
		}
		_MipMapFilters[i][FILTER_TYPE_BEST]=_MipMapFilters[i-1][FILTER_TYPE_BEST];


	}

	// Set default to best. The level of best filter mode is controlled by the input parameter.
	for (i=0;i<MAX_TEXTURE_STAGES;++i) {
		_MinTextureFilters[i][FILTER_TYPE_DEFAULT]=_MinTextureFilters[i][FILTER_TYPE_BEST];
		_MagTextureFilters[i][FILTER_TYPE_DEFAULT]=_MagTextureFilters[i][FILTER_TYPE_BEST];
		_MipMapFilters[i][FILTER_TYPE_DEFAULT]=_MipMapFilters[i][FILTER_TYPE_BEST];

		DX8Wrapper::Set_DX8_Texture_Stage_State(i,D3DTSS_MAXANISOTROPY,2);
	}

}


//**********************************************************************************************
//! Set default min filter (legacy)
/*!
*/
void TextureClass::_Set_Default_Min_Filter(FilterType filter)
{
	for (int i=0;i<MAX_TEXTURE_STAGES;++i) 
	{
		_MinTextureFilters[i][FILTER_TYPE_DEFAULT]=_MinTextureFilters[i][filter];
	}
}


//**********************************************************************************************
//! Set default mag filter (legacy)
/*!
*/
void TextureClass::_Set_Default_Mag_Filter(FilterType filter)
{
	for (int i=0;i<MAX_TEXTURE_STAGES;++i) 
	{
		_MagTextureFilters[i][FILTER_TYPE_DEFAULT]=_MagTextureFilters[i][filter];
	}
}

//**********************************************************************************************
//! Set default mip filter (legacy)
/*!
*/
void TextureClass::_Set_Default_Mip_Filter(FilterType filter)
{
	for (int i=0;i<MAX_TEXTURE_STAGES;++i) 
	{
		_MipMapFilters[i][FILTER_TYPE_DEFAULT]=_MipMapFilters[i][filter];
	}
}


// Utility functions
TextureClass* Load_Texture(ChunkLoadClass & cload)
{
	// Assume failure
	TextureClass *newtex = NULL;

	char name[256];
	if (cload.Open_Chunk () && (cload.Cur_Chunk_ID () == W3D_CHUNK_TEXTURE)) 
	{

		W3dTextureInfoStruct texinfo;
		bool hastexinfo = false;

		/*
		** Read in the texture filename, and a possible texture info structure.
		*/
		while (cload.Open_Chunk()) {
			switch (cload.Cur_Chunk_ID()) {
				case W3D_CHUNK_TEXTURE_NAME:
					cload.Read(&name,cload.Cur_Chunk_Length());
					break;

				case W3D_CHUNK_TEXTURE_INFO:
					cload.Read(&texinfo,sizeof(W3dTextureInfoStruct));
					hastexinfo = true;
					break;
			};
			cload.Close_Chunk();
		}
		cload.Close_Chunk();

		/*
		** Get the texture from the asset manager
		*/
		if (hastexinfo) 
		{

			MipCountType mipcount;

			bool no_lod = ((texinfo.Attributes & W3DTEXTURE_NO_LOD) == W3DTEXTURE_NO_LOD);

			if (no_lod) 
			{
				mipcount = MIP_LEVELS_1;
			} 
			else 
			{
				switch (texinfo.Attributes & W3DTEXTURE_MIP_LEVELS_MASK) {

					case W3DTEXTURE_MIP_LEVELS_ALL:
						mipcount = MIP_LEVELS_ALL;
						break;

					case W3DTEXTURE_MIP_LEVELS_2:
						mipcount = MIP_LEVELS_2;
						break;

					case W3DTEXTURE_MIP_LEVELS_3:
						mipcount = MIP_LEVELS_3;
						break;

					case W3DTEXTURE_MIP_LEVELS_4:
						mipcount = MIP_LEVELS_4;
						break;

					default:
						WWASSERT (false);
						mipcount = MIP_LEVELS_ALL;
						break;
				}
			}

			WW3DFormat format=WW3D_FORMAT_UNKNOWN;

			switch (texinfo.Attributes & W3DTEXTURE_TYPE_MASK) 
			{

				case W3DTEXTURE_TYPE_COLORMAP:
					// Do nothing.
					break;

				case W3DTEXTURE_TYPE_BUMPMAP:
				{
					if (DX8Wrapper::Is_Initted() && DX8Wrapper::Get_Current_Caps()->Support_Bump_Envmap()) 
					{
						// No mipmaps to bumpmap for now
						mipcount=MIP_LEVELS_1;

						if (DX8Wrapper::Get_Current_Caps()->Support_Texture_Format(WW3D_FORMAT_U8V8)) format=WW3D_FORMAT_U8V8;
						else if (DX8Wrapper::Get_Current_Caps()->Support_Texture_Format(WW3D_FORMAT_X8L8V8U8)) format=WW3D_FORMAT_X8L8V8U8;
						else if (DX8Wrapper::Get_Current_Caps()->Support_Texture_Format(WW3D_FORMAT_L6V5U5)) format=WW3D_FORMAT_L6V5U5;
					}
					break;
				}

				default:
					WWASSERT (false);
					break;
			}

			newtex = WW3DAssetManager::Get_Instance()->Get_Texture (name, mipcount, format);

			if (no_lod) 
			{
				newtex->Set_Mip_Mapping(TextureClass::FILTER_TYPE_NONE);
			}
			bool u_clamp = ((texinfo.Attributes & W3DTEXTURE_CLAMP_U) != 0);
			newtex->Set_U_Addr_Mode(u_clamp ? TextureClass::TEXTURE_ADDRESS_CLAMP : TextureClass::TEXTURE_ADDRESS_REPEAT);
			bool v_clamp = ((texinfo.Attributes & W3DTEXTURE_CLAMP_V) != 0);
			newtex->Set_V_Addr_Mode(v_clamp ? TextureClass::TEXTURE_ADDRESS_CLAMP : TextureClass::TEXTURE_ADDRESS_REPEAT);

		} else 
		{
			newtex = WW3DAssetManager::Get_Instance()->Get_Texture(name);
		}

		WWASSERT(newtex);
	}

	// Return a pointer to the new texture
	return newtex;
}

// Utility function used by Save_Texture
void setup_texture_attributes(TextureClass * tex, W3dTextureInfoStruct * texinfo)
{
	texinfo->Attributes = 0;

	if (tex->Get_Mip_Mapping() == TextureClass::FILTER_TYPE_NONE) texinfo->Attributes |= W3DTEXTURE_NO_LOD;
	if (tex->Get_U_Addr_Mode() == TextureClass::TEXTURE_ADDRESS_CLAMP) texinfo->Attributes |= W3DTEXTURE_CLAMP_U;
	if (tex->Get_V_Addr_Mode() == TextureClass::TEXTURE_ADDRESS_CLAMP) texinfo->Attributes |= W3DTEXTURE_CLAMP_V;
}


void Save_Texture(TextureClass * texture,ChunkSaveClass & csave)
{
	const char * filename;
	W3dTextureInfoStruct texinfo;
	memset(&texinfo,0,sizeof(texinfo));

	filename = texture->Get_Full_Path();

	setup_texture_attributes(texture, &texinfo);

	csave.Begin_Chunk(W3D_CHUNK_TEXTURE_NAME);
	csave.Write(filename,strlen(filename)+1);
	csave.End_Chunk();

	if ((texinfo.Attributes != 0) || (texinfo.AnimType != 0) || (texinfo.FrameCount != 0)) {
		csave.Begin_Chunk(W3D_CHUNK_TEXTURE_INFO);
		csave.Write(&texinfo, sizeof(texinfo));
		csave.End_Chunk();
	}
}


/*!
 *	KJM depth stencil texture constructor
 */
ZTextureClass::ZTextureClass
(
	unsigned width, 
	unsigned height, 
	WW3DZFormat zformat, 
	MipCountType mip_level_count, 
	PoolType pool
)
:	TextureBaseClass(width,height, mip_level_count, pool),
	DepthStencilTextureFormat(zformat)
{
	D3DPOOL d3dpool=(D3DPOOL)0;
	switch (pool)
	{
	case POOL_DEFAULT: d3dpool=D3DPOOL_DEFAULT; break;
	case POOL_MANAGED: d3dpool=D3DPOOL_MANAGED; break;
	case POOL_SYSTEMMEM: d3dpool=D3DPOOL_SYSTEMMEM;	break;
	default:	WWASSERT(0);
	}

	Poke_Texture
	(
		DX8Wrapper::_Create_DX8_ZTexture
		(
			width,
			height, 
			zformat, 
			mip_level_count,
			d3dpool
		)
	);

	if (pool==POOL_DEFAULT)
	{
		Set_Dirty();
		DX8ZTextureTrackerClass *track=new DX8ZTextureTrackerClass
		(
			width, 
			height, 
			zformat, 
			mip_level_count,
			this
		);
		DX8TextureManagerClass::Add(track);
	}
	Initialized=true;
	IsProcedural=true;

	LastAccessed=WW3D::Get_Sync_Time();
}


//**********************************************************************************************
//! Apply depth stencil texture
/*! KM
*/
void ZTextureClass::Apply(unsigned int stage)
{
	DX8Wrapper::Set_DX8_Texture(stage, Peek_D3D_Base_Texture());
}

//**********************************************************************************************
//! Apply new surface to texture
/*! KM
*/
void ZTextureClass::Apply_New_Surface
(
	IDirect3DBaseTexture8* d3d_texture,
	bool initialized,
	bool disable_auto_invalidation
)
{
	IDirect3DBaseTexture8* d3d_tex=Peek_D3D_Base_Texture();

	if (d3d_tex) d3d_tex->Release();

	Poke_Texture(d3d_texture);//TextureLoadTask->Peek_D3D_Texture();
	d3d_texture->AddRef();

	if (initialized) Initialized=true;
	if (disable_auto_invalidation) InactivationTime = 0;

	WWASSERT(d3d_texture);
	IDirect3DSurface8* surface;
	DX8_ErrorCode(((IDirect3DTexture8*)d3d_texture)->GetSurfaceLevel(0,&surface));
	D3DSURFACE_DESC d3d_desc;
	::ZeroMemory(&d3d_desc, sizeof(D3DSURFACE_DESC));
	DX8_ErrorCode(surface->GetDesc(&d3d_desc));
	if (initialized) 
	{
		DepthStencilTextureFormat=D3DFormat_To_WW3DZFormat(d3d_desc.Format);
		Width=d3d_desc.Width;
		Height=d3d_desc.Height;
	}
	surface->Release();
}


















//**********************************************************************************************
//! Get texture memory usage
/*! 
*/













// Earth & Beyond client (reconstruction): changes to Zero Hour's texture.cpp (frozen 2026-11-07 from importer.py)
// EnB: Lines 75, 188 at the freeze: TextureBaseClass::Invalidate_Old_Unused_Textures (0x94B770): E&B keeps last
//       frame's TexturesAppliedPerFrame (0xC01294) and zeroes the count before the thumbnail test;
//       Unknown_Get_Textures_Applied_Last_Frame (0x94B910, too short for byte matching) returns it
// EnB: TextureBaseClass::TextureBaseClass (line 89 at the freeze): the base constructor has no 'reducible' argument
//       (0x94B020 ends ret 0x14)
// EnB: TextureBaseClass::TextureBaseClass (line 98 at the freeze): no IsReducible (see texture.h)
// EnB: TextureBaseClass::Invalidate_Old_Unused_Textures (lines 144, 154 at the freeze):
//       TextureBaseClass::Invalidate_Old_Unused_Textures (0x94B770): E&B keeps last frame's TexturesAppliedPerFrame
//       (0xC01294) and zeroes the count before the thumbnail test; Unknown_Get_Textures_Applied_Last_Frame (0x94B910,
//       too short for byte matching) returns it
// EnB: TextureBaseClass::Invalidate (lines 204, 218 at the freeze): TextureBaseClass::Invalidate as E&B has it
//       (0x94BA10, inlined in Set_HSV_Shift 0x94C150): the inactivation-time extension of the commented-out
//       'battlefield version' first (0x94BA13), then the thumbnail task tested before the load task (0x94BA3A)
// EnB: TextureBaseClass::Invalidate (line 271 at the freeze): TextureBaseClass::Peek_D3D_Base_Texture does not set
//       LastAccessed in E&B: its inlined copies in ZTextureClass::Apply (0x94D190), TextureClass::Init (0x94B920),
//       Get_Surface_Level (0x94BB50) and Get_D3D_Surface_Level (0x94BBB0) read the texture pointer only
// EnB: Line 273 at the freeze: E&B: Peek_D3D_Base_Texture defined inline in texture.h (see there)
// EnB: TextureBaseClass::Get_Reduction (line 389 at the freeze): Renegade's TextureClass::Get_Reduction body: no
//       minimum size and no 'large texture extra reduction' (WW3D::Is_Large_Texture_Extra_Reduction_Enabled is Zero
//       Hour's; E&B's WW3D is Renegade's)
// EnB: TextureBaseClass::Get_Reduction (line 389 at the freeze): Zero Hour's body: the client's Get_Reduction 0x94BC20
//       tests Width/Height (+0x2C/+0x30) against 32 and 256 and calls Is_Large_Texture_Extra_Reduction_Enabled 0x918E60
// EnB: Line 425 at the freeze: E&B's texture memory usage is one non-virtual TextureBaseClass function (0x94C1D0,
//       after Set_HSV_Shift 0x94C150, called by Log_Textures/Log_All_Textures): Renegade's and Generals' form, the same
//       body on both sides of an Initialized test (Calculate_Texture_Memory_Usage inlined twice; the vtables at
//       0xB119A0 have no slot for it)
// EnB: TextureBaseClass::_Get_Total_Locked_Surface_Size (line 467 at the freeze): TextureClass* (Renegade's form):
//       Get_Texture_Memory_Usage is TextureClass's, not a virtual of the base
// EnB: TextureBaseClass::_Get_Total_Texture_Size (line 489 at the freeze): TextureClass* (Renegade's form):
//       Get_Texture_Memory_Usage is TextureClass's, not a virtual of the base
// EnB: TextureBaseClass::_Get_Total_Lightmap_Texture_Size (line 511 at the freeze): TextureClass* (Renegade's form):
//       Get_Texture_Memory_Usage is TextureClass's, not a virtual of the base
// EnB: TextureBaseClass::_Get_Total_Procedural_Texture_Size (line 534 at the freeze): TextureClass* (Renegade's form):
//       Get_Texture_Memory_Usage is TextureClass's, not a virtual of the base
// EnB: Line 630 at the freeze: E&B compiles Set_Mip_Mapping in texture.cpp: its out-of-line copy is at 0x94CA20,
//       inside texture.obj's range (after _Get_Total_Locked_Surface_Count 0x94C980, before _Init_Filters 0x94CA30), and
//       Load_Texture 0x94CCC0 and the name constructor 0x94B3D0 inline it. The rest of the filter code is the user's
//       call (proposal, 2026-10-24)
// EnB: Lines 630, 1137 at the freeze: D9: E&B has no TextureFilterClass (Zero Hour's 08/05/02 KM 'Texture filter class
//       abstraction' redesign); its TextureClass keeps Renegade's five filter members and accessors: the four
//       constructors 0x94B240, 0x94B3D0, 0x94B5B0, 0x94B660 store Min/Mag/Mip/U/V at TextureClass offsets,
//       Set_Mip_Mapping 0x94CA20, _Init_Filters 0x94CA30 and _Set_Default_*_Filter 0x94CC30/0x94CC60/0x94CC90 are
//       inside texture.obj, and the client has no out-of-line TextureFilterClass constructor or Apply
// EnB: TextureClass::Set_Mip_Mapping (lines 636, 644 at the freeze): D9: E&B has no TextureFilterClass (Zero Hour's
//       08/05/02 KM 'Texture filter class abstraction' redesign); its TextureClass keeps Renegade's five filter members
//       and accessors: the four constructors 0x94B240, 0x94B3D0, 0x94B5B0, 0x94B660 store Min/Mag/Mip/U/V at
//       TextureClass offsets, Set_Mip_Mapping 0x94CA20, _Init_Filters 0x94CA30 and _Set_Default_*_Filter
//       0x94CC30/0x94CC60/0x94CC90 are inside texture.obj, and the client has no out-of-line TextureFilterClass
//       constructor or Apply
// EnB: TextureClass::TextureClass (line 799 at the freeze): no allow_reduction (0x94B240 ends ret 0x18)
// EnB: TextureClass::TextureClass (lines 802, 875, 910, 926, 972, 1017 at the freeze): D9: E&B has no
//       TextureFilterClass (Zero Hour's 08/05/02 KM 'Texture filter class abstraction' redesign); its TextureClass
//       keeps Renegade's five filter members and accessors: the four constructors 0x94B240, 0x94B3D0, 0x94B5B0,
//       0x94B660 store Min/Mag/Mip/U/V at TextureClass offsets, Set_Mip_Mapping 0x94CA20, _Init_Filters 0x94CA30 and
//       _Set_Default_*_Filter 0x94CC30/0x94CC60/0x94CC90 are inside texture.obj, and the client has no out-of-line
//       TextureFilterClass constructor or Apply
// EnB: TextureClass::TextureClass (line 810 at the freeze): no IsReducible (see texture.h): the constructor (0x94B240)
//       sets only Initialized (+0xC) and IsProcedural (+0xF)
// EnB: TextureClass::TextureClass (line 872 at the freeze): no allow_reduction (0x94B3D0 ends ret 0x14)
// EnB: TextureClass::TextureClass (lines 883, 980, 1025 at the freeze): no IsReducible (see texture.h)
// EnB: TextureClass::TextureClass (line 1026 at the freeze): E&B's TextureClass(IDirect3DBaseTexture8*) 0x94B660
//       stores d3d_texture to D3DTexture (+0x34) and calls its AddRef, as Renegade's constructor does; Zero Hour's
//       Set_D3D_Base_Texture would also release the old texture and set LastAccessed (+0x1C)
// EnB: TextureClass::Apply_New_Surface (line 1122 at the freeze): TextureClass::Apply_New_Surface 0x94C090 calls
//       GetSurfaceLevel on the argument (esi), not on the reloaded D3DTexture (twin of ZTextureClass's: objmatch finds
//       both exactly at 0x94C090 and 0x94D1F0, so neither is counted)
// EnB: Line 1136 at the freeze: the [stage][filter] tables TextureClass::Apply 0x94BC80 reads (defined in
//       texturefilter.cpp)
// EnB: TextureClass::Apply (lines 1147, 1199 at the freeze): E&B's TextureClass::Apply 0x94BC80: Zero Hour's
//       commented-out 'battlefield' initialisation, enabled and gated on DX8Wrapper::_Is_Triangle_Draw_Enabled
//       (0xBB9C40) and WW3D::Get_Thumbnail_Enabled (0xBB9654) with MAX_TEXTURES_APPLIED_PER_FRAME (cmp [0xC01418],2),
//       Load_Locked_Surface inlined; Set_DX8_Texture(stage, D3DTexture) and the filter states set directly (inlined,
//       [stage][filter] tables 0xC01318/0xC01398/0xC01298) as Renegade does: Zero Hour's TextureFilterClass::Apply is
//       its 08/05/02 redesign. The direct D3DTexture read and the accessors are what keeps VC6's inline budget as the
//       client's (WWProfileSampleClass ctor 0x94C000 out of line, dtor inline)
// EnB: TextureClass::Apply (lines 1208, 1212, 1214, 1218, 1224, 1226, 1230 at the freeze): D9: E&B has no
//       TextureFilterClass (Zero Hour's 08/05/02 KM 'Texture filter class abstraction' redesign); its TextureClass
//       keeps Renegade's five filter members and accessors: the four constructors 0x94B240, 0x94B3D0, 0x94B5B0,
//       0x94B660 store Min/Mag/Mip/U/V at TextureClass offsets, Set_Mip_Mapping 0x94CA20, _Init_Filters 0x94CA30 and
//       _Set_Default_*_Filter 0x94CC30/0x94CC60/0x94CC90 are inside texture.obj, and the client has no out-of-line
//       TextureFilterClass constructor or Apply
// EnB: Line 1287 at the freeze: TextureClass uses TextureBaseClass's Get_Texture_Memory_Usage (0x94C1D0)
// EnB: Load_Texture (lines 1392, 1395, 1397 at the freeze): D9: E&B has no TextureFilterClass (Zero Hour's 08/05/02 KM
//       'Texture filter class abstraction' redesign); its TextureClass keeps Renegade's five filter members and
//       accessors: the four constructors 0x94B240, 0x94B3D0, 0x94B5B0, 0x94B660 store Min/Mag/Mip/U/V at TextureClass
//       offsets, Set_Mip_Mapping 0x94CA20, _Init_Filters 0x94CA30 and _Set_Default_*_Filter 0x94CC30/0x94CC60/0x94CC90
//       are inside texture.obj, and the client has no out-of-line TextureFilterClass constructor or Apply
// EnB: setup_texture_attributes (line 1416 at the freeze): D9: E&B has no TextureFilterClass (Zero Hour's 08/05/02 KM
//       'Texture filter class abstraction' redesign); its TextureClass keeps Renegade's five filter members and
//       accessors: the four constructors 0x94B240, 0x94B3D0, 0x94B5B0, 0x94B660 store Min/Mag/Mip/U/V at TextureClass
//       offsets, Set_Mip_Mapping 0x94CA20, _Init_Filters 0x94CA30 and _Set_Default_*_Filter 0x94CC30/0x94CC60/0x94CC90
//       are inside texture.obj, and the client has no out-of-line TextureFilterClass constructor or Apply
// EnB: ZTextureClass::ZTextureClass (line 1494 at the freeze): no IsReducible (see texture.h)
// EnB: ZTextureClass::Apply_New_Surface (line 1529 at the freeze): ZTextureClass::Apply_New_Surface 0x94D1F0: the same
//       as TextureClass's (argument in esi, no Peek_D3D_Texture reload)
// EnB: ZTextureClass::Get_Texture_Memory_Usage (line 1576 at the freeze): no CubeTextureClass or VolumeTextureClass
//       (see texture.h)
// EnB: Reordered TextureClass / TextureBaseClass definitions to match client 0x94B020..0x94D1F0 (with extern
//       forward declarations for the filter tables).
// EnB: TextureBaseClass::Set_D3D_Base_Texture (line 591 on 2026-12-09): its body blanked, not in the client: no caller,
//       no copy of its bytes in client.exe, and texture.obj has no room for it (Invalidate 0x94BA10 is followed directly
//       by Load_Locked_Surface 0x94BA80); the declaration stays
// EnB: TextureClass::Get_Level_Description (line 678 on 2026-12-09): its lines blanked, not in the client: no caller,
//       no copy of its bytes in client.exe, and texture.obj has no room for it (Get_Surface_Level 0x94BB50 is
//       followed directly by Get_D3D_Surface_Level 0x94BBB0); the declaration stays
// EnB: ZTextureClass::Get_Texture_Memory_Usage (line 1569 on 2026-12-09): its lines blanked, not in the client: no
//       caller, no copy of its bytes in client.exe, and texture.obj has no room for it between Apply_New_Surface
//       0x94D1F0 and PixelSize 0x94D2B0; the declaration stays
// EnB: ZTextureClass::Get_D3D_Surface_Level (line 1548 on 2026-12-09): its lines blanked: E&B has one
//       TextureBaseClass::Get_D3D_Surface_Level (0x94BBB0, line 691, see texture.h), which
//       DX8Wrapper::Set_Render_Target_With_Z (0x926A20) calls for both of its textures; texture.obj has no
//       room for a ZTextureClass copy (Apply_New_Surface 0x94D1F0 is followed directly by PixelSize 0x94D2B0)
// EnB: TexturesAppliedLastFrame (line 76 on 2026-12-16; was UnknownTexturesAppliedLastFrame, E&B's, no EA name): the
//       name puts texture.obj's .bss in the client's order (it sorts first, 0xC01294, before _MipMapFilters 0xC01298)
