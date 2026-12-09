// Earth & Beyond client (reconstruction): notes at the end of the file
#include "relationship.h"

// 0x848C80
RelationshipClass::RelationshipClass() : Reaction((MOBReactionEnum) 1), IsAttacking(false)	// NAME 3 agree qwen+sonnet: the class's
{
}

/*
**	Reconstruction notes
**	client.exe 0x848C80, an object of its own: it stands behind the std::vector instances (0x848B80-0x848C50) that end
**	pal_mgr.obj and before prof.cpp's first function 0x848CA0.
**	Original location: PROVISIONAL (D137): no string names the file. The object's place, between app\Common's pal_mgr.cpp and
**	prof.cpp, says app\Common and a name from pal to pro; this file was an empty skeleton of the exact build (D286) before.
*/
