// Earth & Beyond client (reconstruction): notes at the end of the file  // NAME 1 [player_relationship.cpp]: a stem that sorts between pal_mgr and prof (RelationshipClass does not), what it holds
#include "..\packets\relationship.h"

// 0x848C80
RelationshipClass::RelationshipClass() : Reaction((MOBReactionEnum) 1), IsAttacking(false)	// NAME 3 agree qwen+sonnet: the class's
{
}

/*
**	Reconstruction notes
**	client.exe 0x848C80, an object of its own: it stands behind the std::vector instances (0x848B80-0x848C50) that end
**	pal_mgr.obj and before prof.cpp's first function 0x848CA0.
**	Original location: PLACEMENT: provisional (D137): no string names the file; a __FILE__ or assert would. The object's place,
**	between app\Common's pal_mgr.cpp and prof.cpp, says app\Common and a name from pal to pro (was packets\relationship.cpp).
*/
