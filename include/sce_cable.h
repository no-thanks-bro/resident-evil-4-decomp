#ifndef SCE_CABLE_H
#define SCE_CABLE_H

#include "types.h"

struct SCE_AT_DATA;

enum WireIdEnum { WireIdEnum_0 };

void WireSetMod(u32, u32);
void WireSetMot(WireIdEnum, u32, u32, u32, u32, u32, u32, u32, u32);
void WireSetMotInit();
void SceAdaHookShot(SCE_AT_DATA*);

#endif
