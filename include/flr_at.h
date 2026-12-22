#ifndef FLR_AT_H
#define FLR_AT_H

#include "types.h"

struct tagVec;

void FlrAtInit();
int FlrAtCheck(u8, tagVec*, u8);
int FlrAtSetOnOff(u32, u8);
int GetFlrAtPtr(u32);
int FlrAtSetDefVal(u8, u8, u8);

#endif
