#ifndef __SURFACETYPES_H
#define __SURFACETYPES_H

class Matrix3D;

void Unknown_442650();							// 0x442650, footsteps.ini loader  // NAME 1 [Unknown_442650]: neutral (D10)
void Unknown_442870();							// 0x442870, footsteps table free  // NAME 1 [Unknown_442870]: neutral (D10)
void Play_Running_Sound(int surfacetype, const Matrix3D &tm);	// 0x4428E0, Play_Running_Sound  // NAME 3 agree qwen+sonnet; was Unknown_4428E0: neutral (D10)
void Play_Walking_Sound(int surfacetype, const Matrix3D &tm);	// 0x442930, Play_Walking_Sound  // NAME 3 agree qwen+sonnet; was Unknown_442930: neutral (D10)

#endif // __SURFACETYPES_H
