#ifndef EM_CLOTH_H
#define EM_CLOTH_H

#include "types.h"

class cEm;

struct CLOTH_INFO {
};

void Em34ClothSet1(cEm*, CLOTH_INFO*);
void Em34ClothMove1(cEm*, CLOTH_INFO*);
void Em34ClothReset(cEm*);
void Em34ClothSet2(cEm*, CLOTH_INFO*);
void Em34ClothMove2(cEm*, CLOTH_INFO*);
void Em18ClothSet(cEm*, CLOTH_INFO*, u32);
void Em18ClothMove(cEm*, CLOTH_INFO*);
void Em37HairSet(cEm*, CLOTH_INFO*);
void Em37HairMove(cEm*, CLOTH_INFO*);
void Em37ClothReset(cEm*);
void Em37CoatSet(cEm*, CLOTH_INFO*);
void Em37CoatMove(cEm*, CLOTH_INFO*);
void Em33ClothSet(cEm*, CLOTH_INFO*, u32);
void Em33ClothMove(cEm*, CLOTH_INFO*);
void Em33ClothSet2(cEm*, CLOTH_INFO*, u32);
void Em33ClothMove2(cEm*, CLOTH_INFO*);
void Em33ClothReset(cEm*);
int Em2bShortRopeSet(cEm*, CLOTH_INFO*, u32, u32);
void Em30ClothSet1(cEm*, CLOTH_INFO*);
void Em30ClothMove1(cEm*, CLOTH_INFO*);
void Em30ClothSet2(cEm*, CLOTH_INFO*);
void Em30ClothMove2(cEm*, CLOTH_INFO*);
void Em30ClothReset(cEm*);
void Em3fClothSet1(cEm*, CLOTH_INFO*);
void Em3fClothMove1(cEm*, CLOTH_INFO*);
void Em3fClothSet2(cEm*, CLOTH_INFO*);
void Em3fClothMove2(cEm*, CLOTH_INFO*);
void Em3fClothReset(cEm*);
int GetWepDmVal(cEm*, u32, u32);

#endif
