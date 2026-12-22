#ifndef PEN_CLOTH_H
#define PEN_CLOTH_H

#include "types.h"

struct CLOTH_INFO;
class cEm;
struct tagVec;

void PenClothSet(cEm*, CLOTH_INFO*, float);
void PenClothFixSet(cEm*, CLOTH_INFO*, u32, tagVec*);
void PenClothFixClear(cEm*, CLOTH_INFO*, u32);
void PenClothMove(cEm*, CLOTH_INFO*);
void PenClothMove2(cEm*, CLOTH_INFO*);
void PenClothMove3(cEm*, CLOTH_INFO*, bool);
void PenClothReset(cEm*, CLOTH_INFO*);
void PenWindSet(float, float, float);

#endif
